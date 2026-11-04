#!/usr/bin/env python3
"""w_part2_sweep: measure a band of the part2 slice across the recipe matrix.

For every unit in the band (ascending size) this builds the best available body,
repairs it until it compiles, then measures it under the unit's own recipe and the
compiler matrix. Results land in `w_part2_score`, one row per (unit, src,
compiler, flags), and `w_part2_unit.status` becomes 'exact' when a section-exact
object exists.

    python3 tools/w_part2_sweep.py --max-size 256 --limit 40 --jobs 3
    python3 tools/w_part2_sweep.py --units main:fn_801BBB6C --matrix
    python3 tools/w_part2_sweep.py --report

Nothing here writes to src/ or config/; that is integrate.py --submit's job.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import threading
import time
import traceback
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
sys.path.insert(0, str(ROOT / "tools" / "mcp" / "handlers"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
LIFT = ROOT / "build" / "scratch" / "lift"
WORK = Path("/var/tmp/w_part2")
SRCDIR = WORK / "src"
OBJDIR = WORK / "obj"
MATRIX = ["GC/2.6", "GC/1.3", "GC/1.3.2", "GC/1.2.5n"]

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_part2_score (
  unit TEXT, module TEXT, stem TEXT, src TEXT, compiler TEXT, flags TEXT,
  pct REAL, ok INTEGER, text_size INTEGER, problems TEXT, obj TEXT,
  ts REAL, PRIMARY KEY (unit, src, compiler, flags));
CREATE TABLE IF NOT EXISTS w_part2_unit (
  unit TEXT PRIMARY KEY, module TEXT, stem TEXT, text_size INTEGER,
  nfunc INTEGER, status TEXT, ts REAL);
"""

_LOCK = threading.Lock()
_JSON_CACHE: dict[str, dict] = {}


def jload(path: Path) -> dict:
    k = str(path)
    if k not in _JSON_CACHE:
        _JSON_CACHE[k] = json.loads(path.read_text()) if path.is_file() else {}
    return _JSON_CACHE[k]


def recipe(unit: str) -> tuple[str, list[str]]:
    module, _, stem = unit.rpartition(":")
    flags = (jload(ROOT / "config/GF7E01/unit_flags.json").get(f"{module}:{stem}")
             or jload(ROOT / "config/GF7E01/unit_flags.json").get(stem))
    mw = (jload(ROOT / "config/GF7E01/unit_mw.json").get(f"{module}:{stem}")
          or jload(ROOT / "config/GF7E01/unit_mw.json").get(stem))
    if flags is None or mw is None:
        retail = Path(M.unit_paths(module, stem)["retail"])
        secs = M.section_bytes(retail) if retail.is_file() else {}
        if flags is None:
            flags = ["-O4,p"] + (["-Cpp_exceptions", "on"]
                                 if any(k.startswith((".extab", "extab")) for k in secs)
                                 else [])
    return (mw or "GC/2.6"), list(flags)


def candidates(module: str, stem: str) -> list[Path]:
    out = []
    for ext in (".c", ".cp"):
        base = LIFT / f"{module}__{stem}{ext}"
        if base.is_file():
            out.append(base)
        for var in (".goto", ".no-andor", ".no-ifs", ".no-switches"):
            p = LIFT / f"{module}__{stem}{var}{ext}"
            if p.is_file():
                out.append(p)
    return out


def ensure_compiling(src: Path, compiler: str, flags: list[str]) -> Path | None:
    """Return a path to a source that compiles, repairing through lift_scaffold."""
    import lift_scaffold as LS  # noqa: PLC0415
    out = SRCDIR / "rep" / src.name
    out.parent.mkdir(parents=True, exist_ok=True)
    if out.is_file() and out.stat().st_mtime >= src.stat().st_mtime:
        return out
    try:
        r = LS.one(src, out.parent, compiler, flags)
    except Exception:
        return None
    if not r.get("ok"):
        return None
    return out


