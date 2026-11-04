#!/usr/bin/env python3
"""Superseded: delegate to tools/w_autolink_extab.py.

The original implementation here built an `ld -r` stub with global labels and section
alignment 1. Both are wrong for retail's pair: retail's extab symbols are local-hidden and
the sections are 4-byte aligned, so `ld -r` resolved the `extabindex -> @etb` relocation
away and mwldeppc then dropped the pair. A candidate that matched retail section-for-section
still shifted the image (measured on main:tu_c16: 2,933 symbols moved).

`tools/w_autolink_extab.py` emits the labels `.local`, takes the section alignment from
retail, and patches binding, visibility, type and size before verifying. This file remains
only so an old `unit_post.json` entry cannot resurrect the broken stub: it forwards its
arguments verbatim and exits with the delegate's status.

    python3 tools/w_near90_extab.py <candidate.o> [<retail.o>]
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import w_autolink_extab as _impl  # noqa: E402


def main(argv: list[str]) -> int:
    print("w_near90_extab: superseded, delegating to w_autolink_extab.py", file=sys.stderr)
    return _impl.main(argv)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
