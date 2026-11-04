#!/usr/bin/env python3
"""Verify each near-miss candidate at the compiler/flags it was measured with.

`wall_atlas_unit` records a best_pct per unit together with the compiler and flags that produced
it. Re-measuring at the *registered* recipe instead reports a different (usually worse) number and
sends a wave looking for a new body that does not exist. This rebuilds each candidate at its own
recorded recipe and keeps the result, so the residual is the only thing left to work on.

    python3 tools/w_part4_near.py --min-pct 70
    python3 tools/w_part4_near.py --min-pct 85 --blame
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import json
import os
import sqlite3
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_part4/tmp")

import match as M  # noqa: E402
from w_part4_sweep import ensure_schema, is_asm_block  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SLICE = Path("/tmp/opencode/part4.json")


def norm_flags(raw) -> list[str]:
    if isinstance(raw, list):
        return raw
    text = (raw or "").strip()
    if not text:
        return ["-O4,p"]
    try:
        val = json.loads(text)
        if isinstance(val, list):
            return val
    except ValueError:
        pass
    import re  # noqa: PLC0415
    out: list[str] = []
    for chunk in re.split(r",(?=-)", text):
        for token in chunk.split():
            if "," in token and not re.fullmatch(r"-O\d+,[a-z]+", token):
                out.extend(p for p in token.split(",") if p)
            else:
                out.append(token)
    return out or ["-O4,p"]


def measure(unit: str, src: str, comp: str, flags: list[str], blame: int) -> dict:
    module, name = unit.split(":", 1)
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(tempfile.mkdtemp(prefix="p4n-", dir="/var/tmp/w_part4")) / f"{name}.o"
    ok, log, used = M.build_like_install(Path(src), obj, comp, flags, retail)
    if not ok:
        return {"unit": unit, "built": False, "compiler": comp, "flags": flags,
                "error": log[-300:]}
    s = M.score(module, name, obj)
    row = {"unit": unit, "built": True, "compiler": comp, "flags": used,
           "pct": s["pct"], "ok": s["ok"], "reloc_ok": s.get("reloc_equal")}
    if blame and not s["ok"]:
        import insn_diff  # noqa: PLC0415
        d = insn_diff.diff(obj, retail, blame)
        row["ndiff"] = d["difference_count"]
        row["size"] = f'{d["candidate_bytes"]}/{d["retail_bytes"]}'
        row["rows"] = d["first_differences"][:blame]
    return row


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=70.0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--blame", type=int, default=0)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    want = set(json.loads(SLICE.read_text())["units"])
    con = sqlite3.connect(DB, timeout=120)
    con.row_factory = sqlite3.Row
    ensure_schema(con)
    rows = [dict(r) for r in con.execute("select * from wall_atlas_unit")]
    jobs = []
    for r in rows:
        u = f"{r['module']}:{r['unit']}"
        if u not in want:
            continue
        if (r["best_pct"] or 0) < a.min_pct:
            continue
        src = r["best_src"]
        if not src or not Path(src).is_file() or is_asm_block(Path(src)):
            continue
        jobs.append((u, src, r["best_compiler"] or "GC/2.6", norm_flags(r["best_flags"]),
                     r["best_pct"]))
    print(f"re-measuring {len(jobs)} candidate(s) at their own recipe", flush=True)
    out = []
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = {ex.submit(measure, u, s, c, f, a.blame): (u, s, c, f, old)
                for u, s, c, f, old in jobs}
        for i, fut in enumerate(cf.as_completed(futs), 1):
            u, s, c, f, old = futs[fut]
            r = fut.result()
            r["old"] = old
            r["src"] = s
            out.append(r)
            if i % 15 == 0:
                print(f"  [{i}/{len(jobs)}]", flush=True)
    ts = int(time.time())
    for r in out:
        if not r.get("built"):
            continue
        module, name = r["unit"].split(":", 1)
        con.execute("insert or replace into w_part4_score values "
                    "(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (r["unit"], module, name, 0, r["src"], r["compiler"],
                     ",".join(r["flags"]), r["pct"], 1 if r["ok"] else 0,
                     1 if r["reloc_ok"] else 0, "", r.get("ndiff"), None, None, ts,
                     "near"))
    con.commit()
    out.sort(key=lambda r: (-(r.get("pct") or 0)))
    if a.json:
        print(json.dumps(out, indent=1))
        return 0
    for r in out:
        if not r.get("built"):
            print(f"    --- {r['unit']:<40} NOBUILD {r.get('compiler')}")
            continue
        print(f"{(r['pct'] or 0):6.2f} (was {r['old']:.2f}) {r['unit']:<40} "
              f"{r['compiler']:<9} nd={r.get('ndiff')} sz={r.get('size')}")
        for d in r.get("rows") or []:
            print(f"      {d['offset']} R {d['retail']:<32} C {d['candidate']}")
    print(f"exact: {sum(1 for r in out if r.get('ok'))} of {len(out)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
