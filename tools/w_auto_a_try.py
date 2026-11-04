#!/usr/bin/env python3
"""w_auto_a's tight measurement loop: compile one candidate, score, diff, sections.

One command per iteration so a body can be turned over in a second:
  python3 tools/w_auto_a_try.py main:auto_fn_X /var/tmp/w_auto_a/src/X.c [--align] [-n 30]

Prints pct, reloc equality, section differences, defined-symbol differences, and
(word or aligned) instruction differences. Exit 0 only when the unit is installable
by unit_sections' rule: every section equal and defined text symbols equal.
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

os.environ.setdefault("SFA_NO_RECORD", "1")

import match as M  # noqa: E402
import insn_diff as ID  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", nargs="*")
    ap.add_argument("--flagstr", help="semicolon-separated flag list (survives leading dashes)")
    ap.add_argument("--post", default="")
    ap.add_argument("--align", action="store_true")
    ap.add_argument("-n", "--limit", type=int, default=24)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)

    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    flags = a.flags
    if a.flagstr:
        flags = [f for f in a.flagstr.split(";") if f]
    elif flags and len(flags) == 1 and "," in flags[0]:
        flags = [f for f in flags[0].split(",") if f]
    out = prepare_candidate(a.unit, a.source, a.compiler, flags, a.post)
    if not out.get("built"):
        print(f"{a.unit}: DOES NOT COMPILE")
        print((out.get("error") or "")[-1500:])
        return 1
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    retail = Path(out["retail"])
    cand = Path(out["obj"])
    sc = out["score"]

    from unit_sections import compare, _defined_text  # noqa: PLC0415
    sec = compare(module, stem, cand, retail)
    got, want = _defined_text(cand), _defined_text(retail)
    if want and got != want:
        sec.append(f"defined symbols {got} but retail has {want}")

    res = ID.diff(cand, retail, a.limit)
    if a.json:
        print(json.dumps({"pct": sc.get("pct"), "reloc_equal": sc.get("reloc_equal"),
                          "sections": sec, "diff": res}, indent=1))
        return 0 if not sec else 2

    print(f"{a.unit}: pct={sc.get('pct')} reloc_equal={sc.get('reloc_equal')} "
          f"compiler={out['compiler']} flags={' '.join(out['flags'])}")
    print(f"  text {res['candidate_bytes']}B vs {res['retail_bytes']}B, "
          f"{res['difference_count']} differing words")
    if sec:
        print("  SECTIONS: " + "; ".join(sec))
    for d in res["relocation_deltas"]:
        print("  reloc " + d)
    if a.align:
        print(ID.align(cand, retail))
    else:
        for row in res["first_differences"]:
            print(f"  {row['offset']}  R {row['retail']}")
            print(f"           C {row['candidate']}")
    return 0 if not sec else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
