#!/usr/bin/env python3
"""w_rea_lean: score candidates through the install chain without touching the project database.

`prepare_candidate` records every attempt into the project database, which is the right thing for
a wave's bookkeeping and the wrong thing for a sweep: each compile then takes a write lock, and a
4800-compile matrix measures 1 s per compile instead of 0.15 s.  A sweep needs the *same*
measurement - build_like_install, the registered post chain, the section compare - and none of
the bookkeeping, so it keeps its own results in W_REA db and leaves the shared one alone.

    python3 tools/w_rea_lean.py --unit main:fn_801AD520 --src s.c
    python3 tools/w_rea_lean.py --sweep /var/tmp/w_rea/plan.json --jobs 3
"""
from __future__ import annotations

import argparse
import json
import os
import sys
import tempfile
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = Path(os.environ.get("W_REA_DIR", "/var/tmp/w_rea"))
DB = PROJ / "w_rea.db"
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def score_one(job):
    unit, src, compiler, flags = job
    import signal

    def _bail(_sig, _frm):
        raise TimeoutError("compile exceeded 30 s")

    old = signal.signal(signal.SIGALRM, _bail)
    signal.alarm(30)
    try:
        return _score_one(job)
    except TimeoutError:
        return (unit, src, compiler, " ".join(flags), 0.0, 0, "timeout")
    finally:
        signal.alarm(0)
        signal.signal(signal.SIGALRM, old)


def _score_one(job):
    unit, src, compiler, flags = job
    import match as M  # noqa: PLC0415
    from handlers import lanes  # noqa: PLC0415
    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", unit
    opts = lanes._module_flags(module, list(flags))  # noqa: SLF001
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(tempfile.mkdtemp(prefix="lean-")) / f"{name}.o"
    ok, log, _used = M.build_like_install(Path(src), obj, compiler, opts, retail)
    if not ok:
        line = (log or "").strip().splitlines()
        return (unit, src, compiler, " ".join(flags), 0.0, 0,
                "no-compile: " + (line[-1][:100] if line else ""))
    lanes._apply_post(obj, retail, name, module)  # noqa: SLF001
    a = M.section_bytes(obj)
    b = M.section_bytes(retail)
    diff = [k for k in sorted(set(a) | set(b)) if a.get(k) != b.get(k)]
    sc = M.score(module, name, obj)
    pct = 100.0 if not diff else float(sc.get("pct") or 0)
    return (unit, src, compiler, " ".join(flags), pct, 0 if diff else 1,
            "; ".join(f"{k}: {len(a.get(k) or b'')}/{len(b.get(k) or b'')}" for k in diff[:3])[:120])


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit")
    ap.add_argument("--src")
    ap.add_argument("--sweep")
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    jobs = []
    if a.unit and a.src:
        jobs = [(a.unit, a.src, c, f) for c in ("GC/1.3", "GC/1.3.2")
                for f in (["-O4,p"], ["-O4,p", "-sdata", "0"],
                          ["-O4,p", "-sdata", "0", "-sdata2", "0"])]
    elif a.sweep:
        jobs = [tuple(j) for j in json.loads(Path(a.sweep).read_text())]
    if not jobs:
        ap.error("need --unit/--src or --sweep")
    t0 = time.time()
    exact = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(score_one, jobs, chunksize=4):
            if r[5]:
                exact.append(r)
                print(f"EXACT {r[0]} {r[2]} [{r[3]}]")
            elif not a.sweep:
                print(f"{r[0]} {r[2]:10s} {r[4]:7.2f}% {r[6][:90]}")
    print(f"{len(exact)}/{len(jobs)} exact in {time.time() - t0:.0f}s")
    for r in exact:
        print(f"  {r[0]}\t{r[1]}\t{r[2]}\t{json.dumps(r[3].split())}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
