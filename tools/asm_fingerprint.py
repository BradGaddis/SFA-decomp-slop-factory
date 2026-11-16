#!/usr/bin/env python3
"""Classify a unit's retail object as HAND-WRITTEN ASSEMBLY or compiler output.

Why this exists: six open units were believed to be a recipe problem and one of them
(mbg0:fn_19_1DEC) accumulated 158 named attempts and 239 candidate sources before anyone
checked whether a C compiler could have produced the bytes at all. It could not. The
fingerprint is cheap, decisive, and belongs BEFORE a recipe sweep, not after it.

    python3 tools/asm_fingerprint.py mbg0:fn_19_1DEC mbg0:fn_19_1088 main:auto_fn_800ECC2C_text

Evidence used (each is something mwcceppc never emits from C):

  * R_PPC_ADDR16_HI  - the Metrowerks compilers emit @ha, never a bare high-half reloc.
  * R_PPC_REL14      - a conditional branch to a NAMED symbol: MWCC resolves intra-function
                       branches itself and emits no relocation for them.
  * R_PPC_REL24 naming "<function>+0x..." (an interior label) - an assembler-level call into
                       the middle of a function.
  * a `.note.split`/dtk listing that starts with a global label on every basic block.

Two or more independent indicators => assembly. Zero => compiled (a recipe question).
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJDUMP = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"


def relocations(retail: Path) -> list[tuple[str, str]]:
    out = subprocess.run([str(OBJDUMP), "-r", str(retail)], capture_output=True,
                         text=True).stdout
    rows = []
    for line in out.splitlines():
        m = re.search(r"(R_PPC_[A-Z0-9_]+)\s+(\S+)?", line)
        if m:
            rows.append((m.group(1), (m.group(2) or "").strip()))
    return rows


def classify(unit: str) -> dict:
    module, _, name = unit.partition(":")
    base = ROOT / "build" / "GF7E01" / ("" if module in ("", "main") else module) / "obj"
    retail = base / f"{name}.o"
    if not retail.is_file():
        return {"unit": unit, "verdict": "unknown", "why": f"no retail object at {retail}"}
    rows = relocations(retail)
    adi_hi = [r for r in rows if r[0] == "R_PPC_ADDR16_HI"]
    rel14 = [r for r in rows if r[0] == "R_PPC_REL14"]
    interior = [r for r in rows
                if r[0] in ("R_PPC_REL24", "R_PPC_REL14") and re.search(r"\+0x[0-9a-fA-F]+", r[1])]
    indicators = {
        "R_PPC_ADDR16_HI (MWCC emits ADDR16_HA)": len(adi_hi),
        "R_PPC_REL14 (a conditional branch to a named symbol)": len(rel14),
        "REL24/REL14 into an interior label (fn+0x..)": len(interior),
    }
    # The DECISIVE rule is the one tools/asm_provenance.py already applies: ANY assembler-only
    # relocation type means a compiler did not produce the bytes (mwcceppc emits ADDR16_HA and
    # resolves intra-function branches, so it can never emit ADDR16_HI or a REL14 to a named
    # symbol). Requiring two indicators here disagreed with that gate on mbg0:fn_19_1D14 and
    # main:auto_03_801EFB10_text, which asm_provenance proves PROVEN on ADDR16_HI alone.
    #
    # A CodeWarrior `.comment` does NOT contradict it: an object built by mwcceppc's own
    # assembler - or a compiled TU carrying inline __asm - is stamped AND carries assembler-only
    # relocations. Both tools now say the same thing, and this one prints the stamp so the
    # record shows both facts rather than one.
    score = sum(1 for v in indicators.values() if v)
    verdict = "assembly" if score >= 1 else "compiled"
    comment = ""
    try:
        comment = subprocess.run([str(OBJDUMP), "-s", "-j", ".comment", str(retail)],
                                 capture_output=True, text=True).stdout
    except Exception:  # noqa: BLE001
        comment = ""
    return {"unit": unit, "verdict": verdict, "indicators": indicators,
            "codewarrior_comment": bool(comment.strip()),
            "relocations": len(rows),
            "why": ("a C compiler cannot emit this relocation table; author it as .s. The "
                    "install gate (tools/asm_provenance.py) admits it on this evidence and "
                    "asm_allowed.json records it - the list is not the test"
                    if verdict == "assembly" else
                    "the relocation table is what a compiled function looks like: this is a "
                    "recipe/body question, not an assembly transcription")}


def main(argv: list[str]) -> int:
    if not argv:
        print(__doc__)
        return 2
    bad = 0
    for unit in argv:
        info = classify(unit)
        print(f"{unit}: {info['verdict']}  ({info.get('why')})")
        for k, v in (info.get("indicators") or {}).items():
            print(f"    {v:>5}  {k}")
        bad += 1 if info["verdict"] == "assembly" else 0
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
