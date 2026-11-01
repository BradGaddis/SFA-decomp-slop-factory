#!/usr/bin/env python3
"""Re-measure prior-wave bodies that the compiler driver silently ignores.

The mwcc driver decides a file's language from its extension, and it stops reading the
basename after 63 characters. Measured on this box (GC/2.6, mwcc 1.3-3.0 alike):

    basename <= 63 chars   compiles
    basename == 64, 65     exit status 1, no object
    basename >= 66         driver warning "is not compilable source ... ignoring",
                           exit status **0**, and no object file is written

The last case is the dangerous one: a sweep that trusts the exit status records a body that
was never compiled. `tools/sweep_par.py` stores its lifts as `main__auto_fn_XXXXXXXX_text.c`
(29 chars, safe), but the duplicate-harvest scratch tree uses
`lf_auto_fn_800D2A50_text_main__auto_fn_800D2A50_text_385e638d88bbf98d.cp` (72 chars), and
9,834 of the 23,149 bodies in /var/tmp/duph/r1/work are at 64+ characters, covering 1,026
of the 1,104 main extab-queue units.

This tool copies each candidate to a short, unique name in a private scratch directory and
measures it there, so a body's score no longer depends on how long its scratch path is:

    python3 tools/shortpath_sweep.py --corpus /var/tmp/duph/r1/work --limit 40
    python3 tools/shortpath_sweep.py --corpus /var/tmp/duph/r1/work --blocker extab --jobs 8

Every row is written to the `shortpath` table of the project DB so a hit is reproducible and
a re-run does not re-measure the same body.
"""
from __future__ import annotations

import argparse
import hashlib
import os
import re
import shutil
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_shortpath")
UNIT_RE = re.compile(r"(auto_fn_[0-9A-F]{8}_text|auto_[0-9A-Za-z_]+|fn_[0-9A-F]{8})")
SCHEMA = """
create table if not exists shortpath (
  ts real, module text, unit text, src text, sha text,
  compiler text, flags text, pct real, cand_bytes int, retail_bytes int,
  diff_words int, primary key (unit, sha, compiler, flags))
"""


def stage(src: Path, slot: int) -> Path:
    """Copy a candidate to a basename short enough for the mwcc driver."""
    digest = hashlib.sha1(str(src).encode()).hexdigest()[:8]
    suffix = ".cp" if src.suffix.lower() in (".cp", ".cpp", ".cc") else ".c"
    dst = WORK / "src" / f"p{slot}_{digest}{suffix}"
    dst.parent.mkdir(parents=True, exist_ok=True)
    if not dst.exists():
        shutil.copyfile(src, dst)
    return dst


def text_of(obj: Path) -> bytes:
    return M.section_bytes(obj).get(".text", b"")


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def score(job: tuple[str, str, str, list[str]]) -> list[tuple]:
    """compile one staged candidate under every compiler/flag set, return rows"""
    module, unit, src, extra = job
    retail = M.unit_paths(module, unit)["retail"]
    rt = text_of(retail)
    rt_w = words(rt)
    path = Path(src)
    sha = hashlib.sha1(path.read_bytes()).hexdigest()[:16]
    out = []
    best = (-1.0, 0)
    for compiler, flags in COMPILERS_FLAGS:
        obj = WORK / "obj" / f"{path.stem}_{compiler.replace('/', '_')}.o"
        obj.parent.mkdir(parents=True, exist_ok=True)
        if obj.exists():
            obj.unlink()
        ok, _log = M.build(path, obj, compiler, flags + extra)
        if not ok or not obj.is_file():
            out.append((unit, str(path), sha, compiler, " ".join(flags),
                        -1.0, 0, len(rt), 0))
            continue
        cand = text_of(obj)
        cand_w = words(cand)
        diff = sum(1 for a, b in zip(cand_w, rt_w) if a != b) + abs(len(cand_w) - len(rt_w))
        pct = 0.0 if not rt_w else 100.0 * (len(rt_w) - diff) / len(rt_w)
        out.append((unit, str(path), sha, compiler, " ".join(flags),
                    pct, len(cand), len(rt), diff))
        if pct > best[0]:
            best = (pct, diff)
        if diff == 0 and len(cand) == len(rt):
            break
    return out


