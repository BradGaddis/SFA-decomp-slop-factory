#!/usr/bin/env python3
"""Compile a candidate and print a FULL aligned instruction listing against retail.

`unit_diff` answers "where do the first N words differ"; a body that is one statement
wrong in the middle shifts every following word, so the first difference is never the
cause.  This prints the two streams side by side, index-aligned, so the missing or extra
statement is visible and the diff is read once instead of word by word.

    python3 tools/poolgrind_probe.py <module>:<unit> <candidate.c> [--compiler GC/1.3]
    python3 tools/poolgrind_probe.py m8:fn_11_D080 cand.c --only-diff

Read-only against the project: the object is written under build/scratch/poolgrind/.
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

WORK = ROOT / "build" / "scratch" / "poolgrind"


def disasm(obj: Path) -> list[str]:
    p = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)])
    out = []
    for line in p.stdout.splitlines():
        m = re.match(r"\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} )+\s*(.*)$", line)
        if m:
            out.append(m.group(1).strip())
    return out


def norm(s: str) -> str:
    return re.sub(r"\s+", " ", s).strip()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="")
    ap.add_argument("--only-diff", action="store_true")
    ap.add_argument("--ctx", type=int, default=0, help="lines of context when --only-diff")
    a = ap.parse_args(argv)

    module, _, unit = a.unit.partition(":")
    if not unit:
        module, unit = "main", module
    paths = M.unit_paths(module, unit)
    WORK.mkdir(parents=True, exist_ok=True)
    obj = WORK / f"{module}__{unit}.{a.compiler.replace('/', '_')}.o"
    extra = a.flags.split() if a.flags else []
    ok, log = M.build(Path(a.src), obj, a.compiler, M.with_module_flags(module, extra))
    if not ok:
        print("COMPILE FAILED\n" + log, file=sys.stderr)
        return 2
    r = disasm(paths["retail"])
    c = disasm(obj)
    print(f"# retail {len(r)} words, candidate {len(c)} words  ({a.unit})")
    same = 0
    rows = []
    for i in range(max(len(r), len(c))):
        rw = norm(r[i]) if i < len(r) else "<end>"
        cw = norm(c[i]) if i < len(c) else "<end>"
        eq = rw == cw
        same += eq
        rows.append((i, rw, cw, eq))
    print(f"# positional equal {same}/{max(len(r), len(c))} = "
          f"{100.0 * same / max(1, max(len(r), len(c))):.2f}%")
    shown = -10**9
    for i, rw, cw, eq in rows:
        if eq and a.only_diff:
            continue
        if not eq and a.only_diff and i - shown > a.ctx and shown > -10**9:
            print("        ...")
        print(f"{i:4d} {'  ' if eq else '!!'} R {rw:44s} | C {cw}")
        if not eq:
            shown = i
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
