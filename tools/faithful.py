#!/usr/bin/env python3
"""Enforce the source-fidelity rule: asm blocks only where the original was asm.

A decompilation reconstructs source. Transcribing a retail `.fn` block into an
`asm void f(void){ nofralloc ... }` wrapper reproduces the bytes but is not a
reconstruction, so it is only legitimate for functions whose shipped source
really was assembly (MetroTRK entry stubs, paired-single DSP kernels, the
stack-switch idiom, C++ adjustor thunks, and the hand-written SDK asm helpers).

The allow-list lives in config/GF7E01/asm_allowed.json:
    { "UnitName": ["fn_name", ...], "AnotherUnit": ["*"] }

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
ASM_DEF = re.compile(r"^\s*(?:static\s+|extern\s+)?asm\s+(?:static\s+|extern\s+)?void\s+(\w+)\s*\(", re.M)
# An `__asm { ... }` / `asm { ... }` statement block is the same evasion with a different
# spelling. It is NOT anchored at `^`: MWCC accepts `void f(void) { __asm { nop } }` with the
# block mid-line, and the anchor made that spelling invisible to every scanner.
ASM_BLOCK = re.compile(r"(?<![A-Za-z0-9_])(?:__asm|asm)\s*\{")


def _in_comment(text: str, pos: int) -> bool:
    line_start = text.rfind("\n", 0, pos) + 1
    return re.match(r"\s*(?://|/\*|\*)", text[line_start:pos]) is not None


def find_asm_positions(text: str) -> list[tuple[str, int]]:
    """(name, offset) for every asm block, so a report can name the line."""
    found = [(m.group(1), m.start()) for m in ASM_DEF.finditer(text)
             if not _in_comment(text, m.start())]
    found += [("<asm{} block>", m.start()) for m in ASM_BLOCK.finditer(text)
              if not _in_comment(text, m.start())]
    return sorted(found, key=lambda x: x[1])


def find_asm(text: str) -> list[str]:
    """Every asm block in a source, one spelling for every reader.

    Named definitions are reported by name; a brace block by `<asm{} block>`. The installer
    (`reject_asm`), the measurement (`unit_sections.asm_blocks`) and this gate all call this,
    so a block cannot be visible to one and invisible to another.
    """
    return [name for name, _pos in find_asm_positions(text)]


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


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--strict", action="store_true")
    args = ap.parse_args(argv)
    allowed = allow_list()
    blocks = scan()
    violations = []
    for unit, func, line in blocks:
        names = allowed.get(unit, []) or allowed.get(unit.split(":")[-1], [])
        if "*" in names or func in names:
            continue
        violations.append((unit, func, line))
    # Ratchet: a violation in a unit the database reports as matched is pre-existing accepted
    # work (19 `asm{}` paired-single SDK kernels and 55 REL blocks were never scanned before),
    # so the gate reports it but does not fail on it. A violation in an UNMATCHED unit is new
    # and is exactly what this check exists to stop.
    matched = matched_units()
    def is_new(unit: str) -> bool:
        module, _, stem = unit.partition(":")
        if not stem:
            module, stem = "main", unit
        return (module, stem) not in matched and ("main", stem) not in matched
    fresh = [v for v in violations if is_new(v[0])]
    print(f"{len(blocks)} asm block(s) in {len({u for u, _, _ in blocks})} unit(s); "
          f"{len(violations)} not allow-listed, {len(fresh)} in unmatched units")
    for unit, func, line in fresh:
        print(f"  VIOLATION {unit}.c:{line} {func}")
    if len(violations) != len(fresh):
        print(f"  ({len(violations) - len(fresh)} pre-existing blocks in matched units are reported, "
              f"not failed; triage them into config/GF7E01/asm_allowed.json)")
    # This returned None, so `sys.exit(main(...))` exited 0 and `--strict` could not fail. The
    # installer runs it as its faithfulness gate with check=True against that exit status, so the
    # gate was decorative: a violation in an unmatched unit printed a line and the install went
    # ahead. Only `fresh` (unmatched-unit) violations fail; pre-existing matched blocks are the
    # documented ratchet and stay a report.
    return 1 if fresh else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
