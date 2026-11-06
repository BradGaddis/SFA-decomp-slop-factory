#!/usr/bin/env python3
"""Measure the pool-blocked mbg units against the generated ladder, and record the result.

`tools/mbg_pool_ladder.py` proves the ladder half.  This tool answers the question the wave
actually has: with the best body that exists *today*, how many of those units reach
`unit_sections` exact, and what is left on the rest?  It is a measurement, not an install: a
row says `exact=0` and carries the sequence residual so the next wave starts from the truth
instead of re-deriving it.

    python3 tools/w_tool4_measure.py                       # every pool-blocked mbg unit
    python3 tools/w_tool4_measure.py --module mbg0
    python3 tools/w_tool4_measure.py --unit mbg0:fn_19_8580 --src x.c

Bodies come from `w_cand_src` (content-addressed, every wave) and from the scratch lane
directories the earlier mbg waves left behind.  Every body is measured twice when the unit
has a pool: once as written, once seeded with the generated ladder - the pair is what shows
the pool half is gone and the body half is not.
"""
from __future__ import annotations

import argparse
import glob
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import mbg_pool_ladder as L  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_tool4"

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_tool4_measure (
    module TEXT NOT NULL,
    unit TEXT NOT NULL,
    bytes INT NOT NULL,
    symbol TEXT NOT NULL DEFAULT '',
    extent INT NOT NULL DEFAULT 0,
    ladder_ok INT NOT NULL DEFAULT 0,
    src TEXT NOT NULL DEFAULT '',
    compiler TEXT NOT NULL DEFAULT '',
    flags TEXT NOT NULL DEFAULT '',
    seeded INT NOT NULL DEFAULT 0,
    pos_pct REAL NOT NULL DEFAULT 0,
    seq_ratio REAL NOT NULL DEFAULT 0,
    residual TEXT NOT NULL DEFAULT '',
    exact INT NOT NULL DEFAULT 0,
    note TEXT NOT NULL DEFAULT '',
    ts REAL NOT NULL,
    PRIMARY KEY (module, unit, src, seeded)
);
"""


def bodies(unit: str) -> list[Path]:
    """Every candidate body on disk or in the content-addressed store for `unit`."""
    module, stem = L.split_unit(unit)
    tail = stem.rsplit("_", 1)[-1]          # `fn_19_8580` -> `8580`, the lane's file name
    out: list[Path] = []
    for pattern in (f"scratch/work/w_small2/pool/{module}__{stem}/*.c",
                    f"scratch/work/w_small2/sweep/{module}__{stem}/*.c",
                    f"scratch/work/w_tool4/bodies/{stem}.c",
                    f"scratch/work/w_tool4/bodies/{tail}.c",
                    f"scratch/work/w_mbg2/*/{module}__{stem}.c",
                    f"scratch/work/w_mbg/*/{module}__{stem}.c"):
        out.extend(Path(p) for p in sorted(glob.glob(str(ROOT / pattern))))
    try:
        import cand_store  # noqa: PLC0415
        for row in cand_store.get(unit):
            path = WORK / "bodies" / "stored" / f"{module}__{stem}.{row['sha1'][:10]}.c"
            path.parent.mkdir(parents=True, exist_ok=True)
            if not path.is_file():
                path.write_text(row["src"])
            out.append(path)
    except Exception:  # noqa: BLE001 - the store is auxiliary; disk bodies still count
        pass
    seen, uniq = set(), []
    for path in out:
        key = str(path.resolve())
        if key in seen:
            continue
        seen.add(key)
        uniq.append(path)
    return uniq


def measure(unit: str, module: str, stem: str, src: Path, info: dict | None,
            ladder_ok: bool, compiler: str, flags: str) -> tuple[list[dict], dict]:
    """Score one body with and without the ladder; return every row plus the best one.

    Both rows are kept: `seeded=0 -> seeded=1` on the same body is what prices the pool, and
    collapsing them to the winner is how a wave loses the evidence that the ladder worked.
    """
    import unit_sections  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    base = {"module": module, "unit": unit, "src": str(src), "compiler": compiler,
            "flags": flags, "seeded": 0, "pos_pct": 0.0, "seq_ratio": 0.0,
            "residual": "", "exact": 0, "note": "", "ts": time.time(),
            "symbol": (info or {}).get("symbol", ""), "extent": (info or {}).get("extent", 0),
            "ladder_ok": int(bool(ladder_ok))}
    candidates = [(0, src)]
    note = ""
    if info and ladder_ok:
        try:
            candidates.append((1, L.seed(unit, str(src), WORK / "seed"
                                         / f"{module}__{stem}__seeded.c")))
        except SystemExit as exc:
            note = str(exc).replace("mbg_pool_ladder: ", "")
    rows = []
    error = ""
    for seeded, path in candidates:
        flags_list = unit_sections.parse_flags(flags) or None
        post = ""
        if seeded:
            module_sub = "" if module == "main" else f"{module}/"
            post = (f"$python tools/pool_sym.py "
                    f"build/GF7E01/{module_sub}src/{stem}.o")
        out = prepare_candidate(unit, str(path), compiler, flags_list, post)
        if not out.get("built"):
            text = [line.strip().lstrip("#").strip()
                    for line in (out.get("error") or "").strip().splitlines()]
            idx = next((i for i in range(len(text) - 1, -1, -1) if text[i].startswith("Error:")),
                       None)
            if idx is None:
                error = text[-1] if text else "did not build"
            else:
                after = text[idx + 1] if idx + 1 < len(text) else ""
                before = text[idx - 1] if idx > 0 else ""
                error = after or before or text[idx]
            continue
        score = out.get("score") or {}
        info_seq = None
        try:
            import insn_seq  # noqa: PLC0415
            info_seq = insn_seq.report(unit, Path(out["obj"]),
                                       M.unit_paths(module, stem)["retail"],
                                       score.get("pct"))
        except Exception:  # noqa: BLE001
            info_seq = None
        rows.append({**base, "seeded": seeded,
                     "pos_pct": float(score.get("pct") or 0.0),
                     "seq_ratio": float((info_seq or {}).get("seq_ratio") or 0.0),
                     "residual": (info_seq or {}).get("residual", ""),
                     "exact": int(bool(score.get("ok"))), "note": note,
                     "ts": time.time()})
    if not rows:
        return [], {**base, "note": note or f"does not compile: {error}"}
    best = max(rows, key=lambda r: (r["exact"], r["pos_pct"]))
    return rows, best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default=None)
    ap.add_argument("--unit", default=None)
    ap.add_argument("--src", default=None)
    ap.add_argument("--compiler", default=L.DEFAULT_COMPILER)
    ap.add_argument("--flags", default="-O4,p -sdata 0 -sdata2 0")
    ap.add_argument("--record", action="store_true", default=True)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)

    conn = sqlite3.connect(DB, timeout=30)
    conn.executescript(SCHEMA)
    if a.unit:
        module, stem = L.split_unit(a.unit)
        found = conn.execute("SELECT bytes FROM queue WHERE module=? AND unit=?",
                             (module, stem)).fetchone()
        rows = [(module, stem, found[0] if found else 0)]
    elif a.module:
        rows = conn.execute("SELECT module, unit, bytes FROM queue WHERE blocker='pool'"
                            " AND module=? ORDER BY bytes DESC", (a.module,)).fetchall()
    else:
        rows = conn.execute("SELECT module, unit, bytes FROM queue WHERE blocker='pool'"
                            " AND module IN ('mbg0','mbg1','mbg2')"
                            " ORDER BY module, bytes DESC").fetchall()

    out = []
    for module, stem, size in rows:
        unit = f"{module}:{stem}"
        info, ladder_ok, why = None, False, ""
        try:
            info = L.plan(unit)
            ladder_ok, why = L.verify(info["module"], info["symbol"], info["extent"])
        except SystemExit as exc:
            why = str(exc).replace("mbg_pool_ladder: ", "")
        sources = [Path(a.src)] if a.src else bodies(unit)
        if not sources:
            row = {"module": module, "unit": unit, "bytes": size, "symbol": "",
                   "extent": 0, "ladder_ok": int(ladder_ok), "src": "",
                   "pos_pct": 0.0, "seq_ratio": 0.0, "residual": "",
                   "exact": 0, "note": "no body on disk or in w_cand_src: " + why,
                   "compiler": "", "flags": "", "seeded": 0, "ts": time.time()}
            out.append(row)
            if a.record:
                conn.execute(
                    "INSERT OR REPLACE INTO w_tool4_measure(module,unit,bytes,symbol,extent,"
                    "ladder_ok,src,compiler,flags,seeded,pos_pct,seq_ratio,residual,exact,"
                    "note,ts) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (module, unit, size, "", 0, int(ladder_ok), "", "", "", 0, 0.0, 0.0,
                     "", 0, row["note"], row["ts"]))
                conn.commit()
            continue
        best = None
        for src in sources:
            rows_i, row = measure(unit, module, stem, src, info, ladder_ok, a.compiler, a.flags)
            row["bytes"] = size
            if a.record:
                for r in rows_i:
                    conn.execute(
                        "INSERT OR REPLACE INTO w_tool4_measure(module,unit,bytes,symbol,"
                        "extent,ladder_ok,src,compiler,flags,seeded,pos_pct,seq_ratio,"
                        "residual,exact,note,ts) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                        (module, unit, size, r.get("symbol", ""), r.get("extent", 0),
                         r.get("ladder_ok", 0), r["src"], r["compiler"], r["flags"],
                         r["seeded"], r["pos_pct"], r["seq_ratio"], r["residual"],
                         r["exact"], r["note"], r["ts"]))
                conn.commit()
            if best is None or (row["exact"], row["pos_pct"]) > (best["exact"], best["pos_pct"]):
                best = row
        if why and not best["note"]:
            best["note"] = why
        out.append(best)
        if a.record and not conn.execute(
                "SELECT 1 FROM w_tool4_measure WHERE module=? AND unit=?",
                (module, unit)).fetchone():
            # A unit with no compiling body is still a fact about the lane; a missing row
            # reads as "not measured" and hides that the body is broken rather than absent.
            conn.execute(
                "INSERT OR REPLACE INTO w_tool4_measure(module,unit,bytes,symbol,extent,"
                "ladder_ok,src,compiler,flags,seeded,pos_pct,seq_ratio,residual,exact,note,ts)"
                " VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                (module, unit, size, best.get("symbol", ""), best.get("extent", 0),
                 best.get("ladder_ok", 0), best["src"], best["compiler"], best["flags"],
                 best["seeded"], best["pos_pct"], best["seq_ratio"], best["residual"],
                 best["exact"], best["note"], best["ts"]))
            conn.commit()
    conn.close()
    if a.json:
        print(json.dumps(out, indent=1))
    else:
        for r in out:
            state = ("EXACT" if r["exact"] else
                     (f"{r['pos_pct']:6.2f}% seq {r['seq_ratio']:6.2f}%"))
            print(f"  {r['unit']:<20} {r['bytes']:>5} B ladder={'yes' if r['ladder_ok'] else ' NO'}"
                  f"  {state}  {Path(r['src']).name if r['src'] else '-'}")
            if r.get("residual"):
                print(f"      {r['residual'][:150]}")
            elif r.get("note"):
                print(f"      {r['note'][:150]}")
        exact = sum(r["exact"] for r in out)
        ladder = sum(r["ladder_ok"] for r in out)
        print(f"\nmeasure: {exact} of {len(out)} exact; {ladder} have a retail-exact ladder")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
