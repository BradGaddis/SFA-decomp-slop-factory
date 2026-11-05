#!/usr/bin/env python3
"""`dtk dol diff` as an inventory instead of a single abort.

The byte gate (`dtk shasum -c config/GF7E01/build.sha1`, 23 files) accepts an image that
matches retail byte for byte. It says nothing about *symbols*: an image can hash green while
a symbol the config declares at a given address and size does not exist in it, because a
reconstructed source folded two retail objects into one blob and the bytes still land in the
right place. `dtk dol diff` is the checker for that, and it had never been run here.

It cannot be run naively either. dtk stops at the first structural error, so one run reports
exactly one defect and the size of the problem stays unknown. This driver makes it iterate:

    run dtk -> parse the record -> classify it -> delete that one symbol line from a COPY of
    the config -> run again -> the next blocker surfaces

Only the copy under scratch/work/w_dtkdiff/config/ is ever edited. splits.txt, symbols.txt,
config.yml and ldscript.lcf are the maintainer's: a wrong edit there re-splits the tree and
invalidates every installed unit, so a config defect is journaled with the exact proposed
line and never applied.

    python3 tools/dtk_diff.py                  # iterate, print the inventory
    python3 tools/dtk_diff.py --report         # iterate and store the rows in project.db
    python3 tools/dtk_diff.py --max-iter 50    # a cheaper first look

Classes (from dtk's own message fragments in the binary):
    missing_symbol      `Expected to find symbol S (type T, size 0xS) at 0xA` - absent
    wrong_address       the same record plus `Instead, found ...` - the address holds another
    wrong_size          `Size mismatch for S (type T): Expected 0xS, found 0xS`
    mismatch            `Data mismatch for S (type T, size 0xS)` - bytes differ
    section_not_found   `Failed to find section containing address 0x0 in file U` (WARN)
    unclassified        anything this driver has not seen; never silently dropped

Bound: --max-iter (default 5000) or --budget (default 900 s). A run measured 0.066 s, so the
iteration bound is the cheap one; the budget only catches a pathological ELF.
"""
from __future__ import annotations

import argparse
import json
import re
import shutil
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01"
DTK = ROOT / "build" / "tools" / "bin" / "dtk"
ELF = ROOT / "build" / "GF7E01" / "main.elf"
BUILD_CONFIG = ROOT / "build" / "GF7E01" / "config.json"
DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_dtkdiff"

DEFAULT_MAX_ITER = 5000
DEFAULT_BUDGET_S = 900.0

ANSI = re.compile(r"\x1b\[[0-9;]*m")

# dtk colours and prefixes each line as ` INFO`, ` WARN`, `ERROR`. The message text after the
# prefix is the only thing parsed; the fragments below are the literal strings in the binary.
RE_MISSING = re.compile(r"Expected to find symbol (.*?) \(type ([A-Za-z]+), size 0x([0-9A-Fa-f]+)\) at 0x([0-9A-Fa-f]+)")
RE_INSTEAD = re.compile(r"Instead, found (.*?) \(type ([A-Za-z]+), size 0x([0-9A-Fa-f]+)\)")
RE_SIZE = re.compile(r"Size mismatch for (.*?) \(type ([A-Za-z]+)\)(?: at 0x([0-9A-Fa-f]+))?: Expected 0x([0-9A-Fa-f]+), found 0x([0-9A-Fa-f]+)")
RE_DATA = re.compile(r"Data mismatch for (.*?) \(type ([A-Za-z]+), size 0x([0-9A-Fa-f]+)\)(?: at 0x([0-9A-Fa-f]+))?")
RE_SECTION = re.compile(r"Failed to find section containing address 0x([0-9A-Fa-f]+) in file (.*)")
RE_NOT_IN_ELF = re.compile(r"Symbol not in linked ELF: (.*?) \(type ([A-Za-z]+), size 0x([0-9A-Fa-f]+)\)")
RE_AT_FOUND = re.compile(r"At 0x([0-9A-Fa-f]+), found: (.*?) \(type ([A-Za-z]+), size 0x([0-9A-Fa-f]+)\)")

