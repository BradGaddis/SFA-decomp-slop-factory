#!/usr/bin/env python3
"""Make a reconstructed TU satisfy the retail symbol names the rest of the link expects.

A TU written from the shipped SDK source names its functions the SDK way, while
other units reference the names dtk carved (`fn_801377B0`). The code is identical
- only the exported names differ - so this loop reads the linker's undefined list,
pairs each missing name with the definition of the same size, renames it (and its
call sites), and rebuilds until the link is clean or nothing more can be paired.

    python3 tools/tu_linkfix.py tu_exi --rounds 6
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import tu_rename  # noqa: E402


def build(tu: str) -> tuple[bool, str]:
    proc = subprocess.run(["ninja"], cwd=ROOT, capture_output=True, text=True)
    return proc.returncode == 0, proc.stdout + proc.stderr


def readelf_funcs(obj: Path) -> list[tuple[str, int]]:
    txt = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
    rows = []
    for line in txt.splitlines():
        parts = line.split()
        if len(parts) < 8 or parts[3] != "FUNC":
            continue
        try:
            rows.append((parts[7], int(parts[2], 16)))
        except ValueError:
            continue
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--rounds", type=int, default=6)
    args = ap.parse_args(argv)
    src = ROOT / "src" / "GF7E01" / f"{args.unit}.c"
    retail = readelf_funcs(M.unit_paths("main", args.unit)["retail"])
    by_size: dict[int, list[str]] = {}
    for name, size in retail:
        by_size.setdefault(size, []).append(name)
    for rnd in range(args.rounds):
        ok, log = build(args.unit)
        if ok:
            print(f"link clean after {rnd} round(s)")
            return 0
        missing = sorted({m for m in re.findall(r"undefined: '([^']+)'", log)})
        if not missing:
            print("no undefined symbols; build failed elsewhere")
            print(log[-600:])
            return 1
        text = src.read_text()
        mapping = {}
        for name in missing:
            for cand, size in by_size.get(0, []):
                break
            # find our definition with the same size as the missing retail symbol
            size = None
            for rname, rsize in retail:
                if rname == name:
                    size = rsize
                    break
            if size is None:
                continue
            ours = tu_rename.defined(text)
            out = ROOT / "build" / "scratch" / "linkfix"
            out.mkdir(parents=True, exist_ok=True)
            obj = out / f"{args.unit}.o"
            flags = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text()).get(args.unit, [])
            mw = json.loads((ROOT / "config" / "GF7E01" / "unit_mw.json").read_text()).get(args.unit, "GC/2.6")
            if not M.build(src, obj, mw, flags)[0]:
                print("source does not compile; stopping")
                return 1
            sizes = dict(readelf_funcs(obj))
            for cand in ours:
                if sizes.get(cand) == size and cand not in mapping:
                    mapping[cand] = name
                    break
        # A definition that already carries the wanted name is only missing
        # because it is static: drop the storage class so the linker sees it.
        text2 = text
        for name in missing:
            text2 = re.sub(rf"\bstatic\s+((?:[A-Za-z_][\w \t\*]*?)\b{re.escape(name)}\s*\()", r"\1", text2)
        if text2 != text:
            src.write_text(text2)
            print("  exported static definition(s)")
            continue
        if not mapping:
            print(f"could not pair: {missing[:5]}")
            return 1
        for old, new in mapping.items():
            print(f"  {old} -> {new}")
        src.write_text(tu_rename.rename(text, mapping))
    ok, _ = build(args.unit)
    print("final link clean" if ok else "still failing")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
