#!/usr/bin/env python3
"""lane364: finish the lane with one finding row per held unit.

The lane_finish gate only inspects the rows passed in the call, so a lane whose
findings were written earlier still has to resend them. This builds the batch
from w_lane364_measure.json (one row per unit) plus the closed-unit rows, then
calls the same handler the MCP tool wraps.

    python3 tools/w_lane364_finish.py --model scratch/work/w_lane364/measure.json \
        --lane lane364 --closed m8:fn_11_8B44=m8__fn_11_8B44.c:GC/1.3.2 ...
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

CLOSED = {
    "m8:fn_11_8B44": {
        "klass": "close", "confidence": "high",
        "claim": ("CLOSED byte-exact (408 B). Body "
                  "scratch/work/w_lane364/closed/m8__fn_11_8B44.c; alloc-family house style: "
                  "`extern u8 *fn_8003D1D4();` with no prototype + `extern u8 lbl_802B2900[]` "
                  "and pass the array (a prototype/&lbl emits `addi r0,r3,0` where retail has "
                  "`mr r0,r3`); `s16 sv[3]; sv[0]=*(u32*)(obj+0x90)`; `f32 vec[3] "
                  "__attribute__((aligned(16)))` after sv gives retail's stwux frame; masks "
                  "applied at the use (`fn(..., c2 & 1)`) flip the ternary polarity to retail's "
                  "bne+b."),
        "evidence": ("unit_sections m8:fn_11_8B44 ok=true pct=100; "
                     "GC/1.3.2 -O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off post=all"),
        "recipe": "GC/1.3.2 -O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off | post all",
    },
    "m8:fn_11_107E8": {
        "klass": "close", "confidence": "high",
        "claim": ("CLOSED byte-exact (532 B). Body "
                  "scratch/work/w_lane364/closed/m8__fn_11_107E8.c; size AND word multiset "
                  "were already equal, only order/slots differed. Closing lever: the "
                  "per-branch block-scope temporaries must be declared `Pair p;` FIRST (then "
                  "out, then u32 v[3]) in BOTH branches - that moves the positive branch's "
                  "slots to retail's 0x08/0x10/0x28 and the body matches; `Pair out;` first "
                  "mirrors the slots and pins seq at 77.44."),
        "evidence": ("unit_sections m8:fn_11_107E8 ok=true pct=100; "
                     "measure_batch of 6 in-block declaration orders: 3 -> 77.44, 3 -> 100"),
        "recipe": "GC/1.3 -O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off | post all",
    },
}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--model", required=True)
    ap.add_argument("--lane", default="lane364")
    ap.add_argument("--wave", default="lane364")
    ap.add_argument("--release", action="store_true")
    args = ap.parse_args()

    rows = json.loads(Path(args.model).read_text())
    findings = []
    for r in rows:
        unit = r["unit"]
        if unit in CLOSED:
            row = dict(CLOSED[unit], unit=unit, module="m8")
            findings.append(row)
            continue
        bag = " ".join(f"+{v}x{k}" for k, v in (r.get("opcode_bag") or {}).items()) or "none"
        robag = " ".join(f"-{v}x{k}"
                         for k, v in (r.get("opcode_bag_retail_only") or {}).items()) or "none"
        sz = r.get("size") or {}
        fs = r.get("first_structural") or {}
        if r.get("error"):
            wall = "compile/persist blocker: " + str(r["error"]).replace("\n", " ")[:150]
        elif r.get("multiset_equal"):
            wall = "scheduling/slot-only: word multiset equal, order differs"
        else:
            wall = f"opcode-multiset: candidate-only [{bag}] retail-only [{robag}]"
        findings.append({
            "unit": unit, "module": "m8", "klass": "wall", "topic": "wall",
            "confidence": "medium",
            "claim": (f"open: {wall}. measured tuple seq={r.get('seq_exact')} "
                      f"folded={r.get('folded_exact')} .text={sz.get('cand')}/"
                      f"{sz.get('retail')} words compiler={r.get('compiler')} post=all."),
            "evidence": (f"body_report post=all on {r.get('src')} -> seq "
                         f"{r.get('seq_exact')}, folded {r.get('folded_exact')}, .text "
                         f"{sz.get('cand')}/{sz.get('retail')}; first structural "
                         f"{fs.get('off')} {fs.get('retail')} vs {fs.get('candidate')}"),
            "recipe": f"{r.get('compiler')} {' '.join(r.get('flags') or [])} | post all",
        })
    # closure rows for the two closed units, in case measure.json predates them
    have = {f["unit"] for f in findings}
    for unit, row in CLOSED.items():
        if unit not in have:
            findings.append(dict(row, unit=unit, module="m8"))

    from handlers import kit  # noqa: PLC0415
    res = kit.lane_finish(lane=args.lane, findings=findings,
                          release=args.release, wave=args.wave)
    print(json.dumps({k: v for k, v in res.items()
                      if k not in ("without_finding",)}, indent=1)[:1500])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
