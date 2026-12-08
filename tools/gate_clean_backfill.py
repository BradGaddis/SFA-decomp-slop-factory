#!/usr/bin/env python3
"""Mark every candidate row with whether its SOURCE passes the asm gate.

WHY THIS EXISTS
---------------
Three stored facts about a candidate body look like provenance and are not:

  * `candidate.asm_block = 0`      - a row with no asm flag can still contain an inline-asm
                                     block. A 58-row queue built on this filter lost 23-24 rows
                                     at submit time to `asm block(s) [...] have no provenance`.
  * `body_measure.seq_exact = 100` - the stored 100 % body is very often an inline-asm
                                     transcription; laneB's 47-unit "gap" shrank to 12 once the
                                     gate was applied.
  * a gate-clean source              - can still compile to 4 % of retail if it is simply not the
                                     100 % body (laneB's third bucket: 31B1C 4.4 %, F560 15.7 %,
                                     tu_c13 4.3 %). Gate-clean is necessary, not sufficient.

The single fact that is trustworthy is `asm_provenance.gate_text(unit, source_text)`, because it
is the same decision the installer makes. So compute it once, store it, and let every consumer
read a column instead of re-deriving the answer (or, worse, not asking).

WHAT IT WRITES
--------------
`candidate.gate_clean` : 1 = source text has no unproven asm block, 0 = it does, NULL = the row
has no readable source. Additive and nullable, so no existing query breaks.

    python3 tools/gate_clean_backfill.py            # fill rows where gate_clean IS NULL
    python3 tools/gate_clean_backfill.py --all      # recompute everything (after a gate change)
    python3 tools/gate_clean_backfill.py --stats    # report, write nothing
"""
from __future__ import annotations

import argparse
import hashlib
import sqlite3
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"


def _con() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=120)
    con.execute("PRAGMA journal_mode=WAL")
    return con


def ensure_column(con: sqlite3.Connection) -> None:
    cols = {r[1] for r in con.execute("PRAGMA table_info(candidate)")}
    if "gate_clean" not in cols:
        con.execute("ALTER TABLE candidate ADD COLUMN gate_clean INTEGER")
        con.commit()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--all", action="store_true", help="recompute every row, not just NULLs")
    ap.add_argument("--stats", action="store_true", help="report only, write nothing")
    args = ap.parse_args(argv)

    sys.path.insert(0, str(ROOT / "tools"))
    from asm_provenance import gate_text  # noqa: PLC0415

    con = _con()
    if not args.stats:
        ensure_column(con)

    where = "" if args.all else " WHERE c.gate_clean IS NULL"
    rows = list(con.execute(
        "SELECT c.unit, c.path, c.sha1 FROM candidate c"
        + (" WHERE c.path IS NOT NULL" if args.stats else
           " WHERE c.path IS NOT NULL" + (" AND c.gate_clean IS NULL" if not args.all else ""))
        + " GROUP BY c.unit, c.sha1"))
    if args.stats:
        counts = Counter(con.execute(
            "SELECT COALESCE(gate_clean, -1), COUNT(*) FROM candidate GROUP BY 1"))
        for k, v in sorted(counts.items()):
            label = {-1: "not computed", 0: "unproven asm", 1: "gate-clean"}.get(k, str(k))
            print(f"  {v:6d}  {label}")
        return 0

    # Cache by content hash: lanes store the same body text under many paths and waves.
    verdict: dict[str, int] = {}
    updated = skipped = 0
    for unit, path, sha in rows:
        p = Path(path) if path else None
        if p is None or not p.is_file():
            skipped += 1
            continue
        try:
            data = p.read_bytes()
        except OSError:
            skipped += 1
            continue
        key = hashlib.sha1(data).hexdigest()
        val = verdict.get(key)
        if val is None:
            try:
                val = 0 if gate_text(unit, data.decode("utf-8", "replace"))["unproven"] else 1
            except BaseException:  # noqa: BLE001
                # SystemExit, not Exception: asm_provenance raises it out of its ELF reader when
                # the unit's retail object is not ELF32-BE (measured: build/GF7E01/m8/obj/
                # fn_11_11AF0.o). One malformed retail object must not abort a 4,000-row
                # backfill, and an unprovable body is UNKNOWN (NULL), never "clean".
                skipped += 1
                continue
            verdict[key] = val
        # KEYED BY CONTENT, not by (unit, path). The first version updated a single row and left
        # 125,586 sibling rows NULL even though their body text had already been decided - the
        # same source is stored under many paths and waves. One verdict covers every row that
        # shares the sha1.
        con.execute("UPDATE candidate SET gate_clean=? WHERE sha1=?", (val, key))
        updated += 1
    con.commit()
    print(f"gate_clean: updated {updated} row(s), skipped {skipped}, "
          f"{len(verdict)} distinct body content(s)")
    for k, v in sorted(Counter(con.execute(
            "SELECT COALESCE(gate_clean,-1), COUNT(*) FROM candidate GROUP BY 1"))):
        label = {-1: "not computed", 0: "unproven asm", 1: "gate-clean"}.get(k, str(k))
        print(f"  {v:6d}  {label}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
