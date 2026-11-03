#!/usr/bin/env python3
"""w_switch_report: lift every unit of a slice, score it, and name the first
structural difference and its class.

The dispatcher slice is 12 units / ~150 KB of retail .text. Before a body can
close, the wave has to know what the *first* real divergence is, not the word
pct: one inserted instruction makes every later word differ. This tool walks
the slice, keeps the best (text pct) candidate per unit, and reports

    pct, size/retail, words_off, first differing word (offset, retail, candidate),
    and the first aligned edit (insert / delete / replace) with its class.

    python3 tools/w_switch_report.py --units main:fn_801BE2FC m2:fn_6_6918 ...
    python3 tools/w_switch_report.py --slice          # the wave's 12 units
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

OUT = Path("/var/tmp/w_switch")
DB = OUT / "w_switch.db"

SLICE = [
    "main:fn_801BE2FC", "main:fn_801C2794", "main:fn_801C69C4",
    "main:auto_fn_8005AE7C_text", "main:auto_fn_800B8C50_text",
    "main:fn_800ACF04", "main:tu_c13", "main:tu_c15",
    "m2:fn_6_6918", "m2:fn_6_153D8", "m8:fn_11_13240", "m9:fn_12_26A14",
]

FLAGS = {
    "main": ["-O4,p"],
}
REL = ["-O4,p", "-sdata", "0", "-sdata2", "0"]


def db() -> sqlite3.Connection:
    OUT.mkdir(parents=True, exist_ok=True)
    c = sqlite3.connect(DB)
    c.execute("""create table if not exists report(
        ts text default current_timestamp, unit text, compiler text, flags text,
        pct real, size int, retail int, words_off int, first_off int,
        retail_insn text, cand_insn text, klass text, note text)""")
    c.commit()
    return c


def candidate(module: str, stem: str) -> Path | None:
    """Best existing candidate, else a fresh lift."""
    dst = OUT / "lift" / f"{module}__{stem}.c"
    if not dst.is_file():
        try:
            M.lift(module, stem, dst)
        except (Exception, SystemExit):
            return None
    fixed = dst.with_suffix(".fixed.c")
    if fixed.is_file():
        return fixed
    flags = FLAGS.get(module, REL)
    try:
        import lift_scaffold as LS  # noqa: PLC0415

        work = OUT / "repair" / f"{module}__{stem}.c"
        work.parent.mkdir(parents=True, exist_ok=True)
        work.write_text(dst.read_text())
        ok, text, _counters, _log = LS.repair(dst.read_text(), work, "GC/1.3",
                                              flags, max_rounds=32)
        if ok:
            fixed.write_text(text)
            return fixed
    except Exception:
        pass
    try:
        fixed.write_text(M.autofix_compile(dst.read_text(),
                                           work=dst.with_suffix(".af")))
    except Exception:
        return None
    return fixed


def classify(retail: str, cand: str) -> str:
    r = retail.replace(",", " ").split()
    c = cand.replace(",", " ").split()
    if not r or not c:
        return "shape"
    if r[0] != c[0]:
        if r[0] in ("lfs", "stfs", "fadds", "fsubs", "fmuls", "fcmpo", "fdivs",
                    "fneg", "frsp") or c[0] in ("lfs", "stfs", "fadds", "fsubs",
                                                "fmuls", "fcmpo", "fdivs", "fneg"):
            return "fpr-home/float"
        return f"opcode {r[0]} vs {c[0]}"
    if r[1].rstrip(",") != c[1].rstrip(","):
        return "allocator-home"
    return "operand"


def first_edit(cand: Path, retail: Path) -> tuple[str, str]:
    s = D.align(cand, retail, 1)
    for line in s.splitlines():
        if line.startswith("@@"):
            return line, "aligned-edit"
    return "", ""


def one(job):
    unit = job
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    src = candidate(module, stem)
    if src is None:
        return {"unit": unit, "klass": "L", "note": "m2c lift failed"}
    retail = M.unit_paths(module, stem)["retail"]
    flags = FLAGS.get(module, REL)
    best = None
    for comp in ("GC/1.3", "GC/2.6"):
        obj = OUT / "obj" / f"{module}__{stem}_{comp.replace('/', '_')}.o"
        ok, _ = M.build(src, obj, comp, flags)
        if not ok:
            continue
        d = D.diff(obj, retail, 4)
        if best is None or d["text_pct"] > best[0]["text_pct"]:
            best = (d, comp, obj)
    if best is None:
        return {"unit": unit, "klass": "C", "note": "does not compile"}
    d, comp, obj = best
    fd = d["first_differences"][0] if d["first_differences"] else {}
    hunk, _ = first_edit(obj, retail)
    return {
        "unit": unit, "compiler": comp, "flags": " ".join(flags),
        "pct": d["text_pct"], "size": d["candidate_bytes"],
        "retail": d["retail_bytes"], "words_off": d["difference_count"],
        "first_off": int(fd.get("offset", "0x0"), 16) if fd else -1,
        "retail_insn": fd.get("retail", ""), "cand_insn": fd.get("candidate", ""),
        "klass": classify(fd.get("retail", ""), fd.get("candidate", "")),
        "note": hunk, "reloc_ok": int(d["relocations_equal"]),
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*")
    ap.add_argument("--slice", action="store_true")
    args = ap.parse_args(argv)
    units = SLICE if args.slice or not args.units else args.units
    conn = db()
    rows = [one(u) for u in units]
    for r in rows:
        conn.execute("""insert into report(unit,compiler,flags,pct,size,retail,
                        words_off,first_off,retail_insn,cand_insn,klass,note)
                        values(?,?,?,?,?,?,?,?,?,?,?,?)""",
                     (r.get("unit"), r.get("compiler"), r.get("flags"),
                      r.get("pct") or 0.0, r.get("size"), r.get("retail"),
                      r.get("words_off"), r.get("first_off"),
                      r.get("retail_insn"), r.get("cand_insn"), r.get("klass"),
                      r.get("note")))
    conn.commit()
    print(f"{'unit':32s} {'pct':>6s} {'size':>12s} {'off':>7s} "
          f"{'class':18s} first difference")
    for r in rows:
        if "pct" not in r:
            print(f"{r['unit']:32s} {'--':>6s} {'':>12s} {'':>7s} {r['klass']:18s} {r.get('note','')}")
            continue
        print(f"{r['unit']:32s} {r['pct']:6.2f} {r['size']:6d}/{r['retail']:<5d} "
              f"{r['first_off']:7X} {r['klass']:18s} "
              f"R {r['retail_insn']} | C {r['cand_insn']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
