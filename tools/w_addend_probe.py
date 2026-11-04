#!/usr/bin/env python3
"""Build a candidate at its recorded recipe and show the first differing words.

The addend/fold class is diagnosed word by word, so this prints, for each diverging
word index, both instructions plus the surrounding window, and separately reports the
relocation list.  It uses the same build path as `unit_sections.py` (compiler, flags)
but stops short of the post chain so the *raw* compiler output is visible -- a sentinel
that mwcc folded shows up here as a changed word, and one it ignored shows up as nothing.

    python3 tools/w_addend_probe.py <unit> <source> --compiler GC/1.3 \
        --flags=-O4,p,-sdata,0 --limit 12 [--raw]
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

sys.path.insert(0, str(ROOT / "tools" / "mcp"))
import match as M  # noqa: E402
import insn_diff as D  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--limit", type=int, default=12)
    ap.add_argument("--context", type=int, default=3)
    ap.add_argument("--keep", help="object path to keep the build at")
    ap.add_argument("--score", action="store_true", help="run the full post chain and print pct")
    args = ap.parse_args(argv)

    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = M.unit_paths(module, stem)["retail"]
    src = Path(args.source)
    out = Path(args.keep) if args.keep else (
        Path("/var/tmp/w_addend/src") / (stem + "__" + module + ".o"))
    out.parent.mkdir(parents=True, exist_ok=True)
    flags = [f for f in args.flags.split() if f != ""]
    ok, log = M.build(src, out, args.compiler, flags)
    if not ok:
        print("DOES NOT COMPILE")
        print(log[-1500:])
        return 1

    a = M.section_bytes(out)
    b = M.section_bytes(retail)
    t = a.get(".text", b"")
    r = b.get(".text", b"")
    print(f"text: cand {len(t)} B  retail {len(r)} B  delta {len(t) - len(r):+d}")
    for key in sorted(set(a) | set(b)):
        if key == ".text":
            continue
        if a.get(key) != b.get(key):
            print(f"  section {key}: cand {len(a.get(key) or b'')} retail {len(b.get(key) or b'')}")

    words = min(len(t), len(r)) // 4
    bad = [i for i in range(words) if t[i * 4:i * 4 + 4] != r[i * 4:i * 4 + 4]]
    print(f"words differ: {len(bad)} / {words}  ({100.0 * (words - len(bad)) / words:.2f}%)")
    ia, ib = D.instructions(out), D.instructions(retail)
    for n, i in enumerate(bad[: args.limit]):
        print(f"\n-- diff {n} at word {i} (0x{i * 4:03X})")
        for k in range(max(0, i - args.context), min(len(ib), i + args.context + 1)):
            mark = ">>" if k == i else "  "
            ra = ia[k] if k < len(ia) else "<none>"
            rb = ib[k] if k < len(ib) else "<none>"
            print(f" {mark} {k * 4:04X}  R {rb:<44s} | C {ra}")

    rel_a = M.relocations(out).get(".text", [])
    rel_b = M.relocations(retail).get(".text", [])
    if rel_a != rel_b:
        print(f"\nrelocs differ: cand {len(rel_a)} retail {len(rel_b)}")
        for x, y in zip(rel_b, rel_a):
            if x != y:
                print(f"  want {x}  got {y}")
        if len(rel_b) != len(rel_a):
            print(f"  cand-only: {rel_a[len(rel_b):][:8]}")
            print(f"  retail-only: {rel_b[len(rel_a):][:8]}")

    if args.score:
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        res = prepare_candidate(args.unit, str(src), args.compiler, flags, "")
        sc = res.get("score") or {}
        print(f"\npost-chain score: {sc.get('pct')}  reloc_equal={sc.get('reloc_equal')}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
