#!/usr/bin/env python3
"""w_r2p2_lane: close the r2 part2 slice, ascending by size, against the install contract.

The slice (`/tmp/opencode/r2_part2.json`) is 705 units / 660,016 B. Every unit is
measured the way it will be submitted:

  recipe = unit_mw/unit_flags entry, else `-O4,p` (the registration for every
  src/GF7E01 unit) and GC/2.6 (match.py's default), then GC/1.2.5n, GC/1.3 and
  GC/1.3.2 as the lower-propagation fallbacks - best of.

Acceptance is `unit_sections.py`'s contract, not `object_equivalent()`: every
section byte-equal, relocations equal, and the same defined text symbols as
retail. `object_equivalent` compares the whole local symbol table and is stricter
than what the installer checks.

    python3 tools/w_r2p2_lane.py init
    python3 tools/w_r2p2_lane.py sweep --max-size 256 --limit 60 --jobs 3
    python3 tools/w_r2p2_lane.py submit --wave w_r2p2
    python3 tools/w_r2p2_lane.py report

Nothing here writes src/ or config/; that is `integrate.py --submit`'s job.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import subprocess
import sys
import threading
import time
import traceback
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_r2p2_try as T  # noqa: E402

DB = ROOT / "scratch" / "data" / "w_r2p2.db"
SLICE = Path("/tmp/opencode/r2_part2.json")
WORK = Path("/var/tmp/w_r2p2")
FLAGS_JSON = ROOT / "config" / "GF7E01" / "unit_flags.json"
MW_JSON = ROOT / "config" / "GF7E01" / "unit_mw.json"
LADDER = ["GC/2.6", "GC/1.2.5n", "GC/1.3", "GC/1.3.2"]

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_r2p2_unit (
  unit TEXT PRIMARY KEY, module TEXT, stem TEXT, bytes INTEGER,
  status TEXT, compiler TEXT, flags TEXT, src TEXT, pct REAL, ts REAL);
CREATE TABLE IF NOT EXISTS w_r2p2_score (
  unit TEXT, src TEXT, sha TEXT, compiler TEXT, flags TEXT,
  pct REAL, exact INTEGER, sections TEXT, ts REAL,
  PRIMARY KEY (unit, sha, compiler, flags));
CREATE TABLE IF NOT EXISTS w_r2p2_submit (
  unit TEXT PRIMARY KEY, src TEXT, compiler TEXT, flags TEXT, ts REAL);
"""

_LOCK = threading.Lock()
_TLS = threading.local()


def tconn() -> sqlite3.Connection:
    """One connection per thread: a shared sqlite handle across threads raises
    'bad parameter or other API misuse' the moment one thread writes while
    another reads, and the sweep silently loses units when that happens."""
    c = getattr(_TLS, "conn", None)
    if c is None:
        c = sqlite3.connect(DB, timeout=300)
        c.execute("PRAGMA busy_timeout=300000")
        _TLS.conn = c
    return c
_CACHE: dict[str, dict] = {}
_NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"


def jload(path: Path) -> dict:
    k = str(path)
    if k not in _CACHE:
        _CACHE[k] = json.loads(path.read_text()) if path.is_file() else {}
    return _CACHE[k]


def recipe(unit: str) -> tuple[str | None, list[str]]:
    module, _, stem = unit.rpartition(":")
    flags = jload(FLAGS_JSON).get(f"{module}:{stem}") or jload(FLAGS_JSON).get(stem)
    mw = jload(MW_JSON).get(f"{module}:{stem}") or jload(MW_JSON).get(stem)
    if flags is None:
        retail = Path(M.unit_paths(module, stem)["retail"])
        secs = M.section_bytes(retail) if retail.is_file() else {}
        need_cpp = any(k.startswith((".extab", "extab")) for k in secs)
        flags = ["-O4,p"] + (["-Cpp_exceptions", "on"] if need_cpp else [])
    return mw, list(flags)


def defined_text(path: str | Path) -> list[str]:
    if not (_NM.is_file() and Path(path).is_file()):
        return []
    out = subprocess.run([str(_NM), "--defined-only", str(path)],
                         capture_output=True, text=True).stdout
    return sorted(line.split()[2] for line in out.splitlines()
                  if len(line.split()) >= 3 and line.split()[1] in ("T", "W"))


def measure(unit: str, src: str, compiler: str, flags: list[str]) -> dict | None:
    """Screen with the post-free fast path; confirm at 100 % through the installer path."""
    r = T.fast_score(unit, src, compiler, flags)
    if not r.get("built") or (r.get("pct") or 0) < 100.0:
        return None if not r.get("built") else {
            "unit": unit, "src": src, "compiler": compiler, "flags": list(r.get("flags") or flags),
            "pct": float(r.get("pct") or 0.0), "exact": 0,
            "sections": ",".join(k for k, v in (r.get("sections") or {}).items() if v != "ok") or "ok"}
    return measure_full(unit, src, compiler, flags)


