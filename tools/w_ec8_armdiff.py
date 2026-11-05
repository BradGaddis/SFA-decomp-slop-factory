#!/usr/bin/env python3
"""Per-arm diff for main:tu_c16: aligns each switch arm of the candidate (via its own
jump table) with the same arm in the retail object and diffs them independently.

    python3 tools/w_ec8_armdiff.py <src> [--compiler GC/1.3] [--flags ...] [--case 0x10]
"""
from __future__ import annotations

import argparse
import difflib
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from tools.w_ec8_diff import disasm, norm  # noqa: E402


def jumptable(obj: Path) -> dict[int, int]:
    out = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-objdump"),
                          "-r", "-j", ".data", str(obj)], capture_output=True, text=True).stdout
    offs = []
    for line in out.splitlines():
        m = re.match(r"([0-9a-f]+) R_PPC_ADDR32\s+\S*8000ECC8\S*\+0x([0-9a-f]+)", line)
        if m:
            offs.append(int(m.group(2), 16))
    return {i: o for i, o in enumerate(offs)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p,-Cpp_exceptions,on")
    ap.add_argument("--case", default=None)
    a = ap.parse_args(argv[1:])
    extra = [f for f in re.split(r",(?=-)", a.flags) if f]
    out = __import__("tools.mcp.handlers.lanes", fromlist=["x"]).prepare_candidate(
        "main:tu_c16", a.source, a.compiler, extra, "")
    if not out.get("built"):
        print("DOES NOT COMPILE\n" + (out.get("error") or "")[-2000:])
        return 1
    cand = Path(out["obj"])
    retail = M.unit_paths("main", "tu_c16")["retail"]
    cj = jumptable(cand)
    import w_ec8_map as MAP
    rj = {k: v for k, v in enumerate(MAP.jumptable())}
    ca = disasm(cand)
    ra = disasm(retail)
    cend = len(M.section_bytes(cand)[".text"]) - 4
    rend = len(M.section_bytes(retail)[".text"]) - 4

    def arm(insns, off, endoff):
        return [x for x in insns if off <= x[0] < endoff]

    rvals = sorted(set(rj.values()))
    order = sorted(cj, key=lambda k: cj[k])
    print(f"cand text {cend + 4} B / retail {rend + 4} B")
    for idx, k in enumerate(order):
        c0, c1 = cj[k], (cj[order[idx + 1]] if idx + 1 < len(order) else cend)
        r0 = rj[k]
        nxt = [v for v in rvals if v > r0]
        r1 = nxt[0] if nxt else rend
        ca_arm = arm(ca, c0, c1)
        ra_arm = arm(ra, r0, r1)
        if a.case is not None and int(a.case, 0) != k:
            continue
        cn = [norm(t + r) for _, t, r in ca_arm]
        rn = [norm(t + r) for _, t, r in ra_arm]
        sm = difflib.SequenceMatcher(None, cn, rn, autojunk=False)
        runs = [o for o in sm.get_opcodes() if o[0] != "equal"]
        nm = sum((i2 - i1) + (j2 - j1) for _, i1, i2, j1, j2 in runs)
        tag = "OK " if not runs else f"{nm:3d}"
        print(f"\n=== case {k:#04x} cand@{c0:#06x}({len(ca_arm)}) retail@{r0:#06x}"
              f"({len(ra_arm)}) {tag}")
        for t, i1, i2, j1, j2 in runs:
            print(f"  -- {t} cand[{i1}:{i2}] retail[{j1}:{j2}]")
            for x in ca_arm[i1:i2]:
                print(f"    C {x[0]:#06x} {x[1]}{x[2]}")
            for x in ra_arm[j1:j2]:
                print(f"    R {x[0]:#06x} {x[1]}{x[2]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
