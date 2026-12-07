#!/usr/bin/env python3
"""Give an m2c lift of a stack-heavy REL function the RETAIL stack frame, by construction.

WHY THIS EXISTS
---------------
m2c models every r1-relative access as its own local (`s16 sp70; f32 spE4; ...`). MWCC then
re-lays those locals out by its own rule (ascending size, reverse declaration order), so a
lift whose source *meant* `Vec v[8]` at 0x78 and `Mtx m[8]` at 0x108 comes back with the frame
packed from 0x8 upward: every displacement in the body is wrong, the frame is a few hundred
bytes short, and `seq_exact` collapses even though the statement order is right.

The retail frame is fully observable from the .s listing (every `N(r1)` operand and every
`addi rN, r1, X`). Put ONE local struct whose members sit at exactly those offsets, make the
compiler's own f64-conversion scratch start right where retail's does, and every stack
displacement becomes correct at once - no per-word fixer, no guessing.

This rewrites an m2c body into that shape:

  * declares `LStack L;` as the first local (it is the largest object local, so MWCC places
    it at the lowest offset - r1+8 - and it covers the whole declared region);
  * renames every `spXX` local to `L.fXX`;
  * sizes each member from a region table derived from the retail listing.

The region table is data, not guesswork. Offsets are RELATIVE TO r1, so the first member is
at r1+8 for MWCC frames:

    [{"off": 8,   "kind": "sv",     "count": 8},          # {s16 x,y,z,pad} x8
     {"off": 72,  "kind": "raw",    "size": 8},
     {"off": 120, "kind": "vec",    "count": 8},          # {f32 x,y,z} x8
     {"off": 240, "kind": "scalar", "type": "s32", "count": 6},
     {"off": 264, "kind": "raw",    "size": 36, "count": 8},
     {"off": 552, "kind": "raw",    "size": 48}]

    python3 tools/w_m9a_stackstruct.py body.c --regions regions.json -o body.struct.c
    python3 tools/w_m9a_stackstruct.py body.c --regions regions.json --dry-run
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

SCALARS = {"s16": ("s16", 2), "u16": ("u16", 2), "s32": ("s32", 4),
           "u32": ("u32", 4), "f32": ("f32", 4), "ptr": ("u32 *", 4)}


def hx(off: int) -> str:
    return f"f{off:X}"


def build_struct(regions: list[dict]) -> str:
    lines: list[str] = []
    cur = regions[0]["off"]
    for r in regions:
        off = int(r["off"])
        if off > cur:
            lines.append(f"    u8 pad_{cur:X}[0x{off - cur:X}];")
        elif off < cur:
            raise SystemExit(f"region at 0x{off:X} overlaps previous ending at 0x{cur:X}")
        kind = r["kind"]
        count = int(r.get("count", 1))
        if kind == "sv":
            step = int(r.get("size", 8))
            for k in range(count):
                base = off + k * step
                lines.append(f"    s16 {hx(base)};")
                lines.append(f"    s16 {hx(base + 2)};")
                lines.append(f"    s16 {hx(base + 4)};")
                lines.append(f"    u8 pad_{base + 6:X}[{step - 6}];")
            cur = off + count * step
        elif kind == "vec":
            step = int(r.get("size", 12))
            for k in range(count):
                base = off + k * step
                for j in range(3):
                    lines.append(f"    f32 {hx(base + 4 * j)};")
            cur = off + count * step
        elif kind == "raw":
            sz = int(r["size"])
            for k in range(count):
                lines.append(f"    u8 {hx(off + k * sz)}[0x{sz:X}];")
            cur = off + sz * count
        elif kind == "scalar":
            ty, add = SCALARS[r.get("type", "s32")]
            for k in range(count):
                lines.append(f"    {ty} {hx(off + k * add)};")
            cur = off + count * add
        else:
            raise SystemExit(f"unknown region kind {kind!r}")
    return "\n".join(lines)


DECL_RE = re.compile(r"^\s+(?:M2C_UNK|s8|u8|s16|u16|s32|u32|f32|f64|void)\s*\*?\s*"
                     r"(sp[0-9A-F]+)\s*;\s*$")
REF_RE = re.compile(r"\bsp([0-9A-F]+)\b")
FUNC_RE = re.compile(r"^[A-Za-z_][^;\n]*\b([A-Za-z_][A-Za-z0-9_]*)\s*\([^;]*\)\s*\{", re.M)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("source")
    ap.add_argument("--regions", required=True, help="JSON list of {off,kind,count,size}")
    ap.add_argument("-o", "--out", default="")
    ap.add_argument("--name", default="L")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)

    regions = json.loads(Path(a.regions).read_text())
    struct_txt = build_struct(regions)
    src = Path(a.source).read_text()

    kept, dropped = [], []
    for line in src.splitlines():
        m = DECL_RE.match(line)
        if m:
            dropped.append(m.group(1))
            continue
        kept.append(line)
    text = "\n".join(kept) + "\n"
    nrefs = len(REF_RE.findall(text))
    text = REF_RE.sub(lambda m: f"{a.name}.f{m.group(1)}", text)

    fm = FUNC_RE.search(text)
    if not fm:
        raise SystemExit("could not find the function definition")
    typedef = f"typedef struct {{\n{struct_txt}\n}} LStack;\n\n"
    text = text[: fm.start()] + typedef + text[fm.start():]
    fm = FUNC_RE.search(text)
    brace = text.index("{", fm.end() - 1)
    text = text[: brace + 1] + f"\n    LStack {a.name};" + text[brace + 1:]

    print(f"# folded {len(dropped)} sp-locals into the struct, renamed {nrefs} references")
    if a.out and not a.dry_run:
        Path(a.out).write_text(text)
        print(f"# wrote {a.out} ({len(text)} bytes)")
    else:
        print(text[:1500])
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
