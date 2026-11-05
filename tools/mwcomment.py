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
from contextlib import contextmanager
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
        if rec is not None:
            # The first word is NOT purely derivable from the symbol: mwcc stores the
            # symbol's alignment class there (0x08 for an 8-byte-aligned object such as a
            # `.sdata2` double), and mwldeppc honours it when placing small data. objcopy
            # renames and reorders but never changes a symbol's section/offset/size, so a
            # record matched by name or place is already correct and must be carried
            # whole. Re-deriving `kind()` (which only knows 0/1/4) drops the 0x08; the
            # linker then 4-aligns the object, the 4-byte pad before a double disappears,
            # and it plus every symbol after it moves down by four bytes - a byte-exact
            # object that links to a different image.
            out.append(rec)
        else:
            out.append(kind(sym).to_bytes(4, "big") + b"\0" * (COMMENT_SYM_SIZE - 4))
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


def misaligned(path: Path) -> list[int]:
    """Record indices whose kind word contradicts the symbol now sitting on it.

    The array is positional - record[i] belongs to symbol[i] - so a step that *deletes*
    symbols (`objcopy --remove-section`, `--strip-symbol`) leaves it one record short of
    describing itself: every record after the first deletion now sits on the wrong symbol.
    The kind word is the tell. MWCC writes 0 for an undefined symbol, 1 for STT_FILE and
    4 or 8 for a defined one, so an undefined symbol carrying 4/8, or a defined one
    carrying 0/1, proves the array has slid.

    mwldeppc believes the kind word. A private-pool record (kind 8, `.sdata2` double) that
    has slid onto the unit's `.text` function makes the linker 8-align that object's
    contribution: it inserts a four-byte pad before the function, moves every later
    address, and rewrites the whole image (measured: main:fn_8015966C, whose `.text` was
    byte-identical and whose `.text` sh_addralign was 4 in both objects).
    """
    got = records(path)
    if got is None:
        return []
    _base, recs = got
    bad = []
    for i, sym in enumerate(symbols(path)):
        if i >= len(recs):
            break
        want_defined = not (sym["undef"] or sym["type"] == "STT_FILE")
        has_defined = recs[i][:4] not in (b"\0\0\0\0", b"\0\0\0\x01")
        if want_defined != has_defined:
            bad.append(i)
    return bad


def sync_from_retail(path: Path, retail: Path) -> int:
    """Copy retail's `.comment` record onto every symbol retail also defines.

    A post step can reach the right name, offset and size and still leave the symbol with
    the wrong *record*: `drop_blob --rename` re-labels `static u32 Type[4]` as dtk's
    `lbl_802DE8F0` and the record it started with describes a different object (kind 1 and
    a zero flag word instead of kind 4 / 0x80000). mwldeppc reads those words: with the
    stale records the linker gave the unit's `.bss` 0x40 bytes instead of 0x50 and dropped
    `lbl_802DE930` outright, moving every later .bss symbol 16 bytes early (main:fn_80141CEC,
    1,634-byte diff). Retail's own array is the authority; match on
    (name, value, size, section), which is exact for a shared symbol.

    Returns the number of records rewritten.
    """
    got = records(path)
    other = records(retail)
    if got is None or other is None:
        return 0
    base, recs = got
    by_key = {}
    for sym, rec in zip(symbols(retail), other[1]):
        if sym["name"]:
            by_key.setdefault((sym["name"], sym["value"], sym["size"], sym["sec"]), rec)
    changed = 0
    out = list(recs)
    for i, sym in enumerate(symbols(path)):
        if i >= len(out) or not sym["name"] or sym["undef"]:
            continue
        rec = by_key.get((sym["name"], sym["value"], sym["size"], sym["sec"]))
        if rec is not None and out[i] != rec:
            out[i] = rec
            changed += 1
    if not changed:
        return 0
    data = bytearray(path.read_bytes())
    for i, rec in enumerate(out):
        data[base + i * COMMENT_SYM_SIZE:base + (i + 1) * COMMENT_SYM_SIZE] = rec
    path.write_bytes(bytes(data))
    return changed


