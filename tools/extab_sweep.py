#!/usr/bin/env python3
"""Compile every indexed candidate body against its unit and keep the byte-exact ones.

`tools/extab_recall.py` decides one unit at a time and one candidate name at a time, which is
right for a probe but wasteful for a sweep: ~57k distinct bodies are indexed for the extab
queue, and a full body x compiler x flag cross product is hours of compiles. This tool inverts
the order - one pass over every body with one compiler and one flag set, recording the text
score in a database - and only spends the wider compiler and flag space on bodies that came
close.

Two databases come in (`tools/extab_index.py` output for the bodies, the project DB for the
queue) and one comes out:

    python3 tools/extab_sweep.py --tier 1 --jobs 8 --db /var/tmp/w_extab3/sweep.db
    python3 tools/extab_sweep.py --tier 2 --jobs 8 --db /var/tmp/w_extab3/sweep.db
    python3 tools/extab_sweep.py --tier 3 --jobs 8 --db /var/tmp/w_extab3/sweep.db

Tier 1 is every body with the project's most common compiler. Tier 2 re-runs bodies that
scored >= --near with the rest of the 22 shipped compilers. Tier 3 spends the flag space
(`-O4,s`, `-opt nopeephole/nocse/nopropagation`, `-sdata 0 -sdata2 0`) on the best bodies of
each unit. Each row records the sha of the body and the exact compile line so a hit is
reproducible; `tools/extab_recall.py --from-sweep` turns the 100% rows into a manifest.
"""
from __future__ import annotations

