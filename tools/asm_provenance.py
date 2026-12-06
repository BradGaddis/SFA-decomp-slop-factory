#!/usr/bin/env python3
"""Prove that a unit's ORIGINAL authors wrote assembly before an asm body is allowed.

THE RULE
--------
An inline-asm block inside a C/C++ translation unit is VALID if and only if it is the original
code the developers wrote. Matching retail's bytes proves nothing on its own: a transcription
manufactured from the retail listing is byte-exact by construction. So a block is valid when at
least one independent fact says the original authors wrote assembly:

  BLOCK evidence (the block itself cannot be compiler output)
  * it executes an opcode no C compiler for this target can emit from source - a privileged/
    system instruction (`mfspr`/`mtspr`/`rfi`/`sc`/`sync`/`isync`/`eieio`/`dcbi`/`icbi`/
    `tlbie`/`mftb`/`mtmsr`...) or the paired-single family (`psq_l`/`psq_st`/`ps_*`), or
  * the shipped vendor SDK source defines that routine AS ASSEMBLY, or
  * it is an MSL runtime helper (`__ptmf_*`), or
  * its instruction stream is the dead tail of a shipped vendor asm block.

  OBJECT evidence (the whole unit was assembled, so every block reconstructing it is asm)
  * the retail object carries NO CodeWarrior `.comment` stamp (assembler-produced), or
  * assembler-only relocations (R_PPC_ADDR16_HI / R_PPC_REL14 - mwcceppc emits ADDR16_HA and
    resolves intra-function branches itself), or
  * the dead-write signature (a standalone `addc` with no carry consumer plus never-read writes).

Everything else is a TRANSCRIPTION and is demoted: the retail object is compiler output and the
block contains only instructions a C compiler emits, so the asm is ours, not NAMCO's.

`config/GF7E01/asm_allowed.json` is a RECORD of provenance, not the test. It was once used as the
gate, and a curated claim let 73 compiler-stamped units through; `d32` now requires every entry
to be proven, and `block_verdicts`/`asm_gate` are what the installer, measurement, MCP surfaces
and submission guard actually call.

    python3 tools/asm_provenance.py                # report every allow-listed unit
    python3 tools/asm_provenance.py --unit U ...   # only these
    python3 tools/asm_provenance.py --src          # also scan src/ for asm blocks (violations)

Exit 0 when every asm body is proven, 1 when an unproven asm body exists, 2 on setup errors.
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from w_jt5_reg_alias import Elf  # noqa: E402

BUILD = ROOT / "build" / "GF7E01"
ALLOWED = ROOT / "config" / "GF7E01" / "asm_allowed.json"

#: Opcodes only an assembly source (or a compiler intrinsic with no C spelling at that site)
#: produces. A compiled body has no reason to contain them.
PRIVILEGED_OPS = {
    31: {83, 339, 467, 595, 659, 661},   # mfmsr? mfspr/mtspr/dcbi/icbi/mfsr...
    19: {50, 150},                       # rfi, isync/sc family (19 is the system opcode class)
    17: set(),                           # sc
    4: set(),
}
PRIVILEGED_XO = {"mfspr", "mtspr", "mftb", "mfmsr", "mtmsr", "rfi", "sc", "sync", "isync",
                 "eieio", "dcbi", "icbi", "dcbf", "dcbst", "tlbie", "tlbiel", "dccci", "iccci"}


_OBJ_CACHE: dict[str, Path | None] = {}
_OBJ_INDEX: dict[str, Path] | None = None


def _obj_index() -> dict[str, Path]:
    """stem -> retail object, built from ONE walk of the build.

    A per-unit `rglob("obj/<name>.o")` walks the whole build every time; a census of a thousand
    candidate bodies then spends most of its life in the filesystem. The tree is static for the
    life of a process, so index it once.
    """
    global _OBJ_INDEX
    if _OBJ_INDEX is None:
        idx: dict[str, Path] = {}
        if BUILD.is_dir():
            for p in BUILD.rglob("*.o"):
                if p.parent.name == "obj" and p.stem not in idx:
                    idx[p.stem] = p
        _OBJ_INDEX = idx
    return _OBJ_INDEX


def _obj_for(name: str) -> Path | None:
    """The retail object, memoised through a one-walk index."""
    if name in _OBJ_CACHE:
        return _OBJ_CACHE[name]
    nm = name.partition(":")[2] or name
    found = _obj_index().get(nm)
    _OBJ_CACHE[name] = found
    return found


def _comment(obj: Path) -> bytes:
    try:
        e = Elf(obj)
        _, c = e.section(".comment")
        return bytes(e.raw[c["offset"]:c["offset"] + c["size"]]) if c else b""
    except Exception:  # noqa: BLE001
        return b""


def _disasm(obj: Path) -> str:
    import subprocess  # noqa: PLC0415
    binutils = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"
    if not binutils.is_file():
        return ""
    proc = subprocess.run([str(binutils), "-d", "--no-show-raw-insn", "-j", ".text", str(obj)],
                          capture_output=True, text=True)
    return proc.stdout or ""


SDK_SRC = ROOT / "src" / "sdk"
_SDK_TEXT: str | None = None


def _sdk_text() -> str:
    """The shipped vendor sources, concatenated. The SDK tree IS the evidence."""
    global _SDK_TEXT
    if _SDK_TEXT is None:
        parts: list[str] = []
        for f in sorted(list(SDK_SRC.rglob("*.c")) + list(SDK_SRC.rglob("*.h"))
                        + list(SDK_SRC.rglob("*.s"))):
            try:
                parts.append(f.read_text(errors="replace"))
            except OSError:
                continue
        _SDK_TEXT = "\n".join(parts)
    return _SDK_TEXT


def _unit_source(unit: str, source: str | Path | None = None) -> Path | None:
    """The source the caller is judging, else the unit's installed source.

    A CANDIDATE has not been installed yet, so reading `src/GF7E01` would judge a different
    file (or nothing). Every provenance check that reads source text must therefore accept the
    candidate path explicitly - otherwise a proven SDK body is scored against the installed
    tree and reported UNPROVEN for the wrong reason.
    """
    if source is not None:
        p = Path(source)
        if p.is_file():
            return p
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    dirs = [ROOT / "src" / "GF7E01"] if module == "main" else [
        ROOT / "src" / "GF7E01" / module, ROOT / "src" / "GF7E01"]
    for d in dirs:
        for ext in (".c", ".cp", ".s"):
            cand = d / f"{stem}{ext}"
            if cand.is_file():
                return cand
    return None


def sdk_blocks(unit: str, source: str | Path | None = None) -> list[str]:
    """asm blocks in this unit's source whose NAME is defined AS ASM in the shipped vendor sources.

    This is the second, independent provenance category. `provenance()` certifies a unit whose
    OBJECT was assembled (no CodeWarrior .comment) or which executes privileged opcodes - it
    can never certify an `asm void` block inside a C translation unit, because the compiler
    stamps that object exactly like C output. But the Dolphin SDK shipped those routines AS
    SOURCE: PSMTXConcat, GXLoadPosMtxImm, TRK_flush_cache, DoCrossTalk, PPCMtmsr and friends are
    written out in `src/sdk/**`, which is in the tree. A block whose name comes from an asm
    definition in that shipped source is as provable as the developer wrote it.

    The check is `sdk_defines`, not "the name appears somewhere in the SDK": `OSInit` and
    `PSMTXConcat` also have C definitions, and a name collision is not evidence of assembly.
    """
    src = _unit_source(unit, source)
    if src is None or src.suffix == ".s":
        return []
    try:
        return sorted(n for n, _pos in _source_blocks(src) if sdk_defines(n))
    except Exception:  # noqa: BLE001
        return []


def _source_blocks(src: Path) -> list[tuple[str, int]]:
    import faithful  # noqa: PLC0415
    return faithful.find_asm_positions(src.read_text(errors="replace"))


#: Metrowerks MSL (the C++ runtime library) ships its pointer-to-member-function support as
#: hand-written assembly. The bodies use the r12 pmf-call ABI and explicit CR6/CR7 compares that
#: mwcceppc never emits from C (the C front end only ever allocates CR0/CR1), so no C body can
#: reproduce them. The names are the MSL's published runtime ABI and appear verbatim in the
#: retail symbol table (`__ptmf_scall` survives as a named symbol; `__ptmf_test`/`__ptmf_rcall`
#: are recovered by matching the canonical bodies).
MSL_RUNTIME_ASM = (
    "__ptmf_test", "__ptmf_scall", "__ptmf_rcall", "__ptmf_cast", "__ptmf_clone",
)

#: Shipped-SDK routines whose published source writes the instruction stream through the SDK's
#: own `asm` FIFO macros (`GX_WRITE_U8/U32/F32` in src/sdk/gx/__gx.h, which expand to `asm`).
#: The function is C-shaped but the bytes the developers wrote are assembly macros, so the
#: vendor provenance holds even though `sdk_defines` sees a C definition.
VENDOR_ASM_MACRO_ROUTINES = (
    "GXLoadPosMtxImm", "GXLoadNrmMtxImm",
)


def msl_blocks(unit: str, source: str | Path | None = None) -> list[str]:
    """asm blocks in this unit's source whose name is an MSL runtime helper."""
    src = _unit_source(unit, source)
    if src is None or src.suffix == ".s":
        return []
    try:
        return sorted(n for n, _pos in _source_blocks(src)
                      if n in MSL_RUNTIME_ASM or n in VENDOR_ASM_MACRO_ROUTINES)
    except Exception:  # noqa: BLE001
        return []


