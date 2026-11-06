#!/usr/bin/env python3
"""A short body must not score 100%.

Measured: the denominator was `min(len(candidate), len(retail))`, so a one-instruction `blr`
stub (4 bytes) scored **100.00%** against a 164-byte, 41-instruction function - the single
shared word matched and the 40 words it never emitted were outside the comparison. That
percentage then topped every best-body ranking in the project for short units, which is how
waves kept picking up stubs as their starting body.

The denominator is now the longer side, and a word with no counterpart counts as differing.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import insn_diff  # noqa: E402


def _patched(cand: bytes, retail: bytes):
    insn_diff._text = lambda p: cand if str(p).endswith("c.o") else retail
    insn_diff.instructions = lambda p: ["i"] * (len(cand) // 4 if str(p).endswith("c.o")
                                               else len(retail) // 4)
    insn_diff.M.relocations = lambda p: {}
    insn_diff.M.section_map = lambda p: {}


def check_a_one_word_stub_against_a_large_function_is_not_100():
    _patched(b"\x4e\x80\x00\x20", b"\x60\x00\x00\x00" * 41)
    out = insn_diff.diff(Path("c.o"), Path("r.o"))
    assert out["text_pct"] < 5.0, out["text_pct"]
    assert out["size_match"] is False
    assert out["installable"] is False


def check_an_identical_body_is_100():
    code = b"\x60\x00\x00\x00" * 10
    _patched(code, code)
    out = insn_diff.diff(Path("c.o"), Path("r.o"))
    assert out["text_pct"] == 100.0, out
    assert out["installable"] is True, out


def check_a_truncated_body_cannot_be_installable():
    retail = b"\x60\x00\x00\x00" * 10
    _patched(retail[:16], retail)
    out = insn_diff.diff(Path("c.o"), Path("r.o"))
    assert out["size_match"] is False
    assert out["installable"] is False
    assert out["text_pct"] <= 40.0, out["text_pct"]
