#!/usr/bin/env python3
"""w_lenfirst: length-first batch scorer for a slice of units.

The wall atlas says the gate is LENGTH: a body whose `.text` is not the retail
length cannot be exact whatever its words are. So the cheap question, asked of
every candidate at once, is "what is the compiled `.text` size, and how many
words already agree". Only a candidate that reaches retail length is worth the
expensive question (relocations, sections, the post chain).

This tool answers the cheap question for a directory of candidates against a
PINNED snapshot of the retail objects, because the live tree is re-split by every
install. It never writes to the project database and never touches src/.

    python3 tools/wlf_score.py snapshot  --units slice.psv --out retail/
    python3 tools/wlf_score.py score     --dir rep/ --units slice.psv \
        --db /var/tmp/w_lenfirst/wlf.db --stage compilers
    python3 tools/wlf_score.py final     --db /var/tmp/w_lenfirst/wlf.db

`score` builds each candidate under every compiler at one flagset and records
size, matching words, first differing word. `final` re-runs the text-exact ones
through the build's post chain and reports whether they install.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import lever_sweep as LS  # noqa: E402

OBJ = Path("/var/tmp/w_lenfirst/obj")
DB = Path("/var/tmp/w_lenfirst/wlf.db")

COMPILERS = ["GC/1.0", "GC/1.2.5n", "GC/1.3", "GC/2.6", "GC/3.0a3", "GC/3.0a5"]
FS_DEFAULT = {
    "O4p": ["-O4,p"],
    "O4s": ["-O4,s"],
    "O4p_lmw": ["-O4,p", "-use_lmw_stmw", "off"],
    "O4p_nocse": ["-O4,p", "-opt", "nocse"],
    "O4p_nopeep": ["-O4,p", "-opt", "nopeephole"],
    "O4p_noprop": ["-O4,p", "-opt", "nopropagation"],
    "O4s_lmw": ["-O4,s", "-use_lmw_stmw", "off"],
    "O4p_nosched": ["-O4,p", "-schedule", "off"],
    "O4p_noinline": ["-O4,p", "-inline", "noauto"],
}

SCHEMA = """
create table if not exists wlf_score (
  unit text, src text, compiler text, fs text, built int, size int, words int,
  same int, first_diff int, retail_words int, ts real,
  primary key (unit, src, compiler, fs));
create table if not exists wlf_final (
  unit text, src text, compiler text, fs text, ok int, pct real, reloc_equal int,
  extra_sections text, sections text, post text, ts real,
  primary key (unit, src));
