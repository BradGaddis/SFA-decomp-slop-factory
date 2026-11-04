#!/usr/bin/env python3
"""Print a candidate's and retail's instruction streams side by side, aligned.

The positional word diff is the scoring rule but useless for repair: one inserted instruction
makes every later word differ. This prints the full streams so an insert/delete/substitute is
visible at a glance.

    python3 tools/w_part4_show.py main:fn_801E5F60 /var/tmp/w_part4/cands/fn_801E5F60.c
"""
from __future__ import annotations

import argparse
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_part4/tmp")

import match as M  # noqa: E402
import insn_diff  # noqa: E402


def dis(obj: Path) -> list[str]:
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                 str(obj)]).stdout
    ins = []
    for line in out.splitlines():
        parts = line.split("\t")
        if len(parts) >= 2 and ":" in parts[0]:
            ins.append(parts[-1].strip())
    return ins


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--sets", default="-O4,p")
    a = ap.parse_args(argv)
    module, name = (a.unit.split(":", 1) if ":" in a.unit else ("main", a.unit))
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(tempfile.mkdtemp(prefix="p4sh-", dir="/var/tmp/w_part4")) / f"{name}.o"
    flags = [t for t in a.sets.replace(",", " ").split() if t]
    # keep -O4,p intact
    flags = []
    for chunk in a.sets.split(";"):
        pass
    flags = M.with_module_flags(module, [a.sets])
    ok, log, used = M.build_like_install(Path(a.source), obj, a.compiler, flags, retail)
    if not ok:
        print("build failed:\n" + log[-1500:])
        return 1
    s = M.score(module, name, obj)
    print(f"pct={s['pct']:.2f} ok={s['ok']} reloc={s.get('reloc_equal')} "
          f"flags={used}")
    print(insn_diff.align(obj, retail, 3))
    d = insn_diff.diff(obj, retail, 40)
    print(f"size {d['candidate_bytes']}/{d['retail_bytes']} ndiff={d['difference_count']}")
    if d["relocation_deltas"]:
        print("reloc:", *d["relocation_deltas"][:8], sep="\n  ")
    c = dis(obj)
    print("\n--- candidate")
    for i, x in enumerate(c):
        print(f"{i * 4:04X}  {x}")
    print("--- retail")
    for i, x in enumerate(dis(retail)):
        print(f"{i * 4:04X}  {x}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
