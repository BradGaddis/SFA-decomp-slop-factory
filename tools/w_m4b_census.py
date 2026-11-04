#!/usr/bin/env python3
"""w_m4b_census.py - classify every unmatched m4 unit by whether it carries the
solved inlined lwalloc free blob, and measure the non-blob word count.

The blob is identified by a relocation reference to lbl_8_rodata_364 (the
"free out of range" format string), which only lwalloc's free emits.  The
blob extent is measured from the first `subi/addi rX, rP, -0x10` that is
followed within 3 words by `clrlwi. r0, rX, 28` to the last `stwx`/list store
before the function epilogue; that is the part a host reconstruction gets for
free.

usage: w_m4b_census.py [--json] [--module m4]
"""
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
INS = re.compile(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)")


def words(unit, module="m4"):
    p = ROOT / "build" / "GF7E01" / module / "asm" / f"{unit}.s"
    out = []
    for line in p.read_text().splitlines():
        m = INS.match(line)
        if m:
            out.append(m.group(4).strip())
    return out


def blob_span(ins):
    """Return (start, end) word indices of the first free blob, or None."""
    start = None
    for i, s in enumerate(ins):
        if re.match(r"(subi|addi) r\d+, r\d+, 0x10$", s):
            nxt = " ".join(ins[i + 1:i + 4])
            if "clrlwi. r0," in nxt or "clrlwi. r3," in nxt:
                start = i
                break
    if start is None:
        return None
    # end: last store that is part of the class/large-list insert; search the
    # next 130 words for the final stwx/stw into the free lists
    end = start
    for j in range(start, min(start + 160, len(ins))):
        if ins[j].startswith(("stwx", "stw r")) and "0x14(r1)" not in ins[j]:
            end = j
    return start, end


def main():
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows = conn.execute(
        "SELECT name, text_size FROM unit WHERE module='m4' AND status!='matched' "
        "ORDER BY text_size DESC").fetchall()
    recs = []
    for name, size in rows:
        ins = words(name)
        has = any("lbl_8_rodata_364" in s for s in ins)
        span = blob_span(ins) if has else None
        blobw = (span[1] - span[0] + 1) if span else 0
        recs.append({
            "unit": name, "bytes": size, "words": len(ins),
            "blob": has, "blob_words": blobw,
            "host_words": len(ins) - blobw,
        })
    if "--json" in sys.argv:
        print(json.dumps(recs, indent=1))
        return
    b = [r for r in recs if r["blob"]]
    nb = [r for r in recs if not r["blob"]]
    print(f"unmatched m4: {len(recs)} units / {sum(r['bytes'] for r in recs)} B")
    print(f"  with blob : {len(b)} units / {sum(r['bytes'] for r in b)} B "
          f"/ host_words sum {sum(r['host_words'] for r in b)}")
    print(f"  no blob   : {len(nb)} units / {sum(r['bytes'] for r in nb)} B")
    print("\n-- blob units by host_words/byte efficiency --")
    for r in sorted(b, key=lambda r: r["host_words"]):
        print(f"  {r['unit']:16s} {r['bytes']:5d}B words {r['words']:4d} "
              f"blob {r['blob_words']:3d} host {r['host_words']:4d}")


if __name__ == "__main__":
    main()