def record_map(path: Path) -> dict[str, bytes]:
    """name -> 8-byte `.comment` record, from an object that has a faithful array."""
    got = records(path)
    if got is None:
        return {}
    out = {}
    for sym, rec in zip(symbols(path), got[1]):
        if sym["name"] and sym["name"] not in out:
            out[sym["name"]] = rec
    return out


def realign(before: dict, path: Path, hint: dict[str, bytes] | None = None) -> bool:
    """Rewrite `.comment` with exactly one record per symbol, carrying records across.

    `before` is a `snapshot` taken *before* the step that changed the symbol table.  Every
    symbol now present is matched back to its old record by (name, section, value, size)
    and, failing that (objcopy drops names, and renames change them), by (section, value,
    size), so the 8-byte record - kind word and flag word alike - is kept verbatim; only
    its *position* is restored to the one the new symbol table demands.  Removed symbols
    lose their record, added ones (objcopy --add-symbol, wfin_reloc_pair's slot names) get
    the derived kind, which is always 0 because those are undefined.

    ORDER IS THE WHOLE POINT.  objcopy rewrites the symbol table in its own order - locals
    first, then globals, and a newly added symbol lands in the graded middle - so "append
    one record at the end" (what `ensure` does) leaves record[i] describing symbol[i-1]
    from the insertion point on.  mwldeppc then mis-reads the array: a kind-8 record on a
    `.text` function 8-aligns the object (main:GXSetChanAmbColor, 575,953-byte image diff),
    and a shuffled array truncates a `.data` section at the last pool symbol
    (main:fn_8013FB18, 211,323-byte diff, 340 bytes of VI debug strings dropped).
    """
    from elftools.elf.elffile import ELFFile as _ELF
    import subprocess
    import tempfile
    from collections import defaultdict, deque

    got = records(path)
    if got is None or before.get("comment") is None:
        return False
    now = symbols(path)
    old_syms = before["symbols"]
    old_recs = before["comment"][1]
    old_ids = [(s["name"], s["sec"], s["value"], s["size"]) for s in old_syms]
    now_ids = [(s["name"], s["sec"], s["value"], s["size"]) for s in now]
    if old_ids == now_ids:
        return False
    by_name = defaultdict(deque)
    by_place = defaultdict(deque)
    for i, (s, r) in enumerate(zip(old_syms, old_recs)):
        by_name[(s["name"], s["sec"], s["value"], s["size"])].append((i, r))
        by_place[(s["sec"], s["value"], s["size"])].append((i, r))
    used: set[int] = set()
    out: list[bytes | None] = [None] * len(now)
    for pos, sym in enumerate(now):
        q = by_name.get((sym["name"], sym["sec"], sym["value"], sym["size"]))
        while q:
            i, r = q.popleft()
            if i not in used:
                used.add(i)
                out[pos] = r
                break
    for pos, sym in enumerate(now):
        if out[pos] is not None:
            continue
        q = by_place.get((sym["sec"], sym["value"], sym["size"]))
        rec = None
        while q:
            i, r = q.popleft()
            if i not in used:
                used.add(i)
                rec = r
                break
        if rec is None:
            # A symbol with no record in the pre-image is one the post chain added
            # (objcopy --add-symbol, wfin_reloc_pair's slot names). Prefer the record the
            # retail split object carries for the same name - the kind word is the
            # alignment class the linker honours (`lbl_80386686` is a two-byte object whose
            # record says 1, not 4, and a derived 4 moves it to 0x80386688). Fall back to
            # kind 4 plus the 0x80000 flag word that nearly every defined retail symbol has.
            rec = (hint or {}).get(sym["name"])
        if rec is None:
            k = kind(sym)
            rec = (k.to_bytes(4, "big")
                   + (0x00080000 if k == 4 else 0).to_bytes(4, "big"))
        out[pos] = rec
    with open(path, "rb") as fh:
        sec = _ELF(fh).get_section_by_name(".comment")
        if sec is None:
            return False
        header = sec.data()[:COMMENT_HEADER_SIZE]
    data = header + b"".join(out)
    objcopy = Path(__file__).resolve().parents[1] / "build/tools/binutils/powerpc-eabi-objcopy"
    with tempfile.TemporaryDirectory(dir=str(path.parent)) as td:
        blob = Path(td) / "comment.bin"
        blob.write_bytes(data)
        dest = Path(td) / "out.o"
        proc = subprocess.run([str(objcopy), f"--update-section=.comment={blob}",
                               str(path), str(dest)], capture_output=True, text=True)
        if proc.returncode:
            raise SystemExit(f"mwcomment: realign {path.name}: {proc.stderr.strip()}")
        path.write_bytes(dest.read_bytes())
    return True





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


