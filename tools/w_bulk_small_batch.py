#!/usr/bin/env python3
"""w_bulk_small_batch: measure a directory of authored bodies in one call.

Hand authoring is the bottleneck, so the measurement loop has to cost exactly one command
per batch. A body is named `<unit>.c` with a module prefix written as `__`:

    scratch/work/w_bulk_small/auth/main__fn_801A7468.c
    scratch/work/w_bulk_small/auth/mbg0__fn_19_8580.c

Every body is measured against the unit's registered recipe, then against a small ladder of
recipes that this image actually uses, because the registered entry is a build default, not
evidence about the original compiler. A body that reaches the installer's bar
(`unit_sections.one`) is appended to `manifest.json` with the recipe that produced it.

    python3 tools/w_bulk_small_batch.py [--dir scratch/work/w_bulk_small/auth] [--jobs 6]
"""
from __future__ import annotations

import argparse
import io
import json
import os
import sqlite3
import sys
import time
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_bulk_small"
AUTH = WORK / "auth"
MANIFEST = WORK / "manifest.json"

LADDER = [
    ("GC/2.6", "-O4,p"),
    ("GC/1.3", "-O4,p"),
    ("GC/1.2.5n", "-O4,p"),
    ("GC/1.3.2", "-O4,p"),
    ("GC/1.3", "-O3,p"),
    ("GC/1.3", "-O2,p"),
]


def units_in(d: Path) -> list[tuple[str, Path]]:
    out = []
    for p in sorted(d.glob("*.c")) + sorted(d.glob("*.cp")):
        stem = p.stem
        if "__" not in stem:
            continue
        module, _, unit = stem.partition("__")
        out.append((f"{module}:{unit}", p))
    return out


def measure_one(args: tuple[str, Path]) -> dict:
    unit, path = args
    import w_bulk_small as B
    from unit_sections import one, parse_flags
    import match as M
    import w_small2_registry as R
    try:
        comp0, flags0 = R.home(unit)
    except Exception:  # noqa: BLE001
        comp0, flags0 = "GC/2.6", ["-O4,p"]
    tried = [(comp0, list(flags0))]
    tried += [(c, parse_flags(f)) for c, f in LADDER]
    best = None
    for comp, flags in tried:
        flags = M.with_module_flags(unit.split(":", 1)[0], flags)
        buf = io.StringIO()
        with redirect_stdout(buf):
            try:
                rc = one(unit, str(path), comp, flags, "")
            except Exception as exc:  # noqa: BLE001
                rc = 1
                out = f"{type(exc).__name__}: {exc}"
            else:
                out = buf.getvalue()
        r = B.measure(unit, path, comp, flags)
        r["rc"] = rc
        r["why"] = out.strip()[-500:]
        r["src_key"] = f"auth:{path.stat().st_mtime_ns}"
        B._store([r], r["src_key"], unit.rpartition(":")[0], 0)
        if rc == 0:
            return r
        if best is None or (r.get("text_pct") or 0) > (best.get("text_pct") or 0):
            best = r
    return best


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", default=str(AUTH))
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--submit", action="store_true")
    a = ap.parse_args()
    d = Path(a.dir)
    items = units_in(d)
    if not items:
        print(f"no bodies in {d}")
        return 0
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.makedirs(os.environ["MWCC_TMP"], exist_ok=True)
    from concurrent.futures import ProcessPoolExecutor
    t0 = time.time()
    rows = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        rows = list(pool.map(measure_one, items, chunksize=1))
    winners = []
    for r in rows:
        u = r["unit"]
        tag = "INSTALL" if r.get("rc") == 0 else "no"
        print(f"{tag:<8} {u:<34} {r.get('text_pct') or 0:>6.2f}%  "
              f"{r.get('cand_words')}/{r.get('retail_words')}  {r.get('sig')}  "
              f"{r.get('compiler')} {' '.join(r.get('flags') or [])}")
        if r.get("sig") != "PASS" and r.get("first_diff"):
            print(f"         {r['first_diff'][:140]}")
        if r.get("rc") == 0:
            winners.append({"unit": u, "module": u.rpartition(":")[0],
                            "src": r["src_path"] if r.get("src_path") else None,
                            "compiler": r["compiler"], "flags": list(r["flags"])})
    # resolve the source path from the batch item
    by_unit = {u: str(p) for u, p in items}
    for w in winners:
        w["src"] = by_unit[w["unit"]]
    print(f"\n{len(winners)}/{len(rows)} installable in {time.time() - t0:.0f}s")
    if winners:
        old = []
        if MANIFEST.is_file():
            try:
                old = json.loads(MANIFEST.read_text())
            except ValueError:
                old = []
        keep = {(e["unit"], Path(e["src"]).read_text()) for e in old if Path(e.get("src", "")).is_file()}
        for w in winners:
            key = (w["unit"], Path(w["src"]).read_text())
            if key not in keep:
                old.append(w)
        MANIFEST.write_text(json.dumps(old, indent=1) + "\n")
        print(f"manifest: {len(old)} entr(ies) at {MANIFEST}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
