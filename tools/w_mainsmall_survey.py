#!/usr/bin/env python3
"""Survey the main-executable small-unit band (<1 KB) by first callee and body shape.

The band is 1,700 units and 724 KB: it is a *count* problem, so the unit of work is a
family, not a unit. This prints the families (by first `bl` target, or "leaf" when the
body has no call at all) with their member counts and byte totals, and can emit the
member list for one family so a template can be written against it.

    python3 tools/w_mainsmall_survey.py                  # family table
    python3 tools/w_mainsmall_survey.py --family leaf    # members of one family
    python3 tools/w_mainsmall_survey.py --family leaf --json /var/tmp/w_mainsmall/leaf.json

Read-only. Groups come from scratch/data/project.db `queue` (unmatched units only).
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
_LINE = re.compile(r"^\s*[0-9a-f]+:\s+(?:[0-9a-f]{2} )+\s*(.*)$")
_BL = re.compile(r"\bbl\s+(\S+)")


def disasm_with_relocs(obj: Path) -> list[tuple[str, str | None]]:
    """(instruction text, relocation symbol) per word of .text."""
    p = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-dr", "--section=.text", str(obj)])
    out: list[tuple[str, str | None]] = []
    pending: str | None = None
    for line in p.stdout.splitlines():
        m = _LINE.match(line)
        if m:
            if pending is not None:
                # relocation printed after the instruction line it belongs to
                pass
            out.append([m.group(1).strip(), None])  # type: ignore[arg-type]
            continue
        r = re.match(r"^\s+[0-9a-f]+:\s+R_PPC_\S+\s+(\S+)", line)
        if r and out:
            out[-1][1] = r.group(1)
    return [(a, b) for a, b in out]


def first_callee(insns: list[tuple[str, str | None]]) -> str:
    for text, sym in insns:
        if re.match(r"^bl\s", text):
            return sym or text.split(None, 1)[1]
    return "leaf"


def shape4(insns: list[tuple[str, str | None]]) -> str:
    """Opcode skeleton of the first four instructions (which register is r3 matters)."""
    parts = []
    for text, _ in insns[:4]:
        m = re.match(r"^(\S+)\s+(.*)$", text)
        if not m:
            parts.append(text.split()[0])
            continue
        op, rest = m.group(1), m.group(2)
        regs = re.sub(r"0x[0-9a-f]+", "I", rest)
        regs = re.sub(r"-?[0-9]+", "I", regs)
        regs = re.sub(r"[a-zA-Z_][\w@.]*", "S", regs)
        parts.append(f"{op} {regs}")
    return " | ".join(parts)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--family")
    ap.add_argument("--max-bytes", type=int, default=1024)
    ap.add_argument("--json")
    ap.add_argument("--min-members", type=int, default=1)
    a = ap.parse_args(argv)

    conn = sqlite3.connect(DB)
    rows = conn.execute(
        "SELECT unit, bytes FROM queue WHERE module='main' AND bytes < ? ORDER BY bytes DESC",
        (a.max_bytes,)).fetchall()

    fam: dict[str, list[dict]] = defaultdict(list)
    for unit, size in rows:
        retail = M.unit_paths("main", unit)["retail"]
        try:
            insns = disasm_with_relocs(retail)
        except Exception:
            continue
        fam[first_callee(insns)].append({
            "unit": unit, "bytes": size,
            "shape": shape4(insns),
            "insns": len(insns),
        })

    if a.family:
        members = fam.get(a.family, [])
        if a.json:
            Path(a.json).write_text(json.dumps(members, indent=1))
        for m in members:
            print(f"{m['unit']:<24} {m['bytes']:>5}  {m['shape']}")
        print(f"# {a.family}: {len(members)} units, {sum(m['bytes'] for m in members)} B")
        return 0

    total = sum(len(v) for v in fam.values())
    total_b = sum(m["bytes"] for v in fam.values() for m in v)
    for name, v in sorted(fam.items(), key=lambda kv: -sum(m["bytes"] for m in kv[1])):
        if len(v) < a.min_members:
            continue
        print(f"{name:<28} {len(v):>5} units {sum(m['bytes'] for m in v):>9} B")
    print(f"{'TOTAL':<28} {total:>5} units {total_b:>9} B")
    if a.json:
        Path(a.json).write_text(json.dumps(fam, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
