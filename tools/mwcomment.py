#!/usr/bin/env python3
"""Keep a Metrowerks object's `.comment` array in step with its symbol table.

WHY THIS EXISTS
---------------
MWCC writes `.comment` as a *parallel array* to `.symtab`: a 0x2C-byte header
followed by one 8-byte record per symbol, in symbol order.  objdiff reads it
that way, and — the part that matters for the image — **mwldeppc reads it too**.

A handful of post steps (`link_alias`, `extab_rename`, `local_sym_alias`)
rename symbols by shelling out to `powerpc-eabi-objcopy --redefine-sym`.  GNU
objcopy rebuilds the symbol table rather than patching it: symbols move (locals
first), and the `.comment` array is left describing the *old* order.  Every
section can still be byte-identical to retail, every relocation can still name
the right symbol, and the unit can still score 100% — and the link can still
produce a different image, because the record that used to mark a private
`.sdata2` pool object (kind 0x08) now sits on the unit's `@eti_` extabindex
object.  mwldeppc then emits a 16-byte extabindex entry instead of retail's
12-byte one, which grows `extabindex` by 4 bytes per affected object, moves
`.text` by the LCF's ALIGN(0x20), and changes the absolute main addresses that
every REL has baked into its relocation addends.  The unit is exact; the image
is not.

So after any objcopy-driven rename, re-derive the parenthesised array: one
record per symbol of the *new* symbol table, with the kind field taken from the
symbol itself and the remaining bytes (visibility / activation flags) carried
over from the matching old record.

    python3 tools/mwcomment.py <object.o>   # flag a stale pool marker on extab symbols

    from mwcomment import snapshot, resync
    snap = snapshot(path); objcopy(...); resync(snap, path)

The kind field is derived the way MWCC derives it: 0 for an undefined symbol,
1 for STT_FILE, 4 for anything else that is defined.  0x08 only ever appears on
symbols that live in a private section (a compiler pool), and those sections do
not survive `tools/pool_sym.py`, so a rebuilt record never needs it.
"""
from __future__ import annotations

import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

COMMENT_MAGIC = b"CodeWarrior"
COMMENT_HEADER_SIZE = 0x2C
COMMENT_SYM_SIZE = 8


def symbols(path: Path) -> list[dict]:
    """The symbol table, with the section name resolved for each entry."""
    with open(path, "rb") as fh:
        elf = ELFFile(fh)
        symtab = elf.get_section_by_name(".symtab")
        if symtab is None:
            return []
        out = []
        for sym in symtab.iter_symbols():
            shndx = sym["st_shndx"]
            sec = ""
            if isinstance(shndx, int) and 0 < shndx < elf.num_sections():
                sec = elf.get_section(shndx).name
            out.append({
                "name": sym.name,
                "sec": sec,
                "value": sym["st_value"],
                "size": sym["st_size"],
                "type": sym["st_info"]["type"],
                "undef": shndx in (0, "SHN_UNDEF"),
            })
        return out


def records(path: Path) -> tuple[int, list[bytes]] | None:
    """(file offset of the record array, records) or None when absent/foreign."""
    with open(path, "rb") as fh:
        elf = ELFFile(fh)
        sec = elf.get_section_by_name(".comment")
        if sec is None:
            return None
        blob = sec.data()
        if len(blob) < COMMENT_HEADER_SIZE + COMMENT_SYM_SIZE:
            return None
        if blob[:len(COMMENT_MAGIC)] != COMMENT_MAGIC:
            return None
        body = blob[COMMENT_HEADER_SIZE:]
        recs = [body[i:i + COMMENT_SYM_SIZE]
                for i in range(0, len(body) - COMMENT_SYM_SIZE + 1, COMMENT_SYM_SIZE)]
        return sec["sh_offset"] + COMMENT_HEADER_SIZE, recs


def kind(sym: dict) -> int:
    if sym["type"] == "STT_FILE":
        return 1
    if sym["undef"]:
        return 0
    return 4


def snapshot(path: Path) -> dict:
    """The two arrays as they are before an objcopy pass."""
    got = records(path)
    return {"symbols": symbols(path), "comment": got}


def rebuild(before: dict, path: Path) -> list[bytes]:
    """Records for `path`'s current symbol table, carrying flags across by match."""
    now = symbols(path)
    got = records(path)
    if got is None:
        # No CodeWarrior comment section: nothing to keep in step.
        return []
    base, old = got
    if len(old) != len(now):
        # objcopy does not change the symbol count for a redefine/globalize pass; a
        # mismatch means this object was rewritten in a way this tool cannot describe,
        # and guessing would put a wrong array in front of the linker.
        raise SystemExit(
            f"mwcomment: {path.name}: .comment has {len(old)} records for "
            f"{len(now)} symbols - refusing to guess")
    by_name = {(s["name"], s["sec"], s["value"], s["size"]): r
               for s, r in zip(before["symbols"], before.get("comment", (0, []))[1])}
    by_place = {(s["sec"], s["value"], s["size"]): r
                for s, r in zip(before["symbols"], before.get("comment", (0, []))[1])}
    out = []
    for sym in now:
        rec = (by_name.get((sym["name"], sym["sec"], sym["value"], sym["size"]))
               or by_place.get((sym["sec"], sym["value"], sym["size"])))
        tail = rec[4:] if rec else b"\0" * (COMMENT_SYM_SIZE - 4)
        out.append(kind(sym).to_bytes(4, "big") + tail)
    return out, base


def resync(before: dict, path: Path) -> bool:
    """Rewrite the kind field of every record to match `path`'s symbol table."""
    try:
        built, base = rebuild(before, path)
    except ValueError:
        return False
    if not built:
        return False
    data = bytearray(path.read_bytes())
    changed = False
    for i, rec in enumerate(built):
        at = base + i * COMMENT_SYM_SIZE
        if data[at:at + COMMENT_SYM_SIZE] != rec:
            data[at:at + COMMENT_SYM_SIZE] = rec
            changed = True
    if changed:
        path.write_bytes(bytes(data))
    return changed


def audit(path: Path) -> list[int]:
    """Symbols defined in extab/extabindex whose record still carries the pool marker.

    0x08 is what MWCC writes for an object that lives in a private, non-retail section (a
    compiler pool).  `tools/pool_sym.py` deletes those sections, so a record that keeps the
    marker describes a symbol that is no longer a pool object - and mwldeppc answers it with
    a 16-byte extabindex entry where retail has a 12-byte one.  That is the whole failure
    class, so it is the only thing worth reporting here.
    """
    got = records(path)
    if got is None:
        return []
    _base, recs = got
    bad = []
    for i, sym in enumerate(symbols(path)):
        if i >= len(recs):
            break
        if sym["sec"] in ("extab", "extabindex") and recs[i][:4] == b"\0\0\0\x08":
            bad.append(i)
    return bad


def main(argv: list[str]) -> int:
    if not argv:
        sys.exit("usage: mwcomment.py <object.o> [...]")
    drift = 0
    for name in [a for a in argv if not a.startswith("-")]:
        path = Path(name)
        if not path.is_file():
            continue
        bad = audit(path)
        if bad:
            drift += 1
            syms = symbols(path)
            names = [syms[i]["name"] or f"<{syms[i]['sec']}+{syms[i]['value']:#x}>" for i in bad]
            print(f"mwcomment: {path.name}: pool marker on extab symbol(s) {names}")
    return 1 if drift else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
