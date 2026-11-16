#!/usr/bin/env python3
"""Prove what a factory wave actually did to the progress tuple of a fixed unit set.

A wave's own report counts cells and compiles; it does not answer the question an orchestrator
has to answer: *for these N units, how many got better and how many closed?* This reads the
baseline snapshot written when the unit list was chosen and compares it against the current
`body_measure` / `unit` state, per unit, on the project's ranking tuple

    (size_equal, multiset_equal, seq_exact, folded_exact)

with a missing value ranked below a measured zero (the same rule `body_measure` consumers use).

    python3 tools/proof_wave.py --baseline scratch/manifests/proof100_baseline.json --wave proof100

Exit 1 when nothing improved, so a shell chain can gate on it.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"


def _num(v):
    return -1.0 if v is None else float(v)


def tuple_of(row) -> tuple:
    return (_num(row["size_equal"]), _num(row["multiset_equal"]),
            _num(row["seq_exact"]), _num(row["folded_exact"]))


def best_now(con: sqlite3.Connection, unit: str):
    con.row_factory = sqlite3.Row
    return con.execute(
        "SELECT size_equal, multiset_equal, seq_exact, folded_exact FROM body_measure "
        "WHERE unit=? ORDER BY size_equal DESC, COALESCE(multiset_equal,-1) DESC, "
        "COALESCE(seq_exact,-1) DESC, COALESCE(folded_exact,-1) DESC, ts DESC LIMIT 1",
        (unit,)).fetchone()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--baseline", required=True)
    ap.add_argument("--wave", default="")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    base = json.loads(Path(a.baseline).read_text())
    units = base["units"]
    snapshot = base["baseline"]
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    closed, improved, same, worse, missing = [], [], [], [], []
    bytes_closed = 0
    for u in units:
        row = best_now(con, u)
        status = con.execute("SELECT status, text_size FROM unit WHERE module||':'||name=?",
                             (u,)).fetchone()
        if status is None:
            missing.append(u)
            continue
        if status["status"] == "matched":
            closed.append(u)
            bytes_closed += status["text_size"] or 0
            continue
        b = snapshot.get(u) or {}
        before = (_num(b.get("size_equal")), _num(b.get("seq")), _num(b.get("folded")))
        after = (_num(None if row is None else row["size_equal"]),
                 _num(None if row is None else row["seq_exact"]),
                 _num(None if row is None else row["folded_exact"]))
        if row is None:
            missing.append(u)
        elif after > before:
            improved.append((u, before, after))
        elif after == before:
            same.append(u)
        else:
            worse.append((u, before, after))
    # cells the wave wrote, for attribution
    cells = 0
    if a.wave:
        cells = con.execute("SELECT COUNT(*) FROM candidate WHERE wave=?", (a.wave,)).fetchone()[0]
    con.close()
    out = {
        "wave": a.wave, "units": len(units), "cells_written": cells,
        "closed": len(closed), "closed_bytes": bytes_closed,
        "improved": len(improved), "unchanged": len(same), "regressed": len(worse),
        "no_measurement": len(missing),
        "improved_examples": [{"unit": u, "before": b, "after": af}
                              for u, b, af in improved[:12]],
        "regressed_examples": [{"unit": u, "before": b, "after": af}
                               for u, b, af in worse[:8]],
    }
    if a.json:
        print(json.dumps(out, indent=1))
    else:
        print(f"wave {a.wave}: {out['cells_written']} candidate cell(s) written")
        print(f"  units {len(units)}: closed {out['closed']} ({bytes_closed} B), "
              f"improved {out['improved']}, unchanged {out['unchanged']}, "
              f"regressed {out['regressed']}, unmeasured {out['no_measurement']}")
        for e in out["improved_examples"]:
            print(f"  improved {e['unit']}: {e['before']} -> {e['after']}")
    return 0 if (closed or improved) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
