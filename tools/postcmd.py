#!/usr/bin/env python3
"""Turn a registered post command from ninja source into something `sh -c` can run.

`config/GF7E01/unit_post.json` is embedded verbatim in build.ninja, so it is written in
ninja's dialect: `$$` is one literal dollar (Metrowerks names statics `recalibrated$402`,
`_half$localstatic0$sqrtf__Ff`) and `$python` is a ninja variable pointing at the
interpreter. A measurement that compiles to a scratch object and runs the chain through
`sh` alone does neither expansion, so it passes `recalibrated$$402` to the tool - and sh
turns `$$` into the shell's own PID. The step then reports "some present, some missing"
(rc=2) or, worse, silently retargets nothing while the score is computed on an object the
chain never finished.

One reader, one rule: every non-ninja consumer of unit_post.json calls `for_sh`.
"""
from __future__ import annotations

import sys


def for_sh(cmd: str) -> str:
    """Undo ninja's two expansions, in the order that keeps `$python` intact."""
    return cmd.replace("$python", sys.executable).replace("$$", "$")


def to_ninja(cmd: str) -> str:
    """Escape a command for build.ninja: `$` -> `$$`, leaving `$python` a variable.

    configure.py does this for the file it reads; this exists so a tool that *writes* a
    post entry (a manifest, a repair) can produce the same spelling and be sure the
    build and the measurement agree.
    """
    out = []
    for token in cmd.split(" "):
        if "$" in token and not token.startswith("$python"):
            token = token.replace("$", "$$")
            if "'" not in token:
                token = "'" + token + "'"
        out.append(token)
    return " ".join(out)


if __name__ == "__main__":
    print(for_sh(sys.stdin.read().strip()))
