#!/usr/bin/env python3
"""One-command measurement loop for wave w_m8b.

Compiles a candidate exactly the way an install would (build recipe + the post chain),
compares every section against retail, and prints a *compact* word diff: only the runs
where the candidate and retail disagree, with the retail instructions inlined. A
whole-body dump is noise once a body is 90% right; the diff window is the thing that
tells you which source line is wrong.

    python3 tools/w_m8b_chk.py m8:fn_11_4028 /var/tmp/w_m8b/b/x.c
    python3 tools/w_m8b_chk.py m8:fn_11_4028 /var/tmp/w_m8b/b/x.c --compiler GC/1.0
"""
from __future__ import annotations

import argparse
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402


def disasm(obj: Path) -> list[str]:
    import subprocess
    out = subprocess.run([str(M.BIN / "powerpc-eabi-objdump"), "-d",
                          "--section=.text", str(obj)],
                         capture_output=True, text=True).stdout
    lines = []
    for ln in out.splitlines():
        ln = ln.strip()
        if ":\t" in ln:
            parts = ln.split("\t")
            if len(parts) >= 3:
                lines.append(f"{parts[1].strip():26s} {parts[2].strip()}")
    return lines


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--compiler")
    ap.add_argument("--flags")
    ap.add_argument("--window", type=int, default=3)
    ap.add_argument("--full", action="store_true")
    args = ap.parse_args(argv)
    os.environ["SFA_NO_RECORD"] = "1"
    # prepare_candidate stages each object in tempfile.mkdtemp(); leaving that on the
    # 16 GB tmpfs filled /tmp with 260k lane dirs and every later compile failed with
    # ENOSPC. Stage on the big disk instead.
    os.environ.setdefault("TMPDIR", "/var/tmp/w_m8b/tmp")
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    flags = None
    if args.flags:
        import re as _re
        flags = []
        for chunk in _re.split(r",(?=-)", args.flags):
            for token in chunk.split():
                if "," in token and not _re.fullmatch(r"-O\d+,[a-z]", token):
                    flags.extend(p for p in token.split(",") if p)
                else:
                    flags.append(token)
    out = prepare_candidate(args.unit, args.src, args.compiler, flags)
    if not out.get("built"):
        print(f"{args.unit}: DOES NOT COMPILE\n{(out.get('error') or '')[-1500:]}")
        return 1
    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = Path(out["retail"])
    cand = Path(out["obj"])
    a = M.section_bytes(retail)
    b = M.section_bytes(cand)
    diffs = [f"{k}: cand {len(b.get(k) or b'')}B retail {len(a.get(k) or b'')}B"
             for k in sorted(set(a) | set(b)) if a.get(k) != b.get(k)]
    score = out["score"]
    print(f"{args.unit} pct={score.get('pct'):.2f} reloc={score.get('reloc_equal')} "
          f"comp={out['compiler']} flags={' '.join(out['flags'])}")
    if not diffs:
        print("sections match")
        return 0
    print("sections differ: " + "; ".join(diffs))
    ta = disasm(retail)
    tb = disasm(cand)
    ra = M.section_bytes(retail).get(".text", b"")
    rb = M.section_bytes(cand).get(".text", b"")
    n = max(len(ra), len(rb)) // 4
    bad = [i for i in range(n)
           if ra[i * 4:i * 4 + 4] != rb[i * 4:i * 4 + 4]]
    print(f"{len(bad)}/{n} words differ")
    if not bad:
        return 1
    runs: list[list[int]] = []
    for i in bad:
        if runs and i - runs[-1][-1] <= args.window * 2:
            runs[-1].append(i)
        else:
            runs.append([i])
    for run in runs:
        lo = max(0, run[0] - args.window)
        hi = min(n, run[-1] + 1 + args.window)
        print(f"--- words {lo}..{hi - 1} (0x{lo * 4:x}) ---")
        for i in range(lo, hi):
            ta_i = ta[i] if i < len(ta) else ""
            tb_i = tb[i] if i < len(tb) else ""
            mark = "!!" if i in bad else "  "
            print(f"{mark} {i:4d} R {ta_i:52s} | C {tb_i}")
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
