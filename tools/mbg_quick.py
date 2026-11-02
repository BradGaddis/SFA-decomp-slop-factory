#!/usr/bin/env python3
"""Score a wave's candidate source without touching src/ or config/.

`unit_score` exists in the MCP registry but is not served by the running server,
and `match.py score` reads build/GF7E01/<module>/src/<unit>.o - a path only an
install writes - so a wave iterating on a body under /var/tmp had no cheap way to
ask "what does the install chain measure for THIS file".  prepare_candidate is
that chain (registered compiler/flags, exceptions retry, post steps), so this is
a two-line wrapper that also prints the blame the agent needs.

    python3 tools/mbg_quick.py mbg0:fn_19_7CA0 /var/tmp/w_mbg/src/fn_19_7CA0.c
    python3 tools/mbg_quick.py mbg0:fn_19_7CA0 SRC --compiler GC/2.6 --post '...'
    python3 tools/mbg_quick.py mbg0:fn_19_7CA0 SRC --json

Exit code 0 only when the unit is exact (pct 100, relocations equal, no extra
sections, post succeeded), so a caller can chain it with `&&`.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--post", default="")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    out = prepare_candidate(args.unit, args.source, args.compiler, None, args.post)
    if not out.get("built"):
        print((out.get("error") or "does not compile").strip().splitlines()[-1:])
        return 2
    score = out["score"]
    ok = bool(score.get("ok")) and bool(out.get("post_ok", True))
    if args.json:
        print(json.dumps({"pct": score.get("pct"), "ok": ok,
                          "reloc_equal": score.get("reloc_equal"),
                          "extra_sections": score.get("extra_sections"),
                          "sections": score.get("sections"),
                          "compiler": out.get("compiler"),
                          "flags": out.get("flags"),
                          "post_ok": out.get("post_ok"),
                          "obj": out.get("obj")}, indent=1))
        return 0 if ok else 1
    print(f"{out['unit']}: pct={score.get('pct'):.2f} ok={ok} "
          f"reloc={score.get('reloc_equal')} extra={score.get('extra_sections')} "
          f"first_diff={score.get('first_diff')} compiler={out.get('compiler')} "
          f"post_ok={out.get('post_ok')} obj={out.get('obj')}")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