def measure_full(unit: str, src: str, compiler: str, flags: list[str]) -> dict | None:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    module, _, stem = unit.rpartition(":")
    try:
        out = prepare_candidate(unit, src, compiler, flags)
    except Exception:
        return None
    if not out.get("built"):
        return {"unit": unit, "src": src, "compiler": compiler, "flags": flags,
                "pct": 0.0, "exact": 0, "sections": "nobuild"}
    retail = Path(M.unit_paths(module, stem)["retail"])
    sc = dict(out.get("score") or {})
    secs = [k for k, v in (sc.get("sections") or {}).items() if v != "ok"]
    exact = (bool(sc.get("ok")) and bool(sc.get("reloc_equal"))
             and (sc.get("pct") or 0) >= 100.0
             and defined_text(out["obj"]) == defined_text(retail))
    return {"unit": unit, "src": src, "compiler": compiler,
            "flags": list(out.get("flags") or flags),
            "pct": float(sc.get("pct") or 0.0), "exact": int(exact),
            "sections": ",".join(secs) or "ok", "obj": out["obj"]}


_PRIOR: dict[str, float] | None = None


def prior_scores() -> dict[str, float]:
    """Every prior wave's recorded pct, keyed by source path.

    Screening the newest body first wastes compiles: the newest file is often a
    fresh m2c lift while the body that scored 96 % lives in an older wave. The
    project database already knows which body is which, so read it once.
    """
    global _PRIOR
    if _PRIOR is not None:
        return _PRIOR
    out: dict[str, float] = {}
    try:
        proj = sqlite3.connect(ROOT / "scratch/data/project.db", timeout=300)
        proj.execute("PRAGMA busy_timeout=300000")
        for tbl, cols in (("w_part2_score", "src, pct"),
                          ("w_part4_score", "src, pct"),
                          ("w_part3_unit", "src, pct"),
                          ("w_slice10_unit", "best_src, best_measured_pct")):
            try:
                for src, pct in proj.execute(f"SELECT {cols} FROM {tbl}").fetchall():
                    if src and pct:
                        out[src] = max(out.get(src, 0.0), float(pct))
            except sqlite3.Error:
                continue
    except sqlite3.Error:
        pass
    _PRIOR = out
    return out


def unit_candidates(unit: str, cap: int) -> list[tuple[str, str]]:
    """Distinct (sha, path) bodies for the unit, best-known first."""
    conn = tconn()
    rows = conn.execute(
        "SELECT s.path, s.sha, s.mtime FROM w_r2p2_src s"
        " WHERE s.unit=? AND s.asm=0 ORDER BY s.mtime DESC", (unit,)).fetchall()
    seen: set[str] = set()
    out = []
    # a body that scored well before is worth re-measuring under the ladder first
    prior = {r[0]: r[1] for r in conn.execute(
        "SELECT src, pct FROM w_r2p2_score WHERE unit=? AND exact=0", (unit,))}
    global_prior = prior_scores()
    rows.sort(key=lambda r: -(prior.get(r[0]) if prior.get(r[0]) is not None
                              else global_prior.get(r[0], -1.0)))
    for path, sha, _mtime in rows:
        if sha in seen:
            continue
        seen.add(sha)
        out.append((sha, path))
        if len(out) >= cap:
            break
    return out


LEVELS = [None, "-O3,p", "-O2,p", "-O1,p", "-O4,s", "-O2,s"]


