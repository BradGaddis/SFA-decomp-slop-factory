#!/usr/bin/env python3
"""Measure every persisted candidate in `w_cand_src` the way the installer does.

`w_cand_src` holds candidate bodies with the *score* that produced them, and score is
`.text`-only. This tool re-measures each body with `unit_sections.one`, which is the
bar the installer applies (every section by bytes, NOBITS layout, relocations,
defined symbols). The point is to find out which of the 308 units are actually one
edit from closing, instead of re-lifting them.

    python3 tools/w_small2_check.py --all -j 8
    python3 tools/w_small2_check.py --unit main:fn_801D87CC
    python3 tools/w_small2_check.py --unit main:fn_801D87CC --write-best

Every attempt lands in `w_small2_ledger`; a per-unit best body is stamped into
`scratch/work/w_small2/<module>__<unit>/<unit><ext>` so a hand edit starts from the
closest text instead of from the disassembly.
"""
from __future__ import annotations

import argparse
import multiprocessing as mp
import os
import sqlite3
import sys
import time
import traceback
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_small2"


def _conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=60)
    c.execute("""CREATE TABLE IF NOT EXISTS w_small2_ledger (
        unit TEXT NOT NULL, source TEXT NOT NULL DEFAULT '', bytes INTEGER DEFAULT 0,
        compiler TEXT DEFAULT '', flags TEXT DEFAULT '', verdict TEXT DEFAULT '',
        pct REAL DEFAULT 0, residual TEXT DEFAULT '', ts REAL,
        PRIMARY KEY (unit, source))""")
    c.execute("""CREATE TABLE IF NOT EXISTS w_small2_tool (
        id INTEGER PRIMARY KEY AUTOINCREMENT, tool TEXT NOT NULL,
        command_exactly_as_run TEXT, input TEXT, expected TEXT, observed TEXT,
        why_it_matters TEXT, workaround_you_used TEXT, units_blocked TEXT,
        bytes_blocked INTEGER DEFAULT 0, severity TEXT, ts REAL)""")
    c.commit()
    return c


def unit_dir(unit: str) -> Path:
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    return WORK / f"{module}__{stem}"


def candidates(conn, unit: str | None) -> list[dict]:
    conn.row_factory = sqlite3.Row
    if unit:
        rows = conn.execute(
            "SELECT * FROM w_cand_src WHERE unit=? ORDER BY pct DESC, length(src)",
            (unit,)).fetchall()
    else:
        rows = conn.execute(
            "SELECT * FROM w_cand_src ORDER BY unit, pct DESC, length(src)").fetchall()
    return [dict(r) for r in rows]


def measure(job: dict) -> dict:
    """One candidate, one compile, the installer's verdict."""
    unit = job["unit"]
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    d = unit_dir(unit)
    d.mkdir(parents=True, exist_ok=True)
    retail = M.unit_paths(module, stem)["retail"]
    ext = M.source_suffix(module, stem, retail)
    body = job["src"]
    if ext == ".cp":
        body = M.wrap_cpp_linkage(body)
    # One file per candidate: the ledger is keyed on (unit, source), and a shared name made
    # four different bodies record as one row, so the best measurement was overwritten by
    # whichever finished last.
    cpath = d / f"{stem}__{job.get('sha1', 'x')[:8]}{ext}"
    cpath.write_text(body)
    flags = M.with_module_flags(module, _parse(job.get("flags") or ""))
    compiler = job.get("compiler") or "GC/2.6"
    from unit_sections import one  # noqa: PLC0415 - after sys.path setup
    import io
    from contextlib import redirect_stdout
    buf = io.StringIO()
    t0 = time.time()
    try:
        with redirect_stdout(buf):
            rc = one(unit, str(cpath), compiler, flags, "")
    except Exception as exc:  # noqa: BLE001 - a crash is a measurement, not a stop
        rc = 2
        buf.write(f"measurement raised: {exc!r}\n{traceback.format_exc()[-600:]}")
    out = buf.getvalue()
    pct = 0.0
    import re as _re  # noqa: PLC0415 - tiny, local
    # The unit name itself contains a colon (`main:fn_X`), so splitting the line on ":" and
    # taking field 1 yields the stem, not the number, and float() raises - which silently
    # recorded every near-miss as 0.00%. Take the first number followed by a percent sign.
    m = _re.search(r"([0-9]+(?:\.[0-9]+)?)%", out)
    if m:
        pct = float(m.group(1))
    return {
        "unit": unit, "source": job.get("sha1", ""), "verdict": "exact" if rc == 0 else
        ("nocompile" if "does not compile" in out else "near"),
        "pct": 100.0 if rc == 0 else pct, "out": out, "rc": rc,
        "cpath": str(cpath), "sha1": job.get("sha1", ""), "compiler": compiler,
        "flags": " ".join(flags), "n": len(body), "secs": round(time.time() - t0, 1),
    }


def _parse(s: str) -> list[str]:
    """`-O4,p` keeps its comma; a comma-joined list (`-sdata,0`) still separates."""
    from unit_sections import parse_flags  # noqa: PLC0415 - after sys.path setup
    return parse_flags(s) or []


def _init(root: str) -> None:
    os.environ["MWCC_TMP"] = root


def record(conn, res: dict) -> None:
    residual = "" if res["rc"] == 0 else "\n".join(res["out"].splitlines()[1:6])[:1500]
    conn.execute(
        "INSERT OR REPLACE INTO w_small2_ledger "
        "(unit, source, bytes, compiler, flags, verdict, pct, residual, ts) "
        "VALUES (?,?,?,?,?,?,?,?,?)",
        (res["unit"], res["cpath"], res["n"], res["compiler"], res["flags"],
         res["verdict"], res["pct"], residual, time.time()))
    conn.commit()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", default=None)
    ap.add_argument("--all", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=max(2, os.cpu_count() // 2))
    ap.add_argument("--write-best", action="store_true",
                    help="keep the winning body in the unit's work dir (default: all tried)")
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    conn = _conn()
    rows = candidates(conn, a.unit)
    if not rows:
        print(f"no candidates for {a.unit}")
        return 1
    if a.limit:
        rows = rows[:a.limit]
    tmp = ROOT / "scratch" / "work" / "w_small2" / ".tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    with mp.Pool(a.jobs, initializer=_init, initargs=(str(tmp),)) as pool:
        results = pool.map(measure, rows, chunksize=1)
    best: dict[str, dict] = {}
    for r in results:
        record(conn, r)
        if r["unit"] not in best or r["pct"] > best[r["unit"]]["pct"]:
            best[r["unit"]] = r
    for unit in sorted(best):
        b = best[unit]
        print(f"{unit:34s} {b['pct']:6.2f}%  {b['verdict']:9s} n={b['n']:5d} "
              f"{b['secs']:5.1f}s  {b['cpath'].split('w_small2/')[-1]}")
    exact = [u for u in best if best[u]["rc"] == 0]
    print(f"\n{len(exact)} of {len(best)} unit(s) exact; "
          f"{len(results)} candidate(s) measured")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
