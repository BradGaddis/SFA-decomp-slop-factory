#!/usr/bin/env python3
"""`--flags` spelling is one token list however the caller writes it.

Journal defect (`w_tufix_toolwall` 4): `--flags="-O4,p -Cpp_exceptions on"` was reported
to reach mwcc as `-O` plus `"4,p ..."` and die on an `-O` usage error. The documented
comma form, the whitespace form and the mixed form must all produce the same argv, and no
token may be a bare `-O`: a compiler option split from its value is a wrong measurement,
not a wrong body.
"""
from __future__ import annotations

import unit_sections

WANT = ["-O4,p", "-Cpp_exceptions", "on"]


def check_space_form():
    assert unit_sections.parse_flags("-O4,p -Cpp_exceptions on") == WANT


def check_comma_form():
    assert unit_sections.parse_flags("-O4,p,-Cpp_exceptions,on") == WANT


def check_no_bare_optimisation_flag():
    for form in ("-O4,p", "-O4,p -Cpp_exceptions on", "-O4,p,-Cpp_exceptions,on",
                 "-O4,s", "-O3,p"):
        got = unit_sections.parse_flags(form)
        assert got and got[0].startswith("-O"), got
        assert all(tok != "-O" for tok in got), f"{form!r} split into {got}"


def check_sdata_value_group_survives():
    got = unit_sections.parse_flags("-O4,p -sdata 0 -sdata2 0")
    assert got == ["-O4,p", "-sdata", "0", "-sdata2", "0"], got


def check_empty():
    assert unit_sections.parse_flags("") is None
