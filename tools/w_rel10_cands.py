#!/usr/bin/env python3
"""w_rel10_cands.py - score every candidate body in the /var/tmp hoard against its unit.

w_rel10_harvest.py matched candidates by *filename*; that misses the overwhelming majority,
because waves store variants as s6.c / v2.cp / cand3.c and only the definition names the unit.
This reads `def` in /var/tmp/w_rel10/harvest.db (one row per file that DEFINES a unit symbol,
found with a definition-shaped regex), keeps one row per (unit, comment/whitespace-normalised
body), compiles it against that unit's retail object, and records the result.

    python3 tools/w_rel10_cands.py --build [--module m4]   # refresh cand table
    python3 tools/w_rel10_cands.py --score --jobs 10 [--module m4]
    python3 tools/w_rel10_cands.py --report [--top 30]
    python3 tools/w_rel10_cands.py --best m4:fn_8_5884     # every scored body for one unit
"""
from __future__ import annotations

import argparse
import difflib
import hashlib
import os
import re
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
MODULES = ("m4", "m2", "mb05", "m10", "m3", "mbg0", "mbg1", "mbg2", "mb10a",
           "m0", "mb02", "mb01b", "m5", "m6", "m1")

_COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
_SPACE = re.compile(r"\s+")


def norm(text: str) -> str:
    return _SPACE.sub(" ", _COMMENT.sub(" ", text)).strip()


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def build(module_filter: str) -> int:
    h = sqlite3.connect(HDB)
    q = sqlite3.connect(QDB)
    qmap = {r[0]: (r[1], r[2]) for r in q.execute("SELECT name, unit, module FROM q")}
    h.execute("CREATE TABLE IF NOT EXISTS cand (unit TEXT, module TEXT, name TEXT, path TEXT, "
              "sha TEXT, PRIMARY KEY(unit, sha))")
    h.execute("DELETE FROM cand")
    seen: set[tuple[str, str]] = set()
    buf = []
    n = 0
    for name, path in h.execute("SELECT name, path FROM def"):
        if name not in qmap:
            continue
        unit, module = qmap[name]
        if module_filter not in ("", "all") and module != module_filter:
            continue
        p = path[2:] if path.startswith("./") else path
        p = "/var/tmp/" + p
        if not os.path.isfile(p):
            continue
        try:
            text = Path(p).read_text(errors="replace")
        except OSError:
            continue
        sha = hashlib.sha1(norm(text).encode()).hexdigest()[:12]
        if (unit, sha) in seen:
            continue
        seen.add((unit, sha))
        buf.append((unit, module, name, p, sha))
        n += 1
        if len(buf) > 20000:
            h.executemany("INSERT OR IGNORE INTO cand VALUES (?,?,?,?,?)", buf)
            buf.clear()
    h.executemany("INSERT OR IGNORE INTO cand VALUES (?,?,?,?,?)", buf)
    h.commit()
    print(f"{n} unique candidates, {len({(u, s) for u, m, nm, p, s in buf})} buffered")
    print(h.execute("SELECT count(*), count(DISTINCT unit) FROM cand").fetchone())
    return 0


