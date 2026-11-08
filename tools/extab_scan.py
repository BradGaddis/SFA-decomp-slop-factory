#!/usr/bin/env python3
"""Which unmatched units were built as real C++ by NAMCO?

Retail objects carrying .extab/.extabindex sections were compiled from C++ with
exception handling on. Their unit is unreachable for a C-transliteration install: the
relocation stream contains mangled function/type names and the section set itself is
the C++ evidence. This scans every unmatched unit's retail split object and records
the result in the project DB (table cpp_unit), so lanes pick targets from the database
instead of re-grepping disassembly.

    python3 tools/extab_scan.py            # scan all modules, upsert cpp_unit
"""
from __future__ import annotations
import json, os, sqlite3, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
OBJDUMP = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"


def sections(obj: Path) -> list[str]:
    out = subprocess.run([str(OBJDUMP), "-h", str(obj)], capture_output=True, text=True).stdout
    secs = []
    for line in out.splitlines():
        parts = line.split()
        # dtk split objects use bare section names ('extab', '.text'); take the first
        # field that reads like a section name (starts with '.' or is an identifier
        # followed by a hex size).
        for i, tok in enumerate(parts):
            if tok.startswith("."):
                secs.append(tok)
                break
            if i == 1 and tok.isalpha():
                secs.append(tok)
                break
    return secs


def main() -> int:
    db = sqlite3.connect(DB)
    db.execute("CREATE TABLE IF NOT EXISTS cpp_unit (module TEXT, unit TEXT, extab INTEGER, "
               "text_size INTEGER, ts REAL, PRIMARY KEY (module, unit))")
    rows = db.execute("SELECT module, name, text_size FROM unit WHERE status!='matched' "
                      "AND text_size>0").fetchall()
    targets = [(m, n, sz, ROOT / "build" / "GF7E01" / ("" if m == "main" else m) / "obj" / f"{n}.o")
               for m, n, sz in rows]
    targets = [t for t in targets if t[3].is_file()]

    def probe(t):
        m, n, sz, obj = t
        try:
            secs = sections(obj)
        except Exception:
            return (m, n, None, sz)
        return (m, n, 1 if ("extab" in secs or "extabindex" in secs) else 0, sz)

    with ThreadPoolExecutor(max_workers=16) as ex:
        res = list(ex.map(probe, targets))
    now = time.time()
    db.executemany("INSERT OR REPLACE INTO cpp_unit VALUES (?,?,?,?,?)",
                   [(m, n, e, sz, now) for m, n, e, sz in res])
    db.commit()
    cpp = [r for r in res if r[2]]
    print(f"scanned {len(res)} open objects; C++ (extab) units: {len(cpp)}, "
          f"bytes {sum(r[3] for r in cpp)}")
    for m, n, _, sz in sorted(cpp, key=lambda r: -r[3])[:30]:
        print(f"  {m}:{n} {sz}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
