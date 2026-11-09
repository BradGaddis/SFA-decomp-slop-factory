#!/usr/bin/env python3
"""MCP surface for C++ generation: the parity half of the candidate factory.

`cpp_gen` is the generator; these wrappers exist so an agent calls a tool, not a
module path.  Every result is a decision: the profile says whether the unit needs
C++ at all, the matrix returns ranked bodies, the batch reports what improved.
"""
from __future__ import annotations

import cpp_gen as CG


def cpp_profile(unit: str) -> dict:
    """Does this unit need C++, and which form: vtable calls (with their slot offsets),
    `this`-relative fields, exception tables, mangled references, ctor/dtor markers.
    `two_load` is the one that matters - a single load is a function-pointer member that
    C already expresses exactly."""
    return CG.profile(unit)


def cpp_matrix(unit: str, modes: list[str] | None = None, wave: str = "cpp",
               compiler: str | None = None, flags: list[str] | None = None,
               repair: bool = True) -> dict:
    """Generate, compile-repair, measure and rank the C++ bodies for one unit:
    extern_c (baseline), virtual (vtable calls as obj->vK), virtual_layout (+ a data
    struct for the fields).  Ranked by the progress tuple, never by positional pct."""
    return CG.matrix(unit, modes=list(modes or []) or None, wave=wave,
                     compiler=compiler, flags=list(flags or []) or None,
                     repair=bool(repair))


def cpp_matrix_batch(wave: str, limit: int = 20, modes: list[str] | None = None) -> dict:
    """Run the C++ matrix over the open units that dispatch through a real vtable,
    closest-first, and report which ones the C++ body improves on the candidate wave's
    tuple.  Profiling is cheap, so it scans every open unit and tries only the
    two-load dispatch units."""
    return CG.batch(wave, limit=int(limit), modes=list(modes or []) or None)
