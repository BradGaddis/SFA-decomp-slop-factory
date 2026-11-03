#!/usr/bin/env python3
"""w_jt5b: census the dynamic-frame (`stwux`) family and rank it for a sweep.

The prologue

    clrlwi r11, r1, 28 ; mr r12, r1 ; subfic r11, r11, -N ; stwux r1, r1, r11

is what MWCC emits when a local needs 16-byte alignment (measured idiom: a local array declared
`__attribute__((aligned(16)))`, frame size = array size + 0x20). tools/jt5b url...

This prints one row per unit that carries it: module, unit, retail .text size, queue blocker,
whether the unit is still unmatched, the frame size N, and the number of stores to the r12 save
area (a cheap proxy for how much the prologue alone dominates a small member).

    python3 tools/w_jt5b_family.py [--json PATH] [--min-bytes N] [--max-bytes N]
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
ASM = ROOT / "build" / "GF7E01"


def module_of(path: Path) -> str:
    # build/GF7E01/asm/<unit>.s          -> main
    # build/GF7E01/<module>/asm/<u>.s    -> <module>
    parent = path.parent.parent
    return "main" if parent == ASM else parent.name


def scan() -> list[dict]:
    out = []
    for p in sorted(ASM.rglob("asm/*.s")):
        text = p.read_text(errors="replace")
        if "stwux" not in text:
            continue
        m = re.search(r"subfic\s+r11, r11, -0x([0-9A-Fa-f]+)", text)
        frame = int(m.group(1), 16) if m else 0
        words = len(re.findall(r"^/\* [0-9A-Fa-f]+ [0-9A-Fa-f]+  (?:[0-9A-Fa-f]{2} ){4}",
                               text, re.M))
        saves = len(re.findall(r"\tstw\s+r\d+, -0x[0-9A-Fa-f]+\(r12\)", text))
        funcs = len(re.findall(r"^\.fn\s", text, re.M))
        out.append({"unit": p.stem, "module": module_of(p), "asm": str(p),
                    "words": words, "frame": frame, "saves": saves, "funcs": funcs})
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", default="")
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--max-bytes", type=int, default=1 << 30)
    ap.add_argument("--unmatched-only", action="store_true", default=True)
    ap.add_argument("--all", action="store_true")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=60)
    state = {(m, n): (s,) for m, n, s in conn.execute(
        "select module, name, status from unit")}
    size = {(m, n): s for m, n, s in conn.execute(
        "select module, name, text_size from unit")}
    queue = {(m, n): (bl, det) for m, n, bl, det in conn.execute(
        "select module, unit, blocker, detail from queue")}
    conn.close()
    rows = scan()
    for r in rows:
        key = (r["module"], r["unit"])
        r["status"] = state.get(key, ("missing",))[0]
        r["queue_blocker"] = queue.get(key, ("", ""))[0]
        r["bytes"] = size.get(key, r["words"] * 4)
    if not a.all:
        rows = [r for r in rows if r["status"] != "matched"]
    rows = [r for r in rows if a.min_bytes <= r["bytes"] <= a.max_bytes]
    rows.sort(key=lambda r: r["bytes"])
    for r in rows:
        print(f"{r['module']:6s} {r['unit']:26s} {r['bytes']:6d}B words={r['words']:5d} "
              f"fn={r['funcs']:2d} frame=0x{r['frame']:03X} saves={r['saves']:2d} "
              f"status={r['status']:10s} blocker={r['queue_blocker']}")
    print(f"# {len(rows)} units")
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
        print(f"-> {a.json}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
