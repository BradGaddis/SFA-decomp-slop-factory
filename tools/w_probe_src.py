#!/usr/bin/env python3
"""w_probe: compile a directory of source variants and print the instruction that matters.

The source axis is searched the same way the pragma axis is: one directory of 20-line
probes, one compile each (0.04 s), and a regex that names the word under study. That is
how a 200-form source sweep costs eight seconds instead of a wave.

    python3 tools/w_probe_src.py DIR --grep "stw r., 8\\(r1\\)" --compilers GC/1.3
"""
from __future__ import annotations

import argparse
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as ID  # noqa: E402

WORK = Path("/var/tmp/w_probe")


def flags_from(s: str) -> list[str]:
    out: list[str] = []
    for chunk in re.split(r",(?=-)", s):
        out += chunk.split()
    return out


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("dir")
    ap.add_argument("--grep", default="")
    ap.add_argument("--compilers", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--pattern", default="*.c")
    ap.add_argument("--full", action="store_true")
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    flags = flags_from(a.flags)
    rx = re.compile(a.grep) if a.grep else None
    rows = []
    for src in sorted(Path(a.dir).glob(a.pattern)):
        for comp in a.compilers.split(","):
            tag = re.sub(r"[^A-Za-z0-9_.+-]", "_", f"{src.stem}__{comp.replace('/','_')}")
            obj = WORK / "srcobj" / f"{tag}.o"
            obj.parent.mkdir(parents=True, exist_ok=True)
            ok, log = M.build(src, obj, comp, flags)
            if not ok:
                rows.append((src.name, comp, f"FAIL {log.strip().splitlines()[-1][:100] if log.strip() else ''}"))
                continue
            ins = ID.instructions(obj)
            if a.full:
                body = " | ".join(f"{i}:{s}" for i, s in enumerate(ins))
            elif rx is not None:
                body = "; ".join(f"{i}:{s}" for i, s in enumerate(ins) if rx.search(s))
            else:
                body = f"{len(ins)} words"
            rows.append((src.name, comp, body))
    for name, comp, body in rows:
        print(f"{name:44s} {comp:11s} {body}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
