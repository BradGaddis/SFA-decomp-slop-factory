#!/usr/bin/env python3
"""lane364: turn measure.json into one `wall` finding per open unit.

Calls the same handler the MCP `wave_findings` tool wraps, so the rows land in
finding/finding_unit exactly as a tool call would. Pay-forward ledger: every
unit the lane leaves open gets its measured tuple and a named wall.

    python3 tools/w_lane364_findings.py --model scratch/work/w_lane364/measure.json \
        --wave lane364 --skip m8:fn_11_8B44 m8:fn_11_107E8
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--model", required=True)
    ap.add_argument("--wave", default="lane364")
    ap.add_argument("--skip", nargs="*", default=[])
    args = ap.parse_args()

    rows = json.loads(Path(args.model).read_text())
    skip = set(args.skip)
    findings = []
    for r in rows:
        if r["unit"] in skip:
            continue
        bag = " ".join(f"+{v}x{k}" for k, v in (r.get("opcode_bag") or {}).items()) or "none"
        robag = " ".join(f"-{v}x{k}"
                         for k, v in (r.get("opcode_bag_retail_only") or {}).items()) or "none"
        sz = r.get("size") or {}
        fs = r.get("first_structural") or {}
        if r.get("error"):
            wall = "compile/persist blocker: " + str(r["error"])[:180]
        elif r.get("multiset_equal"):
            wall = "scheduling/slot-only: word multiset equal, order differs"
        else:
            wall = (f"opcode-multiset: candidate-only [{bag}] retail-only [{robag}]")
        findings.append({
            "unit": r["unit"], "module": "m8", "klass": "wall", "topic": "wall",
            "claim": (f"open: {wall}. measured tuple seq={r.get('seq_exact')} "
                      f"folded={r.get('folded_exact')} .text={sz.get('cand')}/"
                      f"{sz.get('retail')} words (delta {sz.get('delta')}) "
                      f"compiler={r.get('compiler')} post=all."),
            "evidence": (f"body_report post=all on {r.get('src')} -> seq "
                         f"{r.get('seq_exact')}, folded {r.get('folded_exact')}, .text "
                         f"{sz.get('cand')}/{sz.get('retail')}; first structural "
                         f"{fs.get('off')} {fs.get('retail')} vs {fs.get('candidate')}"),
            "confidence": "medium",
            "recipe": f"{r.get('compiler')} {' '.join(r.get('flags') or [])} | post all",
            "source": r.get("src") or "",
        })

    from handlers import database  # noqa: PLC0415
    res = database.wave_findings(findings=findings, wave=args.wave)
    print(json.dumps(res)[:600])
    print(f"recorded {len(findings)} findings")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