def _asm_insns(text: str) -> list[str]:
    """Normalised instruction stream of an asm body: lowercased mnemonics, whitespace-collapsed.

    Directives (`.`, `#`), comments, `nofralloc`/`entry` markers and bare labels are dropped, so
    two spellings of the same instruction list compare equal.
    """
    out = []
    for line in text.splitlines():
        s = line.strip()
        if not s:
            continue
        low = s.lower()
        if low.startswith((".", "#", "//", "/*", "*", "entry", "nofralloc")):
            continue
        if low.endswith(":"):
            continue
        out.append(re.sub(r"\s+", " ", low))
    return out


def _matching_brace(text: str, start: int) -> int:
    """Offset just past the `}` that closes the `{` at `start`."""
    depth = 0
    for j in range(start, len(text)):
        if text[j] == "{":
            depth += 1
        elif text[j] == "}":
            depth -= 1
            if depth == 0:
                return j + 1
    return len(text)


def asm_block_texts(text: str) -> list[dict]:
    """Every asm block in a source, with its allow-list name, line and body.

    THE ONE EXTRACTOR. `faithful.find_asm` names blocks (and is what the installer uses);
    `_asm_blocks_of` used to find bodies with a second, different regex, so a block could be
    named by one reader and not seen by the other. Both readers now come from here: the names
    are faithful's, the body is the brace span behind that name. `__asm {}` and `asm {}` are
    the same block with a different spelling and the enclosing function's name.
    """
    import faithful  # noqa: PLC0415

    spans: list[tuple[str, int, int]] = []
    for m in faithful.ASM_DEF.finditer(text):
        if faithful._in_comment(text, m.start()):
            continue
        brace = text.find("{", m.end())
        if brace >= 0:
            spans.append((m.group(1), m.start(), brace))
    for m in faithful.ASM_BLOCK.finditer(text):
        if faithful._in_comment(text, m.start()):
            continue
        brace = text.find("{", m.start())
        if brace >= 0:
            spans.append((faithful._enclosing_function(text, m.start()), m.start(), brace))
    out, seen = [], set()
    for name, start, brace in sorted(spans, key=lambda s: s[1]):
        if brace in seen:
            continue
        seen.add(brace)
        end = _matching_brace(text, brace)
        out.append({"name": name, "line": text.count("\n", 0, start) + 1,
                    "text": text[brace:end], "insns": _asm_insns(text[brace + 1:end - 1])})
    return out