RE_SYMBOL_LINE = re.compile(r"^(\S+) = \.([A-Za-z0-9_.]+):0x([0-9A-Fa-f]+);(.*)$")
RE_SPLIT_HEAD = re.compile(r"^(\S+):\s*$")
RE_SPLIT_SEC = re.compile(r"^\t(\S+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)")
RE_AUTO_UNIT = re.compile(r"^auto_(?:fn_)?[0-9]+_([0-9A-Fa-f]{8})_(text|data|sdata|sdata2|rodata)$")

CLASSES = ("missing_symbol", "wrong_address", "wrong_size", "mismatch",
           "section_not_found", "unclassified")


# --------------------------------------------------------------------------- config copy

def _module_files(kind: str) -> dict[str, Path]:
    """{module: symbols.txt or splits.txt} for main and every REL module."""
    out = {"main": CONF / f"{kind}.txt"}
    for path in sorted(CONF.glob(f"*/{kind}.txt")):
        out[path.parent.name] = path
    return {m: p for m, p in out.items() if p.is_file()}


def prepare_scratch() -> Path:
    """A config tree of our own: same files, one directory down, never the maintainer's.

    config.yml resolves `symbols:`/`splits:` as paths relative to the working directory, so
    the copy is addressed by a rewritten config.yml while `object_base`/`object` keep
    pointing at the real inputs. Nothing else in the tree is duplicated.
    """
    root = WORK / "config"
    root.mkdir(parents=True, exist_ok=True)
    # Mirror every file and subdirectory of the config (symbols/splits per module, the json
    # manifests dtk does not read, ldscript fragments if any). rsync semantics, no symlinks.
    target = root / "GF7E01"
    if target.exists():
        shutil.rmtree(target)
    shutil.copytree(CONF, target)
    lines = []
    for line in (CONF / "config.yml").read_text().splitlines():
        match = re.match(r"^(\s*)(symbols|splits):\s*(\S+)\s*$", line)
        if match:
            indent, key, path = match.groups()
            lines.append(f"{indent}{key}: {_copy_path(path)}")
        else:
            lines.append(line)
    config = root / "config.yml"
    config.write_text("\n".join(lines) + "\n")
    return config


def _copy_path(original: str) -> str:
    """`config/GF7E01/m4/symbols.txt` -> `scratch/work/w_dtkdiff/config/GF7E01/m4/symbols.txt`.

    config.yml names paths relative to the repository root (dtk resolves them against the
    working directory), so the relative form is anchored here before it is rebased. A path
    outside `config/GF7E01` (there is none in this tree, but a future entry could name one)
    is copied under the scratch root by its basename.
    """
    p = Path(original)
    if not p.is_absolute():
        p = ROOT / p
    try:
        rel = p.relative_to(CONF)
    except ValueError:
        rel = Path(p.name)
    return str((Path("scratch") / "work" / "w_dtkdiff" / "config" / "GF7E01" / rel).as_posix())


def scratch_symbols(module: str) -> Path:
    base = WORK / "config" / "GF7E01"
    return base / ("symbols.txt" if module == "main" else f"{module}/symbols.txt")


# ------------------------------------------------------------------------- symbol tables

def read_symbols(module: str, scratch: bool = True) -> dict[str, dict]:
    """{name: {module, section, address, size, type, line}} from one symbols.txt.

    `scratch=False` reads the maintainer's config - the inventory must describe the tree as
    it is, not the copy this driver has been deleting blockers from.
    """
    base = (WORK / "config" / "GF7E01") if scratch else CONF
    path = base / ("symbols.txt" if module == "main" else f"{module}/symbols.txt")
    if not path.is_file():
        path = CONF / ("symbols.txt" if module == "main" else f"{module}/symbols.txt")
    out: dict[str, dict] = {}
    if not path.is_file():
        return out
    for index, line in enumerate(path.read_text().splitlines()):
        match = RE_SYMBOL_LINE.match(line)
        if not match:
            continue
        name, section, addr, rest = match.groups()
        size = re.search(r"size:0x([0-9A-Fa-f]+)", rest)
        kind = re.search(r"type:(\w+)", rest)
        out[name] = {
            "module": module,
            "section": section,
            "address": int(addr, 16),
            "size": int(size.group(1), 16) if size else 0,
            "type": kind.group(1) if kind else "unknown",
            "line": index,
        }
    return out


