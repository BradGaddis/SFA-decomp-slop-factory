#!/usr/bin/env python3
"""Enforce the source-fidelity rule: asm blocks only where the original was asm.

A decompilation reconstructs source. Transcribing a retail `.fn` block into an
`asm void f(void){ nofralloc ... }` wrapper reproduces the bytes but is not a
reconstruction, so it is only legitimate for functions whose shipped source
really was assembly (MetroTRK entry stubs, paired-single DSP kernels, C++ MSL
helpers, the hand-written SDK asm routines).

The decision is PROVENANCE, made per block by `asm_provenance.asm_gate`: an assembled
retail object, an assembler-only instruction or relocation, a shipped-SDK asm definition, an
MSL helper, or a vendor-asm dead tail. `config/GF7E01/asm_allowed.json` is a record of that
provenance (and `d32` keeps it honest), not the test - it was the test once, and a curated
claim is not evidence that a block was written by the developers.

    python3 tools/faithful.py            # report every asm block and whether it is allowed
    python3 tools/faithful.py --strict   # non-zero exit when a violation exists
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src" / "GF7E01"
ALLOWED = ROOT / "config" / "GF7E01" / "asm_allowed.json"
# `extern "C" asm void f(...)` is the same evasion with a linkage prefix: the `"C"` between
# `extern` and `asm` made the anchored prefix list skip the whole line, so an `asm void` body
# behind an `extern "C"` (or `extern "C++"`) linkage spec was invisible to the gate
# (lane348: m9:fn_12_330 shipped exactly that).
ASM_DEF = re.compile(
    r"^\s*(?:(?:static|extern(?:\s+\"[A-Za-z+]*\")?|__declspec\([^)]*\))\s+)*asm\s+"
    r"(?:(?:static|extern(?:\s+\"[A-Za-z+]*\")?|__declspec\([^)]*\))\s+)*void\s+(\w+)\s*\(",
    re.M)
# An `__asm { ... }` / `asm { ... }` statement block is the same evasion with a different
# spelling. It is NOT anchored at `^`: MWCC accepts `void f(void) { __asm { nop } }` with the
# block mid-line, and the anchor made that spelling invisible to every scanner.
ASM_BLOCK = re.compile(r"(?<![A-Za-z0-9_])(?:__asm|asm)\s*\{")
# An anonymous `asm { }` block belongs to the function that encloses it. Reporting it as
# `<asm{} block>` made it unaddressable by the allow-list, whose entries are function names:
# a unit whose shipped source really was assembled (GX's psq_l/psq_st copies, the DSP
# kernels) could never be allow-listed, so the block stayed "not allow-listed" forever and
# the unit could not install however exact its object was (lane270: main:fn_8015BD04).
FUNC_DEF = re.compile(
    r"^[ \t]*(?:[A-Za-z_][\w \t\*]*?[\s\*])([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{", re.M)


def _in_comment(text: str, pos: int) -> bool:
    line_start = text.rfind("\n", 0, pos) + 1
    return re.match(r"\s*(?://|/\*|\*)", text[line_start:pos]) is not None


def _enclosing_function(text: str, pos: int) -> str:
    """Name of the function whose body contains `pos`, else `<asm{} block>`.

    The allow-list is keyed by function name, so an anonymous block must carry the name of
    the function it sits in; otherwise no allow-list entry can ever name it.
    """
    name = ""
    for m in FUNC_DEF.finditer(text):
        if m.start() >= pos:
            break
        name = m.group(1)
    return name or "<asm{} block>"


def find_asm_positions(text: str) -> list[tuple[str, int]]:
    """(name, offset) for every asm block, so a report can name the line."""
    found = [(m.group(1), m.start()) for m in ASM_DEF.finditer(text)
             if not _in_comment(text, m.start())]
    for m in ASM_BLOCK.finditer(text):
        if _in_comment(text, m.start()):
            continue
        found.append((_enclosing_function(text, m.start()), m.start()))
    return sorted(found, key=lambda x: x[1])


def find_asm(text: str) -> list[str]:
    """Every asm block in a source, one spelling for every reader.

    Named definitions are reported by name; a brace block by the name of the function that
    encloses it (so the allow-list can name it), or `<asm{} block>` when no enclosing
    definition can be found. The installer
    (`reject_asm`), the measurement (`unit_sections.asm_blocks`) and this gate all call this,
    so a block cannot be visible to one and invisible to another.
    """
    return [name for name, _pos in find_asm_positions(text)]


def asm_gate(unit: str, text: str) -> dict:
    """Block-level provenance decision for a source TEXT. One rule, every caller.

    An asm block is VALID when the evidence says the original developers wrote assembly:
    an assembler-produced retail object, an instruction no C compiler can emit, a vendor SDK
    asm definition, an MSL runtime helper, or the dead tail of a vendor asm block. It is
    INVALID when the retail object is compiler output and the block contains only ordinary
    compiled instructions - that is a transcription of C, whatever its score.
    """
    import asm_provenance as A  # noqa: PLC0415
    return A.gate_text(unit, text)


def reject_reason(text: str, unit: str) -> str | None:
    """Why this body may not be STORED as a candidate, or None if it may.

    A body holding an `asm void` block is only admissible when provenance says the original
    authors wrote assembly. The allow-list is no longer the test: it was a curated CLAIM, and
    the claim is not proof (`asm_provenance.py`). The gate now asks each block for its own
    evidence. Storing an unproven block makes every funnel read a unit as solved, so the write
    paths refuse it here, once, in the same voice the installer uses.
    """
    blocks = find_asm(text)
    if not blocks:
        return None
    full = unit if ":" in unit else f"main:{unit}"
    gate = asm_gate(full, text)
    if gate["valid"]:
        return None
    return (f"asm block(s) {gate['unproven']} have no provenance - the retail object is "
            f"compiler output and the block contains only instructions a C compiler emits: "
            f"a transcription is not a reconstruction, and it is not installable at any score")


def allow_list() -> dict[str, list[str]]:
    if not ALLOWED.is_file():
        return {}
    data = json.loads(ALLOWED.read_text())
    return {k: list(v) for k, v in data.items()}


def scan() -> list[tuple[str, str, int]]:
    """Every asm block in the tree, main executable AND the REL modules.

    The modules were never scanned, so an asm paste in m4/m8/m9 passed the gate's
    fidelity check - and the installer's own asm allow-list check is per batch, not per
    tree. The unit key is `module:stem` for a REL source so the allow-list can name it.
    """
    out: list[tuple[str, str, int]] = []
    # Every source under src/, recursively - not just the module directories that own a
    # splits.txt. `src/sdk/**` is where hand-written Dolphin assembly legitimately lives and it
    # was never scanned, so the report could say "129 blocks, 75 not allow-listed" while
    # src/sdk/axfx/reverb_hi.c carried `asm static void DoCrossTalk(...)` - the block that
    # stopped fn_80149DA0 installing. The unit key is `module:stem` when the first path
    # component owns a splits.txt, else the stem, which is how an allow-list entry names it.
    for path in sorted(list(SRC.rglob("*.c")) + list(SRC.rglob("*.cp"))):
        rel = path.relative_to(SRC).parts
        if any(part in ("include", "__pycache__") for part in rel):
            continue
        module = ""
        if len(rel) > 1 and (ROOT / "config" / "GF7E01" / rel[0] / "splits.txt").is_file():
            module = rel[0]
        text = path.read_text(errors="replace")
        key = f"{module}:{path.stem}" if module else path.stem
        for func, pos in find_asm_positions(text):
            out.append((key, func, text.count("\n", 0, pos) + 1))
    return out


def matched_units() -> set[tuple[str, str]]:
    """(module, stem) pairs the project database calls matched; empty if there is no database."""
    import sqlite3
    db = ROOT / "scratch" / "data" / "project.db"
    if not db.is_file():
        return set()
    try:
        conn = sqlite3.connect(db)
        try:
            return {(m, n) for m, n in conn.execute(
                "SELECT module, name FROM unit WHERE status='matched'")}
        finally:
            conn.close()
    except Exception:
        return set()


def scan_with_paths() -> list[tuple[Path, str, str, int]]:
    """(path, unit key, block name, line) for every asm block in the tree."""
    out: list[tuple[Path, str, str, int]] = []
    for path in sorted(list(SRC.rglob("*.c")) + list(SRC.rglob("*.cp")) + list(SRC.rglob("*.cpp"))):
        rel = path.relative_to(SRC).parts
        if any(part in ("include", "__pycache__") for part in rel):
            continue
        module = ""
        if len(rel) > 1 and (ROOT / "config" / "GF7E01" / rel[0] / "splits.txt").is_file():
            module = rel[0]
        text = path.read_text(errors="replace")
        key = f"{module}:{path.stem}" if module else path.stem
        for func, pos in find_asm_positions(text):
            out.append((path, key, func, text.count("\n", 0, pos) + 1))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--strict", action="store_true")
    args = ap.parse_args(argv)
    rows = scan_with_paths()
    by_path: dict[Path, str] = {}
    for path, unit, _func, _line in rows:
        by_path[path] = unit
    import asm_provenance as A  # noqa: PLC0415
    violations: list[tuple[Path, str, str]] = []
    for path, unit in by_path.items():
        gate = A.asm_gate(unit, path)
        for b in gate["blocks"]:
            if not b["proven"]:
                violations.append((path, unit, b["name"]))
    print(f"{len(rows)} asm block(s) in {len(by_path)} unit(s); "
          f"{len(violations)} without provenance")
    for path, unit, name in violations:
        print(f"  VIOLATION {path.relative_to(ROOT)} {unit} {name}")
    # The ratchet is gone on purpose: it let a matched unit keep an unproven transcription
    # forever, which is exactly the body class this gate exists to stop. Provenance is now
    # per block, so there is no pre-existing block that needs an exemption - every installed
    # block is proven (asm_provenance: 90/90 allow-listed units, 101 in-tree files).
    return 1 if violations else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
