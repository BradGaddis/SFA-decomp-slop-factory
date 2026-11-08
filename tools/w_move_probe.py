#!/usr/bin/env python3
"""One-shot shape probe for a statement-order unit: compile, score, show the diff.

`w_foldwall_show.py` prints the two streams side by side, but a reorder sweep needs
the *count* and the first few diverging words on one line per variant, because a
statement order that is wrong by one slot moves one line and leaves the rest equal.

    python3 tools/w_move_probe.py main:auto_fn_8008A1DC_text scratch/work/w_move/src/8008A1DC.c
    python3 tools/w_move_probe.py main:auto_fn_8008A1DC_text a.c --limit 12 --quiet

Prints:  pct  size(ok/diff)  ndiff  first_diff_offset
then, unless --quiet, every diverging word `off  R ...  C ...`.
Exit 0 when the candidate is installable (text, relocs, sections), else 1.
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None, help="comma separated, replaces the recipe")
    ap.add_argument("--post", default="")
    ap.add_argument("--limit", type=int, default=8)
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)

    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    flags = a.flags.split(",") if a.flags else None
    r = prepare_candidate(a.unit, a.source, a.compiler, flags, a.post)
    if not r.get("built", True) and r.get("error"):
        print("BUILD FAIL", r["error"][-800:])
        return 1
    import insn_diff  # noqa: PLC0415

    d = insn_diff.diff(Path(r["obj"]), Path(r["retail"]), limit=max(a.limit, 64))
    rows = d["first_differences"]
    first = rows[0]["offset"] if rows else "-"
    print(f"pct {d['text_pct']}  retail {d['retail_bytes']} cand {d['candidate_bytes']}  "
          f"ndiff {d['difference_count']}  first {first}  reloc {d['relocations_equal']}  "
          f"sections {d['sections_equal']}  installable {d['installable']}")
    if not a.quiet:
        for row in rows[: a.limit]:
            print(f"  {row['offset']}  R {row['retail']:30s} C {row['candidate']}")
    return 0 if d["installable"] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
