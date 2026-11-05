#!/usr/bin/env python3
"""Per-member instruction blame for a joined TU candidate.

`tu_join --score` prices a whole translation unit but prints one number per
member; a number cannot say which statement to change. This compiles the same
source the same way and then, for every member, aligns the candidate's slice of
`.text` with that member's retail `.text` and prints the divergences with both
sides' instructions.

    python3 tools/w_tu2_diff.py --units main:a,main:b --source tu.c \
        --compiler GC/2.6 --flags "-O4,p -Cpp_exceptions on"
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

try:
    from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
except Exception:  # pragma: no cover
    Cs = None

OBJ = ROOT / "build" / "scratch" / "tujoin"


def dis(code: bytes) -> list[str]:
    if Cs is None:
        return []
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False
    md.skipdata = True
    return [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(code, 0)]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--limit", type=int, default=24)
    ap.add_argument("--obj", default="")
    a = ap.parse_args(argv)
    module = a.units.split(",")[0].rpartition(":")[0] or "main"
    stems = [u.rpartition(":")[2] for u in a.units.split(",")]
    src = Path(a.source)
    if a.obj:
        obj = Path(a.obj)
    else:
        obj = OBJ / f"w_tu2_{module}__{stems[0]}{src.suffix}"
    flags = M.with_module_flags(module, a.flags.split())
    ok, log = M.build(src, obj, a.compiler, flags)
    if not ok:
        print("COMPILE FAIL\n" + (log or "")[-3000:])
        return 1
    got = M.section_bytes(obj).get(".text", b"")
    off = 0
    bad = 0
    for stem in stems:
        robj = (ROOT / "build" / "GF7E01" / "obj" if module == "main"
                else ROOT / "build" / "GF7E01" / module / "obj") / f"{stem}.o"
        want = M.section_bytes(robj).get(".text", b"")
        mine = got[off:off + len(want)]
        off += len(want)
        if mine == want:
            print(f"{stem}: exact ({len(want)}B)")
            continue
        bad += 1
        n = sum(1 for x, y in zip(mine, want) if x == y)
        print(f"{stem}: {100.0 * n / max(1, len(want)):.2f}%  "
              f"cand {len(mine)}B retail {len(want)}B")
        ci, wi = dis(mine), dis(want)
        shown = 0
        for k in range(max(len(ci), len(wi))):
            c = ci[k] if k < len(ci) else "<end>"
            w = wi[k] if k < len(wi) else "<end>"
            if c != w:
                print(f"  [{k * 4:4X}] retail: {w:34s} | cand: {c}")
                shown += 1
                if shown >= a.limit:
                    print("  ...")
                    break
    tail = got[off:]
    if tail:
        print(f"candidate has {len(tail)}B past the last member")
    print("total candidate .text", len(got), "sum retail",
          sum(len(M.section_bytes((ROOT / "build" / "GF7E01" / "obj" if module == "main"
                                   else ROOT / "build" / "GF7E01" / module / "obj")
                                  / f"{s}.o").get(".text", b"")) for s in stems))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
