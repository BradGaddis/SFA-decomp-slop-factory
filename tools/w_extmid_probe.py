#!/usr/bin/env python3
"""w_extmid probe: score a candidate through the install chain, then align its
instruction stream against retail (sequence alignment, not positional).

    python3 tools/w_extmid_probe.py main:fn_X /var/tmp/w_extmid/src/fn_X.c [--compiler GC/1.3] [--flags -O4,p]

Unlike tools/insn_diff.py this applies the unit's registered post steps (extab_rename,
autopost, ...) before aligning, so the private/retail symbol names line up and the
alignment shows the real body differences instead of a rename cascade.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import insn_diff  # noqa: E402
from handlers import lanes  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", nargs="*")
    ap.add_argument("--post", default="")
    ap.add_argument("--align", action="store_true")
    ap.add_argument("--context", type=int, default=2)
    ap.add_argument("--limit", type=int, default=25)
    args = ap.parse_args(argv)
    out = lanes.prepare_candidate(args.unit, args.source, args.compiler, args.flags,
                                 args.post)
    if not out.get("built"):
        print("BUILD FAILED")
        print(out.get("error"))
        return 1
    s = out["score"]
    print(json.dumps({k: s.get(k) for k in ("pct", "ok", "reloc_equal", "text_bytes",
                                           "candidate_bytes", "sections_extra")},
                     indent=1))
    print(f"compiler={out['compiler']} flags={' '.join(out['flags'])}")
    print(f"obj={out['obj']}")
    if args.align:
        print(insn_diff.align(Path(out["obj"]), Path(out["retail"]), args.context))
    else:
        d = insn_diff.diff(Path(out["obj"]), Path(out["retail"]), args.limit)
        print(json.dumps(d, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
