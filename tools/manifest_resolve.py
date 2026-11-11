#!/usr/bin/env python3
"""Merge wave manifests and resolve unit names against the current tree.

A wave works from a snapshot of the queue. If a naming pass (tools/apply_map_names.py) renames
a unit while the wave is in flight, its manifest still says `fn_80123456` and the install would
be rejected for a unit that no longer exists — even though the source is correct. The address in
the old name is the stable key: look it up in `map_symbol` and use whatever the tree calls that
address now.

    python3 tools/manifest_resolve.py --out /tmp/opencode/merged.json \
        /var/tmp/w_tx3/manifest.json /var/tmp/w_m4a/manifest.json
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
ADDR = re.compile(r"^(?:auto_)?fn_([0-9A-Fa-f]{8})$")


def resolve(conn: sqlite3.Connection, module: str, unit: str) -> str:
    have = conn.execute("SELECT 1 FROM unit WHERE module=? AND name=?", (module, unit)).fetchone()
    if have:
        return unit
    m = ADDR.match(unit)
    if not m:
        return unit
    addr = int(m.group(1), 16)
    row = conn.execute("SELECT name FROM map_symbol WHERE address=? AND is_dup=0",
                       (addr,)).fetchone()
    if not row:
        return unit
    cand = row[0]
    have = conn.execute("SELECT 1 FROM unit WHERE module=? AND name=?",
                        (module, cand)).fetchone()
    return cand if have else unit


def load_manifest(path: Path) -> list[dict]:
    """Rows of a manifest in either accepted shape.

    `manifest_gate` accepts a bare list AND `{"rows": [...]}`; this tool accepted only the list,
    so a gate-clean manifest crashed the merge with `'str' object has no attribute 'get'` (the
    dict was iterated as its keys). Both readers must agree on the shape, or a manifest passes
    one gate and dies at the next step.
    """
    data = json.loads(path.read_text())
    rows = data.get("rows") if isinstance(data, dict) else data
    if not isinstance(rows, list):
        raise SystemExit(f"{path}: manifest is neither a list nor {{'rows': [...]}}")
    return [r for r in rows if isinstance(r, dict)]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifests", nargs="+")
    ap.add_argument("--out", default="/tmp/opencode/merged.json")
    ap.add_argument("--skip-existing", action="store_true",
                    help="drop units whose source already exists in the tree")
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    seen: dict[tuple[str, str], dict] = {}
    renamed = 0
    for path in args.manifests:
        p = Path(path)
        if not p.is_file():
            print(f"  (no manifest at {path})", file=sys.stderr)
            continue
        for u in load_manifest(p):
            module = u.get("module", "main")
            old = u["unit"]
            new = resolve(conn, module, old)
            if new != old:
                renamed += 1
                u["unit"] = new
            if args.skip_existing:
                d = ROOT / "src" / "GF7E01" / ("" if module == "main" else module)
                if any((d / f"{u['unit']}{e}").is_file() for e in (".c", ".cp")):
                    continue
            # install_units parses the module out of the unit key ("m4:fn_8_2824"), so the
            # key must carry it; a bare name is read as a main-executable unit.
            u["unit"] = new if module == "main" else f"{module}:{new}"
            seen.setdefault((module, u["unit"]), u)
    out = list(seen.values())
    Path(args.out).write_text(json.dumps(out, indent=1) + "\n")
    print(f"{len(out)} unit(s) -> {args.out} ({renamed} name(s) resolved, "
          f"{len(out)} unique)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