def _asm_blocks_of(text: str) -> list[list[str]]:
    """Normalised instruction lists of every asm block in a source."""
    return [b["insns"] for b in asm_block_texts(text)]


_SDK_BODIES: list[tuple[str, list[str]]] | None = None
_SDK_DEFS: dict[str, list[str]] | None = None


def _sdk_asm_bodies() -> list[tuple[str, list[str]]]:
    """(file stem, normalised instruction list) for every asm block in src/sdk."""
    global _SDK_BODIES
    if _SDK_BODIES is None:
        out = []
        for f in sorted(list(SDK_SRC.rglob("*.c")) + list(SDK_SRC.rglob("*.h"))
                        + list(SDK_SRC.rglob("*.s"))):
            try:
                text = f.read_text(errors="replace")
            except OSError:
                continue
            for body in _asm_blocks_of(text):
                out.append((f.stem, body))
        _SDK_BODIES = out
    return _SDK_BODIES


def sdk_asm_defs() -> dict[str, list[str]]:
    """Name -> SDK source files that define it AS ASSEMBLY.

    This is the vendor-source provenance category. A name is in here when the shipped SDK
    source defines it as an `asm` function or carries an `asm {}` block inside its body. The
    earlier check matched the name anywhere in the concatenated SDK text, so a C definition
    with the same name (OSInit, OSReport, PSMTXConcat the C wrapper) counted as asm evidence;
    that is a claim, not a fact. Only an asm definition is evidence.
    """
    global _SDK_DEFS
    if _SDK_DEFS is None:
        defs: dict[str, list[str]] = {}
        for f in sorted(list(SDK_SRC.rglob("*.c")) + list(SDK_SRC.rglob("*.h"))
                        + list(SDK_SRC.rglob("*.s"))):
            try:
                text = f.read_text(errors="replace")
            except OSError:
                continue
            for b in asm_block_texts(text):
                defs.setdefault(b["name"], []).append(str(f.relative_to(ROOT)))
        _SDK_DEFS = defs
    return _SDK_DEFS


def sdk_defines(name: str) -> list[str]:
    """SDK files that define `name` as assembly (empty when it is C or absent)."""
    return sorted(set(sdk_asm_defs().get(name, [])))


