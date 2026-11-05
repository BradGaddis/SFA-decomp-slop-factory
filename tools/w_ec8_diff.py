#!/usr/bin/env python3
"""Instruction-level diff for one unit's candidate C against the retail object.

    python3 tools/w_ec8_diff.py main:tu_c16 /var/tmp/w_ec8/tu_c16.c \
        --compiler GC/1.3 --flags=-O4,p,-Cpp_exceptions,on [--context 2] [--full]

Prints size, match pct, relocation equality, and the mismatching instruction runs
aligned with difflib so a residual shows up as a few local clusters.  Each instruction
carries its relocation target, so a wrong global or a wrong callee is never invisible.
"""
from __future__ import annotations

import argparse
import difflib
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

OBJDUMP = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"


def disasm(obj: Path) -> list[tuple[int, str, str]]:
    out = subprocess.run([str(OBJDUMP), "-dr", "-j", ".text", str(obj)],
                         capture_output=True, text=True).stdout
    ins: list[list] = []
    for line in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\t(?:[0-9a-f ]+\t)?(.*)$", line)
        if m:
            ins.append([int(m.group(1), 16), m.group(2).rstrip(), ""])
            continue
        m = re.match(r"\s*([0-9a-f]+): R_PPC_(\S+)\s+(\S+)", line)
        if m and ins:
            ins[-1][2] += f" [{m.group(2)} {m.group(3)}]"
    return [(a, t, r) for a, t, r in ins]


BRANCH = re.compile(r"^(b|bl|ba|bla|beq|bne|blt|bgt|ble|bge|bdnz|bdz|bso|bns|bctr|bt|bf)")


def norm(text: str) -> str:
    text = re.sub(r"\s+", " ", text.strip())
    op = text.split(" ", 1)[0]
    if BRANCH.match(op):
        # a relocatable displacement always differs; the reloc symbol is kept separately
        return op + text[text.find("[") - 1:] if "[" in text else op
    return text


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O2,p,-Cpp_exceptions,on")
    ap.add_argument("--context", type=int, default=1)
    ap.add_argument("--full", action="store_true")
    ap.add_argument("--obj", help="keep candidate object here")
    args = ap.parse_args(argv[1:])

    extra = [f for f in re.split(r",(?=-)", args.flags) if f]
    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = M.unit_paths(module, stem)["retail"]

    from tools.mcp.handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = prepare_candidate(args.unit, args.source, args.compiler, extra, "")
    if not out.get("built"):
        print(f"DOES NOT COMPILE:\n{(out.get('error') or '')[-3000:]}")
        return 1
    cand = Path(out["obj"])
    if args.obj:
        Path(args.obj).parent.mkdir(parents=True, exist_ok=True)
        Path(args.obj).write_bytes(cand.read_bytes())
        print(f"obj -> {args.obj}")
    score = out.get("score") or {}
    a = disasm(cand)
    b = disasm(retail)
    sb = M.section_bytes(retail)
    sc = M.section_bytes(cand)
    secbad = [k for k in sorted(set(sb) | set(sc)) if sb.get(k) != sc.get(k)]
    print(f"compiler={args.compiler} flags={extra}")
    print(f"text: cand {len(sc.get('.text', b''))} B / retail {len(sb.get('.text', b''))} B "
          f"| pct {score.get('pct')} | reloc_equal {score.get('reloc_equal')} "
          f"| sections_differ {secbad}")

    an = [norm(t + r) for _, t, r in a]
    bn = [norm(t + r) for _, t, r in b]
    sm = difflib.SequenceMatcher(None, an, bn, autojunk=False)
    runs = [op for op in sm.get_opcodes() if op[0] != "equal"]
    nmis = sum((i2 - i1) + (j2 - j1) for _, i1, i2, j1, j2 in runs)
    print(f"instructions: cand {len(a)} / retail {len(b)} | mismatch runs {len(runs)} "
          f"| changed insns {nmis}")
    bad = 0
    # attribute unmatched retail instructions to switch arms (retail addresses)
    import_ok = True
    try:
        sys.path.insert(0, str(ROOT / "tools"))
        import w_ec8_map as MAP  # noqa: PLC0415
        arms = MAP.arms()
    except Exception:  # noqa: BLE001
        import_ok = False
    if import_ok:
        by_arm = {}
        for tag, i1, i2, j1, j2 in runs:
            for k in range(j1, j2):
                a2 = b[k][0]
                for name, lo, hi in arms:
                    lo -= MAP.BASE
                    hi -= MAP.BASE
                    if lo <= a2 < hi:
                        e = by_arm.setdefault(name, [0, 0, []])
                        e[0] += 1
                        if len(e[2]) < 3:
                            e[2].append(f"{a2:#x} {b[k][1]}")
                        break
        print("per-arm unmatched retail instructions:")
        for name, lo, hi in arms:
            tot = sum(1 for x in b if lo - MAP.BASE <= x[0] < hi - MAP.BASE)
            e = by_arm.get(name)
            if e:
                print(f"  {name:10s} @{lo:#08x} unmatched {e[0]:4d}/{tot:<4d}  {e[2]}")
            else:
                print(f"  {name:10s} @{lo:#08x} unmatched    0/{tot:<4d}  OK")

    for tag, i1, i2, j1, j2 in runs:
        bad += 1
        if not args.full and bad > 40:
            print("  ... (more runs elided; use --full)")
            break
        ac = a[i1][0] if i1 < len(a) else (a[-1][0] if a else 0)
        bc = b[j1][0] if j1 < len(b) else (b[-1][0] if b else 0)
        print(f"-- run {tag} cand@{ac:#x}[{i1}:{i2}] retail@{bc:#x}[{j1}:{j2}]")
        for k in range(max(0, i1 - args.context), i1):
            print(f"   = {a[k][0]:#06x} {a[k][1]}{a[k][2]}")
        for k in range(i1, i2):
            print(f"  C  {a[k][0]:#06x} {a[k][1]}{a[k][2]}")
        for k in range(j1, j2):
            print(f"  R  {b[k][0]:#06x} {b[k][1]}{b[k][2]}")
        for k in range(i2, min(len(a), i2 + args.context)):
            print(f"   = {a[k][0]:#06x} {a[k][1]}{a[k][2]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
