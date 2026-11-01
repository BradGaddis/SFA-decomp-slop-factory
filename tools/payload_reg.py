#!/usr/bin/env python3
"""Which register does each inlined lwalloc `free` payload land in?

The `free` blob is recognisable by a relocation to the "free out of range"
format string, so a relocation scan finds every unit that carries an inlined
instance without guessing at code shapes. For each instance the header
computation `addi r3,rX,-0x10` names the payload register, and the payload is
the first argument of the range message three instructions later.

This answers the census question "is the payload register a property of the
blob or of its caller?" with a count instead of a guess:

    python3 tools/payload_reg.py                 # every module, summary
    python3 tools/payload_reg.py --module m4 --unit          # per-unit rows
    python3 tools/payload_reg.py --label lbl_8_rodata_364 --json

Retail evidence only: it reads the split objects in build/, never a candidate.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

OBJDUMP = M.BIN / "powerpc-eabi-objdump"
# The header is `addi r3,p,-0x10`; r1 is a stack address and r2/r13 are the
# small-data anchors. r4-r12 are volatile and r14-r31 callee-saved, and which
# class the payload lands in is the measurement: a callee-saved home means the
# payload outlives a call inside the blob.
HDR_ADD = re.compile(r"^(?:addi|subi)\s+r3,(r(?:[4-9]|[12]\d|3[01])),-?(?:0x)?(?:10|16)$")


def module_names() -> list[str]:
    """Module directory names, from the split tree rather than a hardcoded list."""
    names = ["main"]
    for d in sorted(M.BUILD.iterdir()):
        if d.is_dir() and (d / "obj").is_dir():
            names.append(d.name)
    return names


def reloc_labels(obj: Path) -> set[str]:
    out = M.run([str(OBJDUMP), "-r", str(obj)]).stdout
    return {line.rsplit(None, 1)[-1] for line in out.splitlines() if "R_PPC" in line}


def disasm_rows(obj: Path) -> list[str]:
    out = M.run([str(OBJDUMP), "-d", "--section=.text", str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        if ":\t" not in line:
            continue
        rows.append(line.split("\t", 2)[-1].strip())
    return rows


def one(job: tuple[str, str, Path, str]) -> dict:
    module, name, obj, label = job
    if not obj.is_file():
        return {"module": module, "unit": name, "skip": "no retail object"}
    labels = reloc_labels(obj)
    if label not in labels:
        return {"module": module, "unit": name, "skip": "label absent"}
    regs = [m.group(1) for m in map(HDR_ADD.match, disasm_rows(obj)) if m]
    return {"module": module, "unit": name, "regs": regs,
            "bytes": obj.stat().st_size}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", help="only this module")
    ap.add_argument("--label", default="lbl_8_rodata_364")
    ap.add_argument("--unit", action="store_true", help="print one row per unit")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--jobs", type=int, default=12)
    args = ap.parse_args(argv)

    modules = [args.module] if args.module else module_names()
    jobs = []
    for module in modules:
        objdir = M.BUILD if module == "main" else M.BUILD / module
        objdir = objdir / "obj"
        for obj in sorted(objdir.glob("*.o")):
            jobs.append((module, obj.stem, obj, args.label))

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        rows = [r for r in pool.map(one, jobs) if "regs" in r]

    counts: Counter = Counter()
    per_unit: dict[tuple[str, str], list[str]] = defaultdict(list)
    for r in rows:
        for reg in r["regs"]:
            counts[reg] += 1
        per_unit[(r["module"], r["unit"])] = r["regs"]

    if args.json:
        print(json.dumps({"instances": sum(counts.values()), "registers": counts,
                          "units": [{ "module": m, "unit": u, "regs": g}
                                    for (m, u), g in sorted(per_unit.items())]}, indent=1))
        return 0
    if args.unit:
        for (m, u), regs in sorted(per_unit.items()):
            print(f"{m}:{u:28s} {' '.join(regs)}")
    print(f"units with the blob: {len(per_unit)}   instances: {sum(counts.values())}")
    for reg, n in counts.most_common():
        print(f"  {reg:4s} {n}")
    multi = [(k, v) for k, v in per_unit.items() if len(set(v)) > 1]
    print(f"units whose own instances disagree: {len(multi)}")
    for (m, u), v in multi[:20]:
        print(f"  {m}:{u} {' '.join(v)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