def sdk_asm_suffix(unit: str, source: str | Path | None = None) -> list[str]:
    """SDK asm-block file stems whose body this unit's body is a suffix of.

    The honest carrier is a dead epilogue the split carved into its own unit: the developers
    wrote `asm void Run { ... blr; lwz r0,0x1c(r1); ... blr }` and the trailing restore-and-return
    after `blr` lands as a separate symbol. It is unreachable from any C body (no compiler emits
    dead code), and it is the vendor's, so a unit whose instruction stream is a suffix of a
    shipped SDK asm block is proven.
    """
    src = _unit_source(unit, source)
    if src is None or src.suffix == ".s":
        return []
    try:
        import faithful  # noqa: PLC0415
        blocks = faithful.find_asm(src.read_text(errors="replace"))
    except Exception:  # noqa: BLE001
        return []
    if not blocks:
        return []
    hits = []
    for unit_body in _asm_blocks_of(src.read_text(errors="replace")):
        n = len(unit_body)
        if n < 3:
            continue
        for stem, sdk_insns in _sdk_asm_bodies():
            for i in range(len(sdk_insns) - n + 1):
                if sdk_insns[i:i + n] == unit_body:
                    hits.append(stem)
                    break
    return sorted(set(hits))


#: Instructions MWCC cannot emit from any C construct. A source block containing one of these is
#: assembly the developers had to write (or a vendor routine copied verbatim) - no C body can
#: produce it, so the block cannot be a transcription of ordinary compiled code.
#: Only PRIVILEGED/system instructions belong here. The paired-single family, lwzu/lbzux,
#: dcbz/dcbt and the float/CR moves were listed as compiler-unreachable on the strength of a
#: probe note, but the installed tree falsifies that: a 120-unit sample of matched units whose
#: sources contain NO asm found 7 whose compiler objects carry psq_l/psq_st and lwzu
#: (e.g. main:auto_fn_8006DAF8_text.c is 17 lines of plain C and its object opens with
#: `psq_st f31,40(r1)`). Treating those opcodes as proof marked ordinary compiler output as
#: hand-written assembly. Genuine asm must now stand on structural evidence (no CodeWarrior
#: .comment stamp = assembler-produced, an assembler-only relocation, or shipped SDK asm
#: source); this list is only the remaining system-instruction corroboration.
ASM_ONLY_OPS = (
    "mfspr", "mtspr", "mfmsr", "mtmsr", "rfi", "twi", "tw", "mftb",
    "dcbi", "icbi", "isync", "sync", "eieio", "tlbsync", "wrtee", "wrteei",
    "mtdec", "mfdec",
    # FPU control-register access (mffs/mtfsf/mcrfs). The SDK ships ReadFPSCR/WriteFPSCR as
    # assembly because no plain C expression names FPSCR; keep these in the privileged family
    # so those pre-existing units prove structurally.
    "mffs", "mtfsf", "mcrfs",
    # Paired-single ARITHMETIC is a different family from psq_l/psq_st. MWCC can emit the
    # load/store pair for an f32 save (see main:auto_fn_8006DAF8_text's compiler-made
    # prologue), but it exposes no vector type or intrinsic that produces ps_madds/ps_muls/
    # ps_sum/ps_merge/ps_* arithmetic - the Dolphin SDK itself writes those routines in
    # assembly (src/sdk/mtx/mtx.c). A block containing one of these is therefore assembly the
    # authors had to write; psq_l/psq_st/psq_lu/psq_stu stay OUT of this list.
    "ps_add", "ps_sub", "ps_mul", "ps_muls0", "ps_muls1", "ps_madd", "ps_madds0",
    "ps_madds1", "ps_sum0", "ps_sum1", "ps_merge00", "ps_merge01", "ps_merge10",
    "ps_merge11", "ps_neg", "ps_abs", "ps_div", "ps_sel", "ps_res", "ps_rsqrte",
    "ps_cmpu0", "ps_cmpo0", "ps_cmpu1", "ps_cmpo1",
)


def block_ops(block_text: str) -> list[str]:
    """Assembler-only MNEMONICS in ONE asm block's own text.

    The unit-level version scanned the whole file, so one real `mtspr` block certified every
    other block in the same candidate. Validity is a property of a block. Only the instruction
    mnemonic counts (first token of a real instruction line): a symbol or comment that spells
    `mtspr` is not evidence, and scanning the whole line made it one.
    """
    ops = set()
    for line in _asm_insns(block_text):
        op = line.split(" ", 1)[0]
        if op in ASM_ONLY_OPS:
            ops.add(op)
    return sorted(ops)


def asm_only_ops(unit: str, source: str | Path | None = None) -> list[str]:
    """Assembler-only opcodes present in this unit's source asm blocks (union)."""
    src = _unit_source(unit, source)
    if src is None or src.suffix == ".s":
        return []
    try:
        text = src.read_text(errors="replace")
    except OSError:
        return []
    return sorted({o for b in asm_block_texts(text) for o in block_ops(b["text"])})


