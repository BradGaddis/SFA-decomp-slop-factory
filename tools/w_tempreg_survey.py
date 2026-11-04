#!/usr/bin/env python3
"""Survey the allocator-temp-reg wall: compile each candidate, align against retail, keep
only the units whose residual is a register-choice substitution (same mnemonic, same size).

    python3 tools/w_tempreg_survey.py --class /tmp/opencode/tempreg_class.json --top 40

Writes /var/tmp/w_tempreg/w.db (sqlite): one row per unit with the alignment text and a
classification of every distinct edit. Read-only on the repository.
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff  # noqa: E402

DB = Path("/var/tmp/w_tempreg/w.db")

SCHEMA = """
create table if not exists unit (
  unit text primary key, src text, compiler text, flags text, pct real, bytes int,
  built int, cand_pct real, n_diff int, size_match int, reloc_eq int,
  align text, cls text
);
"""

MNEM = re.compile(r"^\s*([a-z0-9.]+)")


def classify(rows: list[dict]) -> str:
    """Classify each word-aligned difference: register-only (same opcode after stripping
    register numbers) or a real body difference."""
    out = []
    for row in rows:
        r, c = row["retail"], row["candidate"]
        mr = re.sub(r"\b[rf]\d+\b", "R", r)
        mc = re.sub(r"\b[rf]\d+\b", "R", c)
        if mr == mc:
            rr = re.findall(r"\b[rf]\d+\b", r)
            cc = re.findall(r"\b[rf]\d+\b", c)
            out.append(row["offset"] + " reg:" + "/".join(rr) + ">" + "/".join(cc))
        else:
            out.append(row["offset"] + " body:" + r + " > " + c)
    return " | ".join(out)


def one(row: dict, conn: sqlite3.Connection) -> None:
    unit, src = row["unit"], Path(row["src"])
    module, _, stem = unit.rpartition(":")
    retail = M.unit_paths(module, stem)["retail"]
    rec = dict(unit=unit, src=str(src), compiler=row["compiler"], flags=row["flags"],
               pct=row["pct"], bytes=row["bytes"], built=0, cand_pct=None,
               n_diff=None, size_match=None, reloc_eq=None, align="", cls="")
    if not src.is_file():
        rec["align"] = "no source"
        return _store(conn, rec)
    flags = row["flags"].split()
    obj = Path(tempfile.mkdtemp(prefix="wtr-")) / f"{stem}.o"
    ok, log, used = M.build_like_install(src, obj, row["compiler"], flags, retail)
    if not ok:
        rec["align"] = "compile fail: " + log[-400:]
        return _store(conn, rec)
    rec["built"] = 1
    d = insn_diff.diff(obj, retail, limit=40)
    rec["cand_pct"] = d["text_pct"]
    rec["n_diff"] = d["difference_count"]
    rec["size_match"] = int(d["size_match"])
    rec["reloc_eq"] = int(d["relocations_equal"])
    al = insn_diff.align(obj, retail)
    rec["align"] = al[:20000]
    allrows = insn_diff.diff(obj, retail, limit=400)["first_differences"]
    rec["cls"] = classify(allrows)[:4000]
    _store(conn, rec)


_LOCK = __import__("threading").Lock()


def _store(conn, rec):
    cols = ",".join(rec)
    qs = ",".join("?" * len(rec))
    with _LOCK:
        conn.execute(f"insert or replace into unit ({cols}) values ({qs})", tuple(rec.values()))
        conn.commit()


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--class", dest="klass", default="/tmp/opencode/tempreg_class.json")
    ap.add_argument("--top", type=int, default=0, help="only the N highest candidate pct")
    ap.add_argument("--min-pct", type=float, default=0.0)
    ap.add_argument("--units", default="")
    ap.add_argument("--jobs", type=int, default=1)
    a = ap.parse_args(argv)
    rows = json.loads(Path(a.klass).read_text())
    if a.units:
        want = {u for u in a.units.split(",") if u}
        rows = [r for r in rows if r["unit"] in want]
    rows = [r for r in rows if r["pct"] >= a.min_pct]
    rows.sort(key=lambda r: -r["pct"])
    if a.top:
        rows = rows[: a.top]
    DB.parent.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB, check_same_thread=False)
    conn.execute("pragma journal_mode=wal")
    conn.executescript(SCHEMA)
    if a.jobs > 1:
        from concurrent.futures import ThreadPoolExecutor
        def work(r, i):
            try:
                one(r, conn)
            except Exception as exc:  # noqa: BLE001
                print(f"{r['unit']}: error {exc}", file=sys.stderr)
            print(f"[{i}/{len(rows)}] {r['unit']}", file=sys.stderr)
        with ThreadPoolExecutor(max_workers=a.jobs) as ex:
            list(ex.map(lambda t: work(t[1], t[0]), list(enumerate(rows, 1))))
        return 0
    for i, r in enumerate(rows, 1):
        try:
            one(r, conn)
        except Exception as exc:  # noqa: BLE001
            print(f"{r['unit']}: error {exc}", file=sys.stderr)
        print(f"[{i}/{len(rows)}] {r['unit']}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
