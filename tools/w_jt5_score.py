#!/usr/bin/env python3
"""w_jt5: score one candidate against a retail unit and show the first divergence.

Compiles through `handlers.lanes.prepare_candidate` (the installer's own preflight path) so a
green result here is a unit the installer keeps. The aligned listing is produced from the
object `prepare_candidate` already built, so the score and the listing always describe the
same object - a listing from a second compile has been the source of two phantom findings.

    python3 tools/w_jt5_score.py m2:fn_6_CF40 /var/tmp/w_jt5/cand/cf40.c \
        --flags "-O4,p -opt noloop" [--diff] [--ctx 6] [--compiler GC/1.3]

Writes nothing into the project tree except the object prepare_candidate puts under
build/scratch (through the shared code path).
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402


def disasm(obj: Path) -> list[str]:
    p = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)])
    out = []
    for line in p.stdout.splitlines():
        m = re.match(r"\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} )+\s*(.*)$", line)
        if m:
            out.append(re.sub(r"\s+", " ", m.group(1)).strip())
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="-O4,p -opt noloop")
    ap.add_argument("--post", default="")
    ap.add_argument("--diff", action="store_true")
    ap.add_argument("--ctx", type=int, default=4)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)

    flags = a.flags.split() if a.flags else None
    out = prepare_candidate(a.unit, a.src, a.compiler, flags, a.post)
    if not out.get("built"):
        print("COMPILE FAILED\n" + (out.get("error") or ""), file=sys.stderr)
        return 2
    score = out.get("score") or {}
    if a.json:
        print(json.dumps({"unit": out["unit"], "module": out["module"],
                          "compiler": out["compiler"], "flags": out["flags"],
                          "pct": score.get("pct"), "ok": score.get("ok"),
                          "reloc_equal": score.get("reloc_equal"),
                          "sections": score.get("sections")}, indent=1))
        return 0
    print(f"# {out['module']}:{out['unit']}  compiler={out['compiler']}  "
          f"flags={' '.join(out['flags'])}")
    print(f"# pct={score.get('pct')}  ok={score.get('ok')}  "
          f"reloc_equal={score.get('reloc_equal')}")
    secs = score.get("sections") or {}
    bad = {k: v for k, v in secs.items() if v != "ok"}
    print(f"# sections={secs or '{}'}")
    if bad:
        print(f"# NON-OK SECTIONS: {bad}")
    if not a.diff:
        return 0

    module, _, unit = a.unit.partition(":")
    if not unit:
        module, unit = "main", module
    paths = M.unit_paths(module, unit)
    r = disasm(paths["retail"])
    c = disasm(Path(out["obj"]))
    n = max(len(r), len(c))
    same = sum(1 for i in range(n)
               if (r[i] if i < len(r) else "<end>") == (c[i] if i < len(c) else "<end>"))
    print(f"# retail {len(r)} words, candidate {len(c)} words, positional {same}/{n}")
    shown = -10**9
    for i in range(n):
        rw = r[i] if i < len(r) else "<end>"
        cw = c[i] if i < len(c) else "<end>"
        if rw == cw:
            continue
        if shown > -10**9 and i - shown > a.ctx:
            print("        ...")
        print(f"{i:4d} !! R {rw:44s} | C {cw}")
        shown = i
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
