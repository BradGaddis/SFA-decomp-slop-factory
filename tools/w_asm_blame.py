#!/usr/bin/env python3
"""Diff one C candidate against a retail unit, instruction by instruction.

`insn_diff.py` cannot take mwcc flags (they all start with `-`), and
`score_unit.py --blame` needs `--flag=-O4,p` spelling. This tool takes the recipe
verbatim after `--`, which is what a per-unit recipe from
config/GF7E01/unit_flags.json looks like, and prints the alignment plus the
register-erased shape alignment. A candidate whose shape matches but whose
registers do not is an allocation problem; one whose shape differs is still a
source problem.

    python3 tools/w_asm_blame.py --unit mb02:fn_16_1E78 --source a.c -- GC/1.3 -O4,p -sdata 0 -sdata2 0
    python3 tools/w_asm_blame.py --unit mb02:fn_16_1E78 --source a.c --sweep -- GC/1.3 -O4,p
"""
from __future__ import annotations

import argparse
import difflib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from w_auto_b_probe import _insns, _shape, measure  # noqa: E402

COMPILERS = ["GC/1.3", "GC/1.3.2", "GC/1.2.5n", "GC/2.0", "GC/2.6", "GC/3.0a3"]


def show(unit: str, src: Path, compiler: str, flags: list[str], limit: int):
    r = measure(unit, src, compiler, flags)
    print(f"{unit} {compiler} {' '.join(flags)}")
    print(f"  built={r.get('built')} pct={r.get('pct')} words_off={r.get('words_off')} "
          f"size={r.get('cand_len')}/{r.get('retail_len')} shape={r.get('shape')} "
          f"sections_ok={r.get('sections_ok')} reloc={r.get('reloc_equal')} "
          f"defined_ok={r.get('defined_ok')}")
    if not r.get("built"):
        print((r.get("error") or "")[-1500:])
        return r
    if r.get("section_diff"):
        print(f"  section_diff={r['section_diff']}")
    if r.get("reloc_delta"):
        print(f"  reloc_delta={r['reloc_delta']}")
    if r.get("defined") is not None and r.get("defined_ok") is False:
        print(f"  defined={r.get('defined')} want={r.get('want_defined')}")
    if r["pct"] < 100.0:
        module, _, stem = unit.rpartition(":")
        retail = M.unit_paths(module, stem)["retail"]
        a = _insns(retail)
        b = _insns(Path(r["obj"]))
        sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
        n = 0
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                continue
            for k in range(max(i2 - i1, j2 - j1)):
                ra = a[i1 + k] if i1 + k < i2 else "-"
                cb = b[j1 + k] if j1 + k < j2 else "-"
                print(f"  {i1 + k:4d} retail  {ra}")
                print(f"       cand    {cb}")
                n += 1
                if n >= limit:
                    return r
    return r


def sweep(unit: str, src: Path, compilers: list[str], flagsets: list[list[str]]):
    best = None
    for comp in compilers:
        for flags in flagsets:
            r = measure(unit, src, comp, flags)
            ok = r.get("pct") == 100.0 and r.get("reloc_equal") and r.get("sections_ok")
            print(f"  {comp:<10} {' '.join(flags):<40} pct={r.get('pct')!s:<20} "
                  f"off={r.get('words_off')} size={r.get('cand_len')}/{r.get('retail_len')} "
                  f"shape={r.get('shape')} {'EXACT' if ok else ''}")
            if best is None or (r.get("words_off") if r.get("built") else 10**9) < (
                    best[2].get("words_off") if best[2].get("built") else 10**9):
                best = (comp, flags, r)
    return best


def cmd_dir(unit: str, srcs: list[Path], compiler: str, flags: list[str]):
    rows = []
    for src in srcs:
        r = measure(unit, src, compiler, flags)
        ok = (r.get("pct") == 100.0 and r.get("reloc_equal") and r.get("sections_ok")
              and r.get("defined_ok"))
        rows.append((0 if ok else 1, -(r.get("pct") or 0.0), src.name, r))
    rows.sort()
    for ord_, npct, name, r in rows:
        print(f"  {'EXACT ' if ord_ == 0 else '      '} {name:<40} pct={r.get('pct')!s:<20} "
              f"off={r.get('words_off')} size={r.get('cand_len')}/{r.get('retail_len')} "
              f"reloc={r.get('reloc_equal')} sec={r.get('sections_ok')} "
              f"{(r.get('error') or '')[:120]}")
    return rows[0][3] if rows else {}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--dir", action="store_true", help="score every *.c next to --source")
    ap.add_argument("--limit", type=int, default=60)
    ap.add_argument("--sweep", action="store_true")
    ap.add_argument("--compiler")
    ap.add_argument("rest", nargs=argparse.REMAINDER)
    a = ap.parse_args(argv)
    rest = a.rest[1:] if a.rest and a.rest[0] == "--" else a.rest
    if a.compiler:
        flags = rest
    elif rest and rest[0].startswith("GC/"):
        compiler, flags = rest[0], rest[1:]
    else:
        compiler, flags = "GC/1.3", rest
    src = Path(a.source)
    if a.dir:
        srcs = sorted(src.parent.glob("*.c"))
        r = cmd_dir(a.unit, srcs, compiler, flags)
        ok = (r.get("pct") == 100.0 and r.get("reloc_equal") and r.get("sections_ok")
              and r.get("defined_ok"))
        return 0 if ok else 1
    if a.sweep:
        sc = [compiler] if a.compiler else COMPILERS
        sets = [flags] if flags else [["-O4,p"]]
        if not flags:
            sets = [["-O4,p"], ["-O4,p", "-opt", "nopropagation"], ["-O4,p", "-opt", "nocse"]]
        best = sweep(a.unit, src, sc, sets)
        if best:
            print(f"best: {best[0]} {' '.join(best[1])} pct={best[2].get('pct')}")
        return 0
    r = show(a.unit, src, compiler, flags, a.limit)
    ok = r.get("pct") == 100.0 and r.get("reloc_equal") and r.get("sections_ok")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
