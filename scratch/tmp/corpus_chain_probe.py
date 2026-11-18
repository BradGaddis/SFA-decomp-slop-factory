"""Measure the corpus-CHAIN block: does chaining a never-chained stored body pay?

The stage='corpus' rows in the ledger are the stored-body ADOPTION step (`_note("corpus",
"size-equal:...")`, a memo hit), not this block.  This probe chains the bodies the block
would chain and reports the real improvement rate.

Run: python3 scratch/tmp/corpus_chain_probe.py
"""
import json
import os
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/mcp"))
os.environ["SFA_NO_RECORD"] = "1"
os.chdir(ROOT)

import cand_search as CS  # noqa: E402
from handlers import protofast as PF  # noqa: E402

con = sqlite3.connect("file:scratch/data/project.db?mode=ro", uri=True)
con.row_factory = sqlite3.Row

units = [r[0] for r in con.execute(
    "SELECT unit, COUNT(DISTINCT sha1) n FROM body_measure "
    "WHERE size_cand=size_retail AND size_cand>0 AND (post IS NULL OR post='') "
    "GROUP BY unit HAVING n>=8 ORDER BY n DESC LIMIT 6")]

total = improved = closed = 0
for unit in units:
    row = con.execute(
        "SELECT path, compiler, flags, seq_exact, folded_exact FROM candidate "
        "WHERE unit=? ORDER BY ts DESC LIMIT 1", (unit,)).fetchone()
    if not row or not row["path"]:
        continue
    src = row["path"] if os.path.isabs(row["path"]) else str(ROOT / row["path"])
    flags = json.loads(row["flags"]) if (row["flags"] or "").strip().startswith("[") \
        else ((row["flags"] or "").split() or None)
    best = CS.measure(unit, src, row["compiler"], flags, "")
    best_seq = float(best.get("seq_exact") or 0.0)
    bodies = CS._corpus_bodies(unit, 8, set())
    print(f"\n{unit}  best seq={best_seq:.2f}  unchained bodies returned={len(bodies)}",
          flush=True)
    for hb in bodies:
        d = hb.get("dir") or {}
        hflags = hb.get("flags")
        if isinstance(hflags, str):
            hflags = json.loads(hflags) if hflags.strip().startswith("[") else hflags.split()
        total += 1
        try:
            ch = PF.post_chain(unit, hb["path"], fixes=["all", "close"], order="explicit",
                               compiler=hb.get("compiler"), flags=hflags)
        except Exception as exc:  # noqa: BLE001
            print(f"   {str(hb.get('sha1'))[:8]} ERROR {type(exc).__name__}", flush=True)
            continue
        ok = bool(ch.get("after_ok"))
        if not ch.get("command"):
            print(f"   {str(hb.get('sha1'))[:8]} no command (ok={ok})", flush=True)
            continue
        after = CS.measure(unit, hb["path"], hb.get("compiler"), hflags, ch["command"])
        seq = float(after.get("seq_exact") or 0.0)
        better = seq > best_seq + 0.005 or (ok and not best.get("installable"))
        improved += 1 if better else 0
        closed += 1 if ok else 0
        print(f"   {str(hb.get('sha1'))[:8]} ok={ok} seq {best_seq:.2f} -> {seq:.2f} "
              f"{'IMPROVED' if better else ''}", flush=True)

print(f"\nTOTAL chains={total} improved={improved} closed={closed}")
