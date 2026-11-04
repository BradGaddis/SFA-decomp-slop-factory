#!/usr/bin/env python3
"""Repair the compile errors that keep 75 of the slice's lifted bodies from being measurable.

They are not semantic: m2c emits `void *` locals and then adds offsets to them, which C
forbids, and it emits `M2C_UNK` without a typedef. The body underneath may be right, and an
unmeasurable body is not evidence of anything. This rewrites the illegal arithmetic into
byte-pointer arithmetic, adds the missing typedef and the types header, then compiles.

    python3 tools/w_r2p4_repair.py --out /var/tmp/w_r2p4/rep --units /var/tmp/w_r2p4/nc.json

Writes <out>/<module>__<unit>.c and prints which files compile now.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def void_names(text: str) -> set[str]:
    names = set()
    for m in re.finditer(r"\bvoid\s*\*\s*(\w+)", text):
        names.add(m.group(1))
    return names


def repair(text: str) -> str:
    if '#include "types.h"' not in text:
        text = '#include "types.h"\n' + text
    names = void_names(text)
    for name in sorted(names, key=len, reverse=True):
        # `name + k` / `name - k` where name is a void* local
        text = re.sub(r"(?<![\w.>])%s\s*([+-])\s*" % re.escape(name),
                      lambda m, n=name: f"(u8 *){n} {m.group(1)} ", text)
    text = text.replace("(u8 *)(u8 *)", "(u8 *)")
    # a declaration must not become `(u8 *)name name`
    for name in names:
        text = text.replace(f"void *(u8 *){name} ", f"void *{name} ")
    return text


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args(argv)
    os.environ["SFA_NO_RECORD"] = "1"
    import match as M
    rows = json.loads(Path(a.units).read_text())
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    ok = 0
    for row in rows:
        unit, src = row["unit"], row["src"]
        if not Path(src).is_file():
            continue
        text = repair(Path(src).read_text())
        target = out / (unit.replace(":", "__") + ".c")
        target.write_text(text)
        good, log = M.build(target, out / (target.stem + ".o"), "GC/2.6", ["-O4,p"])
        if good:
            ok += 1
            print(f"compiles {unit}")
        else:
            first = [l for l in log.splitlines() if "Error" in l][:1]
            print(f"still    {unit} {first[0][:90] if first else ''}")
    print(f"{ok}/{len(rows)} compile after repair")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