import argparse
import hashlib
import os
import re
import shutil
import sqlite3
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import time

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
ALL_COMPILERS = sorted("GC/" + p.name for p in (ROOT / "build" / "tools" / "compilers" / "GC").iterdir())
BASE_FLAGS = ["-O4,p", "-Cpp_exceptions", "on"]
FLAGSETS = [
    ["-O4,p", "-Cpp_exceptions", "on"],
    ["-O4,s", "-Cpp_exceptions", "on"],
    ["-O3,p", "-Cpp_exceptions", "on"],
    ["-O2,p", "-Cpp_exceptions", "on"],
    ["-O4,p", "-Cpp_exceptions", "on", "-opt", "nopeephole"],
    ["-O4,p", "-Cpp_exceptions", "on", "-opt", "nocse"],
    ["-O4,p", "-Cpp_exceptions", "on", "-opt", "nopropagation"],
    ["-O4,p", "-Cpp_exceptions", "on", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-Cpp_exceptions", "on", "-inline", "off"],
    ["-O4,p", "-Cpp_exceptions", "on", "-use_lmw_stmw", "off"],
    ["-O4,p", "-Cpp_exceptions", "on", "-fp_contract", "off"],
    ["-O3,p", "-Cpp_exceptions", "on", "-fp_contract", "off"],
]
SCHEMA = """
create table if not exists body (
    sha text primary key, path text, text_pct real, size int, diff int,
    compiler text, flags text, ts real);
create table if not exists score (
    unit text, sha text, path text, compiler text, flags text,
    text_pct real, size int, rt_size int, diff int, tier int, ts real,
    primary key (unit, sha, compiler, flags));
create index if not exists score_unit on score(unit);
create index if not exists score_sha on score(sha);
"""
_OBJ = {}


TMP = Path(os.environ.get("EXTAB_TMP", "/var/tmp/w_extab3/tmp"))


def text_of(obj: Path, tag: str) -> bytes:
    TMP.mkdir(parents=True, exist_ok=True)
    out = TMP / f"x3_{tag}_{os.getpid()}.bin"
    r = M.run([str(OBJCOPY), "-O", "binary", "--only-section=.text", str(obj), str(out)])
    data = out.read_bytes() if out.is_file() else b""
    try:
        out.unlink()
    except OSError:
        pass
    return data if r.returncode == 0 else b""


def word_pct(a: bytes, b: bytes) -> tuple[float, int]:
    """Matched words / retail words, and the number of differing words."""
    n = len(b) // 4
    if not n:
        return 0.0, 0
    hit = 0
    for i in range(n):
        if i * 4 + 4 <= len(a) and a[i * 4:i * 4 + 4] == b[i * 4:i * 4 + 4]:
            hit += 1
    return 100.0 * hit / n, n - hit


def units(module: str, blockers: list[str] | None = None,
          residual: str = "") -> list[tuple[str, int, str]]:
    """The queue rows this sweep owns: (unit, bytes, blocker).

    `blockers` restates the historical extab-only filter; passing `--any-blocker`
    takes the whole residual queue, which is what a wave measuring every still-open
    unit needs. `residual` names a prior-harvest database: units it already matched
    are dropped, so the sweep only spends compiles on what is genuinely still open.
    """
    con = sqlite3.connect(DB)
    q = "select unit, bytes, blocker from queue where module=?"
    params: list = [module]
    if blockers:
        q += f" and blocker in ({','.join('?' * len(blockers))})"
        params += blockers
    rows = con.execute(q + " order by bytes", params).fetchall()
    con.close()
    if residual:
        con = sqlite3.connect(residual)
        done = {r[0] for r in con.execute("select unit from wide_hit")}
        con.close()
        rows = [r for r in rows if f"{module}:{r[0]}" not in done]
    return rows


def bodies(idx: str, module: str) -> dict[str, list[tuple[str, str]]]:
    """unit -> [(sha, path)] newest first, de-duplicated by content."""
    con = sqlite3.connect(idx)
    con.execute("attach ? as p", (str(DB),))
    rows = con.execute("""
        select k.unit, c.sha, min(c.path), min(abs(c.bytes - q.bytes))
        from key_unit k
        join p.queue q on q.module = k.module and q.unit = k.unit
             and q.module=?
        join cand c on c.key = k.key
        group by k.unit, c.sha
        order by k.unit, 4""", (module,)).fetchall()
    con.close()
    out: dict[str, list[tuple[str, str]]] = {}
    for unit, sha, path, _m in rows:
        out.setdefault(unit, []).append((sha, path))
    return out


def stage(src: Path, work: Path) -> Path:
    """Copy a candidate to a basename mwcc will actually read.

    The driver stops reading a basename after 63 characters and, at 66+, exits 0 having
    written no object, so a sweep that compiles in place records a silent non-compile for
    every long scratch name (9,834 of the duplicate-harvest bodies, 1,026 units).
    """
    if len(src.name) < 60:
        return src
    suf = ".cp" if src.suffix.lower() in (".cp", ".cpp", ".cc") else ".c"
    digest = hashlib.sha1(str(src).encode()).hexdigest()[:14]
    dst = work / "src" / f"x{digest}{suf}"
    dst.parent.mkdir(parents=True, exist_ok=True)
    if not dst.exists():
        shutil.copyfile(src, dst)
    return dst


RETAIL_DIR = Path("")


def retail_of(module: str, unit: str) -> Path:
    """The retail object this sweep measures against.

    A concurrent install re-splits `build/<ver>`, and a sweep that reads the tree while it is
    being rewritten scores against half-written objects. `--retail-dir` therefore takes a
    snapshot made before the sweep starts; without it the live tree is used.
    """
    if RETAIL_DIR:
        snap = RETAIL_DIR / f"{module}__{unit}.o"
        if snap.is_file():
            return snap
    return M.unit_paths(module, unit)["retail"]


def one(job: dict) -> list[tuple]:
    module, unit, rt_bytes, cands, compilers, flagsets, tier = (
        job["module"], job["unit"], job["rt"], job["cands"], job["compilers"],
        job["flagsets"], job["tier"])
    work = Path(job["work"])
    work.mkdir(parents=True, exist_ok=True)
    retail = retail_of(module, unit)
    rows = []
    best = -1.0
    for sha, path in cands:
        src = Path(path)
        if not src.is_file():
            continue
        src = stage(src, work)
        obj = work / f"{unit}_{sha[:10]}.o"
        broke = False
        for cc in compilers:
            if broke:
                break
            for flags in flagsets:
                ok, _log, flags = M.build_like_install(src, obj, cc, flags, retail)
                if not ok:
                    # Record the non-compile so later tiers skip the body. Tier 1 also stops
                    # here: the point of that pass is breadth of bodies, and a body that
                    # fails the project's default compiler is not worth 21 more spawns.
                    # Tier 2 is the pass where the compiler itself is the variable, so it
                    # keeps going - MWCC versions differ in which constructs they accept.
                    rows.append((unit, sha, str(src), cc, " ".join(flags), -1.0,
                                 0, len(rt_bytes), 0, tier, 0.0))
                    if tier == 1:
                        broke = True
                        break
                cand_text = text_of(obj, "c")
                pct, diff = word_pct(cand_text, rt_bytes)
                rows.append((unit, sha, str(src), cc, " ".join(flags), pct,
                             len(cand_text), len(rt_bytes), diff, tier, 0.0))
                if pct > best:
                    best = pct
                if pct == 100.0:
                    return rows
                if pct < 50.0:
                    break  # a different compiler will not rescue a wrong body
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--index", default="/var/tmp/w_extab3/index.db")
    ap.add_argument("--db", default="/var/tmp/w_extab3/sweep.db")
    ap.add_argument("--work", default="/var/tmp/w_extab3/obj")
    ap.add_argument("--retail-dir", default="",
                    help="snapshot of retail objects (<module>__<unit>.o) to score against, "
                         "so a concurrent install cannot move the target mid-sweep")
    ap.add_argument("--tier", type=int, default=1)
    ap.add_argument("--near", type=float, default=85.0)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--per-unit", type=int, default=0, help="cap bodies per unit (0=all)")
    ap.add_argument("--units", nargs="*", default=[], help="restrict to these units")
    ap.add_argument("--any-blocker", action="store_true",
                    help="sweep every open unit, not just blocker='extab'")
    ap.add_argument("--residual", default="",
                    help="prior-harvest database; units it matched are skipped")
    args = ap.parse_args(argv)

    global RETAIL_DIR
    RETAIL_DIR = Path(args.retail_dir) if args.retail_dir else Path("")
    con = sqlite3.connect(args.db)
    con.executescript(SCHEMA)
    queue = units(args.module, None if args.any_blocker else ["extab"], args.residual)
    if args.units:
        want = set(args.units)
        queue = [r for r in queue if r[0] in want]
    allb = bodies(args.index, args.module)

    jobs = []
    for unit, size, _blocker in queue:
        cands = allb.get(unit, [])
        if not cands:
            continue
        if args.per_unit:
            cands = cands[: args.per_unit]
        compilers, flagsets = [], []
        if args.tier == 1:
            compilers, flagsets = ["GC/2.6"], [BASE_FLAGS]
            # Bodies that already scored in an earlier tier are skipped.
            done = {r[0] for r in con.execute(
                "select distinct sha from score where unit=? and compiler in ('GC/2.6')",
                (unit,))}
            cands = [c for c in cands if c[0] not in done]
        elif args.tier == 2:
            near = [r for r in con.execute(
                "select sha from score where unit=? and text_pct>=? and compiler='GC/2.6'"
                " order by text_pct desc limit 6", (unit, args.near))]
            near = [r[0] for r in near]
            if not near:
                continue
            cands = [c for c in cands if c[0] in near]
            compilers = [c for c in ALL_COMPILERS if c != "GC/2.6"]
            flagsets = [BASE_FLAGS]
        else:
            near = [r[0] for r in con.execute(
                "select sha from score where unit=? and text_pct>=? order by text_pct desc"
                " limit 4", (unit, args.near))]
            if not near:
                continue
            cands = [c for c in cands if c[0] in near]
            compilers = ["GC/2.6", "GC/1.3", "GC/1.3.2"]
            flagsets = FLAGSETS[1:]
        if not cands:
            continue
        rt = text_of(retail_of(args.module, unit), f"r{unit}")
        jobs.append({"module": args.module, "unit": unit, "rt": rt, "cands": cands,
                     "compilers": compilers, "flagsets": flagsets, "tier": args.tier,
                     "work": args.work})
    if args.limit:
        jobs = jobs[: args.limit]
    print(f"tier {args.tier}: {len(jobs)} units, "
          f"{sum(len(j['cands']) for j in jobs)} bodies", flush=True)
    n = 0
    out = sqlite3.connect(args.db)
    # Compiles are serialised by the wibo lock inside match.build, so extra workers only
    # queue on it; a single process measures the same work with no fork or lock overhead.
    def emit(rows):
        nonlocal n
        for r in rows:
            out.execute("insert or replace into score values (?,?,?,?,?,?,?,?,?,?,?)",
                        r[:10] + (time.time(),))
        n += len(rows)
        out.commit()
        exact = [r for r in rows if r[5] == 100.0]
        if exact:
            r = exact[0]
            print(f"  TEXT-EXACT {r[0]} {r[2]} {r[3]} {r[4]}", flush=True)

    if args.jobs <= 1:
        for i, job in enumerate(jobs):
            emit(one(job))
            if i % 50 == 0:
                print(f"  {i}/{len(jobs)} units, {n} scores", flush=True)
    else:
        with ProcessPoolExecutor(max_workers=args.jobs) as pool:
            for rows in pool.map(one, jobs, chunksize=1):
                emit(rows)
    out.close()
    print(f"tier {args.tier}: {n} scores")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
