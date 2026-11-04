#!/usr/bin/env python3
"""Score a batch of (unit, source, compiler, flags) candidates in parallel.

The generic bench behind the wave: a JSON list on argv (or stdin) of
`{"unit": "main:fn_X", "src": "/path.c", "compiler": "GC/1.3", "flags": ["-O4,p"]}`,
scored through `handlers.lanes.prepare_candidate` and written to the private probe table.

    python3 tools/w_near90_bench.py batch.json --jobs 3
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
sys.path.insert(0, str(ROOT / "tools"))
DB = Path("/var/tmp/w_near90/work/w_near90.db")
SCHEMA = """
create table if not exists probe (
  module text, unit text, src text, compiler text, flags text,
  built int, pct real, reloc_equal int, extra_sections text,
  section_diff text, text_len int, retail_len int, err text, ts real,
  primary key (module, unit, compiler, flags, src)
);
"""


def _conn(path):
    """One connection policy for the wave: WAL so a sweep and a ladder can write at once,
    and a long busy timeout so a checkpoint never turns into a crash."""
    c = sqlite3.connect(path, timeout=120)
    c.execute("pragma busy_timeout=120000")
    try:
        c.execute("pragma journal_mode=wal")
    except sqlite3.OperationalError:
        pass
    return c


def _sections(module: str, stem: str, obj: Path, retail: Path) -> str:
    import match as M
    a, b = M.section_bytes(obj), M.section_bytes(retail)
    return ",".join(f"{k}:{len(a.get(k) or b'')}/{len(b.get(k) or b'')}"
                    for k in sorted(set(a) | set(b)) if a.get(k) != b.get(k))


def one(e: dict) -> dict:
    import time
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unit = e["unit"]
    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", unit
    flags = e.get("flags") or ["-O4,p"]
    rec = {"module": module, "unit": name, "src": e["src"],
           "compiler": e.get("compiler") or "GC/1.3", "flags": " ".join(flags),
           "built": 0, "pct": None, "reloc_equal": None, "extra_sections": "",
           "section_diff": "", "text_len": 0, "retail_len": 0, "err": "", "ts": time.time()}
    try:
        out = prepare_candidate(f"{module}:{name}", e["src"], rec["compiler"], flags)
    except Exception as exc:  # noqa: BLE001
        rec["err"] = f"{type(exc).__name__}: {exc}"[-400:]
        return rec
    if not out.get("built"):
        rec["err"] = (out.get("error") or "no compile")[-400:]
        return rec
    rec["built"] = 1
    sc = out.get("score") or {}
    rec["pct"] = sc.get("pct")
    rec["reloc_equal"] = 1 if sc.get("reloc_equal") else 0
    rec["extra_sections"] = json.dumps(sc.get("extra_sections"))
    rec["text_len"] = sc.get("cand_text") or 0
    rec["retail_len"] = sc.get("retail_text") or 0
    keep = Path("/var/tmp/w_near90/work/obj")
    keep.mkdir(parents=True, exist_ok=True)
    tag = "-".join(flags).replace("/", "_").replace(",", "_")
    try:
        (keep / f"{module}__{name}__{rec['compiler'].replace('/', '_')}__{tag}.o"
         ).write_bytes(Path(out["obj"]).read_bytes())
        rec["section_diff"] = _sections(module, name, Path(out["obj"]), Path(out["retail"]))
    except Exception as exc:  # noqa: BLE001
        rec["section_diff"] = f"ERR:{exc}"[-200:]
    return rec


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("batch", nargs="?", default="-")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--quiet", action="store_true")
    ap.add_argument("--skip-known", action="store_true")
    a = ap.parse_args(argv)
    raw = sys.stdin.read() if a.batch == "-" else Path(a.batch).read_text()
    entries = json.loads(raw)
    if isinstance(entries, dict):
        entries = entries.get("entries", [])
    c = _conn(DB)
    c.executescript(SCHEMA)
    if a.skip_known:
        known = {(r[0], r[1], r[2], r[3], r[4]) for r in c.execute(
            "select module, unit, compiler, flags, src from probe where built=1")}
        kept = []
        for e in entries:
            module, _, name = e["unit"].partition(":")
            if not name:
                module, name = "main", e["unit"]
            key = (module, name, e.get("compiler") or "GC/1.3",
                   " ".join(e.get("flags") or ["-O4,p"]), e["src"])
            if key in known:
                continue
            kept.append(e)
        print(f"skip-known: {len(entries) - len(kept)} already measured", flush=True)
        entries = kept
    best: dict[str, tuple] = {}
    with ProcessPoolExecutor(max_workers=a.jobs) as ex:
        for rec in ex.map(one, entries, chunksize=1):
            c.execute("insert or replace into probe values (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                      (rec["module"], rec["unit"], rec["src"], rec["compiler"],
                       rec["flags"], rec["built"], rec["pct"], rec["reloc_equal"],
                       rec["extra_sections"], rec["section_diff"], rec["text_len"],
                       rec["retail_len"], rec["err"], rec["ts"]))
            c.commit()
            key = f"{rec['module']}:{rec['unit']}"
            if rec["pct"] is not None and (key not in best or rec["pct"] > best[key][1]):
                best[key] = (rec["src"], rec["pct"], rec["compiler"], rec["flags"],
                             rec["section_diff"])
            if not a.quiet:
                shown = "-" if rec["pct"] is None else f"{rec['pct']:.2f}"
                print(f"{key:32s} {shown:>7}"
                      f"  {rec['compiler']:10s} {rec['flags']:24s} {rec['section_diff']}"
                      f" {rec['err'][:80]}", flush=True)
    if a.quiet:
        for k, v in sorted(best.items(), key=lambda x: -(x[1][1] or 0)):
            print(f"{k:32s} {round(v[1], 2):>7}  {v[2]} {v[3]} {v[4]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