def all_symbols(scratch: bool = True) -> dict[str, list[dict]]:
    table: dict[str, list[dict]] = {}
    for module in _module_files("symbols"):
        for name, row in read_symbols(module, scratch=scratch).items():
            table.setdefault(name, []).append(row)
    return table


def unit_ranges() -> list[dict]:
    """Every unit's (module, section, start, end), from splits.txt plus the unit names.

    splits.txt is the authority, but it has holes where a unit was removed and the objects
    were kept: `auto_07_802624C0_data` (0x802624C0..0x80263DA8) is linked and matched while
    no split mentions it, because build/GF7E01/config.json is only regenerated on a dtk
    version change and still orders it. A symbol inside such a hole still has an owner, and
    it is named by the unit itself: `auto_<n>_<hexaddr>_<section>` / `auto_fn_<hexaddr>_text`
    carry their section and start address, and config.json carries the size.
    """
    ranges: list[dict] = []
    covered: dict[tuple[str, str], list[tuple[int, int]]] = {}
    for module, path in _module_files("splits").items():
        unit = None
        for line in path.read_text().splitlines():
            head = RE_SPLIT_HEAD.match(line)
            if head:
                unit = head.group(1)
                continue
            sec = RE_SPLIT_SEC.match(line)
            if sec and unit:
                section, start, end = sec.group(1), int(sec.group(2), 16), int(sec.group(3), 16)
                if section.startswith("."):
                    section = section[1:]
                ranges.append({"unit": unit, "module": module, "section": section,
                               "start": start, "end": end})
                covered.setdefault((module, section), []).append((start, end))
    if not BUILD_CONFIG.is_file():
        return ranges
    config = json.loads(BUILD_CONFIG.read_text())
    modules = [("main", config), *[(m["name"], m) for m in config.get("modules", [])
                                   if isinstance(m, dict) and "name" in m]]
    for module, block in modules:
        for row in block.get("units", []):
            match = RE_AUTO_UNIT.match(row.get("name", ""))
            if not match:
                continue
            start = int(match.group(1), 16)
            section = "text" if match.group(2) == "text" else match.group(2)
            size = row.get("code_size") if section == "text" else row.get("data_size")
            if not size:
                continue
            end = start + int(size)
            if any(s <= start and end <= e for s, e in covered.get((module, section), [])):
                continue
            ranges.append({"unit": row["name"], "module": module, "section": section,
                           "start": start, "end": end, "from": "config.json name"})
    return ranges


def owner(module: str, section: str, address: int, ranges: list[dict]) -> dict | None:
    best = None
    for row in ranges:
        if row["module"] != module or row["section"].lstrip(".") != section.lstrip("."):
            continue
        if row["start"] <= address < row["end"]:
            if best is None or row["end"] < best["end"]:
                best = row
    return best


# ------------------------------------------------------------------------------ the loop

def run_diff(config: Path, timeout: float = 300.0) -> dict:
    proc = subprocess.run(
        [str(DTK), "dol", "diff", str(config), str(ELF)],
        cwd=str(ROOT), capture_output=True, text=True, timeout=timeout,
        env={"PATH": "/usr/bin:/bin", "NO_COLOR": "1", "HOME": str(ROOT / "build" / "scratch")},
    )
    return {"rc": proc.returncode,
            "lines": [ANSI.sub("", l).rstrip() for l in (proc.stdout + proc.stderr).splitlines()]}


