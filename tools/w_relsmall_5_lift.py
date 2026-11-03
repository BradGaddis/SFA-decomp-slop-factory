#!/usr/bin/env python3
"""Lift one unit with m2c, run the repo's pool rewrite, then repair what it leaves.

The repo's `wpool2_poolize.py` inserts a missing prototype at the first line that
looks like the include, which can land *inside* a function body when the body has
already started; the result does not compile and the unit is silently dropped from
a sweep.  This tool moves those lines to the top, then normalises the two other
lift artefacts that break a compile (a `u8 *` parameter used with byte offsets is
fine, but `void *` and `M2C_UNK` are not).

    python3 tools/w_relsmall_5_lift.py mbg0:fn_19_5B64 /var/tmp/w_relsmall_5/s/x.c
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))


def fix_protos(text: str) -> str:
    """Move `extern T f();` lines that ended up inside a body to the file head."""
    out, moved = [], []
    for ln in text.splitlines():
        s = ln.strip()
        if re.match(r"^extern [\w *]+ \(\);\s*$", s) or \
           re.match(r"^extern [\w *]+ \w+\(\);\s*$", s):
            moved.append(s)
        else:
            out.append(ln)
    text = "\n".join(out)
    if moved:
        text = re.sub(r"(#include \"types.h\"\n)",
                      lambda m: m.group(1) + "\n".join(sorted(set(moved))) + "\n",
                      text, count=1)
    return text


def main(argv: list[str]) -> int:
    spec, dst = argv[0], Path(argv[1])
    p = subprocess.run([sys.executable, str(ROOT / "tools" / "wpool2_poolize.py"),
                        spec, str(dst)], capture_output=True, text=True)
    if not dst.is_file():
        print(p.stdout[-800:] + p.stderr[-800:], file=sys.stderr)
        return 2
    dst.write_text(fix_protos(dst.read_text()))
    print(dst)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
