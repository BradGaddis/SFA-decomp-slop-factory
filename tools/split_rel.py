#!/usr/bin/env python3
"""Give every REL module per-function split units, so its text becomes scorable.

A REL module with no split entries becomes one `auto_00_00000000_text` unit holding
the whole `.text` - m4 alone is 336 KB in 770 functions that no tool can score,
match or diff. The function boundaries are not unknown: they are already in the
module's symbols.txt with addresses and sizes. This walks those symbols and emits
one unit per function, with each unit's range extended to the next symbol start so
alignment padding is covered and the concatenation is gap-free.

    python3 tools/split_rel.py --module m4 --dry-run
    python3 tools/split_rel.py --all --apply     # rewrite config/GF7E01/*/splits.txt

Coverage is verified before anything is written: every proposed range must be
4-byte aligned, non-empty, and together they must tile the module's `.text`
without gaps or overlaps.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01"

SYM_RE = re.compile(
    r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);\s*//\s*type:(\w+)(?:\s+size:0x([0-9A-Fa-f]+))?")


def read_symbols(module: str) -> list[dict]:
    path = CONF / module / "symbols.txt"
    out = []
    for line in path.read_text().splitlines():
        m = SYM_RE.match(line)
        if not m:
            continue
        name, section, addr, kind, size = m.groups()
        out.append({"name": name, "section": section, "addr": int(addr, 16),
                    "kind": kind, "size": int(size, 16) if size else 0})
    out.sort(key=lambda s: s["addr"])
    return out


def sections_of(module: str) -> dict[str, tuple[str, int]]:
    """section name -> (type, align) from the module's splits.txt Sections block."""
    path = CONF / module / "splits.txt"
    out = {}
    for line in path.read_text().splitlines():
        m = re.match(r"\t\.(\w+)\s+type:(\w+)(?:\s+align:(\d+))?", line)
        if m:
            out[m.group(1)] = (m.group(2), int(m.group(3) or 4))
    return out


def text_extent(module: str) -> tuple[int, int]:
    """The module's .text extent. REL section addresses are module-relative."""
    import subprocess
    out = subprocess.run(
        [str(ROOT / "build" / "tools" / "bin" / "dtk"), "rel", "info",
         str(ROOT / "orig" / "GF7E01" / "files" / f"{module}.rel")],
        capture_output=True, text=True).stdout
    for line in out.splitlines():
        m = re.match(r"\s+\.text\s*\|\s*code\s*\|\s*0x([0-9A-F]+)\s*\|", line)
        if m:
            return 0, int(m.group(1), 16)
    raise SystemExit(f"no .text section reported for {module}")


def propose(module: str) -> tuple[list[dict], list[str]]:
    syms = read_symbols(module)
    lo, hi = text_extent(module)
    funcs = [s for s in syms if s["section"] == "text" and s["kind"] == "function" and s["size"] > 0]
    funcs.sort(key=lambda s: s["addr"])
    units, problems = [], []
    seen = set()
    for i, s in enumerate(funcs):
        start = s["addr"]
        end = s["addr"] + s["size"]
        if start < lo or end > hi:
            problems.append(f"{s['name']}: 0x{start:X}..0x{end:X} outside .text")
            continue
        if start % 4:
            problems.append(f"{s['name']}: start 0x{start:X} not 4-aligned")
            continue
        if s["name"] in seen:
            problems.append(f"{s['name']}: duplicate name")
            continue
        seen.add(s["name"])
        units.append({"name": s["name"], "section": "text", "start": start, "end": end,
                      "symbol": s["name"]})
    # extend each range to the next start so padding is owned rather than orphaned
    for a, b in zip(units, units[1:]):
        if b["start"] < a["end"]:
            problems.append(f"overlap {a['name']} / {b['name']}")
        else:
            a["end"] = b["start"]
    if units:
        if units[0]["start"] > lo:
            problems.append(f"gap at start: 0x{lo:X}..0x{units[0]['start']:X}")
        if units[-1]["end"] < hi:
            problems.append(f"gap at end: 0x{units[-1]['end']:X}..0x{hi:X}")
    return units, problems