#: Relocation types mwcceppc never emits from C source, so their presence in a retail object
#: is proof the original source was assembly even when the object carries a CodeWarrior
#: `.comment` (an inline `asm` block in a .c is stamped like C). A compiled object always
#: emits the sign-adjusted `R_PPC_ADDR16_HA` for `lis rX, foo@ha`; the unadjusted
#: `R_PPC_ADDR16_HI` (`@h`) appears only in hand-written assembly. `R_PPC_REL14` is a 14-bit
#: branch relocation left for the LINKER to resolve: a C compiler resolves every intra-function
#: branch at compile time, so a REL14 to a defined interior symbol is a hand-assembly branch to
#: a global label. Measured across the whole image: `ADDR16_HA` in 2606 compiled objects,
#: `ADDR16_HI`/`REL14` only in the MetroTRK asm stubs, the CRT init vector, OSGetTime's asm
#: self-loop and the three threaded bytecode interpreters (mbg0/1/2 fn_*_1DEC) - never in a
#: compiler-stamped C body.
ASM_ONLY_RELOCS = ("R_PPC_ADDR16_HI", "R_PPC_REL14")


def reloc_signature(obj: Path) -> list[str]:
    """Assembler-only relocation types in a retail object.

    The classic carrier is a threaded bytecode interpreter: it dispatches through a computed
    goto table of interior code-label addresses (``&&label``, which MWCC rejects), loading each
    address with ``lis rX, table@h`` + ``ori`` and branching to global interior labels - both
    of which surface as these relocation types and neither of which C can express.
    """
    if obj is None:
        return []
    binutils = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"
    if not binutils.is_file():
        return []
    try:
        import subprocess  # noqa: PLC0415
        proc = subprocess.run([str(binutils), "-r", str(obj)],
                              capture_output=True, text=True)
        text = proc.stdout or ""
    except OSError:
        return []
    return sorted({m.group(1) for m in re.finditer(
        r"\b(" + "|".join(ASM_ONLY_RELOCS) + r")\b", text)})


#: A dead-write signature no optimising compiler emits. `-O4,p` deletes every instruction whose
#: result is never read, so a retail body that both (a) executes a standalone `addc` whose carry
#: no later instruction consumes and (b) writes a GPR that nothing in the function reads cannot be
#: compiler output from any C source - the compiler would have removed both. The original authors
#: therefore wrote that body in assembly (or transcribed it from a vendor manual).
#: Measured across all 7,615 retail objects in build/GF7E01 (regress d145): exactly one object,
#: fn_801CC744 (two dead `li r6,0`, a dead `srawi r0,r3,31`, and an `addc` with no carry consumer).
_CARRY_CONSUMER = re.compile(r"\b(adde|subfe|addme|subfme|addze|subfze|mfxer|mcrxr)\b")
_INSN = re.compile(r"^\s*[0-9a-f]+:\s+([a-z][a-z0-9._]*)\s*(.*)$")
_REG = re.compile(r"\br(\d+)\b")
_READ_ONLY_OPS = {"cmpw", "cmplw", "cmpi", "cmpli", "cmp", "fcmpu", "fcmpo",
                  "b", "bl", "blr", "bc", "bcl", "bclr", "bcctr"}


def _dead_gpr_writes(text: str) -> list[int]:
    """GPRs written but never read anywhere in the function (r1/r3 excluded: stack, return)."""
    written: set[int] = set()
    read: set[int] = set()
    for line in text.splitlines():
        m = _INSN.match(line)
        if not m:
            continue
        op, args = m.group(1), m.group(2)
        regs = [int(x) for x in _REG.findall(args)]
        if not regs:
            continue
        if op in _READ_ONLY_OPS:
            read.update(regs)
            continue
        written.add(regs[0])
        read.update(regs[1:])
        if "(" in args:
            read.add(regs[-1])          # memory operand base register
    return sorted(r for r in written - read if r not in (1, 3))


def dead_ops(unit: str) -> list[str]:
    """Dead-write signature: a standalone `addc` plus at least one never-read GPR write."""
    obj = _obj_for(unit)
    if obj is None:
        return []
    text = _disasm(obj)
    if "addc" not in text or _CARRY_CONSUMER.search(text):
        return []
    dead = _dead_gpr_writes(text)
    if not dead:
        return []
    return [f"standalone addc with no carry consumer and dead write(s) to "
            + ", ".join(f"r{r}" for r in dead)]


_PROOF_CACHE: dict[str, dict] = {}


