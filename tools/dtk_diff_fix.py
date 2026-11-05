#!/usr/bin/env python3
"""Repair the data units whose source symbols do not match retail, then prove each one.

`tools/dtk_diff.py` inventories what `dtk dol diff` rejects: source blobs that swallow a
retail symbol boundary. The shape is always the same, and it comes from an older generator:

    retail .sdata2:  lbl_8038AE58 (5 B, "NUCC") then 3 bytes of mwcc padding
    stale source:    u8 lbl_8038AE58[8]                 -> dtk: size 5, found 8

`tools/data_gen.py` already transcribes every `.obj` of the split asm as one definition with
retail's size, and it already knows how to force 8-byte alignment with a union. Regenerating
the unit from the split asm is therefore the repair: same bytes, same symbol names, retail's
sizes. This tool does that for every unit the inventory names, verifies each with
`unit_sections.py`'s four-fact bar (sections byte-identical, reloc_equal, no extra sections,
defined text symbols equal), and records the verdict.

    python3 tools/dtk_diff_fix.py --regen              # regenerate + verify every unit
    python3 tools/dtk_diff_fix.py --regen --unit X     # one unit
    python3 tools/dtk_diff_fix.py --submit             # submit the verified units

Nothing is written to src/ here: candidates land in scratch/work/w_dtkdiff/src/ and go into
the tree only through `integrate.py --submit`, i.e. the installer's staging.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_dtkdiff"
SRC = WORK / "src"
MANIFEST = WORK / "manifest.json"
WAVE = "w_dtkdiff"

# `prepare_candidate` compiles into a `tempfile.mkdtemp()` directory, which is /tmp unless the
# caller says otherwise. The project forbids working there, so this tool points the compile
# scratch at its own wave directory before importing anything that builds.
_TMP = WORK / "tmp"
_TMP.mkdir(parents=True, exist_ok=True)
os.environ["TMPDIR"] = str(_TMP)

import data_gen  # noqa: E402
import unit_sections  # noqa: E402
from install_lock import wait_for_install  # noqa: E402

SCHEMA = """
create table if not exists w_dtkdiff_regen (
  unit      text primary key,
  findings  integer not null default 0,
  classes   text,
  generated integer not null default 0,
  verdict   text,
  compiler  text,
  flags     text,
  detail    text,
  ts        real
);
create table if not exists w_dtkdiff_config (
  unit      text not null,
  symbol    text not null,
  section   text,
  old_line  text,
  new_line  text,
  why       text,
  ts        real,
  primary key (unit, symbol)
);
"""


def conn() -> sqlite3.Connection:
    DB.parent.mkdir(parents=True, exist_ok=True)
    c = sqlite3.connect(DB)
    c.executescript(SCHEMA)
    # The recipe columns arrived after the table existed: CREATE TABLE IF NOT EXISTS cannot add
    # them, and a wave that has already run would keep failing on the insert.
    have = {row[1] for row in c.execute("pragma table_info(w_dtkdiff_regen)")}
    for column in ("compiler", "flags"):
        if column not in have:
            c.execute(f"alter table w_dtkdiff_regen add column {column} text")
    return c


def defective_units(only: list[str] | None = None) -> list[dict]:
    c = conn()
    rows = c.execute(
        "select unit, count(*), group_concat(distinct class) from dtk_diff_symbol "
        "where class in ('missing_symbol','wrong_size','mismatch') and unit is not null "
        "group by unit order by count(*) desc").fetchall()
    c.close()
    out = []
    for unit, count, classes in rows:
        if only and unit not in only:
            continue
        if unit.endswith((".c", ".cp")):
            continue     # the section_not_found rows name ELF STT_FILE symbols, not units
        out.append({"unit": unit, "findings": count, "classes": classes})
    return out


BIN = ROOT / "build" / "tools" / "binutils"
READELF = BIN / "powerpc-eabi-readelf"


def _object_symbols(path: Path) -> dict[tuple[str, int], tuple[int, str]]:
    """(section, offset) -> (size, name) for every defined OBJECT/FUNC in a relocatable.

    `unit_sections.py` compares section *bytes* and the *text* symbol names. That is not the
    whole contract for a data unit: two blobs of the same total size can carry different
    symbol boundaries, which is exactly what `dtk dol diff` rejects (`Expected to find symbol
    lbl_80262B09 (size 0x207) at 0x80262B09` while the unit's bytes are perfect). So the data
    symbol set is measured here, by (section, offset) because the build's `data_sym.py`
    renames our symbol to retail's at the same offset.
    """
    import subprocess  # noqa: PLC0415
    secs: dict[int, str] = {}
    listing = subprocess.run([str(READELF), "-SW", str(path)],
                             capture_output=True, text=True).stdout
    for line in listing.splitlines():
        p = line.replace("[", " ").replace("]", " ").split()
        if len(p) >= 7 and p[0].isdigit() and p[1].startswith("."):
            secs[int(p[0])] = p[1]
    rows: dict[tuple[str, int], tuple[int, str]] = {}
    syms = subprocess.run([str(READELF), "-sW", str(path)],
                          capture_output=True, text=True).stdout
    for line in syms.splitlines():
        p = line.split()
        if len(p) < 8 or not p[0].endswith(":"):
            continue
        if p[3] not in ("OBJECT", "FUNC") or p[6] == "UND":
            continue
        ndx = int(p[6]) if p[6].isdigit() else p[6]
        # readelf prints Value in hex and Size in decimal on the same line; parsing Size as
        # hex inflated every symbol (68 B read as 104) and made the contract compare nonsense.
        rows[(secs.get(ndx, str(ndx)), int(p[1], 16))] = (int(p[2]), p[7])
    return rows


def symbol_contract(cand: Path, retail: Path) -> list[str]:
    """Every retail data symbol must exist in the candidate at the same offset and size."""
    ours = _object_symbols(cand)
    theirs = _object_symbols(retail)
    diff: list[str] = []
    for key, (size, name) in sorted(theirs.items()):
        if name.startswith(("gap_", "pad_")):
            continue          # dtk's padding objects are not source symbols
        if key not in ours:
            diff.append(f"{name}: no symbol at {key[0]}+0x{key[1]:X} (retail size 0x{size:X})")
            continue
        got_size, got_name = ours[key]
        if got_size != size:
            diff.append(f"{name}: size 0x{got_size:X}, retail 0x{size:X} at "
                        f"{key[0]}+0x{key[1]:X}")
    for key, (size, name) in sorted(ours.items()):
        if key not in theirs and not name.startswith(("pad_", "gap_")):
            diff.append(f"{name}: extra symbol at {key[0]}+0x{key[1]:X} (size 0x{size:X})")
    return diff


def regen(unit: str) -> dict:
    """Generate the unit from its split asm and measure it against retail."""
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    module = module or "main"
    text, problems = data_gen.generate(module, stem)
    if text is None:
        return {"unit": unit, "generated": 0, "verdict": "not-generatable",
                "detail": "; ".join(problems)[:500]}
    SRC.mkdir(parents=True, exist_ok=True)
    path = SRC / f"{stem}.c"
    path.write_text(text)
    seen: list = []
    with wait_for_install():
        passed = unit_sections.one(unit, str(path), None, None, "", built=seen)
    # The installer refuses a manifest entry with no compiler/flags, and it is right to: a
    # recipe that is not recorded cannot be reproduced. `prepare_candidate` reports the one it
    # actually used, so the manifest carries the measurement's own recipe.
    recipe = {"compiler": seen[0].get("compiler") if seen else None,
              "flags": seen[0].get("flags") if seen else None}
    if passed or not seen:
        return {"unit": unit, "generated": 1, "verdict": "sections differ",
                "detail": str(path), **recipe}
    import match as M  # noqa: PLC0415
    retail = M.unit_paths(module, stem)["retail"]
    diff = symbol_contract(Path(seen[0]["obj"]), retail)
    if diff:
        print(f"  {unit}: section bytes match but symbols differ:")
        for line in diff[:8]:
            print(f"    {line}")
        return {"unit": unit, "generated": 1, "verdict": "symbols differ",
                "detail": "; ".join(diff)[:800], **recipe}
    return {"unit": unit, "generated": 1, "verdict": "four-fact exact",
            "detail": str(path), **recipe}


def proposals(unit: str) -> list[dict]:
    """The exact symbols.txt lines that would make `unit` expressible from C.

    A boundary the config declares at a non-4-aligned offset cannot be a C global of that
    shape: measured on this compiler (GC/2.6), a *scalar* gets its natural alignment (u8 1,
    u16 2) and an *array* gets 4 - `u8 a[41]; u16 b;` puts b at 0x2A, but `u8 a[41]; u8 b[7];`
    puts b at 0x2C. Every symbol below is a `lbl_` that dtk inferred as a multi-byte object, so
    it is an array and needs a 4-aligned start. The generator therefore either merges across
    that boundary (byte-exact, symbol missing - what dtk rejects) or splits it (symbol right,
    section 3 bytes longer - what the gate rejects). Both cannot hold.

    The repair keeps every byte: the pad bytes are attributed to the object in front, so the
    total is unchanged, every start is 4-aligned, and a regenerated source places both objects
    with no padding at all. It is a config repair because symbols.txt is the maintainer's.
    """
    import re  # noqa: PLC0415
    match = re.match(r"^auto_\d+_([0-9A-Fa-f]{8})_(\w+)$", unit)
    if not match:
        return []
    base, section = int(match.group(1), 16), match.group(2)
    path = data_gen.asm_path("main", unit)
    if not path.is_file():
        return []
    _, objs = data_gen.parse(path)
    entries: list[dict] = []
    previous = None
    for obj in objs:
        offset = obj.get("offset") or 0
        size = data_gen.object_size(obj)
        name = obj["name"]
        if name.startswith(("gap_", "pad_")):
            continue
        aligned = data_gen.align_up(offset, 4)
        if aligned == offset:
            entries.append({"name": name, "old": offset, "addr": offset, "size": size,
                            "orig_size": size, "merged": False})
            previous = {"name": name, "entry": entries[-1]}
            continue
        pad = aligned - offset
        # One row per symbol: a moved symbol can be the predecessor of the next boundary, so its
        # size grows after it was first written. The first version emitted two rows for it and
        # `insert or replace` kept the later one, whose address was the *old* one.
        entry = {"name": name, "old": offset, "addr": aligned, "size": size - pad,
                 "orig_size": size, "merged": size <= pad,
                 "why": (f"starts at offset 0x{offset:X} ({offset % 4} mod 4); mwcc gives a "
                         f"scalar its natural alignment and every array 4, so this boundary is "
                         f"unreachable from C")}
        entries.append(entry)
        if previous is not None:
            previous["entry"]["size"] += pad
        previous = {"name": name, "entry": entry}
    rows: list[dict] = []
    for entry in entries:
        moved = entry["addr"] != entry["old"]
        grew = entry["size"] != entry["orig_size"]
        if not moved and not grew:
            continue          # untouched by the re-partition: no proposed line
        merged = entry["merged"]
        rows.append({
            "unit": unit, "symbol": entry["name"], "section": section,
            "old_line": f"{entry['name']} = .{section}:0x{base + entry['old']:08X};",
            "new_line": None if merged else
            (f"{entry['name']} = .{section}:0x{base + entry['addr']:08X}; "
             f"// size:0x{entry['size']:X}"),
            "why": entry.get("why") or
            (f"absorbs the pad byte(s) that align the next object to 4 (size 0x{entry['size']:X})"
             if entry["addr"] != entry["old"] else ""),
        })
    return rows


def store_proposals(units: list[str]) -> int:
    c = conn()
    now = time.time()
    rows = []
    for unit in units:
        rows += proposals(unit)
    for row in rows:
        c.execute("insert or replace into w_dtkdiff_config "
                  "(unit, symbol, section, old_line, new_line, why, ts) values (?,?,?,?,?,?,?)",
                  (row["unit"], row["symbol"], row["section"], row["old_line"],
                   row["new_line"], row["why"], now))
    c.commit()
    c.close()
    for row in rows:
        if row["new_line"]:
            print(f"{row['unit']:26s} {row['new_line']}")
            print(f"{'':26s}   was {row['old_line']}")
        else:
            print(f"{row['unit']:26s} MERGE {row['symbol']}: {row['why']}")
    return len(rows)


def record(rows: list[dict], findings: dict[str, dict]) -> None:
    c = conn()
    now = time.time()
    for row in rows:
        meta = findings.get(row["unit"], {})
        c.execute("insert or replace into w_dtkdiff_regen "
                  "(unit, findings, classes, generated, verdict, compiler, flags, detail, ts) "
                  "values (?,?,?,?,?,?,?,?,?)",
                  (row["unit"], meta.get("findings", 0), meta.get("classes"),
                   row["generated"], row["verdict"], row.get("compiler"),
                   json.dumps(row.get("flags") or []), row["detail"], now))
    c.commit()
    c.close()


def verified(units: list[str] | None = None) -> list[dict]:
    c = conn()
    rows = c.execute("select unit, detail, compiler, flags from w_dtkdiff_regen "
                     "where verdict='four-fact exact'").fetchall()
    c.close()
    return [{"unit": u, "src": d, "compiler": comp, "flags": json.loads(flags or "[]")}
            for u, d, comp, flags in rows if not units or u in units]


def submit(units: list[str] | None = None) -> int:
    entries = verified(units)
    if not entries:
        print("nothing verified to submit")
        return 1
    missing = [e["unit"] for e in entries if not e["compiler"] or not e["flags"]]
    if missing:
        print(f"refusing to submit without a recipe: {', '.join(missing[:5])}")
        return 1
    manifest = [{"unit": e["unit"], "src": e["src"], "compiler": e["compiler"],
                 "flags": e["flags"]} for e in entries]
    MANIFEST.write_text(json.dumps(manifest, indent=1) + "\n")
    print(f"manifest: {MANIFEST} ({len(manifest)} units)")
    import subprocess  # noqa: PLC0415
    p = subprocess.run([sys.executable, "tools/integrate.py", "--submit",
                        str(MANIFEST), "--wave", WAVE], cwd=ROOT, text=True)
    return p.returncode


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--regen", action="store_true", help="regenerate and verify")
    ap.add_argument("--submit", action="store_true", help="submit verified units")
    ap.add_argument("--unit", action="append", default=None, help="one unit (repeatable)")
    ap.add_argument("--list", action="store_true", help="print the defective units")
    ap.add_argument("--propose", action="store_true",
                    help="record the config repair (symbols.txt lines) for units that cannot "
                         "be expressed from C, in w_dtkdiff_config")
    args = ap.parse_args(argv)

    if args.propose:
        units = args.unit or [r[0] for r in conn().execute(
            "select unit from w_dtkdiff_regen where verdict!='four-fact exact' order by unit")]
        n = store_proposals(units)
        print(f"\n{n} proposed line(s) in {len(units)} unit(s); stored in w_dtkdiff_config")
        return 0
    if args.list or (not args.regen and not args.submit):
        for row in defective_units(args.unit):
            print(f"{row['unit']:32s} {row['findings']:4d}  {row['classes']}")
        return 0
    if args.submit:
        return submit(args.unit)
    rows = []
    findings = {r["unit"]: r for r in defective_units(args.unit)}
    for meta in findings.values():
        row = regen(meta["unit"])
        rows.append(row)
        print(f"{row['unit']:32s} {row['verdict']:18s} {meta['findings']:4d} findings")
        sys.stdout.flush()
    record(rows, findings)
    ok = sum(1 for r in rows if r["verdict"] == "four-fact exact")
    print(f"\n{ok}/{len(rows)} units four-fact exact")
    for row in rows:
        if row["verdict"] != "four-fact exact":
            print(f"  needs hand work: {row['unit']} ({row['verdict']})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