def _repack(path: Path, elf) -> None:
    """Write `elf` back with its current section data (same layout rules as pool_sym)."""
    import struct
    new_sections = elf.sections
    names = [s.name for s in new_sections]
    shstr = bytearray(b"\0")
    offsets = {}
    for i, name in enumerate(names):
        if not name:
            offsets[i] = 0
            continue
        offsets[i] = len(shstr)
        shstr += name.encode() + b"\0"
    si = elf.e_shstrndx
    new_sections[si].data = bytes(shstr)
    new_sections[si].size = len(shstr)
    out = bytearray(b"\0" * 52)
    for sec in new_sections:
        if sec.type == 8:  # SHT_NOBITS
            sec.offset = len(out)
            continue
        align = max(1, sec.align)
        while len(out) % align:
            out += b"\0"
        sec.offset = len(out)
        sec.size = len(sec.data)
        out += sec.data
    while len(out) % 4:
        out += b"\0"
    e_shoff = len(out)
    for i, sec in enumerate(new_sections):
        out += struct.pack(">IIIIIIIIII", offsets[i], sec.type, sec.flags,
                           sec.addr, sec.offset, sec.size, sec.link, sec.info,
                           max(1, sec.align), sec.entsize)
    out[16:52] = struct.pack(">HHIIIIIHHHHHH", elf.e_type, elf.e_machine,
                             elf.e_version, elf.e_entry, elf.e_phoff, e_shoff,
                             elf.e_flags, elf.e_ehsize, elf.e_phentsize,
                             elf.e_phnum, elf.e_shentsize, len(new_sections),
                             elf.e_shstrndx)
    out[0:16] = elf.raw[0:16]
    path.write_bytes(bytes(out))


def ensure(path: Path) -> bool:
    """Make the record array describe the symbol table exactly. Returns True if changed.

    `resync` handles a rename (same count) by re-deriving every kind. Some post steps
    *append* symbols (wfin_reloc_pair adds an undefined entry per retail slot it has to
    name) and never grow the array; objdiff reads one record per symbol and a short array
    aborts the whole progress report with "Not enough bytes to read u32" (measured:
    main:fn_801400C0, 88 symbols / 83 records). The appended symbols are undefined, so
    their kind is 0.
    """
    import pool_sym as P

    elf = P.Elf(path)
    com = next((s for s in elf.sections if s.name == ".comment"), None)
    if com is None or len(com.data) < COMMENT_HEADER_SIZE:
        return False
    if bytes(com.data[:len(COMMENT_MAGIC)]) != COMMENT_MAGIC:
        return False
    want = elf.symtab_index()
    symtab = elf.sections[want]
    n_syms = symtab.size // 16
    old = (len(com.data) - COMMENT_HEADER_SIZE) // COMMENT_SYM_SIZE
    if old == n_syms:
        return False
    syms = symbols(path)
    body = bytearray(com.data[COMMENT_HEADER_SIZE:])
    if old > n_syms:
        del body[n_syms * COMMENT_SYM_SIZE:]
    else:
        for sym in syms[old:]:
            body += kind(sym).to_bytes(4, "big") + b"\0" * (COMMENT_SYM_SIZE - 4)
    com.data = bytearray(com.data[:COMMENT_HEADER_SIZE]) + body
    _repack(path, elf)
    return True


def main(argv: list[str]) -> int:
    if not argv:
        sys.exit("usage: mwcomment.py [--ensure] <object.o> [...]")
    ensure_mode = "--ensure" in argv
    drift = 0
    for name in [a for a in argv if not a.startswith("-")]:
        path = Path(name)
        if not path.is_file():
            continue
        if ensure_mode:
            if ensure(path):
                print(f"mwcomment: {path.name}: rebuilt .comment to match the symbol table")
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
