#!/usr/bin/env python3
"""w_repair2: assemble the wave's manifest from measured state plus hand-built entries.

The triage table knows, per unit, the source that measured sections+reloc_equal+pct100.
Some units needed a derived post (`w_repair2_fix.py`) or a compiler the recipe lacks;
those live as one-entry JSON files under /var/tmp/w_repair2/parts and win over the
triage row. Output is a plain manifest `integrate.py --submit` accepts.

    python3 tools/w_repair2_manifest.py [--out /var/tmp/w_repair2/manifest.json]
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WORK = Path("/var/tmp/w_repair2")
DB = WORK / "repair2.db"
PARTS = WORK / "parts"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(WORK / "manifest.json"))
    ap.add_argument("--include-all", action="store_true",
                    help="also emit units without a verified measurement (diagnostic)")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    entries: dict[str, dict] = {}
    for unit, src in conn.execute(
            "select unit, best_src from unit_state "
            "where status='pass' and best_src is not null"):
        module, _, stem = unit.rpartition(":")
        if not stem:
            module, stem = "main", unit
        # No compiler/flags: the recipe that measured this source IS the config recipe,
        # and prepare_candidate resolves it again identically. Pinning the resolved flag
        # list would freeze -I paths and the compiler choice into the manifest.
        e = {"unit": unit, "src": src}
        if module != "main":
            e["module"] = module
        entries[unit] = e
    for p in sorted(PARTS.glob("*.json")):
        e = json.loads(p.read_text())
        entries[e["unit"]] = e
    out = Path(a.out)
    out.write_text(json.dumps(list(entries.values()), indent=1) + "\n")
    print(f"{len(entries)} entries -> {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
