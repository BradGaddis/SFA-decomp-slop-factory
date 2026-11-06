#!/usr/bin/env python3
"""`--flags -O4,p` must parse. The flagset always starts with `-`, so argparse read it as an
option and every tool that takes a recipe died on the obvious spelling.

Measured: `w_dissolve` journaled `unit-sections-flags` - `--flags "-O4,p"` fails argparse and
the caller must write `--flags=-O4,p`. A wave that does not know that story concludes the tool
rejected the recipe, which is a wrong diagnosis of a spelling problem. The normaliser absorbs
it for `unit_sections`, `insn_diff` and anything else that declares a flagset option.
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import args as A  # noqa: E402


def check_separate_flag_value_is_joined():
    assert A.join_option_values(["--flags", "-O4,p", "--seq"], A.FLAG_OPTIONS) == \
        ["--flags=-O4,p", "--seq"]


def check_already_joined_is_untouched():
    assert A.join_option_values(["--flags=-O4,p"], A.FLAG_OPTIONS) == ["--flags=-O4,p"]


def check_positional_that_starts_with_dash_is_not_absorbed():
    # Only the named option consumes the next token; a stray `-x` stays where it is so
    # argparse still rejects it instead of it silently becoming a flag value.
    assert A.join_option_values(["-x", "--seq"], A.FLAG_OPTIONS) == ["-x", "--seq"]


def check_argparse_accepts_the_obvious_spelling():
    ap = argparse.ArgumentParser()
    ap.add_argument("--flags", default="")
    ap.add_argument("--seq", action="store_true")
    a = ap.parse_args(A.join_option_values(["--flags", "-O4,p"], A.FLAG_OPTIONS))
    assert a.flags == "-O4,p", a.flags
    assert a.seq is False


def check_multi_token_flagset_survives():
    ap = argparse.ArgumentParser()
    ap.add_argument("--flags", nargs="*")
    a = ap.parse_args(A.join_option_values(["--flags", "-O4,p"], A.FLAG_OPTIONS))
    assert a.flags == ["-O4,p"], a.flags
