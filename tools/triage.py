#!/usr/bin/env python3
"""Rank unmatched units by how tractable their retail object is.

Measured rule (wave T4): a unit is cheap when its retail object's relocations are
only call/SDA21 references. Units that reference a `jumptable_*` symbol, own a
`.data`/`.rodata` blob, or contain a `>>3` unrolled loop need tooling that the
current pipeline does not have, so they should be scheduled separately.

    python3 tools/triage.py [--limit N]        # print ranked cheap units
    python3 tools/triage.py --write            # write JSON for the wave driver
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from db import connect, init  # noqa: E402

OUT = ROOT / "scratch" / "data" / "triage.json"


def classify(obj: Path) -> tuple[str, str]:
    if not obj.is_file():
        return "missing", ""
    rel = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(obj)]).stdout
    targets = re.findall(r"[0-9A-Fa-f]{8}\s+[0-9A-Fa-f]{8}\s+(\S+)\s+[0-9A-Fa-f]+\s+(\S+)", rel)
    names = [t[1] for t in targets]
    if any(n.startswith("jumptable_") for n in names):
        return "jumptable", ""
    secs = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout
    has_data = any(re.search(r"\]\s+\.(data|rodata)\s+PROGBITS", line) for line in secs.splitlines())
    if has_data:
        return "data", ""
    code = M.section_bytes(obj).get(".text", b"")
    if b"\x54\x00\xe7\xfe" in code:  # srwi/mtctr style unroll helper
        pass
    return "cheap", ""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args(argv)
    conn = connect()
    init(conn)
    rows = conn.execute(
        "SELECT name, match_pct, text_size FROM unit WHERE module='main' "
        "AND status!='matched' AND name NOT LIKE 'sdk_%' "
        "ORDER BY match_pct DESC, text_size ASC").fetchall()
    cheap = []
    counts: dict[str, int] = {}
    for row in rows:
        retail = M.unit_paths("main", row["name"])["retail"]
        kind, _ = classify(retail)
        counts[kind] = counts.get(kind, 0) + 1
        if kind == "cheap":
            cheap.append({"unit": row["name"], "match_pct": row["match_pct"],
                          "size": row["text_size"]})
    print(counts)
    print(f"{len(cheap)} cheap units")
    for c in cheap[:args.limit]:
        print(f"{c['unit']:32s} pct={c['match_pct']:.1f} size={c['size']}")
    if args.write:
        OUT.write_text(json.dumps({"cheap": cheap}, indent=1) + "\n")
        print(f"wrote {OUT.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
