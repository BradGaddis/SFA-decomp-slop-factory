#!/usr/bin/env python3
"""w_switch_blocks: turn a dispatcher's split asm into case blocks and cluster them.

The three 17 KB decoders are one algorithm with 256 table entries over ~130
distinct bodies. Authoring 130 bodies by hand is not the job; finding that they
are N templates instantiated with different constants is. This tool

  1. parses the unit asm into (offset, insn, branch-target) rows,
  2. finds the single `bctr` dispatch and reads its jump table from the sibling
     `.data` unit (entry -> body offset),
  3. splits the reachable code into basic blocks,
  4. reports, per table entry, the body's instruction count and its template
     fingerprint (immediates, labels and stack offsets replaced by holes),
  5. prints the distinct templates largest-first, so a generator can be written
     once per template instead of once per case.

    python3 tools/w_switch_blocks.py --unit main:fn_801C2794
    python3 tools/w_switch_blocks.py --unit main:fn_801C2794 --template 3
"""
from __future__ import annotations

import argparse
import collections
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

ROW = re.compile(r"/\* ([0-9A-F]{8}) [0-9A-F]{8}  [0-9A-F ]+ \*/\t(.*)")


def parse(asm: Path) -> tuple[str, list[tuple[int, str]]]:
    """(function name, [(offset, 'mnemonic operands')]) for the first .fn."""
    fn = ""
    rows = []
    base = None
    for line in asm.read_text().splitlines():
        if line.startswith(".fn "):
            fn = line.split()[1].rstrip(",")
        m = ROW.match(line)
        if m:
            rows.append((int(m.group(1), 16), m.group(2).strip()))
    if rows:
        base = rows[0][0]
        rows = [(o - base, i) for o, i in rows]
    return fn, rows


def branch_target(insn: str) -> int | None:
    m = re.match(r"^b\w*\s+\.L_([0-9A-Fa-f]+)", insn)
    if m:
        return int(m.group(1), 16)
    return None


def table_entries(module: str, unit: str, fn: str, count: int) -> list[int]:
    """Read the sibling .data unit and return the table entries as body offsets."""
    import subprocess  # noqa: PLC0415

    base = int(unit_offset(module, unit))
    out = []
    for data_unit in data_units(module):
        src = asm_dir(module) / f"{data_unit}.s"
        if not src.is_file():
            continue
        text = src.read_text()
        for m in re.finditer(r"\.obj (jumptable_\w+), global\n((?:\t\.4byte .*\n)+)", text):
            body = m.group(2)
            vals = re.findall(r"\.4byte ([^+\n]+)\+0x([0-9A-Fa-f]+)", body)
            if vals and vals[0][0].strip() == fn:
                out = [int(v[1], 16) for v in vals]
                if len(out) >= count:
                    return out[:count]
    return out


def asm_dir(module: str) -> Path:
    d = ROOT / "build" / "GF7E01" / module / "asm"
    return d if d.is_dir() else ROOT / "build" / "GF7E01" / "asm"


def data_units(module: str) -> list[str]:
    return [p.stem for p in sorted(asm_dir(module).glob("*_data.s"))]


def unit_offset(module: str, unit: str) -> int:
    asm = asm_dir(module) / f"{unit}.s"
    for line in asm.read_text().splitlines():
        if line.startswith("# .text:0x0"):
            return 0
    return 0


HOLE = re.compile(r"(0x[0-9A-Fa-f]+|-?\d+|\.L_[0-9A-Fa-f]+|r\d+|f\d+|cr\d\w*)")


def fingerprint(insns: list[str]) -> str:
    """Same shape, holes where the constants/registers/targets are."""
    parts = []
    for ins in insns:
        op, _, rest = ins.partition(" ")
        rest = re.sub(r"\.L_[0-9A-Fa-f]+", "@", rest)
        rest = re.sub(r"0x[0-9A-Fa-f]+|-?\d+", "#", rest)
        rest = re.sub(r"\br\d+\b", "r", rest)
        rest = re.sub(r"\bf\d+\b", "f", rest)
        parts.append(op + " " + rest)
    return " | ".join(parts)


def blocks(rows: list[tuple[int, str]], starts: set[int]) -> dict[int, list[str]]:
    addr = {o: i for o, i in rows}
    order = sorted(addr)
    out = {}
    for s in sorted(starts):
        if s not in addr:
            continue
        seq = []
        i = order.index(s)
        while i < len(order):
            o = order[i]
            ins = addr[o]
            seq.append(ins)
            op = ins.split(" ", 1)[0]
            if op in ("b", "blr", "bctr", "bctr"):
                break
            if op.startswith("b") and branch_target(ins) is not None:
                break
            i += 1
        out[s] = seq
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--count", type=int, default=256)
    ap.add_argument("--template", type=int, default=-1)
    args = ap.parse_args(argv)
    module, _, unit = args.unit.rpartition(":")
    if not unit:
        module, unit = "main", args.unit
    asm = asm_dir(module) / f"{unit}.s"
    fn, rows = parse(asm)
    print(f"{fn}: {len(rows)} instructions, last offset {rows[-1][0]:#x}")
    entries = table_entries(module, unit, fn, args.count)
    print(f"table: {len(entries)} entries, {len(set(entries))} distinct bodies")
    if not entries:
        return 1
    bl = blocks(rows, set(entries))
    fps = {s: fingerprint(v) for s, v in bl.items()}
    grouped = collections.defaultdict(list)
    for s, fp in fps.items():
        grouped[fp].append(s)
    sizes = collections.Counter({fp: len(v) for fp, v in grouped.items()})
    print(f"templates: {len(grouped)} distinct shapes over {len(bl)} bodies")
    for fp, members in sorted(grouped.items(), key=lambda kv: (-len(kv[1]), -len(bl[kv[1][0]])))[:20]:
        print(f"  x{len(members):3d} len={len(bl[members[0]]):3d} "
              f"bodies={[hex(m) for m in members[:6]]}")
        print(f"        {fp[:150]}")
    if args.template >= 0:
        fp = sorted(grouped, key=lambda k: -len(grouped[k]))[args.template]
        for s in grouped[fp][:3]:
            print(f"--- body {s:#x}")
            for ins in bl[s]:
                print("   ", ins)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
