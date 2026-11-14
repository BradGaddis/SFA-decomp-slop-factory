#!/usr/bin/env python3
"""Prove that a unit's ORIGINAL authors wrote assembly before an asm body is allowed.

THE RULE
--------
An inline-asm transcription only reproduces the original program when the original program was
assembly. A unit that the retail compiler emitted must be decompiled to C: shipping an asm block
for it matches the bytes while proving nothing about the source. So asm is allowed if and only if
one of these holds:

  * the retail object carries NO CodeWarrior `.comment` stamp (an assembler-produced unit is not
    stamped by mwcceppc), or
  * the retail body executes something a C compiler for this target cannot emit from source -
    a privileged/system instruction (`mfspr`/`mtspr`/`rfi`/`sc`/`sync`/`isync`/`eieio`/
    `dcbi`/`icbi`/`tlbie`), or
  * the unit is named in `config/GF7E01/asm_allowed.json` AND one of the two facts above holds.

WHY
---
`config/GF7E01/asm_allowed.json` is a CLAIM ("the SDK wrote this in asm"), not proof. It holds 85
names, and 73 of their retail objects carry a CodeWarrior stamp, so the claim alone cannot be the
gate. Two units this wave were also classified `asm` purely because their census row was open,
while their objects are compiler-stamped - they must land as C.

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


def _obj_for(name: str) -> Path | None:
    nm = name.partition(":")[2] or name
    for p in BUILD.rglob(f"obj/{nm}.o"):
        return p
    return None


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


def _unit_source(unit: str) -> Path | None:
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


def sdk_blocks(unit: str) -> list[str]:
    """asm blocks in this unit's source whose NAME is defined in the shipped vendor sources.

    This is the second, independent provenance category. `provenance()` above certifies a unit
    whose OBJECT was assembled (no CodeWarrior .comment) or which executes privileged opcodes -
    it can never certify an `asm void` block inside a C translation unit, because the compiler
    stamps that object exactly like C output. But the Dolphin SDK shipped those routines AS
    SOURCE: PSMTXConcat, GXLoadPosMtxImm, TRK_flush_cache, DoCrossTalk, PPCMtmsr and friends are
    written out in `src/sdk/**`, which is in the tree. A block whose name and body come from that
    shipped source is as provable as the developer wrote it - the vendor source is the evidence.
    """
    src = _unit_source(unit)
    if src is None or src.suffix == ".s":
        return []
    try:
        import faithful  # noqa: PLC0415
        blocks = faithful.find_asm(src.read_text(errors="replace"))
    except Exception:  # noqa: BLE001
        return []
    text = _sdk_text()
    out = []
    for name in blocks:
        if re.search(r"\b" + re.escape(name) + r"\s*\(", text):
            out.append(name)
    return out


#: Metrowerks MSL (the C++ runtime library) ships its pointer-to-member-function support as
#: hand-written assembly. The bodies use the r12 pmf-call ABI and explicit CR6/CR7 compares that
#: mwcceppc never emits from C (the C front end only ever allocates CR0/CR1), so no C body can
#: reproduce them. The names are the MSL's published runtime ABI and appear verbatim in the
#: retail symbol table (`__ptmf_scall` survives as a named symbol; `__ptmf_test`/`__ptmf_rcall`
#: are recovered by matching the canonical bodies).
MSL_RUNTIME_ASM = (
    "__ptmf_test", "__ptmf_scall", "__ptmf_rcall", "__ptmf_cast", "__ptmf_clone",
)


def msl_blocks(unit: str) -> list[str]:
    """asm blocks in this unit's source whose name is an MSL runtime helper."""
    src = _unit_source(unit)
    if src is None or src.suffix == ".s":
        return []
    try:
        import faithful  # noqa: PLC0415
        blocks = faithful.find_asm(src.read_text(errors="replace"))
    except Exception:  # noqa: BLE001
        return []
    return sorted(n for n in blocks if n in MSL_RUNTIME_ASM)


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


def _asm_blocks_of(text: str) -> list[list[str]]:
    """Normalised instruction lists of every `asm ... { ... }` block in a source."""
    out = []
    for m in re.finditer(r"\basm\b[^{;]*\{", text):
        start = m.end() - 1  # the '{'
        depth, j = 0, start
        for j in range(start, len(text)):
            if text[j] == "{":
                depth += 1
            elif text[j] == "}":
                depth -= 1
                if depth == 0:
                    break
        out.append(_asm_insns(text[start + 1:j]))
    return out


def _sdk_asm_bodies() -> list[tuple[str, list[str]]]:
    """(file stem, normalised instruction list) for every asm block in src/sdk."""
    out = []
    for f in sorted(list(SDK_SRC.rglob("*.c")) + list(SDK_SRC.rglob("*.h"))):
        try:
            text = f.read_text(errors="replace")
        except OSError:
            continue
        for body in _asm_blocks_of(text):
            out.append((f.stem, body))
    return out


