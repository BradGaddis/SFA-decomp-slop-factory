#!/usr/bin/env python3
"""w_tri_small_sweep.py - best compiler/flag pair per unit for a source, with the pool retargets.

Scores a candidate the way an install does: compile, run pool_sym/jumptable_sym on the
object (they retarget private pool entries at the retail module symbols and drop the
private sections), then compare .text bytes and relocations.  It writes nothing into the
tree - objects and sources stay under MWCC_TMP - and never touches the database.

    python3 tools/w_tri_small_sweep.py mbg0:fn_19_820=/path/cand.c [more ...]
    python3 tools/w_tri_small_sweep.py --dir /var/tmp/w_tri_small/lift mbg0:fn_19_820 ...
"""
from __future__ import annotations

import argparse
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

TMP = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_tri_small/tmp"))
COMPILERS = ["GC/1.3", "GC/1.2.5n", "GC/1.1p1", "GC/1.0", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]
SD = ["-sdata", "0", "-sdata2", "0"]
FLAGSETS = [
    ["-O4,p"] + SD + ["-use_lmw_stmw", "off"],
    ["-O4,p"] + SD + ["-use_lmw_stmw", "off", "-func_align", "8"],
    ["-O4,s"] + SD + ["-use_lmw_stmw", "off"],
    ["-O4,s"] + SD + ["-use_lmw_stmw", "off", "-func_align", "8"],
    ["-O4,p"] + SD,
    ["-O3,p"] + SD + ["-use_lmw_stmw", "off"],
    ["-O2,p"] + SD + ["-use_lmw_stmw", "off"],
    ["-O1,p"] + SD + ["-use_lmw_stmw", "off"],
]


def retarget(obj: Path, retail: Path) -> None:
    for tool in ("jumptable_sym.py", "pool_sym.py"):
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)


def one(job: tuple[str, Path, bool]) -> dict:
    unit, src, quick = job
    comps = COMPILERS[:1] if quick else COMPILERS
    sets = FLAGSETS[:4] if quick else FLAGSETS
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    best = None
    for comp in comps:
        for flags in sets:
            obj = TMP / f"sweep__{module}__{name}.o"
            obj.parent.mkdir(parents=True, exist_ok=True)
            ok, _log = M.build(src, obj, comp, flags)
            if not ok:
                continue
            retarget(obj, retail)
            r = M.score(module, name, obj)
            cand = {"unit": unit, "pct": r.get("pct") or 0.0, "compiler": comp,
                    "flags": " ".join(flags), "reloc": bool(r.get("reloc_equal")),
                    "extra": r.get("extra_sections") or [], "src": str(src)}
            if best is None or (cand["pct"], cand["reloc"]) > (best["pct"], best["reloc"]):
                best = cand
            if cand["pct"] == 100.0 and cand["reloc"] and not cand["extra"]:
                best["exact"] = True
                return best

    if best is None:
        return {"unit": unit, "pct": 0.0, "compiler": "-", "flags": "no build",
                "reloc": False, "extra": [], "src": str(src), "exact": False}
    best["exact"] = False
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("specs", nargs="*", help="module:unit=/path/to/cand.c")
    ap.add_argument("--dir", default="", help="resolve module:unit to <dir>/<unit>.c")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--quick", action="store_true", help="GC/1.3 and the four -sdata 0 flag recipes only")
    a = ap.parse_args(argv)
    jobs = []
    for spec in a.specs:
        unit, _, path = spec.partition("=")
        if not path:
            path = str(Path(a.dir) / (unit.partition(":")[2] + ".c"))
        jobs.append((unit, Path(path), a.quick))
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(one, jobs))
    for r in sorted(res, key=lambda x: -x["pct"]):
        star = "EXACT" if r["exact"] else "     "
        print(f"{star} {r['pct']:6.2f}% reloc={int(r['reloc'])} extra={r['extra']} "
              f"{r['unit']:22s} {r['compiler']:12s} {r['flags']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
