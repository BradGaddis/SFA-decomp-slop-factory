#!/usr/bin/env python3
"""Score one candidate source against a joined TU and print an aligned instruction diff.

`tu_join --score` answers "how many bytes" per member; a matching loop needs
"which instruction", for every member, after one compile. This compiles the
candidate once against the concatenation of the members' retail `.text` (the same
reference `tu_join --score` uses), then aligns each member's window on its own and
prints the first diverging instructions side by side.

    python3 tools/w_pool_grind.py --units main:auto_fn_80020344_text,main:auto_fn_800203E4_text \
        --source /var/tmp/w_pool/proof/tu.c --flags "-Cpp_exceptions on"

A member is reported exact only when its whole `.text` window is equal; branch
displacements to symbols outside the TU differ by construction (retail's object
is carved from the linked image), so those words are shown with `~` and are not
counted as a difference.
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


def disasm(code: bytes) -> list[str]:
    if Cs is None:
        return [f"{int.from_bytes(code[i:i+4], 'big'):08X}" for i in range(0, len(code), 4)]
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.skipdata = True
    return [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(code, 0)]


def is_branch(word: bytes) -> bool:
    return (word[0] & 0xFC) == 0x48 or (word[0] == 0x4B)  # b / bl


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="")
    ap.add_argument("--show", type=int, default=8)
    ap.add_argument("--obj")
    a = ap.parse_args(argv)

    units = [u if ":" in u else f"main:{u}" for u in a.units.split(",")]
    module = units[0].rpartition(":")[0] or "main"
    want_parts, names = [], []
    for u in units:
        stem = u.rpartition(":")[2]
        obj = (ROOT / "build" / "GF7E01" / "obj" if module == "main"
               else ROOT / "build" / "GF7E01" / module / "obj") / f"{stem}.o"
        want_parts.append(M.section_bytes(obj).get(".text", b""))
        names.append(stem)
    obj = Path(a.obj) if a.obj else (ROOT / "build" / "scratch" / "tujoin"
                                     / f"{module}__{names[0]}.grind.o")
    ok, log = M.build(Path(a.source), obj, a.compiler, a.flags.split())
    if not ok:
        print("COMPILE FAIL\n" + (log or "")[-3000:])
        return 1
    got = M.section_bytes(obj).get(".text", b"")
    print(f"candidate .text {len(got)} B, retail {sum(len(w) for w in want_parts)} B")
    # A member's window is anchored on the symbol the member's retail object
    # defines, not on the running sum: one extra instruction in member 1 shifts
    # every later window and makes an exact member look wrong.
    import tu_join as J
    cand_at = {}
    for name, _bind, _typ, shndx, value, _size in J.elf_symbols(obj):
        if name and shndx:
            cand_at.setdefault(name, value)
    off = 0
    exact = 0
    # A member's window is anchored on its own symbol, so a source that lists the
    # members out of order scores exact per member and still links to a different
    # image. `units` is given in retail address order, so the anchors must ascend.
    anchors = []
    for stem in names:
        retail_names = M.defined_global_text(
            (ROOT / "build" / "GF7E01" / "obj" if module == "main"
             else ROOT / "build" / "GF7E01" / module / "obj") / f"{stem}.o")
        anchors.append(next((cand_at[n] for n in retail_names if n in cand_at), None))
    present = [a for a in anchors if a is not None]
    if present != sorted(present):
        print("  MEMBER ORDER: the candidate defines the members out of retail order "
              + str([(n, hex(a)) for n, a in zip(names, anchors) if a is not None])
              + " - the image will differ even when every window is exact")
    for stem, want, anchor in zip(names, want_parts, anchors):
        if anchor is not None:
            off = anchor
        mine = got[off:off + len(want)]
        if mine == want:
            print(f"  {stem}: EXACT ({len(want)} B)")
            exact += 1
            off += len(want)
            continue
        n = sum(1 for x, y in zip(mine, want) if x == y)
        print(f"  {stem}: {100.0 * n / max(1, len(want)):6.2f}% ({len(want)} B) "
              f"mine={len(mine)} B")
        mi, wi = disasm(mine), disasm(want)
        shown = 0
        for i in range(max(len(mi), len(wi))):
            m = mi[i] if i < len(mi) else "<end>"
            w = wi[i] if i < len(wi) else "<end>"
            ww = want[i * 4:i * 4 + 4]
            if m == w:
                continue
            tag = "~" if len(ww) == 4 and is_branch(ww) else "!"
            print(f"   {tag} +0x{i * 4:03X}  mine: {m:28s} retail: {w}")
            shown += 1
            if shown >= a.show:
                print("   ...")
                break
        off += len(want)
    print(f"{exact}/{len(names)} members exact")
    return 0 if exact == len(names) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