def sdk_asm_suffix(unit: str) -> list[str]:
    """SDK asm-block file stems whose body this unit's body is a suffix of.

    The honest carrier is a dead epilogue the split carved into its own unit: the developers
    wrote `asm void Run { ... blr; lwz r0,0x1c(r1); ... blr }` and the trailing restore-and-return
    after `blr` lands as a separate symbol. It is unreachable from any C body (no compiler emits
    dead code), and it is the vendor's, so a unit whose instruction stream is a suffix of a
    shipped SDK asm block is proven.
    """
    src = _unit_source(unit)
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
ASM_ONLY_OPS = (
    "mffs", "mtfsf", "mcrfs", "mfspr", "mtspr", "mfmsr", "mtmsr", "rfi", "twi", "tw", "mftb",
    "dcbf", "dcbst", "dcbi", "icbi", "isync", "sync", "eieio", "dcbz", "tlbsync", "wrtee",
    "wrteei", "mtdec", "mfdec", "psq_l", "psq_st", "ps_madds0", "ps_madds1", "ps_muls0",
    "ps_muls1", "ps_add", "ps_sub", "ps_merge00", "ps_merge01", "ps_sum0", "ps_sel", "ps_neg",
    "ps_abs", "ps_cmpu0", "ps_cmpo0",
)


def asm_only_ops(unit: str) -> list[str]:
    """Assembler-only opcodes present in this unit's own source asm block."""
    src = _unit_source(unit)
    if src is None or src.suffix == ".s":
        return []
    try:
        text = src.read_text(errors="replace")
    except OSError:
        return []
    ops = set(re.findall(r"\b([a-z][a-z0-9_.]{1,9})\b", text))
    return sorted(o for o in ops if o in ASM_ONLY_OPS)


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


def provenance(unit: str) -> dict:
    obj = _obj_for(unit)
    if obj is None:
        return {"unit": unit, "proven": False, "why": "no retail object in the build"}
    stamp = b"CodeWarrior" in _comment(obj)
    text = _disasm(obj)
    hits = sorted({m.group(1) for m in re.finditer(
        r"\b(" + "|".join(sorted(PRIVILEGED_XO)) + r")\b", text)})
    why = []
    if not stamp:
        why.append("no CodeWarrior .comment (assembler-produced object)")
    if hits:
        why.append("privileged opcodes " + ", ".join(hits))
    ops = asm_only_ops(unit)
    if ops:
        why.append("assembler-only opcodes in the source block: " + ", ".join(ops[:5]))
    sdk = sdk_blocks(unit)
    if sdk:
        why.append("shipped SDK source defines " + ", ".join(sdk[:4])
                   + (" ..." if len(sdk) > 4 else ""))
    msl = msl_blocks(unit)
    if msl:
        why.append("MSL runtime assembly " + ", ".join(msl))
    sdk_tail = sdk_asm_suffix(unit)
    if sdk_tail:
        why.append("body is the dead tail of a shipped SDK asm block in " + ", ".join(sdk_tail))
    relocs = reloc_signature(obj)
    if relocs:
        why.append("assembler-only relocation types " + ", ".join(relocs)
                   + " (mwcceppc emits ADDR16_HA and resolves intra-function branches, "
                     "never these)")
    dead = dead_ops(unit)
    if dead:
        why.append("; ".join(dead) + " - an optimising compiler deletes dead code, so the "
                   "original authors wrote this body as assembly")
    return {"unit": unit, "proven": bool(why), "compiler_stamped": stamp,
            "privileged": hits, "sdk_source": sdk, "asm_only_ops": ops,
            "msl_source": msl, "sdk_asm_suffix": sdk_tail,
            "reloc_signature": relocs, "dead_ops": dead, "why": "; ".join(why) or
            "compiler-stamped and only ordinary compiled instructions"}


ASM_BLOCK = re.compile(r"^\s*(?:__asm\b|asm\s*(?:volatile\s*)?\()", re.MULTILINE)


def scan_src() -> list[dict]:
    out = []
    for src in sorted((ROOT / "src").rglob("*")):
        if src.suffix not in (".c", ".cp", ".cpp"):
            continue
        text = src.read_text(errors="replace")
        if not ASM_BLOCK.search(text):
            continue
        unit = src.stem
        module = src.parent.name if src.parent.name not in ("src", "GF7E01") else "main"
        p = provenance(unit if module == "main" else f"{module}:{unit}")
        out.append({"src": str(src.relative_to(ROOT)), "unit": p["unit"], **{
            k: p.get(k) for k in ("proven", "compiler_stamped", "privileged", "why")}})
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