COMPILERS_FLAGS: list[tuple[str, list[str]]] = []


def _init(cf: list[tuple[str, list[str]]]) -> None:
    # Python 3.14 starts workers with forkserver, so a module global assigned in main()
    # is not visible in the child. Hand it over explicitly.
    global COMPILERS_FLAGS
    COMPILERS_FLAGS = cf


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--corpus", action="append", default=[])
    ap.add_argument("--module", default="main")
    ap.add_argument("--blocker", default="extab")
    ap.add_argument("--limit", type=int, default=40, help="units, smallest first")
    ap.add_argument("--min-basename", type=int, default=64)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--extra", action="append", default=["-Cpp_exceptions", "on"])
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args(argv)

    global COMPILERS_FLAGS
    COMPILERS_FLAGS = [
        ("GC/1.3", ["-O4,p", "-Cpp_exceptions", "on"]),
        ("GC/2.6", ["-O4,p", "-Cpp_exceptions", "on"]),
        ("GC/3.0a3", ["-O4,p", "-Cpp_exceptions", "on"]),
    ]

    db = sqlite3.connect(DB)
    db.executescript(SCHEMA)
    queue = {u: b for u, b in db.execute(
        "select unit, bytes from queue where module=? and blocker=? order by bytes",
        (args.module, args.blocker))}

    # index corpus: unit -> [bodies], keeping only the un-compilable long names
    bodies: dict[str, list[Path]] = {}
    for root in args.corpus:
        for p in sorted(Path(root).iterdir()):
            if not p.is_file() or p.suffix.lower() not in (".c", ".cp"):
                continue
            if len(p.name) < args.min_basename:
                continue
            m = UNIT_RE.search(p.name)
            if not m:
                continue
            u = m.group(1)
            if u in queue:
                bodies.setdefault(u, []).append(p)
    units = sorted(bodies, key=lambda u: queue[u])[: args.limit]
    if not units:
        print("no queued unit has an over-long body in the given corpus")
        return 1

    jobs = []
    slot = 0
    for u in units:
        for src in bodies[u]:
            slot += 1
            jobs.append((args.module, u, str(stage(src, slot)), args.extra))

    t0 = time.time()
    rows = []
    with ProcessPoolExecutor(max_workers=args.jobs,
                             initializer=_init, initargs=(COMPILERS_FLAGS,)) as ex:
        for chunk in ex.map(score, jobs, chunksize=1):
            rows.extend(chunk)
    ts = time.time()
    for u, src, sha, cc, fl, pct, cb, rb, dw in rows:
        db.execute("insert or replace into shortpath values (?,?,?,?,?,?,?,?,?,?,?)",
                   (ts, args.module, u, src, sha, cc, fl, pct, cb, rb, dw))
    db.commit()

    best: dict[str, tuple] = {}
    for r in rows:
        u = r[0]
        if r[5] > best.get(u, (-1.0,))[0]:
            best[u] = (r[5], r[8], r[3], r[1], r[4])
    hits = [(u, best[u]) for u in best if best[u][1] == 0 and best[u][0] == 100.0]
    if not args.quiet:
        for u in sorted(best, key=lambda u: -best[u][0])[:20]:
            pct, dw, cc, src, fl = best[u]
            print("%-32s %6.2f%%  diff=%-3d %-8s %s" % (u, pct, dw, cc, os.path.basename(src)))
    print("units=%d bodies=%d rows=%d hits=%d elapsed=%.1fs"
          % (len(units), len(jobs), len(rows), len(hits), time.time() - t0))
    for u, b in hits:
        print("HIT %s  %s  %s  %s" % (u, b[2], b[3], b[4]))
    return 0 if hits else 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
