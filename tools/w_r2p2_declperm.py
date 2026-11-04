#!/usr/bin/env python3
"""w_r2p2_declperm: close register-home near-misses by permuting the leading declarations.

Metrowerks hands callee-saved homes out in declaration order, so a body whose
instruction stream is already identical but whose values sit in r29/r30 the wrong
way round is one permutation away from exact. `tools/decl_permute.py` does this
search but builds with `match.build`, which drops the module memory model
(`-sdata 0 -sdata2 0` for every REL unit) and therefore cannot reproduce those
units at all; this lane measures through `w_r2p2_try.fast_score`, which uses the
install's `build_like_install` and the unit's own recipe.

    python3 tools/w_r2p2_declperm.py --min-pct 80 --jobs 4
    python3 tools/w_r2p2_declperm.py --units main:fn_801A3164
"""
from __future__ import annotations

import argparse
import itertools
import re
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import w_r2p2_lane as L  # noqa: E402
import w_r2p2_try as T  # noqa: E402

OUT = Path("/var/tmp/w_r2p2/declperm")
DECL = re.compile(
    r"^(?P<i>\s{4})(?P<b>(?:const\s+|static\s+|volatile\s+)*"
    r"(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|int|unsigned|float|double|char|"
    r"u32|M2C_UNK|[A-Z]\w*(?:\s*\*)*)\s*\**\s*\w+(?:\s*\[[^\]]*\])?\s*"
    r"(?:=[^;]*)?;)\s*$")


def decl_block(text: str) -> tuple[list[str], int, int] | None:
    lines = text.splitlines()
    start = next((i for i, l in enumerate(lines)
                  if re.match(r"^[\w\s\*:]+\**\w+\s*\([^;]*\)\s*\{\s*$", l)), None)
    if start is None:
        return None
    i = start + 1
    best = None
    while i < len(lines):
        if DECL.match(lines[i]):
            j = i
            while j < len(lines) and DECL.match(lines[j]):
                j += 1
            if best is None or (j - i) > (best[1] - best[0]):
                best = (i, j)
            i = j
        else:
            i += 1
    return (lines, best[0], best[1]) if best else None


def variants(text: str, cap: int) -> list[str]:
    found = decl_block(text)
    if not found:
        return []
    lines, a, b = found
    decls = lines[a:b]
    n = len(decls)
    if n < 2 or n > 6:
        return []
    head, tail = lines[:a], lines[b:]
    out = []
    for perm in itertools.islice(itertools.permutations(range(n)), cap):
        body = [decls[k] for k in perm]
        out.append("\n".join(head + body + tail) + "\n")
    return out


def close_unit(unit: str, jobs: int) -> dict:
    conn = sqlite3.connect(L.DB, timeout=300)
    conn.execute("PRAGMA busy_timeout=300000")
    row = conn.execute(
        "SELECT src,compiler,flags,pct FROM w_r2p2_score WHERE unit=? AND exact=0"
        " ORDER BY pct DESC LIMIT 1", (unit,)).fetchone()
    if not row:
        return {"unit": unit, "pct": 0.0, "exact": 0}
    src, comp, flags, pct = row
    flags = flags.split() if flags else []
    try:
        text = Path(src).read_text()
    except OSError:
        return {"unit": unit, "pct": pct, "exact": 0}
    cands = variants(text, 720)
    if not cands:
        return {"unit": unit, "pct": pct, "exact": 0, "why": "no-decl-block"}
    d = OUT / unit.replace(":", "__")
    d.mkdir(parents=True, exist_ok=True)
    paths = []
    for k, body in enumerate(cands):
        p = d / f"v{k:04d}.c"
        p.write_text(body)
        paths.append(p)

    def run(p: Path) -> dict:
        r = T.fast_score(unit, p, comp, flags)
        return {"path": str(p), "pct": r.get("pct") or 0.0, "exact": 0}

    with ThreadPoolExecutor(jobs) as ex:
        results = list(ex.map(run, paths))
    results.sort(key=lambda r: -r["pct"])
    for r in results[:1]:
        if r["pct"] >= 100.0:
            full = L.measure_full(unit, r["path"], comp, flags)
            r["exact"] = 1 if (full and full.get("exact")) else 0
    best = results[0]
    if best["exact"]:
        with L._LOCK:
            conn.execute(
                "INSERT OR REPLACE INTO w_r2p2_score"
                " (unit,src,sha,compiler,flags,pct,exact,sections,ts)"
                " VALUES (?,?,?,?,?,?,?,?,?)",
                (unit, best["path"], "declperm", comp, " ".join(flags), 100.0, 1,
                 "all", time.time()))
            conn.execute("UPDATE w_r2p2_unit SET status='exact',src=?,compiler=?,"
                         "flags=?,pct=100,ts=? WHERE unit=?",
                         (best["path"], comp, " ".join(flags), time.time(), unit))
            conn.commit()
    return {"unit": unit, "pct": best["pct"], "exact": best["exact"],
            "src": best["path"], "compiler": comp, "flags": flags}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=80.0)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--units", nargs="*", default=[])
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)
    OUT.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(L.DB, timeout=300)
    conn.execute("PRAGMA busy_timeout=300000")
    if args.units:
        units = [u if ":" in u else f"main:{u}" for u in args.units]
    else:
        units = [r[0] for r in conn.execute(
            "SELECT unit FROM w_r2p2_unit WHERE status NOT IN ('exact','skip','installed')"
            " AND pct>=? ORDER BY bytes ASC", (args.min_pct,)).fetchall()]
    if args.limit:
        units = units[: args.limit]
    print(f"declperm: {len(units)} units", flush=True)
    hits = 0
    for u in units:
        try:
            r = close_unit(u, args.jobs)
        except Exception as e:  # keep the lane alive on one bad body
            print(f"  {u}: {e}")
            continue
        if r.get("exact"):
            hits += 1
            print(f"  EXACT {u} [{r['compiler']} {' '.join(r['flags'])}]"
                  f" {Path(r['src']).name}", flush=True)
        elif (r.get("pct") or 0) < 100:
            print(f"  {u} {r.get('pct', 0):.2f}%", flush=True)
    print(f"\n{hits} exact of {len(units)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
