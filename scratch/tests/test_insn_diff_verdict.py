#!/usr/bin/env python3
"""A 100 % from `insn_diff.py` must mean the installer would accept the unit.

Journal defects (`w_tufix_toolwall` 3): run without `--compiler/--flags`, `insn_diff`
compiled with its own flags and compared `.text` only. It reported `100.00%` and
`relocations_equal=true` nowhere, while `unit_sections.py` on the same source reported
86.96 % and different relocations. The 100 % was text words, not installability.
"""
from __future__ import annotations

import tempfile
from pathlib import Path

import insn_diff
import match as M


def _build(text: str, name: str) -> Path:
    d = Path(tempfile.mkdtemp(prefix="ind-"))
    src = d / f"{name}.c"
    src.write_text(text)
    obj = d / f"{name}.o"
    ok, log = M.build(src, obj, "GC/1.3", ["-O4,p"])
    assert ok, f"{name} did not compile:\n{log}"
    return obj


def check_identical_text_different_reloc_is_not_a_match():
    """Same instruction bytes, different relocation target: text 100 %, not installable."""
    a = _build("extern int a;\nint f(void) { return a; }\n", "a")
    b = _build("extern int b;\nint f(void) { return b; }\n", "b")
    result = insn_diff.diff(a, b)
    assert result["difference_count"] == 0, result
    assert result["text_pct"] == 100.0, result
    assert result["relocations_equal"] is False, result
    assert result.get("installable") is False, "a reloc-only difference was called installable"


def check_main_exits_nonzero_on_reloc_difference():
    a = _build("extern int a;\nint f(void) { return a; }\n", "a3")
    b = _build("extern int b;\nint f(void) { return b; }\n", "b3")
    rc = insn_diff.main(["--candidate", str(a), "--retail", str(b)])
    assert rc != 0, "insn_diff exited 0 on a unit the installer refuses"


def check_main_accepts_a_real_match():
    a = _build("int f(void) { return 7; }\n", "same1")
    b = _build("int f(void) { return 7; }\n", "same2")
    assert insn_diff.main(["--candidate", str(a), "--retail", str(b)]) == 0


def check_source_path_uses_the_installer_recipe():
    """`--source` must measure through prepare_candidate (registered recipe + post chain)."""
    obj = _build("int f(void) { return 1; }\n", "src")
    retail = _build("int f(void) { return 1; }\n", "retail")
    import handlers.lanes as lanes
    old = lanes.prepare_candidate
    seen: list[tuple] = []

    def fake(unit, source, compiler, flags, post=""):
        seen.append((unit, compiler, flags, post))
        return {"built": True, "obj": str(obj), "score": {
            "ok": False, "pct": 100.0, "reloc_equal": False,
            "sections": {".text": "ok"}, "extra_sections": []}}

    try:
        lanes.prepare_candidate = fake
        rc = insn_diff.main(["--unit", "main:probe", "--source", str(retail),
                             "--retail", str(retail)])
    finally:
        lanes.prepare_candidate = old
    assert seen, "insn_diff --source compiled on its own recipe, not the installer's"
    assert rc != 0, "the installer's score was ignored and the text-only 100 % won"
