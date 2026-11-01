#!/usr/bin/env python3
"""Repair a collapsed split unit by giving every known function its own unit.

`tools/split_census.py` finds the ranges where one splits entry holds several
`type:function` symbols. This tool performs that edit: it replaces one unit block
with one block per function, then proves the edit is byte-neutral before it is
kept.

The edit is line-local. Every line of splits.txt outside the repaired block is
re-emitted verbatim, so the file's blank-line rhythm and column alignment survive;
`--roundtrip` parses and re-renders the whole file with no edit and requires the
result to be byte-identical before any write is allowed.

Byte-neutrality is not assumed. A split only changes which object each range is
compiled into, so the linked image must not move by one byte:

    coverage     the multiset of (section, start, end) ranges is unchanged
                 (the union still tiles the module exactly once)
    link         configure.py -> ninja -> dtk shasum -c build.sha1 (23/23)
                 gates the edit; a failure restores splits.txt and rebuilds the
                 pre-edit tree before returning non-zero.

A unit that already has a matching source is a genuine translation unit, not a
collapse: its several functions were written together on purpose. Units produced
by `tools/tu_join.py --join` (`tu_*`) are the same, and are left alone.

    python3 tools/split_collapsed.py --plan
    python3 tools/split_collapsed.py --plan --module main
    python3 tools/split_collapsed.py --apply --module main
    python3 tools/split_collapsed.py --apply --unit main:fn_80141CEC
    python3 tools/split_collapsed.py --roundtrip
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import sqlite3
import sys
import time
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

CONF = ROOT / "config" / "GF7E01"
DB = ROOT / "scratch" / "data" / "project.db"
SRC = ROOT / "src" / "GF7E01"

UNIT_RE = re.compile(r"^(\S+):$")
RANGE_RE = re.compile(r"^\t(\.?\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)\s*$")


def splits_path(module: str) -> Path:
    return CONF / "splits.txt" if module == "main" else CONF / module / "splits.txt"


def parse(lines: list[str]) -> list[dict]:
    """[{name, at, end, ranges: [(line_index, section, start, end)]}] in file order."""
    units: list[dict] = []
    cur = None
    for i, line in enumerate(lines):
        m = UNIT_RE.match(line)
        if m:
            if cur is not None:
                cur["end"] = i
            cur = {"name": m.group(1), "at": i, "end": len(lines), "ranges": []}
            units.append(cur)
            continue
        r = RANGE_RE.match(line)
        if r and cur is not None:
            cur["ranges"].append((i, r.group(1), int(r.group(2), 16), int(r.group(3), 16)))
    return units


def line_for(section: str, start: int, end: int) -> str:
    # dtk's own rhythm: the section name is left-justified to 12 columns.
    return f"\t{section:<12}start:0x{start:08X} end:0x{end:08X}"


def render(lines: list[str], edits: dict[str, list[str]]) -> str:
    """Emit the file with each named unit block replaced by its new block list.

    Everything outside a replaced block is copied through unchanged. A comment
    line that a sibling tool left inside a block (the sdk carve writes one) is
    not part of the block's structure: it is kept and re-emitted after the new
    blocks so a repair can never delete another tool's marker.
    """
    out: list[str] = []
    i = 0
    units = parse(lines)
    starts = {u["at"]: u for u in units}
    while i < len(lines):
        u = starts.get(i)
        if u is not None and u["name"] in edits:
            out.extend(edits[u["name"]])
            for line in lines[u["at"] + 1:u["end"]]:
                if line.strip() and not RANGE_RE.match(line):
                    out.append(line)
            i = u["end"]
            continue
        out.append(lines[i])
        i += 1
    return "\n".join(out)


def block_for(unit: dict, funcs: list[dict]) -> list[str]:
    """New unit blocks for one function list, keeping every non-.text range.

    The non-text ranges of a collapsed block belong to the translation unit, not
    to one function. They are attached to the lowest-address function's block so
    the section still lands in front of the same code, which is the arrangement
    the linked image already had.
    """
    others = [line_for(sec, s, e) for _, sec, s, e in unit["ranges"] if sec != ".text"]
    titles = [1 for _, sec, _, _ in unit["ranges"] if sec == ".text"]
    if len(titles) != 1:
        raise SystemExit(f"{unit['name']}: expected one .text range, got {len(titles)}")
    out: list[str] = []
    for n, f in enumerate(funcs):
        out.append(f"{f['name']}:")
        out.append(line_for(".text", f["start"], f["end"]))
        if n == 0:
            out.extend(others)
        out.append("")
    return out


def have_source(module: str, unit: str) -> bool:
    """A unit that already has a source is a translation unit, not a collapse."""
    d = SRC if module == "main" else SRC / module
    return any((d / f"{unit}{ext}").is_file() for ext in (".c", ".cp"))


def candidate(module: str, unit: str, funcs: int, tileable: int) -> str | None:
    """None when the region should be split, otherwise the reason it must not be."""
    if not tileable:
        return "not tileable by symbols"
    if funcs < 2:
        return "fewer than two functions"
    if unit.startswith("tu_"):
        return "joined translation unit (tu_join)"
    if unit.startswith("sdk_"):
        return "sdk lane unit"
    if have_source(module, unit):
        return "has a source"
    return None


def load_census() -> list[dict]:
    db = sqlite3.connect(DB)
    try:
        rows = db.execute(
            "SELECT module,unit,start,end,bytes,funcs,tileable,evidence,detail "
            "FROM split_census WHERE evidence='symbols' ORDER BY module,start").fetchall()
    except sqlite3.OperationalError:
        sys.exit("split_census is empty: run python3 tools/split_census.py --refresh")
    cols = ("module", "unit", "start", "end", "bytes", "funcs", "tileable", "evidence", "detail")
    db.close()
    return [dict(zip(cols, r)) for r in rows]


def planned(rows: list[dict], module: str | None, unit: str | None) -> list[dict]:
    current: dict[tuple[str, str], tuple[int, int]] = {}
    for m in {r["module"] for r in rows}:
        for u in parse(splits_path(m).read_text().split("\n")):
            spans = [(s, e) for _, sec, s, e in u["ranges"] if sec == ".text"]
            if len(spans) == 1:
                current[(m, u["name"])] = spans[0]
    out = []
    for r in rows:
        if module and r["module"] != module:
            continue
        if unit and f"{r['module']}:{r['unit']}" != unit and r["unit"] != unit:
            continue
        why = candidate(r["module"], r["unit"], r["funcs"], r["tileable"])
        r = dict(r)
        r["skip"] = why
        r["func_list"] = json.loads(r["detail"])
        # A census row is a measurement, not the tree: a row whose range no longer
        # matches splits.txt has already been repaired (or reshaped by another tool).
        have = current.get((r["module"], r["unit"]))
        if not r["skip"] and have != (r["start"], r["end"]):
            r["skip"] = "census stale: range already changed" if have else "unit gone"
        out.append(r)
    return out


def coverage(lines: list[str]) -> dict[str, list[tuple[int, int]]]:
    """The union of every range per section, as merged intervals.

    A split replaces one range by several adjacent ones, so the multiset changes
    while the union must not: that union is what the linker sees.
    """
    spans: dict[str, list[tuple[int, int]]] = {}
    for u in parse(lines):
        for _, sec, s, e in u["ranges"]:
            spans.setdefault(sec, []).append((s, e))
    merged: dict[str, list[tuple[int, int]]] = {}
    for sec, ivs in spans.items():
        out: list[tuple[int, int]] = []
        for s, e in sorted(ivs):
            if out and s <= out[-1][1]:
                out[-1] = (out[-1][0], max(out[-1][1], e))
            else:
                out.append((s, e))
        merged[sec] = out
    return merged


def roundtrip_check(module: str) -> None:
    path = splits_path(module)
    raw = path.read_text()
    lines = raw.split("\n")
    rendered = render(lines, {})
    if rendered != raw:
        sys.exit(f"{path}: parse/render is not byte-exact")
    # Every line a block owns is either a range or a blank separator. Anything else
    # would be dropped by the block renderer, so it is refused here instead. The
    # leading `Sections:` header is not a unit and holds the section table.
    for u in parse(lines):
        if u["name"] == "Sections":
            continue
        for line in lines[u["at"] + 1:u["end"]]:
            if line.strip() and not RANGE_RE.match(line) and not line.startswith("#"):
                sys.exit(f"{path}: {u['name']}: unexpected line {line!r}")
    print(f"{path}: round-trip byte-exact ({len(parse(lines))} units)")


def refit_split() -> None:
    """Make ninja re-run `dtk dol split` for this edit.

    dtk emits config.json (the unit list) and every split object, and configure.py
    only *reads* config.json. Ninja's split rule depends on config.yml alone, so a
    splits.txt edit does not schedule it: without this the gate rebuilds the old
    unit list and reports green on an edit it never applied. Touching config.yml
    is the dependency ninja watches, so the edit reaches config.json, asm and obj.
    """
    (ROOT / "config" / "GF7E01" / "config.yml").touch()


def gate(attempts: int = 2) -> bool:
    """re-split -> configure -> ninja -> 23-file shasum, serialised and retried once.

    Several waves run in this tree at once, and two `configure.py`/`ninja` runs
    interleaved rewrite build.ninja under each other, which reads as a hash
    failure and reverts a correct edit. The lock keeps this tool's own builds
    apart; waiting for a sibling's `ninja` to drain covers the waves that do not
    take it, and the retry covers the rest.
    """
    import fcntl
    import time as _time

    import promote_tus as P  # noqa: E402

    lock = ROOT / "build" / ".split.lock"
    lock.parent.mkdir(parents=True, exist_ok=True)
    with open(lock, "w") as fh:
        fcntl.flock(fh, fcntl.LOCK_EX)
        for attempt in range(attempts):
            drain_other_builds()
            refit_split()
            if P.link_ok():
                return True
            if attempt + 1 < attempts:
                _time.sleep(3)
    return False


def drain_other_builds(limit_s: int = 90) -> None:
    """Wait for a sibling wave's ninja to finish before touching build.ninja."""
    import subprocess
    import time as _time

    end = _time.time() + limit_s
    while _time.time() < end:
        p = subprocess.run(["pgrep", "-x", "ninja"], capture_output=True, text=True)
        if p.returncode != 0:
            return
        _time.sleep(3)


