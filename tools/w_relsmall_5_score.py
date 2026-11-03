#!/usr/bin/env python3
"""Score a w_relsmall_5 candidate the way the installer will, and record it.

One measurement per (module, unit) in /var/tmp/w_relsmall_5/wave.db so a family
pass is a query, not a log scrape.  `--probe` prints the index-aligned retail vs
candidate listing (the length delta a first-diff hides).

    python3 tools/w_relsmall_5_score.py mbg0:fn_19_4DE0 src.c
    python3 tools/w_relsmall_5_score.py mbg0:fn_19_4DE0 src.c --probe --ctx 4
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WAVE = Path("/var/tmp/w_relsmall_5")
DB = WAVE / "wave.db"


def conn() -> sqlite3.Connection:
    WAVE.mkdir(parents=True, exist_ok=True)
    c = sqlite3.connect(DB)
    c.execute("""create table if not exists score(
        module text, unit text, src text, compiler text, flags text,
        pct real, ok int, reloc_equal int, extra text, first_diff int,
        bytes int, note text, ts real, primary key(module, unit))""")
    c.execute("""create table if not exists try(
        module text, unit text, variant text, pct real, built int, err text, ts real)""")
    return c


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--post", default="")
    ap.add_argument("--probe", action="store_true")
    ap.add_argument("--diff", action="store_true", help="only differing instructions")
    ap.add_argument("--ctx", type=int, default=3)
    a = ap.parse_args(argv)
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    flags = a.flags.split() if a.flags else None
    out = prepare_candidate(a.unit, a.src, a.compiler, flags, a.post)
    c = conn()
    module, _, unit = a.unit.partition(":")
    if not out.get("built"):
        c.execute("insert or replace into try values(?,?,?,?,?,?,?)",
                  (module, unit, str(a.src), 0.0, 0, (out.get("error") or "")[-800:], time.time()))
        c.commit()
        print(json.dumps({"unit": a.unit, "built": False,
                          "error": (out.get("error") or "")[-1200:]}, indent=1))
        return 2
    s = out["score"]
    print(json.dumps({"unit": a.unit, "built": True, "compiler": out["compiler"],
                      "flags": out["flags"], "pct": s.get("pct"), "ok": s.get("ok"),
                      "reloc_equal": s.get("reloc_equal"),
                      "extra_sections": s.get("extra_sections"),
                      "first_diff": s.get("first_diff"),
                      "sections": s.get("sections")}, indent=1))
    c.execute("insert or replace into score values(?,?,?,?,?,?,?,?,?,?,?,?,?)",
              (module, unit, str(a.src), out["compiler"], " ".join(out["flags"]),
               s.get("pct") or 0.0, 1 if s.get("ok") else 0,
               1 if s.get("reloc_equal") else 0,
               ",".join(s.get("extra_sections") or []), s.get("first_diff") or -1,
               (s.get("sections") or {}).get(".text") and 0 or 0, "", time.time()))
    c.commit()
    if a.probe:
        cmd = [sys.executable, str(ROOT / "tools" / "poolgrind_probe.py"), a.unit, a.src,
               "--compiler", out["compiler"], "--flags", " ".join(out["flags"])]
        if a.diff:
            cmd += ["--only-diff", "--ctx", str(a.ctx)]
        subprocess.run(cmd, cwd=str(ROOT))
    return 0 if s.get("ok") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
