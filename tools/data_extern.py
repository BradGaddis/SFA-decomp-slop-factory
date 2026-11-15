#!/usr/bin/env python3
"""Point a unit object's file-scope data at the retail symbols instead of
carrying its own copy.

A whole-TU object defines every static the shipped source declares, so it
contributes .bss/.sbss/.sdata/.data bytes that the retail split units do not own;
inserting that unit mid-image would move every later symbol in those sections.
The retail split objects instead reference the symbols the data units already
provide (`CommandList_802DE5B0`, `StopAtNextInt_80386590`).

This rewrites the object, not the source, so the code stays byte-identical:

  * every defined symbol of the named sections is renamed to its retail name and
    made undefined, so the linker resolves it from the retail data unit,
  * a section pseudo-symbol that mwcc folds offsets into (`...bss.0`) is renamed
    to the symbol the section's block starts at, which keeps the folded constant
    offsets correct,
  * the section loses SHF_ALLOC and its size, so it contributes no bytes.

New names are appended to a fresh string table at the end of the file, so no
section offset has to be rewritten.

    python3 tools/data_extern.py <obj> --section .bss=CommandList_802DE5B0 \
        --sym StopAtNextInt=StopAtNextInt_80386590 ...
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

SHF_ALLOC = 0x2
SHT_SYMTAB = 2
STB_GLOBAL = 1
STT_NOTYPE = 0
SHN_UNDEF = 0


class Obj:
    def __init__(self, data: bytes) -> None:
        self.d = bytearray(data)
        if self.d[:4] != b"\x7fELF" or self.d[4] != 1 or self.d[5] != 2:
            raise SystemExit("not a big-endian 32-bit ELF object")
        (self.shoff,) = struct.unpack_from(">I", self.d, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(">HHH", self.d, 0x2E)

    def sh(self, i: int) -> dict:
        base = self.shoff + i * self.shentsize
        f = struct.unpack_from(">IIIIIIIIII", self.d, base)
        keys = ("name", "type", "flags", "addr", "off", "size", "link", "info",
                "align", "entsize")
        out = dict(zip(keys, f))
        out.update({"i": i, "base": base})
        return out

    def sections(self) -> list[dict]:
        return [self.sh(i) for i in range(self.shnum)]

    def cstr(self, off: int) -> str:
        end = self.d.index(b"\x00", off)
        return self.d[off:end].decode("latin-1")

    def name_of(self, sh: dict) -> str:
        return self.cstr(self.sh(self.shstrndx)["off"] + sh["name"])

    def symtab(self) -> dict:
        return next(s for s in self.sections() if s["type"] == SHT_SYMTAB)

    def symbols(self) -> list[dict]:
        symtab = self.symtab()
        strtab = self.sh(symtab["link"])
        out = []
        for i in range(symtab["size"] // symtab["entsize"]):
            base = symtab["off"] + i * symtab["entsize"]
            name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, base)
            out.append({"i": i, "base": base, "value": value, "size": size,
                        "info": info, "other": other, "shndx": shndx,
                        "name": self.cstr(strtab["off"] + name) if name else ""})
        return out

    def reloc_targets(self) -> set[str]:
        """Names every relocation in the object refers to.

        A section can hold several local symbols of which the split unit only references
        one (`NextCommandNumber` among the DVD TU's fourteen statics).  A caller that names
        the referenced one has done everything the retarget needs; refusing the whole step
        because the dead ones are unnamed parked a unit whose body was already exact.
        """
        names = {s["i"]: s["name"] for s in self.symbols()}
        out: set[str] = set()
        for sh in self.sections():
            if sh["type"] != 4:                # SHT_RELA
                continue
            for k in range(sh["size"] // sh["entsize"]):
                _off, info = struct.unpack_from(">II", self.d, sh["off"] + k * sh["entsize"])
                out.add(names.get(info >> 8, ""))
        return out


def selftest(path: Path) -> list[str]:
    """Structural checks that make an object unreadable to the report/link tools.

    `sh_info` of .symtab is "one greater than the last LOCAL symbol", not "the first
    global": Metrowerks emits globals after the locals, and `data_extern` turns a local
    into an undefined global in place. Setting sh_info to the first global then left
    locals *after* sh_info - an ELF violation that GNU readelf warns about and that
    objdiff-cli rejects with "Not enough bytes to read u32", which aborted the whole
    progress report (and made every module print 0 %).
    """
    problems: list[str] = []
    o = Obj(path.read_bytes())
    symtab = o.symtab()
    last_local = 0
    for s in o.symbols():
        if (s["info"] >> 4) != 0:  # not STB_LOCAL
            continue
        # A tool that blanks a symbol in place leaves a zero entry (no name, UND, NOTYPE).
        # It is inert and readelf does not treat it as a local with a name; counting it
        # would report a correctly-formatted table as malformed.
        if not s["name"] and s["shndx"] == 0:
            continue
        last_local = max(last_local, s["i"])
    (info,) = struct.unpack_from(">I", o.d, symtab["base"] + 28)
    want = last_local + 1
    if info < want:
        problems.append(f"{path.name}: .symtab sh_info={info} but the last local symbol "
                        f"is {last_local}; sh_info must be >= {want}")
    return problems


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("obj")
    ap.add_argument("--section", action="append", default=[],
                    help="SECTION=RETAIL_SYMBOL naming the symbol the block starts at")
    ap.add_argument("--sym", action="append", default=[],
                    help="LOCAL_NAME=RETAIL_SYMBOL for one object")
    ap.add_argument("--all", action="store_true",
                    help="undefine EVERY symbol defined in the named sections, each keeping "
                         "its own name (a pool or block retail names exactly as mwcc did)")
    ap.add_argument("--check", action="store_true",
                    help="only run the structural self-check; change nothing")
    ap.add_argument("--dry-run", dest="dry_run", action="store_true",
                    help="resolve every target and say what would change; write nothing. "
                         "This is what tools/post_recipe_check.py runs a registered recipe "
                         "through before the build depends on it.")
    a = ap.parse_args(argv)
    path = Path(a.obj)
    # `--section NAME` (no `=SYMBOL`) is only meaningful with --all: every symbol in the
    # section keeps its own name, so there is no block-start symbol to name.
    sections = {}
    for spec in a.section:
        if "=" in spec:
            k, v = spec.split("=", 1)
        else:
            if not a.all:
                print(f"data_extern: --section {spec} needs =RETAIL_SYMBOL (or --all)",
                      file=sys.stderr)
                return 2
            k, v = spec, ""
        sections[k] = v
    symmap = dict(s.split("=", 1) for s in a.sym)
    o = Obj(path.read_bytes())
    secs = {o.name_of(s): s for s in o.sections()}
    if a.check:
        problems = selftest(path)
        for p in problems:
            print(p)
        return 1 if problems else 0
    # A `--sym LOCAL=RETAIL` with no `--section` is a single-symbol retarget: this object
    # must stop defining LOCAL and reference RETAIL instead (the bytes live in a retail data
    # unit). The section is whichever one holds the definition, so derive it here instead of
    # refusing the shape. Refusing it (`no --section given`, since 4e2bb24) turned a recipe a
    # wave had registered into a hard build failure: `auto_fn_8003BF68_text` and
    # `auto_fn_80124E20_text` carry `--sym X=X` in unit_post.json, so every rebuild of those
    # two main-DOL objects exited 2, every drain chunk's gate died on them, and the survivor
    # of the install bisect was reported as "skipped <unit>: breaks the build".
    already: list[str] = []
    if not a.section and a.sym:
        sym_by_name = {s["name"]: s for s in o.symbols()
                       if s["name"] and s["shndx"] not in (SHN_UNDEF, 0xFFF1, 0xFFF2)
                       and s["shndx"] < o.shnum}
        for local, retail in list(symmap.items()):
            sym = sym_by_name.get(local)
            if sym is None:
                # Not a definition in this object, so the postcondition ("this object does
                # not define LOCAL; the linker takes it from retail") already holds. A recipe
                # written against an older source revision looks exactly like this, and a
                # satisfied postcondition is not a reason to fail a rebuild.
                symmap.pop(local)
                already.append(local)
                continue
            holder = o.name_of(o.sh(sym["shndx"]))
            if holder not in secs:
                print(f"{path.name}: {local} is defined in section {holder}, which is not in "
                      f"the section table", file=sys.stderr)
                return 2
            sections[holder] = retail
        if not sections:
            # Every --sym was already satisfied. Say so; the object is left untouched.
            print(f"{path.name}: nothing to redirect ({', '.join(sorted(already))} not "
                  f"defined here)")
            return 0
        if already:
            print(f"{path.name}: {', '.join(sorted(already))} not defined here, no retarget "
                  f"needed for them")
    # A requested section that is not in the object is not "nothing to do": the caller
    # asked for a specific retarget and the object cannot provide it. Returning 0 here
    # is how a unit reached the install stage without the step the manifest promised.
    missing = [n for n in sections if n not in secs]
    obsolete: list[str] = []
    if missing:
        # An `auto_*` unit's post step sometimes names a *symbol* it owns
        # (`auto_07_802268EC_data`) rather than the section holding it. The symbol is a
        # local in `.data`/`.sdata`; resolving it is the same retarget, and refusing it here
        # is what left those units with a post step that could never do anything.
        sym_by_name = {s["name"]: s for s in o.symbols()
                       if s["name"] and s["shndx"] not in (SHN_UNDEF, 0xFFF1, 0xFFF2)
                       and s["shndx"] < o.shnum}
        for name in missing:
            sym = sym_by_name.get(name)
            if sym is None:
                # Neither a section nor a definition: the entry is obsolete for this
                # object (a recipe from a different compiler/flag combination). Say so by
                # name - a silent "no target section present" is how a unit reached the
                # install stage without the step the manifest promised.
                obsolete.append(name)
                continue
            holder = o.name_of(o.sh(sym["shndx"]))
            if holder not in secs:
                print(f"{path.name}: {name} is defined in section {holder}, which is not in "
                      f"the section table", file=sys.stderr)
                return 2
            # The caller named the symbol, so that symbol is what has to be renamed as well
            # as the section's base being retargeted.
            symmap.setdefault(name, sections[name])
            sections[holder] = sections.pop(name)
        if obsolete:
            print(f"{path.name}: requested target(s) not present as a section or a defined "
                  f"symbol, nothing to redirect: {', '.join(sorted(obsolete))}",
                  file=sys.stderr)
            for name in obsolete:
                sections.pop(name, None)
        if not any(n in sections for n in secs):
            # Every requested target was obsolete; this is a real (if uninteresting) answer,
            # not a failure. It is printed, so the caller can act on it.
            return 0
    # A `.sdata2`/`.rodata` that holds ONLY a compiler pool entry has no global definition
    # and no `...section.0` pseudo-symbol, so `--section .sdata2=RETAIL` had nothing to
    # rename and failed with a message that did not say what would work; the caller had to
    # discover `--sym <pool symbol>=RETAIL` by trial (lane169 #481). If the section's defined
    # symbols are unambiguous (exactly one), retarget that symbol too and say so.
    for sec_name in list(sections):
        if sec_name not in secs:
            continue
        # ALREADY RETARGETED: this tool (or an equivalent drop step) cleared the section - it
        # is non-alloc and holds no bytes - so the postcondition ("this object contributes no
        # bytes for the section") already holds. The leftover local symbols are inert, and
        # refusing the re-run because there are several of them made a registered recipe
        # unrunnable on the object it had itself produced: ninja re-runs the whole post chain
        # on every recompile and `post_recipe_check --all` can only judge the on-disk objects.
        # main:OSAlloc (12 `.data` locals, recipe names @243) and main:SIInit (10 `.bss`
        # locals, recipe names `...bss.0`) were reported as "cannot run" for exactly this.
        if not (secs[sec_name]["flags"] & SHF_ALLOC) and secs[sec_name]["size"] == 0:
            print(f"{path.name}: {sec_name} already retargeted (non-alloc, size 0); "
                  f"leftover local symbols are inert")
            continue
        here = [s for s in o.symbols()
                if s["name"] and 0 < s["shndx"] < o.shnum
                and o.name_of(o.sh(s["shndx"])) == sec_name]
        if not here or any(s["name"].startswith("...") for s in here):
            continue  # the section pseudo-symbol path below owns this case
        # binding is the high nibble of st_info: 0 LOCAL, 1 GLOBAL, 2 WEAK
        globals_here = [s for s in here if (s["info"] >> 4) in (1, 2)]
        if globals_here:
            continue
        if len(here) != 1:
            # A section can legitimately hold SEVERAL local pool entries (a compiler-split
            # switch table: 52 B + 268 B in one .data). When the caller named every one of
            # them with --sym there is nothing to infer, so the section needs no base at all -
            # the old check ran before --sym was honoured and refused the retarget entirely
            # (lane186 #566).
            _named = [s for s in here if s["name"] in symmap]
            if len(_named) == len(here):
                print(f"{path.name}: {sec_name} holds {len(here)} local symbols, all named "
                      f"with --sym ({', '.join(s['name'] for s in here)}); retargeting each")
                continue
            # A whole-TU carve keeps every static the TU declares; the split unit references
            # one of them. Naming the referenced one is the whole retarget; the rest are dead
            # and disappear when a later `w_repair2_drop_sections` removes the section. Say
            # which are being left, instead of refusing a step that has all the information
            # it needs - that refusal parked main:fn_8013B780 and its SI siblings.
            if sections[sec_name] and _named:
                referenced = o.reloc_targets()
                live = [s["name"] for s in here
                        if s["name"] not in symmap and s["name"] in referenced]
                if not live:
                    dead = [s["name"] for s in here if s["name"] not in symmap]
                    print(f"{path.name}: {sec_name} holds {len(here)} locals; "
                          f"{', '.join(s['name'] for s in _named)} referenced and named, "
                          f"the rest are unreferenced ({', '.join(dead[:6])}"
                          f"{'...' if len(dead) > 6 else ''}) and are left for the "
                          f"section drop")
                    continue
            print(f"{path.name}: --section {sec_name} holds {len(here)} local symbols and no "
                  f"section base ({', '.join(s['name'] for s in here[:4])}); name the one to "
                  f"retarget with --sym SYMBOL=RETAIL"
                  + (f" (named so far: {', '.join(s['name'] for s in _named)})" if _named else ""),
                  file=sys.stderr)
            return 2
        pool = here[0]["name"]
        symmap.setdefault(pool, sections[sec_name])
        print(f"{path.name}: {sec_name} holds only the local pool symbol {pool}; retargeting "
              f"it to {sections[sec_name]} (the same thing --sym {pool}={sections[sec_name]} "
              f"does)")

    if a.all:
        # A block of constants the carve already named correctly (`lbl_8038A9C8`, the
        # `fake_tgmath` sqrt pools `_half$localstatic0$sqrtf__Ff`) needs no rename - only to
        # stop being a definition. Naming each one in --sym by hand is the same operation with
        # a maintenance cost: the pool names are compiler-mangled and change with the body.
        for s in o.symbols():
            if not s["name"] or s["shndx"] in (SHN_UNDEF, 0xFFF1, 0xFFF2) or s["shndx"] >= o.shnum:
                continue
            if s["name"].startswith("..."):
                continue  # the block-start rename below owns this one
            if o.name_of(o.sh(s["shndx"])) in sections:
                symmap.setdefault(s["name"], s["name"])
    targets = {n: sections[n] for n in sections}
    if not targets:
        print(f"{path.name}: no --section given", file=sys.stderr)
        return 2
    # names to assign: explicit map plus each section's base pseudo-symbol
    assign: dict[tuple[int, str], str] = {}
    for s in o.symbols():
        if not s["name"] or s["shndx"] in (SHN_UNDEF, 0xFFF1, 0xFFF2) or s["shndx"] >= o.shnum:
            continue
        sec = o.name_of(o.sh(s["shndx"]))
        if sec not in targets:
            continue
        # The compiler's section pseudo-symbol (`...sdata2.0`) is the base every offset
        # folds into, so it takes the block-start name even when --all put it in symmap.
        if s["name"].startswith("...") and targets[sec]:
            assign[(s["i"], s["name"])] = targets[sec]
        elif s["name"] in symmap:
            assign[(s["i"], s["name"])] = symmap[s["name"]]
    unused = sorted(set(symmap) - {name for _i, name in assign})
    if unused:
        defined = {s["name"] for s in o.symbols()
                   if s["name"] and 0 < s["shndx"] < o.shnum}
        absent = [n for n in unused if n not in defined]
        misplaced = [n for n in unused if n in defined]
        if absent:
            print(f"{path.name}: --sym named symbol(s) {', '.join(absent)} that the object "
                  f"does not define; nothing to redirect for them", file=sys.stderr)
        if misplaced:
            print(f"{path.name}: --sym named symbol(s) {', '.join(misplaced)} that are not "
                  f"defined in {', '.join(sorted(targets))}; the section argument names the "
                  f"wrong section", file=sys.stderr)
            return 2
    if not assign:
        # A target section this tool already externed is left at size 0 with SHF_ALLOC
        # cleared, so re-running a registered recipe on an already-post-processed object is
        # a no-op, not an error. That matters twice over: ninja re-runs the whole post chain
        # whenever it recompiles, and `tools/post_recipe_check.py --all` can only judge the
        # objects on disk (which are post-processed) - without this, every recipe that ever
        # worked would report "nothing to redirect" and the check would be 50 false alarms.
        # A target that still holds allocated bytes and yields nothing to rename is the real
        # defect the loud failure exists for (the recipe names the wrong section), and it
        # still fails below.
        pending = [n for n in sorted(targets) if secs[n]["flags"] & SHF_ALLOC]
        if not pending:
            print(f"{path.name}: {sorted(targets)} already retargeted; nothing to do")
            return 0
        print(f"{path.name}: nothing to redirect in {pending} (no global definition "
              f"and no compiler section pseudo-symbol there)", file=sys.stderr)
        return 2
    # one fresh string table at EOF holding everything the old one had plus
    # the retail names, so no section has to move.
    symtab = o.symtab()
    strtab = o.sh(symtab["link"])
    blob = bytes(o.d[strtab["off"]:strtab["off"] + strtab["size"]])
    offsets = {}
    for new in sorted(set(assign.values())):
        offsets[new] = len(blob)
        blob += new.encode() + b"\x00"
    new_off = len(o.d)
    o.d += blob
    struct.pack_into(">I", o.d, strtab["base"] + 16, new_off)
    struct.pack_into(">I", o.d, strtab["base"] + 20, len(blob))
    info = (STB_GLOBAL << 4) | STT_NOTYPE
    for s in o.symbols():
        key = (s["i"], s["name"])
        if key not in assign:
            continue
        struct.pack_into(">IIIBBH", o.d, s["base"], offsets[assign[key]], 0, 0,
                         info, 0, SHN_UNDEF)
    # sh_info marks the first global symbol; renaming a local one moves that
    # boundary down, and the table must agree with the binding bits.
    # sh_info is "one greater than the last LOCAL symbol", not "the first global": a
    # local that this step renames to an undefined global keeps its index, which can be
    # below an untouched local. Taking the first global then publishes a table with
    # locals after sh_info; GNU readelf warns and objdiff-cli refuses the whole report.
    symtab = o.symtab()
    last_local = 0
    for s in o.symbols():
        if (s["info"] >> 4) == 0:
            last_local = max(last_local, s["i"])
    struct.pack_into(">I", o.d, symtab["base"] + 28, last_local + 1)
    # The section's relocation section has to go with it: leaving `.rela.data` at its old size
    # keeps a relocation whose target symbol is now undefined, and every consumer that pairs
    # relocations by offset then reports a reference retail resolves at compile time
    # (".data+44: candidate OnReset has no retail reloc") for a section that carries no bytes.
    rela_names = set()
    for name in targets:
        rela_names.update((f".rela{name}", f".rel{name}"))
    for name in targets:
        sh = o.sh(secs[name]["i"])
        struct.pack_into(">I", o.d, sh["base"] + 8, sh["flags"] & ~SHF_ALLOC)
        struct.pack_into(">I", o.d, sh["base"] + 20, 0)
        struct.pack_into(">I", o.d, sh["base"] + 16, sh["off"])
    for i in range(o.shnum):
        sh = o.sh(i)
        if o.name_of(sh) in rela_names:
            struct.pack_into(">I", o.d, sh["base"] + 20, 0)
    if a.dry_run:
        print(f"{path.name}: would send {len(assign)} data symbol(s) -> retail, "
              f"dropped {', '.join(sorted(targets))}")
        return 0
    path.write_bytes(bytes(o.d))
    bad = selftest(path)
    if bad:
        # The object is on disk before this point, but a malformed symtab is not a warning:
        # every consumer that parses it (objdiff, ld) sees a different table. Fail so the
        # post chain does not report success for an object it just made unreadable.
        for line in bad:
            print("data_extern: " + line, file=sys.stderr)
        return 3
    print(f"{path.name}: {len(assign)} data symbol(s) -> retail, "
          f"dropped {', '.join(sorted(targets))}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
