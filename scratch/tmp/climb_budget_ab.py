"""Does a BIG wall-climb budget pay?  Paired A/B on the population that earns it.

The climb's loop breaks as soon as one round of variants yields nothing, so a bigger budget
only helps a unit whose 150 s run was stopped by the CLOCK rather than by a plateau.  This
runs every open size-equal / multiset-unequal body at seq>=95 twice - 150 s and 600 s - and
reports the word-match gain each arm reached.

Run: python3 scratch/tmp/climb_budget_ab.py
"""
import json
import multiprocessing as mp
import os
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/mcp"))
os.environ["SFA_NO_RECORD"] = "1"
os.chdir(ROOT)

DB = "file:scratch/data/project.db?mode=ro"


def population():
    con = sqlite3.connect(DB, uri=True)
    con.row_factory = sqlite3.Row
    rows = con.execute("""
        WITH latest AS (SELECT c.* FROM candidate c
                        WHERE c.ts=(SELECT MAX(c2.ts) FROM candidate c2 WHERE c2.unit=c.unit))
        SELECT unit, path, compiler, flags, post, seq_exact
        FROM latest
        WHERE size_equal=1 AND coalesce(multiset_equal,0)=0
          AND seq_exact>=95 AND coalesce(installable,0)=0 AND path IS NOT NULL
          AND unit IN (SELECT module||':'||name FROM unit WHERE status!='matched')
        ORDER BY seq_exact DESC""").fetchall()
    return [dict(r) for r in rows]


def one(row):
    import json as _json
    import word_climb as WC

    unit = row["unit"]
    src = row["path"] if os.path.isabs(row["path"]) else str(ROOT / row["path"])
    comp = row["compiler"] or "GC/2.6"
    raw = row["flags"] or ""
    # candidate.flags is stored as a JSON list string; `.split()` on it produces
    # '["-O4,p",' tokens that the compiler rejects, and the climb then reports a base build
    # failure as gain 0 (the first version of this probe did exactly that on all 7 units).
    try:
        flags = _json.loads(raw) if raw.strip().startswith("[") else (raw.split() or None)
    except _json.JSONDecodeError:
        flags = raw.split() or None
    out = {"unit": unit, "seq": round(row["seq_exact"], 2)}
    for budget in (150, 600):
        try:
            r = WC.climb(unit, src, comp, flags, post=row["post"] or "",
                         budget_s=budget, max_tries=300,
                         workdir=ROOT / "scratch/tmp/climbab")
            out[f"gain{budget}"] = int(r.get("gain") or 0)
            out[f"exact{budget}"] = bool(r.get("exact"))
            out[f"tries{budget}"] = int(r.get("tries") or 0)
            out[f"failed{budget}"] = int(r.get("failed_variants") or 0)
        except Exception as exc:  # noqa: BLE001
            out[f"gain{budget}"] = f"{type(exc).__name__}"
    return out


if __name__ == "__main__":
    rows = population()
    print(f"population: {len(rows)} open size-equal / multiset-unequal bodies at seq>=95",
          flush=True)
    with mp.Pool(min(12, max(1, len(rows)))) as pool:
        for r in pool.imap_unordered(one, rows):
            print(json.dumps(r), flush=True)
