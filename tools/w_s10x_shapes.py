#!/usr/bin/env python3
"""Shape census for the w_slice10x slice: cluster the retail asm so identical work is done once.

Two units with the same mnemonic skeleton usually differ only in field offsets and symbol
names, and one authored body closes both. The census prints the families, biggest first,
so the wave works a family rather than a unit.
"""
from __future__ import annotations

import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

INV = Path("/var/tmp/w_s10x/inv.json")
OUT = Path("/var/tmp/w_s10x/shapes.json")


def skeleton(path: Path) -> list[str]:
    if not path.is_file():
        return ["<no asm>"]
    out = []
    for line in path.read_text(errors="replace").splitlines():
        m = re.match(r"\s*/\*[^*]*\*/\s+(\S+)(.*)$", line)
        if not m:
            continue
        mn, ops = m.group(1), m.group(2).strip()
        if mn.startswith("."):
            continue
        out.append(mn)
    return out


def main() -> int:
    rows = [r for r in json.loads(INV.read_text()) if r["text"]]
    fam = defaultdict(list)
    sk = {}
    for r in rows:
        s = skeleton(Path(r["asm"]))
        key = " ".join(s)
        sk[r["unit"]] = s
        fam[key].append(r["unit"])
    groups = sorted(fam.items(), key=lambda kv: -len(kv[1]))
    print(f"{len(rows)} units -> {len(groups)} shapes")
    bins = Counter(min(len(k.split()), 60) for k in fam)
    print("instruction count histogram:", dict(sorted(bins.items())))
    rows_out = []
    for key, us in groups:
        rows_out.append({"key": key, "n": len(us), "units": us,
                         "insns": len(key.split()) if key else 0})
    OUT.write_text(json.dumps(rows_out, indent=0))
    for key, us in groups[:25]:
        print(f"\n--- {len(us)}x  [{len(key.split())} insn]  e.g. {us[0]}")
        toks = key.split()
        print("   ", " ".join(toks[:26]) + (" ..." if len(toks) > 26 else ""))
    multi = sum(1 for k, v in groups if len(v) > 1)
    print(f"\nfamilies with >1 member: {multi}, units in them: {sum(len(v) for k, v in groups if len(v) > 1)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
