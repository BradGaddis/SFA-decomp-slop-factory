#!/usr/bin/env python3
"""Compile every source on disk whose name matches an unmatched unit and score it.

The object join can only see sources whose object survived. A wave that wrote a
correct source and then lost its object (temp directory cleaned, object
overwritten by the next variant, run killed) is invisible to it. This pass closes
that gap from the other side: for each unmatched unit take the sources on this
host whose stem names the unit, compile them with the *module's* recipe, and keep
whatever is exact.

It matters most for the REL modules, whose recorded percentages were measured
before `-sdata 0 -sdata2 0` was applied: a correct REL source can be sitting in a
wave directory recorded as 1 % and it is only a re-measure away from installable.

    python3 tools/w_corpus_srcjoin.py --module m8 --module m9 --jobs 4
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sqlite3
import sys
import time
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists srcjoin(
  unit text, module text, src text, srcsha text, compiler text, flags text, pct real,
  reloc_equal int, extra_sections text, ok int, error text, ts real,
  primary key(unit, srcsha, compiler, flags));
create table if not exists srcjoin_tried(unit text, srcsha text, primary key(unit, srcsha));
"""


def ladder(module: str, retail: Path) -> list[tuple[str, list[str]]]:
    import match as M  # noqa: PLC0415
    base = M.default_flags(module)
    has_extab = " extab " in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW",
                                    str(retail)]).stdout
    exc = ["-Cpp_exceptions", "on"] if has_extab else []
    out = [
        ("GC/1.3", ["-O4,p", *base, *exc]),
        ("GC/1.2.5n", ["-O4,p", *base, *exc]),
    ]
    if module in ("mbg0", "mbg1", "mbg2", "mb05", "mb01a", "mb01b", "mb02", "mb10a"):
        out.append(("GC/1.3", ["-O4,p", *base, "-func_align", "8", *exc]))
        out.append(("GC/1.3", ["-O4,s", *base, *exc]))
    return out


def one(job: tuple[str, str, str, str]):
    unit, src, sha, work = job
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    module, name = unit.split(":", 1)
    retail = M.unit_paths(module, name)["retail"]
    results = []
    for comp, flags in ladder(module, retail):
        try:
            out = prepare_candidate(unit, src, comp, flags)
        except Exception as exc:  # noqa: BLE001
            results.append((unit, module, src, sha, comp, ",".join(flags), None, None,
                            None, 0, f"{type(exc).__name__}: {exc}"[:200], time.time()))
            continue
        if not out.get("built"):
            results.append((unit, module, src, sha, comp, ",".join(flags), None, None, None,
                            0, (out.get("error") or "")[-200:], time.time()))
            continue
        sc = out["score"]
        results.append((unit, module, src, sha, comp, ",".join(flags), sc.get("pct"),
                        int(bool(sc.get("reloc_equal"))),
                        json.dumps(sc.get("extra_sections")), 1 if sc.get("ok") else 0,
                        "", time.time()))
        if sc.get("ok"):
            break
    return results


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", action="append", default=[])
    ap.add_argument("--srcidx", default="/var/tmp/w_corpus/cand.db")
    ap.add_argument("--out", default="/var/tmp/w_corpus/srcjoin.db")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--max-src", type=int, default=6)
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    where = ["status!='matched'"]
    args: list = []
    if a.module:
        where.append(f"module in ({','.join('?' * len(a.module))})")
        args.extend(a.module)
    units = conn.execute(f"select module, name from unit where {' and '.join(where)}",
                         args).fetchall()
    idx = sqlite3.connect(a.srcidx)
    by_stem: dict[str, list[str]] = defaultdict(list)
    for stem, path in idx.execute("select stem, path from srcidx"):
        by_stem[stem].append(path)
    print(f"{len(units)} unmatched units, {len(by_stem)} source stems", flush=True)
    out = sqlite3.connect(a.out)
    out.executescript(SCHEMA)
    done = {(u, s) for u, s in out.execute("select unit, srcsha from srcjoin_tried")}
    jobs = []
    picked = 0
    for module, name in units:
        unit = f"{module}:{name}"
        cands: list[str] = []
        for stem in (name, f"{module}_{name}", f"main__{name}", f"{module}__{name}"):
            cands.extend(by_stem.get(stem, []))
        if not cands:
            # `auto_03_8001C51C_text` units keep their address in the source name
            m = re.search(r"([0-9A-Fa-f]{8})", name)
            if m:
                for stem, paths in by_stem.items():
                    if m.group(1).lower() in stem.lower() and stem.count("_") <= 4:
                        cands.extend(paths)
        seen_sha = set()
        n = 0
        for src in cands:
            if n >= a.max_src:
                break
            try:
                sha = hashlib.sha1(Path(src).read_bytes()).hexdigest()[:12]
            except OSError:
                continue
            if sha in seen_sha or (unit, sha) in done:
                continue
            seen_sha.add(sha)
            jobs.append((unit, src, sha, ""))
            n += 1
        if n:
            picked += 1
    if a.limit:
        jobs = jobs[:a.limit]
    print(f"{len(jobs)} (unit, source) pairs over {picked} units", flush=True)
    t0 = time.time()
    hits: set[str] = set()
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            for r in res:
                out.execute("insert or replace into srcjoin values (?,?,?,?,?,?,?,?,?,?,?,?)", r)
            out.execute("insert or ignore into srcjoin_tried values (?,?)", (res[0][0], res[0][3]))
            if any(r[9] for r in res):
                hits.add(res[0][0])
                print(f"  HIT {res[0][0]} ({res[0][2]})", flush=True)
            out.commit()
            if len(hits) and len(done) % 50 == 0:
                pass
    print(f"done in {time.time()-t0:.0f}s, {len(hits)} exact units")
    out.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
