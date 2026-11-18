#!/usr/bin/env python3
"""Recover a body the ladder already measured exact but never registered a path for.

`body_measure` is the measurement memo: it records a (unit, source-sha1) result whether or not
a `candidate` row was ever written for that source. When the search measures an exact body in a
trial and the trial is superseded before the wave persists its winner, the tuple IMPROVES and the
unit stays open - the best body the project owns has no path, so nothing can install it. The
scoreboard cannot see the win and the next wave re-derives the same body.

Measured 2026-11-16: 8 open units have a size-equal, multiset-equal, seq/folded-100 body with no
`candidate` path; 16 have one at folded>=95. This finds the source on disk, re-measures it through
the install path, and writes the manifest that does pass.

    python3 tools/recover_lost.py --out scratch/manifests/lost.json [--min-folded 95]
    python3 tools/recover_lost.py --dry-run                 # list what it would try

Source resolution order: the `scratch/cand/corpus/<module>/<sha1[:12]>.*` cache, then any file
under `scratch/` whose name starts with the sha1 prefix, then a `cand_store` row whose text
hashes to the sha1. Never installs - the orchestrator lands the manifest.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import db  # noqa: E402
import handlers.lanes as L  # noqa: E402
import unit_sections as US  # noqa: E402


def _flags(raw) -> list[str]:
    if isinstance(raw, str) and raw.strip().startswith("["):
        try:
            return [str(t) for t in json.loads(raw)]
        except ValueError:
            return raw.split()
    if isinstance(raw, (list, tuple)):
        return [str(t) for t in raw]
    return str(raw or "").split()


def lost_bodies(min_folded: float) -> list[dict]:
    con = db.connect()
    con.row_factory = sqlite3.Row
    rows = con.execute("""
        SELECT b.unit, b.sha1, b.compiler, b.flags, b.post, b.size_equal, b.multiset_equal,
               b.seq_exact, b.folded_exact, b.size_cand, b.size_retail, b.classes
        FROM body_measure b
        JOIN unit u ON u.module||':'||u.name = b.unit
        WHERE u.status != 'matched' AND b.size_equal = 1 AND b.folded_exact >= ?
          AND NOT EXISTS (SELECT 1 FROM candidate c
                          WHERE c.unit=b.unit AND c.sha1=b.sha1 AND c.path IS NOT NULL)
        ORDER BY CASE WHEN coalesce(b.classes,'') IN ('{}','') THEN 0 ELSE 1 END,
                 b.multiset_equal DESC, b.folded_exact DESC, b.ts DESC
    """, (min_folded,)).fetchall()
    con.close()
    out, seen = [], set()
    for r in rows:
        if r["unit"] in seen:
            continue
        seen.add(r["unit"])
        out.append(dict(r))
    return out


def find_source(unit: str, sha1: str) -> Path | None:
    module, _, _name = unit.partition(":")
    prefix = sha1[:12]
    corpus = ROOT / "scratch" / "cand" / "corpus" / module
    for pat in (f"{prefix}.*", f"*{prefix}*"):
        hit = sorted(corpus.glob(pat)) if corpus.is_dir() else []
        if hit:
            return hit[0]
    for base in (ROOT / "scratch" / "cand", ROOT / "scratch" / "work"):
        for hit in sorted(base.rglob(f"{prefix}*")):
            if hit.is_file() and hit.suffix in (".c", ".cp", ".cpp"):
                return hit
    try:
        import cand_store  # noqa: PLC0415
        for row in cand_store.get(unit, min_pct=0.0):
            src = row.get("src") or ""
            if hashlib.sha1(src.encode("utf-8")).hexdigest() == sha1:
                path = ROOT / "scratch" / "recovered" / f"{sha1[:12]}.c"
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(src)
                return path
    except Exception:  # noqa: BLE001 - recovery is best-effort
        pass
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="")
    ap.add_argument("--min-folded", type=float, default=95.0)
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    bodies = lost_bodies(a.min_folded)
    print(f"{len(bodies)} open unit(s) with an unregistered body at folded>={a.min_folded}",
          file=sys.stderr)
    good, refused = [], []
    for b in bodies:
        src = find_source(b["unit"], b["sha1"])
        if src is None:
            refused.append({"unit": b["unit"], "why": "source not found"})
            continue
        # A measured-exact body was exact under ITS OWN post chain (`body_measure.post`). Verifying
        # it with a different chain measures a different object and reports "contents differ" for a
        # body the project already proved exact. The recorded chain may be EMPTY (raw compile),
        # which is a real choice and must be tried before `all`.
        posts = [b["post"] or ""]
        if "all" not in posts:
            posts.append("all")
        ok = False
        for post in posts:
            try:
                out = L.prepare_candidate(b["unit"], str(src), b["compiler"],
                                          _flags(b["flags"]), post)
            except Exception as exc:  # noqa: BLE001 - one bad unit must not stop the sweep
                refused.append({"unit": b["unit"], "why": f"{type(exc).__name__}: {exc}"})
                ok = None
                break
            if not out.get("built"):
                why = ["does not compile"]
                continue
            good_here, why = US.verdict(b["unit"], str(src), out, post)
            if good_here:
                good.append({"unit": b["unit"], "src": str(src), "compiler": b["compiler"],
                             "flags": _flags(b["flags"]), "post": post})
                print(f"{'DRY-PASS' if a.dry_run else 'PASS'} {b['unit']} "
                      f"(post={'recorded' if post != 'all' else 'all'})", file=sys.stderr)
                ok = True
                break
        if ok is None:
            continue
        if not ok:
            refused.append({"unit": b["unit"], "why": (why or [""])[0][:110]})
            print(f"FAIL {b['unit']}: {why[0][:100] if why else ''}", file=sys.stderr)
    if a.out and not a.dry_run:
        Path(a.out).write_text(json.dumps(good, indent=1) + "\n")
    # `candidates` is what the old dry-run printed as `pass`: the number of rows that HAD a
    # source on disk. That count is meaningless on its own - every one of the 11 rows selected
    # at --min-folded 95 carried a 1-2 opcode residual and was refused by the gate - so it is
    # now named for what it is and the gate is always run.
    print(json.dumps({"checked": len(bodies), "candidates": len(good) + len(refused),
                      "pass": len(good), "refused": len(refused), "dry_run": bool(a.dry_run),
                      "manifest": a.out, "refused_examples": refused[:10]}, indent=1))
    return 0 if good else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
