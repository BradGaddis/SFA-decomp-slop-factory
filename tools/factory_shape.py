#!/usr/bin/env python3
"""Run the lanes' SOURCE-SHAPE search inside the factory, with a no-op acceptance.

WHY THIS EXISTS
---------------
The lanes' closes are almost all one class: the instruction bag is already retail's and the
difference is which register each value lives in, or the order two independent statements were
emitted.  The levers that move it are source edits - local declaration order, statement order,
`__restrict`, signedness - and the measurement that proves them is `post='true'`.

The factory had none of that: its arrows were post-chain fixers (word_move, ins_del, sched_*),
which rewrite retail's words instead of reproducing them, and its acceptance was measured
through those chains.  So the factory produced adoptions while the lanes produced closes.

This runs the source-shape search as a factory stage:

  * eligible only where the residual is a colouring/ordering signature (size-equal body,
    no missing and no extra instructions, differing words are register operands);
  * declaration-order permutations first (the highest-frequency lever: fn_801FCA0C 21 -> 0,
    fn_15_AE8 464 -> 450, fn_17_6B84 84.6 -> 91.3), then statement order;
  * every candidate is measured with `measure(post='true')`, so a winner is a CLOSE and not
    an adoption;
  * the winner is written to `build/scratch/factory_shape/<unit>.best.c`, recorded in
    `candidate_try` (stage `srcshape`) and, when exact, queued in `installable_handoff`
    with reason `bare-exact`.

It never installs, never edits src/, never runs the shared build.

    python3 tools/factory_shape.py --unit main:fn_801D66D8 --src scratch/cand/.../x.c \
        --compiler GC/2.6 --flags "-O4,p" --max 24
"""
from __future__ import annotations

import argparse
import itertools
import json
import random
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import cand_search as CS  # noqa: E402
import decl_permute as DP  # noqa: E402
import stmt_permute as SP  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "factory_shape"


def colouring_signature(row: dict) -> bool:
    """Is this residual register colouring / statement ordering rather than logic?

    The lanes' own rule: the body is already retail's SIZE and has the same instruction
    count, so nothing is missing and nothing is extra; what differs is which register an
    instruction names.  A body that is size-unequal, or that misses/extra instructions, is
    logic and a permutation cannot fix it - searching there wastes the budget.
    """
    if not row:
        return False
    if not row.get("size_equal"):
        return False
    for key in ("missing_words", "extra_words", "missing", "extra"):
        v = row.get(key)
        if isinstance(v, int) and v > 0:
            return False
    return True


def _variants(text: str, cap: int, seed: int = 0):
    """Declaration-order permutations of the leading declaration block, best-first."""
    found = DP.declare_block(text)
    if not found:
        return []
    decls, start, end = found
    if len(decls) < 2:
        return []
    orders = list(itertools.permutations(decls))
    if len(orders) > cap:
        rnd = random.Random(seed)
        head = orders[:1]                      # the body as written
        rnd.shuffle(orders)
        orders = head + orders[: cap - 1]
    lines = text.splitlines()
    out = []
    for order in orders:
        body = lines[:start] + list(order) + lines[end:]
        out.append("\n".join(body) + "\n")
    return out


def _statement_variants(text: str, cap: int):
    runs = SP.statement_runs(text)
    out = []
    lines = text.splitlines()
    for a, b in runs[:3]:
        block = lines[a:b]
        if len(block) < 2 or len(block) > 5:
            continue
        for order in itertools.permutations(range(len(block))):
            out.append("\n".join(lines[:a] + [block[i] for i in order] + lines[b:]) + "\n")
            if len(out) >= cap:
                return out
    return out


def _record(wave: str, unit: str, stage: str, src: str, row: dict, cost: float) -> None:
    try:
        con = sqlite3.connect(DB, timeout=120)
        con.execute(
            "INSERT OR REPLACE INTO candidate_try(wave, unit, stage, strategy, src_sha1, built, "
            "objective, improved, installable, cost_s, verdict, ts, epoch) "
            "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (wave, unit, stage, "srcshape", row.get("sha1") or "", 1 if row.get("built") else 0,
             json.dumps(CS.objective(row) if row else []), 0,
             1 if row.get("installable") else 0, cost,
             ("srcshape exact" if row.get("installable") else "srcshape candidate")[:200],
             time.time(), "srcshape"))
        con.commit()
        con.close()
    except sqlite3.Error:
        pass


def search(unit: str, src: str, compiler: str | None, flags, max_trials: int = 24,
           wave: str = "factory_shape") -> dict:
    text = Path(src).read_text()
    OUT.mkdir(parents=True, exist_ok=True)
    stem = unit.replace(":", "__")
    base = CS.measure(unit, str(src), compiler, flags, post="true")
    best = base
    best_text = text
    improved_at = -1
    t0 = time.time()
    tried = 0
    if base.get("installable"):
        return {"unit": unit, "ok": True, "already": True, "tried": 0,
                "best": str(src), "cost_s": 0.0}
    queue = [("decl", t) for t in _variants(text, max_trials)]
    rest = max(0, max_trials - len(queue))
    if rest:
        queue += [("stmt", t) for t in _statement_variants(text, rest)]
    for stage, body in queue:
        if tried >= max_trials:
            break
        tried += 1
        p = OUT / f"{stem}.{stage}{tried:03d}.c"
        p.write_text(body)
        row = CS.measure(unit, str(p), compiler, flags, post="true")
        if row.get("built") and CS._better(row, best):
            best, best_text, improved_at = row, body, tried
        if CS._is_exact(row):
            best, best_text = row, body
            break
    cost = round(time.time() - t0, 1)
    out = OUT / f"{stem}.best.c"
    out.write_text(best_text)
    _record(wave, unit, "srcshape", str(out), best, cost)
    result = {"unit": unit, "ok": bool(CS._is_exact(best)), "tried": tried,
              "improved_at": improved_at, "cost_s": cost, "best": str(out),
              "size_equal": best.get("size_equal"), "seq": best.get("seq_exact"),
              "folded": best.get("folded_exact")}
    if result["ok"]:
        con = sqlite3.connect(DB, timeout=120)
        con.execute(
            "INSERT OR REPLACE INTO installable_handoff(unit, ts, reason, detail, src, compiler, "
            "flags, folded) VALUES (?,?,?,?,?,?,?,?)",
            (unit, time.time(), "bare-exact", f"srcshape: exact after {tried} trial(s)",
             str(out.relative_to(ROOT)), compiler or "",
             " ".join(CS._flags(flags) or []), best.get("folded_exact")))
        con.commit()
        con.close()
    return result


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--compiler")
    ap.add_argument("--flags", default="")
    ap.add_argument("--max", type=int, default=24)
    a = ap.parse_args(argv)
    flags = a.flags.split() if isinstance(a.flags, str) else a.flags
    print(json.dumps(search(a.unit, a.src, a.compiler, flags, a.max), indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
