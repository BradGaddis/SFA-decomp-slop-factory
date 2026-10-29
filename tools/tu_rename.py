#!/usr/bin/env python3
"""Give a joined TU's functions the retail split names.

Other units reference a TU's functions by the names dtk carved them under
(`fn_801377B0`), while a reconstruction written from the shipped SDK source uses
the SDK names (`EXIImmEx`). Both compile to the same bytes; only the symbol name
differs. This renames the definitions (and every call site inside the file) so the
link resolves, without touching the code.

    python3 tools/tu_rename.py tu_exi --map EXIImmEx=fn_801377B0,...
    python3 tools/tu_rename.py tu_exi --auto     # pair by definition order with the retail .fn list
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src" / "GF7E01"
ASM = ROOT / "build" / "GF7E01" / "asm"


def retail_names(unit: str) -> list[str]:
    asm = ASM / f"{unit}.s"
    if not asm.is_file():
        return []
    return re.findall(r"^\.fn (\w+)", asm.read_text(errors="replace"), re.M)


def defined(text: str) -> list[str]:
    pat = re.compile(r"^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;{]*\)\s*\{", re.M)
    return [m.group(1) for m in pat.finditer(text)
            if not text[:m.start()].rstrip().endswith("extern")]


def rename(text: str, mapping: dict[str, str]) -> str:
    for old, new in sorted(mapping.items(), key=lambda kv: -len(kv[0])):
        if old == new:
            continue
        text = re.sub(rf"\b{re.escape(old)}\b", new, text)
    return text


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--map", default="")
    ap.add_argument("--auto", action="store_true")
    ap.add_argument("--auto-size", action="store_true")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args(argv)
    path = SRC / f"{args.unit}.c"
    if not path.is_file():
        print(f"no source {path}")
        return 1
    text = path.read_text()
    mapping: dict[str, str] = {}
    if args.map:
        for pair in args.map.split(","):
            old, _, new = pair.partition("=")
            if old and new:
                mapping[old] = new
    if args.auto_size:
        import json
        import match as M
        flags = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text()).get(args.unit, [])
        mw = json.loads((ROOT / "config" / "GF7E01" / "unit_mw.json").read_text()).get(args.unit, "GC/2.6")
        out = ROOT / "build" / "scratch" / "rename"
        out.mkdir(parents=True, exist_ok=True)
        ours_obj = out / f"{args.unit}.o"
        ok, log = M.build(path, ours_obj, mw, flags)
        if not ok:
            print("build failed")
            print(log[-800:])
            return 1
        def funcs(obj):
            txt = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
            rows = []
            for line in txt.splitlines():
                parts = line.split()
                if len(parts) < 8 or parts[3] != "FUNC":
                    continue
                try:
                    rows.append((parts[7], int(parts[2], 16), int(parts[1], 16)))
                except ValueError:
                    continue
            return rows
        mine = funcs(ours_obj)
        retail = funcs(M.unit_paths("main", args.unit)["retail"])
        by_size: dict[int, list[str]] = {}
        for name, size, _off in retail:
            by_size.setdefault(size, []).append(name)
        for name, size, _off in mine:
            cands = by_size.get(size, [])
            if len(cands) == 1:
                mapping[name] = cands[0]
        print(f"size-matched {len(mapping)} of {len(mine)} definitions")
    if args.auto:
        ours, theirs = defined(text), retail_names(args.unit)
        if len(ours) != len(theirs):
            print(f"count mismatch: {len(ours)} definitions vs {len(theirs)} retail functions")
            print("ours  ", ours[:6])
            print("retail", theirs[:6])
            return 1
        mapping.update({o: t for o, t in zip(ours, theirs) if o != t})
    if not mapping:
        print("nothing to rename")
        return 0
    new = rename(text, mapping)
    for old, newname in mapping.items():
        print(f"{old} -> {newname}")
    if args.write:
        path.write_text(new)
        print(f"wrote {path}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
