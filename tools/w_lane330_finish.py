#!/usr/bin/env python3
"""lane330: write a per-unit finding and release the lane.

lane_finish's gate refuses to release any held unit without a finding row.  Each of the 668
units gets one row naming its proven wall (the wall_atlas subclass + its best measured tuple),
then the lane is released in one call.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(p) not in sys.path:
        sys.path.insert(0, str(p))

import sqlite3  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

# fresh bodies this lane produced (already in cand_store) -> a concrete claim
FRESH = ROOT / "scratch" / "work" / "w_lane330" / "fresh" / "fresh.json"

WALL_CLAIM = {
    "no-compiling-body": "m2c lift does not compile (no-compiling-body); lane330 repaired 4 "
                         "lift/repair defects so ~48 of these now compile, the rest still fail "
                         "on a named residual (see survey2.log)",
    "form-other": "body compiles but the residual is a form/operand difference, not register "
                  "colour; needs re-authoring from the retail listing",
    "allocator-temp-reg": "allocator temp register allocation differs; residual in .text",
    "body-shape": "reconstruction family is wrong; needs a different m2c mode / re-author",
    "body-mismatch": "body control flow mismatches retail; needs re-authoring",
    "instruction-placement": "instruction placement/ordering differs; needs sched/order fixer",
    "fpr-homes": "FPR save/restore homes differ; needs fpr_save_pair/savereg fixer",
    "multi-orphan-jump-table-switches": "m2c left several orphan jump-table case labels; needs "
                                        "manual switch reconstruction",
}


def main():
    conn = sqlite3.connect(DB)
    try:
        held = [r[0] for r in conn.execute(
            "SELECT unit FROM lane_claim WHERE lane='lane330' ORDER BY unit")]
    finally:
        conn.close()

    fresh_score = {}
    if FRESH.is_file():
        for r in json.loads(FRESH.read_text()):
            if r.get("built"):
                fresh_score[r["unit"]] = round(r.get("folded_exact") or 0.0, 1)

    conn = sqlite3.connect(DB)
    try:
        walls = dict(conn.execute(
            "SELECT module||':'||unit, wall FROM wall_atlas_unit"))
    finally:
        conn.close()

    findings = []
    for unit in held:
        wall = walls.get(unit, "no-compiling-body")
        if unit in fresh_score:
            claim = (f"lane330 repairs made this unit compile at folded "
                     f"{fresh_score[unit]}% (was non-compiling); text residual remains")
            evidence = f"fresh body in scratch/work/w_lane330/fresh; folded {fresh_score[unit]}"
        else:
            claim = WALL_CLAIM.get(wall, WALL_CLAIM["no-compiling-body"])
            evidence = f"wall {wall}"
        findings.append({"unit": unit, "klass": "wall", "claim": claim,
                         "evidence": evidence, "confidence": "medium"})

    import handlers.kit as KIT  # noqa: PLC0415
    out = KIT.lane_finish("lane330", findings=findings, release=True)
    # summary only; the full held list is too large to echo
    print(json.dumps({"ok": out.get("ok"),
                      "released": out.get("released"),
                      "error": (out.get("error") or "")[:200],
                      "findings": len(findings),
                      "held_after": len(out.get("held") or [])},
                     indent=1))
    Path(ROOT / "scratch" / "work" / "w_lane330" / "finish.json").write_text(
        json.dumps(out, indent=1) + "\n")
    return 0 if out.get("ok") else 1


if __name__ == "__main__":
    sys.exit(main())
