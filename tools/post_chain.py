#!/usr/bin/env python3
"""CLI twin of the `post_chain` MCP tool.

WHY THIS EXISTS
---------------
Several lane briefs name `python3 tools/post_chain.py <unit> ...` as the way to preview a
canonical chain, but no such file existed - the tool is MCP-only, so the documented command
failed (lane233 #700). This wrapper calls the same handler so both spellings behave identically.

    python3 tools/post_chain.py <unit> [--src ...] [--compiler ...] [--flags "-O4,p"]
                                 [--post all] [--fixes 'a,b'] [--no-verify]

`--post` and `--fixes` are synonyms (the handler takes either). Exit code 0 when the chain
reproduced retail (`post_ok`), 1 otherwise, so a shell `&&` chain can rely on it.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))


def main(argv: list[str]) -> int:
    import argparse  # noqa: PLC0415

    from handlers.protofast import post_chain  # noqa: PLC0415
    from argvutil import parse  # noqa: PLC0415

    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--src", default=None)
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--post", default="")
    ap.add_argument("--fixes", default="")
    ap.add_argument("--no-verify", action="store_true")
    a = parse(ap, argv)
    flags = a.flags.split() if a.flags else None
    chain = a.post or a.fixes
    out = post_chain(a.unit, src=a.src, compiler=a.compiler, flags=flags, fixes=chain,
                     verify_image=False)
    print(json.dumps(out, indent=1, default=str))
    return 0 if out.get("post_ok") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
