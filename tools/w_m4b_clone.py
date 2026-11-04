#!/usr/bin/env python3
"""w_m4b_clone.py - unmatched units whose retail code is a clone of a matched one.

Two functions that differ only in symbol names (vtables, callees, string/rodata
addresses) compile from the same source with different decls.  This groups every
m4 unit by a skeleton that keeps opcodes, numeric offsets and immediates but
masks symbol operands and branch displacements, then reports each unmatched unit
that shares a skeleton with a matched unit, with that unit's source path.

usage: w_m4b_clone.py [--json] [--min-bytes N]
"""
from __future__ import annotations

import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
INS = re.compile(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)")
BR = re.compile(r"^(b|bl|ba|bla|beq|bne|blt|bge|bgt|ble|bso|bns|bun|bnu)(\w*)\s")


def skeleton(unit: str) -> str:
    p = ROOT / "build" / "GF7E01" / "m4" / "asm" / f"{unit}.s"
    out = []
    for line in p.read_text().splitlines():
        m = INS.match(line)
        if not m:
            continue
        txt = m.group(4).strip()
        if BR.match(txt):
            out.append("B")
            continue
        # mask symbol operands: anything that is not a plain register or number
        txt = re.sub(r"@(ha|l)", "", txt)
        parts = []
        for tok in txt.split(", "):
            if re.search(r"lbl_|fn_|\.L_|@", tok) or re.search(r"[A-Za-z_]{2,}", tok.split("(")[0]
                                                              .replace("r", "")):
                if re.search(r"\b(r\d+|cr\d)\b", tok):
                    parts.append(re.sub(r"[A-Za-z_][\w.]*", "S", tok))
                    continue
                parts.append("S")
            else:
                parts.append(tok)
        out.append(" ".join(parts))
    return "|".join(out)


def main() -> int:
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows = conn.execute(
        "SELECT name, status, text_size, c_path FROM unit WHERE module='m4'").fetchall()
    groups: dict[str, list] = {}
    for name, status, size, src in rows:
        try:
            sk = skeleton(name)
        except OSError:
            continue
        groups.setdefault(sk, []).append((name, status, size, src))
    hits = []
    for sk, members in groups.items():
        matched = [m for m in members if m[1] == "matched"]
        unmatched = [m for m in members if m[1] != "matched"]
        if matched and unmatched:
            hits.append({
                "skel": sk,
                "donor": matched[0][0], "donor_src": matched[0][3],
                "open": [m[0] for m in unmatched],
                "bytes": sum(m[2] or 0 for m in unmatched),
            })
    hits.sort(key=lambda h: -h["bytes"])
    if "--json" in sys.argv:
        print(json.dumps(hits, indent=1))
        return 0
    tot = sum(h["bytes"] for h in hits)
    print(f"{len(hits)} clone groups, {sum(len(h['open']) for h in hits)} units, {tot} B")
    for h in hits[:40]:
        print(f"  {h['bytes']:6d}B  donor {h['donor']:14s} -> {', '.join(h['open'][:6])}"
              f"{'' if len(h['open']) <= 6 else ' ...'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