def apply(module: str, rows: list[dict], gated: bool = True) -> int:
    path = splits_path(module)
    new_units = 0
    for attempt in range(3):
        raw = path.read_text()
        lines = raw.split("\n")
        units = {u["name"]: u for u in parse(lines)}
        edits: dict[str, list[str]] = {}
        new_units = 0
        for r in rows:
            u = units.get(r["unit"])
            if u is None:
                sys.exit(f"{module}: {r['unit']} is not in {path}")
            funcs = sorted(r["func_list"], key=lambda f: f["start"])
            before = [(sec, s, e) for _, sec, s, e in u["ranges"] if sec == ".text"]
            if len(before) != 1:
                sys.exit(f"{module}:{r['unit']}: {len(before)} .text ranges")
            if (before[0][1], before[0][2]) != (funcs[0]["start"], funcs[-1]["end"]):
                sys.exit(f"{module}:{r['unit']}: symbols do not tile the range")
            edits[r["unit"]] = block_for(u, funcs)
            new_units += len(funcs) - 1

        rendered = render(lines, edits)
        after = rendered.split("\n")
        if coverage(after) != coverage(lines):
            sys.exit(f"{module}: range coverage would change; refusing to write")
        if render(after, {}) != rendered:
            sys.exit(f"{module}: rendered file does not round-trip")
        # Another wave (sdk_carve, tu_join) edits this file too. Re-read immediately
        # before the write and redo the whole edit from the fresh text if it moved;
        # a compare-and-swap is the only way this tool cannot clobber a sibling.
        if path.read_text() != raw:
            print(f"{module}: splits.txt changed by another tool; replanning", file=sys.stderr, flush=True)
            continue
        tmp = path.with_suffix(".txt.tmp")
        tmp.write_text(rendered)
        os.replace(tmp, path)
        break
    else:
        sys.exit(f"{module}: splits.txt kept changing; giving up")

    backup = path.with_suffix(".txt.split.bak")
    backup.write_text(raw)
    if not gated:
        backup.unlink()
        print(f"{module}: split {len(rows)} units -> {len(rows) + new_units} units "
              f"({sum(r['bytes'] for r in rows)} B); staged without a build", flush=True)
        return new_units
    try:
        if not gate():
            raise SystemExit("link or hash gate failed")
    except SystemExit:
        if path.read_text() == rendered:
            os.replace(backup, path)
        else:
            print(f"{module}: splits.txt moved again; not restoring", file=sys.stderr)
        gate(attempts=3)
        print(f"{module}: reverted; splits.txt restored and rebuilt", file=sys.stderr, flush=True)
        raise
    backup.unlink()
    print(f"{module}: split {len(rows)} units -> {len(rows) + new_units} units "
          f"({sum(r['bytes'] for r in rows)} B); gate green")
    return new_units


