#!/usr/bin/env python3
"""w_bulk_small_pull: re-measure *every* body the tree already holds for a band unit.

`w_cand_src` is one of a dozen places this project has stored a candidate body: the tu lane
puts its best body in `needstu.body`, the shape-mutation lane in `w_tool3_mutate.src`, the
mbg lane in `w_mbsmall_work.src`, and there are per-wave directories under `scratch/work/`
named after the unit stem. A triage that reads only `w_cand_src` therefore reports a unit as
"best 36 %" while a better body for the same unit is already sitting in another table - which
is exactly what happened to `main:fn_801E9F3C` (36 % vs 97.6 % in `needstu`).

This tool gathers all of them, measures each under its own recipe and the unit's registered
recipe, and writes the winners into `w_bulk_small` plus the lane manifest.

    python3 tools/w_bulk_small_pull.py --jobs 10 [--max-bytes 256] [--limit N]
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_bulk_small"
PULL = WORK / "pull"
MANIFEST = WORK / "manifest.json"

# (table, unit expr, source expr, compiler expr, flags expr, kind)
SOURCES = [
    ("needstu", "module||':'||unit", "body", "compiler", "flags", "text"),
    ("w_tool3_mutate", "unit", "src", "compiler", "flags", "path"),
    ("w_mbsmall_work", "unit", "src", "compiler", "flags", "path"),
    ("w_small3_cand", "unit", "path", "compiler", "flags", "path"),
]


_FILES: dict[str, list[Path]] = {}


def build_file_index(stems: set[str]) -> None:
    """One pass over the prior waves' output trees, not one glob per unit.

    /var/tmp holds 176 wave directories and hundreds of thousands of candidate files; a
    per-unit glob over that is minutes per unit. One walk that only keeps names starting with
    a band stem costs a single pass and answers every unit.
    """
    roots = [(ROOT / "scratch" / "work", 4), (Path("/var/tmp"), 3)]
    for root, maxdepth in roots:
        if not root.is_dir():
            continue
        base_depth = len(root.parts)
        for dirpath, dirnames, filenames in os.walk(root):
            if len(Path(dirpath).parts) - base_depth >= maxdepth:
                dirnames[:] = []
            for fn in filenames:
                if not (fn.endswith(".c") or fn.endswith(".cp") or fn.endswith(".cpp")):
                    continue
                name = fn
                for suf in (".c", ".cp", ".cpp"):
                    if name.endswith(suf):
                        name = name[: -len(suf)]
                        break
                for s in stems:
                    if name == s or name.startswith(s + "_") or name.startswith(s + "."):
                        _FILES.setdefault(s, []).append(Path(dirpath) / fn)
                        break


def gather(unit: str) -> list[dict]:
    out: list[dict] = []
    c = sqlite3.connect(DB, timeout=120)
    for table, uexpr, sexpr, cexpr, fexpr, kind in SOURCES:
        try:
            rows = list(c.execute(
                f"select {sexpr}, {cexpr}, {fexpr} from {table} where {uexpr}=? "
                f"and {sexpr} is not null and {sexpr} != ''", (unit,)))
        except sqlite3.Error:
            continue
        for src, comp, flags in rows:
            if src is None:
                continue
            # Several tables store a *path* in their source column even where others store the
            # text (`needstu.body` is e.g. /var/tmp/w_finish/src/fn_801E9F3C.c). Reading the
            # path as text measured a unit at 0 % and hid a 97.6 % body.
            looks_path = "\n" not in str(src) and Path(str(src)).is_file()
            if kind == "path" or looks_path:
                if not Path(str(src)).is_file():
                    continue
                out.append({"path": Path(str(src)), "compiler": comp or "",
                            "flags": (flags or "").strip("[]").replace('"', "").replace(",", ""),
                            "key": f"{table}"})
            else:
                out.append({"text": str(src), "compiler": comp or "",
                            "flags": (flags or "").strip("[]").replace('"', "").replace(",", ""),
                            "key": f"{table}"})
    c.close()
    stem = unit.rpartition(":")[2]
    for p in _FILES.get(stem, []):
        if p.is_file() and p.stat().st_size < 30000:
            out.append({"path": p, "compiler": "", "flags": "", "key": "file"})
    return out


def _one(job) -> dict:
    unit, body, idx = job
    import w_bulk_small as B
    import w_small2_registry as R
    p = PULL / (unit.replace(":", "__") + f"-{idx}" + (body.get("suffix") or ".c"))
    p.parent.mkdir(parents=True, exist_ok=True)
    if "text" in body:
        p.write_text(body["text"])
    else:
        p.write_text(body["path"].read_text(errors="replace"))
    comp, flags = R.home(unit)
    best = None
    tries = [(comp, list(flags))]
    if body.get("compiler"):
        try:
            from unit_sections import parse_flags
            tries.append((body["compiler"], parse_flags(body["flags"] or "-O4,p")))
        except Exception:  # noqa: BLE001
            pass
    for comp, flags in tries:
        try:
            r = B.measure(unit, p, comp, flags, obj_tag=f"pull{idx}")
        except Exception as exc:  # noqa: BLE001
            r = {"unit": unit, "error": f"{type(exc).__name__}: {exc}", "sig": "ERR",
                 "installable": False, "text_pct": 0.0, "compiler": comp, "flags": flags}
        r["src_key"] = f"{body['key']}:{idx}"
        r["src_text"] = p.read_text(errors="replace")
        B._store([r], r["src_key"], unit.rpartition(":")[0], 0)
        if best is None or (r.get("installable"), r.get("text_pct") or 0) > \
                (best.get("installable"), best.get("text_pct") or 0):
            best = r
        if r.get("installable"):
            break
    best["src_path"] = str(p)
    return best


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--max-bytes", type=int, default=256)
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args()
    c = sqlite3.connect(DB, timeout=120)
    units = [f"{m}:{u}" for m, u in c.execute(
        "select module, unit from queue where bytes<=? order by bytes, unit", (a.max_bytes,))]
    c.close()
    if a.limit:
        units = units[: a.limit]
    stems = {u.rpartition(":")[2] for u in units}
    print(f"pull: indexing prior-wave files for {len(stems)} stem(s)...", flush=True)
    build_file_index(stems)
    print(f"pull: {sum(len(v) for v in _FILES.values())} file(s) indexed", flush=True)
    jobs = []
    for u in units:
        for i, b in enumerate(gather(u)):
            jobs.append((u, b, i))
    if not jobs:
        print("pull: no stored bodies found")
        return 0
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.makedirs(os.environ["MWCC_TMP"], exist_ok=True)
    print(f"pull: {len(jobs)} body(ies) over {len(units)} unit(s), jobs={a.jobs}", flush=True)
    from concurrent.futures import ProcessPoolExecutor
    t0 = time.time()
    winners = {}
    batch = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for i, r in enumerate(pool.map(_one, jobs, chunksize=1), 1):
            batch.append(r)
            if len(batch) >= 25:
                batch.clear()
            if r.get("installable"):
                winners[r["unit"]] = r
                print(f"  EXACT {r['unit']}  {r['compiler']} {' '.join(r['flags'])}  "
                      f"({r['src_key']})", flush=True)
            if i % 200 == 0:
                print(f"  {i}/{len(jobs)} {time.time() - t0:.0f}s exact={len(winners)}",
                      flush=True)
    print(f"done {time.time() - t0:.0f}s  exact={len(winners)}")
    if winners:
        old = []
        if MANIFEST.is_file():
            try:
                old = json.loads(MANIFEST.read_text())
            except ValueError:
                old = []
        have = {e["unit"] for e in old}
        for u, r in winners.items():
            if u in have:
                continue
            old.append({"unit": u, "module": u.rpartition(":")[0], "src": r["src_path"],
                        "compiler": r["compiler"], "flags": list(r["flags"])})
        MANIFEST.write_text(json.dumps(old, indent=1) + "\n")
        print(f"manifest: {len(old)} entr(ies) at {MANIFEST}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
