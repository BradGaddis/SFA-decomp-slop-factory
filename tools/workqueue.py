#!/usr/bin/env python3
"""Turn every unmatched unit into a measured, named-blocker work item.

The database records status and a match percentage, which answers "is it done" but
not "what would it take". A wave then pulls whatever list it happens to think of, and
units with structural blockers get attempted over and over. This classifies each
unmatched unit once, from its retail object, into a queue row that names the blocker,
and every wave reads its work list from that table instead.

Blockers, in the order they decide the approach:
    matched        source exists
    jumptable      retail relocations reference a jumptable_* symbol in a data unit
    extab          retail object owns extab/extabindex (C++ exception tables)
    pool           retail references a .sdata2/.rodata symbol from a float conversion,
                   i.e. the compiler-owned pool constant class
    data-own       retail unit owns non-empty .data/.rodata/.bss
    padding        retail .text is longer than its symbols (trailing alignment)
    text           code itself has to be reconstructed

Size bands follow what a wave can actually do in one sitting:
    <=128, 129-256, 257-512, 513-1024, 1025-2048, >2048 bytes

    python3 tools/workqueue.py --build            # classify and write the queue table
    python3 tools/workqueue.py --summary          # distribution by blocker and band
    python3 tools/workqueue.py --pull --band 256 --blocker text --limit 40
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import subprocess
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
VERSION = "GF7E01"
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"

SCHEMA = """
CREATE TABLE IF NOT EXISTS queue (
    module     TEXT NOT NULL,
    unit       TEXT NOT NULL,
    bytes      INTEGER NOT NULL,
    band       INTEGER NOT NULL,      -- upper bound of the size band
    functions  INTEGER NOT NULL,
    blocker    TEXT NOT NULL,         -- see the module docstring
    detail     TEXT NOT NULL DEFAULT '',
    extab      INTEGER NOT NULL DEFAULT 0,
    jumptable  INTEGER NOT NULL DEFAULT 0,
    owns_data  TEXT NOT NULL DEFAULT '',
    cluster    TEXT NOT NULL DEFAULT '',
    compiler   TEXT NOT NULL DEFAULT '',
    PRIMARY KEY (module, unit)
)
"""

BANDS = (128, 256, 512, 1024, 2048, 1 << 30)


def band_of(size: int) -> int:
    for b in BANDS:
        if size <= b:
            return b
    return BANDS[-1]


def sections(obj: Path) -> dict[str, int]:
    if not obj.is_file():
        return {}
    out = subprocess.run([str(READELF), "-S", str(obj)], capture_output=True, text=True).stdout
    sizes: dict[str, int] = {}
    for line in out.splitlines():
        t = line.split()
        if len(t) > 6 and (t[2].startswith(".") or t[2] in ("extab", "extabindex")):
            try:
                sizes[t[2]] = int(t[6], 16)
            except ValueError:
                pass
    return sizes


def symbols(obj: Path) -> list[tuple[str, int, int]]:
    if not obj.is_file():
        return []
    out = subprocess.run([str(NM), "-S", "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 4:
            try:
                rows.append((p[3], int(p[0], 16), int(p[1], 16)))
            except ValueError:
                pass
    return rows


def referenced_data(obj: Path) -> list[str]:
    """Symbol names the object's relocations point at."""
    if not obj.is_file():
        return []
    out = subprocess.run([str(READELF), "-r", str(obj)], capture_output=True, text=True).stdout
    names = []
    for line in out.splitlines():
        # "0000000c  0000076d R_PPC_EMB_SDA21   00000000   lbl_80389F70 + 0"
        m = re.search(r"R_PPC_\w+\s+[0-9A-Fa-f]+\s+(\S+)", line)
        if m:
            names.append(m.group(1))
    return names