def parse(lines: list[str]) -> list[dict]:
    """Classify dtk's output. A continuation line belongs to the record above it."""
    records: list[dict] = []
    for line in lines:
        body = re.sub(r"^\s*(INFO|WARN|ERROR|DEBUG|TRACE)\s+", "", line).strip()
        level = "error" if "ERROR" in line[:8] else ("warn" if "WARN" in line[:8] else "info")
        missing = RE_MISSING.search(body)
        if missing:
            name, kind, size, addr = missing.groups()
            records.append({"class": "missing_symbol", "symbol": name, "type": kind,
                            "size": int(size, 16), "address": int(addr, 16),
                            "fatal": True, "level": level, "detail": ""})
            continue
        instead = RE_INSTEAD.search(body)
        if instead and records:
            name, kind, size = instead.groups()
            records[-1]["class"] = "wrong_address"
            records[-1]["detail"] += f" Instead, found {name} (type {kind}, size 0x{int(size,16):X})"
            continue
        at_found = RE_AT_FOUND.search(body)
        if at_found and records:
            # dtk's second spelling of "the address holds something else": `At 0x8038AAC0,
            # found: lbl_8038AAC4 (type Object, size 0x4)`. It follows a Size mismatch for the
            # same symbol, so the record is a wrong_address: the config's symbol is absent and
            # the address is occupied by its neighbour.
            addr, name, kind, size = at_found.groups()
            records[-1]["class"] = "wrong_address"
            records[-1]["address"] = records[-1].get("address") or int(addr, 16)
            records[-1]["detail"] += f" At 0x{int(addr,16):X}, found: {name} (type {kind}, size 0x{int(size,16):X})"
            continue
        size = RE_SIZE.search(body)
        if size:
            name, kind, addr, want, got = size.groups()
            records.append({"class": "wrong_size", "symbol": name, "type": kind,
                            "size": int(want, 16), "found_size": int(got, 16),
                            "address": int(addr, 16) if addr else None,
                            "fatal": True, "level": level, "detail": body})
            continue
        data = RE_DATA.search(body)
        if data:
            name, kind, declared, addr = data.groups()
            records.append({"class": "mismatch", "symbol": name, "type": kind,
                            "size": int(declared, 16),
                            "address": int(addr, 16) if addr else None,
                            "fatal": True, "level": level, "detail": body})
            continue
        not_in = RE_NOT_IN_ELF.search(body)
        if not_in:
            name, kind, declared = not_in.groups()
            records.append({"class": "missing_symbol", "symbol": name, "type": kind,
                            "size": int(declared, 16), "address": None,
                            "fatal": True, "level": level, "detail": body})
            continue
        section = RE_SECTION.search(body)
        if section:
            records.append({"class": "section_not_found", "symbol": section.group(2),
                            "type": "section", "size": 0,
                            "address": int(section.group(1), 16), "fatal": False,
                            "level": level, "detail": body})
            continue
        if body.startswith("Loading ") or not body:
            continue
        if records and body.startswith(("Original:", "Linked:", "Expected:", ", found",
                                        "Instead,", "Expected ")):
            records[-1]["detail"] += " " + body
            continue
        if records and line.startswith(("\t", " ")):
            records[-1]["detail"] += " " + body
            continue
        if level in ("error", "warn"):
            records.append({"class": "unclassified", "symbol": body[:160], "type": "?",
                            "size": 0, "address": None, "fatal": level == "error",
                            "level": level, "detail": body})
    return records


def neutralise(record: dict, symbols: dict[str, list[dict]]) -> str:
    """Delete the blocking symbol from the scratch config. Returns '' or why it failed."""
    name = record.get("symbol") or ""
    rows = symbols.get(name) or []
    if not rows:
        return f"no symbols.txt declares {name!r}"
    row = rows[0]
    if len(rows) > 1 and record.get("address") is not None:
        row = min(rows, key=lambda r: abs(r["address"] - (record["address"] or 0)))
    path = scratch_symbols(row["module"])
    text = path.read_text().splitlines()
    kept = []
    removed = 0
    for line in text:
        match = RE_SYMBOL_LINE.match(line)
        if match and match.group(1) == name:
            removed += 1
            continue
        kept.append(line)
    if not removed:
        return f"symbol {name!r} not on its own line in {path}"
    path.write_text("\n".join(kept) + "\n")
    return ""