SECTION_RE = re.compile(r"^# 0x([0-9A-F]+)\.\.0x([0-9A-F]+) \| size: 0x([0-9A-F]+)")


def previous_units(module: str) -> list[dict]:
    """Units the last successful split produced, with their owned ranges.

    dtk writes one `.s` per split unit under build/<version>/<module>/asm/. Each
    section is announced by a `# start..end | size:` comment followed by the
    section directive, so the comment belongs to the *next* directive. Those files
    are the only surviving record of hand-made split entries (the module
    splits.txt files are gitignored), so they are read back before the file is
    rewritten - dropping an entry breaks the split with a 'mismatched splits' error.
    """
    asm = ROOT / "build" / "GF7E01" / module / "asm"
    out = []
    if not asm.is_dir():
        return out
    for path in sorted(asm.glob("*.s")):
        if path.stem.startswith("auto_"):
            continue
        entries, pending, section = [], None, None
        for line in path.read_text(errors="replace").splitlines():
            m = SECTION_RE.match(line)
            if m:
                pending = (int(m.group(1), 16), int(m.group(2), 16))
                continue
            m = (re.match(r"^\s*\.section\s+\.(\w+)", line)
                 or re.match(r"^\s*\.(txt|text|dtors|ctors|rodata|data|bss|sdata|sdata2|sbss|sbss2|init)\s*$", line))
            if m:
                section = m.group(1)
                if pending:
                    entries.append({"section": section, "start": pending[0], "end": pending[1]})
                    pending = None
        if entries:
            out.append({"name": path.stem, "entries": entries})
    return out


def write_splits(module: str, units: list[dict]) -> None:
    path = CONF / module / "splits.txt"
    text = path.read_text()
    head = text.split("\n\n")[0] if "\n\n" in text else text
    if not head.endswith("\n"):
        head += "\n"
    body = [head]
    # Keep every unit the previous split had, minus its text ranges (which are
    # re-tiled per function below), and name the function unit after it.
    keep = previous_units(module)
    claimed = []
    for ku in keep:
        lines, text_ranges = [], []
        for e in ku["entries"]:
            lines.append(f"\t.{e['section']}       start:0x{e['start']:08X} end:0x{e['end']:08X}")
            if e["section"] == "text":
                text_ranges.append((e["start"], e["end"]))
        if lines:
            body.append(f"\n{ku['name']}:\n" + "\n".join(lines) + "\n")
        claimed.extend(text_ranges)
    for u in units:
        if any(a <= u["start"] < b for a, b in claimed):
            continue
        body.append(f"\n{u['name']}:\n"
                    f"\t.{u['section']}       start:0x{u['start']:08X} end:0x{u['end']:08X}\n")
    path.write_text("".join(body))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args(argv)
    import json
    mods = [m["name"] for m in json.loads((CONF / "config.yml").read_text().split("modules:", 1)[0])
            ] if False else []
    if args.all:
        cfg = (CONF / "config.yml").read_text()
        mods = re.findall(r"^\s+name: (\S+)$", cfg, re.M)
        mods = [m for m in mods if m != "main" and (CONF / m / "splits.txt").is_file()]
    elif args.module:
        mods = [args.module]
    else:
        print(__doc__)
        return 2
    total_units = total_bytes = 0
    for module in mods:
        units, problems = propose(module)
        covered = sum(u["end"] - u["start"] for u in units)
        total_units += len(units)
        total_bytes += covered
        if not args.quiet:
            print(f"{module:6s} {len(units):5d} units {covered:8,d} B"
                  + ("" if not problems else f"  {len(problems)} problem(s): {problems[:3]}"))
        if args.apply and not problems and units:
            write_splits(module, units)
    print(f"total {total_units} units, {total_bytes:,} B of REL .text")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
