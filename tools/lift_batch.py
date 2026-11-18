#!/usr/bin/env python3
"""Lift unmatched units in bulk, compile them across the compiler matrix, keep the exact ones.

m2c is not a decompiler and a single lift is usually wrong in some statement, but the
project only needs a unit to be *byte-exact*: for the many small, mechanical functions in
this image a lift plus the right compiler and flags does come out exact, and there is no
cheaper way to find out which ones than to try. This runs the whole loop unattended:

    queue  ->  m2c lift  ->  autofix (when it does not compile)  ->  every compiler x
    flag set  ->  score  ->  keep only 100% with equal relocations and no extra sections

Everything that passes is written to a manifest in the form tools/install_units.py expects.
Every attempt is recorded, so the yield per band and per blocker is a number rather than a
guess. Every body that is not exact is stored in `w_cand_src` with its recipe and score, so
the next wave starts from the draft instead of re-lifting it.

Two mechanical rules are load-bearing and live here, not in a wave's notes:

* a worker compiles in its own `MWCC_TMP`; without it all workers serialise on
  `tools/.wibo.lock` and a 300-unit band costs hours;
* an extab unit is written as `.cp` with `extern "C"` linkage, because a plain C compile
  cannot create `.extab`/`.extabindex` for every compiler version, while C++ mangles the
  symbol unless the definition is `extern "C"`. A `.c` fallback is measured too: C mode plus
  `-Cpp_exceptions on` emits the same tables on 6 of the 7 compilers in the matrix.

    python3 tools/lift_batch.py --band 256 --limit 200
    python3 tools/lift_batch.py --module m8 --limit 100 --jobs 8
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "liftbatch"

COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]
# `-func_align 8` is load-bearing for REL units: a retail function that is 8-byte
# aligned gets a `nop` before an interior bdnz loop, and without the flag mwcc emits
# the same instructions shifted one word earlier (measured: mbg0:fn_19_9720 68% ->
# 100%). `-O4,s` + `-use_lmw_stmw off` is what makes a 4-register frame use
# `bl _savegpr_N` instead of four `stw` (retail's shape in these modules).
# `-opt nocse` is a first-class candidate, not an afterthought: it removes the
# CSE-hoisted frame-array address that otherwise costs an extra saved GPR and
# FPR (measured: m8:fn_11_13240 stmw r27 + f30 against retail's four stw +
# f31, and the save set is what decides every register home in the body).
FLAGSETS = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O1,p"], ["-O4,s"], ["-O3,s"],
            ["-O4,p", "-opt", "nocse"], ["-O3,p", "-opt", "nocse"],
            ["-O4,p", "-sdata", "0"], ["-O3,p", "-sdata", "0"],
            ["-O4,p", "-sdata", "0", "-sdata2", "0", "-func_align", "8"],
            ["-O4,s", "-sdata", "0", "-sdata2", "0", "-func_align", "8"],
            ["-O4,s", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off",
             "-func_align", "8"],
            ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off",
             "-func_align", "8"],
            ["-O4,p", "-sdata", "0", "-sdata2", "0", "-opt", "nocse"],
            ["-O4,p", "-sdata", "0", "-sdata2", "0", "-opt", "nocse,nopropagation"],
            ["-O4,s", "-sdata", "0", "-sdata2", "0", "-opt", "nocse",
             "-use_lmw_stmw", "off", "-func_align", "8"]]


def _init(tmp_root: str) -> None:
    """Per-worker compiler scratch directory.

    `match.build` documents `MWCC_TMP` as the switch that removes the shared
    `tools/.wibo.lock`: wibo's temp-name collision is why the default is serialised. The
    ProcessPool workers never set it, so eight workers took the lock one at a time.
    """
    os.makedirs(tmp_root, exist_ok=True)
    os.environ["MWCC_TMP"] = tmp_root


def _retarget(obj: Path, retail: Path) -> None:
    for tool in ("jumptable_sym.py", "pool_sym.py"):
        t = ROOT / "tools" / tool
        if t.is_file():
            import subprocess  # noqa: PLC0415
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)


def _variants(module: str, unit: str, out: Path, stem: str,
              text: str) -> list[Path]:
    """The source spellings to measure: `.cp` (extern "C") first for extab units, then `.c`.

    The `.c` body is not just a fallback for a compiler that refuses C++: C mode with
    `-Cpp_exceptions on` produces the same extab tables on 6 of the 7 compilers here, and it
    cannot mangle the symbol.
    """
    cpath = out / f"{stem}.c"
    cpath.write_text(text)
    if M.source_suffix(module, unit) != ".cp":
        return [cpath]
    cpp = out / f"{stem}.cp"
    cpp.write_text(M.wrap_cpp_linkage(text))
    return [cpp, cpath]


def one(job: tuple[str, str]) -> dict | None:
    module, unit = job
    OUT.mkdir(parents=True, exist_ok=True)
    stem = f"{module}__{unit}"
    raw = OUT / f"{stem}.raw.c"
    try:
        M.lift(module, unit, raw)
    except Exception:
        return None
    if not raw.is_file():
        return None
    text = raw.read_text()
    # m2c's typing repairs, before the first compile: a lifted body that dies on a scalar
    # global cast or a dereferenced integer field never reaches the compiler matrix at all,
    # and those are exactly the two shapes that blocked the no-compiling-body set
    # (main:auto_fn_80127A98_text, m4:fn_8_51138).
    try:
        import m2c_clean as _MC  # noqa: PLC0415
        text, _counts = _MC.clean(text)
        raw.write_text(text)
    except Exception:  # noqa: BLE001 - cleaning is advisory
        pass
    obj = OUT / f"{stem}.o"
    paths = M.unit_paths(module, unit)
    retail = paths["retail"]
    sources = _variants(module, unit, OUT, stem, text)
    compiled = any(M.build_like_install(src, obj, "GC/1.3", ["-O4,p"], retail)[0]
                   for src in sources)
    if not compiled:
        try:
            fixed = M.autofix_compile(text)
        except Exception:
            fixed = None
        if not fixed:
            return None
        sources = _variants(module, unit, OUT, stem, fixed)
    best: dict | None = None
    best_src: Path | None = None
    # Not every lift can be exact, but the best-scoring compiler/flag pair is still worth
    # keeping: it is the draft the next wave starts from, and it tells that wave where the
    # body already agrees instead of re-deriving it.
    for src in sources:
        for comp in COMPILERS:
            for flags in FLAGSETS:
                ok, _log, used = M.build_like_install(src, obj, comp, flags, retail)
                if not ok:
                    continue
                _retarget(obj, retail)
                r = M.score(module, unit, obj, retail)
                pct = r.get("pct") or 0.0
                if best is None or pct > best["pct"]:
                    best = {"unit": f"{module}:{unit}" if module != "main" else unit,
                            "pct": pct, "compiler": comp, "flags": used,
                            "first_diff": r.get("first_diff"),
                            "extra_sections": r.get("extra_sections") or [],
                            "reloc_equal": bool(r.get("reloc_equal")),
                            "src": str(src), "suffix": src.suffix}
                    best_src = src
                if pct == 100.0 and r.get("reloc_equal") and not r.get("extra_sections"):
                    keep = OUT / f"{stem}__{comp.replace('/', '_')}_{'_'.join(flags)}{src.suffix}"
                    keep.write_text(src.read_text())
                    _store(module, unit, keep, comp, used, 100.0)
                    return {"unit": f"{module}:{unit}" if module != "main" else unit,
                            "src": str(keep), "compiler": comp, "flags": used,
                            "exact": True, "pct": 100.0}
    if best is not None and best_src is not None:
        keep = OUT / f"{stem}__best{best_src.suffix}"
        keep.write_text(best_src.read_text())
        best["src"] = str(keep)
        _store(module, unit, keep, best["compiler"], best["flags"], best["pct"])
    return best


def _store(module: str, unit: str, src: Path, compiler: str, flags, pct: float) -> None:
    try:
        import cand_store  # noqa: PLC0415
        cand_store.save(unit, src, compiler, flags, pct, module=module)
    except Exception as exc:  # noqa: BLE001 - persistence must not lose an exact unit
        print(f"lift_batch: {unit}: candidate not stored ({exc})", file=sys.stderr)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--band", type=int, default=256)
    ap.add_argument("--band-min", type=int, default=0,
                    help="ignore units smaller than this; lets a wave target one size band")
    ap.add_argument("--blocker", default="text")
    ap.add_argument("--module")
    ap.add_argument("--limit", type=int, default=50)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--tmp", default=str(OUT / "tmp"),
                    help="per-worker MWCC_TMP root (default: alongside the objects)")
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    ap.add_argument("--best", default=str(OUT / "best.json"),
                    help="best non-exact drafts, ranked, for the next wave to hand-finish")
    ap.add_argument("--no-compiling-only", action="store_true", dest="no_compiling_only",
                    help="only units that have NO body which actually compiled "
                         "(body_measure.size_cand>0). A campaign that must cover the whole "
                         "open corpus needs this: those units have nothing to improve, so "
                         "re-lifting them is the only way the factory ever sees a body.")
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    # A queue row survives an install (the installer owns status), so a read that trusts it
    # spends the wave's budget on units that are already done. Exclude them at the source.
    q = ("SELECT q.module, q.unit FROM queue q"
         " WHERE q.blocker = ? AND q.band <= ? AND q.bytes >= ?"
         "   AND NOT EXISTS (SELECT 1 FROM unit u"
         "                    WHERE u.module = q.module AND u.name = q.unit"
         "                      AND u.status = 'matched')")
    params: list = [args.blocker, args.band, args.band_min]
    if args.module:
        q += " AND q.module = ?"
        params.append(args.module)
    if args.no_compiling_only:
        # A unit with no compiling body has nothing for the candidate factory to improve, so
        # it would never be handed a body. Lift exactly those, or they stay open forever.
        q += (" AND NOT EXISTS (SELECT 1 FROM body_measure b"
              "                  WHERE b.unit = q.module || ':' || q.unit"
              "                    AND b.size_cand > 0)")
    q += " ORDER BY q.bytes ASC LIMIT ?"
    params.append(args.limit)
    jobs = conn.execute(q, params).fetchall()
    if not jobs:
        print("empty work list")
        return 0
    Path(args.tmp).mkdir(parents=True, exist_ok=True)
    hits: list[dict] = []
    near: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs, initializer=_init,
                             initargs=(args.tmp,)) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            if not res:
                continue
            if res.get("exact"):
                hits.append(res)
                print(f"  hit {res['unit']} {res['compiler']} {' '.join(res['flags'])}")
            else:
                near.append(res)
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(hits, indent=1) + "\n")
    near.sort(key=lambda r: r["pct"], reverse=True)
    Path(args.best).write_text(json.dumps(near[:200], indent=1) + "\n")
    print(f"{len(hits)} exact of {len(jobs)} lifted "
          f"({100.0 * len(hits) / max(len(jobs), 1):.1f}%)")
    if near:
        top = ", ".join(f"{r['unit']}={r['pct']:.1f}" for r in near[:10])
        print(f"best non-exact: {top}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
