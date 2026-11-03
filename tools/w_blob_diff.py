#!/usr/bin/env python3
"""w_blob_diff.py - instruction-level diff that survives an insertion.

A candidate that is one instruction short of retail makes every later word differ
in a plain index comparison (125 "differences" for one missing `addic.`), which
hides how close it actually is.  This aligns the two instruction streams with
difflib and prints only real insertions/deletions/replacements.

usage: w_blob_diff.py <unit> <source.c> [--compiler GC/1.3]
"""
import sys, difflib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M


def stream(path, retail=False):
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "-r", "--section=.text",
               str(path)])
    out = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                bytes.fromhex(p[1].replace(" ", ""))
            except ValueError:
                continue
            # keep mnemonic + operand text but drop absolute targets of branches and
            # the relocated immediates, which the split object stores as 0 anyway
            txt = p[2].strip()
            out.append(txt)
        elif len(p) >= 2 and p[0].strip().endswith(":") and "R_PPC" in p[-1]:
            if out:
                out[-1] = out[-1] + "   [" + p[-1].strip() + "]"
    return out


def main():
    unit = sys.argv[1]
    src = Path(sys.argv[2])
    comp = "GC/1.3"
    if "--compiler" in sys.argv:
        comp = sys.argv[sys.argv.index("--compiler") + 1]
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    obj = Path("/var/tmp/w_blob/tmp/diff.o")
    ok, log, used = M.build_like_install(src, obj, comp,
                                         ["-O4,p", "-sdata", "0", "-sdata2", "0"], retail)
    if not ok:
        print("FAIL", log[-800:])
        return 2
    a, b = stream(obj), stream(retail)
    print(f"{unit}: candidate {len(a)} words, retail {len(b)} words")
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    nd = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        nd += 1
        print(f"  {tag}: cand[{i1}:{i2}] retail[{j1}:{j2}]")
        for x in a[i1:i2]:
            print(f"     - {x}")
        for y in b[j1:j2]:
            print(f"     + {y}")
    print(f"{nd} edit group(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