def _object_proof(unit: str) -> dict:
    """Facts about the retail OBJECT that prove it was assembled, not compiled from C.

    These are unit-level: if the whole object was produced by an assembler, every instruction
    in it - and therefore every asm block reconstructing it - is developer-written assembly.
    Memoised per unit: a census asks the same question for every candidate of a unit.
    """
    if unit in _PROOF_CACHE:
        return _PROOF_CACHE[unit]
    obj = _obj_for(unit)
    if obj is None:
        _PROOF_CACHE[unit] = {"object": None, "stamp": None, "privileged": [], "relocs": [],
                             "dead": [], "reasons": []}
        return _PROOF_CACHE[unit]
    stamp = b"CodeWarrior" in _comment(obj)
    text = _disasm(obj)
    # Mnemonic field only: objdump prints the symbol/operand text too, and a symbol whose
    # name happens to be `sync` is not an instruction.
    hits = sorted({m.group(1) for line in text.splitlines()
                   if (m := _INSN.match(line)) and m.group(1) in PRIVILEGED_XO})
    relocs = reloc_signature(obj)
    dead = dead_ops(unit)
    reasons = []
    if not stamp:
        reasons.append("no CodeWarrior .comment (assembler-produced object)")
    if hits:
        reasons.append("privileged opcodes in the retail object: " + ", ".join(hits))
    if relocs:
        reasons.append("assembler-only relocation types " + ", ".join(relocs)
                       + " (mwcceppc emits ADDR16_HA and resolves intra-function branches, "
                         "never these)")
    if dead:
        reasons.append("; ".join(dead) + " - an optimising compiler deletes dead code, so the "
                       "original authors wrote this body as assembly")
    _PROOF_CACHE[unit] = {"object": obj, "stamp": stamp, "privileged": hits,
                          "relocs": relocs, "dead": dead, "reasons": reasons}
    return _PROOF_CACHE[unit]


_DEFINE_ALIAS = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*$", re.M)


def symbol_aliases(text: str) -> dict[str, str]:
    """alias -> canonical name, from `#define canonical alias` in the source.

    The MSL helpers keep their library names in source and are renamed to the split's
    address-based symbols by a `#define`; the same shim renames SDK routines. A block spelled
    with the alias is still the vendor routine, so the name lookup must follow the alias or a
    genuine MSL body is demoted for a spelling difference.
    """
    return {m.group(2): m.group(1) for m in _DEFINE_ALIAS.finditer(text)}


def _block_proof(unit: str, block: dict, aliases: dict[str, str] | None = None) -> dict:
    """Facts about ONE asm block that prove the developers wrote that block as assembly."""
    name, text = block["name"], block["text"]
    aliases = aliases or {}
    # A block may be spelled with the split's symbol; the canonical (vendor) name is the one
    # the shipped source and MSL catalogue use.
    canonical = aliases.get(name, name)
    reasons = []
    ops = block_ops(text)
    if ops:
        reasons.append("assembler-only opcode(s) in the block: " + ", ".join(ops[:6])
                       + (" ..." if len(ops) > 6 else ""))
    for candidate in dict.fromkeys((name, canonical)):
        sdk = sdk_defines(candidate)
        if sdk:
            reasons.append("shipped SDK source defines " + candidate + " as assembly ("
                           + ", ".join(sdk[:3]) + (")" if len(sdk) <= 3 else ", ...)"))
        if candidate in MSL_RUNTIME_ASM:
            reasons.append("MSL runtime assembly " + candidate)
        if candidate in VENDOR_ASM_MACRO_ROUTINES:
            reasons.append("shipped SDK writes " + candidate
                           + " through its asm FIFO macros (src/sdk/gx/__gx.h)")
    tails = _sdk_suffixes(block["insns"])
    if tails:
        reasons.append("body is the dead tail of a shipped SDK asm block in " + ", ".join(tails))
    return {"name": name, "line": block["line"], "reasons": reasons,
            "proven": bool(reasons)}


_SYM_OPERAND = re.compile(
    r"(?<![%\w])(?!(?:r|f|cr|qr|vs|v)\d+\b)(?:[A-Za-z_]\w*)"
    r"(@(?:ha|h|l|loword|hiword|sda21))?\b")


def _mask_symbols(insns: list[str]) -> list[str]:
    """Erase LINK NAMES from a body, keeping the instruction and its addressing form.

    The split renames vendor globals: the SDK's `__OldStack` is the retail object's
    `lbl_80386704`. The instruction stream is identical and only the symbol spelling differs,
    so a body comparison that keeps names rejects every copied vendor routine for a reason
    that has nothing to do with authorship. Registers, immediates, displacements and the `@ha`
    / `@l` suffix are preserved, so this is still a structural comparison.
    """
    out = []
    for line in insns:
        op, _, rest = line.partition(" ")
        # mask only in the operand field; a bare label line was already dropped upstream
        rest = _SYM_OPERAND.sub(lambda m: "SYM" + (m.group(1) or ""), rest)
        out.append((op + " " + rest).strip())
    return out


