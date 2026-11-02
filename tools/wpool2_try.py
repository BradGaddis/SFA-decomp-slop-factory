#!/usr/bin/env python3
"""Compile+autopost+score one candidate and optionally print the aligned listing.

`prepare_candidate` is the exact chain the integrator's preflight runs, so a unit that
this tool accepts is not re-rejected at submit.  `--probe` then prints the full
index-aligned retail-vs-candidate stream (the length delta is what a first-diff hides).

    python3 tools/wpool2_try.py m8:fn_11_B24C cand.c --probe
    python3 tools/wpool2_try.py m8:fn_11_B24C cand.c --compiler GC/1.0 --flags "-O4,p"
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

from handlers.lanes import prepare_candidate  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--post", default="")
    ap.add_argument("--probe", action="store_true")
    ap.add_argument("--only-diff", action="store_true")
    ap.add_argument("--ctx", type=int, default=3)
    a = ap.parse_args(argv)
    flags = a.flags.split() if a.flags else None
    out = prepare_candidate(a.unit, a.src, a.compiler, flags, a.post)
    if not out.get("built"):
        print(json.dumps({"built": False, "error": out.get("error", "")[-1200:]}, indent=1))
        return 2
    s = out["score"]
    summary = {
        "unit": a.unit, "built": True, "compiler": out["compiler"],
        "flags": out["flags"], "pct": s.get("pct"), "ok": s.get("ok"),
        "reloc_equal": s.get("reloc_equal"), "sections": s.get("sections"),
        "extra_sections": s.get("extra_sections"), "first_diff": s.get("first_diff"),
    }
    print(json.dumps(summary, indent=1))
    if a.probe:
        import subprocess  # noqa: PLC0415
        cmd = [sys.executable, str(ROOT / "tools" / "poolgrind_probe.py"), a.unit, a.src,
               "--compiler", out["compiler"], "--flags", " ".join(out["flags"])]
        if a.only_diff:
            cmd += ["--only-diff", "--ctx", str(a.ctx)]
        subprocess.run(cmd, cwd=str(ROOT))
    return 0 if s.get("ok") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
