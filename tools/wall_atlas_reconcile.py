#!/usr/bin/env python3
"""Close wall-atlas rows whose unit is already in the tree.

`wall_atlas.py --build` is a snapshot: it re-measures the *unmatched* units at the moment
it runs and writes one row per unit. Nothing invalidates those rows afterwards, so a wave
that installs a unit leaves its `text+reloc-exact  installable now` row behind for ever, and
every later lane is handed work that is already finished.

Measured 2026-11-11 (lane266): the wall `text+reloc-exact` held 28 rows and all 28 were
already closed - 22 installed as their own unit (`unit.status='matched'`, sources in
`src/GF7E01/`) and 6 that are functions *inside* a matched translation unit
(`tu_gxframebuf`, `tu_80159928`, `tu_gxbump`), where the owning TU's whole `.text` is
byte-exact and the function is renamed by the TU's registered post (`extab_rename.py`
maps `GXSetDispCopyGamma=fn_80159018`, `__GXUpdateBPMask=fn_8015AD58`). A lane reading the
atlas would have spent a wave re-deriving 28 finished units.

Two closure reasons, both provable without a compile:

  installed     the unit has a `unit` row with status='matched'
  covered-by    the unit is not a unit at all; its address falls inside the `.text` block of
                a MATCHED split block (its name is `fn_<hex>` / `lbl_<hex>`, or the address
                comes from a `<Name>=fn_<hex>` pair in a registered post)

Closed rows are copied to `wall_atlas_closed` with the evidence, then removed from
`wall_atlas_unit`, and the `wall_atlas` aggregate for an affected wall is recomputed from
the rows that remain (the aggregate is a pure function of them - see
`wall_atlas.write_tables`).

    python3 tools/wall_atlas_reconcile.py            # report only (exit 1 if stale)
    python3 tools/wall_atlas_reconcile.py --apply    # close them
    python3 tools/wall_atlas_reconcile.py --wall text+reloc-exact --apply
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
TS = time.time()

ADDR_NAME = re.compile(r"^(?:fn|lbl|auto|jumptable|__)[A-Za-z]*_?([0-9A-Fa-f]{7,8})$")


def split_text_blocks() -> list[tuple[str, str, int, int]]:
    """(module, unit, start, end) for every `.text` block in the split."""
    out: list[tuple[str, str, int, int]] = []
    paths = [CONF / "splits.txt"] + sorted(CONF.glob("*/splits.txt"))
    for path in paths:
        if not path.is_file():
            continue
        module = "" if path.parent == CONF else path.parent.name
        unit = ""
        for line in path.read_text(errors="replace").splitlines():
            m = re.match(r"^(\S[^:]*):\s*$", line)
            if m:
                unit = m.group(1)
                continue
            m = re.match(r"^\s+\.text\s+start:(0x[0-9A-Fa-f]+)\s+end:(0x[0-9A-Fa-f]+)", line)
            if m and unit:
                out.append((module, unit, int(m.group(1), 16), int(m.group(2), 16)))
    return out


def name_address(unit: str) -> int | None:
    m = ADDR_NAME.match(unit)
    if not m:
        return None
    try:
        return int(m.group(1), 16)
    except ValueError:
        return None


def post_renames() -> dict[str, str]:
    """`fn_<hex>`/symbol targets named by a unit's registered post -> owning unit.

    A TU's registered post is `extab_rename.py <obj> @221=lbl_8038AA70 GXSetCopyDispGamma=...`
    - the map is the project's own statement that `fn_80159018` is a function inside that
    unit, so it is evidence for `covered-by`, not a guess. Read once: the per-row version of
    this call walked 5,648 matched units and re-parsed the JSON each time.
    """
    path = CONF / "unit_post.json"
    if not path.is_file():
        return {}
    try:
        data = json.loads(path.read_text())
    except (OSError, ValueError):
        return {}
    out: dict[str, str] = {}
    for key, cmd in data.items():
        if not isinstance(cmd, str):
            continue
        module, _, stem = key.rpartition(":")
        for token in cmd.split():
            if "=" in token:
                lhs, _, rhs = token.partition("=")
                out.setdefault(rhs, f"{module or 'main'}:{stem}")
    return out


def defined_symbols(obj: Path) -> set[str]:
    """Global symbol names this object DEFINES, read straight from ELF32 .symtab.

    A symbol a matched unit defines is already inside bytes the tree proves: the unit's
    whole `.text` is retail's. That is evidence for `covered-by` even when the name is not
    `fn_<hex>` and not in a registered post - the SDK carve left names like
    `__GXSetTmemConfig` inside `tu_gxtext`, and the address matcher cannot see them
    because their name carries no address. Reading the table directly keeps this cheap
    enough to run inside defect_regress (no subprocess per object).
    """
    import struct
    try:
        blob = obj.read_bytes()
    except OSError:
        return set()
    if blob[:4] != b"\x7fELF" or blob[4] != 1:
        return set()
    e = "<" if blob[5] == 1 else ">"
    try:
        shoff, = struct.unpack_from(e + "I", blob, 0x20)
        shent, shnum = struct.unpack_from(e + "HH", blob, 0x2E)
        entsize = shent or 40
        secs = [struct.unpack_from(e + "10I", blob, shoff + i * entsize) for i in range(shnum)]
    except struct.error:
        return set()
    sym = next((s for s in secs if s[1] == 2), None)  # SHT_SYMTAB
    if sym is None or sym[5] // 16 > 20000:
        return set()
    strtab = secs[sym[6]] if sym[6] < len(secs) else None
    if strtab is None:
        return set()
    names = blob[strtab[4]:strtab[4] + strtab[5]]
    out: set[str] = set()
    try:
        for i in range(sym[5] // 16):
            st_name, _val, _size, info, _other, shndx = struct.unpack_from(
                e + "IIIBBH", blob, sym[4] + i * 16)
            if shndx == 0 or (info >> 4) == 0:  # undefined or local
                continue
            end = names.find(b"\0", st_name)
            if end < 0:
                continue
            name = names[st_name:end].decode("latin-1")
            if name:
                out.add(name)
    except struct.error:
        return set()
    return out


def defined_in_matched(con) -> dict[str, str]:
    """symbol name -> owning matched unit, for every object the tree has built."""
    import sys
    out: dict[str, str] = {}
    seen: dict[str, int] = {}
    built = ROOT / "build" / "GF7E01"
    for module, name in con.execute(
            "SELECT module,name FROM unit WHERE status='matched'").fetchall():
        base = built if module == "main" else built / module
        obj = base / "src" / f"{name}.o"
        if not obj.is_file():
            continue
        for sym in defined_symbols(obj):
            if sym in out and out[sym] != f"{module}:{name}":
                seen[sym] = seen.get(sym, 1) + 1
                continue
            out[sym] = f"{module}:{name}"
    # A name defined by more than one matched unit proves nothing about which one owns it.
    for sym, n in seen.items():
        out.pop(sym, None)
    print(f"wall_atlas_reconcile: indexed {len(out)} defined symbol(s) across matched units",
          file=sys.stderr)
    return out


def classify(con, row) -> tuple[str, str]:
    """('open'|'installed'|'covered-by', evidence)."""
    module, unit = row["module"], row["unit"]
    st = con.execute("SELECT status FROM unit WHERE module=? AND name=?", (module, unit)).fetchone()
    if st and st[0] == "matched":
        return "installed", f"unit.status=matched ({module}:{unit})"
    addr = name_address(unit)
    if addr is not None:
        hit = classify.by_addr(addr)  # type: ignore[attr-defined]
        if hit:
            return "covered-by", f"0x{addr:08X} inside matched {hit}"
    owner = classify.renamed.get(unit)  # type: ignore[attr-defined]
    if owner:
        return "covered-by", f"named by matched {owner} registered post"
    if st is None:
        index = getattr(classify, "defined", None)
        if index is None:
            index = defined_in_matched(con)
            classify.defined = index  # type: ignore[attr-defined]
        owner = index.get(unit)
        if owner:
            return "covered-by", f"defined by matched {owner} (whole unit .text is retail's)"
    return "open", ""


def load_matchers(con) -> None:
    import bisect
    blocks = [b for b in split_text_blocks()
              if ((b[0] or "main"), b[1]) in
              {(m or "main", n) for m, n in
               con.execute("SELECT module,name FROM unit WHERE status='matched'").fetchall()}]
    blocks.sort(key=lambda b: b[2])
    starts = [b[2] for b in blocks]

    def by_addr(addr: int) -> str | None:
        i = bisect.bisect_right(starts, addr) - 1
        if i >= 0:
            m, u, s, e = blocks[i]
            if s <= addr < e:
                return f"{m or 'main'}:{u}"
        return None

    classify.by_addr = by_addr  # type: ignore[attr-defined]
    classify.renamed = post_renames()  # type: ignore[attr-defined]


SCHEMA = """
CREATE TABLE IF NOT EXISTS wall_atlas_closed (
    module TEXT,
    unit TEXT,
    wall TEXT,
    reason TEXT,
    evidence TEXT,
    bytes INTEGER,
    best_src TEXT,
    ts REAL
);
"""


def recompute_wall(con, wall: str) -> dict | None:
    """Rebuild the `wall_atlas` aggregate for one wall from its remaining unit rows."""
    rows = con.execute(
        "SELECT bytes, measured, best_pct, words_off FROM wall_atlas_unit WHERE wall=?",
        (wall,)).fetchall()
    if not rows:
        con.execute("DELETE FROM wall_atlas WHERE wall=?", (wall,))
        return None
    total = sum(r[0] or 0 for r in rows)
    measured = sum(r[1] or 0 for r in rows)
    best = max((r[2] or 0.0) for r in rows)
    offs = sorted(r[3] for r in rows if r[3] is not None)
    med = offs[len(offs) // 2] if offs else None
    w0 = sum(1 for o in offs if o == 0)
    w1 = sum(1 for o in offs if o <= 1)
    w2 = sum(1 for o in offs if o <= 2)
    w3 = sum(1 for o in offs if o <= 3)
    con.execute(
        "UPDATE wall_atlas SET units=?, bytes=?, units_measured=?, best_pct=?, exact_words0=?, "
        "within1=?, within2=?, within3=?, median_words_off=?, ts=? WHERE wall=?",
        (len(rows), total, measured, round(best, 2), w0, w1, w2, w3, med, TS, wall))
    return {"units": len(rows), "bytes": total, "best_pct": round(best, 2)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true", help="write the closures")
    ap.add_argument("--wall", default="", help="only this wall")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    if not DB.is_file():
        print(f"wall_atlas_reconcile: no database at {DB}", file=sys.stderr)
        return 2
    con = sqlite3.connect(DB, timeout=180)
    try:
        cols = {r[1] for r in con.execute("PRAGMA table_info(wall_atlas_unit)")}
        if not cols:
            print("wall_atlas_reconcile: wall_atlas_unit is absent (nothing to reconcile)")
            return 0
        load_matchers(con)
        sql = "SELECT module,unit,wall,bytes,best_src FROM wall_atlas_unit"
        params: tuple = ()
        if args.wall:
            sql += " WHERE wall=?"
            params = (args.wall,)
        rows = [dict(zip(("module", "unit", "wall", "bytes", "best_src"), r))
                for r in con.execute(sql, params)]
        closed, open_rows = [], []
        for row in rows:
            reason, why = classify(con, row)
            (open_rows if reason == "open" else closed).append({**row, "reason": reason,
                                                               "evidence": why})
        report = {"wall": args.wall or "all", "scanned": len(rows), "open": len(open_rows),
                  "closed": len(closed), "applied": False,
                  "closed_rows": [{k: r[k] for k in ("module", "unit", "wall", "reason",
                                                     "evidence")} for r in closed]}
        if closed and args.apply:
            con.executescript(SCHEMA)
            con.executemany(
                "INSERT INTO wall_atlas_closed (module,unit,wall,reason,evidence,bytes,best_src,ts) "
                "VALUES (?,?,?,?,?,?,?,?)",
                [(r["module"], r["unit"], r["wall"], r["reason"], r["evidence"], r["bytes"],
                  r["best_src"], TS) for r in closed])
            for r in closed:
                con.execute("DELETE FROM wall_atlas_unit WHERE module=? AND unit=? AND wall=?",
                            (r["module"], r["unit"], r["wall"]))
            walls = sorted({r["wall"] for r in closed})
            report["walls_recomputed"] = {w: recompute_wall(con, w) for w in walls}
            con.commit()
            report["applied"] = True
        if args.json:
            print(json.dumps(report, indent=1))
        else:
            print(f"wall_atlas_reconcile: {report['scanned']} row(s) scanned, "
                  f"{report['open']} open, {report['closed']} already closed")
            for r in report["closed_rows"]:
                print(f"  {r['reason']:<11} {r['module']}:{r['unit']}  [{r['wall']}]  "
                      f"{r['evidence']}")
            if closed and not args.apply:
                print("  (report only; pass --apply to close these rows)")
        return 0 if (args.apply or not closed) else 1
    finally:
        con.close()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
