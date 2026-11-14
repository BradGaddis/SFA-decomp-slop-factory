#!/usr/bin/env python3
"""Retarget a compiled unit's compiler pool entries at the retail module symbols.

THE BLOCKER
-----------
When C source converts an int to float (or uses any FP constant the unit does
not declare), MWCC materialises its own private pool entry for the int->float
bias `0x4330000080000000` (and for every other literal it needs).  With the
default flags that entry lands in `.sdata2` and is reached with a single SDA21
`lfd f1, @N@sda21(r2)`; with `-sdata2 0` it lands in `.rodata` and is reached
with `lis/addi`+`lfd`, which is the *shape* retail has.  Either way the object
owns a data section the retail split unit does not own, so the unit can never
be promoted even when every instruction word matches.

In the original build those literals lived in the translation unit's own
`.rodata`, which dtk then carved into the module's named rodata symbols
(`lbl_12_rodata_670`, `lbl_19_rodata_E8`, ...).  The retail split object has no
`.rodata`; its `.text` relocations simply point at those module symbols.

WHAT THIS DOES
--------------
Given a candidate object (compiled with `-sdata2 0`) and the retail split
object for the same unit:

  1. pairs the two `.text` relocation lists positionally - they must agree on
     offset and relocation type, which is exactly the condition "the `.text`
     bytes are retail's bytes";
  2. for every candidate relocation that targets a symbol defined in a private
     section of the candidate, renames that symbol to the retail symbol the
     same relocation slot references, makes it UND/GLOBAL, and drops its value;
  3. deletes the now-dead private sections (and their relocation sections) and
     renumbers everything, so the object owns no section retail does not own.

It refuses (non-zero exit, one-line reason) whenever the relocations do not
pair up or a private symbol has no retail counterpart: a wrong answer here
would be a wrong link, so it fails locally and loudly instead.

USAGE
    python3 tools/pool_sym.py <candidate.o> <retail.o>
    python3 tools/pool_sym.py --report <candidate.o> <retail.o>

`--report` is the intermediate signal for a pool unit that is not text-exact yet: it prints
how many `.text` words already match retail, whether the relocation lists pair by
offset/type, which private pool symbols would be retargeted, and whether their bytes match
the module block - and writes nothing.  `pool_sym` must refuse such an object (retargeting a
pool entry cannot fix codegen), but "27/29 words and the pool shape is right" and "0/29 words
and every pool entry is addressed individually" are different states and used to look the
same.

The retail object is REQUIRED. It is what proves the pool bytes being pointed at are
retail's bytes (step 2a) and what says which symbols are module-level. A one-argument
invocation used to derive it and, when the derivation failed, the caller (autopost) threw
the error away - so a unit that needed the retarget was scored without it and dropped four
stages later. There is no longer a default: pass the retail object or the tool exits 2.
`--derive-retail` opts into the old `/src/` -> `/obj/` derivation for ad-hoc use, and it
still fails loudly when the derived file does not exist.

INSTALLING IT FOR A UNIT (two config entries, no per-unit heroics)
    config/GF7E01/unit_flags.json   "m10:fn_13_3A2C": ["-sdata2", "0"]
    config/GF7E01/unit_post.json    "m10:fn_13_3A2C":
        "$python tools/pool_sym.py build/GF7E01/m10/src/fn_13_3A2C.o"
`-sdata2 0` is what pushes the pool entry out of `.sdata2` into `.rodata` with
the `lis`+`lfd` addressing retail has; the post command then retargets it.
Source rules that go with the flag:
  * declare the module rodata/fdata symbols as UNSIZED arrays
    (`extern const f32 lbl_13_rodata_398[];`) - a sized scalar is treated as
    small data and compiles to a one-word SDA21 load instead of `lis`+`addi`;
  * give called functions real prototypes: `extern u32 f();` promotes every
    `f32` argument to `double`, which adds a second, wrong pool entry;
  * where retail addresses the bias off the same base register as its
    neighbours (`lfd fY, 0x10(rX)`), declare the neighbouring constants as
    file-scope `static const f32` so MWCC pools them contiguously and parks the
    bias at the retail offset; where retail gives the bias its own base, leave
    it to the intrinsic.

`<retail.o>` defaults to the split object next to the candidate (`match.RETAIL_OBJ_DOC`,
build/GF7E01/[<module>/]obj/<unit>.o): `build/GF7E01/obj/` is main's layout only, every REL
module keeps its own directory.
build/GF7E01/m10/src/<unit>.o -> build/GF7E01/m10/obj/<unit>.o
build/GF7E01/src/<unit>.o     -> build/GF7E01/obj/<unit>.o
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHN_UNDEF = 0
SHT_NULL, SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_RELA, SHT_NOBITS = 0, 1, 2, 3, 4, 8
SHF_ALLOC = 0x2


class ElfError(Exception):
    pass


class Section:
    __slots__ = ("name", "type", "flags", "addr", "offset", "size", "link",
                 "info", "align", "entsize", "data")

    def __init__(self, **kw):
        for k in self.__slots__:
            setattr(self, k, kw.get(k, 0))


class Elf:
    def __init__(self, path: Path):
        self.path = path
        self.raw = path.read_bytes()
        if self.raw[:4] != b"\x7fELF" or self.raw[4] != 1 or self.raw[5] != 2:
            raise ElfError(f"{path}: not ELF32 big-endian")
        (self.e_type, self.e_machine, self.e_version, self.e_entry,
         self.e_phoff, self.e_shoff, self.e_flags, self.e_ehsize,
         self.e_phentsize, self.e_phnum, self.e_shentsize,
         self.e_shnum, self.e_shstrndx) = struct.unpack(
            ">HHIIIIIHHHHHH", self.raw[16:52])
        self.sections: list[Section] = []
        for i in range(self.e_shnum):
            base = self.e_shoff + i * self.e_shentsize
            fields = struct.unpack(">IIIIIIIIII", self.raw[base:base + 40])
            self.sections.append(Section(
                type=fields[1], flags=fields[2], addr=fields[3],
                offset=fields[4], size=fields[5], link=fields[6],
                info=fields[7], align=fields[8], entsize=fields[9]))
            self.sections[-1].name = fields[0]  # index into shstrtab for now
        shstr = self.sections[self.e_shstrndx]
        blob = self.raw[shstr.offset:shstr.offset + shstr.size]
        for sec in self.sections:
            end = blob.find(b"\0", sec.name)
            sec.name = blob[sec.name:end].decode() if sec.name else ""
        for sec in self.sections:
            if sec.type in (SHT_NOBITS, SHT_NULL):
                sec.data = bytearray()
            else:
                sec.data = bytearray(
                    self.raw[sec.offset:sec.offset + sec.size])

    # -- symbol table -----------------------------------------------------
    def symtab_index(self) -> int:
        for i, sec in enumerate(self.sections):
            if sec.type == SHT_SYMTAB:
                return i
        raise ElfError(f"{self.path}: no symtab")

    def symbols(self) -> list[dict]:
        idx = self.symtab_index()
        sec = self.sections[idx]
        strtab = self.sections[sec.link].data
        out = []
        for off in range(0, sec.size, 16):
            name, value, size, info, other, shndx = struct.unpack(
                ">IIIBBH", sec.data[off:off + 16])
            out.append({"offset": off, "name": name, "value": value,
                        "size": size, "info": info, "other": other,
                        "shndx": shndx, "off": off})
        return out

    def sym_name(self, sym: dict, table: bytes | None = None) -> str:
        strtab = table if table is not None else self.sections[
            self.sections[self.symtab_index()].link].data
        end = strtab.find(b"\0", sym["name"])
        return strtab[sym["name"]:end].decode()

    def relocs(self, section_name: str) -> list[tuple[int, int, int]]:
        """[(offset, type, sym_index)] for the relocation section of <section_name>."""
        target = None
        for i, sec in enumerate(self.sections):
            if sec.name == section_name:
                target = i
        if target is None:
            return []
        out = []
        for sec in self.sections:
            if sec.type != SHT_RELA or sec.info != target:
                continue
            for off in range(0, sec.size, 12):
                r_offset, r_info, _addend = struct.unpack(
                    ">IIi", sec.data[off:off + 12])
                out.append((r_offset, r_info & 0xFF, r_info >> 8))
        return out


def retail_path_for(candidate: Path) -> Path:
    parts = list(candidate.parts)
    for i in range(len(parts) - 1, -1, -1):
        if parts[i] == "src":
            parts[i] = "obj"
            return Path(*parts)
    raise ElfError(f"{candidate}: cannot derive retail object path; pass it")


def augment_command(cmd: str) -> str:
    """Append the retail object to a single-argument `pool_sym.py` invocation.

    `config/GF7E01/unit_post.json` and older manifests record the form
    `$python tools/pool_sym.py build/<ver>/[<mod>/]src/<unit>.o`. pool_sym no longer
    accepts that (the retail object is proof, not a default), so the build expands it
    here, from the candidate path itself: `/src/` -> `/obj/`. Only a `pool_sym.py`
    invocation that is the last token of its `&&` segment is touched, so an
    already-explicit two-argument command is left exactly as written.
    """
    import re as _re
    pat = _re.compile(r"(tools/pool_sym\.py[ \t]+(\S+))(?=[ \t]*(?:&&|$))")

    def repl(m: _re.Match) -> str:
        cand = m.group(2)
        if "/src/" not in cand:
            return m.group(1)
        return f"{m.group(1)} {cand.replace('/src/', '/obj/', 1)}"

    return pat.sub(repl, cmd)


def module_def(retail_path: Path, name: str):
    """(bytes, symbol value, symbol size) for `name` in a split object beside `retail_path`."""
    for obj in retail_path.parent.glob("*.o"):
        if obj == retail_path:
            continue
        try:
            elf = Elf(obj)
            syms = elf.symbols()
            strtab = elf.sections[elf.sections[elf.symtab_index()].link].data
        except ElfError:
            continue
        for sym in syms:
            if sym["shndx"] in (0, 0xFFF1, 0xFFF2):
                continue
            if elf.sym_name(sym, strtab) != name:
                continue
            sec = elf.sections[sym["shndx"]]
            if sec.type not in (SHT_PROGBITS, SHT_NOBITS):
                continue
            return sec.data, sym["value"], sym["size"]
    return None


def diagnose(cand_path: Path, retail_path: Path) -> dict:
    """What `pool_sym` *would* do, without writing anything and without refusing.

    `pool_sym` cannot retarget an object whose `.text` is not retail's bytes, and that
    refusal is right - but it left the pool lane with no intermediate signal at all: a body
    at 27/29 words and a body at 0/29 words both produced `exit 1: .text byte 0x0 differs`.
    This reports the two facts the refusal throws away: how many words are already retail's,
    and whether the object's pool symbols are of the retargetable shape (one section base,
    displacement in the instruction) or the un-retargetable one (`@N` per entry, value = the
    entry offset).  It never edits the object, so the install bar is untouched.
    """
    out = {"candidate": str(cand_path), "retail": str(retail_path),
           "text_equal": False, "text_words": 0, "text_words_equal": 0,
           "relocations_candidate": 0, "relocations_retail": 0,
           "relocations_paired": 0, "private_symbols": [],
           "pool_shape": "none", "retargetable": False, "reason": ""}
    try:
        cand = Elf(cand_path)
        retail = Elf(retail_path)
    except (ElfError, OSError) as exc:
        out["reason"] = str(exc)
        return out
    c_text = next((s for s in cand.sections if s.name == ".text"), None)
    r_text = next((s for s in retail.sections if s.name == ".text"), None)
    if c_text is None or r_text is None:
        out["reason"] = "no .text section"
        return out
    words = min(len(c_text.data), len(r_text.data)) // 4
    equal = sum(1 for i in range(words)
                if c_text.data[i * 4:i * 4 + 4] == r_text.data[i * 4:i * 4 + 4])
    out.update(text_words=words, text_words_equal=equal,
               text_equal=bytes(c_text.data) == bytes(r_text.data))
    if not out["text_equal"]:
        first = next((i for i in range(min(len(c_text.data), len(r_text.data)))
                      if c_text.data[i] != r_text.data[i]), 0)
        out["first_diff"] = first
    c_rel = sorted((o & ~3, t, s) for o, t, s in cand.relocs(".text"))
    r_rel = sorted((o & ~3, t, s) for o, t, s in retail.relocs(".text"))
    out.update(relocations_candidate=len(c_rel), relocations_retail=len(r_rel))
    paired = sum(1 for (co, ct_, _), (ro, rt_, _) in zip(c_rel, r_rel)
                 if (co, ct_) == (ro, rt_))
    out["relocations_paired"] = paired
    c_syms = cand.symbols()
    c_strtab = cand.sections[cand.sections[cand.symtab_index()].link].data
    retail_sections = {s.name for s in retail.sections}
    private = {i for i, s in enumerate(cand.sections)
               if s.name and s.name not in retail_sections
               and s.type in (SHT_PROGBITS, SHT_NOBITS)
               and s.flags & SHF_ALLOC and s.name != ".text"}
    r_syms = retail.symbols()
    r_strtab = retail.sections[retail.sections[retail.symtab_index()].link].data
    # DEFECT #1062: pair with the SAME helper main() uses. The positional zip used to name a
    # different retail symbol than the one the retarget would write, so --report said "bytes
    # DIFFER from retail" for a constant that was already correct.
    rename, pairing, refused = pair_relocations(
        cand, retail, c_rel, r_rel, c_syms, c_strtab, r_syms, r_strtab, private)
    out["pairing"] = pairing or "refused"
    if refused:
        out["pairing_reason"] = refused
    first_off: dict[int, int] = {}
    for off, _t, sym in c_rel:
        first_off.setdefault(sym, off)
    for c_sym, rname in (rename or {}).items():
        csym = c_syms[c_sym]
        entry = {"symbol": cand.sym_name(csym, c_strtab), "value": csym["value"],
                 "size": csym["size"], "section": cand.sections[csym["shndx"]].name,
                 "reloc_off": f"0x{first_off.get(c_sym, 0):X}",
                 "retail_target": rname, "bytes_match": None}
        found = module_def(retail_path, rname)
        if found is not None:
            rdata, rvalue, _rsize = found
            size = csym["size"] or 8
            mine = bytes(cand.sections[csym["shndx"]].data[csym["value"]:
                                                          csym["value"] + size])
            entry["bytes_match"] = mine == bytes(rdata[rvalue:rvalue + size])
        out["private_symbols"].append(entry)
    if not out["private_symbols"]:
        out["pool_shape"] = "no private pool entries"
        out["retargetable"] = out["text_equal"]
        return out
    section_syms = [e for e in out["private_symbols"]
                    if e["symbol"].endswith(("rodata.0", "rodata.1"))
                    or e["symbol"].startswith("...")]
    if section_syms and all(e["value"] == 0 for e in out["private_symbols"]):
        # one section base + the displacement inside the instruction: the shape retail's
        # `.text` has, and the only one pool_sym can retarget without touching code.
        out["pool_shape"] = "section base (retargetable)"
        out["retargetable"] = True
    else:
        out["pool_shape"] = (f"{len(out['private_symbols'])} entry symbol(s) at "
                             f"{', '.join(hex(e['value']) for e in out['private_symbols'][:4])}"
                             f" - each relocation addresses the entry itself, so renaming it "
                             f"to the block base would leave the displacement in the "
                             f"instruction wrong")
        out["retargetable"] = False
        out["reason"] = ("the object was compiled without the pool ladder; seed the body with "
                         "tools/mbg_pool_ladder.py so MWCC emits one section base")
    return out


def _print_diagnosis(d: dict) -> None:
    tag = "pool_sym[report]"
    print(f"{tag}: {Path(d['candidate']).name}: .text "
          f"{d['text_words_equal']}/{d['text_words']} words equal"
          + ("" if d["text_equal"] else f" (first difference at 0x{d.get('first_diff', 0):X})"))
    print(f"{tag}: relocations pair by offset/type {d['relocations_paired']}/"
          f"{d['relocations_candidate']} (retail {d['relocations_retail']}); "
          f"pairing used: {d.get('pairing', 'unknown')}")
    if not d["private_symbols"]:
        print(f"{tag}: no private pool entries in the candidate object")
    for e in d["private_symbols"][:6]:
        state = ("bytes match retail" if e["bytes_match"] else
                 "bytes DIFFER from retail" if e["bytes_match"] is False else
                 "retail bytes not found")
        print(f"{tag}: pool {e['symbol']} at +{e['value']:#x} in {e['section']} -> "
              f"{e['retail_target']}: {state}")
    print(f"{tag}: pool shape: {d['pool_shape']}")
    if d.get("reason"):
        print(f"{tag}: {d['reason']}")



def pair_relocations(cand, retail, c_rel, r_rel, c_syms, c_strtab, r_syms, r_strtab,
                     private, slot_complaint: str | None = None):
    """Pair candidate relocations against retail's: positional first, then by (type, name).

    Returns (rename, pairing, reason). `rename` maps candidate symbol index -> retail name;
    `pairing` is "by-offset" or "by-name" (what actually ran); `reason` is the refusal text
    when neither pairing is unambiguous.

    Both `main()` and `diagnose()`/`--report` call this (defect #1062). They used to have
    separate pairers, and on an object whose relocation stream was transposed the report
    paired slot-to-slot and named the wrong pool entry while main() retargeted by name and
    installed correctly - a lane reading the report rewrote constants that were already right.
    """

    def _pair_by_offset():
        """The positional pairing: slot -> slot, in (offset, type) order."""
        rename: dict[int, str] = {}      # candidate sym index -> retail name
        for (c_off, c_type, c_sym), (r_off, r_type, r_sym) in zip(c_rel, r_rel):
            if (c_off, c_type) != (r_off, r_type):
                return None, (f"relocation {c_off:06X}/{c_type} vs retail "
                              f"{r_off:06X}/{r_type} - .text is not a match")
            csym, rsym = c_syms[c_sym], r_syms[r_sym]
            cname = cand.sym_name(csym, c_strtab)
            rname = retail.sym_name(rsym, r_strtab)
            if csym["shndx"] not in private:
                if cname != rname:
                    return None, (f"relocation {c_off:06X} targets {cname}, retail "
                                  f"targets {rname} - public symbols must already agree")
                continue
            if rsym["shndx"] != SHN_UNDEF:
                # The retail target lives in this very object: that is a jump table (tools/
                # jumptable_sym.py owns it) or a private constant, not a module-level pool
                # entry.  Aborting here made every unit whose retail object keeps its own
                # table look unfixable - that was 545 units.
                continue
            if rename.setdefault(c_sym, rname) != rname:
                return None, (f"pool symbol {cname} is used for both "
                              f"{rename[c_sym]} and {rname}")
        return rename, None

    def _pair_by_name():
        """Pair by (relocation type, symbol name) when the offsets cannot pair.

        A body that still owes a register/reorder edit cannot pair positionally: the canonical
        chain runs `ins_word`, `order_adopt`, `reg_split` AFTER this step, and any of them can
        move a relocated instruction to a different slot.  The edit pool_sym performs is keyed
        by SYMBOL, not by slot ("this private pool entry is retail's `lbl_X_rodata_Y`"), so the
        slot order carries no information the operation needs.  What it does need is that the
        mapping is unambiguous:

          * every relocation whose candidate symbol is PUBLIC must find a retail slot with the
            same name and type (nothing is invented);
          * the retail slots left over must be exactly matched by candidate slots whose symbols
            are all PRIVATE, and there must be exactly ONE private symbol and ONE leftover
            retail name - otherwise the caller is asking this tool to guess.

        The bytes at the target are still proven by step 2a, so a wrong name cannot link
        silently.
        """
        import collections as _col  # noqa: PLC0415

        avail = _col.Counter((r_type, retail.sym_name(r_syms[r_sym], r_strtab))
                             for _o, r_type, r_sym in r_rel)
        private_used: set[int] = set()
        leftover: list[tuple[int, str]] = []
        for c_off, c_type, c_sym in c_rel:
            csym = c_syms[c_sym]
            cname = cand.sym_name(csym, c_strtab)
            if csym["shndx"] in private:
                private_used.add(c_sym)
                continue
            if avail[(c_type, cname)] <= 0:
                return None, (f"relocation 0x{c_off:06X} targets {cname} but no retail "
                              f"relocation of type {c_type} names it")
            avail[(c_type, cname)] -= 1
        leftover = [(t, n) for (t, n), k in avail.items() for _ in range(k) if k]
        names = {n for _t, n in leftover}
        if not leftover:
            if private_used:
                return None, (f"{len(private_used)} private pool symbol(s) are referenced but "
                              f"retail has no relocation left to name them")
            return {}, None
        if len(private_used) != 1 or len(names) != 1:
            return None, (f"{len(private_used)} private pool symbol(s) vs "
                          f"{len(names)} unmatched retail name(s) "
                          f"({', '.join(sorted(names)) or '-'}) - the retarget is ambiguous")
        c_sym = next(iter(private_used))
        return {c_sym: next(iter(names))}, None

    tried = ([] if slot_complaint else [("by-offset", _pair_by_offset)])
    tried = tried + [("by-name", _pair_by_name)]
    reason = None
    for name, pairer in tried:
        got, why = pairer()
        if got is not None:
            return got, name, None
        if reason is None:
            reason = why
    return None, None, (slot_complaint or reason)



def main(argv: list[str]) -> int:
    report = "--report" in argv
    argv = [a for a in argv if a != "--report"]
    if report:
        if len(argv) < 2:
            print("usage: pool_sym.py --report <candidate.o> <retail.o>", file=sys.stderr)
            return 2
        _print_diagnosis(diagnose(Path(argv[0]), Path(argv[1])))
        return 0
    if len(argv) < 2 and "--derive-retail" not in argv:
        print("usage: pool_sym.py <candidate.o> <retail.o>\n"
              "pool_sym: the retail split object is required - it is the proof that the "
              "pool bytes you are pointing at are retail's bytes. Pass it explicitly "
              "(or use --derive-retail for an ad-hoc /src/ -> /obj/ derivation)",
              file=sys.stderr)
        return 2
    derive = "--derive-retail" in argv
    argv = [a for a in argv if a != "--derive-retail"]
    cand_path = Path(argv[0])
    try:
        retail_path = Path(argv[1]) if len(argv) > 1 else retail_path_for(cand_path)
    except ElfError as exc:
        sys.exit(f"pool_sym: {exc}")
    if not retail_path.is_file():
        sys.exit(f"pool_sym: missing retail object {retail_path}"
                 + (" (derived; pass it explicitly)" if derive else ""))

    try:
        cand = Elf(cand_path)
        retail = Elf(retail_path)
    except ElfError as exc:
        sys.exit(f"pool_sym: {exc}")

    c_text = next((s for s in cand.sections if s.name == ".text"), None)
    r_text = next((s for s in retail.sections if s.name == ".text"), None)
    if c_text is None or r_text is None:
        sys.exit(f"pool_sym: {cand_path.name}: no .text section")
    # A .text difference is NOT by itself a reason to refuse. Retargeting a pool entry is a
    # relocation edit: it is keyed by relocation SLOT, so it stays sound as long as each candidate
    # slot is the same instruction as retail's slot. Requiring byte equality deadlocked this
    # fixer against the register fixer for any body whose residual is "scheduling + private pool
    # constants" (lane135 #349). The guard is now: same size, same (offset, type) sequence, and
    # the OPCODE at every relocation slot equal - anything weaker refuses as before.
    if len(c_text.data) != len(r_text.data):
        sys.exit(f"pool_sym: {cand_path.name}: .text is {len(c_text.data)} B vs retail "
                 f"{len(r_text.data)} B - not the same unit shape")
    code_differs = bytes(c_text.data) != bytes(r_text.data)

    def _slot_opcode_complaint() -> str | None:
        def _op_at(data: bytes, off: int) -> int:
            return data[off] >> 2 if off < len(data) else -1

        for off, _t, _s in cand.relocs(".text"):
            o = off & ~3
            if _op_at(c_text.data, o) != _op_at(r_text.data, o):
                first = next((i for i in range(min(len(c_text.data), len(r_text.data)))
                              if c_text.data[i] != r_text.data[i]), 0)
                return (f".text byte 0x{first:X} differs from retail AND relocation slot "
                        f"0x{o:X} is a different instruction there - retargeting a pool "
                        f"entry cannot fix codegen")
        return None

    slot_complaint = _slot_opcode_complaint() if code_differs else None

    # MWCC <1.3 records R_PPC_EMB_SDA21 at instruction+2 while retail records it at the
    # instruction, so the raw offsets differ by 2 for an identical instruction. Compare at
    # instruction granularity; without this every MWCC 1.2.5n unit is refused as "not a match".
    #
    # R_PPC_ADDR16_HA/LO (and SDA21) point at the instruction's LOW 16 bits, i.e. word*4+2;
    # R_PPC_REL24 points at word*4. Masking off the low two bits maps all of them onto the
    # instruction word. The `.rela.text` ENTRIES are then compared as an offset-sorted
    # multiset, not positionally: a reorder step (w_order_adopt) moves words and rebases each
    # relocation's offset but leaves the entries in the compiler's original emission order, so
    # a positional zip mispairs slot 0xA8 (rodata_7C@ha) against retail's slot 0x9C
    # (rodata_150@ha) on an object whose `.text` is byte-identical (defect #907).
    c_rel = sorted((o & ~3, t, s) for o, t, s in cand.relocs(".text"))
    r_rel = sorted((o & ~3, t, s) for o, t, s in retail.relocs(".text"))
    if len(c_rel) != len(r_rel):
        sys.exit(f"pool_sym: {cand_path.name}: {len(c_rel)} .text relocations "
                 f"vs retail {len(r_rel)} - .text is not a match")
    c_syms = cand.symbols()
    c_strtab = cand.sections[cand.sections[cand.symtab_index()].link].data
    r_syms = retail.symbols()
    r_strtab = retail.sections[retail.sections[retail.symtab_index()].link].data

    retail_sections = {s.name for s in retail.sections}
    private = {i for i, s in enumerate(cand.sections)
               if s.name and s.name not in retail_sections
               and s.type in (SHT_PROGBITS, SHT_NOBITS)
               and s.flags & SHF_ALLOC and s.name != ".text"}

    # 1. pairing of the relocation lists - ONE implementation, shared with --report.
    # DEFECT #1062: diagnose() had its own positional zip, so after a relocation stream was
    # transposed --report printed a target that main() then retargeted correctly, and a lane
    # reading the report concluded the constants were wrong.
    rename, pairing, reason = pair_relocations(
        cand, retail, c_rel, r_rel, c_syms, c_strtab, r_syms, r_strtab, private,
        slot_complaint)
    if reason is not None:
        sys.exit(f"pool_sym: {cand_path.name}: {reason}")
    if pairing == "by-name":
        print(f"pool_sym: {cand_path.name}: the relocation slots do not pair positionally "
              f"({slot_complaint or 'offsets moved'}) but the (type, symbol) pairing is "
              f"unambiguous; retargeting {len(rename)} pool "
              f"entr{'y' if len(rename) == 1 else 'ies'} by name")

    if code_differs:
        print(f"pool_sym: {cand_path.name}: .text still differs from retail in code bytes "
              f"(every relocation slot is the same instruction); retargeting its "
              f"{len(rename)} pool entr{'y' if len(rename) == 1 else 'ies'} anyway")
    if not rename:
        print(f"pool_sym: {cand_path.name}: no private pool entries")
        return 0

    # 2a. the bytes we are about to point at must already be the bytes retail
    #     has there. A pool entry that differs in value would link silently and
    #     only surface as an ISO hash difference.
    for sym_index, rname in sorted(rename.items()):
        sym = c_syms[sym_index]
        psec = cand.sections[sym["shndx"]]
        size = sym["size"] or 8
        mine = bytes(psec.data[sym["value"]:sym["value"] + size])
        found = module_def(retail_path, rname)
        if found is None:
            sys.exit(f"pool_sym: {cand_path.name}: cannot find {rname} in "
                     f"{retail_path.parent.name}/*.o to verify its bytes")
        rdata, rvalue, rsize = found
        theirs = bytes(rdata[rvalue:rvalue + size])
        if len(theirs) != size:
            sys.exit(f"pool_sym: {cand_path.name}: {rname} runs past the end of "
                     f"the module rodata ({len(theirs):#x} of {size:#x} bytes "
                     f"available)")
        if mine != theirs:
            sys.exit(f"pool_sym: {cand_path.name}: {rname} holds "
                     f"{theirs.hex()} but the unit's pool entry is "
                     f"{mine.hex()} - the constants do not match retail")

    # 2. every *referenced* symbol living in a private section must be
    #    accounted for. An unreferenced pool entry carries no link-time
    #    information (retail addresses the block through one base symbol plus
    #    a displacement), so it is dropped with its section.
    referenced = {c_sym for (_off, _type, c_sym) in c_rel}
    for i, sym in enumerate(c_syms):
        if (sym["info"] & 0x0F) == 3:  # STT_SECTION: follows its section
            continue
        if sym["shndx"] in private and i not in rename and i in referenced:
            sys.exit(f"pool_sym: {cand_path.name}: {cand.sym_name(sym, c_strtab)} "
                     f"in {cand.sections[sym['shndx']].name} has no retail "
                     f"counterpart - cannot delete that section")

    # 3. rename the symbols in place and make them undefined externals
    def strtab_offset(blob: bytearray, name: str) -> int:
        needle = name.encode() + b"\0"
        pos = 0
        while True:
            pos = blob.find(needle, pos)
            if pos < 0:
                return -1
            if pos == 0 or blob[pos - 1] == 0:
                return pos
            pos += 1

    symtab = cand.sections[cand.symtab_index()]
    strtab_sec = cand.sections[symtab.link]
    strtab = bytearray(strtab_sec.data)
    for sym_index, rname in rename.items():
        sym = c_syms[sym_index]
        off = strtab_offset(strtab, rname)
        if off < 0:
            off = len(strtab)
            strtab += rname.encode() + b"\0"
        struct.pack_into(">IIIBBH", symtab.data, sym["off"],
                         off, 0, 0,
                         (sym["info"] & 0x0F) | 0x10, sym["other"], SHN_UNDEF)
    strtab_sec.data = bytes(strtab)
    strtab_sec.size = len(strtab)

    # 4. delete the private sections and their relocation sections
    drop = set(private)
    for i, sec in enumerate(cand.sections):
        if sec.type == SHT_RELA and sec.info in private:
            drop.add(i)
    drop.discard(0)
    keep = [i for i in range(len(cand.sections)) if i not in drop]
    remap = {old: new for new, old in enumerate(keep)}

    new_sections: list[Section] = []
    for old in keep:
        sec = cand.sections[old]
        if sec.type == SHT_RELA:
            sec.info = remap.get(sec.info, 0)
        if sec.link:
            sec.link = remap.get(sec.link, 0)
        new_sections.append(sec)
    # every symbol defined in a dropped section was renamed to UND above; a
    # SECTION symbol for one of them must not survive with a stale index
    for i, sym in enumerate(c_syms):
        if sym["shndx"] in drop and i not in rename:
            struct.pack_into(">IIIBBH", symtab.data, sym["off"], 0, 0, 0, 0, 0, 0)
    # patch the remaining symbols' section indices
    for off in range(0, symtab.size, 16):
        st_name, st_value, st_size, info, other, shndx = struct.unpack(
            ">IIIBBH", symtab.data[off:off + 16])
        if shndx not in (0, 0xFFF1, 0xFFF2):  # UND / ABS / COMMON keep
            if shndx in drop:
                shndx = SHN_UNDEF
            else:
                shndx = remap[shndx]
            struct.pack_into(">IIIBBH", symtab.data, off,
                             st_name, st_value if shndx else 0, st_size,
                             info, other, shndx)

    # 5. repack: header, section data, rebuilt shstrtab, new section headers
    names = [s.name for s in new_sections]
    shstr = bytearray(b"\0")
    offsets = {}
    for i, name in enumerate(names):
        if not name:
            offsets[i] = 0
            continue
        offsets[i] = len(shstr)
        shstr += name.encode() + b"\0"
    # the shstrtab section itself must be one of the kept sections
    shstr_index = cand.e_shstrndx
    if shstr_index not in remap:
        raise ElfError("shstrtab was removed")
    shstr_new_index = remap[shstr_index]
    new_sections[shstr_new_index].data = bytes(shstr)
    new_sections[shstr_new_index].size = len(shstr)

    out = bytearray(b"\0" * 52)
    for i, sec in enumerate(new_sections):
        if sec.type == SHT_NOBITS:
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
    hdr = struct.pack(">HHIIIIIHHHHHH", cand.e_type, cand.e_machine,
                      cand.e_version, cand.e_entry, cand.e_phoff, e_shoff,
                      cand.e_flags, cand.e_ehsize, cand.e_phentsize,
                      cand.e_phnum, cand.e_shentsize, len(new_sections),
                      shstr_new_index)
    out[16:52] = hdr
    out[0:16] = cand.raw[0:16]
    cand_path.write_bytes(bytes(out))
    dropped = sorted(cand.sections[i].name for i in drop)
    print(f"pool_sym: {cand_path.name}: retargeted {len(rename)} pool "
          f"symbol(s) {sorted(rename.values())}, removed {dropped}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
