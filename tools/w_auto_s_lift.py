#!/usr/bin/env python3
"""w_auto_s: lift every unit in the small band, clean the lift, score it, record it.

The 460 units in /tmp/opencode/auto_small.json average 307 B (77 instructions), which is
the band where m2c output is often already the shipped body: a 12-instruction getter has no
room for the allocator to differ. So the pipeline is breadth-first, not depth-first:

  lift (m2c) -> m2c_clean (drop the three toolless artefacts) -> score every recipe the
  build could use (registered compiler, then the compiler matrix) -> record one row per
  (unit, source, compiler, flags) in w_auto_s_score.

Nothing here writes to src/ or config/; it only reads the split and writes objects and DB
rows. A unit that comes out exact is listed by w_auto_s_report.py, which builds the manifest.

    python3 tools/w_auto_s_lift.py --limit 40 --jobs 3
    python3 tools/w_auto_s_lift.py --units auto_fn_800EB480_text auto_fn_800E86E4_text
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_auto_s")
SRC = WORK / "src"

SCHEMA = """
create table if not exists w_auto_s_score(
  ts real, module text, unit text, bytes int, src text, compiler text, flags text,
  built int, pct real, words_off int, retail_words int, cand_len int, retail_len int,
  sections_ok int, reloc_ok int, defined_ok int, section_diff text, shape real,
  error text, primary key (unit, src, compiler, flags));
create table if not exists w_auto_s_ledger(
  ts real, module text, unit text, bytes int, verdict text, compiler text, flags text,
  src text, pct real, note text, primary key (unit));
"""

MATRIX = ["GC/1.3", "GC/1.3.2", "GC/1.2.5n", "GC/2.0", "GC/2.6"]


def recipes(stem: str) -> list[tuple[str, list[str]]]:
    """The recipes the installer could accept, registered one first."""
    mw, uf = {}, {}
    try:
        mw = json.loads((ROOT / "config" / "GF7E01" / "unit_mw.json").read_text())
    except (OSError, ValueError):
        pass
    try:
        uf = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text())
    except (OSError, ValueError):
        pass
    extra = list(uf.get(stem) or [])
    reg = mw.get(stem)
    out = []
    if reg:
        out.append((reg, ["-O4,p"] + extra))
    for comp in MATRIX:
        rec = (comp, ["-O4,p"] + extra)
        if rec not in out:
            out.append(rec)
    return out


def clean_source(path: Path) -> str:
    proc = subprocess.run([sys.executable, str(ROOT / "tools" / "m2c_clean.py"),
                           str(path), "--write"], capture_output=True, text=True,
                          cwd=ROOT)
    return (proc.stdout + proc.stderr)[-400:]


def lift_one(stem: str) -> tuple[str, str]:
    out = SRC / f"{stem}.c"
    out.parent.mkdir(parents=True, exist_ok=True)
    try:
        M.lift("main", stem, out)
    except SystemExit as exc:
        return stem, f"lift-failed: {exc}"
    except Exception as exc:  # noqa: BLE001
        return stem, f"lift-failed: {type(exc).__name__}: {exc}"
    note = clean_source(out)
    return stem, "ok" if out.is_file() else f"no-source {note}"


def score_one(conn, unit: str, stem: str, blen: int, compiler: str,
              flags: list[str]) -> dict:
    src = SRC / f"{stem}.c"
    key = f"{compiler}|{' '.join(flags)}"
    t0 = time.time()
    row = {"unit": stem, "module": "main", "bytes": blen, "src": str(src),
           "compiler": compiler, "flags": " ".join(flags), "built": 0, "pct": 0.0,
           "error": ""}
    try:
        from w_auto_b_probe import measure  # noqa: PLC0415
        r = measure(unit, src, compiler, flags)
    except Exception as exc:  # noqa: BLE001
        r = {"built": False, "error": f"{type(exc).__name__}: {exc}"}
    row["built"] = int(bool(r.get("built")))
    for k in ("pct", "words_off", "retail_words", "cand_len", "retail_len", "shape"):
        row[k] = r.get(k) or 0
    for k in ("sections_ok", "reloc_equal", "defined_ok"):
        row[k] = int(bool(r.get(k)))
    row["reloc_ok"] = row["reloc_equal"]
    row["section_diff"] = "; ".join(r.get("section_diff") or [])[:300]
    row["error"] = (r.get("error") or "")[:300]
    conn.execute(
        "insert or replace into w_auto_s_score values"
        "(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        (t0, "main", stem, blen, str(src), compiler, " ".join(flags), row["built"],
         row["pct"], row["words_off"], row["retail_words"], row["cand_len"],
         row["retail_len"], row["sections_ok"], row["reloc_ok"], row["defined_ok"],
         row["section_diff"], row["shape"], row["error"]))
    return row


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="/tmp/opencode/auto_small.json")
    ap.add_argument("--only", nargs="*", default=[])
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--matrix", choices=["registered", "full"], default="full")
    a = ap.parse_args(argv)
    WORK.mkdir(parents=True, exist_ok=True)
    SRC.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("SFA_NO_RECORD", "1")
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    units = json.loads(Path(a.units).read_text())["units"] if not a.only else a.only
    stems = [(u.split(":")[-1]) for u in units]
    blen = {r[0]: r[1] for r in conn.execute("select name, text_size from unit")}

    def key(u):
        return blen.get(u, 0)
    stems = sorted(stems, key=key)
    if a.limit:
        stems = stems[:a.limit]

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        lifted = dict(ex.map(lift_one, stems))
    print(f"lifted {sum(1 for v in lifted.values() if v == 'ok')}/{len(stems)}", flush=True)

    exact = []
    for stem in stems:
        if lifted.get(stem) != "ok":
            conn.execute("insert or replace into w_auto_s_ledger values"
                         "(?,?,?,?,?,?,?,?,?,?)",
                         (time.time(), "main", stem, key(stem), "lift-failed", "", "",
                          str(SRC / f"{stem}.c"), 0.0, lifted.get(stem, "")[:200]))
            print(f"{stem:26s} {key(stem):4d}  LIFT-FAIL", flush=True)
            continue
        unit = f"main:{stem}"
        recs = recipes(stem)
        if a.matrix == "registered":
            recs = recs[:1]
        rows = [score_one(conn, unit, stem, key(stem), c, f) for c, f in recs]
        conn.commit()
        rows.sort(key=lambda r: (-r["pct"], not r["sections_ok"]))
        b = rows[0]
        ok = (b["pct"] == 100.0 and b["sections_ok"] and b["reloc_ok"] and b["defined_ok"])
        verdict = "exact" if ok else (
            "no-build" if not b["built"] else
            "wrong-body" if (b["shape"] or 0) < 0.75 else "allocation")
        if ok:
            exact.append(stem)
        conn.execute("insert or replace into w_auto_s_ledger values"
                     "(?,?,?,?,?,?,?,?,?,?)",
                     (time.time(), "main", stem, key(stem), verdict, b["compiler"],
                      b["flags"], b["src"], b["pct"],
                      b["error"] or b["section_diff"]))
        conn.commit()
        print(f"{stem:26s} {key(stem):4d} {verdict:13s} {b['pct']:6.2f} "
              f"shp {b['shape']:.3f} {b['compiler']:10s} "
              f"len {b['cand_len']}/{b['retail_len']}", flush=True)
    print(f"exact {len(exact)}: {' '.join(exact[:40])}", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
