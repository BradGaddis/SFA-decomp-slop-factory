#!/usr/bin/env python3
"""Give every DOL output section retail's start address by declaring retail's alignment.

The retail DOL header stores each section's start address and the size it occupied in
the image. Those sizes are the *padded* sizes: every one is a multiple of 0x20, and every
section start is a multiple of 0x20 too. mwld aligns a section's start only, and dtk's
elf2dol rounds each stored section size up to 0x20, so the link reproduces retail
exactly when every output section declares that same alignment: the bytes between the
last content byte and the aligned end are zeros, which is what retail stores as well.

dtk writes the ldscript from the per-section `align:` values in splits.txt, and those
describe the *start* alignment a split needs - some .init/.text splits begin at offsets
that are only 4-aligned, and `dtk dol split` rejects a split that does not satisfy its
section's alignment. Raising the value in splits.txt therefore breaks the split, so the
alignment is applied to the generated ldscript instead: the split is untouched and only
the link changes.

    python3 tools/lcf_align.py --apply     # rewrite ALIGN() in the DOL ldscript
    python3 tools/lcf_align.py --verify    # after linking: ELF vs retail DOL, per section
    python3 tools/lcf_align.py --check     # non-zero exit when the ldscript is not aligned
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
DOL = ROOT / "orig" / VERSION / "sys" / "main.dol"
SECTION_RE = re.compile(r"^(\s*)([.\w]+)\s+ALIGN\((0x[0-9a-fA-F]+)\):", re.M)


def gcd(a: int, b: int) -> int:
    while b:
        a, b = b, a % b
    return a


def dol_sections() -> list[tuple[int, int]]:
    """(address, padded size) for every section the retail DOL stores, in image order."""
    head = DOL.read_bytes()[:0xE0]
    text_off = struct.unpack_from(">7I", head, 0x00)
    data_off = struct.unpack_from(">11I", head, 0x1C)
    text_addr = struct.unpack_from(">7I", head, 0x48)
    data_addr = struct.unpack_from(">11I", head, 0x64)
    text_size = struct.unpack_from(">7I", head, 0x90)
    data_size = struct.unpack_from(">11I", head, 0xAC)
    out: list[tuple[int, int]] = []
    for addr, _off, size in zip(text_addr, text_off, text_size):
        if addr and size:
            out.append((addr, size))
    for addr, _off, size in zip(data_addr, data_off, data_size):
        if addr and size:
            out.append((addr, size))
    out.sort()
    return out


def quantum() -> int:
    """The alignment retail's linker applied at every section boundary."""
    if not DOL.is_file():
        sys.exit(f"lcf_align: {DOL.relative_to(ROOT)} is missing; cannot derive section alignment")
    q = 0
    for addr, size in dol_sections():
        q = gcd(gcd(q, size), addr)
    if q & (q - 1):
        sys.exit(f"lcf_align: retail DOL sizes/starts share no power-of-two alignment ({q:#x})")
    return max(q, 4)


def ldscripts() -> list[Path]:
    cfg = ROOT / "build" / VERSION / "config.json"
    if not cfg.is_file():
        return []
    data = json.loads(cfg.read_text())
    # The DOL only. A retail REL packs its sections with no padding, so its ldscript must
    # keep the alignments dtk derived from the REL itself.
    module = data
    path = module.get("ldscript")
    return [ROOT / path] if path else []


def align_lcf(path: Path, q: int, apply: bool) -> bool:
    text = path.read_text()
    changed = False

    def repl(m: re.Match[str]) -> str:
        nonlocal changed
        name, old = m.group(2), int(m.group(3), 16)
        new = max(old, q)
        if new != old:
            changed = True
        return f"{m.group(1)}{name} ALIGN(0x{new:X}):"

    new_text = SECTION_RE.sub(repl, text)
    if changed and apply:
        path.write_text(new_text)
    return changed


def elf_sections(path: Path) -> list[tuple[str, int, int, int]]:
    """(name, address, size, flags) for every allocated PROGBITS section, in address order."""
    data = path.read_bytes()
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        sys.exit(f"lcf_align: {path} is not a big-endian ELF32")
    (shoff,) = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    heads = [struct.unpack_from(">IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    name_off, _t, _f, addr, _off, size, _lk, _inf, _al, _es = heads[shstrndx]
    strtab = data[_off:]
    out = []
    for h in heads:
        sh_name, sh_type, sh_flags, sh_addr, _o, sh_size = h[0], h[1], h[2], h[3], h[4], h[5]
        if sh_type != 1 or not (sh_flags & 0x2) or sh_size == 0:
            continue
        end = strtab.index(b"\0", sh_name)
        out.append((strtab[sh_name:end].decode(), sh_addr, sh_size, sh_flags))
    out.sort(key=lambda s: s[1])
    return out


def verify(q: int) -> int:
    elf = ROOT / "build" / VERSION / "main.elf"
    if not elf.is_file():
        print(f"lcf_align: {elf} does not exist yet")
        return 1
    ours = elf_sections(elf)
    retail = dol_sections()
    bad = 0
    if len(ours) != len(retail):
        print(f"lcf_align: {len(ours)} stored section(s) linked, retail has {len(retail)}")
        return 1
    for (name, addr, size, _flags), (raddr, rsize) in zip(ours, retail):
        want = -(-size // q) * q
        ok = addr == raddr and want == rsize
        bad += not ok
        print(f"  {name:12} elf {addr:#010x} {size:#08x} | retail {raddr:#010x} {rsize:#08x} "
              f"{'ok' if ok else 'DIFF'}")
    return 1 if bad else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--verify", action="store_true")
    args = ap.parse_args(argv)
    q = quantum()
    if args.verify:
        rc = verify(q)
        print(f"lcf_align: section layout {'matches' if rc == 0 else 'does NOT match'} retail "
              f"(alignment {q:#x})")
        return rc
    touched = 0
    for path in ldscripts():
        if not path.is_file():
            continue
        changed = align_lcf(path, q, args.apply)
        touched += changed
        if changed and not args.apply:
            print(f"lcf_align: {path} needs ALIGN({q:#x}) on its short sections")
    if args.check:
        return 1 if touched else 0
    if touched:
        print(f"lcf_align: aligned the section table of {touched} DOL linker script(s) to {q:#x}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
