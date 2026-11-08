#!/usr/bin/env python3
"""Does every MATCHED unit's source still reproduce its installed object?

WHY THIS EXISTS
---------------
`build_check` only asks ninja what it WOULD rebuild. If the object is newer than the source,
ninja calls the edge up to date and the check is silent - so a matched unit whose source no
longer compiles to its object stays green forever. Measured on 2026-11-08: `mbg0:fn_19_3890`
is matched, its registered post chain (`ins_word` -> `reg_split`) now runs to completion but
produces 556 words against retail's 558 (pct 70.25), i.e. the tree cannot rebuild a unit the
ledger counts. Nobody noticed because the object on disk is the retail one.

This recompiles each matched unit through the INSTALL path (`lanes.prepare_candidate`, which
applies the registered recipe, the C++ body conversion and the registered post chain) and
compares the result with the installed object.

    python3 tools/repro_audit.py --posts-only        # 566 units with a registered post
    python3 tools/repro_audit.py --module mbg0
    python3 tools/repro_audit.py --units mbg0:fn_19_3890,mbg1:fn_20_3890
    python3 tools/repro_audit.py --limit 50 --jobs 4

Rows land in `repro_audit(match, unit, ok, seq, folded, size, note, ts)`. Exit 1 when any
audited unit fails, so it can gate a commit.
"""
from __future__ import annotations

import argparse
import json
import multiprocessing as mp
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(p) not in sys.path:
        sys.path.insert(0, str(p))

DB = ROOT / "scratch" / "data" / "project.db"
SCHEMA = ("CREATE TABLE IF NOT EXISTS repro_audit ("
          "unit TEXT PRIMARY KEY, module TEXT, ok INTEGER, seq REAL, folded REAL, "
          "\"size\" TEXT, note TEXT, ts REAL)")


def _units(args) -> list[tuple[str, str]]:
    con = sqlite3.connect(DB, timeout=60)
    try:
        rows = con.execute("SELECT module, name FROM unit WHERE status='matched' "
                           "AND text_size > 0").fetchall()
        post = json.loads((ROOT / "config" / "GF7E01" / "unit_post.json").read_text())
        seen = ({r[0] for r in con.execute("SELECT unit FROM repro_audit")}
                if args.missing else set())
    finally:
        con.close()
    out = []
    for module, name in rows:
        key = f"{module}:{name}"
        if args.units and key not in args.units and name not in args.units:
            continue
        if args.module and module != args.module:
            continue
        if args.posts_only and not (post.get(key) or post.get(name) or
                                    (module == "main" and post.get(name))):
            continue
        if key in seen:
            continue
        out.append((module, name))
    return out


def work_one(job) -> dict:
    module, name = job
    import body_report as BR  # noqa: PLC0415
    import handlers.lanes as L  # noqa: PLC0415
    from pathlib import Path as P  # noqa: PLC0415
    unit = f"{module}:{name}"
    src_dir = ROOT / "src" / "GF7E01" / ("" if module == "main" else module)
    cands = sorted(src_dir.glob(f"{name}.*"))
    cands = [c for c in cands if c.suffix in (".c", ".cp")]
    if not cands:
        return {"unit": unit, "module": module, "ok": 0, "note": "no source"}
    try:
        out = L.prepare_candidate(unit, str(cands[0]), None, None, "")
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "module": module, "ok": 0,
                "note": f"{type(exc).__name__}: {exc}"[:200]}
    if not out.get("built"):
        return {"unit": unit, "module": module, "ok": 0,
                "note": ("compile failed: " + (out.get("error") or "").strip()
                         .splitlines()[-1])[:200] if out.get("error") else "compile failed"}
    m = BR.metrics(P(out["obj"]), P(out["retail"]))
    same = (m["size_equal"] and m["seq_exact"] == 100.0
            and m["folded_exact"] == 100.0 and bool((out.get("score") or {}).get("reloc_equal")))
    return {"unit": unit, "module": module, "ok": int(bool(same)),
            "seq": m["seq_exact"], "folded": m["folded_exact"],
            "size": f"{m['size']['cand']}/{m['size']['retail']}",
            "note": "" if same else "does not reproduce the installed object"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module")
    ap.add_argument("--units", default="")
    ap.add_argument("--posts-only", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--missing", action="store_true",
                    help="skip units already recorded in repro_audit")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    a.units = {u.strip() for u in a.units.split(",") if u.strip()}
    units = _units(a)
    if a.limit:
        units = units[:a.limit]
    if not units:
        print(json.dumps({"audited": 0, "note": "no matched units selected"}, indent=1))
        return 0
    con = sqlite3.connect(DB, timeout=60)
    con.execute(SCHEMA)
    con.commit()
    bad, done = [], 0
    ctx = mp.get_context("fork" if "fork" in mp.get_all_start_methods() else "spawn")
    with ctx.Pool(a.jobs) as pool:
        for r in pool.imap_unordered(work_one, units):
            con.execute(
                "INSERT OR REPLACE INTO repro_audit(unit, module, ok, seq, folded, \"size\", "
                "note, ts) VALUES (?,?,?,?,?,?,?,?)",
                (r["unit"], r["module"], r["ok"], r.get("seq"), r.get("folded"),
                 r.get("size") or "", r.get("note") or "", time.time()))
            done += 1
            if not r["ok"]:
                bad.append(r)
            if done % 25 == 0:
                con.commit()
                # stderr: stdout is the JSON result and must stay parseable
                print(f"  .. {done}/{len(units)}  failing={len(bad)}", file=sys.stderr,
                      flush=True)
    con.commit()
    con.close()
    out = {"audited": done, "failing": len(bad),
           "units": [{"unit": r["unit"], "seq": r.get("seq"), "folded": r.get("folded"),
                      "size": r.get("size"), "note": r.get("note")} for r in bad[:40]],
           "table": "repro_audit"}
    if a.json:
        print(json.dumps(out, indent=1))
    else:
        for r in bad[:40]:
            print(f"NOT-REPRODUCIBLE {r['unit']:32s} seq={r.get('seq')} folded={r.get('folded')} "
                  f"size={r.get('size')} {r.get('note') or ''}")
        print(f"audited={done} failing={len(bad)}")
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
