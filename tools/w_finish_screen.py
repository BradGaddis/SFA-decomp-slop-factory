#!/usr/bin/env python3
"""Score every `w_cand_src` body for an open unit, in parallel, and rank the residual.

The pool already contains ~1,000 bodies harvested by earlier waves; what it never carried
was a *current* measurement, because the tree is re-split by every install and a `pct`
column written three waves ago can be a different tree. This tool re-measures a body
against the retail object that exists now, under the recipe the pool stored for it, and
records the residual class (`bad` words, first differing offset, the diverging instructions)
so the next step is a decision instead of a re-derivation.

    python3 tools/w_finish_screen.py --min-pct 50 --workers 8
    python3 tools/w_finish_screen.py --unit main:fn_8017D290 --show
    python3 tools/w_finish_screen.py --table          # ranked result of the last pass

Rows go to `w_finish_measure`, keyed by (unit, compiler, flags, sha1(src)) so a re-run of
the same recipe is a cache hit and costs nothing.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sqlite3
import sys
import time
import traceback
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_finish"
SRC = WORK / "src"
OBJ = WORK / "obj"

SCHEMA = """
create table if not exists w_finish_measure (
  unit text, compiler text, flags text, sha1 text, suffix text,
  pct real, words int, bad int, first_diff int, ok int,
  resid text, note text, ts real,
  primary key (unit, compiler, flags, sha1));
create table if not exists w_finish_ledger (
  unit text, bytes int, pct_before real, pct_after real,
  compiler text, flags text, verdict text, note text, ts real);
create table if not exists w_finish_tool (
  tool text, command_exactly_as_run text, input text, expected text, observed text,
  why_it_matters text, workaround_you_used text, units_blocked int, bytes_blocked int,
  severity text, ts real)
