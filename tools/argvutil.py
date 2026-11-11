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


#: mwcc flags whose VALUE does not start with a dash (`-sdata 0`), so a bare token after them
#: belongs to the flag set rather than to the positional arguments.
_VALUE_FLAGS = ("-sdata", "-sdata2", "-opt", "-func_align", "-align", "-fp_contract",
                "-use_lmw_stmw", "-Cpp_exceptions", "-lang", "-enum")


def join_dash_values(argv: list[str], ap: argparse.ArgumentParser,
                     names: tuple[str, ...] = DEFAULT_NAMES) -> list[str]:
    """`--flags`, `-O4,p`, `-sdata 0`, ... -> ONE `--flags=...` value.

    Only the FIRST token was joined, so `--flags -O4,p -sdata 0 -sdata2 0` left the rest as
    stray positionals and argparse rejected the call - eleven of one lane's fifteen sweep
    invocations died that way (lane213 #646). The whole run is now consumed up to the next
    KNOWN option, including the bare value after a value-taking compiler flag.
    """
    known = {opt for action in ap._actions for opt in action.option_strings}
    out: list[str] = []
    i = 0
    while i < len(argv):
        tok = argv[i]
        if tok in names and i + 1 < len(argv):
            vals: list[str] = []
            j = i + 1
            while j < len(argv):
                nxt = argv[j]
                if nxt in known:
                    break
                if nxt.startswith("-"):
                    vals.append(nxt)
                    j += 1
                    continue
                if vals and vals[-1] in _VALUE_FLAGS:
                    vals.append(nxt)
                    j += 1
                    continue
                break
            if vals:
                out.append(f"{tok}={' '.join(vals)}")
                i = j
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
