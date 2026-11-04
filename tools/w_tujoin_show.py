#!/usr/bin/env python3
"""Print the working set for one closed TU: members, sources, and open bodies.

Reconstructing a TU means holding its whole .text in view; the compiler emits
functions in source order and shares one pool across all of them, so a member
cannot be written without seeing the members it sits between. This prints, in
address order, each member's status and source (or the retail assembly of the
open ones), which is exactly the page a wave needs.

    python3 tools/w_tujoin_show.py main:fn_80159358            # members + open asm
    python3 tools/w_tujoin_show.py main:fn_80159358 --sources   # matched sources too
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
ASM = ROOT / "build" / "GF7E01" / "asm"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("tu")
    ap.add_argument("--sources", action="store_true")
    ap.add_argument("--asm", default="open", choices=["open", "none", "all"])
    a = ap.parse_args(argv)
    con = sqlite3.connect(DB)
    rows = con.execute("SELECT member,status,bytes FROM w_tujoin_tu_member "
                       "WHERE tu=? ORDER BY member", (a.tu,)).fetchone()
    found = con.execute("SELECT tu,module,text_start,text_end,members,open_members,"
                        "open_bytes,text_bytes,pool_entries,pool_clean,pool_note "
                        "FROM w_tujoin_tu WHERE tu=?", (a.tu,)).fetchone()
    if not found:
        print(f"no closed TU named {a.tu}")
        return 1
    tu, mod, ts, te, nm, om, ob, tb, pe, clean, note = found
    print(f"{tu}: {nm} members, {tb} B  .text 0x{ts:08X}..0x{te:08X}  "
          f"open {om}/{ob} B  pool {pe} clean={clean} {note}")
    members = con.execute("SELECT member,status,bytes FROM w_tujoin_tu_member "
                          "WHERE tu=? ORDER BY member", (tu,)).fetchall()
    for member, status, size in sorted(members, key=lambda r: r[0]):
        m, _, stem = member.partition(":")
        print(f"  {member:34s} {status:9s} {size:5d}")
    if a.asm == "none":
        return 0
    for member, status, size in sorted(members, key=lambda r: r[0]):
        m, _, stem = member.partition(":")
        if a.asm == "open" and status == "matched":
            continue
        asm = ASM / f"{stem}.s"
        if not asm.is_file():
            asm = ASM.parent / m / "asm" / f"{stem}.s"
        print(f"\n===== {member} ({status}, {size} B)")
        if a.sources:
            d = ROOT / "src" / "GF7E01" / ("" if m == "main" else m)
            for ext in (".c", ".cp"):
                p = d / f"{stem}{ext}"
                if p.is_file():
                    print(p.read_text())
        if asm.is_file():
            text = asm.read_text(errors="replace")
            print(text[text.index(".text"):] if ".text" in text else text)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