def score(module_filter: str, compiler: str, base_flags: list[str], jobs: int) -> int:
    h = sqlite3.connect(HDB)
    q = sqlite3.connect(QDB)
    q.execute("CREATE TABLE IF NOT EXISTS candscore (unit TEXT, sha TEXT, path TEXT, pct REAL, "
              "edits INTEGER, words INTEGER, exact INTEGER, reloc INTEGER, "
              "PRIMARY KEY (unit, sha))")
    q.execute("CREATE TABLE IF NOT EXISTS candbest (unit TEXT PRIMARY KEY, pct REAL, "
              "edits INTEGER, exact INTEGER, reloc INTEGER, path TEXT, sha TEXT)")
    q.commit()
    have = {(u, s) for u, s in q.execute("SELECT unit, sha FROM candscore")}
    rows = [r for r in h.execute("SELECT unit, module, name, path, sha FROM cand")
            if (r[0], r[4]) not in have]
    if module_filter not in ("", "all"):
        rows = [r for r in rows if r[1] == module_filter]
    print(f"{len(rows)} candidates to score")
    outdir = TMP / "cands"
    outdir.mkdir(parents=True, exist_ok=True)
    retail_cache: dict[str, tuple] = {}

    def run(r):
        unit, module, name, path, sha = r
        key = f"{module}:{name}"
        if key not in retail_cache:
            retail = M.unit_paths(module, name)["retail"]
            retail_cache[key] = (str(retail), words(M.section_bytes(retail).get(".text", b"")))
        retail, rw = retail_cache[key]
        obj = outdir / f"{module}_{name}_{sha}.o"
        ok, log, used = M.build_like_install(Path(path), obj, compiler,
                                             M.with_module_flags(module, base_flags),
                                             Path(retail))
        if not ok:
            return (unit, sha, path, -1.0, -1, 0, 0, 0)
        try:
            cw = words(M.section_bytes(obj).get(".text", b""))
        except Exception:  # noqa: BLE001
            return (unit, sha, path, -1.0, -1, 0, 0, 0)
        sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
        edits = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal")
        pct = 100.0 * sum(1 for a, b in zip(rw, cw) if a == b) / max(len(rw), 1)
        exact = 1 if (edits == 0 and len(rw) == len(cw)) else 0
        reloc = 0
        if exact:
            reloc = 1 if M.relocations(Path(retail)) == M.relocations(obj) else 0
        return (unit, sha, path, pct, edits, len(cw), exact, reloc)

    def flush(res):
        q.executemany("INSERT OR REPLACE INTO candscore VALUES (?,?,?,?,?,?,?,?)", res)
        q.commit()

    with ThreadPoolExecutor(max_workers=jobs) as ex:
        chunk = []
        for res in ex.map(run, rows):
            chunk.append(res)
            if len(chunk) >= 500:
                flush(chunk)
                chunk = []
        if chunk:
            flush(chunk)
    q.execute("DELETE FROM candbest")
    q.execute("""INSERT INTO candbest
                 SELECT c.unit, c.pct, c.edits, c.exact, c.reloc, c.path, c.sha
                 FROM candscore c JOIN (
                     SELECT unit, max(pct) p FROM candscore GROUP BY unit) m
                 ON c.unit=m.unit AND c.pct=m.p AND c.edits = (
                     SELECT min(edits) FROM candscore d WHERE d.unit=c.unit AND d.pct=m.p)
                 GROUP BY c.unit""")
    q.commit()
    print(q.execute("SELECT count(*) FROM candbest").fetchone())
    return 0


def report(top: int) -> int:
    q = sqlite3.connect(QDB)
    print("exact + reloc-equal:")
    for unit, pct, path in q.execute("SELECT unit, pct, path FROM candbest WHERE exact=1 AND reloc=1"):
        print(f"  {unit} {pct:.2f}% {path}")
    print("exact, reloc differs:", q.execute("SELECT count(*) FROM candbest WHERE exact=1 AND reloc=0").fetchone()[0])
    print("near misses:")
    for unit, pct, ed, path in q.execute(
            "SELECT unit, pct, edits, path FROM candbest WHERE exact=0 ORDER BY pct DESC LIMIT ?", (top,)):
        print(f"  {pct:7.3f}% {ed:4d}ed {unit} {path}")
    print("no candidate:", q.execute(
        "SELECT count(*) FROM q WHERE unit NOT IN (SELECT unit FROM candbest)").fetchone()[0])
    return 0


def best(unit: str) -> int:
    q = sqlite3.connect(QDB)
    for pct, ed, ex, rl, path in q.execute(
            "SELECT pct, edits, exact, reloc, path FROM candscore WHERE unit=? "
            "ORDER BY pct DESC, edits ASC LIMIT 25", (unit,)):
        print(f"{pct:7.3f}% {ed:5d}ed exact={ex} reloc={rl} {path}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--score", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--best", default="")
    ap.add_argument("--module", default="all")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--top", type=int, default=30)
    a = ap.parse_args()
    if a.build:
        return build(a.module)
    if a.score:
        return score(a.module, a.compiler, a.flags.split(), a.jobs)
    if a.report:
        return report(a.top)
    if a.best:
        return best(a.best)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