def classify(module: str, unit: str, size: int, funcs: int, compiler: str) -> dict:
    paths = M.unit_paths(module, unit)
    obj = paths["retail"]
    secs = sections(obj)
    refs = referenced_data(obj)
    syms = symbols(obj)
    # readelf names the sections .extab/.extabindex; the bare names never match, so
    # this classification used to report extab=0 for every unit.
    extab = 1 if secs.get(".extab") or secs.get(".extabindex") \
        or secs.get("extab") or secs.get("extabindex") else 0
    jump = 1 if any(r.startswith("jumptable_") for r in refs) else 0
    owned = [s for s in (".data", ".rodata", ".bss", ".sdata", ".sdata2", ".sbss", ".sbss2")
             if secs.get(s)]
    # `pool` must mean "the candidate will emit a private pool entry that has to be
    # retargeted", which is a COMPILER-PRIVATE symbol (`@27`, `.rodata.0`). A reference to a
    # NAMED module symbol (`lbl_18_rodata_110`) is not a pool wall at all: the source declares
    # it extern and no private section is emitted. The old test matched the named form, so 341
    # units were labelled pool for nothing - three lanes measured the label wrong and 12 of 15
    # m8 rows reported "no private pool entries" (defects #940/#951). Measured over the whole
    # remaining pool slice: 341 rows, 341 named-only, 0 with a private entry.
    pool = 1 if any(r.startswith("@") or ".rodata." in r or ".sdata2." in r for r in refs) else 0
    named_rodata = 1 if any(re.search(r"(rodata|sdata2)_", r) for r in refs) else 0
    sym_end = max((a + s for _n, a, s in syms), default=0)
    pad = max(0, secs.get(".text", 0) - sym_end)
    if extab:
        blocker, detail = "extab", "owns extab/extabindex"
    elif jump:
        blocker, detail = "jumptable", "references a jumptable_* data symbol"
    elif owned:
        blocker, detail = "data-own", "owns " + ",".join(owned)
    elif pool:
        blocker, detail = "pool", "references a compiler-private pool entry (@N / .rodata.0)"
    elif named_rodata:
        blocker, detail = ("text",
                           "references named module rodata (declare it extern; this is NOT a "
                           "pool wall)")
    elif pad:
        blocker, detail = "padding", f"{pad} trailing bytes"
    else:
        blocker, detail = "text", "code must be reconstructed"
    return {
        "module": module, "unit": unit, "bytes": size, "band": band_of(size),
        "functions": funcs, "blocker": blocker, "detail": detail,
        "extab": extab, "jumptable": jump,
        "owns_data": ",".join(owned), "compiler": compiler,
        "cluster": f"{module}:{size // 64}",
    }


def build(conn: sqlite3.Connection) -> Counter:
    conn.execute(SCHEMA)
    conn.commit()
    rows = conn.execute(
        "SELECT u.module, u.name, u.text_size, u.functions,"
        "       COALESCE(m.mw_version, '') "
        "  FROM unit u LEFT JOIN (SELECT name AS n, '' AS mw_version FROM unit) m"
        "    ON 0 "
        " WHERE u.status != 'matched' AND u.text_size > 0").fetchall()
    mw = json.loads((ROOT / "config" / VERSION / "unit_mw.json").read_text())
    counts: Counter = Counter()
    conn.execute("DELETE FROM queue")
    for module, name, size, funcs, _ in rows:
        row = classify(module, name, size, funcs, mw.get(f"{module}:{name}", mw.get(name, "")))
        counts[row["blocker"]] += 1
        conn.execute(
            "INSERT OR REPLACE INTO queue(module,unit,bytes,band,functions,blocker,detail,"
            "extab,jumptable,owns_data,cluster,compiler) VALUES(?,?,?,?,?,?,?,?,?,?,?,?)",
            (row["module"], row["unit"], row["bytes"], row["band"], row["functions"],
             row["blocker"], row["detail"], row["extab"], row["jumptable"],
             row["owns_data"], row["cluster"], row["compiler"]))
    conn.commit()
    return counts