def work(unit: str, cap: int, matrix: bool, levels: bool = False) -> dict:
    module, _, stem = unit.rpartition(":")
    mw, flags = recipe(unit)
    ladder = ([mw] if mw else []) + [c for c in LADDER if c != mw]
    if not matrix:
        ladder = ladder[:1]
    fl_sets = [flags]
    if levels:
        # The optimiser *level* is a separate axis from the `-opt x` toggles: one m2
        # unit sits at 96.77 % under every `-opt` permutation and 100 % at -O2,p.
        rest = [f for f in flags if not f.startswith("-O")]
        fl_sets = [flags] + [[lv] + rest for lv in LEVELS[1:]]
    done: dict[tuple[str, str, str], tuple[float, int, str]] = {
        (r[0], r[1], r[2]): (r[3], r[4], r[5]) for r in tconn().execute(
            "SELECT sha,compiler,flags,pct,exact,src FROM w_r2p2_score WHERE unit=?",
            (unit,))}
    best = None
    for sha, path in unit_candidates(unit, cap):
        for flags_ in fl_sets:
            for c in ladder:
                fkey = " ".join(flags_)
                prev = done.get((sha, c, fkey))
                if prev is not None:
                    # Already measured: never buy the same answer twice. The recorded
                    # row still competes for `best`, so a re-run only spends on
                    # combinations this unit has never seen.
                    cand = {"unit": unit, "src": prev[2], "compiler": c,
                            "flags": flags_, "pct": prev[0], "exact": prev[1],
                            "sections": ""}
                    if best is None or cand["pct"] > best["pct"]:
                        best = cand
                    if cand["exact"]:
                        return best
                    continue
                r = measure(unit, path, c, flags_)
                if r is None:
                    continue
                with _LOCK:
                    tconn().execute(
                        "INSERT OR REPLACE INTO w_r2p2_score"
                        " (unit,src,sha,compiler,flags,pct,exact,sections,ts)"
                        " VALUES (?,?,?,?,?,?,?,?,?)",
                        (unit, path, sha, r["compiler"], " ".join(r["flags"]),
                         r["pct"], r["exact"], r["sections"], time.time()))
                    tconn().commit()
                done[(sha, r["compiler"], " ".join(r["flags"]))] = (
                    r["pct"], r["exact"], r["src"])
                if best is None or r["pct"] > best["pct"]:
                    best = dict(r, sha=sha)
                if r["exact"]:
                    return best
    return best or {"unit": unit, "pct": 0.0, "exact": 0, "src": "", "sha": "",
                    "compiler": mw or "", "flags": flags, "sections": "nocand"}


def cmd_init(conn: sqlite3.Connection) -> int:
    units = json.loads(SLICE.read_text())["units"]
    proj = sqlite3.connect(ROOT / "scratch/data/project.db", timeout=300)
    proj.execute("PRAGMA busy_timeout=300000")
    sizes = {f"{m}:{n}": (t, s) for n, m, t, s in
             proj.execute("SELECT name,module,text_size,status FROM unit").fetchall()}
    n = 0
    for u in units:
        module, _, stem = u.rpartition(":")
        bytes_, status = sizes.get(u, (0, "asm"))
        conn.execute(
            "INSERT OR REPLACE INTO w_r2p2_unit (unit,module,stem,bytes,status)"
            " VALUES (?,?,?,?,COALESCE((SELECT status FROM w_r2p2_unit WHERE unit=?),?))",
            (u, module, stem, bytes_, u, status))
        n += 1
    conn.commit()
    left = conn.execute("SELECT COUNT(*) FROM w_r2p2_unit WHERE status NOT IN"
                        " ('exact','skip','installed')").fetchone()[0]
    tot = conn.execute("SELECT SUM(bytes) FROM w_r2p2_unit WHERE status NOT IN"
                       " ('exact','skip','installed')").fetchone()[0]
    print(f"init: {n} units, {left} open ({tot or 0} B)")
    return 0


def cmd_sweep(conn: sqlite3.Connection, args) -> int:
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.environ["SFA_NO_RECORD"] = "1"
    if args.units:
        units = [u if ":" in u else f"main:{u}" for u in args.units]
    else:
        q = ("SELECT unit FROM w_r2p2_unit WHERE bytes>=? AND bytes<=?"
             " AND status NOT IN ('exact','skip','installed')"
             " AND COALESCE(pct,0)>=? AND COALESCE(pct,0)<=?")
        units = [r[0] for r in conn.execute(
            q + " ORDER BY bytes ASC, unit",
            (args.min_size, args.max_size, args.min_pct, args.max_pct)).fetchall()]
        if args.limit:
            units = units[: args.limit]
    print(f"sweep: {len(units)} units, cap {args.cap}, matrix {args.matrix}", flush=True)
    hits, t0 = [], time.time()
    with ThreadPoolExecutor(args.jobs) as ex:
        futs = {ex.submit(work, u, args.cap, args.matrix, args.levels): u for u in units}
        for f in futs:
            u = futs[f]
            try:
                r = f.result()
            except Exception:
                traceback.print_exc()
                continue
            with _LOCK:
                conn.execute(
                    "UPDATE w_r2p2_unit SET pct=?, compiler=?, flags=?, src=?,"
                    " status=CASE WHEN ? THEN 'exact' ELSE COALESCE(status,'open') END,"
                    " ts=? WHERE unit=?",
                    (r.get("pct", 0.0), r.get("compiler", ""),
                     " ".join(r.get("flags") or []), r.get("src", ""),
                     1 if r.get("exact") else 0, time.time(), u))
                conn.commit()
            if r.get("exact"):
                hits.append(u)
                print(f"  EXACT {u} [{r['compiler']} {' '.join(r['flags'])}]"
                      f" {Path(r['src']).name}", flush=True)
            elif r.get("pct", 0) >= 80:
                print(f"  near  {u} {r['pct']:.1f}% {r.get('sections','')}"
                      f" {Path(r.get('src') or '.').name}", flush=True)
    print(f"\n{len(hits)} exact of {len(units)} in {time.time()-t0:.0f}s", flush=True)
    return 0


