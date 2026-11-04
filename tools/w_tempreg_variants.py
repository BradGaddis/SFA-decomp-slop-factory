#!/usr/bin/env python3
"""Score source variants of one unit and report the residual, cheaply.

    python3 tools/w_tempreg_variants.py --unit m4:fn_8_37AC --base /path/base.cp \
        --variants variants.json
    python3 tools/w_tempreg_variants.py --unit ... --base ... --expr 'old|new' --expr ...

Each variant is a list of (old, new) literal replacements applied to the base source. The
script compiles each with the unit's recorded compiler/flags, scores text percent and prints
the differing words, so a hypothesis about one register is settled in seconds instead of a
full install cycle. `--align` on a variant name prints that variant's alignment.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff  # noqa: E402


def score_variant(unit: str, text: str, compiler: str, flags: list[str],
                  suffix: str) -> dict:
    module, _, stem = unit.rpartition(":")
    retail = M.unit_paths(module, stem)["retail"]
    d = Path(tempfile.mkdtemp(prefix="wtrv-"))
    src = d / f"{stem}{suffix}"
    src.write_text(text)
    obj = d / f"{stem}.o"
    ok, log, used = M.build_like_install(src, obj, compiler, flags, retail)
    if not ok:
        return {"built": 0, "error": log[-600:]}
    diff = insn_diff.diff(obj, retail, limit=60)
    return {"built": 1, "pct": diff["text_pct"], "n": diff["difference_count"],
            "rows": diff["first_differences"], "obj": str(obj), "retail": str(retail)}


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--base", required=True)
    ap.add_argument("--compiler", default="")
    ap.add_argument("--flags", default="")
    ap.add_argument("--variants", default="")
    ap.add_argument("--expr", action="append", default=[])
    ap.add_argument("--align", default="", help="variant name to print the alignment for")
    ap.add_argument("--suffix", default=".c")
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    comp = a.compiler
    flags = a.flags.split() if a.flags else []
    if not comp or not flags:
        conn = sqlite3.connect("/var/tmp/w_tempreg/w.db")
        row = conn.execute("select compiler,flags from unit where unit=?", (a.unit,)).fetchone()
        if row:
            comp = comp or row[0]
            flags = flags or row[1].split()
    base = Path(a.base).read_text()
    variants: list[tuple[str, str]] = []
    if a.variants:
        data = json.loads(Path(a.variants).read_text())
        for entry in data:
            if isinstance(entry, list):
                text = base
                for old, new in entry:
                    if old not in text:
                        raise SystemExit(f"missing literal: {old[:60]!r}")
                    text = text.replace(old, new, 1)
                variants.append((f"v{len(variants)}", text))
            else:
                variants.append((entry["name"], entry["src"]))
    for expr in a.expr:
        old, _, new = expr.partition("|")
        if old not in base:
            raise SystemExit(f"missing literal: {old[:60]!r}")
        variants.append((f"x{len(variants)}", base.replace(old, new, 1)))
    results = []
    for name, text in variants:
        r = score_variant(a.unit, text, comp, flags, a.suffix)
        results.append((name, text, r))
        if not r.get("built"):
            print(f"{name}: COMPILE FAIL {r['error'].splitlines()[-1][:120]}")
            continue
        print(f"{name}: {r['pct']:.2f}% n={r['n']}")
        for row in r["rows"][:8]:
            print(f"    {row['offset']}  R {row['retail']}   C {row['candidate']}")
    if a.align:
        for name, text, r in results:
            if name == a.align and r.get("built"):
                print(insn_diff.align(Path(r["obj"]), Path(r["retail"])))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
