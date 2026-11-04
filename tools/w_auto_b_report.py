#!/usr/bin/env python3
"""w_auto_b: turn the sweep results into a per-unit residual class and a manifest.

Reads the `w_auto_b_probe` rows written by w_auto_b_probe.py, keeps each unit's best
recipe, and classifies what is actually left:

  no-source        no candidate exists for the unit at all
  wrong-body       the instruction stream is not structurally the code (shape < 0.75)
  allocation       the stream is the same shape but registers/slots differ (shape >= 0.75)
  section          .text matches in length but a section differs (extab, sdata2, ...)

It writes `w_auto_b_residual` and, if any unit passes all four acceptance facts, a
submit-ready manifest. It never writes to src/ or config/.

    python3 tools/w_auto_b_report.py [--units /tmp/opencode/auto_b.json]
                                     [--manifest /var/tmp/w_auto_b/manifest.json]
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_auto_b_residual(
  ts real, module text, unit text, bytes int, src text,
  best_pct real, shape real, words_off int, retail_words int,
  cand_len int, retail_len int, compiler text, flags text,
  sections_ok int, reloc_ok int, defined_ok int,
  section_diff text, residual_class text, note text,
  primary key (module, unit));
"""


def _ins(conn, vals) -> None:
    cols = ("ts,module,unit,bytes,src,best_pct,shape,words_off,retail_words,cand_len,"
            "retail_len,compiler,flags,sections_ok,reloc_ok,defined_ok,section_diff,"
            "residual_class,note")
    assert len(vals) == 19, len(vals)
    conn.execute(f"insert or replace into w_auto_b_residual({cols})"
                 f" values({','.join('?' * 19)})", vals)


def classify(row: dict) -> tuple[str, str]:
    if not row.get("built") or not row.get("cand_len"):
        return "no-compiling-body", "no candidate that compiles against retail"
    shape = row.get("shape") or 0.0
    if row.get("pct") == 100.0 and row.get("sections_ok") and row.get("reloc_equal") \
            and row.get("defined_ok"):
        return "exact", ""
    if not row.get("defined_ok"):
        return "symbol", "defined text symbols differ from retail"
    if not row.get("sections_ok"):
        textdiff = [d for d in (row.get("section_diff") or []) if ".text" in d]
        if not textdiff:
            return "section", "; ".join(row.get("section_diff") or [])[:200]
    if shape >= 0.75:
        return "allocation", (f"shape {shape:.3f}, {row.get('words_off')} words off, "
                              f"len {row.get('cand_len')}/{row.get('retail_len')}")
    return "wrong-body", f"shape {shape:.3f}, {row.get('words_off')} words off"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="/tmp/opencode/auto_b.json")
    ap.add_argument("--manifest", default="/var/tmp/w_auto_b/manifest.json")
    ap.add_argument("--from-json", default="", help="a w_auto_b_baseline.py baseline.json")
    a = ap.parse_args(argv)
    units = json.loads(Path(a.units).read_text())["units"]
    sweep = json.loads(Path(a.from_json).read_text()) if a.from_json else None
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    conn.execute("create table if not exists w_auto_b_ledger("
                 "ts real, module text, unit text, bytes int, verdict text, note text)")
    conn.execute("delete from w_auto_b_ledger")
    exact, counts, total_exact_bytes = [], {}, 0
    for unit in units:
        module, _, stem = unit.rpartition(":")
        if not stem:
            module, stem = "main", unit
        w = conn.execute("select best_src from wall_atlas_unit where unit=?", (stem,)).fetchone()
        src = (w[0] if w and w[0] else "") or ""
        raw = None
        if sweep is not None:
            ent = sweep.get(stem)
            raw = sorted((ent or {}).get("rows") or [],
                         key=lambda r: -(r.get("pct") or 0)) or None
        if raw:
            b = raw[0]
            rows = [(b.get("compiler"), " ".join(b.get("flags") or []), b.get("pct") or 0.0,
                     b.get("words_off") or 0, b.get("retail_words") or 0,
                     b.get("cand_len") or 0, b.get("retail_len") or 0, b.get("sim") or 0.0,
                     int(bool(b.get("sections_ok"))), int(bool(b.get("reloc_equal"))),
                     int(bool(b.get("defined_ok"))),
                     "; ".join(b.get("section_diff") or [])[:400], str(src or ""),
                     b.get("shape") or 0.0)]
        else:
            rows = conn.execute(
                "select compiler,flags,pct,words_off,retail_words,cand_len,retail_len,sim,"
                "sections_ok,reloc_equal,defined_ok,residual,src,shape from w_auto_b_probe "
                "where unit=? and module=? order by pct desc", (stem, module)).fetchall()
        if not rows and sweep is not None and stem in sweep:
            rows = []          # measured but nothing built
        if not rows:
            _ins(conn, (time.time(), module, stem, 0, "", 0.0, 0.0, 0, 0, 0, 0, "", "",
                        0, 0, 0, "", "no-source", "no candidate"))
            conn.execute("insert into w_auto_b_ledger values(?,?,?,?,?,?)",
                         (time.time(), module, stem, 0, "no-source", "no candidate"))
            counts["no-source"] = counts.get("no-source", 0) + 1
            continue
        # shape is not stored in the table; recompute the class from what is.
        comp, flags, pct, woff, rwords, clen, rlen, sim, sec, rel, dfn, sdiff, src, shp = rows[0]
        row = {"built": True, "pct": pct, "shape": None, "words_off": woff,
               "retail_words": rwords, "cand_len": clen, "retail_len": rlen,
               "sections_ok": bool(sec), "reloc_equal": bool(rel), "defined_ok": bool(dfn),
               "section_diff": [x for x in (sdiff or "").split("; ") if x]}
        row["shape"] = shp or 0.0
        cls, note = classify(row)
        blen = 0
        r = conn.execute("select text_size from unit where name=? and module=?",
                         (stem, module)).fetchone()
        blen = r[0] if r else 0
        _ins(conn, (time.time(), module, stem, blen, src, pct, row["shape"], woff, rwords,
                    clen, rlen, comp, flags, sec, rel, dfn,
                    " | ".join(row["section_diff"])[:300], cls, note))
        conn.execute("insert into w_auto_b_ledger values(?,?,?,?,?,?)",
                     (time.time(), module, stem, blen, cls, note))
        counts[cls] = counts.get(cls, 0) + 1
        if cls == "exact":
            total_exact_bytes += blen
            exact.append({"unit": unit, "src": src, "compiler": comp,
                          "flags": flags.split()})
    Path(a.manifest).write_text(json.dumps(exact, indent=1))
    conn.commit()
    print("residual classes:")
    for k in sorted(counts, key=lambda k: -counts[k]):
        print(f"  {k:14s} {counts[k]}")
    print(f"exact units {len(exact)} ({total_exact_bytes} B) -> {a.manifest}")
    bias = conn.execute("select count(*) from w_auto_b_residual "
                        "where section_diff like '%sdata2%'").fetchone()[0]
    print(f"units needing a data_extern post for a pooled .sdata2 bias double: {bias}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
