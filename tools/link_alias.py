#!/usr/bin/env python3
"""Point a unit's unresolved references at the symbol names the split actually defines.

An SDK-derived source calls the library's own private helpers by their SDK names
(`__AXGetStackHead`, `__cvt_fp2unsigned`, `__CARDBlock`). The split knows those objects by the
names dtk gave them (`fn_80146...`, `lbl_802F9820`), so the object compiles, scores 100% against
its own retail object, and then fails to link.

The retail object is the authority: its relocations name the symbols the shipped build used. Pair
the two `.text` relocation streams positionally — the bytes already agree, so the k-th call is the
same call — and rename every candidate symbol whose name is undefined in the tree to the retail
name at the same slot. Renaming a symbol does not change a single instruction; it only tells the
linker what the shipped build called.

    python3 tools/link_alias.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mwcomment  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / "build" / "tools" / "binutils"


def relocations(obj: Path) -> list[tuple[str, str, bool]]:
    """[(offset, symbol, defined)] for .text, in file order."""
    out = subprocess.run([str(BIN / "powerpc-eabi-readelf"), "-rW", str(obj)],
                         capture_output=True, text=True).stdout
    cur, rows = "", []
    for line in out.splitlines():
        if line.startswith("Relocation section"):
            cur = line.split("'")[1]
            cur = cur[6:] if cur.startswith(".rela") else cur[4:]
            continue
        if cur != "text":
            continue
        parts = line.split()
        if len(parts) >= 5 and len(parts[0]) == 8:
            rows.append((parts[0].lower(), parts[4].split("+")[0]))
    return [(off, sym, False) for off, sym in rows]


def defined_symbols(obj: Path) -> set[str]:
    out = subprocess.run([str(BIN / "powerpc-eabi-nm"), "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    syms = set()
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3:
            syms.add(parts[2])
    return syms


def tree_symbols() -> set[str]:
    names: set[str] = set()
    for f in [ROOT / "config" / "GF7E01" / "symbols.txt"] + sorted(
            (ROOT / "config" / "GF7E01").glob("*/symbols.txt")):
        if f.is_file():
            for line in f.read_text(errors="replace").splitlines():
                name = line.split("=")[0].strip()
                if name and not name.startswith("//"):
                    names.add(name)
    return names


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: link_alias.py <candidate.o> <retail.o>", file=sys.stderr)
        return 1
    cand, retail = Path(argv[0]), Path(argv[1])
    if not cand.is_file() or not retail.is_file():
        return 0
    own = defined_symbols(cand)
    known = tree_symbols() | own
    a = relocations(cand)
    b = relocations(retail)
    if len(a) != len(b):
        # Different shapes mean the object is not a match yet; leave it alone.
        return 0
    pairs: dict[str, str] = {}
    for (off_a, sym_a, _), (off_b, sym_b, _) in zip(a, b):
        # MWCC <1.3 records R_PPC_EMB_SDA21 at instruction+2 while GNU as and MWCC >=1.3
        # record it at the instruction address; mask so the same field still lines up.
        if (int(off_a, 16) & ~3) != (int(off_b, 16) & ~3) or sym_a == sym_b:
            continue
        if sym_b.startswith("@") or sym_b.startswith(".LC"):
            continue
        # A *defined* compiler-local symbol is a pool/jump-table entry that must keep its
        # local binding (local_sym_alias renames those by address). An *undefined* one is a
        # reference mwcc emitted to a name the shipped build spelled differently - OSAlloc's
        # pool reference is `@243` here and `lbl_802626C8` in retail's own object, at the
        # same slot with the same type - so it is renamed exactly like any other reference.
        # Never rename a symbol the object DEFINES. Renaming a definition to retail's name makes
        # this object a second owner of a symbol another object already defines - stateBusy's
        # file-static became lbl_80386640, which auto_10_803865D8_sbss owns, and the link died
        # with 'multiply-defined'. Only undefined references are aliased here; a unit's own
        # definition is renamed by the shim in verify(), which knows the split's name.
        if sym_a in own:
            continue
        if sym_a in known:
            continue
        if not re.match(r"^(?:__)?[A-Za-z_]\w*$", sym_b):
            continue
        # Two different unresolved names must not collapse onto one target: objcopy refuses
        # a symbol that is the target of two redefinitions, and one of the two aliases is wrong.
        if sym_b in pairs.values():
            continue
        pairs[sym_a] = sym_b
    if not pairs:
        return 0
    args = [str(BIN / "powerpc-eabi-objcopy")]
    for old, new in sorted(pairs.items()):
        args += ["--redefine-sym", f"{old}={new}"]
    args.append(str(cand))
    # objcopy rebuilds the symbol table; MWCC's `.comment` is indexed by symbol number and
    # mwldeppc reads it, so it has to be re-derived after the rename or the link can write
    # a different extabindex than retail for a unit that scores 100%.
    snap = mwcomment.snapshot(cand)
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"link_alias: {cand.name}: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    mwcomment.resync(snap, cand)
    print(f"link_alias: {cand.name}: {len(pairs)} reference(s) retargeted "
          f"({', '.join(f'{o}->{n}' for o, n in list(pairs.items())[:3])})", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
