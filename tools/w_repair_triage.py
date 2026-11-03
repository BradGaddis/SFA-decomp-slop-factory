#!/usr/bin/env python3
"""w_repair: measure every reverted unit through the install preflight.

The 150 reverted units are not codegen misses: they passed .text, and were dropped
because their object's allocatable sections differed from retail, or because the
object referenced a symbol nothing defines. This tool compiles each backed-up
source exactly the way prepare_candidate does, then compares the full section map
(NOBITS sizes included - the same rule install_units.verify enforces) and the
undefined-reference closure.

    python3 tools/w_repair_triage.py [--jobs 4] [--limit N] [--unit NAME] [--remake]

Results live in /var/tmp/w_repair/repair.db, never in a text ledger.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WORK = Path("/var/tmp/w_repair")
DB = WORK / "repair.db"
QUEUE = ROOT / "build" / "scratch" / "queue" / "reverted_units.json"
BACKUPS = [Path("/tmp/opencode/reverted_sources"),
           Path("/tmp/opencode/reverted_sources2"),
           Path("/tmp/opencode/reverted_sources3")]

SCHEMA = """
create table if not exists triage (
  unit text primary key,
  module text not null,
  stem text not null,
  source text,
  pct real,
  reloc_equal int,
  sections_ok int,
  status text,
  detail text,
  ts real
);
"""


def connect() -> sqlite3.Connection:
    WORK.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute(SCHEMA)
    return conn


def resolve_module(stem: str) -> str | None:
    conn = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    rows = conn.execute("select module from unit where name=?", (stem,)).fetchall()
    conn.close()
    if not rows:
        return None
    # main preferred: a stem is not expected to exist twice
    mods = [r[0] for r in rows]
    return "main" if "main" in mods else mods[0]


def backup_index() -> dict[str, Path]:
    out: dict[str, Path] = {}
    for base in BACKUPS:
        if not base.is_dir():
            continue
        for p in base.iterdir():
            if p.is_file():
                out.setdefault(p.stem, p)
    return out


def compare_sections(cand: Path, retail: Path) -> list[str]:
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    rs = M.section_map(retail)
    cs = M.section_map(cand)
    hard = []
    for name in sorted(rs):
        if name not in cs:
            hard.append(f"{name} missing (retail {rs[name][1]} B)")
        elif cs[name][1] != rs[name][1]:
            hard.append(f"{name} {cs[name][1]} B vs retail {rs[name][1]} B")
        elif cs[name][2] != rs[name][2]:
            hard.append(f"{name} contents differ")
    for name in sorted(set(cs) - set(rs)):
        if cs[name][1]:
            hard.append(f"{name} not in retail ({cs[name][1]} B)")
    return hard


def sym_diff(cand: Path, retail: Path) -> list[str]:
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    c = M.symbol_table(cand)
    r = M.symbol_table(retail)
    cdef = {s[0] for s in c if s[1] in ("GLOBAL", "WEAK", "LOCAL")}
    rdef = {s[0] for s in r if s[1] in ("GLOBAL", "WEAK", "LOCAL")}
    cund = {s[0] for s in c if s[1] == "UND"}
    rund = {s[0] for s in r if s[1] == "UND"}
    return sorted(cund - rund)[:12]


def measure_one(item: dict) -> dict:
    unit = item["unit"]
    module = item["module"]
    stem = item["stem"]
    source = item.get("source")
    rec = {"unit": unit, "module": module, "stem": stem, "source": source,
           "pct": None, "reloc_equal": None, "sections_ok": None,
           "status": "nosource", "detail": ""}
    if not source:
        return rec
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    try:
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        import match as M  # noqa: PLC0415
        out = prepare_candidate(unit, source, item.get("compiler"), item.get("flags"),
                                item.get("post") or "")
    except Exception as exc:  # noqa: BLE001
        rec.update(status="error", detail=f"{type(exc).__name__}: {exc}"[:900])
        return rec
    if not out.get("built"):
        rec.update(status="compile-fail", detail=(out.get("error") or "")[-900:])
        return rec
    score = out.get("score") or {}
    rec["pct"] = score.get("pct")
    rec["reloc_equal"] = int(bool(score.get("reloc_equal")))
    retail = Path(out["retail"])
    try:
        hard = compare_sections(Path(out["obj"]), retail)
        und = sym_diff(Path(out["obj"]), retail)
    except Exception as exc:  # noqa: BLE001
        rec.update(status="error", detail=f"compare: {exc}"[:900])
        return rec
    rec["sections_ok"] = int(not hard)
    bits = []
    if hard:
        bits.append("sections: " + "; ".join(hard[:6]))
    if und:
        bits.append("extra-undef: " + ", ".join(und))
    if not score.get("reloc_equal"):
        bits.append("relocs differ")
    rec["detail"] = " | ".join(bits)[:1500]
    if not hard and score.get("reloc_equal") and score.get("pct") == 100.0:
        rec["status"] = "pass"
    elif not hard:
        rec["status"] = "sections-only"
    else:
        rec["status"] = "sections"
    return rec


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--unit", default="")
    ap.add_argument("--remake", action="store_true")
    ap.add_argument("--include", default="", help="only units whose source exists")
    a = ap.parse_args(argv)

    names = json.loads(QUEUE.read_text())
    idx = backup_index()
    todo = []
    for entry in names:
        unit = entry["unit"]
        if a.unit and a.unit != unit:
            continue
        if ":" in unit:
            module, stem = unit.split(":", 1)
        else:
            stem = unit
            module = resolve_module(stem) or "main"
        src = idx.get(stem)
        if a.include and not src:
            continue
        todo.append({"unit": unit, "module": module, "stem": stem,
                     "source": str(src) if src else None})
    if a.limit:
        todo = todo[:a.limit]

    conn = connect()
    if a.remake:
        conn.execute("delete from triage")
        conn.commit()
    done = {r[0] for r in conn.execute("select unit from triage")}
    todo = [t for t in todo if t["unit"] not in done]
    print(f"triaging {len(todo)} units with {a.jobs} workers", flush=True)
    import time
    results = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        futs = {pool.submit(measure_one, t): t for t in todo}
        for i, fut in enumerate(as_completed(futs), 1):
            try:
                rec = fut.result()
            except Exception as exc:  # noqa: BLE001
                t = futs[fut]
                rec = {"unit": t["unit"], "module": t["module"], "stem": t["stem"],
                       "source": t["source"], "status": "error", "detail": str(exc)[:900]}
            results.append(rec)
            conn.execute("insert or replace into triage values (?,?,?,?,?,?,?,?,?,?)",
                         (rec["unit"], rec["module"], rec["stem"], rec.get("source"),
                          rec.get("pct"), rec.get("reloc_equal"), rec.get("sections_ok"),
                          rec["status"], rec.get("detail"), time.time()))
            conn.commit()
            print(f"[{i}/{len(todo)}] {rec['unit']}: {rec['status']} "
                  f"{rec.get('pct')} {rec.get('detail','')[:160]}", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
