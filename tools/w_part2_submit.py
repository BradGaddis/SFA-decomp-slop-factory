#!/usr/bin/env python3
"""w_part2_submit: gate candidates through unit_sections, then submit a manifest.

Acceptance is the four-part contract: sections match, pct 100, reloc equal, and
the defined text symbols equal retail's. A candidate that fails any part is
printed with its residual and NOT submitted - a refused submit is a local,
cheap failure; a bad drain is an expensive distant one.

The recipe a unit is gated under is *the recipe it was measured with*: a winning
cell recorded in w_part2_score (unit, src, ok=1) first, then the unit's
registered entry, then the default. A unit that only matches under an `-opt`
arm must be submitted with that arm or the install recomputes a different body.

    python3 tools/w_part2_submit.py --pairs main:fn_8020049C=/var/tmp/w_part2/pass/x.c
    python3 tools/w_part2_submit.py --pairs-file /var/tmp/w_part2/pairs.json --submit

Without --submit it only gates (dry run).
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_part2")
MATRIX = ["GC/2.6", "GC/1.3", "GC/1.3.2", "GC/1.2.5n"]


def measured(unit: str, src: Path) -> tuple[str, list[str]] | None:
    """The exact recipe a winning measurement used, if one is recorded."""
    conn = sqlite3.connect(DB, timeout=120)
    try:
        row = conn.execute(
            "SELECT compiler, flags FROM w_part2_score WHERE unit=? AND ok=1"
            " ORDER BY (src=?) DESC, ts DESC LIMIT 1", (unit, str(src))).fetchone()
    except sqlite3.OperationalError:
        row = None
    conn.close()
    if not row:
        return None
    return row[0], row[1].split()


def gate(unit: str, src: Path, compiler: str | None = None,
         flags: list[str] | None = None) -> tuple[bool, str, str, list[str]]:
    if compiler is None:
        got = measured(unit, src)
        if got:
            compiler, flags = got
        else:
            from w_part2_try import recipe as _r  # noqa: PLC0415
            compiler, flags = _r(unit)
    proc = subprocess.run(
        [sys.executable, "tools/unit_sections.py", unit, str(src),
         "--compiler", compiler, f"--flags={','.join(flags)}"],
        capture_output=True, text=True, cwd=str(ROOT))
    out = ((proc.stdout or "") + (proc.stderr or "")).strip()
    ok = proc.returncode == 0 and "sections match" in out
    return ok, out.splitlines()[-1] if out else f"exit {proc.returncode}", compiler, flags


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--pairs", nargs="*", default=[])
    ap.add_argument("--pairs-file")
    ap.add_argument("--submit", action="store_true")
    ap.add_argument("--wave", default="w_part2")
    args = ap.parse_args(argv)

    pairs = list(args.pairs)
    if args.pairs_file:
        pairs += json.loads(Path(args.pairs_file).read_text())
    entries, failed = [], []
    for p in pairs:
        unit, _, src = p.partition("=")
        unit = unit if ":" in unit else f"main:{unit}"
        ok, line, comp, flags = gate(unit, Path(src))
        print(f"{'PASS' if ok else 'FAIL'} {unit}  {line[:170]}")
        if ok:
            entries.append({"unit": unit, "src": str(src), "compiler": comp,
                            "flags": flags})
        else:
            failed.append(unit)
    print(f"\n{len(entries)} gated, {len(failed)} refused")
    if not entries:
        return 1
    WORK.mkdir(parents=True, exist_ok=True)
    man = WORK / f"manifest-{time.strftime('%Y%m%d-%H%M%S')}.json"
    man.write_text(json.dumps(entries, indent=1) + "\n")
    print(f"manifest {man}")
    if args.submit:
        r = subprocess.run([sys.executable, "tools/integrate.py", "--submit", str(man),
                            "--wave", args.wave], cwd=str(ROOT), capture_output=True,
                           text=True)
        print(r.stdout.strip())
        if r.returncode != 0:
            print(r.stderr.strip())
            return 1
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
