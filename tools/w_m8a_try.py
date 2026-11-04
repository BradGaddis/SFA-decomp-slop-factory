#!/usr/bin/env python3
"""Fast compile/score/diff loop for the w_m8a slice.

The stock tools take flags as an argparse list, which cannot express a leading
`-O4,p`, and they re-enter the full install-like path on every call. This one
compiles with the default recipe (`GC/1.3 -O4,p -sdata 0 -sdata2 0 -opt nocse,nopropagation`; see --flags).
`-opt nocse` stops mwcc deleting a rodata reload after a `bl`, and
`nopropagation` stops it collapsing a single-case switch on a constant. and
prints the positional match, the section diff, and (with --align) the first
diverging instruction pairs annotated with the retail `.s` line numbers.

    python3 tools/w_m8a_try.py fn_11_2FD6C /var/tmp/w_m8a/src/fn_11_2FD6C.c
    python3 tools/w_m8a_try.py fn_11_2FD6C <src> --align --limit 20
    python3 tools/w_m8a_try.py fn_11_2FD6C <src> --raw          # CSR: retail insn stream

Read-only with respect to src/, config/ and the database.
"""
from __future__ import annotations

import argparse
import difflib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

MODULE = "m8"
WORK = Path("/var/tmp/w_m8a")
DEFAULT_FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-opt", "nocse,nopropagation"]


def _insns(obj: Path) -> list[str]:
    try:
        from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
    except Exception:
        Cs = None
    code = M.section_bytes(obj).get(".text", b"")
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False
    md.skipdata = True
    return [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(code, 0)]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default=" ".join(DEFAULT_FLAGS),
                    help="space-separated mwcc flags (default: the m8 recipe)")
    ap.add_argument("--align", action="store_true")
    ap.add_argument("--raw", action="store_true")
    ap.add_argument("--limit", type=int, default=14)
    ap.add_argument("--ctx", type=int, default=3)
    args = ap.parse_args(argv)

    src = Path(args.src)
    obj = WORK / "obj" / f"{args.unit}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    retail = M.unit_paths(MODULE, args.unit)["retail"]
    flags = args.flags.split()
    ok, log = M.build(src, obj, args.compiler, flags)
    if not ok:
        print("COMPILE FAILED")
        print(log[-3000:])
        return 1

    a = M.section_bytes(obj)
    b = M.section_bytes(retail)
    ta, tb = a.get(".text", b""), b.get(".text", b"")
    words = min(len(ta), len(tb)) // 4
    bad = [i for i in range(words) if ta[i * 4:i * 4 + 4] != tb[i * 4:i * 4 + 4]]
    pct = (100.0 * (words - len(bad)) / words) if words else 0.0
    sec = []
    for key in sorted(set(a) | set(b)):
        if a.get(key) != b.get(key):
            sec.append(f"{key} cand={len(a.get(key) or b'')} ret={len(b.get(key) or b'')}")
    print(f"{args.unit}: pct={pct:.2f} text={len(ta)}/{len(tb)} bad={len(bad)} "
          f"sections={' '.join(sec) if sec else 'OK'}")
    ra = M.relocations(obj).get(".text", [])
    rb = M.relocations(retail).get(".text", [])
    if ra != rb:
        print(f"  reloc differ: cand={len(ra)} ret={len(rb)}")
        for x, y in zip(rb, ra):
            if x != y:
                print(f"    want {x} got {y}")
                break

    ia, ib = _insns(obj), _insns(retail)
    if args.raw:
        for k, s in enumerate(ib):
            print(f"{k * 4:04X}  {s}")
        return 0
    if args.align:
        sm = difflib.SequenceMatcher(a=ia, b=ib, autojunk=False)
        shown = 0
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                continue
            print(f"@@ retail[{j1}:{j2}] cand[{i1}:{i2}] {tag}")
            for k in range(max(0, j1 - args.ctx), j1):
                print(f"   {k * 4:04X}     R {ib[k]}")
            for k in range(j1, j2):
                print(f"   {k * 4:04X}     R {ib[k]}")
            for k in range(i1, i2):
                print(f"   {k * 4:04X}  C  {ia[k]}")
            shown += 1
            if shown >= args.limit:
                break
        if shown == 0:
            print("identical instruction streams")
        return 0
    for i in bad[:args.limit]:
        print(f"  {i * 4:04X}  R {ib[i] if i < len(ib) else ''!s:24s} C {ia[i] if i < len(ia) else ''}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
