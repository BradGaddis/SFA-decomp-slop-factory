#!/usr/bin/env python3
"""w_bulk_small: measure the whole <=256 B open band in batches and cluster residuals.

The band cannot be closed one body at a time at the rate it needs; the unit of work is a
*cluster*, so the first thing this tool does is measure every open unit in the band and give
each residual a comparable signature. A cluster is the set of units whose residual starts with
the same edit shape (the first differing instruction pair), because one construct changes one
shape.

    python3 tools/w_bulk_small.py triage [--max-bytes 256] [--jobs 8]
    python3 tools/w_bulk_small.py try <unit> <src> [--compiler GC/1.3] [--flags -O4,p]
    python3 tools/w_bulk_small.py align <unit> <src> [--compiler ...] [--flags ...]
    python3 tools/w_bulk_small.py report [--clusters 40]

Tables (all in scratch/data/project.db):

    w_bulk_small        one row per measured (unit, source); `sig` is the cluster key
    w_bulk_small_tool   tool defects met while doing the work

The `triage` step is idempotent: it takes the best stored body it can find for each unit
(w_cand_src, the smallband lane, w_small3_cand, w_mbsmall_work, ...) and re-measures it with
the unit's registered recipe first, then with the alternate recipes in ALT_RECIPES. It stores
every attempt, so a later sweep can pick up from where this one stopped.
"""
from __future__ import annotations

import argparse
import io
import json
import os
import re
import sqlite3
import sys
import time
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_bulk_small"

SCHEMA = """
create table if not exists w_bulk_small (
  unit text not null, src_key text not null, module text, bytes int,
  compiler text, flags text, pass int not null default 0,
  text_pct real, words int, retail_words int, cand_words int,
  sig text, first_diff text, edits text, ts real,
  seq_ratio real default 0, shape_ratio real default 0, bag_ratio real default 0,
  seq_residual text default '', src_text text default '',
  primary key (unit, src_key));
create table if not exists w_bulk_small_tool (
  ts real, tool text, command text, expected text, observed text, note text);
create index if not exists w_bulk_small_unit on w_bulk_small(unit, pass desc, text_pct desc);
"""

ALT_RECIPES = [
    ("GC/2.6", ["-O4,p"]),
    ("GC/1.3", ["-O4,p"]),
    ("GC/1.2.5n", ["-O4,p"]),
    ("GC/1.3", ["-O1,p"]),
]


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    return c


def registered(unit: str) -> tuple[str, list[str]]:
    """The recipe the build will use for this unit (unit_mw.json / unit_flags.json)."""
    import w_small2_registry as R
    try:
        comp, flags = R.home(unit)
    except Exception:  # noqa: BLE001 - fall back to the default when the registry has no row
        comp, flags = "GC/2.6", ["-O4,p"]
    return comp, list(flags)


def stored_bodies(unit: str) -> list[dict]:
    """Every candidate body already stored for this unit, best percentage first.

    `w_cand_src.src` holds the *text*, not a path; a caller that treats it as a path gets
    FileNotFoundError on the first line of C.
    """
    out: list[dict] = []
    c = sqlite3.connect(DB, timeout=120)
    for (src, comp, flags, pct, suffix) in c.execute(
            "select src, compiler, flags, pct, suffix from w_cand_src where unit=? "
            "order by pct desc limit 6", (unit,)):
        out.append({"text": src, "compiler": comp or "", "flags": flags or "",
                    "pct": pct, "suffix": suffix or ".c", "key": f"cand:{pct:.2f}"})
    c.close()
    return out


def _sig(d: dict) -> tuple[str, str, str]:
    """Cluster signature: the first differing instruction pair, normalised to opcodes.

    Two units are in the same cluster when their first divergence is the same edit shape.
    Operands are stripped because the whole point is that one construct fixes the *shape*;
    a cluster that only shares an operand name is not a cluster.
    """
    if d.get("installable"):
        return "PASS", "", ""
    if not d.get("size_match") and d.get("candidate_bytes", 0) != d.get("retail_bytes", 0):
        return f"SIZE {d['candidate_bytes'] - d['retail_bytes']:+d}", "", ""
    rows = d.get("first_differences") or []
    if not rows:
        return "RELOC", "", ""
    def op(s: str) -> str:
        parts = s.split()
        return parts[0] if parts else "?"
    r0 = rows[0]
    sig = f"{op(r0['retail'])}|{op(r0['candidate'])}"
    first = f"{r0['offset']} retail={r0['retail']} cand={r0['candidate']}"
    return sig, first, d.get("detail", "")


