#!/usr/bin/env python3
"""w_mainmid: append a verified unit to the wave manifest, or report the manifest totals.

A source only joins the manifest after `tools/unit_sections.py` says `sections match` at the
recipe recorded here; the manifest carries that minimal recipe (never the resolved flag list
`prepare_candidate` returns, which the installer would append to its own baseline).

    python3 tools/w_mainmid_manifest.py add main:OSReset /var/tmp/w_mainmid/src/OSReset.c \
        --compiler GC/1.2.5n --flags -O4,p --method "sdk-inline"
    python3 tools/w_mainmid_manifest.py show
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = Path("/var/tmp/w_mainmid/manifest.json")
SIZES = ROOT / "scratch/data/project.db"


def load() -> list[dict]:
    if MANIFEST.is_file():
        return json.loads(MANIFEST.read_text())
    return []


def save(rows: list[dict]) -> None:
    MANIFEST.parent.mkdir(parents=True, exist_ok=True)
    MANIFEST.write_text(json.dumps(rows, indent=1) + "\n")


def unit_bytes(unit: str) -> int:
    import sqlite3
    module, _, name = unit.rpartition(":")
    module = module or "main"
    conn = sqlite3.connect(f"file:{SIZES}?mode=ro", uri=True)
    row = conn.execute("select text_size from unit where module=? and name=?",
                       (module, name)).fetchone()
    conn.close()
    return row[0] if row else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("add")
    a.add_argument("unit")
    a.add_argument("src")
    a.add_argument("--compiler", default="GC/1.2.5n")
    a.add_argument("--flags", default="-O4,p")
    a.add_argument("--post", default="")
    a.add_argument("--method", default="")
    sub.add_parser("show")
    args = ap.parse_args(argv)
    rows = load()
    if args.cmd == "show":
        seen = {}
        for r in rows:
            seen[r["unit"]] = r["bytes"]
        print(f"{len(seen)} unit(s), {sum(seen.values())} B")
        for u, b in sorted(seen.items(), key=lambda kv: -kv[1]):
            print(f"  {b:5d}  {u}")
        return 0
    src = Path(args.src)
    if not src.is_file():
        sys.exit(f"no such source: {src}")
    entry = {
        "unit": args.unit,
        "src": str(src),
        "sha": hashlib.sha256(src.read_bytes()).hexdigest(),
        "compiler": args.compiler,
        "flags": args.flags.split(),
        "post": args.post,
        "bytes": unit_bytes(args.unit),
        "method": args.method,
    }
    rows = [r for r in rows if r["unit"] != entry["unit"]]
    rows.append(entry)
    save(rows)
    print(f"added {entry['unit']} ({entry['bytes']} B); manifest now "
          f"{len(rows)} unit(s), {sum(r['bytes'] for r in rows)} B")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
