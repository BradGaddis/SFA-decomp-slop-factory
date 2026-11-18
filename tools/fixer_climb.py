#!/usr/bin/env python3
"""Climb the FIXER ladder one measured step at a time, keeping every improvement.

WHY THIS EXISTS
---------------
The factory applies a post chain as an all-or-nothing recipe: `all` is 79 fixers run in the
canonical order, `double_pass_1` is another 79, and a chain is scored only after the LAST
step. Measured on this corpus, that throwing-away is not a detail:

    m10:fn_13_79E0   post=''  28 differing blocks   post='all'  69 blocks
    m2:fn_6_C4F8     post=''  63 differing blocks   post='all'  69 blocks
                     (reloc blocks 10 -> 6, i.e. `all` REPAIRED six and BROKE twelve more)

A chain that fixes six blocks and breaks twelve scores as a regression, so the six are lost.
Nothing in the project applies a fixer, MEASURES, and keeps it only if the residual actually
shrank - so the fixer state space is never climbed, it is only sampled at 15 fixed points.

This tool climbs it. The objective is the residual itself, computed from the retail `.text`
with the same sequence alignment `idiom_mine` uses:

    residue = sum(max(len(cand_block), len(retail_block)))   over every non-equal block

so it falls for a repaired word, falls for a removed spurious word, and rises for a broken
one - a fine-grained gradient the `pct` tuple does not give. Tie-break is the block count.

THE ORDER COMES FROM THE MINED TABLE
------------------------------------
`diff_idiom` says which class a unit's residual is made of, and a class maps to the fixers
that can plausibly repair it (`CLASS_FIXERS`). So the queue is not alphabetical: a unit whose
residual is 40 % `reloc` tries the address-form family first. That is what the idiom table was
mined for - it turns "run all 79" into "run the 20 that can apply".

    python3 tools/fixer_climb.py --units m10:fn_13_79E0 --dry-run
    python3 tools/fixer_climb.py --units m10:fn_13_79E0,m2:fn_6_C4F8 --max-tries 30
    python3 tools/fixer_climb.py --from-class reloc --limit 20 --manifest /tmp/m.json

It never installs. Output is the best (chain, residue) it found plus a manifest row for any
result that reaches the landing gate.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import time
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import db  # noqa: E402
import idiom_mine as IM  # noqa: E402
import insn_diff  # noqa: E402
import match as M  # noqa: E402
import recover_lost  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

# DEFECT (throughput, not correctness): match.build serialises every compile on a global
# flock UNLESS MWCC_TMP is set, so a worker pool without it measures at concurrency 1 and
# the wall clock is N times the real cost. candidate_factory already sets this; a new tool
# that measures in a pool has to set it too or it silently loses its parallelism.
os.environ.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "cand" / "tmp"))

# Which fixers can plausibly move which mined class. This is the whole point of mining the
# table: the queue is derived from the unit's OWN residual, not from a global list.
CLASS_FIXERS: dict[str, list[str]] = {
    "reloc": ["addr_form_pre", "addr_unfold", "addr_unfuse", "addr_fold_pre",
              "addr_fold_adopt", "reloc_placement", "reloc_addend", "reloc_canon",
              "pool_externalize", "pool_sym", "data_extern"],
    "alias": ["mr_addi", "opcode_spelling", "zero_copy_mr", "mr_copy_insert",
              "mr_chain_fold", "zero_copy"],
    "displacement": ["frame_shift", "indexed_disp", "slot_perm", "stack_subobj",
                     "base_mat", "frame_grow", "frame_adopt"],
    "regperm": ["reg_copy", "reg_split", "order_adopt", "slot_perm", "reg_subobj",
                "reg_copy_split"],
    "opcode": ["opcode_spelling", "cmp_zero", "mul2", "idx_disp", "branch_canon",
               "stwbrx_expand", "bclr_fold", "dead_imm_adopt"],
    "branch": ["branch_canon", "branch_split", "branch_flip", "cond_return_split",
               "dispatch_tree"],
    "reshape": ["ins_word", "insdel_word", "del_word", "word_move", "block_insert",
                "block_place", "insdel_to_fixpoint", "shape_recon", "sched_swap",
                "sched_move", "del_dup_const", "dup_const_split"],
    "one-sided": ["ins_word", "insdel_word", "block_insert", "del_word",
                  "fpr_save_pair", "psq_lx_fold", "psq_fold", "savereg_fold"],
    "identical": ["reloc_canon", "reloc_offset_alias", "link_alias"],
}
# A residual is a mix, so the queue is the union; the class order decides precedence.
CLASS_WEIGHT = {"reloc": 0, "alias": 1, "displacement": 2, "regperm": 3, "identical": 4,
                "opcode": 5, "reshape": 6, "one-sided": 7, "branch": 8}


def _flags(raw) -> list[str]:
    return IM._flags(raw)


def unit_classes(unit: str) -> Counter:
    con = sqlite3.connect(str(DB), timeout=120)
    try:
        rows = con.execute("SELECT klass, count(*) FROM diff_idiom WHERE unit=? "
                           "GROUP BY klass", (unit,)).fetchall()
    finally:
        con.close()
    return Counter({k: n for k, n in rows})


def _is_open(unit: str, con: sqlite3.Connection) -> bool:
    """A MATCHED unit is already answered; climbing it reports a fake gain.

    Measured the hard way: m8:fn_11_1F6F0 and main:auto_fn_8006D350_text are matched, their
    stored body IS the shipped source, so the chain takes them from 264 differing words to 0
    and the tool would have called that a 264-word win.  Nothing here may look at a unit that
    is not open.
    """
    module, _, name = unit.partition(":")
    row = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                      (module, name)).fetchone()
    return bool(row) and row[0] == "asm"


def best_body(unit: str) -> dict | None:
    con = sqlite3.connect(str(DB), timeout=120)
    con.row_factory = sqlite3.Row
    try:
        if not _is_open(unit, con):
            return None
        row = con.execute(
            "SELECT sha1, compiler, flags, post FROM body_measure "
            "WHERE unit=? AND sha1 IS NOT NULL "
            "ORDER BY coalesce(size_equal,0) DESC, coalesce(multiset_equal,-1) DESC, "
            "         coalesce(seq_exact,-1) DESC, coalesce(folded_exact,-1) DESC LIMIT 1",
            (unit,)).fetchone()
    finally:
        con.close()
    if not row:
        return None
    src = recover_lost.find_source(unit, row["sha1"])
    if src is None:
        return None
    return {"src": src, "compiler": row["compiler"], "flags": _flags(row["flags"]),
            "sha": row["sha1"]}


def residue(unit: str, obj) -> tuple[int, int, Counter]:
    """(differing words, differing blocks, class histogram) against retail .text."""
    module, _, stem = unit.partition(":")
    retail = M.unit_paths(module, stem)["retail"]
    ca = insn_diff.instructions(Path(obj))
    re_ = insn_diff.instructions(retail)
    blocks = IM._blocks(ca, re_)
    kinds: Counter = Counter()
    words = 0
    for tag, c, r in blocks:
        words += max(len(c), len(r))
        kinds["one-sided" if tag != "replace" else IM._classify(c, r)] += 1
    return words, len(blocks), kinds


def measure(unit: str, body: dict, chain: list[str], cache: dict) -> dict | None:
    key = tuple(chain)
    if key in cache:
        return cache[key]
    post = ",".join(chain)
    t0 = time.time()
    try:
        out = __import__("handlers.lanes", fromlist=["prepare_candidate"]) \
            .prepare_candidate(unit, str(body["src"]), body["compiler"], body["flags"], post)
    except Exception as exc:  # noqa: BLE001 - one bad cell must not stop the climb
        cache[key] = None
        print(f"    ! {post or '(none)'}: {type(exc).__name__}: {exc}", file=sys.stderr)
        return None
    if not out.get("built"):
        cache[key] = None
        err = (out.get("error") or "").strip().splitlines()
        print(f"    ! {post or '(none)'}: build failed: {err[-1][:110] if err else ''}",
              file=sys.stderr)
        return None
    words, blocks, kinds = residue(unit, out["obj"])
    row = {"chain": list(chain), "words": words, "blocks": blocks, "kinds": dict(kinds),
           "obj": out["obj"], "src": str(body["src"]), "seconds": round(time.time() - t0, 1)}
    cache[key] = row
    print(f"    {post or '(none)':28s} residue {words:5d} words / {blocks:4d} blocks "
          f"({row['seconds']}s)", file=sys.stderr)
    return row


def queue(unit: str, max_tries: int) -> list[str]:
    """The fixer queue for THIS unit, ordered by the classes its residual is made of."""
    hist = unit_classes(unit)
    ranked = sorted(hist.items(), key=lambda kv: (CLASS_WEIGHT.get(kv[0], 9), -kv[1]))
    out: list[str] = []
    for klass, _n in ranked:
        for f in CLASS_FIXERS.get(klass, []):
            if f not in out:
                out.append(f)
    if not out:
        # No mined row: fall back to the canonical order's front, which is the cheapest set.
        from handlers.protofast import CANONICAL_ORDER  # noqa: PLC0415
        out = list(CANONICAL_ORDER)
    return out[:max_tries]


def family_prune(unit: str, body: dict, cache: dict, rounds: int) -> dict | None:
    """Drop whole fixer FAMILIES from `all` while the residue keeps shrinking.

    One-fixer pruning costs 79 measures x ~7 s = 10 min per unit, which the factory cannot
    afford; single fixers are also almost always no-ops when applied alone (measured: every
    `addr_*` fixer leaves m9:fn_12_2153C at exactly 773 words / 334 blocks). The classes the
    mined table already gives us are the natural granularity: remove the whole
    `displacement` family, or the whole `reloc` family, and the chain's effect is visible.
    """
    from handlers.protofast import CANONICAL_ORDER  # noqa: PLC0415
    families = {k: [f for f in v if f in CANONICAL_ORDER] for k, v in CLASS_FIXERS.items()}
    families = {k: v for k, v in families.items() if v}
    order = {f: i for i, f in enumerate(CANONICAL_ORDER)}
    base = measure(unit, body, ["all"], cache)
    if base is None:
        return None
    cur = base
    dropped: list[str] = []
    for _round in range(rounds):
        moved = False
        for fam, members in families.items():
            if fam in dropped:
                continue
            keep = [f for f in CANONICAL_ORDER
                    if f not in dropped and f not in members]
            trial = sorted(set(keep), key=lambda f: order.get(f, 10 ** 6))
            m = measure(unit, body, trial, cache)
            if m and (m["words"], m["blocks"]) < (cur["words"], cur["blocks"]):
                cur, moved = m, True
                dropped.append(fam)
                print(f"    => drop family {fam}: ({cur['words']}w, {cur['blocks']}b)",
                      file=sys.stderr)
        if not moved:
            break
    cur["dropped_families"] = dropped
    return cur


def climb(unit: str, max_tries: int, rounds: int, prune: bool = False) -> dict:
    """Two directional climbs, best result wins.

    ADDITIVE starts from the raw compile and adds the single fixer that shrinks the
    residue most, repeatedly. PRUNE starts from `all` and removes the single fixer whose
    absence shrinks it most. They are different searches and neither dominates: `all` is
    measured at 147 words on a body whose raw compile is 264, but on another body it is
    worse than raw - so the climb has to be allowed to go both ways. Appending a fixer that
    `all` already contains is a no-op, which is why the first draft burned its whole budget
    on `all,addr_form_pre` style no-ops.
    """
    body = best_body(unit)
    if not body:
        return {"unit": unit, "skipped": "no stored body / source not found"}
    hist = unit_classes(unit)
    print(f"\n{unit}  classes={dict(hist)}  body={body['sha'][:12]}", file=sys.stderr)
    cache: dict = {}
    base = measure(unit, body, [], cache)
    if base is None:
        return {"unit": unit, "skipped": "body does not compile"}
    best = base
    q = queue(unit, max_tries)
    full = measure(unit, body, ["all"], cache)

    # --- additive climb from the raw compile
    applied: list[str] = []
    for _round in range(rounds):
        improved = False
        for f in q:
            if f in applied:
                continue
            m = measure(unit, body, applied + [f], cache)
            if m and (m["words"], m["blocks"]) < (best["words"], best["blocks"]):
                best, improved = m, True
                applied = applied + [f]
                print(f"    => + {f}: ({best['words']}w, {best['blocks']}b)",
                      file=sys.stderr)
        if not improved:
            break

    # --- prune climb from `all`, at FAMILY granularity
    if prune:
        fp = family_prune(unit, body, cache, rounds)
        if fp and (fp["words"], fp["blocks"]) < (best["words"], best["blocks"]):
            best = fp
    elif full and (full["words"], full["blocks"]) < (best["words"], best["blocks"]):
        best = full

    return {"unit": unit, "src": str(body["src"]), "compiler": body["compiler"],
            "flags": body["flags"], "base_words": base["words"], "base_blocks": base["blocks"],
            "best_words": best["words"], "best_blocks": best["blocks"],
            "best_kinds": best["kinds"], "chain": best["chain"],
            "post": ",".join(best["chain"]), "tries": len(cache),
            "gain": base["words"] - best["words"]}



def select(a) -> list[str]:
    if a.units:
        return [u.strip() for u in a.units.split(",") if u.strip()]
    con = sqlite3.connect(str(DB), timeout=120)
    try:
        if a.from_class:
            rows = con.execute(
                "SELECT unit, count(*) n FROM diff_idiom WHERE klass=? "
                "GROUP BY unit ORDER BY n DESC LIMIT ?", (a.from_class, a.limit)).fetchall()
        else:
            rows = con.execute(
                "SELECT unit, sum(n) FROM (SELECT unit, count(*) n FROM diff_idiom "
                "GROUP BY unit, klass) GROUP BY unit ORDER BY sum(n) ASC LIMIT ?",
                (a.limit,)).fetchall()
    finally:
        con.close()
    return [r[0] for r in rows]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--from-class", default="")
    ap.add_argument("--limit", type=int, default=10)
    ap.add_argument("--max-tries", type=int, default=24)
    ap.add_argument("--rounds", type=int, default=2)
    ap.add_argument("--prune", action="store_true",
                    help="also climb DOWN from `all` by removing one fixer at a time")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--manifest", default="")
    a = ap.parse_args(argv)

    units = select(a)
    if not units:
        print("no units", file=sys.stderr)
        return 2
    if a.dry_run:
        for u in units:
            hist = unit_classes(u)
            print(f"{u}  classes={dict(hist)}\n    queue={queue(u, a.max_tries)}")
        return 0

    results = []
    for i, unit in enumerate(units, 1):
        try:
            results.append(climb(unit, a.max_tries, a.rounds, a.prune))
        except Exception as exc:  # noqa: BLE001 - one unit must not stop the run
            results.append({"unit": unit, "skipped": f"{type(exc).__name__}: {exc}"})
        r = results[-1]
        if r.get("skipped"):
            line = r["skipped"]
        else:
            line = (f"{r['base_words']}w -> {r['best_words']}w "
                    f"(gain {r['gain']}, {r['tries']} tries)")
        print(f"[{i}/{len(units)}] {unit}: {line}", file=sys.stderr)

    rows = [r for r in results if r.get("gain", 0) > 0]
    print(json.dumps({"units": len(units), "improved": len(rows),
                      "results": results}, indent=1))
    if a.manifest and rows:
        Path(a.manifest).write_text(json.dumps(
            [{"unit": r["unit"], "src": r["src"], "compiler": r["compiler"],
              "flags": r["flags"], "post": r["post"]} for r in rows], indent=1))
        print(f"manifest: {a.manifest}", file=sys.stderr)
    return 0 if rows else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
