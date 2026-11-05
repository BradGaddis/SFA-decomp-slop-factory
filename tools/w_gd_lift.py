#!/usr/bin/env python3
"""Baseline every family unit: m2c's structured lift, compiled as a candidate.

m2c keeps the shape of the machine code, so a lift that recompiles byte-exactly is a
finished unit and a lift that does not still names the residual (a percentage and the
first differing word).  Referenced symbols the lift cannot know about are declared from
the split's own symbol table instead of being hand-written per unit.

    python3 tools/w_gd_lift.py --units fn_801751BC --all-recipes
    python3 tools/w_gd_lift.py                # whole remaining family, one recipe
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from w_gd_scan import family  # noqa: E402

LIFT = Path("/var/tmp/w_gd/lift")
OUT = Path("/var/tmp/w_gd/liftcand")
SYMS = ROOT / "config" / "GF7E01" / "symbols.txt"

FUNC = re.compile(r"\bfn_[0-9A-Fa-f]{8}\b")
DATA = re.compile(r"\blbl_[0-9A-Fa-f]{8}\b")
EXT = re.compile(r"\b(GX\w+|OS\w+|DCFlushRange|GXCallDisplayList|DCInvalidateRange|"
                 r"PPCMtmmcr0|PPCMtmmcr1|PPCMfmsr|PPCMtmsr|PPCMfhid2)\b")


def sym_sizes() -> dict[str, str]:
    """symbol name -> 'func'|'data' from the split's symbol table."""
    out: dict[str, str] = {}
    if not SYMS.is_file():
        return out
    for line in SYMS.read_text(errors="replace").splitlines():
        m = re.match(r"(\w+)\s*=\s*\.(\w+)", line)
        if m:
            out[m.group(1)] = "func" if "type:function" in line else "data"
    return out


def preamble(text: str, table: dict[str, str], unit: str) -> str:
    decls = []
    defined = set(re.findall(
        r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*\)\s*\{", text, re.M))
    seen = defined | set(re.findall(
        r"extern\s+[^;]*?\b(fn_[0-9A-Fa-f]{8}|lbl_[0-9A-Fa-f]{8})\b", text))
    for name in FUNC.findall(text) + DATA.findall(text):
        if name in seen or name == unit:
            continue
        seen.add(name)
        if table.get(name) == "func":
            decls.append(f"extern void {name}();")
        else:
            decls.append(f"extern u8 {name}[];")
    for name in sorted(set(EXT.findall(text))):
        decls.append(f"extern void {name}();")
    return "\n".join(decls) + "\n"


def build_one(unit: str, recipes: list[tuple[str, list[str]]]) -> list[dict]:
    src = LIFT / f"{unit}.c"
    if not src.is_file():
        return []
    text = src.read_text()
    table = sym_sizes()
    cand = OUT / f"{unit}.c"
    cand.parent.mkdir(parents=True, exist_ok=True)
    lines = text.splitlines()
    cut = 0
    while cut < len(lines) and (lines[cut].startswith("#include") or not lines[cut].strip()):
        cut += 1
    head = "\n".join(lines[:cut])
    rest = "\n".join(lines[cut:])
    cand.write_text(head + "\n" + preamble(rest, table, unit) + "\n" + rest + "\n")
    obj = OUT / f"{unit}.o"
    rows = []
    for cc, flags in recipes:
        ok, log = M.build(cand, obj, cc, flags)
        if not ok:
            rows.append({"unit": unit, "compiler": cc, "flags": flags,
                         "built": False, "error": log[-300:]})
            continue
        score = M.score("main", unit, obj)
        rows.append({"unit": unit, "compiler": cc, "flags": flags, "built": True,
                     "pct": score["pct"], "sections": score["sections"],
                     "size": len(M.section_bytes(obj).get(".text", b""))})
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*", default=[])
    ap.add_argument("--all-recipes", action="store_true")
    ap.add_argument("--json", default=str(OUT / "baseline.json"))
    a = ap.parse_args(argv)
    unsealed = {u for _, u, _ in family(ROOT / "scratch/data/project.db")}
    if a.units:
        todo = a.units
    else:
        import sqlite3  # noqa: PLC0415
        db = sqlite3.connect(ROOT / "scratch" / "w_gd.db")
        done = {r[0] for r in db.execute("select unit from family where status='sealed'")}
        db.close()
        todo = sorted(unsealed - done)
    recipes = [("GC/2.6", ["-O4,p"])]
    if a.all_recipes:
        recipes = [(cc, fl) for cc in ("GC/2.6", "GC/1.3", "GC/1.2.5n", "GC/1.0")
                   for fl in (["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O4,s"])]
    rows = []
    for unit in todo:
        got = build_one(unit, recipes)
        rows += got
        best = max((r for r in got if r.get("built")), key=lambda r: r["pct"], default=None)
        if best:
            print(f"{unit:26s} {best['pct']:6.2f}% {best['compiler']:10s} "
                  f"{' '.join(best['flags']):8s} {best['size']}B {best['sections']}")
        else:
            print(f"{unit:26s} does not compile")
    Path(a.json).parent.mkdir(parents=True, exist_ok=True)
    Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
