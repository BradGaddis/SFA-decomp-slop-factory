#!/usr/bin/env python3
"""Census of split units that hold more than one function.

A split range is the granularity at which everything downstream works: the score,
the source install and the match are per unit, so a range that holds several
functions can never be scored, and every function inside it is invisible. dtk
falls back to a whole section range when its own analysis cannot find the
boundary; those units come out named `auto_*`, `lbl_*` or `pad_*` and are usually
the largest unmatched units in their module.

Two evidences are measured, cheapest first:

  symbols   every `type:function` symbol of the module's symbols.txt that lies
            wholly inside the range. More than one is a proven collapse: the
            split can be repaired from symbols.txt alone, with no guess.
  prologue  when the symbol table has no function entries, the generated asm is
            scanned for further function entries - a `stwu r1, -N(r1)` that is
            not the unit's first instruction and that is preceded by `blr` or an
            unconditional `b`. This is heuristic and never auto-split: it tells
            the wave where to look, not what to name.

Every row is stored in the project database (table `split_census`), because the
census is the queue the split repair works from. Nothing is written to splits.txt
here; `tools/split_collapsed.py` does that edit.

    python3 tools/split_census.py --refresh
    python3 tools/split_census.py --report
    python3 tools/split_census.py --report --module main --evidence symbols
    python3 tools/split_census.py --report --json
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01"
BUILD = ROOT / "build" / "GF7E01"
DB = ROOT / "scratch" / "data" / "project.db"
SRC = ROOT / "src" / "GF7E01"

SYM_RE = re.compile(r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);\s*//(.*)$")
SIZE_RE = re.compile(r"size:0x([0-9A-Fa-f]+)")
UNIT_RE = re.compile(r"^(\S+):$")
RANGE_RE = re.compile(r"^\t(\.?\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)\s*$")
INS_RE = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8}  (.*?) \*/\t(.*)$")

SCHEMA = """
CREATE TABLE IF NOT EXISTS split_census (
    module TEXT NOT NULL,
    unit TEXT NOT NULL,
    section TEXT NOT NULL,
    start INTEGER NOT NULL,
    end INTEGER NOT NULL,
    bytes INTEGER NOT NULL,
    funcs INTEGER NOT NULL,
    func_bytes INTEGER NOT NULL,
    gap_bytes INTEGER NOT NULL,
    tileable INTEGER NOT NULL,
    evidence TEXT NOT NULL,
    detail TEXT NOT NULL,
    source TEXT,
    measured_at INTEGER NOT NULL,
    PRIMARY KEY (module, unit, section)
);
CREATE TABLE IF NOT EXISTS split_exposed (
    module TEXT NOT NULL,
    region TEXT NOT NULL,
    func TEXT NOT NULL,
    address INTEGER NOT NULL,
    size INTEGER NOT NULL,
    tileable INTEGER NOT NULL,
    status TEXT NOT NULL,
    match_pct REAL NOT NULL,
    c_path TEXT,
    measured_at INTEGER NOT NULL,
    PRIMARY KEY (module, func)
);
"""


def modules() -> list[tuple[str, Path]]:
    out = [("main", CONF)]
    for d in sorted(CONF.iterdir()):
        if d.is_dir() and (d / "splits.txt").is_file():
            out.append((d.name, d))
    return out


def symbols(path: Path) -> list[dict]:
    """Function symbols of one module, address-sorted."""
    out = []
    if not path.is_file():
        return out
    for line in path.read_text().splitlines():
        m = SYM_RE.match(line.strip())
        if not m or "type:function" not in m.group(4):
            continue
        size = SIZE_RE.search(m.group(4))
        if not size:
            continue
        n = int(size.group(1), 16)
        if n <= 0:
            continue
        out.append({"name": m.group(1), "section": m.group(2),
                    "start": int(m.group(3), 16), "end": int(m.group(3), 16) + n,
                    "size": n})
    out.sort(key=lambda f: f["start"])
    return out


def units(path: Path) -> list[dict]:
    """[{name, at, ranges: [(line_index, section, start, end)]}]"""
    out: list[dict] = []
    cur = None
    for i, line in enumerate(path.read_text().split("\n")):
        m = UNIT_RE.match(line)
        if m:
            cur = {"name": m.group(1), "at": i, "ranges": []}
            out.append(cur)
            continue
        r = RANGE_RE.match(line)
        if r and cur is not None:
            cur["ranges"].append((i, r.group(1), int(r.group(2), 16), int(r.group(3), 16)))
    return out


def prologue_entries(module: str, unit: str) -> list[int]:
    """Candidate function entries inside one unit's generated asm.

    A new function starts where the compiler restarts the stack frame and the
    preceding instruction cannot fall into it. `stwu r1, -N(r1)` or `mflr r0`
    after a `blr`/`b` is that shape; the unit's own first instruction is not an
    interior entry.
    """
    path = BUILD / module / "asm" / f"{unit}.s"
    if not path.is_file():
        return []
    ins: list[tuple[int, str]] = []
    for line in path.read_text(errors="replace").splitlines():
        m = INS_RE.match(line)
        if m:
            ins.append((int(m.group(1), 16), m.group(3).strip()))
    starts = []
    for i, (addr, text) in enumerate(ins):
        if i == 0:
            continue
        prev = ins[i - 1][1]
        if not (prev == "blr" or (prev.startswith("b ") and not prev.startswith("bl"))):
            continue
        if re.match(r"^stwu\s+r1, -", text) or text.startswith("mflr r0") \
                or text.startswith("bl _savegpr_"):
            starts.append(addr)
    return starts


def measure(module: str, conf: Path) -> list[dict]:
    syms = symbols(conf / "symbols.txt")
    rows = []
    for unit in units(conf / "splits.txt"):
        for _, section, start, end in unit["ranges"]:
            if section != ".text" or end <= start:
                continue
            inside = [f for f in syms
                      if f["section"] == "text" and start <= f["start"] and f["end"] <= end]
            evidence, detail, per_func = "", [], [f["name"] for f in inside]
            if len(inside) > 1:
                evidence = "symbols"
                detail = [{"name": f["name"], "start": f["start"], "end": f["end"]} for f in inside]
            else:
                extra = prologue_entries(module, unit["name"])
                if len(extra) > 1:
                    evidence = "prologue"
                    detail = [{"name": None, "start": a, "end": None} for a in extra]
                    per_func = []
            if not evidence:
                continue
            func_bytes = sum(f["size"] for f in inside) if evidence == "symbols" else 0
            tileable = 0
            if evidence == "symbols":
                # exact tiling: first starts at range start, each ends where the next
                # begins, last ends at range end.
                tileable = int(inside[0]["start"] == start and inside[-1]["end"] == end
                               and all(a["end"] == b["start"] for a, b in zip(inside, inside[1:])))
            src = SRC / ("" if module == "main" else module)
            has = next((str(p.relative_to(ROOT)) for ext in (".c", ".cp")
                        for p in (src / f"{unit['name']}{ext}",)
                        if p.is_file()), "")
            rows.append({"module": module, "unit": unit["name"], "section": section,
                         "start": start, "end": end, "bytes": end - start,
                         "funcs": len(inside) if evidence == "symbols" else len(detail),
                         "func_bytes": func_bytes, "gap_bytes": (end - start) - func_bytes,
                         "tileable": tileable, "evidence": evidence,
                         "detail": json.dumps(detail), "source": has})
    return rows


def refresh(db_path: Path) -> list[dict]:
    import time
    rows: list[dict] = []
    for module, conf in modules():
        rows.extend(measure(module, conf))
    db = sqlite3.connect(db_path)
    # A schema change must not leave an old-shaped table behind; this is a
    # measurement, and `split_exposed` is the frozen record of a repair's targets.
    db.execute("DROP TABLE IF EXISTS split_census")
    db.executescript(SCHEMA)
    db.execute("DELETE FROM split_census")
    now = int(time.time())
    db.executemany(
        "INSERT OR REPLACE INTO split_census (module,unit,section,start,end,bytes,funcs,"
        "func_bytes,gap_bytes,tileable,evidence,detail,source,measured_at) "
        "VALUES (:module,:unit,:section,:start,:end,:bytes,:funcs,:func_bytes,"
        ":gap_bytes,:tileable,:evidence,:detail,:source,%d)" % now, rows)
    db.commit()
    db.close()
    return rows


def exposed_rows(rows: list[dict], db_path: Path) -> list[dict]:
    """State of every function that a collapsed region was hiding.

    The census is the pre-repair measurement, so each function is looked up in the
    live unit/function tables: after the repair its own unit row carries the size,
    status and source. A function that has no unit row yet is reported as `asm`
    with the symbol size, which is exactly the work the split just exposed.
    """
    db = sqlite3.connect(db_path)
    db.executescript(SCHEMA)
    unit = {(r[0], r[1]): r[2:] for r in db.execute(
        "SELECT module, name, status, match_pct, c_path, text_size FROM unit")}
    out = []
    for r in rows:
        if r["evidence"] != "symbols":
            continue
        for f in json.loads(r["detail"]):
            m, name = r["module"], f["name"]
            row = unit.get((m, name))
            status, pct, path, tsize = row if row else ("asm", 0.0, None, 0)
            out.append({"module": m, "region": r["unit"], "func": name,
                        "address": f["start"], "size": f["end"] - f["start"],
                        "tileable": r["tileable"],
                        "status": status if name != r["unit"] else "region",
                        "match_pct": pct, "c_path": path})
    db.close()
    return out


def store_exposed(rows: list[dict], db_path: Path) -> None:
    import time
    db = sqlite3.connect(db_path)
    db.executescript(SCHEMA)
    now = int(time.time())
    db.executemany(
        "INSERT OR REPLACE INTO split_exposed (module,region,func,address,size,tileable,"
        "status,match_pct,c_path,measured_at) VALUES (:module,:region,:func,:address,"
        ":size,:tileable,:status,:match_pct,:c_path,%d)" % now, rows)
    db.commit()
    db.close()


def report_exposed(rows: list[dict]) -> None:
    by_mod: dict[str, list[dict]] = {}
    for r in rows:
        by_mod.setdefault(r["module"], []).append(r)
    bands = ((0, 64), (65, 256), (257, 1024), (1025, 1 << 30))
    for mod in sorted(by_mod, key=lambda m: -sum(r["size"] for r in by_mod[m])):
        rs = by_mod[mod]
        print(f"\n{mod}: {len(rs)} functions, {sum(r['size'] for r in rs)} B")
        for lo, hi in bands:
            band = [r for r in rs if lo <= r["size"] <= hi]
            if band:
                print(f"  {lo:>4}-{hi if hi < 1 << 30 else '+':<5} B: {len(band):>3} funcs, "
                      f"{sum(r['size'] for r in band):>5} B")
        states: dict[str, int] = {}
        for r in rs:
            states[r["status"]] = states.get(r["status"], 0) + 1
        print("  status: " + ", ".join(f"{k}={v}" for k, v in sorted(states.items())))
        best = sorted((r for r in rs if r["match_pct"]), key=lambda r: -r["match_pct"])[:5]
        if best:
            print("  best prior: " + ", ".join(f"{r['func']} {r['match_pct']:.2f}%" for r in best))


def state_rows(db_path: Path, module: str | None = None) -> list[dict]:
    """Refresh the recorded exposed set against the live unit/function tables."""
    db = sqlite3.connect(db_path)
    db.executescript(SCHEMA)
    cols = ("module", "region", "func", "address", "size", "tileable")
    rows = [dict(zip(cols, r)) for r in db.execute(
        "SELECT module,region,func,address,size,tileable FROM split_exposed "
        "ORDER BY module,address")]
    for r in rows:
        u = db.execute("SELECT status,match_pct,c_path FROM unit WHERE module=? AND name=?",
                       (r["module"], r["func"])).fetchone()
        if u:
            r["status"], r["match_pct"], r["c_path"] = u
        else:
            f = db.execute("SELECT status,match_pct FROM function WHERE module=? AND name=?",
                           (r["module"], r["func"])).fetchone()
            r["status"] = f[0] if f else "not-in-db"
            r["match_pct"], r["c_path"] = (f[1] if f else 0.0), None
    if module:
        rows = [r for r in rows if r["module"] == module]
    db.close()
    return rows


def report(rows: list[dict], module: str | None, evidence: str | None) -> None:
    if module:
        rows = [r for r in rows if r["module"] == module]
    if evidence:
        rows = [r for r in rows if r["evidence"] == evidence]
    if not rows:
        print("no collapsed split regions")
        return
    by_mod: dict[str, list[dict]] = {}
    for r in rows:
        by_mod.setdefault(r["module"], []).append(r)
    total = sum(r["bytes"] for r in rows)
    print(f"{len(rows)} collapsed .text regions, {total} B, "
          f"{sum(r['funcs'] for r in rows)} known functions")
    for mod in sorted(by_mod, key=lambda m: -sum(r["bytes"] for r in by_mod[m])):
        rs = by_mod[mod]
        sym = [r for r in rs if r["evidence"] == "symbols"]
        print(f"\n{mod}: {len(rs)} regions, {sum(r['bytes'] for r in rs)} B, "
              f"{sum(r['funcs'] for r in rs)} functions "
              f"({len(sym)} symbol-proven, {sum(r['bytes'] for r in sym)} B tileable="
              f"{sum(1 for r in sym if r['tileable'])}/{len(sym)})")
        for r in sorted(rs, key=lambda r: -r["bytes"]):
            names = [d["name"] for d in json.loads(r["detail"]) if d["name"]]
            tag = "T" if r["tileable"] else f"gap:{r['gap_bytes']}"
            kind = "TU" if r["source"] else tag
            print(f"  {r['unit']:<28} 0x{r['start']:08X}..0x{r['end']:08X} "
                  f"{r['bytes']:>6}B n={r['funcs']:<3} {r['evidence']:<9} {kind:<10}"
                  f" {', '.join(names[:4])}{' ...' if len(names) > 4 else ''}")


def load(db_path: Path) -> list[dict]:
    db = sqlite3.connect(db_path)
    try:
        rows = db.execute("SELECT module,unit,section,start,end,bytes,funcs,func_bytes,"
                          "gap_bytes,tileable,evidence,detail,source FROM split_census").fetchall()
    except sqlite3.OperationalError:
        return []
    cols = ("module", "unit", "section", "start", "end", "bytes", "funcs", "func_bytes",
            "gap_bytes", "tileable", "evidence", "detail", "source")
    db.close()
    return [dict(zip(cols, r)) for r in rows]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--refresh", action="store_true", help="remeasure and store in the database")
    ap.add_argument("--report", action="store_true", help="print the stored census")
    ap.add_argument("--module")
    ap.add_argument("--evidence", choices=("symbols", "prologue"))
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--exposed", action="store_true",
                    help="state of every function the collapsed regions were hiding")
    ap.add_argument("--state", action="store_true",
                    help="re-read the recorded exposed set against the live database")
    args = ap.parse_args(argv)
    rows = refresh(DB) if (args.refresh or not (args.report or args.exposed or args.state)) else load(DB)
    if not rows:
        sys.exit("census empty: run --refresh")
    if args.state:
        report_exposed(state_rows(DB, args.module))
        return 0
    if args.exposed:
        live = exposed_rows(rows, DB)
        if args.module:
            live = [r for r in live if r["module"] == args.module]
        store_exposed(live, DB)
        report_exposed(live)
        return 0
    if args.json:
        if args.module:
            rows = [r for r in rows if r["module"] == args.module]
        if args.evidence:
            rows = [r for r in rows if r["evidence"] == args.evidence]
        print(json.dumps(rows, indent=1))
        return 0
    report(rows, args.module, args.evidence)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
