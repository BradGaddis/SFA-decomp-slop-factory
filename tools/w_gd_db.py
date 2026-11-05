#!/usr/bin/env python3
"""Database for the __GDCurrentDL family wave (w_gd).

The wave rule is "no ledgers": every measured unit, its recipe and its residual live here,
so the next pass reads state instead of a prose file.

    python3 tools/w_gd_db.py --init
    python3 tools/w_gd_db.py --set fn_80188CD8 sealed --compiler GC/2.6 --flags -O4,p
    python3 tools/w_gd_db.py --set fn_80189A30 residual --pct 95.35 --note "2 words: load order"
    python3 tools/w_gd_db.py --report
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "w_gd.db"

SCHEMA = """
create table if not exists family (
  unit text primary key,
  text_size integer not null default 0,
  status text not null default 'todo',
  compiler text,
  flags text,
  pct real not null default 0,
  residual text,
  note text,
  ts real default (strftime('%s','now'))
);
create table if not exists macro (
  probe text primary key,          -- retail unit or gd function probed
  verdict text not null,           -- what the probe measured
  detail text,
  ts real default (strftime('%s','now'))
);
"""


PROJ = ROOT / "scratch" / "data" / "project.db"


def _status(module: str, name: str) -> tuple[str] | None:
    import sqlite3 as s  # noqa: PLC0415
    k = s.connect(f"file:{PROJ}?mode=ro", uri=True)
    row = k.execute("select status from unit where module=? and name=?",
                    (module, name)).fetchone()
    k.close()
    return row


def conn() -> sqlite3.Connection:
    DB.parent.mkdir(parents=True, exist_ok=True)
    c = sqlite3.connect(DB)
    c.executescript(SCHEMA)
    return c


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--init", action="store_true")
    ap.add_argument("--set", nargs=2, metavar=("UNIT", "STATUS"))
    ap.add_argument("--compiler")
    ap.add_argument("--flags")
    ap.add_argument("--pct", type=float)
    ap.add_argument("--residual")
    ap.add_argument("--note")
    ap.add_argument("--macro", nargs=2, metavar=("PROBE", "VERDICT"))
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)
    c = conn()
    if a.init:
        import subprocess  # noqa: PLC0415
        paths = subprocess.run(
            "grep -l lbl_80386AF0 build/GF7E01/asm/*.s build/GF7E01/*/asm/*.s",
            shell=True, capture_output=True, text=True, cwd=ROOT).stdout.split()
        rows = []
        for p in paths:
            q = Path(p)
            mod = "main" if q.parent.name == "asm" and q.parent.parent.name == "GF7E01" \
                else q.parent.parent.name
            rows.append((mod, q.stem))
        for mod, name in rows:
            size = (ROOT / "build" / "GF7E01" / "obj" / f"{name}.o").stat().st_size
            row = c.execute(
                "select status from unit where module=? and name=?",
                (mod, name)).fetchone() if False else _status(mod, name)
            if row and row[0] == "matched":
                continue
            c.execute("insert or ignore into family(unit, text_size) values (?,0)", (name,))
        # sizes from the retail objects
        for (name,) in c.execute("select unit from family").fetchall():
            p = ROOT / "build" / "GF7E01" / "obj" / f"{name}.o"
            if p.is_file():
                sys.path.insert(0, str(ROOT / "tools"))
                import match as M  # noqa: PLC0415
                size = len(M.section_bytes(p).get(".text", b""))
                c.execute("update family set text_size=? where unit=?", (size, name))
        c.commit()
    if a.set:
        unit, status = a.set
        sets, vals = ["status=?"], [status]
        for col in ("compiler", "flags", "residual", "note"):
            v = getattr(a, col)
            if v is not None:
                sets.append(f"{col}=?")
                vals.append(v)
        if a.pct is not None:
            sets.append("pct=?")
            vals.append(a.pct)
        vals.append(unit)
        c.execute(f"update family set {', '.join(sets)}, ts=strftime('%s','now') "
                  f"where unit=?", vals)
        if c.total_changes == 0:
            c.execute("insert into family(unit, status) values (?,?)", (unit, status))
        c.commit()
    if a.macro:
        c.execute("insert or replace into macro(probe, verdict) values (?,?)", a.macro)
        c.commit()
    if a.report:
        tot = c.execute("select count(*), sum(text_size) from family").fetchone()
        print(f"family {tot[0]} units / {tot[1]} B")
        for st, n, b in c.execute(
                "select status, count(*), sum(text_size) from family group by status "
                "order by 2 desc"):
            print(f"  {st:10s} {n:3d} units {b:6d} B")
        for unit, size, status, pct, note in c.execute(
                "select unit, text_size, status, pct, note from family "
                "where status != 'todo' order by status, text_size"):
            print(f"  {unit:26s} {size:5d} {status:10s} {pct:6.2f} {note or ''}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