def measure(unit: str, src_path: Path, compiler: str, flags: list[str],
            obj_tag: str = "") -> dict:
    """Compile one source for one unit and return a structured residual.

    `obj_tag` keeps two concurrent measurements of the *same* unit from writing the same
    object: two candidate bodies measured in parallel otherwise race on one path and read
    e.g. `FileNotFoundError: build/scratch/match/main__fn_X.o`, a tool defect that looks
    exactly like a compile failure.
    """
    import insn_diff
    import match as M
    src_path = Path(src_path)
    module, _, stem = unit.rpartition(":")
    paths = M.unit_paths(module, stem)
    obj = Path(paths["obj"])
    if obj_tag:
        obj = obj.with_name(obj.stem + "-" + obj_tag + obj.suffix)
        paths = dict(paths, obj=obj)
    last = ""
    for attempt in range(2):
        ok, log = M.build(src_path, Path(paths["obj"]), compiler, flags)
        if not ok:
            last = log[-600:]
            continue
        if Path(paths["obj"]).is_file():
            break
        last = f"compiler returned success but wrote no object (attempt {attempt + 1})"
    else:
        return {"unit": unit, "error": last, "compiler": compiler, "flags": flags,
                "installable": False, "sig": "COMPILE", "text_pct": 0.0}
    try:
        d = insn_diff.diff(paths["obj"], paths["retail"], 40)
        try:
            al = insn_diff.align(Path(paths["obj"]), Path(paths["retail"]), context=1)
        except Exception:  # noqa: BLE001 - alignment is diagnostic only
            al = ""
        try:
            import insn_seq
            sq = insn_seq.compare(Path(paths["obj"]), Path(paths["retail"]))
        except Exception:  # noqa: BLE001
            sq = {}
    except Exception as exc:  # noqa: BLE001 - a read failure is a measurement, not a crash
        return {"unit": unit, "error": f"{type(exc).__name__}: {exc}", "compiler": compiler,
                "flags": flags, "installable": False, "sig": "READFAIL", "text_pct": 0.0}
    sig, first, _ = _sig(d)
    return {"unit": unit, "compiler": compiler, "flags": flags,
            "installable": bool(d["installable"]), "text_pct": d["text_pct"],
            "sig": sig, "first_diff": first, "edits": al[-4000:],
            "retail_words": d["retail_bytes"] // 4, "cand_words": d["candidate_bytes"] // 4,
            "difference_count": d["difference_count"], "error": "",
            "seq_ratio": sq.get("seq_ratio", 0.0), "shape_ratio": sq.get("shape_ratio", 0.0),
            "bag_ratio": sq.get("bag_ratio", 0.0), "seq_residual": sq.get("residual", "")}


def _store(rows: list[dict], src_key: str, module: str, bytes_: int) -> None:
    c = conn()
    now = time.time()
    c.executemany(
        "insert or replace into w_bulk_small (unit,src_key,module,bytes,compiler,flags,pass,"
        "text_pct,words,retail_words,cand_words,sig,first_diff,edits,ts,"
        "seq_ratio,shape_ratio,bag_ratio,seq_residual,src_text) "
        "values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], src_key, module, bytes_, r.get("compiler", ""),
          " ".join(r.get("flags") or []), int(bool(r.get("installable"))),
          float(r.get("text_pct") or 0.0), int(r.get("difference_count") or 0),
          int(r.get("retail_words") or 0), int(r.get("cand_words") or 0),
          r.get("sig", ""), (r.get("first_diff") or "")[:400],
          (r.get("edits") or "")[:4000], now,
          float(r.get("seq_ratio") or 0.0), float(r.get("shape_ratio") or 0.0),
          float(r.get("bag_ratio") or 0.0), (r.get("seq_residual") or "")[:300],
          (r.get("src_text") or "")[:20000])
         for r in rows])
    c.commit()
    c.close()


def _one(args: tuple[str, dict]) -> dict:
    unit, body = args
    suffix = body.get("suffix") or Path(str(body.get("src") or "")).suffix or ".c"
    path = WORK / "bodies" / (body["key"].replace(":", "_") + "-" +
                              unit.replace(":", "__") + suffix)
    path.parent.mkdir(parents=True, exist_ok=True)
    text = body["text"] if "text" in body else Path(body["src"]).read_text(errors="replace")
    path.write_text(text)
    comp, flags = registered(unit)
    out = measure(unit, path, comp, flags, obj_tag=body["key"].replace(":", "_").replace(".", "_"))
    out["src_key"] = body["key"]
    out["src_text"] = text
    if not out.get("installable") and body.get("compiler"):
        # The stored body may have been measured under a recipe the registry does not carry;
        # re-measure it under the one it recorded before trying anything else.
        alt = measure(unit, path, body["compiler"], body["flags"].split(),
                      obj_tag=body["key"].replace(":", "_").replace(".", "_") + "s")
        if alt.get("installable") or (alt.get("text_pct") or 0) > (out.get("text_pct") or 0):
            alt["src_key"] = body["key"]
            alt["first_diff"] = (alt.get("first_diff") or "") + "  [stored recipe]"
            out = alt
    return out


