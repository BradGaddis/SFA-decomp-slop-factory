#!/usr/bin/env python3
"""w_sdkall: record a probe result in the project database and print the wave summary.

The wave's delivery is a set of measurements (units, bytes, per-group hit rate, and the
first differing instruction of every drop), and a measurement that only lives in a chat
transcript cannot be compared with the next wave.  Rows go to `w_sdkall_score`, one per
unit, plus the drop class derived from the first differing instruction.

    python3 tools/wsa_report.py --probe /var/tmp/w_sdkall/probe4.json --wave w_sdkall
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_sdkall_score (
  wave text, unit text, module text, sdk_group text, sdk_src text, bytes int,
  text_exact int, flags text, off int, drop_class text, drop_detail text,
  ts real default (strftime('%s','now')));
create table if not exists w_sdkall_summary (
  wave text, grp text, units int, exact int, bytes int, exact_bytes int, ts real);
"""


def classify(r: dict) -> tuple[str, str]:
    """Name the drop by its first differing instruction pair."""
    if r.get("text_exact"):
        return "", ""
    if r.get("whole_exact"):
        return "whole-tu-only", ""
    if r.get("error") == "build failed":
        log = (r.get("log") or "").strip().splitlines()
        msg = next((l for l in log if "Error:" in l), "")
        nxt = ""
        for i, l in enumerate(log):
            if "Error:" in l and i + 1 < len(log):
                nxt = log[i + 1].strip()
                break
        return "build", f"{msg.strip()} / {nxt}"
    retail = (r.get("retail") or [""])[0]
    cand = (r.get("cand") or [""])[0]
    ins_r = " ".join(retail.split()[-4:])
    ins_c = " ".join(cand.split()[-4:])
    off = r.get("off")
    ln = r.get("len") or [0, 0]
    if r.get("error"):
        return "other", f"{r['error']} {ln}"
    if off == 8 or (off or 0) <= 8:
        if "stwu" in ins_r and "stwu" in ins_c:
            return "prologue-frame", f"retail {ins_r} / cand {ins_c} @{off}"
        return "prologue-hoist", f"retail {ins_r} / cand {ins_c} @{off}"
    if ln[1] < ln[0] * 0.9:
        return "short-body", f"len {ln} @{off} retail {ins_r} / cand {ins_c}"
    if ln[1] > ln[0] * 1.1:
        return "long-body", f"len {ln} @{off} retail {ins_r} / cand {ins_c}"
    return "body", f"retail {ins_r} / cand {ins_c} @{off}"


def group_of(r: dict) -> str:
    s = r.get("sdk_src") or ""
    parts = s.split("/")
    return parts[2] if len(parts) > 2 else "?"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--probe", required=True)
    ap.add_argument("--wave", default="w_sdkall")
    ap.add_argument("--no-db", action="store_true")
    ap.add_argument("--census", default="",
                    help="resid.json: backfills bytes and sdk_src for rows that failed "
                         "before either was attached")
    a = ap.parse_args(argv)
    rows = json.loads(Path(a.probe).read_text())
    if a.census:
        cen = {"main:" + h["unit"]: h
               for h in json.loads(Path(a.census).read_text())}
        for r in rows:
            h = cen.get(r["unit"])
            if h:
                r.setdefault("bytes", h.get("bytes"))
                r.setdefault("sdk_src", h.get("file"))
    conn = None
    if not a.no_db:
        conn = sqlite3.connect(DB)
        conn.executescript(SCHEMA)
        conn.execute("delete from w_sdkall_score where wave=?", (a.wave,))
        conn.execute("delete from w_sdkall_summary where wave=?", (a.wave,))
    per = defaultdict(lambda: [0, 0, 0, 0])
    classes = Counter()
    for r in rows:
        grp = group_of(r)
        exact = bool(r.get("text_exact"))
        b = r.get("bytes") or 0
        cls, det = classify(r)
        if exact:
            classes["exact"] += 1
        else:
            classes[cls] += 1
        per[grp][0] += 1
        per[grp][1] += int(exact)
        per[grp][2] += b
        per[grp][3] += b if exact else 0
        if conn:
            conn.execute(
                "insert into w_sdkall_score (wave,unit,module,sdk_group,sdk_src,bytes,"
                "text_exact,flags,off,drop_class,drop_detail) values (?,?,?,?,?,?,?,?,?,?,?)",
                (a.wave, r["unit"], (r["unit"].split(":")[0] if ":" in r["unit"]
                                     else "main"), grp, r.get("sdk_src", ""), b,
                 int(exact), json.dumps(r.get("flags") or []), r.get("off"), cls, det))
    print(f"{'group':8} {'units':>5} {'exact':>5} {'bytes':>7} {'exact B':>8} {'rate':>6}")
    for grp in sorted(per, key=lambda g: -per[g][2]):
        n, e, b, eb = per[grp]
        print(f"{grp:8} {n:5} {e:5} {b:7} {eb:8} {e / n:6.0%}")
        if conn:
            conn.execute("insert into w_sdkall_summary (wave,grp,units,exact,bytes,"
                         "exact_bytes,ts) values (?,?,?,?,?,?,strftime('%s','now'))",
                         (a.wave, grp, n, e, b, eb))
    n = len(rows)
    e = sum(1 for r in rows if r.get("text_exact"))
    tb = sum(r.get("bytes") or 0 for r in rows)
    eb = sum(r.get("bytes") or 0 for r in rows if r.get("text_exact"))
    print(f"{'TOTAL':8} {n:5} {e:5} {tb:7} {eb:8} {e / n:6.0%}")
    print("classes:", dict(classes))
    print("--- drops")
    for r in sorted(rows, key=lambda x: -(x.get("bytes") or 0)):
        if not r.get("text_exact"):
            cls, det = classify(r)
            print(f"  {r['unit']:34} {r.get('bytes') or 0:5} {cls:14} {det}"[:260])
    if conn:
        conn.commit()
        conn.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
