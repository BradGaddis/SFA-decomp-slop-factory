#!/usr/bin/env python3
"""w_rel10_harvest.py - score every candidate body a previous wave left in /var/tmp.

No wave starts from nothing: /var/tmp holds 600k candidate sources from earlier campaigns,
and this slice's unit names are in those filenames. A body that already compiles byte-exact
is an install for the price of a copy; a body at 95 % is a head start worth minutes, not
hours. Re-deriving either is the waste this tool exists to stop.

Inventory (name/path/stem) lives in /var/tmp/w_rel10/harvest.db; results land in
`harv` in scratch/data/w_rel10.db.

    python3 tools/w_rel10_harvest.py --build          # refresh the file inventory
    python3 tools/w_rel10_harvest.py --score [--jobs 8] [--module m4]
    python3 tools/w_rel10_harvest.py --report [--top 40]
"""
from __future__ import annotations

import argparse
import difflib
import hashlib
import os
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

QDB = ROOT / "scratch" / "data" / "w_rel10.db"
HDB = Path("/var/tmp/w_rel10/harvest.db")
TMP = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_rel10/tmp"))


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def build() -> int:
    HDB.parent.mkdir(parents=True, exist_ok=True)
    con = sqlite3.connect(HDB)
    con.execute("CREATE TABLE IF NOT EXISTS f (name TEXT, path TEXT, stem TEXT)")
    con.execute("DELETE FROM f")
    buf = []
    for root, dirs, files in os.walk("/var/tmp"):
        depth = root.count(os.sep)
        if depth > 6:
            dirs[:] = []
            continue
        for fn in files:
            if fn.endswith(".c") or fn.endswith(".cp") or fn.endswith(".cpp"):
                buf.append((fn, os.path.join(root, fn), fn.rsplit(".", 1)[0]))
        if len(buf) > 200000:
            con.executemany("INSERT INTO f VALUES (?,?,?)", buf)
            buf.clear()
    con.executemany("INSERT INTO f VALUES (?,?,?)", buf)
    con.execute("CREATE INDEX IF NOT EXISTS i2 ON f(stem)")
    con.commit()
    print(con.execute("SELECT count(*) FROM f").fetchone()[0])
    return 0


def score(module_filter: str, compiler: str, base_flags: list[str], jobs: int) -> int:
    from sqlite3 import connect
    h = connect(HDB)
    qconn = connect(QDB)
    qconn.execute("CREATE TABLE IF NOT EXISTS harv (unit TEXT, path TEXT, sha TEXT, pct REAL, "
                  "edits INTEGER, words INTEGER, exact INTEGER, reloc INTEGER, "
                  "PRIMARY KEY (unit, sha))")
    qconn.commit()
    qmap = {r[0]: (r[1], r[2]) for r in qconn.execute("SELECT name, unit, module FROM q")}
    rows = []
    for stem, path in h.execute("SELECT f.stem, f.path FROM f JOIN qname n ON n.name=f.stem"):
        if stem not in qmap:
            continue
        unit, module = qmap[stem]
        if module_filter not in ("", "all") and module != module_filter:
            continue
        rows.append((unit, module, stem, path))

    # dedupe identical bytes per unit
    jobslist = []
    seen = set()
    for unit, module, stem, path in rows:
        try:
            data = Path(path).read_bytes()
        except OSError:
            continue
        sha = hashlib.sha1(data).hexdigest()[:12]
        if (unit, sha) in seen:
            continue
        seen.add((unit, sha))
        jobslist.append((unit, module, stem, path, sha))
    print(f"{len(rows)} files -> {len(jobslist)} unique (unit, bytes) candidates")
    outdir = TMP / "harv"
    outdir.mkdir(parents=True, exist_ok=True)

    def run(j):
        unit, module, stem, path, sha = j
        retail = M.unit_paths(module, stem)["retail"]
        rw = words(M.section_bytes(retail).get(".text", b""))
        obj = outdir / f"{module}_{stem}_{sha}.o"
        ok, log, used = M.build_like_install(Path(path), obj, compiler,
                                            M.with_module_flags(module, base_flags), retail)
        if not ok:
            return (unit, path, sha, -1.0, -1, 0, 0, 0)
        cw = words(M.section_bytes(obj).get(".text", b""))
        sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
        edits = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal")
        pct = 100.0 * sum(1 for a, b in zip(rw, cw) if a == b) / max(len(rw), 1)
        exact = 1 if (edits == 0 and len(rw) == len(cw)) else 0
        reloc = 0
        if exact:
            reloc = 1 if M.relocations(retail) == M.relocations(obj) else 0
        return (unit, path, sha, pct, edits, len(cw), exact, reloc)

    with ThreadPoolExecutor(max_workers=jobs) as ex:
        res = list(ex.map(run, jobslist))
    qconn.executemany("INSERT OR REPLACE INTO harv VALUES (?,?,?,?,?,?,?,?)", res)
    qconn.commit()
    bad = sum(1 for r in res if r[3] < 0)
    print(f"scored {len(res) - bad}, did not compile {bad}")
    return 0


def report(top: int) -> int:
    q = sqlite3.connect(QDB)
    want = "select count(*) from q where module not in ('m8','m9','main')"
    print("exact (reloc-equal) harvested bodies:")
    tot = 0
    for unit, path, pct in q.execute(
            "SELECT unit, path, pct FROM harv WHERE exact=1 AND reloc=1 ORDER BY unit"):
        print(f"  {unit}: {pct:.2f}% {path}")
        tot += 1
    print(f"  = {tot} units")
    print("text-exact but relocations differ:")
    for unit, path, pct in q.execute(
            "SELECT unit, path, pct FROM harv WHERE exact=1 AND reloc=0 ORDER BY unit"):
        print(f"  {unit}: {path}")
    print("best near misses:")
    for unit, path, pct, edits in q.execute(
            "SELECT unit, path, pct, edits FROM harv WHERE exact=0 AND pct>0 "
            "ORDER BY pct DESC, edits ASC LIMIT ?", (top,)):
        print(f"  {pct:6.2f}% {edits:4d}ed {unit} {path}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--score", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--module", default="all")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--top", type=int, default=40)
    a = ap.parse_args()
    if a.build:
        return build()
    if a.score:
        return score(a.module, a.compiler, a.flags.split(), a.jobs)
    if a.report:
        return report(a.top)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
