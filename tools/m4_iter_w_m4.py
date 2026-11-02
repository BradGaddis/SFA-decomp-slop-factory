#!/usr/bin/env python3
"""Full word-by-word diff of one candidate source against one retail unit.

`unit_diff` (the MCP tool) reports only the differing words, which is enough when a
candidate is nearly exact and useless when it is 30 words short: the missing words are
exactly the ones the diff cannot show.  This prints BOTH full instruction streams side by
side with a marker on every differing slot, so a length delta becomes readable, and it
compiles through `tools.match.build` with the unit's registered compiler/flags so the
result is the same object the installer will see.

    python3 tools/m4_iter_w_m4.py m4:fn_8_3E4 /var/tmp/w_m4/src/fn_8_3E4.cp
    python3 tools/m4_iter_w_m4.py m4:fn_8_3E4 /var/tmp/w_m4/src/fn_8_3E4.cp --flags -O4,p --compiler GC/1.3
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

OBJDUMP = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"


def words(obj: Path) -> list[str]:
    out = subprocess.run([str(OBJDUMP), "-d", "-r", str(obj)],
                         capture_output=True, text=True).stdout
    ins = []
    for line in out.splitlines():
        m = re.match(r"\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s*(.*)$", line)
        if m:
            ins.append(m.group(1).strip())
            continue
        if re.match(r"\s+[0-9a-f]+:", line) and "R_PPC" in line:
            ins.append("    " + line.split("\t")[-1].strip())
    return ins


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", nargs="*")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)

    module, _, stem = a.unit.partition(":")
    paths = M.unit_paths(module or "main", stem)
    retail = paths["retail"]
    conf = ROOT / "config" / "GF7E01"
    mw = json.loads((conf / "unit_mw.json").read_text())
    fl = json.loads((conf / "unit_flags.json").read_text())
    keys = [f"{module}:{stem}", stem]
    compiler = a.compiler or next((mw[k] for k in keys if k in mw), "GC/1.3")
    flags = a.flags if a.flags is not None else next((fl[k] for k in keys if k in fl), ["-O4,p"])
    obj = ROOT / "build" / "scratch" / "m4iter" / f"{stem}.o"
    ok, log = M.build(Path(a.source), obj, compiler, list(flags))
    if not ok:
        print(log[-3000:])
        return 1
    r = words(retail)
    c = words(obj)
    bad = 0
    for i in range(max(len(r), len(c))):
        rl = r[i] if i < len(r) else "--"
        cl = c[i] if i < len(c) else "--"
        same = rl == cl
        if not same:
            bad += 1
        if not a.quiet or not same:
            print(f"{i*4:04x} {'  ' if same else '**'} {rl:44s} | {cl}")
    words_off = bad
    print(f"\nretail {len(r)}w  cand {len(c)}w  diff {words_off}  {compiler} {' '.join(flags)}")
    return 0 if words_off == 0 else 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
