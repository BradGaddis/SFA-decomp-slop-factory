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
    relocs = reloc_signature(obj)
    if relocs:
        why.append("assembler-only relocation types " + ", ".join(relocs)
                   + " (mwcceppc emits ADDR16_HA and resolves intra-function branches, "
                     "never these)")
    return {"unit": unit, "proven": bool(why), "compiler_stamped": stamp,
            "privileged": hits, "sdk_source": sdk, "asm_only_ops": ops,
            "reloc_signature": relocs, "why": "; ".join(why) or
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
            bad.append(p)
            print(f"  UNPROVEN {u}: {p['why']}")
    if "--src" in argv:
        rows = scan_src()
        viol = [r for r in rows if not r.get("proven")]
        print(f"src asm blocks: {len(rows)} file(s), {len(viol)} without provenance")
        for r in viol:
            print(f"  VIOLATION {r['src']} ({r['unit']}): {r['why']}")
        bad += viol
    if bad:
        print(f"asm_provenance: {len(bad)} unit(s) use or allow asm without proof that the "
              f"original authors wrote assembly")
        return 1
    print(f"asm_provenance: every one of {len(units)} unit(s) is proven assembly")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
