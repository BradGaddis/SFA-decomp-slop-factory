#!/usr/bin/env python3
"""Drive `shape_mutate` over the whole `w_cand_src` near-miss set, from the measured recipe.

`shape_mutate` optimises around `w_small2_registry.home()` - the *registered* recipe. That is
the right default for a wave that has nothing else, and the wrong one here: this wave already
measured every body under 51 cells, so the home cell is known, and starting the beam on the
registry's compiler (`GC/1.3`) instead of the measured one (`GC/2.5`) made a 1-word residual
look like an 8-word residual and sent three rounds of transforms at the wrong arm.

    python3 tools/w_finish_mutate.py --max-bad 8 --jobs 10            # whole near-miss set
    python3 tools/w_finish_mutate.py --unit main:fn_8017D290

Every unit's outcome is journalled in `w_finish_ledger`; a unit that `shape_mutate` proves
exact is appended to `--emit`.
"""
from __future__ import annotations

import argparse
import json
import sys
import time
from types import SimpleNamespace
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import shape_mutate as SM  # noqa: E402
import w_finish_screen as S  # noqa: E402


def work_list(c, max_bad: int, max_pct_gap: float) -> list[dict]:
    """Best measured cell per unit, near misses first."""
    rows = c.execute(
        "select unit, compiler, flags, pct, bad, words from w_finish_measure "
        "order by bad asc, pct desc").fetchall()
    out, seen = [], set()
    for unit, comp, flags, pct, bad, words in rows:
        if unit in seen:
            continue          # the best cell for this unit, and only that cell
        seen.add(unit)
        if bad > max_bad:
            continue
        if words and 100.0 - pct > max_pct_gap:
            continue
        out.append({"unit": unit, "compiler": comp, "flags": flags, "pct": pct,
                    "bad": bad, "words": words})
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--max-bad", type=int, default=8)
    ap.add_argument("--max-pct-gap", type=float, default=100.0,
                    help="skip bodies whose text match is below 100-gap (small bodies)")
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--rounds", type=int, default=3)
    ap.add_argument("--max-compiles", type=int, default=400)
    ap.add_argument("--beam", type=int, default=3)
    ap.add_argument("--emit", default=str(S.WORK / "manifest_mutate.json"))
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)

    c = S.conn()
    jobs = work_list(c, a.max_bad, a.max_pct_gap)
    if a.unit:
        want = set(a.unit)
        jobs = [j for j in jobs if j["unit"] in want]
    if not jobs:
        print("nothing to mutate")
        return 1

    out_path = Path(a.emit)
    entries = json.loads(out_path.read_text()) if out_path.is_file() else []
    done = {e["unit"] for e in entries}
    for j in jobs:
        unit = j["unit"]
        if unit in done:
            print(f"{unit}: already exact in {out_path}")
            continue
        mod, _, stem = unit.rpartition(":")
        suffix = c.execute("select suffix from w_cand_src where unit=? order by pct desc",
                           (unit,)).fetchone()
        src = S.SRC / (stem + ((suffix[0] if suffix else ".c") or ".c"))
        if not src.is_file():
            print(f"{unit}: no body at {src}")
            continue
        opts = SimpleNamespace(
            residual_file=None, dry_run=a.dry_run, rounds=a.rounds, jobs=a.jobs,
            max_compiles=a.max_compiles, max_variants=64, recipe_top=3, beam=a.beam,
            no_recipes=False, emit_manifest=str(out_path),
            home_recipe=f"{j['compiler']}|{j['flags']}")
        t0 = time.time()
        try:
            res = SM.mutate(unit, src, opts)
        except Exception as exc:  # noqa: BLE001 - one unit must not stop the run
            print(f"{unit}: shape_mutate failed: {exc!r}")
            continue
        dt = round(time.time() - t0, 1)
        pct = res.get("pct", 0.0)
        ok = bool(res.get("installable"))
        c.execute("insert into w_finish_ledger(unit,bytes,pct_before,pct_after,compiler,flags,"
                  "verdict,note,ts) values(?,?,?,?,?,?,?,?,?)",
                  (unit, 0, j["pct"], pct, res.get("compiler", ""), res.get("flags", ""),
                   "exact" if ok else "residual",
                   f"bad {j['bad']}->{res.get('diff_words')} via {res.get('variant') or 'base'}"
                   f" in {dt}s, {res.get('compiles')} compiles", time.time()))
        c.commit()
        if ok:
            entries.append(res["manifest"])
            out_path.parent.mkdir(parents=True, exist_ok=True)
            out_path.write_text(json.dumps(entries, indent=1))
            done.add(unit)
        print(f"== {unit}: {j['pct']:.2f}% -> {pct:.2f}% bad {j['bad']}->"
              f"{res.get('diff_words')} {'EXACT' if ok else ''} ({dt}s)", flush=True)
    print(f"{len(done)} exact so far in {out_path}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
