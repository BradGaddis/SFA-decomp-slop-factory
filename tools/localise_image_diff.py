#!/usr/bin/env python3
"""Name the UNIT whose bytes failed the image hash gate.

WHY THIS EXISTS
---------------
The image hash gate is global: `dtk shasum -c config/GF7E01/build.sha1` checks main.dol and
every REL. When one installed unit is byte-wrong, the gate fails for the whole tree, so EVERY
batch in every drain is rolled back, and `integrate.py` reports the rows as

    skipped <unit>: the build or a gate failed (if the chunk reported a stale image ...

which points at concurrency, not at the unit that is actually wrong. Measured 2026-12-06:
m9:fn_12_330 held m9.rel 161 bytes off retail (mr r30 vs r31) while main.dol and the other 22
RELs were green, three consecutive waves installed 0 units, and the false cause cost hours.

WHAT IT DOES
------------
For each failing image it compares the built file with the retail original, takes the first
difference, converts the FILE offset to a SECTION-relative address using the REL section table
(dtk rel info, which is authoritative - the header layout is versioned), and maps that address
to the owning unit through project.db (`unit.text_addr`/`text_size`).

    python3 tools/localise_image_diff.py                       # every failing image
    python3 tools/localise_image_diff.py build/GF7E01/m9/m9.rel

Exit 0 when a unit was named (or nothing differs), 1 when the file differs but no unit owns
the range, 2 when the file could not be analysed.
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"
DTK = ROOT / "tools" / "dtk"
RETAIL = ROOT / "orig" / "GF7E01" / "files"


def _rel_sections(rel: Path) -> dict[str, tuple[int, int]]:
    """{name: (file_offset, size)} for a REL, from `dtk rel info` (authoritative, versioned)."""
    out = subprocess.run([str(DTK), "rel", "info", str(rel)],
                         capture_output=True, text=True)
    text = (out.stdout or "") + (out.stderr or "")
    sections: dict[str, tuple[int, int]] = {}
    for line in text.splitlines():
        m = re.match(r"\s*(\.[\w.]+)\s+\|\s+\w+\s+\|\s+0x([0-9A-Fa-f]+)\s+\|\s+0x([0-9A-Fa-f]+)\s+\|",
                     line)
        if m:
            sections[m.group(1)] = (int(m.group(3), 16), int(m.group(2), 16))
    return sections


def _owner(module: str, section: str, addr: int) -> tuple[str, int, int] | None:
    if not DB.exists():
        return None
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    try:
        row = con.execute(
            "SELECT name, text_addr, text_size FROM unit "
            "WHERE module = ? AND text_addr IS NOT NULL AND text_addr <= ? "
            "      AND text_addr + text_size > ? ORDER BY text_size LIMIT 1",
            (module, addr, addr)).fetchone()
    except sqlite3.OperationalError:
        return None
    finally:
        con.close()
    return (row[0], row[1], row[2]) if row else None


def localise(image: Path) -> int:
    name = image.name
    retail = RETAIL / name
    if not retail.is_file():
        print(f"{image}: no retail original at {retail.relative_to(ROOT)}", file=sys.stderr)
        return 2
    built = image.read_bytes()
    orig = retail.read_bytes()
    if built == orig:
        print(f"{image.name}: identical to retail")
        return 0
    if len(built) != len(orig):
        print(f"{image.name}: SIZE differs ({len(built)} vs {len(orig)}) - a unit is the wrong "
              f"length, so a section table comparison will not localise it")
        return 1
    first = next(i for i in range(len(built)) if built[i] != orig[i])
    print(f"{image.name}: first differing byte at file 0x{first:X}")
    if image.suffix != ".rel":
        print("  (only REL images can be mapped to a unit here; for main.dol compare the "
              "failing symbol with `dtk elf sigs`)")
        return 1
    sections = _rel_sections(image)
    if not sections:
        print("  dtk rel info produced no section table", file=sys.stderr)
        return 2
    # The section whose [file_offset, file_offset+size) contains the byte.
    hits = [(nm, off, size) for nm, (off, size) in sections.items()
            if off <= first < off + size]
    if not hits:
        print(f"  file offset 0x{first:X} is not inside any section (header/relocation table?)")
        return 1
    nm, off, size = sorted(hits, key=lambda h: h[2])[0]
    rel_addr = first - off
    print(f"  section {nm} at file 0x{off:X} size 0x{size:X} -> {nm}+0x{rel_addr:X}")
    if nm != ".text":
        print(f"  the difference is in {nm}, not code: a data unit owns this range")
        return 1
    # The module is the image's STEM (m9.rel -> m9, main.dol -> main), not its parent directory:
    # a diagnostic must work on a copy too, which is how this tool was proved.
    module = image.stem
    owner = _owner(module, nm, rel_addr)
    if not owner:
        print(f"  no unit in {module} owns {nm}+0x{rel_addr:X} (project.db text_addr ranges)")
        return 1
    unit, start, usz = owner
    print(f"  OWNER: {module}:{unit}  (text_addr=0x{start:X} size=0x{usz:X}, "
          f"+0x{rel_addr - start:X} into the unit)")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("images", nargs="*", help="images to check (default: any that fail the gate)")
    a = ap.parse_args(argv)
    if a.images:
        return max(localise(Path(p)) for p in a.images)
    gate = subprocess.run([str(DTK), "shasum", "-c", "config/GF7E01/build.sha1"],
                          cwd=ROOT, capture_output=True, text=True)
    text = (gate.stdout or "") + (gate.stderr or "")
    bad = [ln.split(":")[0] for ln in text.splitlines() if "FAILED" in ln]
    if not bad:
        print("hash gate: all images match retail")
        return 0
    rc = 0
    for path in bad:
        p = Path(path)
        if not p.is_absolute():
            p = ROOT / p
        rc = max(rc, localise(p))
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