def iterate(config: Path, max_iter: int, budget: float, verbose: bool = False) -> dict:
    """Run dtk, record the blocker, remove it from the copy, run again. Bounded."""
    started = time.time()
    symbols = all_symbols()
    findings: list[dict] = []
    warnings: dict[str, dict] = {}
    seen: set[tuple] = set()
    converged = False
    stop_reason = "max-iter"
    iterations = 0
    max_seconds = 0.0
    raw: list[list[str]] = []
    while iterations < max_iter:
        if time.time() - started > budget:
            stop_reason = "budget"
            break
        t0 = time.time()
        run = run_diff(config)
        max_seconds = max(max_seconds, time.time() - t0)
        iterations += 1
        if verbose:
            raw.append(run["lines"])
        records = parse(run["lines"])
        for rec in records:
            if not rec["fatal"]:
                warnings.setdefault(rec["symbol"], rec)
        fatal = [r for r in records if r["fatal"]]
        if not fatal:
            converged = run["rc"] == 0
            stop_reason = "converged" if converged else "clean-but-nonzero"
            break
        blocked = False
        for rec in fatal:
            key = (rec["class"], rec["symbol"], rec.get("address"))
            if key not in seen:
                seen.add(key)
                findings.append(rec)
            why = neutralise(rec, symbols)
            if why:
                findings[-1]["neutralise_error"] = why
                stop_reason = f"cannot-neutralise: {why}"
                blocked = True
                break
            symbols = all_symbols()          # the copy changed; re-read what remains
            if verbose:
                print(f"  [{iterations}] {rec['class']:18s} {rec['symbol']}")
        if blocked:
            break
    else:
        stop_reason = "max-iter"
    return {
        "iterations": iterations,
        "converged": converged,
        "stop_reason": stop_reason,
        "seconds": round(time.time() - started, 1),
        "slowest_run_s": round(max_seconds, 2),
        "findings": findings,
        "warnings": list(warnings.values()),
        "ranges": unit_ranges(),
        "raw": raw,
    }


# -------------------------------------------------------------------------------- report

SCHEMA = """
create table if not exists dtk_diff_symbol (
  symbol      text not null,
  module      text not null,
  section     text,
  address     integer,
  size        integer,
  class       text not null,
  unit        text,
  unit_status text,
  detail      text,
  ts          real not null,
  primary key (symbol, module, class)
);
create table if not exists w_dtkdiff_tool (
  ts                   real not null,
  tool                 text not null,
  command_exactly_as_run text,
  input                text,
  expected             text,
  observed             text,
  why_it_matters       text,
  workaround_you_used  text,
  units_blocked        text,
  bytes_blocked        integer,
  severity             text
);
"""


def _unit_status(conn: sqlite3.Connection, module: str, unit: str) -> str | None:
    row = conn.execute("select status from unit where module=? and name=?",
                       (module, unit)).fetchone()
    return row[0] if row else None


def resolve(record: dict, symbols: dict[str, list[dict]], ranges: list[dict]) -> dict:
    """Attach module/section/address/unit/unit_status to one dtk record."""
    name = record.get("symbol") or ""
    rows = symbols.get(name) or []
    address = record.get("address")
    if rows:
        row = rows[0]
        if address is not None and len(rows) > 1:
            row = min(rows, key=lambda r: abs(r["address"] - address))
        module, section, address = row["module"], row["section"], row["address"]
        size = record.get("size") or row["size"]
        type_name = record.get("type") or row["type"]
    else:
        # A section warning names a unit, not a symbol; a symbol we cannot place keeps the
        # address dtk printed and no module of its own.
        module, section, size, type_name = None, None, record.get("size") or 0, record.get("type")
    if record["class"] == "section_not_found":
        unit = name
        module = "main"
        address = record.get("address")
    else:
        unit = (owner(module, section, address, ranges) or {}).get("unit") if (
            module and section and address is not None) else None
    return {"symbol": name, "module": module or "?", "section": section,
            "address": address, "size": size,
            "class": record["class"], "unit": unit,
            "type": type_name, "detail": record.get("detail", "")}


