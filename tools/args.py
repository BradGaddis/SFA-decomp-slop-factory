#!/usr/bin/env python3
"""argv helpers for the tools' command lines.

The defect this exists for: every tool that takes a compiler flagset declares it as
`--flags`, and every flagset in this project begins with `-` (`--flags -O4,p`). argparse
parses `-O4,p` as an option, so the call dies with "expected one argument" - and the error
reads like the tool rejecting the recipe rather than the shell-level spelling. Waves worked
around it with `--flags=-O4,p` and then journaled the working form as a separate rule
(`w_dissolve` wrote it down as `unit-sections-flags`), which is exactly the kind of
spelling-dependent trap a tool should absorb.

    python3 tools/unit_sections.py main:fn_X src.c --flags -O4,p     # must work
    python3 tools/unit_sections.py main:fn_X src.c --flags=-O4,p    # must also work
"""
from __future__ import annotations


def join_option_values(argv: list[str], options: set[str] | frozenset[str]) -> list[str]:
    """Rewrite `--opt VALUE` to `--opt=VALUE` for the named options.

    Only the named options are touched, so a positional argument that happens to start
    with `-` is left for argparse to reject rather than silently absorbed.
    """
    out: list[str] = []
    i = 0
    while i < len(argv):
        arg = argv[i]
        if arg in options and i + 1 < len(argv):
            out.append(f"{arg}={argv[i + 1]}")
            i += 2
            continue
        out.append(arg)
        i += 1
    return out


#: Every tool option whose value is a flagset (and therefore starts with `-`).
FLAG_OPTIONS = frozenset({"--flags", "--cflags", "--mw-flags"})
