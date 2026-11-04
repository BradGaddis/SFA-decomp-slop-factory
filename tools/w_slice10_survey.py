#!/usr/bin/env python3
"""w_slice10 survey: rank the slice's units by how cheaply their body can be written.

Reads the dtk `.s` for every unit in the slice manifest and records, per unit: byte size,
instruction count, call count, backward branches (loops), float/FPR use, jump-table use and a
crude cost score. Writing a loop body is where mwcc's induction-variable and register choices
become unreproducible; a straight-line body with calls closes in one or two passes. So the
work order is: cheapest first, and the survey is the evidence for that order.

    python3 tools/w_slice10_survey.py /tmp/opencode/slice10c.json /var/tmp/w_slice10/survey.json
"""
from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LABEL = re.compile(r"^\.L_([0-9A-Fa-f]+):")
INSN = re.compile(r"^\s*/\* [0-9A-Fa-f]{8} [0-9A-Fa-f]{8} +([0-9A-Fa-f ]+)\*/\s*(\S+)(.*)$")


def unit_asm(module: str, unit: str) -> Path | None:
    p = ROOT / "build" / "GF7E01" / module / "asm" / f"{unit}.s"
    if p.is_file():
        return p
    p = ROOT / "build" / "GF7E01" / "asm" / f"{unit}.s"
    return p if p.is_file() else None


def survey(module: str, unit: str) -> dict:
    path = unit_asm(module, unit)
    if path is None:
        return {"unit": f"{module}:{unit}", "error": "no asm"}
    insns: list[tuple[int, str, str]] = []
    labels: dict[str, int] = {}
    for line in path.read_text().splitlines():
        m = LABEL.match(line.strip())
        if m:
            labels[m.group(1)] = len(insns)
            continue
        m = INSN.match(line)
        if m:
            insns.append((len(insns) * 4, m.group(2), m.group(3).strip()))
    n = len(insns)
    calls = sum(1 for _, op, _ in insns if op == "bl")
    back = 0
    jmptbl = 0
    for off, op, ops in insns:
        if op.startswith("b") and not op.startswith("blr"):
            for lab, idx in labels.items():
                if lab in ops and idx * 4 <= off and op in ("b", "blt", "bgt", "beq", "bne",
                                                            "bge", "ble", "bdnz", "bdz"):
                    back += 1
                    break
        if op in ("lwzx", "lbzx") and "r2" in ops:
            jmptbl += 1
        if op in ("mtctr",):
            jmptbl += 1
    fpr = sum(1 for _, op, ops in insns if re.search(r"\bf\d+\b", ops))
    stores = sum(1 for _, op, _ in insns if op.startswith("st"))
    loads = sum(1 for _, op, _ in insns if op.startswith(("lwz", "lha", "lhz", "lbz", "lfs", "lfd", "lmw")))
    # cost: loops are the expensive part, then straight-line length
    cost = back * 6 + jmptbl * 8 + max(0, n - 20) * 0.05 + (2 if fpr else 0) + (0 if calls else 1)
    return {"unit": f"{module}:{unit}", "bytes": n * 4, "insns": n, "calls": calls,
            "loops": back, "jmptbl": jmptbl, "fpr": fpr, "loads": loads, "stores": stores,
            "cost": round(cost, 2), "asm": str(path.relative_to(ROOT))}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("slice", nargs="?", default="/tmp/opencode/slice10c.json")
    ap.add_argument("out", nargs="?", default="/var/tmp/w_slice10/survey.json")
    ap.add_argument("--band", default="")
    a = ap.parse_args(argv)
    units = json.loads(Path(a.slice).read_text())["units"]
    rows = []
    for u in units:
        module, _, unit = u.rpartition(":")
        rows.append(survey(module, unit))
    rows = [r for r in rows if "error" not in r]
    if a.band == "1":
        rows = [r for r in rows if r["bytes"] <= 512]
    elif a.band == "2":
        rows = [r for r in rows if 512 < r["bytes"] <= 1024]
    elif a.band == "3":
        rows = [r for r in rows if r["bytes"] > 1024]
    rows.sort(key=lambda r: (r["cost"], r["bytes"]))
    Path(a.out).write_text(json.dumps(rows, indent=1))
    import collections
    print(f"{len(rows)} units -> {a.out}")
    print("by loops:", dict(collections.Counter(r["loops"] for r in rows)))
    for r in rows[:20]:
        print(f"{r['unit']:<24} {r['bytes']:>5}B insns={r['insns']:>3} loops={r['loops']} "
              f"calls={r['calls']} fpr={r['fpr']} cost={r['cost']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
