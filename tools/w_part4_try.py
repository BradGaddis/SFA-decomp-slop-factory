#!/usr/bin/env python3
"""Measure one candidate source across the compiler/flag lattice in one shot.

The recipe is per unit, and the measured default for every `src/GF7E01` unit is GC/2.6. This
tool compiles the same body under every compiler that has ever produced an exact match on this
project (GC/2.6 first, then 1.3, 1.3.2, 1.2.5n) crossed with a small set of flag sets, and
reports the best. `--blame` prints the first diverging words so the residual is visible without
a second run.

    python3 tools/w_part4_try.py main:fn_801D87CC /var/tmp/w_part4/cands/fn_801D87CC.c
    python3 tools/w_part4_try.py m4:fn_8_24EB0 cand.c --flags "-O4,p" "-O4,s" "-O4,p,-Cpp_exceptions,on"
    python3 tools/w_part4_try.py ... --blame
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import itertools
import json
import os
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_part4/tmp")

import match as M  # noqa: E402

COMPILERS = ["GC/2.6", "GC/1.3", "GC/1.3.2", "GC/1.2.5n"]
FLAGSETS = ["-O4,p", "-O4,s", "-O4,p,-opt,nopropagation", "-O4,p,-opt,nocse"]


def split_flags(spec: str) -> list[str]:
    """Exactly unit_sections.py's documented form: `-O4,p,-sdata,0` or whitespace."""
    import re  # noqa: PLC0415
    raw: list[str] = []
    for chunk in re.split(r",(?=-)", spec):
        for token in chunk.split():
            if "," in token and not re.fullmatch(r"-O\d+,[a-z]+", token):
                raw.extend(part for part in token.split(",") if part)
            else:
                raw.append(token)
    return raw


def one(unit: str, source: Path, comp: str, flags: list[str], blame_n: int) -> dict:
    module, name = (unit.split(":", 1) if ":" in unit else ("main", unit))
    eff = M.with_module_flags(module, flags)
    retail = M.unit_paths(module, name)["retail"]
    tmpdir = tempfile.mkdtemp(prefix="p4-", dir="/var/tmp/w_part4")
    obj = Path(tmpdir) / f"{name}.o"
    ok, log, used = M.build_like_install(source, obj, comp, eff, retail)
    if not ok:
        return {"unit": unit, "compiler": comp, "flags": eff, "built": False,
                "error": log[-400:]}
    s = M.score(module, name, obj)
    row = {"unit": unit, "compiler": comp, "flags": used, "built": True,
           "pct": s["pct"], "ok": s["ok"], "reloc_equal": s.get("reloc_equal"),
           "sections": s.get("sections"), "first_diff": s.get("first_diff"),
           "obj": str(obj)}
    if blame_n:
        try:
            import insn_diff  # noqa: PLC0415
            d = insn_diff.diff(obj, retail, blame_n)
            row["diff"] = d["first_differences"]
            row["diff_notes"] = d["notes"]
            row["align"] = insn_diff.align(obj, retail, 2)
        except Exception as exc:  # noqa: BLE001
            row["diff_error"] = str(exc)
    return row


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compilers", nargs="*", default=COMPILERS)
    ap.add_argument("--flags", nargs="*", default=None)
    ap.add_argument("--sets", default="",
                    help="flag sets separated by ';' (avoids argparse dash trouble): "
                         "'-O4,p;-O4,s;-O3,p'")
    ap.add_argument("--blame", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    src = Path(a.source)
    if not src.is_file():
        print(f"no such source: {src}")
        return 2
    grid = list(itertools.product(a.compilers, [split_flags(f) for f in
                                               ([s for s in a.sets.split(";") if s]
                                                or a.flags or FLAGSETS)]))
    rows = []
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = [ex.submit(one, a.unit, src, c, f, a.blame) for c, f in grid]
        for fut in cf.as_completed(futs):
            rows.append(fut.result())
    rows.sort(key=lambda r: (-(r.get("pct") or 0), not r.get("ok")))
    if a.json:
        print(json.dumps(rows, indent=1))
        return 0
    best = rows[0] if rows else None
    for r in rows:
        fl = ",".join(r["flags"])
        if not r.get("built"):
            print(f"  {r['compiler']:<11} {fl:<38} NOBUILD")
            continue
        tag = "EXACT" if r["ok"] else f"{(r['pct'] or 0):.2f}%"
        print(f"  {r['compiler']:<11} {fl:<38} {tag:<8} "
              f"reloc={'y' if r['reloc_equal'] else 'n'} fd={r['first_diff']}")
        for d in (r.get("diff") or []):
            print(f"      {d['offset']}  R {d['retail']:<34} C {d['candidate']}")
        if r.get("align"):
            for line in r["align"].splitlines()[:24]:
                print(f"      {line}")
    if best and best.get("built"):
        print(f"BEST {a.unit}: {best['compiler']} {' '.join(best['flags'])} "
              f"pct={best['pct']:.2f} ok={best['ok']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