def cmd_submit(conn: sqlite3.Connection, args) -> int:
    rows = conn.execute(
        "SELECT u.unit, u.src, u.compiler, u.flags FROM w_r2p2_unit u"
        " LEFT JOIN w_r2p2_submit s ON s.unit=u.unit"
        " WHERE u.status='exact' AND s.unit IS NULL ORDER BY u.bytes ASC").fetchall()
    if not rows:
        print("submit: nothing new exact")
        return 0
    out = []
    for unit, src, compiler, flags in rows:
        chk = subprocess.run([sys.executable, "tools/pending_units.py", "--check", unit],
                             capture_output=True, text=True).stdout.strip()
        if "already installed" in chk or "queued" in chk:
            with _LOCK:
                conn.execute("UPDATE w_r2p2_unit SET status='installed' WHERE unit=?", (unit,))
                conn.commit()
            print(f"  skip {unit}: {chk.splitlines()[-1]}")
            continue
        out.append({"unit": unit, "src": str(Path(src).resolve()),
                    "compiler": compiler,
                    "flags": re.split(r",(?=-)", flags) if "," in flags else flags.split()})
        print(f"  queue {unit} [{compiler}] {flags}")
    manifest = Path(f"/tmp/opencode/{args.wave}_manifest.json")
    prev = json.loads(manifest.read_text()) if manifest.is_file() else []
    manifest.write_text(json.dumps(prev + out, indent=1))
    print(f"manifest: {manifest} ({len(out)} new)")
    if not args.no_submit and out:
        r = subprocess.run([sys.executable, "tools/integrate.py", "--submit",
                            str(manifest), "--wave", args.wave],
                           capture_output=True, text=True)
        print(r.stdout[-3000:])
        print(r.stderr[-2000:])
        if r.returncode == 0:
            with _LOCK:
                for e in out:
                    conn.execute("INSERT OR REPLACE INTO w_r2p2_submit"
                                 " (unit,src,compiler,flags,ts) VALUES (?,?,?,?,?)",
                                 (e["unit"], e["src"], e["compiler"],
                                  " ".join(e["flags"]), time.time()))
                conn.commit()
    return 0


def cmd_report(conn: sqlite3.Connection) -> int:
    rows = conn.execute(
        "SELECT status, COUNT(*), SUM(bytes) FROM w_r2p2_unit GROUP BY status").fetchall()
    for s, n, b in rows:
        print(f"{s:10s} {n:5d} units {b or 0:8d} B")
    ex = conn.execute("SELECT COUNT(*), SUM(bytes) FROM w_r2p2_unit WHERE status='exact'"
                      ).fetchone()
    print(f"exact: {ex[0]} units, {ex[1] or 0} B")
    bands = conn.execute(
        "SELECT (bytes/128)*128 b, COUNT(*), SUM(status='exact'), SUM(pct)/COUNT(*)"
        " FROM w_r2p2_unit GROUP BY b ORDER BY b").fetchall()
    for b, n, e, avg in bands:
        print(f"  {b:5d}+ {n:4d} units, {e or 0:3d} exact, avg {avg or 0:5.1f}%")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["init", "sweep", "submit", "report"])
    ap.add_argument("--min-size", type=int, default=0)
    ap.add_argument("--min-pct", type=float, default=0.0)
    ap.add_argument("--max-pct", type=float, default=100.0)
    ap.add_argument("--max-size", type=int, default=1 << 20)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--cap", type=int, default=8)
    ap.add_argument("--matrix", action="store_true")
    ap.add_argument("--levels", action="store_true")
    ap.add_argument("--redo", action="store_true")
    ap.add_argument("--units", nargs="*", default=[])
    ap.add_argument("--wave", default="w_r2p2")
    ap.add_argument("--no-submit", action="store_true")
    args = ap.parse_args(argv)
    WORK.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB, check_same_thread=False, timeout=300)
    conn.execute("PRAGMA journal_mode=WAL")
    conn.execute("PRAGMA busy_timeout=300000")
    conn.executescript(SCHEMA)
    conn.commit()
    return {"init": lambda c: cmd_init(c),
            "sweep": lambda c: cmd_sweep(c, args),
            "submit": lambda c: cmd_submit(c, args),
            "report": lambda c: cmd_report(c)}[args.cmd](conn)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
