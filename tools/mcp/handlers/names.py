#!/usr/bin/env python3
"""MCP surface for recovered names: what a unit is called, and what the run found.

The store is `symbol_name` (address-level evidence) and `class_evidence` (per-unit
class context), populated by `tools/recover_names.py`.  These wrappers let an agent
ask "what do we know this unit is called" without touching the map or the binaries.
"""
from __future__ import annotations

import recover_names as RN


def unit_names(unit: str) -> dict:
    """Every recovered name for one unit: its address-level symbol if the map names it
    uniquely, and the classes its object references (with the named methods)."""
    return RN.unit_evidence(unit)


def name_report() -> dict:
    """How much of the tree is named, by channel (map / reloc / strings), and the
    classes with the most unit coverage."""
    return RN.report()


def names_recover() -> dict:
    """Re-derive the name store from the project's artifacts and write it to the
    database.  Idempotent; run it after importing a map or after new retail objects
    appear.  It never edits the tree."""
    return RN.populate_all()
