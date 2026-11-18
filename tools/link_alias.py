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
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mwcomment  # noqa: E402
from w_jt5_reg_alias import Elf  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / "build" / "tools" / "binutils"


_SUFFIX_ALIAS = re.compile(r"^(.*)_([0-9]+)$")


def suffix_delta(old: str, new: str) -> int:
    """The addend a `base_N -> base` rename must carry (0 for a plain alias).

    Retail names an interior address as `lbl_X + 8`; MWCC mangles the same address as
    `lbl_X_8`. Renaming without moving 8 into the addend links `lbl_X + 0` and is silently
    8 bytes wrong (defect #921).
    """
    m = _SUFFIX_ALIAS.match(old)
    if m and m.group(1) == new:
        return int(m.group(2))
    return 0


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


# symbols.txt names a shared local `@NN`; dtk's split objects and every retail relocation
# spell the same symbol `@NN_XXXXXXXX` (the address is appended so one `@13` per address can
# coexist). `auto_07_802624C0_data.o` defines `@13_80262EE8` and `@87_802631C4`, so a
# relocation to either is resolvable - but only the bare `@NN` was in this set, which made
# every such reference look unowned and is why `main:__OSUnhandledException` could not be
# pointed at the jump table the data unit already provides.
_SPLIT_LOCAL_RX = re.compile(r"^(@\d+)\s*=\s*[^:]+:0x([0-9A-Fa-f]+)")


def tree_symbols() -> set[str]:
    names: set[str] = set()
    for f in [ROOT / "config" / "GF7E01" / "symbols.txt"] + sorted(
            (ROOT / "config" / "GF7E01").glob("*/symbols.txt")):
        if f.is_file():
            for line in f.read_text(errors="replace").splitlines():
                name = line.split("=")[0].strip()
                if not name or name.startswith("//"):
                    continue
                names.add(name)
                m = _SPLIT_LOCAL_RX.match(line)
                if m:
                    names.add(f"{m.group(1)}_{m.group(2).upper()}")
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
    # Retail names an interior address two ways: a distinct symbol (`lbl_X`) or one symbol
    # plus an ADDEND (`lbl_X + 8`). MWCC mangles the same address as `lbl_X_8`, so the rename
    # has to carry the suffix into the relocation addend - otherwise the object links
    # `lbl_X + 0` and is silently 8 bytes wrong (defect #921, main:fn_8014AB3C family).
    addend_delta: dict[str, int] = {}
    seen_targets: set[tuple[str, int]] = set()
    for (off_a, sym_a, _), (off_b, sym_b, _) in zip(a, b):
        # MWCC <1.3 records R_PPC_EMB_SDA21 at instruction+2 while GNU as and MWCC >=1.3
        # record it at the instruction address; mask so the same field still lines up.
        if (int(off_a, 16) & ~3) != (int(off_b, 16) & ~3) or sym_a == sym_b:
            continue
        if sym_b.startswith("@"):
            # dtk spells a shared local `@NN_address`; that is the name the split data unit
            # defines (`auto_07_802624C0_data.o: D @87_802631C4`), so a reference to it is as
            # resolvable as any other. Anything else starting with `@` is compiler-local.
            if not re.match(r"^@\d+_[0-9A-Fa-f]+$", sym_b) or sym_b not in known:
                continue
        elif sym_b.startswith(".LC"):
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
        if not (re.match(r"^(?:__)?[A-Za-z_]\w*$", sym_b)
                or re.match(r"^@\d+_[0-9A-Fa-f]+$", sym_b)):
            continue
        # `lbl_80385120_8` -> `lbl_80385120` with addend +8.
        delta = suffix_delta(sym_a, sym_b)
        # Two different unresolved names must not collapse onto one target: objcopy refuses
        # a symbol that is the target of two redefinitions, and one of the two aliases is wrong.
        if (sym_b, delta) in seen_targets:
            continue
        seen_targets.add((sym_b, delta))
        pairs[sym_a] = sym_b
        if delta:
            addend_delta[sym_a] = delta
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
    before = cand.read_bytes()
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"link_alias: {cand.name}: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    if addend_delta:
        # objcopy renames a symbol but cannot carry a `_N` suffix into the addend, so the
        # relocation would read `sym+0` instead of `sym+N`. Patch .rela.text directly and
        # prove the patch landed; a silent 8-byte error must never reach the link.
        renamed = {new: addend_delta[old] for old, new in pairs.items()
                   if old in addend_delta}
        elf = Elf(cand)
        syms = elf.symbols()
        name_of = {i: (s.get("name") if isinstance(s, dict) else getattr(s, "name", ""))
                   for i, s in enumerate(syms)}
        patched = 0
        for r in elf.relocs():
            d = renamed.get(name_of.get(r["sym"], ""))
            if d:
                elf.set_addend(r, r["addend"] + d)
                patched += 1
        if not patched:
            cand.write_bytes(before)
            print(f"link_alias: {cand.name}: refused: needed to add "
                  f"{renamed} to relocation addends but no relocation referenced the renamed "
                  f"symbol; restored the object (defect #921)", file=sys.stderr)
            return 1
        cand.write_bytes(bytes(elf.raw))
        print(f"link_alias: {cand.name}: {patched} relocation addend(s) adjusted for "
              f"suffixed aliases", file=sys.stderr)
    mwcomment.resync(snap, cand)
    print(f"link_alias: {cand.name}: {len(pairs)} reference(s) retargeted "
          f"({', '.join(f'{o}->{n}' for o, n in list(pairs.items())[:3])})", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