def measure(unit: str, src: Path, compiler: str, flags: list[str]) -> dict | None:
    from lanes import prepare_candidate  # noqa: PLC0415
    module, _, stem = unit.rpartition(":")
    try:
        out = prepare_candidate(unit, str(src), compiler, flags)
    except Exception:
        return None
    if not out.get("built"):
        return None
    retail = Path(M.unit_paths(module, stem)["retail"])
    problems = M.object_equivalent(Path(out["obj"]), retail)
    sc = dict(out.get("score") or {})
    return {"unit": unit, "module": module, "stem": stem, "src": str(src),
            "compiler": compiler, "flags": out.get("flags") or flags,
            "pct": float(sc.get("pct") or 0.0), "ok": 0 if problems else 1,
            "text_size": len(M.section_bytes(retail).get(".text") or b""),
            "problems": json.dumps(problems)[:600], "obj": out["obj"]}


def record(row: dict, conn: sqlite3.Connection) -> None:
    with _LOCK:
        conn.execute(
            "INSERT OR REPLACE INTO w_part2_score"
            " (unit,module,stem,src,compiler,flags,pct,ok,text_size,problems,obj,ts)"
            " VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
            (row["unit"], row["module"], row["stem"], row["src"], row["compiler"],
             " ".join(row["flags"]), row["pct"], row["ok"], row["text_size"],
             row["problems"], row["obj"], time.time()))
        conn.commit()


def work(unit: str, conn: sqlite3.Connection, use_matrix: bool) -> dict:
    module, _, stem = unit.rpartition(":")
    mw, flags = recipe(unit)
    rows = []
    for src in candidates(module, stem):
        fixed = ensure_compiling(src, mw, flags)
        if fixed is None:
            continue
        compilers = [mw] + ([c for c in MATRIX if c != mw] if use_matrix else [])
        best = None
        for c in compilers:
            row = measure(unit, fixed, c, flags)
            if row is None:
                continue
            record(row, conn)
            if best is None or row["pct"] > best["pct"]:
                best = row
            if row["ok"]:
                return row
        if best is not None:
            rows.append(best)
    return max(rows, key=lambda r: r["pct"]) if rows else {"unit": unit, "pct": 0.0,
                                                           "ok": 0, "src": "",
                                                           "problems": "no compiling candidate"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--max-size", type=int, default=256)
    ap.add_argument("--min-size", type=int, default=0)
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--units", nargs="*", default=[])
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--matrix", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--redo", action="store_true")
    args = ap.parse_args(argv)

    conn = sqlite3.connect(DB, check_same_thread=False, timeout=120)
    conn.executescript(SCHEMA)
    conn.commit()

    if args.report:
        return report(conn)

    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_part2/tmp")
    os.environ["SFA_NO_RECORD"] = "1"

    if args.units:
        units = [u if ":" in u else f"main:{u}" for u in args.units]
    else:
        q = ("SELECT unit FROM w_part2_unit WHERE text_size<=? AND text_size>=?"
             " AND (status IS NULL OR status NOT IN ('exact','skip'))"
             " ORDER BY text_size ASC, unit")
        units = [r[0] for r in conn.execute(q, (args.max_size, args.min_size))]
        if args.limit:
            units = units[: args.limit]
    print(f"{len(units)} units", flush=True)

    done = 0
    hits = []
    t0 = time.time()
    with ThreadPoolExecutor(args.jobs) as ex:
        futs = {ex.submit(work, u, conn, args.matrix): u for u in units}
        for f in futs:
            u = futs[f]
            done += 1
            try:
                r = f.result()
            except Exception:
                traceback.print_exc()
                continue
            if r.get("ok"):
                hits.append(r)
                conn.execute("UPDATE w_part2_unit SET status='exact' WHERE unit=?", (u,))
                conn.commit()
                print(f"  EXACT {u} {r['text_size']}B [{r['compiler']}] {Path(r['src']).name}",
                      flush=True)
            else:
                print(f"  {u} {r.get('pct', 0):.1f}%", flush=True)
    print(f"\n{done} measured, {len(hits)} exact, {time.time()-t0:.0f}s")
    return 0


def report(conn: sqlite3.Connection) -> int:
    rows = conn.execute(
        "SELECT unit, MAX(pct), MAX(ok) FROM w_part2_score GROUP BY unit").fetchall()
    exact = [r for r in rows if r[2]]
    print(f"units measured {len(rows)}, exact {len(exact)},"
          f" bytes {sum(r[1] and 0 or 0 for r in rows)}")
    for unit, pct, ok in sorted(exact, key=lambda r: r[0]):
        print(f"  exact {unit}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