def cmd_triage(a) -> int:
    c = conn()
    units = [f"{m}:{u}" for m, u, b in c.execute(
        "select module, unit, bytes from queue where bytes<=? order by bytes, unit",
        (a.max_bytes,))]
    done: set[str] = set()
    if not a.redo:
        done = {r[0] for r in c.execute("select distinct unit from w_bulk_small")}
    c.close()
    jobs = []
    for unit in units:
        if unit in done:
            continue
        bodies = stored_bodies(unit)
        if not bodies:
            c = conn()
            c.execute("insert or replace into w_bulk_small (unit,src_key,module,bytes,sig,ts) "
                      "values (?,?,?,?,?,?)",
                      (unit, "none", unit.rpartition(":")[0], 0, "NOBODY", time.time()))
            c.commit()
            c.close()
            continue
        for b in bodies[: a.top]:
            jobs.append((unit, b))
    if not jobs:
        print("triage: nothing to measure")
        return 0
    print(f"triage: {len(jobs)} measurement(s) over {len({j[0] for j in jobs})} unit(s), "
          f"jobs={a.jobs}", flush=True)
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.makedirs(os.environ["MWCC_TMP"], exist_ok=True)
    from concurrent.futures import ProcessPoolExecutor
    t0 = time.time()
    batch: list[dict] = []
    hits = 0
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for i, r in enumerate(pool.map(_one, jobs, chunksize=1), 1):
            batch.append(r)
            if r.get("installable"):
                hits += 1
            if len(batch) >= 20:
                for r in batch:
                    _store([r], r.get("src_key", "?"), r["unit"].rpartition(":")[0], 0)
                batch.clear()
            if i % 25 == 0:
                print(f"  {i}/{len(jobs)} {time.time() - t0:.0f}s pass={hits}", flush=True)
    for r in batch:
        _store([r], r.get("src_key", "?"), r["unit"].rpartition(":")[0], 0)
    print(f"done {time.time() - t0:.0f}s  pass={hits}")
    return 0


def cmd_try(a) -> int:
    unit = a.unit
    src = Path(a.src)
    comp, flags = (a.compiler, a.flags.split()) if a.compiler else registered(unit)
    r = measure(unit, src, comp, flags)
    if r.get("error"):
        print(r["error"])
        print(f"recipe: {comp} {' '.join(flags)}")
        return 1
    print(f"{unit}: {'INSTALL' if r['installable'] else 'no'}  text {r['text_pct']:.2f}%  "
          f"words {r['cand_words']}/{r['retail_words']}  sig {r['sig']}")
    print(f"first: {r['first_diff']}")
    print(r["edits"])
    print(f"recipe: {comp} {' '.join(flags)}")
    c = conn()
    _store([r], "adhoc", unit.rpartition(":")[0], 0)
    c.close()
    return 0 if r["installable"] else 1


def cmd_report(a) -> int:
    c = conn()
    rows = list(c.execute(
        "select unit, src_key, pass, text_pct, sig, first_diff, compiler, flags, edits "
        "from w_bulk_small s where not exists ("
        "  select 1 from w_bulk_small t where t.unit=s.unit and (t.pass>s.pass or "
        "  (t.pass=s.pass and t.text_pct>s.text_pct)))"))
    c.close()
    by: dict[str, list] = {}
    for r in rows:
        by.setdefault(r[4] or "?", []).append(r)
    print(f"{len(rows)} unit(s) measured")
    for sig, rs in sorted(by.items(), key=lambda kv: -len(kv[1]))[: a.clusters]:
        best = max(rs, key=lambda r: r[3] or 0)
        print(f"{len(rs):>4}  {sig:<28} best {best[3]:>6.2f}%  e.g. {best[0]}")
        print(f"        {best[5][:150]}")
    if a.unit:
        for r in by.get(a.unit, []):
            print(r)
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    t = sub.add_parser("triage")
    t.add_argument("--max-bytes", type=int, default=256)
    t.add_argument("--jobs", type=int, default=8)
    t.add_argument("--top", type=int, default=3)
    t.add_argument("--redo", action="store_true")
    t.set_defaults(func=cmd_triage)
    y = sub.add_parser("try")
    y.add_argument("unit")
    y.add_argument("src")
    y.add_argument("--compiler")
    y.add_argument("--flags", default="-O4,p")
    y.set_defaults(func=cmd_try)
    al = sub.add_parser("align")
    al.add_argument("unit")
    al.add_argument("src")
    al.add_argument("--compiler")
    al.add_argument("--flags", default="-O4,p")
    al.set_defaults(func=cmd_try)
    r = sub.add_parser("report")
    r.add_argument("--clusters", type=int, default=40)
    r.add_argument("--unit")
    r.set_defaults(func=cmd_report)
    a = ap.parse_args()
    return a.func(a)


if __name__ == "__main__":
    raise SystemExit(main())
