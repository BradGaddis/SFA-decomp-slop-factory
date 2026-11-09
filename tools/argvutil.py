#!/usr/bin/env python3
"""Argparse shim for option values that begin with a dash.

THE BLOCKER
-----------
`python3 tools/w_gekko_probe.py --flags -O4,p` dies with

    argument --flags: expected one argument

because argparse reads any leading '-' as the start of another option. The compiler flag
set this project uses almost always starts with a dash (`-O4,p`, `-opt nocse`,
`-sdata 0`), so the natural way to spell the call is the one that fails, and every tool
that takes `--flags` had the same trap. A lane lost a round trip to it (lane24).

WAIT, WHY NOT nargs?
--------------------
`nargs="?"` does not help: argparse still refuses a value that looks like an option.
`--flags=-O4,p` works, but requiring it is a trap for every caller and every doc example.

WHAT THIS DOES
--------------
`parse(ap, argv)` rewrites `--flags -O4,p` to `--flags=-O4,p` (for each configured option)
BEFORE argparse sees it, but only when the next token is not one of the parser's own option
strings. That last condition keeps `--flags --out x` (a genuinely missing value) an error
rather than silently consuming `--out`.

USAGE
    from argvutil import parse
    a = parse(ap, argv)                      # --flags/--compiler/--post by default
    a = parse(ap, argv, names=("--flags",))
"""
from __future__ import annotations

import argparse

DEFAULT_NAMES = ("--flags", "--compiler", "--post", "--post-after")


def join_dash_values(argv: list[str], ap: argparse.ArgumentParser,
                     names: tuple[str, ...] = DEFAULT_NAMES) -> list[str]:
    """`--flags`, `-O4,p` -> `--flags=-O4,p` (only when the value is not an option)."""
    known = {opt for action in ap._actions for opt in action.option_strings}
    out: list[str] = []
    i = 0
    while i < len(argv):
        tok = argv[i]
        if tok in names and i + 1 < len(argv):
            nxt = argv[i + 1]
            if nxt.startswith("-") and nxt not in known:
                out.append(f"{tok}={nxt}")
                i += 2
                continue
        out.append(tok)
        i += 1
    return out


def parse(ap: argparse.ArgumentParser, argv: list[str] | None = None,
          names: tuple[str, ...] = DEFAULT_NAMES):
    """parse_args with the dash-value rewrite applied when it changes anything."""
    if argv is None:
        import sys  # noqa: PLC0415

        argv = sys.argv[1:]
    return ap.parse_args(join_dash_values(list(argv), ap, names))
