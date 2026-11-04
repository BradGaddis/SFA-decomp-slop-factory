#!/usr/bin/env python3
"""Bulk, truthful re-measure of candidate sources for a slice, using the install recipe.

Recorded scores in `wall_atlas_unit` are stale: sources were edited, flags were retuned, and
`pct` there was measured with a different compiler set. This walks a JSON list of
{unit, src, compiler, flags} through `handlers.lanes.prepare_candidate` -- the same path
`tools/unit_sections.py` uses -- and writes one row per unit to sqlite with the section verdict,
the word diff and both instructions at the first differing word.

    python3 tools/w_slice15_measure.py --spec /var/tmp/w_slice15/measure.json \
        --db /var/tmp/w_slice15/measure.db --jobs 3
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402
from unit_sections import compare, _defined_text  # noqa: E402

SCHEMA = """
CREATE TABLE IF NOT EXISTS measure(
  ts REAL, unit TEXT, src TEXT, compiler TEXT, flags TEXT, built INT,
  pct REAL, words_off INT, size_match INT, reloc_equal INT, sym_ok INT,
  clean INT, diff TEXT, note TEXT);
CREATE TABLE IF NOT EXISTS best(unit TEXT PRIMARY KEY, pct REAL, words_off INT,
  clean INT, src TEXT, compiler TEXT, flags TEXT, diff TEXT, ts REAL);
"""


def one(item: dict) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unit, src = item["unit"], item["src"]
    compiler = item.get("compiler") or "GC/1.3"
    flags = item.get("flags") or ["-O4,p", "-sdata", "0", "-sdata2", "0"]
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    row = {"ts": time.time(), "unit": unit, "src": src, "compiler": compiler,
           "flags": " ".join(flags), "built": 0, "pct": 0.0, "words_off": -1,
           "size_match": 0, "reloc_equal": 0, "sym_ok": 0, "clean": 0,
           "diff": "", "note": ""}
    if not Path(src).is_file():
        row["note"] = "missing source"
        return row
    try:
        out = prepare_candidate(unit, src, compiler, flags, item.get("post", ""))
    except Exception as exc:  # noqa: BLE001
        row["note"] = f"prepare failed: {exc}"[:400]
        return row
    if not out.get("built"):
        row["note"] = ((out.get("error") or "")[-300:]).replace("\n", " ")
        return row
    row["built"] = 1
    obj = Path(out["obj"])
    score = out.get("score") or {}
    row["pct"] = score.get("pct") or 0.0
    secdiff = compare(module, stem, obj, retail)
    got, want = _defined_text(obj), _defined_text(retail)
    row["sym_ok"] = int(not (want and got != want))
    row["reloc_equal"] = int(bool(score.get("reloc_equal")))
    row["size_match"] = int(compare.__globals__ and 0)
    try:
        d = D.diff(obj, retail, 3)
        row["words_off"] = d["difference_count"]
        row["size_match"] = int(d["size_match"])
        row["diff"] = json.dumps(d["first_differences"][:3])
        row["reloc_deltas"] = ""
    except Exception:  # noqa: BLE001
        pass
    if secdiff:
        row["note"] = "; ".join(secdiff)[:400]
    row["clean"] = int(not secdiff and row["sym_ok"])
    return row


def flush(db: str, rows: list[dict]) -> None:
    con = sqlite3.connect(db)
    con.executescript(SCHEMA)
    for r in rows:
        con.execute("insert into measure values(?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (r["ts"], r["unit"], r["src"], r["compiler"], r["flags"], r["built"],
                     r["pct"], r["words_off"], r["size_match"], r["reloc_equal"],
                     r["sym_ok"], r["clean"], r["diff"], r["note"]))
        if r["built"]:
            cur = con.execute("select pct,words_off,clean from best where unit=?",
                              (r["unit"],)).fetchone()
            if cur is None or (r["clean"], r["pct"]) > (cur[2], cur[0]):
                con.execute("insert or replace into best values(?,?,?,?,?,?,?,?,?)",
                            (r["unit"], r["pct"], r["words_off"], r["clean"], r["src"],
                             r["compiler"], r["flags"], r["diff"], r["ts"]))
    con.commit()
    con.close()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--spec", required=True)
    ap.add_argument("--db", default="/var/tmp/w_slice15/measure.db")
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    items = json.loads(Path(a.spec).read_text())
    rows: list[dict] = []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for r in ex.map(one, items):
            rows.append(r)
    rows.sort(key=lambda r: (-r["clean"], -r["pct"]))
    for r in rows:
        print(f"{'CLEAN' if r['clean'] else '     '} {r['pct']:7.2f} wo={r['words_off']:4d} "
              f"sm={r['size_match']} rel={r['reloc_equal']} sym={r['sym_ok']} {r['unit']:34s}"
              f" {r['note'][:60]}")
    flush(a.db, rows)
    print(f"{sum(r['clean'] for r in rows)} clean of {len(rows)}")
    return 0 if any(r["clean"] for r in rows) else 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