def _sdk_suffixes(insns: list[str]) -> list[str]:
    n = len(insns)
    if n < 3:
        return []
    key = _mask_symbols(insns)
    hits = []
    for stem, sdk_insns in _sdk_asm_bodies():
        sdk_key = _mask_symbols(sdk_insns)
        for i in range(len(sdk_key) - n + 1):
            if sdk_key[i:i + n] == key:
                hits.append(stem)
                break
    return sorted(set(hits))


def _source_path_of(unit: str, source: str | Path | None) -> Path | None:
    return _unit_source(unit, source)


def unit_aliases(unit: str, text: str) -> dict[str, str]:
    """Alias -> canonical names known for this unit, from the candidate AND its installed source.

    A candidate that has already expanded the `#define` still belongs to a unit whose source
    records the mapping; the tree's own record is evidence, not a guess.
    """
    aliases = symbol_aliases(text)
    src = _unit_source(unit)
    if src is not None and src.suffix != ".s":
        try:
            for alias, canon in symbol_aliases(src.read_text(errors="replace")).items():
                aliases.setdefault(alias, canon)
        except OSError:
            pass
    return aliases


def block_verdicts_text(unit: str, text: str) -> list[dict]:
    """Validity of every asm block in a source text, block by block.

    A block is VALID the moment any independent category proves the original authors wrote
    assembly: an assembler-produced retail object, an instruction no C compiler can emit, a
    vendor SDK asm definition, an MSL runtime helper, or a body that is the dead tail of a
    vendor asm block. Otherwise it is INVALID: a transcription of compiler output.
    """
    obj = _object_proof(unit)
    aliases = unit_aliases(unit, text)
    out = []
    for block in asm_block_texts(text):
        proof = _block_proof(unit, block, aliases)
        reasons = list(proof["reasons"]) + list(obj["reasons"])
        out.append({"unit": unit, "name": proof["name"], "line": proof["line"],
                    "proven": bool(reasons), "reasons": reasons,
                    "block_reasons": proof["reasons"], "object_reasons": obj["reasons"]})
    return out


def block_verdicts(unit: str, source: str | Path | None = None) -> list[dict]:
    """Validity of every asm block in a candidate/installed source."""
    src = _source_path_of(unit, source)
    if src is None or src.suffix == ".s":
        return []
    try:
        return block_verdicts_text(unit, src.read_text(errors="replace"))
    except OSError:
        return []


def gate_text(unit: str, text: str) -> dict:
    """The gate decision for a source TEXT (a candidate that is not on disk yet)."""
    verdicts = block_verdicts_text(unit, text)
    unproven = [v["name"] for v in verdicts if not v["proven"]]
    return {"unit": unit, "blocks": verdicts, "unproven": unproven,
            "valid": not unproven, "has_asm": bool(verdicts)}


def asm_gate(unit: str, source: str | Path | None = None) -> dict:
    """The single gate decision: may this source's asm blocks be installed?

    `valid` is true when every block is proven; `unproven` names the blocks that are not.
    A source with no asm blocks is trivially valid. Callers (installer, measurement, MCP,
    faithfulness check) all use this so one block cannot pass one path and fail another.
    """
    src = _source_path_of(unit, source)
    if src is None:
        return {"unit": unit, "src": None, "blocks": [], "unproven": [],
                "valid": True, "has_asm": False}
    if src.suffix == ".s":
        return {"unit": unit, "src": str(src), "blocks": [], "unproven": [],
                "valid": True, "has_asm": False}
    try:
        res = gate_text(unit, src.read_text(errors="replace"))
    except OSError:
        return {"unit": unit, "src": str(src), "blocks": [], "unproven": [],
                "valid": True, "has_asm": False}
    res["src"] = str(src)
    return res


