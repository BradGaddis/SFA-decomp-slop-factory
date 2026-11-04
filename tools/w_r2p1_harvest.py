#!/usr/bin/env python3
"""Harvest prior C bodies for one wave's slice and measure them.

The /var/tmp scratch corpus holds thousands of candidate sources from earlier waves, but a
lot of them are `asm void f(){ nofralloc ... }` transcriptions that reproduce bytes without
reconstructing source. Those are filtered out here, then every remaining body is compiled
against its retail object and scored, so the wave starts from measurement instead of from a
directory listing.

    python3 tools/w_r2p1_harvest.py scan   --part /tmp/opencode/r2_part1.json --jobs 8
    python3 tools/w_r2p1_harvest.py refine --part /tmp/opencode/r2_part1.json --jobs 8
    python3 tools/w_r2p1_harvest.py top    --min 90 --limit 40

State lives in scratch/data/w_r2p1.db (table cand_score), so nothing is re-measured twice.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import json
import os
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "w_r2p1.db"
OBJ = Path("/var/tmp/w_r2p1/harvest")

SCHEMA = """
create table if not exists cand_score (
  unit text not null, src text not null, sha text not null,
  compiler text not null, flags text not null,
  pct real, size int, tsize int, reloc int, secs int, err text,
  primary key (unit, sha, compiler, flags)
);
create table if not exists cand_file (
  unit text not null, src text not null, sha text not null,
  primary key (unit, src)
);
create table if not exists recipe (
  unit text primary key, src text, sha text, compiler text, flags text,
  pct real, size int, tsize int, reloc int, secs int
);
"""


def db() -> sqlite3.Connection:
    DB.parent.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB, timeout=120)
    conn.execute("pragma journal_mode=wal")
    conn.executescript(SCHEMA)
    return conn


def sha(text: str) -> str:
    return hashlib.sha1(text.encode()).hexdigest()[:16]


def unit_sizes(part: Path) -> list[tuple[str, int]]:
    units = json.loads(part.read_text())["units"]
    conn = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=120)
    out = []
    for u in units:
        m, _, n = u.rpartition(":")
        row = conn.execute("select text_size from unit where module=? and name=?",
                           (m, n)).fetchone()
        out.append((u, row[0] if row else 0))
    out.sort(key=lambda x: x[1])
    return out


def corpus() -> dict[str, list[tuple[str, str]]]:
    """unit stem -> [(path, sha)] limited to C bodies that are not asm transcriptions."""
    units = json.loads((Path("/tmp/opencode/r2_part1.json")).read_text())["units"]
    want = {u.rpartition(":")[2] for u in units}
    found: dict[str, list[tuple[str, str]]] = {}
    seen: dict[str, set[str]] = {}
    for dirpath, dirnames, filenames in os.walk("/var/tmp"):
        depth = dirpath[len("/var/tmp"):].count("/")
        if depth > 5:
            dirnames[:] = []
            continue
        for fn in filenames:
            if not fn.endswith((".c", ".cp", ".cpp")):
                continue
            stem = fn.rsplit(".", 1)[0]
            if stem not in want:
                continue
            p = Path(dirpath) / fn
            try:
                text = p.read_text(errors="ignore")
            except OSError:
                continue
            if "nofralloc" in text or re.search(r"\basm\s+void\b", text):
                continue
            h = sha(text)
            if h in seen.setdefault(stem, set()):
                continue
            seen[stem].add(h)
            found.setdefault(stem, []).append((str(p), h))
    return found


def measure(unit: str, src: str, compiler: str, flags: list[str]) -> dict:
    try:
        return _measure(unit, src, compiler, flags)
    except Exception as exc:  # noqa: BLE001 - one bad body must not kill the sweep
        return {"unit": unit, "src": src, "sha": "0", "compiler": compiler,
                "flags": " ".join(flags), "pct": 0.0, "size": 0, "tsize": 0,
                "reloc": 0, "secs": 0, "err": f"{type(exc).__name__}: {exc}"[:160]}


def _measure(unit: str, src: str, compiler: str, flags: list[str]) -> dict:
    module, _, stem = unit.rpartition(":")
    text = Path(src).read_text(errors="ignore")
    h = sha(text)
    tag = f"{stem}__{h}__{re.sub(r'[^A-Za-z0-9]+', '_', compiler + ' '.join(flags))}"
    obj = OBJ / f"{tag}.o"
    full = M.with_module_flags(module, flags)
    ok, log = M.build(Path(src), obj, compiler, full)
    base = {"unit": unit, "src": src, "sha": h, "compiler": compiler,
            "flags": " ".join(flags)}
    if not ok:
        return {**base, "pct": 0.0, "size": 0, "tsize": 0, "reloc": 0, "secs": 0,
                "err": log.strip().splitlines()[-1][:160] if log else "compile failed"}
    r = M.score(module, stem, obj)
    tb = M.section_bytes(M.unit_paths(module, stem)["retail"])
    cb = M.section_bytes(obj)
    secs = 1 if all(cb.get(k) == v for k, v in tb.items()) else 0
    return {**base, "pct": r["pct"], "size": len(cb.get(".text", b"")),
            "tsize": len(tb.get(".text", b"")),
            "reloc": 1 if r.get("reloc_equal") else 0, "secs": secs, "err": ""}


def store(conn: sqlite3.Connection, rows: list[dict]) -> None:
    conn.executemany(
        "insert or replace into cand_score values (?,?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["src"], r["sha"], r["compiler"], r["flags"], r["pct"],
          r["size"], r["tsize"], r["reloc"], r["secs"], r["err"]) for r in rows])
    conn.commit()


def job_list(part: Path, conn: sqlite3.Connection, compilers: list[str],
             flagsets: list[list[str]]) -> list[tuple[str, str, str, str, list[str]]]:
    sizes = unit_sizes(part)
    done = {(u, s, c, f) for u, s, c, f in conn.execute(
        "select unit, sha, compiler, flags from cand_score")}
    jobs = []
    for unit, _sz in sizes:
        for s, h in db_files(conn, unit):
            for c in compilers:
                for f in flagsets:
                    if (unit, h, c, " ".join(f)) not in done:
                        jobs.append((unit, s, h, c, list(f)))
    return jobs


def db_files(conn: sqlite3.Connection, unit: str) -> list[tuple[str, str]]:
    return list(conn.execute("select src, sha from cand_file where unit=?", (unit,)))


def cmd_scan(a, conn, part) -> int:
    found = corpus()
    for unit, _sz in unit_sizes(part):
        stem = unit.rpartition(":")[2]
        for s, h in found.get(stem, []):
            conn.execute("insert or replace into cand_file values (?,?,?)", (unit, s, h))
    conn.commit()
    print(f"corpus: {sum(len(v) for v in found.values())} bodies for {len(found)} units")
    jobs = job_list(part, conn, ["GC/2.6"], [["-O4,p"]])
    print(f"scan jobs: {len(jobs)}")
    run_jobs(conn, jobs, a.jobs)
    return 0


def cmds_refine(a, conn, part) -> int:
    compilers = [c.strip() for c in a.compilers.split(",") if c.strip()] or [
        "GC/2.6", "GC/1.3", "GC/1.2.5n", "GC/1.3.2"]
    flagsets = [f.split() for f in a.flagsets.split("|")] if a.flagsets else [
        ["-O4,p"], ["-O4,p", "-opt", "nopropagation"], ["-O4,p", "-opt", "nopeephole"]]
    # take the best N bodies per unit from the scan, then try every recipe on them
    jobs = []
    for unit, _sz in unit_sizes(part):
        best = conn.execute("select max(pct) from cand_score where unit=? and err=''",
                            (unit,)).fetchone()[0] or 0.0
        if best < a.min:
            continue
        top = conn.execute(
            "select distinct sha, src from cand_score where unit=? and err='' "
            "order by pct desc limit ?", (unit, a.top)).fetchall()
        for h, s in top:
            for c in compilers:
                for f in flagsets:
                    jobs.append((unit, s, h, c, list(f)))
    print(f"refine jobs: {len(jobs)}")
    run_jobs(conn, jobs, a.jobs)
    refresh_recipes(conn)
    return 0


def run_jobs(conn, jobs, workers: int) -> None:
    OBJ.mkdir(parents=True, exist_ok=True)
    done = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as pool:
        futs = {pool.submit(measure, u, s, c, f): (u, s) for u, s, _h, c, f in jobs}
        batch = []
        for fut in concurrent.futures.as_completed(futs):
            batch.append(fut.result())
            done += 1
            if len(batch) >= 40:
                store(conn, batch)
                batch = []
                print(f"  {done}/{len(jobs)}", flush=True)
        store(conn, batch)


def refresh_recipes(conn) -> None:
    conn.execute("delete from recipe")
    for unit, in conn.execute("select distinct unit from cand_score"):
        row = conn.execute(
            "select src, sha, compiler, flags, pct, size, tsize, reloc, secs from cand_score "
            "where unit=? and err='' order by pct desc, secs desc, reloc desc limit 1",
            (unit,)).fetchone()
        if row:
            conn.execute("insert or replace into recipe values (?,?,?,?,?,?,?,?,?,?)",
                         (unit, *row))
    conn.commit()


def cmd_top(a, conn, _part) -> int:
    q = ("select unit, pct, size, tsize, reloc, secs, compiler, flags, src, sha from recipe "
         "where pct>=? order by pct desc, tsize asc limit ?")
    for row in conn.execute(q, (a.min, a.limit)):
        unit, pct, size, tsize, reloc, secs, comp, flags, src, _h = row
        print(f"{pct:7.2f} sz={size:5d}/{tsize:5d} r={reloc} s={secs} {comp:10s} "
              f"{flags:28s} {unit:28s} {src}")
    n = conn.execute("select count(*) from recipe where pct>=?", (a.min,)).fetchone()[0]
    print(f"-- {n} units >= {a.min}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["scan", "refine", "top"])
    ap.add_argument("--part", default="/tmp/opencode/r2_part1.json")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--top", type=int, default=6)
    ap.add_argument("--compilers", default="")
    ap.add_argument("--flagsets", default="")
    ap.add_argument("--min", type=float, default=99.9)
    ap.add_argument("--limit", type=int, default=60)
    a = ap.parse_args(argv)
    conn = db()
    part = Path(a.part)
    if a.cmd == "scan":
        return cmd_scan(a, conn, part)
    if a.cmd == "refine":
        return cmds_refine(a, conn, part)
    return cmd_top(a, conn, part)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
