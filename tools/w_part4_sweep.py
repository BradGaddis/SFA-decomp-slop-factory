#!/usr/bin/env python3
"""Mass-measure every candidate this slice already has, under the recipe an install will use.

`wall_atlas_unit.best_pct` was recorded under whatever compiler a previous lane guessed; 2,749
units have no `unit_mw.json` entry and the build registers GC/2.6 for every `src/GF7E01` unit, so
a blanket GC/1.3 mismeasures them. This builds each available candidate at the *registered*
recipe first and stores the measurement in `w_part4_score`, so a unit that is already exact is
found instead of re-derived.

    python3 tools/w_part4_sweep.py                      # whole slice
    python3 tools/w_part4_sweep.py --limit 40 --jobs 3
    python3 tools/w_part4_sweep.py --report             # read back
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import json
import os
import sqlite3
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_part4/tmp")

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SLICE = Path("/tmp/opencode/part4.json")
CAND = Path("/var/tmp/w_part4/cands")


def recipe(module: str, name: str) -> tuple[str, list[str]]:
    """The compiler and flags build.ninja will use for this unit, per the project's rule."""
    root = ROOT / "config" / "GF7E01"
    mw = json.loads((root / "unit_mw.json").read_text())
    fl = json.loads((root / "unit_flags.json").read_text())
    key = f"{module}:{name}"
    comp = mw.get(key) or mw.get(name) or "GC/2.6"
    flags = fl.get(key) or fl.get(name) or ["-O4,p"]
    return comp, list(flags)


def ensure_schema(con: sqlite3.Connection) -> None:
    con.execute("""CREATE TABLE IF NOT EXISTS w_part4_score (
        unit TEXT PRIMARY KEY, module TEXT, name TEXT, bytes INT, src TEXT,
        compiler TEXT, flags TEXT, pct REAL, ok INT, reloc_ok INT,
        sections TEXT, ndiff INT, first_insn TEXT, cand_insn TEXT,
        measured_at INT, note TEXT)""")


ASM_MARKERS = ("asm void", "asm {", "__asm", "asm  *{")


def is_asm_block(path: Path) -> bool:
    """A transcribed asm block is not a reconstruction; the submit refuses it, so must we."""
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return True
    return any(m in text for m in ASM_MARKERS)


def candidates(want: list[str]) -> dict[str, str]:
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    w = {f"{r['module']}:{r['unit']}": dict(r) for r in con.execute(
        "select unit, module, best_src, bytes from wall_atlas_unit")}
    out: dict[str, str] = {}
    for u in want:
        a = w.get(u) or {}
        src = a.get("best_src")
        if src and Path(src).is_file() and not is_asm_block(Path(src)):
            out[u] = src
            continue
        # the install queue keeps a staged source for units a wave already drafted
        q = ROOT / "build" / "scratch" / "queue" / "pending" / "src"
        tail = u.split(":", 1)[1]
        hit = [p for p in (sorted(q.glob(f"*-{tail}.c")) if q.is_dir() else [])
               if not is_asm_block(p)]
        if hit:
            out[u] = str(hit[0])
    return out


def measure(unit: str, src: str, comp: str, flags: list[str]) -> dict:
    module, name = unit.split(":", 1)
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(tempfile.mkdtemp(prefix="p4s-", dir="/var/tmp/w_part4")) / f"{name}.o"
    ok, log, used = M.build_like_install(Path(src), obj, comp, flags, retail)
    if not ok:
        return {"unit": unit, "built": False, "error": log[-300:], "compiler": comp,
                "flags": ",".join(flags)}
    s = M.score(module, name, obj)
    row = {"unit": unit, "built": True, "pct": s["pct"], "ok": s["ok"],
           "reloc_ok": s.get("reloc_equal"), "compiler": comp,
           "flags": ",".join(used), "sections": json.dumps(s.get("sections")),
           "first_diff": s.get("first_diff")}
    if not s["ok"]:
        try:
            import insn_diff  # noqa: PLC0415
            d = insn_diff.diff(obj, retail, 20)
            row["ndiff"] = d["difference_count"]
            if d["first_differences"]:
                row["first_insn"] = d["first_differences"][0]["retail"]
                row["cand_insn"] = d["first_differences"][0]["candidate"]
        except Exception:  # noqa: BLE001
            pass
    return row


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--only", nargs="*", default=[])
    a = ap.parse_args(argv)
    con = sqlite3.connect(DB, timeout=120)
    ensure_schema(con)
    if a.report:
        rows = con.execute("select unit,pct,ok,reloc_ok,compiler,flags,ndiff,first_insn,"
                           "cand_insn from w_part4_score order by ok desc, pct desc").fetchall()
        n_ok = sum(1 for r in rows if r[2])
        print(f"measured {len(rows)}, exact {n_ok}")
        for r in rows[:60]:
            print(f"{r[1]:6.2f} ok={r[2]} reloc={r[3]} {r[0]:<40} {r[4]:<9} {r[5]}")
        return 0
    want = json.loads(SLICE.read_text())["units"]
    if a.only:
        want = [w for w in want if w in set(a.only)]
    srcs = candidates(want)
    order = {u: i for i, u in enumerate(want)}
    work = sorted(srcs.items(), key=lambda kv: order[kv[0]])
    if a.limit:
        work = work[:a.limit]
    print(f"{len(work)} candidate source(s) to measure at the registered recipe")
    results = []
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = {}
        for unit, src in work:
            module, name = unit.split(":", 1)
            comp, flags = recipe(module, name)
            futs[ex.submit(measure, unit, src, comp, flags)] = (unit, src, comp, flags)
        for i, fut in enumerate(cf.as_completed(futs), 1):
            unit, src, comp, flags = futs[fut]
            r = fut.result()
            results.append((r, src))
            if i % 25 == 0 or i == len(work):
                pcts = [(x[0].get("pct") or 0) for x in results]
                print(f"  [{i}/{len(work)}] exact so far "
                      f"{sum(1 for x in results if x[0].get('ok'))}", flush=True)
    ts = int(time.time())
    for r, src in results:
        module, name = r["unit"].split(":", 1)
        con.execute("insert or replace into w_part4_score values "
                    "(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (r["unit"], module, name, 0, src, r.get("compiler", ""),
                     r.get("flags", ""), r.get("pct") or 0.0,
                     1 if r.get("ok") else 0, 1 if r.get("reloc_ok") else 0,
                     r.get("sections", ""), r.get("ndiff"), r.get("first_insn"),
                     r.get("cand_insn"), ts, "" if r.get("built") else "nobuild"))
    con.commit()
    exact = [r for r, _ in results if r.get("ok")]
    print(f"exact now: {len(exact)} of {len(results)}")
    for r in exact:
        print(f"  EXACT {r['unit']:<44} {r['compiler']} {r['flags']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