"""


def conn(path: Path = DB) -> sqlite3.Connection:
    path.parent.mkdir(parents=True, exist_ok=True)
    c = sqlite3.connect(path, timeout=120, isolation_level=None)
    c.executescript(SCHEMA)
    return c


def text_of(obj: Path) -> bytes | None:
    return LS.readelf_text(obj)


def snapshot(units_file: Path, outdir: Path) -> dict:
    """Pin the retail objects this wave measures against."""
    outdir.mkdir(parents=True, exist_ok=True)
    have, missing = 0, []
    for line in units_file.read_text().splitlines():
        if not line.strip():
            continue
        unit = line.split("|")[0]
        src = M.unit_paths("main", unit)["retail"]
        dst = outdir / f"{unit}.o"
        if not src.is_file():
            missing.append(unit)
            continue
        dst.write_bytes(src.read_bytes())
        have += 1
    return {"pinned": have, "missing": len(missing),
            "missing_units": missing[:20]}


def one_candidate(args) -> list[tuple]:
    """Build one (unit, src) under every compiler at one flagset."""
    unit, src, compilers, fs_name, flags, retail_text, stage_dir = args
    rows = []
    tw = [retail_text[i:i + 4] for i in range(0, len(retail_text), 4)]
    for comp in compilers:
        # The suffix is part of the key: a unit can have both a .c and a .cp
        # candidate, and two threads writing one object path corrupt each other.
        obj = stage_dir / f"{unit}{src.suffix}.{comp.replace('/', '_')}.{fs_name}.o"
        ok, log = M.build(src, obj, comp, flags)
        if not ok:
            rows.append((unit, str(src), comp, fs_name, 0, -1, 0, 0, -1,
                         len(tw), time.time()))
            continue
        cand = text_of(obj)
        if cand is None:
            rows.append((unit, str(src), comp, fs_name, 0, -1, 0, 0, -1,
                         len(tw), time.time()))
            continue
        cw = [cand[i:i + 4] for i in range(0, len(cand), 4)]
        same = sum(1 for a, b in zip(tw, cw) if a == b)
        first = next((i for i, (a, b) in enumerate(zip(tw, cw)) if a != b),
                     min(len(tw), len(cw)))
        rows.append((unit, str(src), comp, fs_name, 1, len(cand), len(cw), same,
                     first, len(tw), time.time()))
    return rows


def cmd_score(args) -> int:
    units = {}
    for line in Path(args.units).read_text().splitlines():
        if line.strip():
            u, b = line.split("|")
            units[u] = int(b)
    retail_dir = Path(args.retail)
    files = sorted(p for p in Path(args.dir).iterdir()
                   if p.suffix in (".c", ".cp"))
    if args.units_filter:
        want = {w.strip() for w in args.units_filter.split(",") if w.strip()}
        files = [p for p in files if p.stem in want]
    jobs = []
    for p in files:
        unit = p.stem
        if unit not in units:
            continue
        rt = text_of(retail_dir / f"{unit}.o")
        if rt is None:
            continue
        jobs.append((unit, p, args.compiler_list, args.fs, FS_DEFAULT[args.fs],
                     rt, Path(args.obj)))
    Path(args.obj).mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    n_rows = 0
    c = conn(Path(args.db))
    with ThreadPoolExecutor(args.jobs) as ex:
        for rows in ex.map(one_candidate, jobs):
            c.executemany("insert or replace into wlf_score values "
                          "(?,?,?,?,?,?,?,?,?,?,?)", rows)
            n_rows += len(rows)
    c.commit()
    print(f"scored {len(jobs)} candidates x {len(args.compiler_list)} compilers "
          f"({n_rows} rows) in {time.time()-t0:.1f}s")
    # Report how many reached retail length under any recipe.
    got = c.execute(
        "select count(distinct unit) from wlf_score where size = retail_words*4 "
        "and built=1").fetchone()[0]
    exact = c.execute(
        "select count(distinct unit) from wlf_score where same=retail_words "
        "and words=retail_words and built=1").fetchone()[0]
    print(f"reach retail length: {got} units; text-exact: {exact} units")
    return 0


RELOC_RE = re.compile(r"^([0-9a-fA-F]{8})\s+\S+\s+(\S+)\s+([0-9a-fA-F]{8})\s+(\S+)")


def reloc_sites(obj: Path) -> dict[int, str]:
    """offset -> relocation type, from `readelf -r`."""
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(obj)]).stdout
    sites = {}
    for line in out.splitlines():
        m = RELOC_RE.match(line.strip())
        if m:
            sites[int(m.group(1), 16)] = m.group(2)
    return sites


def cmd_shape(args) -> int:
    """Length-and-shape report: compare only the words no relocation touches.

    A fresh object and a dtk split object agree word-for-word except at relocation
    sites, where the *symbol* can differ for good reasons (a pool retarget) while the
    instruction stream is already right. Masking those sites separates "the body is
    right, the relocation is not" from "the register allocation is wrong", which is
    the question length-first work needs answered.
    """
    c = conn(Path(args.db))
    c.execute("create table if not exists wlf_shape (unit text, src text, compiler text,"
              " fs text, words int, same int, sites int, shape_ok int, reloc_score text,"
              " ts real, primary key (unit, src, compiler, fs))")
    rows = c.execute(
        "select unit, src, compiler, fs from wlf_score where built=1 and "
        "size = retail_words*4").fetchall()
    retail_dir = Path(args.retail)
    good = []
    for unit, src, comp, fs in rows:
        obj = Path(args.obj) / f"{unit}{Path(src).suffix}.{comp.replace('/', '_')}.{fs}.o"
        if not obj.is_file():
            continue
        robj = retail_dir / f"{unit}.o"
        t = text_of(robj) or b""
        k = text_of(obj) or b""
        if not t or len(t) != len(k):
            continue
        rs, cs = reloc_sites(robj), reloc_sites(obj)
        sites = set(rs) | set(cs)
        n = len(t) // 4
        same = 0
        free = 0
        for i in range(n):
            off = i * 4
            if off in sites:
                continue
            free += 1
            if t[off:off + 4] == k[off:off + 4]:
                same += 1
        # -1 means "this candidate has a relocation retail does not have" and vice versa
        reloc_mismatch = len(set(rs) ^ set(cs))
        c.execute("insert or replace into wlf_shape values (?,?,?,?,?,?,?,?,?,?)",
                  (unit, src, comp, fs, n, same, free, int(same == free),
                   f"sites_diff={reloc_mismatch}", time.time()))
        if same == free:
            good.append((unit, src, comp, fs, reloc_mismatch))
    print(f"{len(good)} of {len(rows)} length-matching candidates also have "
          f"identical non-relocated words")
    for g in sorted(good, key=lambda r: r[4]):
        print(f"  {g[0]:24s} {g[2]:10s} {g[3]:10s} reloc_sites_diff={g[4]}  {g[1]}")
    return 0


def cmd_final(args) -> int:
    """For every text-exact row, run the post chain and the full section score."""
    from handlers import lanes  # noqa: PLC0415

    c = conn(Path(args.db))
    like = getattr(args, "src_like", "") or "%"
    rows = c.execute(
        "select unit, src, compiler, fs from wlf_score where same=retail_words "
        "and words=retail_words and built=1 and src like ? "
        "group by unit order by unit", (like,)).fetchall()
    if args.units_filter:
        want = {w.strip() for w in args.units_filter.split(",") if w.strip()}
        rows = [r for r in rows if r[0] in want]
    retail_dir = Path(args.retail)
    print(f"{len(rows)} text-exact candidates to check")
    out = []
    for unit, src, comp, fs in rows:
        obj = OBJ / f"final_{unit}.o"
        ok, log = M.build(Path(src), obj, comp, FS_DEFAULT[fs])
        if not ok:
            print(f"{unit:24s} REBUILD-FAIL")
            continue
        retail = retail_dir / f"{unit}.o"
        post = lanes._apply_post(obj, retail, unit)
        score = M.score("main", unit, obj, retail=retail)
        c.execute("insert or replace into wlf_final values (?,?,?,?,?,?,?,?,?,?,?)",
                  (unit, src, comp, fs, int(bool(score.get("ok"))),
                   score.get("pct"), int(bool(score.get("reloc_equal"))),
                   str(score.get("extra_sections")), json.dumps(score.get("sections")),
                   ",".join(post), time.time()))
        out.append((unit, src, comp, fs, score))
        flag = "OK  " if score.get("ok") else "    "
        print(f"{flag}{unit:24s} {comp:10s} {fs:10s} {score.get('pct')}% "
              f"reloc={score.get('reloc_equal')} extra={score.get('extra_sections')}")
    c.commit()
    good = [o for o in out if o[4].get("ok")]
    print(f"\n{len(good)} installable of {len(out)} text-exact")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=("snapshot", "score", "final", "shape"))
    ap.add_argument("--units", default="/var/tmp/w_lenfirst/slice.psv")
    ap.add_argument("--units-filter", default="")
    ap.add_argument("--dir", default="/var/tmp/w_lenfirst/rep")
    ap.add_argument("--out", default="/var/tmp/w_lenfirst/retail")
    ap.add_argument("--retail", default="/var/tmp/w_lenfirst/retail")
    ap.add_argument("--obj", default="/var/tmp/w_lenfirst/obj")
    ap.add_argument("--db", default=str(DB))
    ap.add_argument("--stage", default="compilers")
    ap.add_argument("--src-like", default="")
    ap.add_argument("--fs", default="O4p")
    ap.add_argument("--compilers", default="")
    ap.add_argument("--jobs", type=int, default=12)
    args = ap.parse_args(argv)
    args.compiler_list = ([c.strip() for c in args.compilers.split(",")]
                          if args.compilers else COMPILERS)
    if args.cmd == "snapshot":
        print(json.dumps(snapshot(Path(args.units), Path(args.out)), indent=1))
        return 0
    if args.cmd == "score":
        return cmd_score(args)
    if args.cmd == "shape":
        return cmd_shape(args)
    return cmd_final(args)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