def provenance(unit: str, source: str | Path | None = None) -> dict:
    """Unit-level provenance, plus per-block verdicts when a C/C++ source names blocks.

    A retail object is not required: a unit whose shipped SDK source defines the routine as
    assembly is proven by that source alone. The old early return ("no retail object") marked
    nine OS/OSContext routines UNPROVEN even though `src/sdk/os/*.c` writes them out as
    `asm void ...` - it was checking for an object it does not need.
    """
    obj = _object_proof(unit)
    why = list(obj["reasons"])
    src = _source_path_of(unit, source)
    blocks = block_verdicts(unit, src) if src is not None and src.suffix != ".s" else []
    # Per-block evidence also proves the unit; report the reasons once each.
    for b in blocks:
        for r in b["block_reasons"]:
            if r not in why:
                why.append(r)
    # A source that is not in the tree yet (an open unit) may still be proven by its NAME.
    names = [b["name"] for b in blocks] if blocks else [unit.rpartition(":")[2] or unit]
    if not blocks:
        for name in names:
            sdk = sdk_defines(name)
            if sdk:
                why.append("shipped SDK source defines " + name + " as assembly ("
                           + ", ".join(sdk[:3]) + ")")
            if name in MSL_RUNTIME_ASM:
                why.append("MSL runtime assembly " + name)
    return {"unit": unit, "proven": bool(why),
            "compiler_stamped": obj["stamp"], "privileged": obj["privileged"],
            "asm_only_ops": asm_only_ops(unit, src),
            "sdk_source": [n for n in names if sdk_defines(n)],
            "sdk_defines": [n for n in names if sdk_defines(n)],
            "reloc_signature": obj["relocs"], "dead_ops": obj["dead"],
            "blocks": blocks,
            "why": "; ".join(why) or
            ("no assembler-produced object, assembler-only opcode, SDK asm definition, MSL "
             "helper or vendor-asm tail - the retail object is compiler output, so this body "
             "is a transcription of C")}


def scan_src() -> list[dict]:
    """Every asm block in the installed tree, with the block-level verdict."""
    out = []
    for src in sorted((ROOT / "src").rglob("*")):
        if src.suffix not in (".c", ".cp", ".cpp"):
            continue
        try:
            text = src.read_text(errors="replace")
        except OSError:
            continue
        import faithful  # noqa: PLC0415
        if not faithful.find_asm(text):
            continue
        unit = src.stem
        module = src.parent.name if src.parent.name not in ("src", "GF7E01") else "main"
        key = unit if module == "main" else f"{module}:{unit}"
        gate = asm_gate(key, src)
        out.append({"src": str(src.relative_to(ROOT)), "unit": key,
                    "proven": gate["valid"], "blocks": gate["blocks"],
                    "unproven": gate["unproven"],
                    "why": "; ".join(r for b in gate["blocks"] for r in b["reasons"])})
    return out


BASELINE = ROOT / "config" / "GF7E01" / "asm_unproven_baseline.json"


def _baseline() -> dict:
    """Units whose asm body was installed BEFORE the provenance gate existed.

    DEFECT #1069: nine allow-listed units cannot be proven by any rule the project has (they
    carry a CodeWarrior stamp and no assembler-only instruction or relocation), so the check
    could never reach a green run - and a check that always fails teaches everyone to ignore it.
    The honest treatment is a NAMED, BOUNDED backlog: each entry keeps the reason it is not
    proven, so the debt is visible instead of absorbed, and anything NOT in the file still fails.
    The rule for adding an entry: the body is already installed and its removal would need a C
    re-derivation; a NEW asm body may never be added here.
    """
    try:
        return json.loads(BASELINE.read_text())
    except (OSError, ValueError):
        return {}


def main(argv: list[str]) -> int:
    if not ALLOWED.is_file():
        print(f"asm_provenance: missing {ALLOWED.relative_to(ROOT)}", file=sys.stderr)
        return 2
    allowed = json.loads(ALLOWED.read_text())
    units = [a for a in argv if not a.startswith("--")] or list(allowed)
    bad = []
    for u in units:
        p = provenance(u)
        if p["proven"]:
            print(f"  PROVEN   {u}: {p['why']}")
        else:
            base = _baseline()
            name = u.rpartition(":")[2]
            if name in base or u in base:
                print(f"  KNOWN-UNPROVEN (baseline) {u}: {p['why']}")
                print(f"      recorded reason: {base.get(u) or base.get(name)}")
            else:
                bad.append(p)
                print(f"  UNPROVEN {u}: {p['why']}")
    if "--src" in argv:
        rows = scan_src()
        viol = [r for r in rows if not r.get("proven")]
        print(f"src asm blocks: {len(rows)} file(s), {len(viol)} without provenance")
        for r in viol:
            print(f"  VIOLATION {r['src']} ({r['unit']}): {r['why']}")
        bad += viol
    base = _baseline()
    known = sum(1 for u in units
                if not provenance(u)["proven"]
                and (u in base or u.rpartition(":")[2] in base))
    if bad:
        print(f"asm_provenance: {len(bad)} unit(s) use or allow asm without proof that the "
              f"original authors wrote assembly")
        return 1
    # Say exactly what was established: proven, or baselined with a recorded reason. Claiming
    # "every one is proven" while nine print KNOWN-UNPROVEN would be the kind of quiet lie this
    # project's rules forbid.
    if known:
        print(f"asm_provenance: {len(units) - known} of {len(units)} unit(s) proven assembly; "
              f"{known} are KNOWN-UNPROVEN on the recorded baseline "
              f"({BASELINE.relative_to(ROOT)}) - debt, not proof")
    else:
        print(f"asm_provenance: every one of {len(units)} unit(s) is proven assembly")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
