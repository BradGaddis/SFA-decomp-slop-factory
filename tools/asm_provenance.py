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
    return {"unit": unit, "proven": bool(why), "compiler_stamped": stamp,
            "privileged": hits, "why": "; ".join(why) or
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
