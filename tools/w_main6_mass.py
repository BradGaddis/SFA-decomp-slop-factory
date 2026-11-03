#!/usr/bin/env python3
"""Mass-score a candidate corpus against every unmatched unit, then widen only where it pays.

The measured facts this tool exists for:

* `match.score.pct` is positional (equal words / total words), so a body that is one
  instruction out of place collapses to a small number. A stored percentage is therefore not
  a distance, and the only trustworthy filter is "compile it and look at 100".
* compiling is cheap (0.28 s serial on this host), so re-scoring a 10,000-file corpus is a
  coffee break, while reading one wrong stored number is an hour.
* the recorded (compiler, flags) of a near-miss is usually the right recipe for that unit but
  almost never the tree default, and `prepare_candidate(compiler=None)` resolves the default.
  That mismatch is why 25 units recorded at 100 % were never installed.

Stages, each widening only the units the previous stage showed to be close:

  A  every (unit, file) at the unit's own recipe (hint > registry > GC/1.3, `-O4,p`)
  B  units whose best A score is >= --flag-gate: four flag sets, best few sources
  C  units whose best B score is >= --cc-gate: the whole compiler ladder at the winning flags

    python3 tools/w_main6_mass.py --corpus build/scratch/lift --db /var/tmp/w_main6/mass.db \
        --out hits.json --jobs 4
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
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ_DB = ROOT / "scratch" / "data" / "project.db"

VARIANT = re.compile(r"\.(goto|no-switches|no-ifs|no-andor|cpp)$")

SCHEMA = """
create table if not exists w_main6_score(
  ts real, stage text, module text, unit text, src text, sha text,
  compiler text, flags text, built int, pct real, ok int, reloc int,
  extra text, sections text, first_diff int, note text,
  primary key(unit, sha, compiler, flags, stage));
create index if not exists w_main6_score_unit on w_main6_score(unit);
create table if not exists w_main6_hit(
  unit text primary key, module text, src text, sha text, compiler text, flags text,
  pct real, how text, ts real);