def summary(conn: sqlite3.Connection) -> None:
    conn.execute(SCHEMA)
    refresh(conn)
    print(f"{'blocker':<11} {'units':>6} {'bytes':>10}")
    for blocker, n, b in conn.execute(
            "SELECT blocker, COUNT(*), SUM(bytes) FROM queue GROUP BY blocker"
            " ORDER BY SUM(bytes) DESC"):
        print(f"{blocker:<11} {n:6d} {b:10,d}")
    print()
    print(f"{'band':>6} {'units':>6} {'bytes':>10}  blockers")
    for band, n, b, bl in conn.execute(
            "SELECT band, COUNT(*), SUM(bytes), GROUP_CONCAT(DISTINCT blocker)"
            " FROM queue GROUP BY band ORDER BY band"):
        label = f"<={band}" if band < (1 << 30) else "big"
        print(f"{label:>6} {n:6d} {b:10,d}  {bl}")


def refresh(conn: sqlite3.Connection) -> dict:
    """Drop queue rows whose unit is installed or no longer in the split.

    `queue` is populated from `unit.status != 'matched'` once, and the installer changes
    `status` without touching the queue. Three rows in band <= 256 (`fn_801438E4`,
    `fn_801439D8`, `fn_801551DC`) were installed while still on the list, so every "N left"
    count was three high and a wave could spend a session on done units. Two deletes are
    cheaper than rebuilding the whole classification, and they run on every read path.
    """
    matched = conn.execute(
        "DELETE FROM queue WHERE EXISTS ("
        "  SELECT 1 FROM unit u WHERE u.module = queue.module AND u.name = queue.unit"
        "    AND u.status = 'matched')").rowcount
    gone = conn.execute(
        "DELETE FROM queue WHERE NOT EXISTS ("
        "  SELECT 1 FROM unit u WHERE u.module = queue.module AND u.name = queue.unit)"
    ).rowcount
    conn.commit()
    return {"matched_removed": matched, "unit_gone_removed": gone}


def pull(conn: sqlite3.Connection, args) -> None:
    conn.execute(SCHEMA)
    refresh(conn)
    q = ("SELECT module, unit, bytes, functions, blocker, detail FROM queue"
         " WHERE 1=1")
    params: list = []
    # --band N is an *upper* bound, which silently returns the smallest units no matter which
    # band a caller asks for. --band-min makes a slice explicit ("this wave owns 512..1024") so
    # parallel waves stop being handed the same 40 units.
    if getattr(args, "band_min", None):
        q += " AND band > ?"
        params.append(args.band_min)
    if args.band:
        q += " AND band <= ?"
        params.append(args.band)
    if args.blocker:
        q += " AND blocker = ?"
        params.append(args.blocker)
    if args.module:
        q += " AND module = ?"
        params.append(args.module)
    q += " ORDER BY bytes ASC LIMIT ?"
    params.append(args.limit)
    for module, unit, size, funcs, blocker, detail in conn.execute(q, params):
        name = unit if module == "main" else f"{module}:{unit}"
        print(f"{size:6d} {funcs:3d}fn {blocker:<10} {name:<28} {detail}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--summary", action="store_true")
    ap.add_argument("--pull", action="store_true")
    ap.add_argument("--band", type=int, help="upper bound of the size band (inclusive)")
    ap.add_argument("--band-min", type=int, help="exclusive lower bound of the size band")
    ap.add_argument("--blocker")
    ap.add_argument("--module")
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--refresh", action="store_true",
                    help="drop queue rows for installed/vanished units and exit")
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    if args.refresh:
        print(json.dumps(refresh(conn), indent=1))
        return 0
    if args.build:
        counts = build(conn)
        print(f"queue built: {sum(counts.values())} unmatched units")
        for k, v in counts.most_common():
            print(f"  {k:<11} {v}")
    if args.summary or not (args.build or args.pull):
        summary(conn)
    if args.pull:
        pull(conn, args)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