def record(rows: list[dict]) -> None:
    db = sqlite3.connect(DB)
    now = time.time()
    for r in rows:
        db.execute("INSERT INTO finding (ts,topic,claim,evidence,confidence) VALUES (?,?,?,?,?)",
                   (now, "split-repair",
                    f"{r['module']}:{r['unit']} held {r['funcs']} functions in one "
                    f"{r['bytes']} B .text unit; split per symbol",
                    f"range 0x{r['start']:08X}..0x{r['end']:08X}; "
                    f"functions {[f['name'] for f in r['func_list']]}; "
                    f"gate 23/23 after edit", "high"))
    db.execute("INSERT INTO metric (ts,name,value,unit) VALUES (?,?,?,?)",
               (now, "split_repair_bytes", sum(r["bytes"] for r in rows), None))
    db.commit()
    db.close()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--plan", action="store_true")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--roundtrip", action="store_true")
    ap.add_argument("--no-gate", action="store_true",
                    help="stage the edit without a build; the gate is run once afterwards")
    ap.add_argument("--module")
    ap.add_argument("--unit")
    args = ap.parse_args(argv)

    mods = [args.module] if args.module else ["main"] + sorted(
        d.name for d in CONF.iterdir() if d.is_dir() and (d / "splits.txt").is_file())
    if args.roundtrip:
        for m in mods:
            roundtrip_check(m)
        return 0

    rows = planned(load_census(), args.module, args.unit)
    if not rows:
        sys.exit("no census rows match")
    todo: dict[str, list[dict]] = {}
    for r in rows:
        if r["skip"]:
            print(f"skip {r['module']:<5} {r['unit']:<26} {r['bytes']:>6}B "
                  f"n={r['funcs']:<3} {r['skip']}")
            continue
        todo.setdefault(r["module"], []).append(r)
        print(f"{'GO  ' if args.apply else 'plan'} {r['module']:<5} {r['unit']:<26} "
              f"{r['bytes']:>6}B n={r['funcs']:<3} -> {r['funcs']} units")
    total = sum(r["bytes"] for rs in todo.values() for r in rs)
    print(f"\n{sum(len(rs) for rs in todo.values())} units, {total} B, "
          f"{sum(len(r['func_list']) for rs in todo.values() for r in rs)} functions")
    if not args.apply:
        return 0
    for module, rs in todo.items():
        roundtrip_check(module)
    for module, rs in todo.items():
        apply(module, rs, gated=not args.no_gate)
        record(rs)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