"""

# Flag sets are complete: prepare_candidate REPLACES the recipe with what it is given, so a set
# that names only `-Cpp_exceptions off` compiles at no -O level at all.
def flag_sets(base: list[str]) -> list[list[str]]:
    base = list(base or ["-O4,p"])
    # strip axes we are about to vary, keeping the rest of the recipe
    stripped = [f for f in base]
    for i in range(len(stripped) - 1, 0, -1):
        if stripped[i - 1] in ("-Cpp_exceptions", "-opt"):
            del stripped[i - 1:i + 1]
    return [base,
            stripped + ["-Cpp_exceptions", "off"],
            stripped + ["-opt", "noloop"],
            stripped + ["-Cpp_exceptions", "off", "-opt", "noloop"]]


def compilers() -> list[str]:
    """The GC compiler ladder actually installed in build/tools/compilers/GC."""
    d = ROOT / "build" / "tools" / "compilers" / "GC"
    if not d.is_dir():
        return []
    return [f"GC/{p.name}" for p in sorted(d.iterdir())
            if (p / "mwcceppc.exe").is_file()]


def db_units() -> dict[str, dict]:
    conn = sqlite3.connect(PROJ_DB, timeout=60)
    rows = conn.execute(
        "select name, module, text_size, data_size, functions, status from unit").fetchall()
    q = {u: bl for mod, u, b, bl in conn.execute("select module,unit,bytes,blocker from queue")}
    mw = {}
    try:
        mw = json.loads((ROOT / "config" / "GF7E01" / "unit_mw.json").read_text())
    except OSError:
        pass
    fl = {}
    try:
        fl = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text())
    except OSError:
        pass
    hint = {}
    for u, comp, flags, pct in conn.execute("select unit,compiler,flags,pct from hint"):
        hint[u] = (comp, flags)
    conn.close()
    out = {}
    for name, module, ts, ds, fn, status in rows:
        if status == "matched":
            continue
        comp, flags = mw.get(name), fl.get(name)
        if comp is None and name in hint:
            comp = hint[name][0]
        if flags is None and name in hint:
            try:
                flags = json.loads(hint[name][1])
            except (ValueError, TypeError):
                flags = None
        out[f"{module}:{name}"] = {
            "module": module, "text_size": ts, "blocker": q.get(name, "?"),
            "compiler": comp, "flags": flags,
            "base_flags": flags or ["-O4,p"],
        }
    return out


def corpus_files(corpus: list[Path]) -> dict[str, list[Path]]:
    """unit -> candidate files, from `main__<stem>[.variant].c` names."""
    out: dict[str, list[Path]] = {}
    for base in corpus:
        for p in base.rglob("*.c"):
            n = p.name
            if n.endswith(".cp") or n.endswith(".o"):
                continue
            stem = n[:-2] if n.endswith(".c") else n      # drop the .c
            m = re.match(r"^(main|[a-z0-9]+)__(.+)$", stem)
            if m:
                stem = m.group(2)
            stem = VARIANT.sub("", stem)
            if not stem:
                continue
            out.setdefault(stem, []).append(p)
    return out


def _compile(job: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    unit, src = job["unit"], job["src"]
    try:
        out = prepare_candidate(unit, src, job.get("compiler"), job.get("flags"), "")
    except Exception as exc:  # noqa: BLE001 - a candidate that throws is data
        return {**job, "built": 0, "note": f"{type(exc).__name__}: {exc}"[:200]}
    if not out.get("built"):
        tail = (out.get("error") or "").strip().splitlines()[-1:]
        return {**job, "built": 0, "note": " ".join(tail)[:200]}
    s = out.get("score") or {}
    secs = s.get("sections") or {}
    return {**job, "built": 1, "compiler_used": out.get("compiler"),
            "flags_used": out.get("flags"), "pct": s.get("pct"),
            "ok": 1 if s.get("ok") else 0, "reloc": 1 if s.get("reloc_equal") else 0,
            "extra": ",".join(s.get("extra_sections") or []),
            "sections": ",".join(f"{k}={v}" for k, v in sorted(secs.items())),
            "first_diff": s.get("first_diff"), "note": ""}


def run_stage(jobs: list[dict], workers: int, tag: str) -> list[dict]:
    if not jobs:
        return []
    t0 = time.time()
    got = []
    with ProcessPoolExecutor(max_workers=max(1, workers)) as pool:
        for i, r in enumerate(pool.map(_compile, jobs, chunksize=4), 1):
            got.append(r)
            if i % 500 == 0 or i == len(jobs):
                print(f"  {tag}: {i}/{len(jobs)} in {time.time() - t0:.0f}s "
                      f"({sum(1 for g in got if g.get('ok'))} exact)", flush=True)
    return got


def store(conn: sqlite3.Connection, rows: list[dict], stage: str) -> None:
    now = time.time()
    conn.executemany(
        "insert or replace into w_main6_score values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(now, stage, r["unit"].split(":")[0], r["unit"], r["src"], r["sha"],
          r.get("compiler_used") or r.get("compiler"), json.dumps(r.get("flags_used") or r.get("flags")),
          r.get("built", 0), r.get("pct") or 0.0, r.get("ok", 0), r.get("reloc", 0),
          r.get("extra") or "", r.get("sections") or "", r.get("first_diff") or -1,
          r.get("note") or "") for r in rows])
    conn.commit()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--corpus", action="append", required=True)
    ap.add_argument("--db", default="/var/tmp/w_main6/mass.db")
    ap.add_argument("--out", default="")
    ap.add_argument("--report", default="")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--module", default="main")
    ap.add_argument("--only", default="", help="comma list of unit stems")
    ap.add_argument("--max-bytes", type=int, default=0)
    ap.add_argument("--flag-gate", type=float, default=55.0)
    ap.add_argument("--cc-gate", type=float, default=92.0)
    ap.add_argument("--stage", default="ABC")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--max-per-unit", type=int, default=0)
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_main6/mwcctmp")
    Path(os.environ["MWCC_TMP"]).mkdir(parents=True, exist_ok=True)
    Path(a.db).parent.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(a.db, timeout=120)
    conn.executescript(SCHEMA)

    units = db_units()
    files = corpus_files([Path(c) for c in a.corpus])
    only = {s.strip() for s in a.only.split(",") if s.strip()}
    jobs = []
    covered = set()
    for stem, paths in files.items():
        unit = f"{a.module}:{stem}"
        if only and stem not in only:
            continue
        info = units.get(unit)
        if not info:
            continue
        if a.max_bytes and info["text_size"] > a.max_bytes:
            continue
        covered.add(unit)
        for p in sorted(paths):
            # skip empty stubs: a `{ }` body cannot be a 200-instruction function, and the
            # corpus carries one per function as a placeholder.
            try:
                text = p.read_text(errors="replace")
            except OSError:
                continue
            if len(text.strip()) < 40:
                continue
            sha = hashlib.sha1(text.encode()).hexdigest()[:12]
            jobs.append({"unit": unit, "src": str(p), "sha": sha,
                         "compiler": info["compiler"], "flags": info["flags"]})
    # The corpora are heavily redundant: the same body appears in lift/, in a scaffold repair and
    # in every permutation directory. One compile per (unit, content) is the whole cost model.
    seenj = set()
    uniq = []
    for j in jobs:
        k = (j["unit"], j["sha"])
        if k in seenj:
            continue
        seenj.add(k)
        uniq.append(j)
    print(f"units with a corpus body: {len(covered)}; candidates: {len(jobs)} "
          f"({len(uniq)} after content dedupe)", flush=True)
    if a.max_per_unit:
        per: dict[str, int] = {}
        capped = []
        for j in uniq:
            if per.get(j["unit"], 0) >= a.max_per_unit:
                continue
            per[j["unit"]] = per.get(j["unit"], 0) + 1
            capped.append(j)
        uniq = capped
        print(f"  capped to {len(uniq)} candidates", flush=True)
    jobs = uniq
    if a.limit:
        jobs = jobs[:a.limit]

    stages = a.stage.upper()
    results = []
    if "A" in stages:
        rows = run_stage(jobs, a.jobs, "A")
        store(conn, rows, "A")
        results.extend(rows)

    best: dict[str, dict] = {}
    for r in results:
        if not r.get("built"):
            continue
        b = best.get(r["unit"])
        if b is None or (r.get("pct") or 0) > (b.get("pct") or 0):
            best[r["unit"]] = r

    if "B" in stages:
        freeze = [r for r in results if r.get("built")]
        by_unit: dict[str, list[dict]] = {}
        for r in freeze:
            by_unit.setdefault(r["unit"], []).append(r)
        bjobs = []
        for unit, rs in by_unit.items():
            top = max((r.get("pct") or 0) for r in rs)
            if top < a.flag_gate:
                continue
            info = units[unit]
            srcs = sorted(rs, key=lambda r: -(r.get("pct") or 0))[:4]
            seen = set()
            for src_row in srcs:
                for fs in flag_sets(info["base_flags"]):
                    key = (src_row["sha"], tuple(fs))
                    if key in seen:
                        continue
                    seen.add(key)
                    bjobs.append({"unit": unit, "src": src_row["src"], "sha": src_row["sha"],
                                  "compiler": info["compiler"] or src_row.get("compiler_used"),
                                  "flags": fs})
        rows = run_stage(bjobs, a.jobs, "B")
        store(conn, rows, "B")
        results.extend(rows)
        for r in rows:
            if not r.get("built"):
                continue
            b = best.get(r["unit"])
            if b is None or (r.get("pct") or 0) > (b.get("pct") or 0):
                best[r["unit"]] = r

    if "C" in stages:
        ladder = compilers()
        cjobs = []
        for unit, b in best.items():
            if (b.get("pct") or 0) < a.cc_gate or b.get("ok"):
                continue
            flags = b.get("flags_used") or units[unit]["flags"] or ["-O4,p"]
            for comp in ladder:
                if comp == b.get("compiler_used"):
                    continue
                cjobs.append({"unit": unit, "src": b["src"], "sha": b["sha"],
                              "compiler": comp, "flags": flags})
        print(f"stage C: {len(cjobs)} compiles over {len(ladder)} compilers", flush=True)
        rows = run_stage(cjobs, a.jobs, "C")
        store(conn, rows, "C")
        results.extend(rows)
        for r in rows:
            if not r.get("built"):
                continue
            b = best.get(r["unit"])
            if b is None or (r.get("pct") or 0) > (b.get("pct") or 0):
                best[r["unit"]] = r

    hits = []
    for unit, r in sorted(best.items()):
        if r.get("ok") and r.get("reloc") and not (r.get("extra") or ""):
            hits.append({"unit": unit, "module": unit.split(":")[0], "src": r["src"],
                         "sha": r["sha"], "compiler": r.get("compiler_used"),
                         "flags": r.get("flags_used"), "pct": r.get("pct"),
                         "how": "corpus"})
            conn.execute("insert or replace into w_main6_hit values (?,?,?,?,?,?,?,?,?)",
                         (unit, unit.split(":")[0], r["src"], r["sha"],
                          r.get("compiler_used"), json.dumps(r.get("flags_used")),
                          r.get("pct"), "corpus", time.time()))
    conn.commit()
    if a.out:
        Path(a.out).write_text(json.dumps(hits, indent=1) + "\n")
    if a.report:
        rep = sorted(({"unit": u, "pct": r.get("pct"), "src": r["src"],
                       "compiler": r.get("compiler_used"), "flags": r.get("flags_used"),
                       "sections": r.get("sections"), "first_diff": r.get("first_diff")}
                      for u, r in best.items()), key=lambda x: -(x["pct"] or 0))
        Path(a.report).write_text(json.dumps(rep, indent=1) + "\n")
    print(f"w_main6_mass: {len(best)} units measured, {len(hits)} exact "
          f"-> {a.out or '(no out)'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
