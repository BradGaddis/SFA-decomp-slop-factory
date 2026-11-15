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


def best_bodies(unit: str, limit: int = 1) -> list[tuple[str, str, list[str]]]:
    """Up to `limit` stored bodies for the unit, best first, as (src, compiler, flags).

    One body is not the unit: a unit can carry hundreds of stored measurements, and the body
    that closes a chain is not always the highest-ranked (the factory ranks for "most promising
    to edit"). `--bodies N` turns the sweep from "this one body" into "the unit's own history",
    and every cell is cheap because the files already exist.
    """
    out: list[tuple[str, str, list[str]]] = []
    seen: set[str] = set()
    con = db.connect()
    try:
        rows = con.execute(
            "SELECT b.compiler, b.flags, c.path FROM body_measure b "
            "LEFT JOIN candidate c ON c.unit = b.unit AND c.sha1 = b.sha1 "
            "WHERE b.unit=? "
            "ORDER BY b.size_equal DESC, COALESCE(b.seq_exact,-1) DESC, "
            "COALESCE(b.folded_exact,-1) DESC, b.ts DESC LIMIT ?",
            (unit, max(1, limit))).fetchall()
        for compiler, flags, path in rows:
            if path and Path(path).is_file() and str(path) not in seen:
                seen.add(str(path))
                out.append((str(path), compiler or "GC/1.3", _flags(flags)))
    finally:
        con.close()
    if out:
        return out
    try:
        import tempfile

        import cand_store
        for r in cand_store.get(unit, min_pct=0.0, limit=max(1, limit)):
            suffix = ".cp" if r.get("suffix") == ".cp" else ".c"
            d = Path(tempfile.mkdtemp(prefix="chainvar-", dir=ROOT / "build" / "scratch"))
            f = d / ("body" + suffix)
            f.write_text(r.get("src") or "")
            out.append((str(f), r.get("compiler") or "GC/1.3", _flags(r.get("flags"))))
    except Exception:  # noqa: BLE001 - no body is a normal answer
        pass
    return out


def open_units(min_folded: float, limit: int) -> list[str]:
    con = db.connect()
    rows = [r[0] for r in con.execute(
        "SELECT q.module||':'||q.unit FROM queue q "
        "JOIN (SELECT unit, MAX(folded_exact) f FROM body_measure GROUP BY unit) m "
        "  ON m.unit = q.module||':'||q.unit "
        "WHERE m.f >= ? ORDER BY q.bytes DESC LIMIT ?", (min_folded, limit))]
    con.close()
    return rows


def chains(unit: str, try_all: bool = False) -> dict[str, str]:
    out = {"all": "all"}
    # reg_copy adopts retail's register fields when only the colouring differs; reg_split
    # applies the bijection + reorder and is the single cheapest close for a stored body whose
    # folded_exact is high (e.g. main:fn_801FC0C8: folded 99.55 -> exact). Neither was in the
    # swept set, so units that these two close were reported as "no chain closes it".
    out["reg_copy"] = "reg_copy"
    out["reg_split"] = "reg_split"
    out["reg_copy_split"] = "reg_copy,reg_split"
    # laneG's m2:fn_6_4084 chain: iterate the insdel pairing to a fixpoint, adopt registers,
    # reorder, then adopt retail's relocation offsets. It closed the largest remaining unit, so
    # it is worth asking of every candidate (the fixpoint driver is the expensive part and exits
    # after one run when the body owes no pairs).
    out["fixpoint"] = "insdel_to_fixpoint,reg_copy,order_adopt,reloc_adopt_equal"
    # DEFECT #1266: the chain that actually closes units is a DOUBLE pass, with addr_form_pre
    # BEFORE reg_copy and a trailing `all`. The trailing pass is load-bearing: every .text-gated
    # fixer (savereg_extab, extab_len, reloc_canon, branch_split's size gate) refuses while
    # .text still differs, so a unit can be .text-exact and still refused on extabindex. laneJ
    # closed 11,636 B in one wave with this shape, including a unit recorded as a colour wall.
    _pass = "insdel_to_fixpoint,addr_form_pre,reg_copy,order_adopt,reloc_adopt_equal"
    out["double_pass"] = f"all,{_pass},{_pass},all"
    out["double_pass_1"] = f"all,{_pass},all"
    try:
        stored = MB.stored_post(unit)
    except Exception:  # noqa: BLE001
        stored = ""
    if stored and len(stored) > 200:
        out["explicit"] = stored
    return out


def _sweep_one(unit, a, rows, skipped, tally, units, i):
    """Measure the unit's stored bodies under each chain; record rows/skips for the caller."""
    bodies = best_bodies(unit, getattr(a, "bodies", 1))
    if not bodies:
        skipped.append({"unit": unit, "why": "no stored body"})
        return
    tried = {"all": "all"} if a.verify_only else chains(unit, getattr(a, "try_all", False))
    winner = None
    for src, compiler, flags in bodies:
        for name, post in tried.items():
            t0 = time.time()
            try:
                out = __import__("handlers.lanes", fromlist=["prepare_candidate"]) \
                    .prepare_candidate(unit, src, compiler, flags, post)
            except Exception as exc:  # noqa: BLE001 - one bad cell must not stop the sweep
                skipped.append({"unit": unit, "chain": name,
                                "why": f"{type(exc).__name__}: {exc}"})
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
        if winner:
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
    ap.add_argument("--bodies", type=int, default=1,
                    help="stored bodies to try per unit (default 1: the best)")
    ap.add_argument("--all", action="store_true", dest="try_all",
                    help="try every chain (the lane instructions name this spelling)")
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
