#!/usr/bin/env python3
"""Control-flow map for one giant `auto_*_text` unit.

The 7 remaining large bodies are single 6-12 KB functions; reading 3,000
disassembly lines linearly hides the shape. This prints the basic blocks with
their branch edges, call list and store profile so the reconstruction can be
planned block by block, then a `--block N` dump for the one being written.

    python3 tools/w_auto_c_cfg.py auto_fn_80059348_text
    python3 tools/w_auto_c_cfg.py auto_fn_80059348_text --block 7
"""
from __future__ import annotations

import argparse
import re
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "build" / "GF7E01" / "asm"

LINE = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8}  [0-9A-F ]{11} \*/\t(\S+)(?:\s+(.*))?$")
LABEL = re.compile(r"^(\.L_[0-9A-F]+):")


def parse(unit: str) -> list[tuple[str, str, str, str]]:
    """[(label_or_empty, addr, mnemonic, operand)] in file order."""
    out = []
    label = ""
    for raw in (ASM / f"{unit}.s").read_text().splitlines():
        m = LABEL.match(raw)
        if m:
            label = m.group(1)
            continue
        m = LINE.match(raw)
        if m:
            out.append((label, m.group(1), m.group(2), (m.group(3) or "").strip()))
            label = ""
    return out


def blocks(rows):
    leaders = {rows[0][1]}
    for i, (lab, addr, mn, op) in enumerate(rows):
        if lab:
            leaders.add(addr)
        if mn == "b" or mn == "bl" or mn == "blr":
            if i + 1 < len(rows):
                leaders.add(rows[i + 1][1])
    order = [a for _, a, _, _ in rows]
    leaders = [a for a in order if a in leaders]
    idx = {a: i for i, a in enumerate(order)}
    out = []
    for k, start in enumerate(leaders):
        end = idx[leaders[k + 1]] if k + 1 < len(leaders) else len(rows)
        out.append(rows[idx[start]:end])
    return out


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--block", type=int, default=None)
    ap.add_argument("--calls", action="store_true")
    args = ap.parse_args()
    rows = parse(args.unit)
    bs = blocks(rows)
    if args.block is not None:
        for lab, addr, mn, op in bs[args.block]:
            print(f"{addr}  {mn:12s} {op}")
        return 0
    print(f"{args.unit}: {len(rows)} insns, {len(bs)} blocks")
    for n, b in enumerate(bs):
        ops = Counter(mn for _, _, mn, _ in b)
        calls = [op for _, _, mn, op in b if mn == "bl"]
        stores = [op for _, _, mn, op in b if mn in ("stfs", "stb", "sth", "stw")]
        brs = [(mn, op) for _, _, mn, op in b if mn.startswith("b")]
        print(f"\n[{n}] {b[0][1]}..{b[-1][1]}  {len(b)} insns  calls={len(calls)}"
              f"  stfs={ops['stfs']}  stw={ops['stw']}")
        print(f"    br: {brs[-3:] if brs else '-'}")
        if calls:
            print(f"    calls: {calls}")
        if stores and any(o.startswith("0x") or o.startswith("-0x") for o in stores):
            print(f"    stores: {stores[:6]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