def report(result: dict, write: bool) -> dict:
    symbols = all_symbols(scratch=False)   # the tree as it is, not the depleted copy
    ranges = result["ranges"]
    rows = [resolve(rec, symbols, ranges) for rec in result["findings"]]
    rows += [resolve(rec, symbols, ranges) for rec in result["warnings"]]
    merged: dict[tuple, dict] = {}
    for row in rows:
        merged.setdefault((row["symbol"], row["module"], row["class"]), row)
    rows = list(merged.values())
    if write:
        DB.parent.mkdir(parents=True, exist_ok=True)
        conn = sqlite3.connect(DB)
        conn.executescript(SCHEMA)
        now = time.time()
        # The table is the inventory of *this* run: a symbol repaired since the last run must
        # disappear, so a stale row cannot inflate the count in the delivery.
        conn.execute("delete from dtk_diff_symbol")
        for row in rows:
            conn.execute(
                "insert or replace into dtk_diff_symbol "
                "(symbol, module, section, address, size, class, unit, unit_status, detail, ts) "
                "values (?,?,?,?,?,?,?,?,?,?)",
                (row["symbol"], row["module"], row["section"], row["address"], row["size"],
                 row["class"], row["unit"],
                 _unit_status(conn, row["module"], row["unit"]) if row["unit"] else None,
                 row["detail"], now),
            )
        conn.commit()
        conn.close()
    by_class: dict[str, int] = {}
    for row in rows:
        by_class[row["class"]] = by_class.get(row["class"], 0) + 1
    return {"rows": rows, "by_class": by_class,
            "unclassified": by_class.get("unclassified", 0),
            "total_rows": len(rows)}


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Iterate dtk dol diff into a symbol inventory.")
    parser.add_argument("--report", action="store_true", help="store the inventory in project.db")
    parser.add_argument("--max-iter", type=int, default=DEFAULT_MAX_ITER)
    parser.add_argument("--budget", type=float, default=DEFAULT_BUDGET_S,
                        help="wall-clock seconds for the iteration (default 900)")
    parser.add_argument("--verbose", action="store_true")
    parser.add_argument("--json", action="store_true", help="print the inventory as JSON")
    args = parser.parse_args(argv)

    if not DTK.is_file():
        raise SystemExit(f"dtk is not built: {DTK}")
    if not ELF.is_file():
        raise SystemExit(f"no linked ELF: {ELF}")
    config = prepare_scratch()
    result = iterate(config, args.max_iter, args.budget, verbose=args.verbose)
    rep = report(result, write=args.report)
    summary = {
        "iterations": result["iterations"],
        "converged": result["converged"],
        "stop_reason": result["stop_reason"],
        "seconds": result["seconds"],
        "slowest_run_s": result["slowest_run_s"],
        "by_class": rep["by_class"],
        "unclassified": rep["unclassified"],
        "rows": rep["rows"],
    }
    if args.json:
        print(json.dumps(summary, indent=1, default=str))
        return 0
    print(f"dtk dol diff: {result['iterations']} run(s), {result['seconds']} s, "
          f"slowest {result['slowest_run_s']} s")
    print(f"stop: {result['stop_reason']}   converged: {result['converged']}")
    print(f"records: {rep['total_rows']}   unclassified: {rep['unclassified']}")
    for cls in CLASSES:
        if cls in rep["by_class"]:
            print(f"  {cls:20s} {rep['by_class'][cls]:5d}")
    for row in sorted(rep["rows"], key=lambda r: (r["class"], -(r["address"] or 0))):
        addr = f"0x{row['address']:08X}" if row["address"] is not None else "        -"
        size = f"0x{row['size']:X}" if row["size"] else "-"
        print(f"  {row['class']:18s} {addr} {row['module']:5s} {size:>6s} "
              f"{row['symbol'][:48]:48s} {row['unit'] or '-'}")
    if args.report:
        print(f"stored in {DB.relative_to(ROOT)} table dtk_diff_symbol")
    return 0


if __name__ == "__main__":
    sys.exit(main())
