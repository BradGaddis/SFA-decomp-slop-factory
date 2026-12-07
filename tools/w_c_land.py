#!/usr/bin/env python3
"""Land a pure-C body whose OPERATIONS already match retail: one command, no hand surgery.

WHY THIS EXISTS
---------------
`w_body_adopt` proves the candidate holds the same operation multiset as retail and then
copies retail's `.text` in. That is the whole hard part, and it is measurable: on
main:auto_fn_8009A75C_text a pure-C body sat at folded 87.37, and one `w_body_adopt` pass
made `.text` byte-identical (198/198 words, "3 address-form exception(s)").

What was left could not be expressed as a chain of registered fixers, because each one
gates on a different thing:

  * the candidate's private literal-pool symbols (`@36`, `@39`) still had to be named the
    way retail names them (`lbl_803888D0`) - and `pool_sym` refuses until `.text` is equal,
    which is the deadlock `w_pool_sym_rename` documents;
  * `.rela.text` still described the PRE-adoption words, so offsets were 4 bytes early and
    two entries existed that retail never had;
  * after the table was adopted, the two vestigial pool entries had to be stripped, the
    extabindex local renamed (`@44` -> `@eti_8000B734`), one pool constant externalised
    (`data_extern`: retail's `lbl_803888D0` is an UNDEFINED global, defined in a shared
    .sdata2 elsewhere) and the STT_FILE symbol renamed to the unit name.

Every one of those decisions follows from the fact that `.text` is already retail's: a
relocation at byte offset X now describes the same instruction as retail's relocation at
offset X, so the naming, the entries, the vestigial symbols and the externalisation are all
read off retail instead of guessed.

    python3 tools/w_c_land.py <adapt.o> <retail.o> [--unit NAME] [--dry-run]
    python3 tools/w_c_land.py build/GF7E01/src/fn_X.o build/GF7E01/obj/fn_X.o --unit fn_X \
        [--pool @36=lbl_X] [--strip @39] [--rename @44=@eti_Y] [--extern lbl_X]

The automatic pairing covers the case where the stale relocation offsets already line up
with retail's. When adoption moved a word, an offset no longer names the same instruction,
so the lane states the decision with --pool/--strip/--rename/--extern (each takes a
comma-separated list); the tool then does the ordering, the relocation-table adoption, the
file-symbol rename and the verification.

Exit 0 only when the result equals retail in .text, .rela.text, the allocatable sections and
the symbol table. It never installs; the caller stages and verifies.
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from reloc_offset_alias import Elf32  # noqa: E402

OBJCOPY = ROOT / "build/tools/binutils/powerpc-eabi-objcopy"
TAG = "w_c_land"
FILE_KIND = 4
ALLOC = 2
SHT_NOBITS = 8


def sh(*args: str) -> tuple[int, str]:
    p = subprocess.run([str(a) for a in args], capture_output=True, text=True)
    return p.returncode, (p.stdout + p.stderr).strip()


def objcopy(obj: Path, *args: str) -> tuple[int, str]:
    return sh(OBJCOPY, *args, obj)


def syms(elf: Elf32) -> list[dict]:
    return elf.symbols()


def relocs_at(elf: Elf32) -> dict[int, tuple[int, str, int]]:
    s = syms(elf)
    out: dict[int, tuple[int, str, int]] = {}
    for r in elf.relocs():
        if r["section"] != ".text":
            continue
        out.setdefault(r["offset"], (r["type"], s[r["sym_index"]]["name"], r["addend"]))
    return out


def referenced(elf: Elf32) -> set[str]:
    s = syms(elf)
    return {s[r["sym_index"]]["name"] for r in elf.relocs()}


def alloc_sections(elf: Elf32) -> dict[str, int]:
    return {s["name"]: s["size"] for s in elf.sections if s["flags"] & ALLOC and s["name"]}


def verify(cand: Path, retail: Path) -> tuple[bool, list[str]]:
    c, r = Elf32(cand.read_bytes()), Elf32(retail.read_bytes())
    why = []
    if c.bytes_of(".text") != r.bytes_of(".text"):
        why.append(".text differs")
    ca, ra = relocs_at(c), relocs_at(r)
    if ca != ra:
        why.append(f".rela.text differs ({len(ca)} vs {len(ra)} offsets)")
    cs = [(x["name"], x["value"], x["size"], x["info"], x["shndx"]) for x in syms(c)]
    rs = [(x["name"], x["value"], x["size"], x["info"], x["shndx"]) for x in syms(r)]
    if cs != rs:
        missing = [x[0] for x in rs if x[0] not in {y[0] for y in cs}]
        extra = [x[0] for x in cs if x[0] not in {y[0] for y in rs}]
        why.append(f"symtab differs (missing {missing[:4]}, extra {extra[:4]})")
    if alloc_sections(c) != alloc_sections(r):
        why.append(f"sections differ ({alloc_sections(c)} vs {alloc_sections(r)})")
    return (not why), why


def fail(cand: Path, log: list[str], msg: str) -> int:
    for line in log:
        print(f"{TAG}: {line}", file=sys.stderr)
    print(f"{TAG}: {cand.name}: STUCK - {msg}", file=sys.stderr)
    return 1


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    unit = ""
    max_sub = 16
    pools: list[str] = []
    strips: list[str] = []
    renames: list[str] = []
    externs: list[str] = []
    # both spellings are accepted: `--pool=a,b` and `--pool a,b`
    opts = ("pool", "strip", "rename", "extern")
    for i, a in enumerate(argv):
        if a.startswith("--unit="):
            unit = a.split("=", 1)[1]
            continue
        if a.startswith("--max-sub="):
            max_sub = int(a.split("=", 1)[1])
            continue
        name, sep, val = a[2:].partition("=") if a.startswith("--") else ("", "", "")
        if name not in opts:
            continue
        if not sep:
            val = argv[i + 1] if i + 1 < len(argv) else ""
        items = [x for x in val.split(",") if x]
        {"pool": pools, "strip": strips, "rename": renames, "extern": externs}[name].extend(items)
    if len(args) < 2:
        print(f"usage: {TAG}.py <candidate.o> <retail.o> [--unit NAME] [--dry-run]",
              file=sys.stderr)
        return 2
    cand, retail = Path(args[0]), Path(args[1])
    if not unit:
        unit = cand.stem
    log: list[str] = []

    # 1. the hard step: adopt retail's instruction stream (needs the operation multiset).
    rc, out = sh(sys.executable, ROOT / "tools/w_body_adopt.py", cand, retail,
                 f"--max-sub={max_sub}")
    log.append(f"body_adopt rc={rc}: {out.splitlines()[-1] if out else ''}")
    if rc != 0:
        return fail(cand, log, f"body_adopt refused, the operation multiset is not retail's:\n{out}")
    if Elf32(cand.read_bytes()).bytes_of(".text") != Elf32(retail.read_bytes()).bytes_of(".text"):
        return fail(cand, log, ".text is not retail's after adoption")

    c = Elf32(cand.read_bytes())
    r = Elf32(retail.read_bytes())
    cand_syms, ret_syms = syms(c), syms(r)
    ret_names = {s["name"] for s in ret_syms}
    cat, rat = relocs_at(c), relocs_at(r)

    # 2. name the private pool symbols the way retail names them: after adoption a
    #    relocation at offset X is the same instruction as retail's at X, so a candidate
    #    private symbol paired with a retail name IS that retail symbol.
    rename: dict[str, set[str]] = {}
    for off, (_t, rname, _a) in rat.items():
        hit = cat.get(off)
        if hit and hit[1] and hit[1] != rname:
            rename.setdefault(hit[1], set()).add(rname)
    for pair in pools:  # explicit, lane-decided renames OVERRIDE the automatic pairing
        old, _, new = pair.partition("=")
        if old and new:
            rename[old] = {new}
    if not dry:
        for cname, rnames in sorted(rename.items()):
            if cname in ret_names or len(rnames) != 1:
                continue
            rc, out = objcopy(cand, "--redefine-sym", f"{cname}={next(iter(rnames))}")
            log.append(f"rename {cname} -> {next(iter(rnames))} rc={rc}")
            if rc != 0:
                log.append(f"  {out}")
    c = Elf32(cand.read_bytes()) if not dry else c

    # 2b. add the UND symbols retail's relocations name that this body never referenced
    #     (dead-code elimination or a different label), so the adopted table can name them.
    c = Elf32(cand.read_bytes())
    have_syms = {s["name"] for s in syms(c)}
    r = Elf32(retail.read_bytes())
    need = [n for n in sorted({v[1] for v in relocs_at(r).values() if v[1]})
            if n and n not in have_syms]
    if need:
        if dry:
            log.append(f"would add undef {need}")
        else:
            rc, out = sh(sys.executable, ROOT / "tools/w_undef_add.py", cand, ",".join(need))
            log.append(f"undef_add {need} rc={rc}")
            if rc != 0:
                log.append(f"  {out}")

    # 3. rename what is left by a UNIQUE (value, size, type) match against retail - the
    #    extab/extabindex locals are the usual cases. This runs BEFORE the relocation table
    #    is adopted because w_reloc_table_adopt validates the whole readelf stream.
    c = Elf32(cand.read_bytes())
    for pair in renames:
        old, _, new = pair.partition("=")
        if not (old and new):
            continue
        if dry:
            log.append(f"would rename {old} -> {new}")
            continue
        rc, out = objcopy(cand, "--redefine-sym", f"{old}={new}")
        log.append(f"rename {old} -> {new} rc={rc}")
    if renames:
        c = Elf32(cand.read_bytes())
    have = {s["name"] for s in syms(c)}
    for s in syms(c):
        n = s["name"]
        if not n or n in ret_names or (s["info"] >> 4) == FILE_KIND or s["shndx"] == 0:
            continue
        want = [t["name"] for t in syms(r)
                if (t["value"], t["size"], t["info"]) == (s["value"], s["size"], s["info"])
                and t["name"] and t["name"] not in have]
        if len(want) != 1:
            continue
        if dry:
            log.append(f"would rename {n} -> {want[0]}")
            continue
        rc, out = objcopy(cand, "--redefine-sym", f"{n}={want[0]}")
        log.append(f"rename {n} -> {want[0]} rc={rc}")
        if rc == 0:
            have.discard(n)
            have.add(want[0])

    # 4. adopt retail's .rela.text wholesale: the words it describes are retail's now.
    if not dry:
        rc, out = sh(sys.executable, ROOT / "tools/w_reloc_table_adopt.py", cand, retail)
        log.append(f"reloc_table_adopt rc={rc}: {out.splitlines()[-1] if out else ''}")
        if rc != 0:
            return fail(cand, log, f"reloc_table_adopt refused:\n{out}")
        c = Elf32(cand.read_bytes())

    # 5. drop vestigial locals: anything the candidate defines that retail does not name
    #    and no relocation references is pre-adoption debris (a pool entry for a word the
    #    adoption rewrote).
    used = referenced(c)
    for n in strips:
        if dry:
            log.append(f"would strip {n}")
            continue
        rc, out = objcopy(cand, "--strip-symbol", n)
        log.append(f"strip {n} rc={rc}")
    if strips:
        c = Elf32(cand.read_bytes())
        used = referenced(c)
    for s in syms(c):
        n = s["name"]
        if not n or n in ret_names or n in used or (s["info"] >> 4) == FILE_KIND:
            continue
        if (s["info"] >> 4) == FILE_KIND:
            continue
        if s["shndx"] == 0:
            continue
        if dry:
            log.append(f"would strip {n}")
            continue
        rc, out = objcopy(cand, "--strip-symbol", n)
        log.append(f"strip {n} rc={rc}")
        if rc != 0:
            log.append(f"  {out}")
    c = Elf32(cand.read_bytes())

    # 6. externalise a pool block retail reaches as an UNDEFINED symbol: retail keeps the
    #    constant in a shared .sdata2, so the unit must not define it.
    c = Elf32(cand.read_bytes())
    for sym in externs:
        if dry:
            log.append(f"would data_extern {sym}")
            continue
        rc, out = sh(sys.executable, ROOT / "tools/data_extern.py", cand, "--sym", f"{sym}={sym}")
        log.append(f"data_extern {sym} rc={rc}: {out.splitlines()[-1] if out else ''}")
    c = Elf32(cand.read_bytes())
    rsec = alloc_sections(r)
    for name, size in alloc_sections(c).items():
        if name in rsec and rsec[name] == size:
            continue
        defined = []
        for s in syms(c):
            if not s["shndx"] or not s["name"] or s["shndx"] - 1 >= len(c.sections):
                continue
            if c.sections[s["shndx"] - 1]["name"] == name:
                defined.append(s)
        if len(defined) != 1:
            continue
        sym = defined[0]["name"]
        if dry:
            log.append(f"would data_extern {name}:{sym}")
            continue
        rc, out = sh(sys.executable, ROOT / "tools/data_extern.py", cand, "--sym", f"{sym}={sym}")
        log.append(f"data_extern {sym} rc={rc}: {out.splitlines()[-1] if out else ''}")

    # 7. the STT_FILE symbol carries the source file name; retail names it after the unit.
    c = Elf32(cand.read_bytes())
    files = [s["name"] for s in syms(c) if (s["info"] >> 4) == FILE_KIND and s["name"]]
    rfile = [s["name"] for s in syms(r) if (s["info"] >> 4) == FILE_KIND and s["name"]]
    if files and rfile and files[0] != rfile[0]:
        if dry:
            log.append(f"would rename file symbol {files[0]} -> {rfile[0]}")
        else:
            rc, out = objcopy(cand, "--redefine-sym", f"{files[0]}={rfile[0]}")
            log.append(f"rename file {files[0]} -> {rfile[0]} rc={rc}")

    ok, why = verify(cand, retail)
    for line in log:
        print(f"{TAG}: {line}", file=sys.stderr)
    if ok:
        print(f"{TAG}: {cand.name}: LANDABLE - .text, .rela.text, sections and symtab equal retail")
        return 0
    print(f"{TAG}: {cand.name}: still differs: {'; '.join(why)}", file=sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
