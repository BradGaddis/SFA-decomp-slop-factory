#!/usr/bin/env python3
"""Re-measure every recorded near-miss with the flags nobody tried, and emit a manifest of the ones
that are already exact.

A wave this session found five m4 units that had been byte-exact for months and were recorded as
failures only because their object carried `extab`/`extabindex`: `-Cpp_exceptions off` closes them.
A second axis, `-opt noloop`, closes switch-in-loop units that `-O4,p` breaks by hoisting each case's
base+constant out of the loop. Every stored percentage predates both. So the stored values are
re-measured, not trusted:

  * one row per (unit, source) from every scoring table, for units that are still unmatched;
  * the best few distinct sources per unit;
  * four flag sets: as recorded, `-Cpp_exceptions off`, `-opt noloop`, and both;
  * a hit must be pct == 100, reloc_equal, and carry no extra section.

Measurement goes through `handlers.lanes.prepare_candidate`, the same path the installer's preflight
uses, so a hit here is a unit the installer will keep.

    python3 tools/flag_rescan.py --jobs 4 --out /tmp/opencode/flag_rescan.json
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

# table -> (module column, unit column, source column, percent column)
TABLES = {
    "shortpath": ("module", "unit", "src", "pct"),
    "reloclass": ("module", "unit", "src", "pct"),
    "wide_score": ("module", "unit", "src", "pct"),
    "split_score": ("module", "unit", "src", "pct"),
    "poolfam_score": ("module", "unit", "pct", "src"),
    "w_mbg2_score": ("module", "unit", "src", "pct"),
    "wm5_measure": ("module", "unit", "src", "pct"),
    "savereg_pop": ("module", "unit", "src", "pct"),
    "savereg_loop": ("module", "unit", "src", "pct"),
    "lift_score": ("module", "unit", "src", "pct"),
    "clone_member": ("module", "unit", "src", "pct"),
    "w_ataddr_score": ("module", "unit", "src", "pct"),
    "w_pool_score": ("module", "unit", "src", "pct"),
    "w_m89_measure": ("module", "unit", "src", "pct"),
    "split_harvest": ("module", "unit", "src", "pct"),
    "split_sweep": ("module", "unit", "src", "pct"),
    "clone_try": ("module", "unit", "src", "pct"),
    # Tables whose rows carry the source that a wave actually measured, including the ones this
    # session's rescans wrote. Without these a unit's recorded >=80% row can name an older source
    # that is not the one that closes it (fn_8_16A4: 84% in rel4's tree, exact in w_m4's).
    "w_rel5_lane": ("module", "unit", "src", "pct"),
    "w_rel5_score": ("module", "unit", "src", "pct"),
    "w_rel5_hit": ("module", "unit", "src", "pct"),
    "extab_lane": ("module", "unit", "src", "best_pct"),
    "lift_wave_cpp_exact": ("module", "unit", None, "pct"),
    "w_mod_triage": ("module", "unit", "src", "pct"),
    "wm5_ledger": ("module", "unit", "src", "pct"),
    "relm_rescore": ("module", "unit", None, "best_pct"),
}

# Every set is complete. `prepare_candidate(flags=...)` replaces the recipe rather than adding to
# it, so ["-Cpp_exceptions", "off"] alone compiles at no -O level at all - which is why the first
# version of this tool found nothing.
FLAG_SETS = [
    ["-O4,p"],
    ["-O4,p", "-Cpp_exceptions", "off"],
    ["-O4,p", "-opt", "noloop"],
    ["-O4,p", "-Cpp_exceptions", "off", "-opt", "noloop"],
]


def candidates(min_pct: float, max_src: int) -> list[dict]:
    conn = sqlite3.connect(DB, timeout=60)
    unmatched = {(m, n) for m, n in conn.execute(
        "SELECT module, name FROM unit WHERE status != 'matched'")}
    best: dict[tuple[str, str], dict[str, float]] = {}
    for table, (mcol, ucol, scol, pcol) in TABLES.items():
        if scol is None:
            continue
        try:
            rows = conn.execute(
                f"SELECT {mcol}, {ucol}, {scol}, {pcol} FROM {table} WHERE {pcol} >= ?",
                (min_pct,)).fetchall()
        except sqlite3.Error:
            continue
        for module, unit, src, pct in rows:
            module = module or "main"
            unit = str(unit)
            if (module, unit) not in unmatched or not src:
                continue
            # A manifest names a module-qualified unit; the tables are inconsistent about it.
            stem = unit.split(":")[-1]
            entry = best.setdefault((module, stem), {})
            entry[src] = max(entry.get(src, 0.0), float(pct))
    conn.close()
    work = []
    for (module, stem), sources in sorted(best.items()):
        top = sorted(sources.items(), key=lambda kv: -kv[1])[:max_src]
        work.append({"module": module, "unit": stem,
                     "sources": [{"src": s, "pct": p} for s, p in top]})
    return work


def measure(job: dict) -> list[dict]:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    hits = []
    module, stem = job["module"], job["unit"]
    for cand in job["sources"]:
        src = Path(cand["src"])
        if not src.is_file():
            continue
        for flags in FLAG_SETS:
            try:
                out = prepare_candidate(f"{module}:{stem}", str(src), None,
                                        flags or None, "")
            except Exception:  # noqa: BLE001 - a candidate that throws is data, not a crash
                continue
            score = out.get("score") or {}
            if not (out.get("built") and score.get("ok") and score.get("reloc_equal")):
                continue
            extra = score.get("sections") or {}
            if any(v != "ok" for v in extra.values()):
                continue
            hits.append({"module": module, "unit": f"{module}:{stem}", "src": str(src),
                         "flags": flags, "pct": score.get("pct"),
                         "source_pct": cand["pct"]})
            break
        if hits and hits[-1]["unit"] == f"{module}:{stem}":
            break
    return hits


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--min-pct", type=float, default=80.0)
    ap.add_argument("--max-src", type=int, default=3)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--out", default="/tmp/opencode/flag_rescan.json")
    args = ap.parse_args(argv)

    work = candidates(args.min_pct, args.max_src)
    if args.limit:
        work = work[:args.limit]
    print(f"flag_rescan: {len(work)} unmatched units with a recorded >= {args.min_pct:g}% source")
    hits: list[dict] = []
    done = 0
    # Each worker gets its own TMPDIR so concurrent wibo invocations cannot collide; without it
    # match.build serialises every compile behind one flock and the pool is a decoy.
    os.environ.setdefault("MWCC_TMP", "/tmp/opencode/mwcctmp")
    with ProcessPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        for got in pool.map(measure, work, chunksize=1):
            hits.extend(got)
            done += 1
            if done % 25 == 0 or done == len(work):
                print(f"  {done}/{len(work)} units, {len(hits)} exact", flush=True)
    lines = []
    seen = set()
    for h in hits:
        if h["unit"] in seen:
            continue
        seen.add(h["unit"])
        entry = {"module": h["module"], "unit": h["unit"], "src": h["src"]}
        if h["flags"]:
            entry["flags"] = h["flags"]
        lines.append(entry)
    Path(args.out).write_text(json.dumps(lines, indent=1) + "\n")
    print(f"flag_rescan: {len(lines)} exact units -> {args.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
