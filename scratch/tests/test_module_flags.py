#!/usr/bin/env python3
"""The module's build flags are independent facts and must not cancel each other.

Measured: `with_module_flags` returned the caller's flags verbatim as soon as any of them
started with `-sdata`. `seq_probe`'s default flags are `-O4,p -sdata 0 -sdata2 0`, so every
mbg0/mbg1/mbg2 body measured through it was compiled with `stmw` enabled - while the shipped
mbg objects use `bl _savegpr_N` and none use `stmw`. One lane briefly reported `3890`
improving from 95.98 to 96.15 on that phantom; under the real recipe it was unchanged.

A REL needs `-sdata 0 -sdata2 0`; an mbg module additionally needs `-use_lmw_stmw off`. Stating
one must not suppress the other, and neither may be duplicated when the caller states it.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402


def check_an_mbg_module_keeps_stmw_off_when_the_caller_states_sdata():
    flags = M.with_module_flags("mbg0", ["-O4,p", "-sdata", "0", "-sdata2", "0"])
    assert "-use_lmw_stmw" in flags and flags[flags.index("-use_lmw_stmw") + 1] == "off", flags
    # ...and does not duplicate the model the caller already stated
    assert flags.count("-sdata") == 1 and flags.count("-sdata2") == 1, flags


def check_a_rel_module_still_gets_the_memory_model():
    flags = M.with_module_flags("m4", ["-O4,p"])
    assert "-sdata" in flags and "-sdata2" in flags, flags


def check_main_gets_neither():
    flags = M.with_module_flags("main", ["-O4,p"])
    assert "-sdata" not in flags and "-use_lmw_stmw" not in flags, flags


def check_a_caller_chosen_stmw_flag_is_not_duplicated():
    flags = M.with_module_flags("mbg1", ["-O4,p", "-use_lmw_stmw", "on"])
    assert flags.count("-use_lmw_stmw") == 1, flags


def check_the_result_matches_default_flags_when_the_caller_states_nothing():
    for module in ("main", "m4", "mbg0", "mbg2"):
        assert M.with_module_flags(module, []) == M.default_flags(module), module