"""


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    return c


def _sha(text: str) -> str:
    return hashlib.sha1(text.encode()).hexdigest()


def split_flags(text: str) -> list[str]:
    """Pool recipes are written both `-O4,p -sdata 0` and `-O4,p,-sdata,0`.

    Splitting on whitespace alone handed mwcc one token `-O4,p,-sdata,0,-sdata2,0`, which it
    rejects with `Errors caused tool to abort.`; splitting on every comma broke `-O4,p` into
    `-O4` and a bogus input file `p` ("Specified file 'p' not found"). A comma is an argv
    separator only when the piece after it is itself an option or an option's *value*, never
    when it is the sub-option of `-O`/`-proc`.
    """
    out: list[str] = []
    for tok in (text or "").split():
        parts = tok.split(",")
        if not any(p.startswith("-") for p in parts[1:]):
            # `-O4,p`, `-opt speed,level=4,...`: the commas belong to one option.
            out.append(tok)
            continue
        cur = parts[0]
        for piece in parts[1:]:
            if piece.startswith("-"):
                out.append(cur)
                cur = piece
            elif cur in ("-O4", "-O3", "-O2", "-O1", "-O0"):
                cur += "," + piece
            else:
                out.append(cur)
                cur = piece
        out.append(cur)
    return [t for t in out if t]


# ------------------------------------------------------------------ pool selection
def open_pool(c: sqlite3.Connection, min_pct: float, include_off: bool) -> list[dict]:
    """Best body per open unit, best first.

    `-opt off` is excluded by default: a body that only reads 100 % with optimisation off is
    an asm transcription, and the installer refuses those (`asm block(s) ... not
    allow-listed`). Filtering it here saves every downstream step a wasted compile.
    """
    q = {(m, u) for m, u in c.execute("select module, unit from queue")}
    rows = c.execute(
        "select unit, src, compiler, flags, pct, suffix from w_cand_src order by pct desc").fetchall()
    seen: set[str] = set()
    out = []
    for unit, src, comp, flags, pct, suffix in rows:
        if unit in seen:
            continue
        mod, _, name = unit.partition(":")
        if (mod, name) not in q:
            continue
        if not include_off and "opt off" in (flags or ""):
            continue
        seen.add(unit)
        if pct < min_pct:
            continue
        out.append({"unit": unit, "src": src, "compiler": comp, "flags": flags,
                    "pct": pct, "suffix": suffix, "sha1": _sha(src)})
    out.sort(key=lambda r: -r["pct"])
    return out


# ------------------------------------------------------------------ one measurement
def measure(job: dict) -> dict:
    """Compile one body the way the installer would and score it.

    Every worker gets its own TMPDIR (`MWCC_TMP`) - wibo collides on a shared one and
    returns an empty-object build failure for a body that compiles exactly on its own.
    """
    import match as M  # noqa: PLC0415

    mod, _, name = job["unit"].partition(":") if ":" in job["unit"] else ("main", "", job["unit"])
    res = dict(job)
    res.update({"ok": 0, "pct_now": 0.0, "words": 0, "bad": 0, "first_diff": -1,
                "resid": "", "note": ""})
    try:
        src = SRC / (name + (job["suffix"] or ".c"))
        src.parent.mkdir(parents=True, exist_ok=True)
        if not src.is_file() or src.read_text(errors="replace") != job["src"]:
            src.write_text(job["src"])
        obj = OBJ / f"{mod}__{name}__{_sha((job['compiler'] or '') + '|' + (job['flags'] or ''))[:8]}.o"
        retail = M.unit_paths(mod, name)["retail"]
        flags = M.with_module_flags(mod, split_flags(job["flags"]))
        t0 = time.time()
        ok, log, used = M.build_like_install(src, obj, job["compiler"], flags, retail)
        res["compile_s"] = round(time.time() - t0, 3)
        res["used_flags"] = " ".join(used)
        if not ok:
            res["note"] = "compile: " + log.strip().splitlines()[-1][:200] if log.strip() else "compile failed"
            # A body that does not compile has no residual to rank: rank it last, not first.
            res["bad"] = 10 ** 6
            return res
        r = M.score(mod, name, obj)
        res["pct_now"] = r["pct"]
        res["sections"] = {k: v for k, v in r["sections"].items() if v != "ok"}
        # Residual: which words, and in which instruction.
        tb = M.section_bytes(retail).get(".text", b"")
        cb = M.section_bytes(obj).get(".text", b"")
        words = min(len(tb), len(cb)) // 4
        bad = [i for i in range(words) if tb[i * 4:i * 4 + 4] != cb[i * 4:i * 4 + 4]]
        res["words"] = len(tb) // 4
        res["bad"] = len(bad) + abs(len(tb) // 4 - len(cb) // 4)
        res["first_diff"] = bad[0] * 4 if bad else -1
        res["ok"] = int(r["ok"])
        if bad:
            import insn_diff  # noqa: PLC0415
            ta, ca = insn_diff.instructions(retail), insn_diff.instructions(obj)
            lim = min(len(ta), len(ca))
            rows = [{"i": i, "retail": ta[i] if i < lim else "",
                     "candidate": ca[i] if i < lim else ""}
                    for i in bad[:24]]
            res["resid"] = json.dumps(rows)
        res["note"] = "text %.2f" % r["pct"]
    except Exception:  # noqa: BLE001 - one bad body must not kill the sweep
        res["note"] = "exception: " + traceback.format_exc().strip().splitlines()[-1][:200]
        res["bad"] = 10 ** 6
    return res


def record(c: sqlite3.Connection, res: dict) -> None:
    c.execute(
        "insert or replace into w_finish_measure(unit,compiler,flags,sha1,suffix,pct,words,bad,"
        "first_diff,ok,resid,note,ts) values(?,?,?,?,?,?,?,?,?,?,?,?,?)",
        (res["unit"], res["compiler"], res.get("used_flags") or res["flags"], res["sha1"],
         res["suffix"], res["pct_now"], res["words"], res["bad"], res["first_diff"],
         res["ok"], res["resid"], res["note"], time.time()))
    c.commit()


# ------------------------------------------------------------------ reporting
def table(c: sqlite3.Connection, limit: int) -> None:
    rows = c.execute(
        "select unit, compiler, pct, bad, words, first_diff, ok from w_finish_measure "
        "order by ok desc, bad asc, pct desc limit ?", (limit,)).fetchall()
    for unit, comp, pct, bad, words, fd, ok in rows:
        print(f"{unit:40s} {comp:11s} pct={pct:6.2f} bad={bad:4d}/{words:4d} "
              f"first=0x{max(fd,0):05x} ok={ok}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=0.0)
    ap.add_argument("--workers", type=int, default=8)
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--include-off", action="store_true")
    ap.add_argument("--table", action="store_true")
    ap.add_argument("--show", type=int, default=0)
    ap.add_argument("--table-limit", type=int, default=60)
    a = ap.parse_args(argv)

    c = conn()
    if a.table:
        table(c, a.table_limit)
        return 0
    jobs = open_pool(c, a.min_pct, a.include_off)
    if a.unit:
        want = set(a.unit)
        jobs = [j for j in jobs if j["unit"] in want]
        # a unit outside the open queue (already installed) is not a job
        for u in sorted(want - {j["unit"] for j in jobs}):
            print(f"skip {u}: not in pool or not open", file=sys.stderr)
    if a.limit:
        jobs = jobs[:a.limit]
    if not jobs:
        print("no jobs")
        return 1
    if a.show:
        for j in jobs[:a.show]:
            print(j["unit"], j["compiler"], j["flags"], j["pct"])
        return 0

    os.environ["MWCC_TMP"] = str(WORK / "tmp")
    (WORK / "tmp").mkdir(parents=True, exist_ok=True)
    SRC.mkdir(parents=True, exist_ok=True)
    OBJ.mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    done = 0
    with ProcessPoolExecutor(max_workers=a.workers) as ex:
        futs = [ex.submit(measure, j) for j in jobs]
        for f in as_completed(futs):
            res = f.result()
            record(c, res)
            done += 1
            if res["ok"] or res["bad"] <= 8:
                print(f"[{done}/{len(jobs)}] {res['unit']:38s} pct={res['pct_now']:6.2f} "
                      f"bad={res['bad']:3d} {res['note'][:60]}", flush=True)
    print(f"measured {done} in {time.time() - t0:.1f}s")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
