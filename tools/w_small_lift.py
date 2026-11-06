#!/usr/bin/env python3
"""w_small's bulk loop: lift -> compile a wide recipe lattice -> keep the exact units.

`lift_batch.py` is the same idea but serialises every compile on one wibo lock, so a
band of a few hundred units costs hours. This worker sets MWCC_TMP per process (the switch
`match.build` documents for safe parallelism) and tries the recipes in likelihood order,
stopping at the first exact one. Exactness here is the four-fact bar plus the symbol
contract, because a candidate that is 100 % on `.text` and differs in `.sdata2` is a unit
the installer will reject.

    python3 tools/w_small_lift.py --module main --blocker text --band 256 --limit 300
    python3 tools/w_small_lift.py --module m4 --blocker text,pool --limit 40 --jobs 8

Every unit gets a `w_small_ledger` row (exact / near:<pct> / lift-failed / compile-failed),
and every exact unit lands in the manifest the install queue expects.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import traceback
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("SFA_NO_RECORD", "1")

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "scratch" / "work" / "w_small" / "lift"

# Likelihood order. The unit's own registered recipe is tried first by the worker; these
# are the fallbacks, cheapest-and-most-common first. `-O1,p` is not a curiosity: the
# main image has 16-byte functions whose bodies are only reachable at level 1 (the
# constants stay unpropagated), so a lattice of -O4 only misses them.
MAIN_RECIPES = [
    ("GC/2.6", ["-O4,p"]), ("GC/2.6", ["-O3,p"]), ("GC/2.6", ["-O2,p"]),
    ("GC/2.6", ["-O1,p"]), ("GC/1.3", ["-O4,p"]), ("GC/1.3", ["-O3,p"]),
    ("GC/1.3", ["-O2,p"]), ("GC/1.3", ["-O1,p"]), ("GC/1.2.5n", ["-O4,p"]),
    ("GC/1.2.5n", ["-O2,p"]), ("GC/1.0", ["-O4,p"]), ("GC/1.1p1", ["-O4,p"]),
    ("GC/3.0a3", ["-O4,p"]), ("GC/2.6", ["-O4,s"]), ("GC/1.3", ["-O4,s"]),
    ("GC/1.3.2", ["-O4,p"]), ("GC/2.0", ["-O4,p"]),
]
REL_SUFFIX = ["-sdata", "0", "-sdata2", "0"]
REL_RECIPES = [
    ("GC/1.3.2", ["-O4,p"] + REL_SUFFIX),
    ("GC/1.3.2", ["-O4,p"] + REL_SUFFIX + ["-func_align", "8"]),
    ("GC/1.3", ["-O4,p"] + REL_SUFFIX + ["-func_align", "8"]),
    ("GC/1.3", ["-O4,p"] + REL_SUFFIX),
    ("GC/1.3.2", ["-O2,p"] + REL_SUFFIX),
    ("GC/1.3", ["-O3,p"] + REL_SUFFIX),
    ("GC/2.6", ["-O4,p"] + REL_SUFFIX),
]


def _init(tmp_root: str) -> None:
    os.environ["MWCC_TMP"] = tmp_root
    os.environ["SFA_NO_RECORD"] = "1"


def _store(module: str, unit: str, src: Path, compiler: str, flags, pct: float) -> None:
    """Persist the body in `w_cand_src` (independent of `SFA_NO_RECORD`)."""
    try:
        import cand_store  # noqa: PLC0415
        cand_store.save(unit, src, compiler, flags, pct, module=module)
    except Exception as exc:  # noqa: BLE001 - storage must not kill an exact unit
        print(f"w_small_lift: {unit}: candidate not stored ({exc})", file=sys.stderr)


def _ledger(rows: list[dict]) -> None:
    if not rows:
        return
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute("create table if not exists w_small_ledger (unit text primary key, "
                 "bytes integer, compiler text, flags text, verdict text, note text, ts real)")
    conn.executemany(
        "insert or replace into w_small_ledger(unit,bytes,compiler,flags,verdict,note,ts) "
        "values(:unit,:bytes,:compiler,:flags,:verdict,:note,strftime('%s','now'))",
        rows)
    conn.commit()
    conn.close()


def one(job: dict) -> dict:
    import match as M  # noqa: PLC0415
    module, unit, size = job["module"], job["unit"], job["bytes"]
    lane = Path(job["out"]) / f"{module}__{unit}"
    lane.mkdir(parents=True, exist_ok=True)
    paths = M.unit_paths(module, unit)
    # A unit that owns .extab was compiled with exceptions on: MWCC only emits the empty
    # catch table for a function with a frame in that mode, and `-lang=c` does not always.
    # The `.cp` route needs `extern "C"` as well, or MWCC mangles the definition and the
    # symbol contract fails even when the sections match.
    ext = M.source_suffix(module, unit, paths["retail"])
    src = lane / f"{unit}{ext}"
    obj = lane / f"{unit}.o"
    row = {"unit": unit, "bytes": size, "compiler": "", "flags": "", "verdict": "",
           "note": ""}
    try:
        M.lift(module, unit, src)
    except (SystemExit, Exception) as exc:  # noqa: BLE001
        row.update(verdict="lift-failed", note=str(exc)[:300])
        return row
    if not src.is_file():
        row.update(verdict="lift-failed", note="no source produced")
        return row
    text = src.read_text()
    raw_text = text
    if ext == ".cp":
        text = M.wrap_cpp_linkage(text)
        src.write_text(text)
    recipes = REL_RECIPES if module != "main" else MAIN_RECIPES
    best, exact = _search(M, src, text, obj, module, unit, paths["retail"], recipes, lane)
    if exact is not None:
        row.update(compiler=exact["compiler"], flags=",".join(exact["flags"]),
                   verdict="exact", note=str(exact["keep"]))
        _store(module, unit, exact["keep"], exact["compiler"], exact["flags"], 100.0)
        return row
    if ext == ".cp" and (best is None or best[0] < 100.0):
        # A C++ body can fail outright (m2c output is C) or allocate differently. The same
        # text in C mode with `-Cpp_exceptions on` emits the tables on this compiler set, so
        # measure it instead of calling the unit a wall.
        alt = lane / f"{unit}.c"
        alt.write_text(raw_text)
        alt_best, alt_exact = _search(M, alt, raw_text, obj, module, unit,
                                      paths["retail"], recipes, lane)
        if alt_exact is not None:
            row.update(compiler=alt_exact["compiler"], flags=",".join(alt_exact["flags"]),
                       verdict="exact", note=str(alt_exact["keep"]))
            _store(module, unit, alt_exact["keep"], alt_exact["compiler"],
                   alt_exact["flags"], 100.0)
            return row
        if alt_best is not None and (best is None or alt_best[0] > best[0]):
            best = alt_best
    if best is None:
        # a lift that does not compile: one autofix round, then the first recipe
        try:
            fixed = M.autofix_compile(text, work=lane / "_autofix")
            if fixed and fixed != text:
                src.write_text(fixed)
                text = fixed
                comp, flags = recipes[0]
                ok, log, used = M.build_like_install(src, obj, comp, flags, paths["retail"])
                if ok:
                    res = M.score(module, unit, obj, paths["retail"])
                    best = (res.get("pct") or 0.0, comp, used, res, src)
        except Exception:  # noqa: BLE001
            pass
    if best is None:
        row.update(verdict="compile-failed")
        _store(module, unit, src, row["compiler"], [], 0.0)
        return row
    pct, comp, used, res, used_src = best
    row.update(compiler=comp, flags=",".join(used), verdict=f"near:{pct:.1f}",
               note=f"first_diff={res.get('first_diff')} src={used_src}")
    # The lane directory is scratch; the body is not. A 97 % draft must survive it.
    _store(module, unit, used_src, comp, used, pct)
    return row


def _search(M, src: Path, text: str, obj: Path, module: str, unit: str,
            retail: Path, recipes, lane: Path):
    """Best (pct, compiler, flags, result, src) over the recipes, and an exact row if found."""
    best = None
    for comp, flags in recipes:
        ok, _log, used = M.build_like_install(src, obj, comp, flags, retail)
        if not ok:
            continue
        res = M.score(module, unit, obj, retail)
        pct = res.get("pct") or 0.0
        if best is None or pct > best[0]:
            best = (pct, comp, used, res, src)
        if pct == 100.0 and res.get("ok"):
            keep = lane / f"exact_{comp.replace('/', '_')}{src.suffix}"
            keep.write_text(text)
            return best, {"compiler": comp, "flags": used, "keep": keep}
        # text-exact but a section/reloc differs: the pool/jumptable retargets may close it
        if pct == 100.0:
            for tool in ("jumptable_sym.py", "pool_sym.py"):
                t = ROOT / "tools" / tool
                if t.is_file():
                    import subprocess  # noqa: PLC0415
                    subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                                   capture_output=True, check=False)
            res2 = M.score(module, unit, obj, retail)
            if res2.get("ok"):
                keep = lane / f"exact_{comp.replace('/', '_')}{src.suffix}"
                keep.write_text(text)
                return best, {"compiler": comp, "flags": used, "keep": keep}
    return best, None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module")
    ap.add_argument("--blocker", default="text")
    ap.add_argument("--band", type=int, default=256)
    ap.add_argument("--band-min", type=int, default=0)
    ap.add_argument("--limit", type=int, default=100)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--out", default=str(OUT))
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    ap.add_argument("--only", nargs="*", help="explicit unit names")
    a = ap.parse_args(argv)
    blockers = [b for b in a.blocker.split(",") if b]
    conn = sqlite3.connect(DB)
    q = ("select q.module, q.unit, q.bytes from queue q"
         " where q.blocker in (%s) and q.band<=? and q.bytes>=?"
         "   and not exists (select 1 from unit u"
         "                    where u.module=q.module and u.name=q.unit"
         "                      and u.status='matched')"
         % ",".join("?" * len(blockers)))
    params: list = [*blockers, a.band, a.band_min]
    if a.module:
        q += " and module=?"
        params.append(a.module)
    if a.only:
        q += " and unit in (%s)" % ",".join("?" * len(a.only))
        params.extend(a.only)
    q += " order by bytes asc limit ?"
    params.append(a.limit)
    jobs = [{"module": m, "unit": u, "bytes": b, "out": a.out}
            for m, u, b in conn.execute(q, params)]
    if not jobs:
        print("empty work list")
        return 0
    Path(a.out).mkdir(parents=True, exist_ok=True)
    tmp_root = str(Path(a.out) / "tmp")
    Path(tmp_root).mkdir(parents=True, exist_ok=True)
    rows, hits = [], []
    with ProcessPoolExecutor(max_workers=a.jobs, initializer=_init,
                             initargs=(tmp_root,)) as pool:
        for row in pool.map(one, jobs, chunksize=1):
            rows.append(row)
            if row["verdict"] == "exact":
                module = next(j["module"] for j in jobs if j["unit"] == row["unit"])
                hits.append({"unit": row["unit"] if module == "main"
                             else f"{module}:{row['unit']}",
                             "src": row["note"], "compiler": row["compiler"],
                             "flags": row["flags"].split(",") if row["flags"] else []})
                print(f"  exact {row['unit']} {row['compiler']} {row['flags']}")
            else:
                print(f"  {row['verdict']:14} {row['unit']:20} {row['note'][:80]}")
    _ledger(rows)
    Path(a.manifest).write_text(json.dumps(hits, indent=1) + "\n")
    n = sum(1 for r in rows if r["verdict"] == "exact")
    print(f"{n} exact of {len(rows)}; manifest {a.manifest}")
    return 0


def _qualify(jobs: list[dict], row: dict) -> str:
    for j in jobs:
        if j["unit"] == row["unit"]:
            return row["unit"] if j["module"] == "main" else f"{j['module']}:{row['unit']}"
    return row["unit"]


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv[1:]))
    except Exception:  # noqa: BLE001
        traceback.print_exc()
        sys.exit(2)
