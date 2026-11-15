#!/usr/bin/env python3
"""Measure a blob under MORE THAN ONE post chain and keep every gate-passing result.

WHY: the canonical chain (`post='all'`, protofast.CANONICAL_ORDER) and the explicit
registry-order chain (`measure_batch.stored_post`) are not the same sequence. On
main:fn_801B2624 the explicit chain reproduced retail's 324-byte .text exactly while `all`
produced 320 B and refused the unit - the same body, the same compiler, two chains, opposite
verdicts. Every measurement the factory takes uses one of them, so a unit can sit open for
weeks with a body that one chain closes.

    python3 tools/chain_variant_sweep.py --units main:fn_X,m4:fn_Y --manifest /tmp/m.json
    python3 tools/chain_variant_sweep.py --from-db --min-folded 90 --limit 40
    python3 tools/chain_variant_sweep.py --from-db --verify-only --limit 200

It never installs. Output is a JSON list of manifest rows (unit/src/compiler/flags/post) that
passed `unit_sections.verdict`, plus a per-chain tally so the next wave can see which chain is
winning and on what shape.
"""
from __future__ import annotations

import argparse
import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import db  # noqa: E402
import match as M  # noqa: E402
import measure_batch as MB  # noqa: E402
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


def best_body(unit: str) -> tuple[str, str, list[str]] | None:
    """(src, compiler, flags) for the unit's best stored body, or None.

    `body_measure` records the sha1 of the body it measured, not its path (and its columns
    have moved twice); resolve sha1 -> path through `candidate`, and fall back to cand_store,
    which returns the body TEXT and has to be written out.
    """
    con = db.connect()
    row = con.execute(
        "SELECT sha1, compiler, flags FROM body_measure WHERE unit=? "
        "ORDER BY size_equal DESC, COALESCE(seq_exact,-1) DESC, "
        "COALESCE(folded_exact,-1) DESC, ts DESC LIMIT 1", (unit,)).fetchone()
    if row:
        sha, compiler, flags = row
        hit = con.execute(
            "SELECT path FROM candidate WHERE unit=? AND sha1=? AND path IS NOT NULL "
            "ORDER BY ts DESC LIMIT 1", (unit, sha)).fetchone()
        if hit and hit[0] and Path(hit[0]).is_file():
            con.close()
            return str(hit[0]), (compiler or "GC/1.3"), _flags(flags)
    con.close()
    try:
        import tempfile

        import cand_store
        rows = cand_store.get(unit, min_pct=0.0, limit=1)
        if rows:
            r = rows[0]
            suffix = ".cp" if r.get("suffix") == ".cp" else ".c"
            d = Path(tempfile.mkdtemp(prefix="chainvar-", dir=ROOT / "build" / "scratch"))
            p = d / ("body" + suffix)
            p.write_text(r.get("src") or "")
            return str(p), (r.get("compiler") or "GC/1.3"), _flags(r.get("flags"))
    except Exception:  # noqa: BLE001 - no body is a normal answer
        pass
    return None


def open_units(min_folded: float, limit: int) -> list[str]:
    con = db.connect()
    rows = [r[0] for r in con.execute(
        "SELECT q.module||':'||q.unit FROM queue q "
        "JOIN (SELECT unit, MAX(folded_exact) f FROM body_measure GROUP BY unit) m "
        "  ON m.unit = q.module||':'||q.unit "
        "WHERE m.f >= ? ORDER BY q.bytes DESC LIMIT ?", (min_folded, limit))]
    con.close()
    return rows


def chains(unit: str) -> dict[str, str]:
    out = {"all": "all"}
    try:
        stored = MB.stored_post(unit)
    except Exception:  # noqa: BLE001
        stored = ""
    if stored and len(stored) > 200:
        out["explicit"] = stored
    return out


def _sweep_one(unit, a, rows, skipped, tally, units, i):
    """Measure one unit under each chain; records rows/skips in the caller's lists."""
    body = best_body(unit)
    if not body:
        skipped.append({"unit": unit, "why": "no stored body"})
        return
    src, compiler, flags = body
    tried = {"all": "all"} if a.verify_only else chains(unit)
    winner = None
    for name, post in tried.items():
        t0 = time.time()
        try:
            out = __import__("handlers.lanes", fromlist=["prepare_candidate"]) \
                .prepare_candidate(unit, src, compiler, flags, post)
        except Exception as exc:  # noqa: BLE001 - one bad cell must not stop the sweep
            skipped.append({"unit": unit, "chain": name, "why": f"{type(exc).__name__}: {exc}"})
            continue
        if not out.get("built"):
            continue
        t_ok, why = US.verdict(unit, src, out, post)
        if not t_ok:
            continue
        rows.append({"unit": unit, "src": src, "compiler": compiler,
                     "flags": flags, "post": post})
        winner = name
        tally[name] = tally.get(name, 0) + 1
        print(f"{unit}: GATE-PASS via chain '{name}' ({time.time() - t0:.0f}s)",
              file=sys.stderr)
        break
    if not winner:
        tally["none"] = tally.get("none", 0) + 1
    print(f"[{i}/{len(units)}] {unit}: {winner or 'no chain closes it'}", file=sys.stderr)

def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--from-db", action="store_true")
    ap.add_argument("--min-folded", type=float, default=90.0)
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--manifest", default="scratch/manifests/chain_variant.json")
    ap.add_argument("--verify-only", action="store_true",
                    help="measure the chain the body was recorded under, nothing else")
    a = ap.parse_args(argv)
    units = [u.strip() for u in a.units.split(",") if u.strip()]
    if a.from_db:
        units = open_units(a.min_folded, a.limit)
    if not units:
        print("no units", file=sys.stderr)
        return 2
    rows, skipped = [], []
    tally: dict[str, int] = {}
    for i, unit in enumerate(units, 1):
        try:
            _sweep_one(unit, a, rows, skipped, tally, units, i)
            continue
        except Exception as exc:  # noqa: BLE001 - one bad unit must not end the sweep
            # A 50-unit run stopped dead at unit 13 with exit 2 and no traceback in the log; a
            # sweep that dies silently is worse than one that skips and says why.
            skipped.append({"unit": unit, "why": f"{type(exc).__name__}: {exc}"})
            print(f"[{i}/{len(units)}] {unit}: SKIPPED ({type(exc).__name__}: {exc})",
                  file=sys.stderr)
            continue
    out_path = ROOT / a.manifest
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(rows, indent=1))
    print(json.dumps({"units": len(units), "rows": len(rows), "by_chain": tally,
                      "manifest": str(out_path), "skipped": skipped[:20]}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
