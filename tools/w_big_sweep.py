#!/usr/bin/env python3
"""Measure every surviving C candidate for the w_big slice and keep the best.

Candidates are the lift/fix trees under /var/tmp. asm-block transcriptions are skipped
(the installer refuses them). Each candidate is scored with its unit's likely recipe
(GC/1.3 then GC/2.6, -O4,p, exceptions on) and the best result per unit is printed and
written to /var/tmp/w_big/best_cand.json.

    MWCC_TMP=/var/tmp/w_big/tmp python3 tools/w_big_sweep.py [--jobs 3]
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

UNITS = json.load(open("/tmp/opencode/big.json"))["units"]
OUT = Path("/var/tmp/w_big/best_cand.json")
RECIPES = [
    ("GC/1.3", ["-O4,p", "-Cpp_exceptions", "on"]),
    ("GC/2.6", ["-O4,p", "-Cpp_exceptions", "on"]),
    ("GC/1.3", ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    ("GC/2.6", ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
]


def candidates(stem: str) -> list[Path]:
    out = []
    for root in ("/var/tmp", "/tmp/opencode"):
        for dp, dn, fn in os.walk(root):
            dn[:] = [d for d in dn if not d.startswith(".")]
            for f in fn:
                s, ext = os.path.splitext(f)
                if ext.lower() in (".c", ".cpp", ".cp") and s == stem:
                    p = os.path.join(dp, f)
                    try:
                        if os.path.getsize(p) > 400_000:
                            continue
                        head = open(p, errors="replace").read(6000)
                    except OSError:
                        continue
                    if "asm void" in head or "__asm" in head:
                        continue
                    out.append(Path(p))
    return out


def measure(unit: str, src: Path) -> tuple[float, str, list[str], str] | None:
    from handlers.lanes import prepare_candidate
    best = None
    for comp, flags in RECIPES:
        try:
            o = prepare_candidate(unit, str(src), comp, flags, "")
        except Exception:  # noqa: BLE001
            continue
        if not o.get("built"):
            continue
        s = o.get("score") or {}
        pct = s.get("pct") or 0.0
        if best is None or pct > best[0]:
            best = (pct, comp, flags, str(src))
        if pct == 100.0:
            break
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    tasks = []
    for u in UNITS:
        stem = u.split(":")[1]
        for c in candidates(stem)[:8]:
            tasks.append((u, c))
    print(f"{len(tasks)} (unit, candidate) pairs", flush=True)
    best: dict[str, tuple] = {}

    def one(t):
        u, c = t
        r = measure(u, c)
        return u, c, r

    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        for u, c, r in pool.map(one, tasks):
            if r is None:
                continue
            if u not in best or r[0] > best[u][0]:
                best[u] = r
    data = {u: {"pct": v[0], "compiler": v[1], "flags": v[2], "src": v[3]}
            for u, v in sorted(best.items(), key=lambda kv: -kv[1][0])}
    OUT.write_text(json.dumps(data, indent=1))
    for u, v in list(data.items()):
        print(f"{v['pct']:7.3f}  {u}  {v['compiler']}  {v['src']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
