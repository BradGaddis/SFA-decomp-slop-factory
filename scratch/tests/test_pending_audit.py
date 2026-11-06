#!/usr/bin/env python3
"""A manifest can go quiet without going away - the audit must look everywhere.

Measured: `main:gap_8012F0C4` (1,124 B) was 100.00% .text since 2026-11-03 and sat in
`build/scratch/queue/partial/` for two days. Every answer to "are there pending installs?"
read `pending/` only and said no. It installed once the two object-level repairs were
applied: two function symbols the retail object defines and the source never named, and one
constant-pool symbol spelled `lbl_...` where the split says `@NN_...`.

The audit classifies every unit any manifest still names, so "open" cannot hide behind the
directory a drain happens not to read.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import pending_audit  # noqa: E402


def _found(items: dict) -> dict:
    out = {}
    for (module, name), entries in items.items():
        out[(module, name)] = [
            {"where": where, "manifest": f"{where}.json", "mtime": mtime,
             "src": f"src/{name}.c", "compiler": "GC/1.3", "flags": [], "post": False}
            for where, mtime in entries
        ]
    return out


def check_an_open_unit_in_partial_is_reported():
    found = _found({("main", "gap"): [("partial", 1.0), ("pending", 2.0)]})
    out = pending_audit.audit(status={("main", "gap"): "asm"}, found=found)
    assert [r["unit"] for r in out["open"]] == ["main:gap"], out
    assert out["open"][0]["appears_in"] == ["partial", "pending"], out["open"][0]


def check_the_newest_manifest_wins():
    found = _found({("main", "x"): [("partial", 1.0), ("pending", 9.0)]})
    out = pending_audit.audit(status={("main", "x"): "asm"}, found=found)
    assert out["open"][0]["newest_manifest"] == "pending/pending.json", out["open"][0]


def check_matched_units_are_not_reported_open():
    found = _found({("main", "done"): [("installed", 1.0)]})
    out = pending_audit.audit(status={("main", "done"): "matched"}, found=found)
    assert out["open"] == [] and out["matched"] == 1, out


def check_a_unit_the_split_dropped_is_a_dead_name_not_open():
    found = _found({("main", "fn_80159928"): [("partial", 1.0)]})
    out = pending_audit.audit(status={}, found=found)
    assert out["open"] == [] and out["dead_names"] == 1, out


def check_manifest_unit_spellings_agree():
    # A manifest may key the unit bare, qualified, or with a separate module field.
    assert pending_audit.unit_key({"unit": "main:fn_1"}) == ("main", "fn_1")
    assert pending_audit.unit_key({"unit": "fn_1", "module": "m4"}) == ("m4", "fn_1")
    assert pending_audit.unit_key({"unit": "m4:fn_1", "module": "main"}) == ("m4", "fn_1")
