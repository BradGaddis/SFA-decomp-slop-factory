#!/usr/bin/env python3
"""w_part2_harvest: re-measure every prior-wave source that names one of our units.

/var/tmp holds ~658k scratch sources from earlier lanes. For this slice that is
50k files whose name carries a unit's stem. A wave's scratch source is *not*
dead work: it is a body that some lane wrote for exactly this function, and many
of them were measured with a recipe or a compiler that was wrong for the unit.
So the cheap thing to do is measure them again under the unit's own recipe and
the compiler matrix, and stop at the first section-exact object.

    python3 tools/w_part2_harvest.py --limit 40 --jobs 3
    python3 tools/w_part2_harvest.py --report

Writes w_part2_score rows and copies every exact source to
/var/tmp/w_part2/pass/<module>__<stem>.c, which w_part2_submit.py then gates.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import sqlite3
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
sys.path.insert(0, str(ROOT / "tools" / "mcp" / "handlers"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_part2")
PASS = WORK / "pass"
INDEX = WORK / "index.json"
SKIP = ("/var/tmp/w_part2", "/var/tmp/opencode")
MATRIX = ["GC/2.6", "GC/1.3.2", "GC/1.3", "GC/1.2.5n"]


def build_index() -> dict[str, list[str]]:
    if INDEX.is_file() and time.time() - INDEX.stat().st_mtime < 6 * 3600:
        return json.loads(INDEX.read_text())
    idx: dict[str, list[str]] = {}
    for root in ("/var/tmp", "/tmp"):
        for dirpath, dirs, files in os.walk(root):
            if any(dirpath.startswith(s) for s in SKIP):
                dirs[:] = []
                continue
            for f in files:
                if not f.endswith((".c", ".cp", ".cpp")):
                    continue
                # The file name must carry the stem as a whole token, otherwise
                # `fn_8012` matches `fn_80121B1C` and every unit gets 800 hits.
                m = re.search(r"(?:^|[^0-9A-Za-z])((?:auto_)?(?:fn_)?[0-9A-Fa-f_]{6,})", f)
                if not m:
                    continue
                idx.setdefault(m.group(1), []).append(os.path.join(dirpath, f))
    INDEX.parent.mkdir(parents=True, exist_ok=True)
    INDEX.write_text(json.dumps(idx))
    return idx


def stem_tokens(module: str, stem: str) -> list[str]:
    out = [stem]
    m = re.match(r"auto_(?:fn_)?([0-9A-Fa-f_]+?)(?:_text|_.*)?$", stem)
    if m:
        out.append("fn_" + m.group(1).lstrip("_"))
    if "_" in stem:
        out.append(stem.split("_", 1)[1])
    return out


def ranks(cands: list[str], stem: str) -> list[str]:
    """Closest-looking names first, newest first; drop identical file contents."""
    def key(p: str):
        b = os.path.basename(p)
        exact = 0 if b in (f"{stem}.c", f"main__{stem}.c") else 1
        suffix = 0 if b.count(".") == 1 else 1
        try:
            mt = -os.path.getmtime(p)
        except OSError:
            mt = 0
        return (exact, suffix, mt)
    seen: set[str] = set()
    out = []
    for p in sorted(cands, key=key):
        try:
            h = hashlib.sha1(Path(p).read_bytes()).hexdigest()
        except OSError:
            continue
        if h in seen:
            continue
        seen.add(h)
        out.append(p)
    return out


def recipe(unit: str) -> tuple[str, list[str]]:
    sys.path.insert(0, str(ROOT / "tools"))
    from w_part2_try import recipe as _r  # noqa: PLC0415
    return _r(unit)


def try_unit(unit: str, cands: list[str], budget: int) -> dict | None:
    from lanes import prepare_candidate  # noqa: PLC0415
    module, _, stem = unit.rpartition(":")
    mw, flags = recipe(unit)
    compilers = [mw] + [c for c in MATRIX if c != mw]
    n = 0
    best = None
    for src in cands[:budget]:
        for comp in compilers:
            n += 1
            try:
                out = prepare_candidate(unit, src, comp, flags)
            except Exception:
                continue
            if not out.get("built"):
                continue
            problems = M.object_equivalent(Path(out["obj"]),
                                           Path(M.unit_paths(module, stem)["retail"]))
            pct = float((out.get("score") or {}).get("pct") or 0.0)
            row = {"unit": unit, "src": src, "compiler": comp,
                   "flags": out.get("flags") or flags, "pct": pct,
                   "ok": 0 if problems else 1, "problems": problems}
            if not problems:
                return row
            if best is None or pct > best["pct"]:
                best = row
        if n >= budget * 2:
            break
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--max-size", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--budget", type=int, default=6)
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--redo", action="store_true")
    args = ap.parse_args(argv)

    conn = sqlite3.connect(DB, check_same_thread=False, timeout=120)
    conn.executescript(
        "CREATE TABLE IF NOT EXISTS w_part2_score (unit TEXT, module TEXT, stem TEXT,"
        " src TEXT, compiler TEXT, flags TEXT, pct REAL, ok INTEGER,"
        " text_size INTEGER, problems TEXT, obj TEXT, ts REAL,"
        " PRIMARY KEY (unit, src, compiler, flags));"
        "CREATE TABLE IF NOT EXISTS w_part2_unit (unit TEXT PRIMARY KEY, module TEXT,"
        " stem TEXT, text_size INTEGER, nfunc INTEGER, status TEXT, ts REAL);")
    conn.commit()
    if args.report:
        for unit, pct, src, comp in conn.execute(
                "SELECT unit, MAX(pct), src, compiler FROM w_part2_score WHERE ok=1"
                " GROUP BY unit ORDER BY unit"):
            print(f"exact {unit} [{comp}] {src}")
        return 0

    idx = build_index()
    q = ("SELECT unit, module, stem, text_size FROM w_part2_unit"
         " WHERE status!='exact'" + ("" if args.redo else " AND status!='gone'"))
    if args.max_size:
        q += f" AND text_size<={args.max_size}"
    q += " ORDER BY text_size ASC"
    units = conn.execute(q).fetchall()
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_part2/tmp")
    os.environ["SFA_NO_RECORD"] = "1"

    jobs = []
    for unit, module, stem, size in units:
        cands = []
        for tok in stem_tokens(module, stem):
            cands += idx.get(tok, [])
        cands = [c for c in cands if os.path.isfile(c)]
        if not cands:
            continue
        jobs.append((unit, module, stem, size, ranks(cands, stem)))
    print(f"{len(jobs)} units with prior candidates", flush=True)
    if args.limit:
        jobs = jobs[: args.limit]

    lock = threading.Lock()
    found = []

    from w_part2_try import is_reconstruction  # noqa: PLC0415

    def run(job):
        unit, module, stem, size, cands = job
        cands = [c for c in cands if is_reconstruction(c)]
        r = try_unit(unit, cands, args.budget)
        if r is None:
            return unit, None
        with lock:
            conn.execute(
                "INSERT OR REPLACE INTO w_part2_score (unit,module,stem,src,compiler,"
                "flags,pct,ok,text_size,problems,obj,ts) VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                (unit, module, stem, r["src"], r["compiler"], " ".join(r["flags"]),
                 r["pct"], r["ok"], size, json.dumps(r["problems"])[:600], "", time.time()))
            conn.commit()
        return unit, r

    with ThreadPoolExecutor(args.jobs) as ex:
        for unit, r in ex.map(run, jobs):
            if r is None:
                print(f"  .    {unit}", flush=True)
                continue
            if r["ok"]:
                PASS.mkdir(parents=True, exist_ok=True)
                module, _, stem = unit.rpartition(":")
                dst = PASS / f"{module}__{stem}.c"
                if r["src"].endswith(".cp"):
                    dst = dst.with_suffix(".cp")
                shutil.copyfile(r["src"], dst)
                found.append((unit, dst, r["compiler"], r["flags"]))
                conn.execute("UPDATE w_part2_unit SET status='exact' WHERE unit=?", (unit,))
                conn.commit()
                print(f"  EXACT {unit} [{r['compiler']}] {r['src']}", flush=True)
            else:
                print(f"  {unit} best {r['pct']:.1f}% {os.path.basename(r['src'])}",
                      flush=True)
    print(f"\nexact {len(found)}")
    for f in found:
        print(f"  {f[0]} -> {f[1]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
