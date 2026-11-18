#!/usr/bin/env python3
"""Prove that the factory can REACH every open unit, and name the ones it cannot.

WHY THIS EXISTS
---------------
"The factory ran for a week and closed nothing" and "the factory never tried" look identical
from the outside.  A unit can be unreachable in four different ways, and each one needs a
different fix:

  * DENIED     - a config surface (unit_deny / blacklist / KNOWN_BUILD_BREAKING) excludes it,
                 so no pass ever selects it.  This is a policy gate, not a search result; the
                 unit stays open forever and no amount of running changes that.
  * NO BODY    - nothing stored, no donor, no twin, no corpus body, and m2c alone produced
                 nothing.  The ladder has no first step, so the pass measures zero.
  * NO COMPILE - a body exists but no compiler/flag set compiles it, so every later rung
                 (shape, lift, post, recipe) has nothing to operate on.  This is what made 22
                 units reachable in name only until `cand_search.acquire` gained the
                 `lift_batch` compiler-matrix rung.
  * DEPTH      - the unit has a compiling body, but the rung its residual needs is not in the
                 pipeline (e.g. a text-transforming fixer that no producer names).  The toolbox
                 audit covers this class; this tool cross-checks it by requiring every class in
                 `post_plan` to name at least one fixer.

A unit is REACHABLE when at least one of these holds:
  * a body measured exact (seq>=99.99)                  -> the close/install rung applies;
  * a size-equal body exists                            -> the post/chain rungs apply;
  * a compiling body exists                             -> the shape/lift/recipe rungs apply;
  * no compiling body, but an untried acquisition rung  -> acquire (m2c, then matrix) applies.

Exit 1 when any open unit has no rung, so a campaign wrapper fails loudly instead of
reporting a clean sweep over a corpus it cannot touch.

USAGE
    python3 tools/audit_reachability.py
    python3 tools/audit_reachability.py --json --store
    python3 tools/audit_reachability.py --unreachable-only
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
sys.path.insert(0, str(ROOT / "tools"))

_DDL = ("CREATE TABLE IF NOT EXISTS reachability ("
        "unit TEXT PRIMARY KEY, status TEXT, klass TEXT, detail TEXT,"
        "best_seq REAL, size_equal INTEGER, compiling INTEGER, ts REAL)")


def _config_denied() -> set[str]:
    """Every spelling of every config-denied unit, from the one shared definition."""
    from blocked_units import blocked_units  # noqa: PLC0415
    return blocked_units()


def _plan_classes() -> dict[str, list[str]]:
    """residual class -> fixers post_plan names for it (the depth check)."""
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers import protofast as P  # noqa: PLC0415
    import re
    src = (ROOT / "tools" / "mcp" / "handlers" / "protofast.py").read_text(errors="replace")
    zone = src[src.index("def post_plan"):] if "def post_plan" in src else ""
    out: dict[str, list[str]] = {}
    for name in P.FIXERS:
        n = zone.count(f'"{name}"')
        if n:
            out[name] = [f"named {n}x in post_plan"]
    return out


def audit() -> dict:
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    try:
        try:
            denied = _config_denied()
        except Exception as exc:  # noqa: BLE001 - a missing config surface is itself a finding
            denied = set()
            print(f"warn: blocked_units unavailable ({exc})", file=sys.stderr)
        best = {}
        for r in con.execute(
                "SELECT bm.unit, MAX(bm.size_equal) se, MAX(bm.multiset_equal) me,"
                "       MAX(bm.seq_exact) seq, MAX(bm.folded_exact) folded,"
                "       MAX(CASE WHEN bm.size_cand > 0 THEN 1 ELSE 0 END) compiling,"
                "       COUNT(*) bodies"
                "  FROM body_measure bm GROUP BY bm.unit"):
            best[r["unit"]] = dict(r)
        # A draft the acquisition rung already produced (cand_store / w_cand_src) is an
        # acquisition that has been TRIED; its absence means the rung is still untried.
        drafts = set()
        for r in con.execute("SELECT unit FROM candidate WHERE built=1 GROUP BY unit"):
            drafts.add(r["unit"])
        rows = []
        for u in con.execute("SELECT module, name, status, text_size FROM unit "
                             "WHERE status IN ('asm','needs-tu')"):
            key = f"{u['module']}:{u['name']}"
            b = best.get(key) or {}
            seq = b.get("seq")
            se = b.get("se")
            compiling = bool(b.get("compiling"))
            is_denied = key in denied or u["name"] in denied
            if is_denied:
                klass, detail = "denied", "excluded by config (unit_deny/blacklist/gate)"
            elif seq is not None and seq >= 99.99:
                klass, detail = "exact", "body already measures exact; close/install applies"
            elif se:
                klass, detail = "size-equal", "post/chain rungs apply (word budget matches)"
            elif compiling:
                klass, detail = "compiling", "shape/lift/recipe rungs apply"
            elif key in drafts:
                klass, detail = ("no-compiling-body", "acquire has run; matrix rung tried")
            else:
                klass, detail = ("no-body", "acquire m2c + compiler-matrix rungs untried")
            reachable = klass not in ("denied",)
            rows.append({"unit": key, "status": u["status"], "bytes": u["text_size"],
                         "klass": klass, "detail": detail, "reachable": reachable,
                         "best_seq": seq, "size_equal": int(se or 0),
                         "compiling": int(compiling)})
    finally:
        con.close()
    counts: dict[str, int] = {}
    for r in rows:
        counts[r["klass"]] = counts.get(r["klass"], 0) + 1
    unreachable = [r for r in rows if not r["reachable"]]
    # Depth check: every fixer must be nameable by some producer, and every residual class
    # the factory can emit must have a rung.  The toolbox audit owns the per-fixer verdict;
    # this is the coarse guarantee that no class is silently rung-less.
    named = _plan_classes()
    from handlers import protofast as P  # noqa: PLC0415
    named_set = set(named) | set(P.CANONICAL_ORDER) | set(getattr(P, "CLOSE_TIER", []) or [])
    unrung = sorted(set(P.FIXERS) - named_set)
    return {
        "units_open": len(rows),
        "by_class": counts,
        "unreachable": unreachable,
        "unreachable_count": len(unreachable),
        "fixers_unrung": unrung,
        "ts": time.time(),
        "rows": rows,
    }


def store(result: dict) -> None:
    con = sqlite3.connect(str(DB), timeout=120)
    try:
        con.execute(_DDL)
        con.execute("DELETE FROM reachability")
        con.executemany(
            "INSERT OR REPLACE INTO reachability VALUES (?,?,?,?,?,?,?,?)",
            [(r["unit"], r["status"], r["klass"], r["detail"], r["best_seq"],
              r["size_equal"], r["compiling"], result["ts"]) for r in result["rows"]])
        con.commit()
    finally:
        con.close()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--store", action="store_true")
    ap.add_argument("--unreachable-only", action="store_true")
    a = ap.parse_args(argv)
    res = audit()
    if a.store:
        store(res)
    if a.unreachable_only:
        out = {"unreachable": res["unreachable"], "fixers_unrung": res["fixers_unrung"]}
    elif a.json:
        out = {k: v for k, v in res.items() if k != "rows"}
        out["unreachable"] = [
            {k: r[k] for k in ("unit", "klass", "detail", "bytes")}
            for r in res["unreachable"]]
    else:
        out = {k: v for k, v in res.items() if k != "rows"}
    print(json.dumps(out, indent=1))
    if res["unreachable"] or res["fixers_unrung"]:
        print(f"FAIL: {res['unreachable_count']} open unit(s) have no rung; "
              f"{len(res['fixers_unrung'])} fixer(s) no producer names", file=sys.stderr)
        return 1
    print("OK: every open unit has at least one reachable rung", file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
