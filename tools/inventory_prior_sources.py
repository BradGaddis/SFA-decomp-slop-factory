#!/usr/bin/env python3
"""Inventory prior authored bodies for every OPEN unit, with measured evidence.

Read-only. Walks scratch/work and scratch/cand for <unit>.c/.cp, joins the
project DB (candidate / body_measure_current / w_cand_src) and any sibling
manifest*.json rows that record a tuple. Writes a single central JSON:
scratch/work/dispatch/prior_sources_all.json

Use: python3 tools/inventory_prior_sources.py [--out PATH]
"""
import argparse
import hashlib
import json
import os
import re
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch/data/project.db"
SCAN_DIRS = [ROOT / "scratch/work", ROOT / "scratch/cand"]
OUT = ROOT / "scratch/work/dispatch/prior_sources_all.json"

PROBE_PARTS = ("/probe", "/tmp/", "/bak", "failed", "/stub", "skeleton",
               "/t/", "asm_sweep", "/old")


def sha1_file(p):
    h = hashlib.sha1()
    try:
        with open(p, "rb") as f:
            for b in iter(lambda: f.read(1 << 20), b""):
                h.update(b)
    except OSError:
        return ""
    return h.hexdigest()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(OUT))
    a = ap.parse_args()
    db = sqlite3.connect(str(DB))
    db.row_factory = sqlite3.Row

    units = {}
    for r in db.execute("select module,name,status,text_size from unit where status<>'matched'"):
        u = f"{r['module']}:{r['name']}"
        units[u] = {"unit": u, "module": r["module"], "name": r["name"],
                    "status": r["status"], "text_size": r["text_size"],
                    "files": [], "best": None}
    by_name = {}
    for u, d in units.items():
        by_name.setdefault(d["name"], []).append(u)

    # measured evidence: exact source path from candidate
    cand_by_path = {}
    for r in db.execute("select unit,path,size_equal,multiset_equal,seq_exact,folded_exact,"
                        "installable,asm_block,source_kind,ts from candidate "
                        "where built=1 and path is not null and path<>''"):
        cand_by_path[(r["unit"], r["path"])] = dict(r)
    bm_by_sha = {}
    for r in db.execute("select unit,sha1,size_equal,multiset_equal,seq_exact,folded_exact "
                        "from body_measure_current"):
        bm_by_sha[(r["unit"], r["sha1"])] = dict(r)
    wcs_by_sha = {}
    for r in db.execute("select unit,sha1,src,pct from w_cand_src where src is not null and src<>''"):
        wcs_by_sha[(r["unit"], r["sha1"])] = dict(r)

    # manifest rows that carry a tuple
    man_by_key = {}
    man_count = 0
    for base in SCAN_DIRS:
        if not base.exists():
            continue
        for dp, dns, fns in os.walk(base):
            dns[:] = [d for d in dns if d not in (".git",)]
            for fn in fns:
                if not (fn.startswith("manifest") and fn.endswith(".json")):
                    continue
                p = os.path.join(dp, fn)
                try:
                    if os.path.getsize(p) > 4 << 20:
                        continue
                    rows = json.load(open(p))
                except Exception:
                    continue
                if isinstance(rows, dict):
                    rows = rows.get("rows") or rows.get("manifest") or []
                if not isinstance(rows, list):
                    continue
                man_count += 1
                for row in rows:
                    if not isinstance(row, dict):
                        continue
                    u = row.get("unit")
                    s = row.get("src") or row.get("source") or row.get("path")
                    if not u or not s:
                        continue
                    if not os.path.isabs(s):
                        s = str(ROOT / s)
                    man_by_key[(u, os.path.normpath(s))] = {
                        "seq_exact": row.get("seq_exact"), "folded_exact": row.get("folded_exact"),
                        "multiset_equal": row.get("multiset_equal"),
                        "size_equal": row.get("size_equal"),
                        "installable": row.get("installable"),
                        "ok": row.get("ok"), "manifest": str(Path(p).relative_to(ROOT)),
                    }

    total_files = 0
    for base in SCAN_DIRS:
        if not base.exists():
            continue
        for dp, dns, fns in os.walk(base):
            dns[:] = [d for d in dns if d not in (".git",)]
            for fn in fns:
                stem, ext = os.path.splitext(fn)
                if ext not in (".c", ".cp") or stem not in by_name:
                    continue
                p = os.path.join(dp, fn)
                rel = os.path.relpath(p, ROOT)
                st = os.stat(p)
                total_files += 1
                sha = sha1_file(p)
                for u in by_name[stem]:
                    d = units[u]
                    m = cand_by_path.get((u, rel))
                    prov = "candidate"
                    if m is None and sha and (u, sha) in bm_by_sha:
                        m = bm_by_sha[(u, sha)]
                        prov = "body_measure"
                    if m is None and (u, os.path.normpath(p)) in man_by_key:
                        m = man_by_key[(u, os.path.normpath(p))]
                        prov = "manifest"
                    entry = {"path": rel,
                             "mtime": time.strftime("%Y-%m-%d %H:%M", time.localtime(st.st_mtime)),
                             "mtime_ts": st.st_mtime, "size": st.st_size,
                             "sha1": sha[:12], "probe": any(x in p for x in PROBE_PARTS)}
                    if m is not None:
                        entry["measured"] = {k: m.get(k) for k in
                                             ("size_equal", "multiset_equal", "seq_exact",
                                              "folded_exact", "installable", "asm_block",
                                              "source_kind")}
                        entry["measured_by"] = prov
                    else:
                        entry["measured"] = "unmeasured"
                    d["files"].append(entry)

    def score(e):
        m = e["measured"]
        if m == "unmeasured":
            return (-1, -1, -1, -1)
        return (int(m.get("installable") or 0), int(m.get("size_equal") or 0),
                int(m.get("multiset_equal") or 0),
                float(m.get("seq_exact") or -1))

    with_source = with_measured = 0
    for d in units.values():
        d["files"].sort(key=lambda e: (score(e), e["mtime_ts"]), reverse=True)
        d["attempts"] = len(d["files"])
        measured = [e for e in d["files"] if e["measured"] != "unmeasured"]
        d["measured_files"] = len(measured)
        if d["files"]:
            with_source += 1
        if measured:
            with_measured += 1
        pool = measured or [e for e in d["files"] if not e["probe"]] or d["files"]
        if pool:
            b = pool[0]
            d["best"] = {"path": b["path"], "mtime": b["mtime"],
                         "measured": b["measured"],
                         "measured_by": b.get("measured_by", "none"),
                         "probe": b["probe"]}

    top = sorted((d for d in units.values() if d["attempts"]),
                 key=lambda d: d["attempts"], reverse=True)[:10]
    out = {
        "generated_at": time.strftime("%Y-%m-%dT%H:%M:%S"),
        "scan_dirs": [str(x.relative_to(ROOT)) for x in SCAN_DIRS],
        "manifests_scanned": man_count,
        "counts": {"open_units": len(units), "with_source": with_source,
                   "with_measured": with_measured, "source_files": total_files},
        "top_by_attempts": [{"unit": d["unit"], "attempts": d["attempts"],
                             "measured_files": d["measured_files"],
                             "best": d["best"]} for d in top],
        "units": {u: d for u, d in units.items() if d["files"]},
    }
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    Path(a.out).write_text(json.dumps(out, indent=1))
    print(json.dumps(out["counts"], indent=1))
    print("top by attempts:")
    for d in top:
        print(f"  {d['attempts']:3d} {d['unit']}  ({d['measured_files']} measured)")


if __name__ == "__main__":
    main()
