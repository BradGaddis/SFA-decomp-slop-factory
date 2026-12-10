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
import contextlib
import itertools
import math
import json
import random
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

# A harvest/shape run measures throwaway variants; the candidate store would persist one
# row per compile and fight the orchestrator for the database (measured: 900 s timeout
# with 'not persisted (database is locked)'). The tools record only what they mean to.
import os as _os  # noqa: E402

import cand_search as CS  # noqa: E402
import decl_permute as DP  # noqa: E402
import stmt_permute as SP  # noqa: E402
import unit_sections as US  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

GATE_FILES = (ROOT / "build" / "scratch" / "queue" / "CAMPAIGN",
              ROOT / "build" / "scratch" / "queue" / "drain.lock")


@contextlib.contextmanager
def quiet_measurement():
    """Suppress the candidate store and the memo for the duration of one search.

    Doing this at import time would leak into the PROCESS: factory_loop imports this module
    to run the dry-pass stage, so a module-level env var would switch the supervisor's own
    memo off for its whole campaign. Set it around the measurements and restore it.
    """
    keys = ("SFA_NO_CAND", "SFA_NO_MEMO", "SFA_NO_RECORD")
    saved = {k: _os.environ.get(k) for k in keys}
    for k in keys:
        _os.environ[k] = "1"
    try:
        yield
    finally:
        for k, v in saved.items():
            if v is None:
                _os.environ.pop(k, None)
            else:
                _os.environ[k] = v


def wait_for_gate(seconds: float = 90.0) -> bool:
    """Hold a compile until the orchestrator's landing window is over.

    The factory shares one tree with the lanes and the lander: `prepare_candidate` runs mwcc,
    and a compile that overlaps a drain makes the drain report "the build or a gate failed"
    and skip its rows. A stage that ignores the gate is not a stage, it is a race.
    """
    import time as _t
    end = _t.monotonic() + seconds
    while _t.monotonic() < end:
        if not any(p.exists() for p in GATE_FILES):
            return True
        _t.sleep(5)
    return not any(p.exists() for p in GATE_FILES)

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


def _norm_flags(flags) -> list[str]:
    """The DB stores flags as a JSON list; a CLI passes one string. Accept both.

    Passing the JSON text through unchanged gave mwcc tokens like `["-O4,p",` and every one
    of twenty trials measured `built: False` with null metrics - a silent zero, which is the
    worst kind of search result.
    """
    if flags is None:
        return []
    if isinstance(flags, str):
        text = flags.strip()
        if text.startswith("["):
            try:
                return [str(x) for x in json.loads(text)]
            except Exception:  # noqa: BLE001
                pass
        return text.split()
    return [str(x) for x in flags]


def _measure(unit: str, src: str, compiler, flags) -> dict:
    """One measurement with the NO-OP post, through the install path itself.

    `cand_search.measure` was the obvious call and the wrong one here: it goes through the
    memo table and the candidate store, which the orchestrator holds under a write lock while
    it lands, and a 12-trial shape search timed out at 600 s on the base body alone. The
    install path (`prepare_candidate` + `unit_sections.verdict`) is the same proof the lander
    runs, needs no writes, and took 2 bodies in under a second in the harvest.
    """
    if not wait_for_gate():
        return {"built": False, "installable": False, "gated": True}
    out = prepare_candidate(unit, src, compiler, _norm_flags(flags), "true")
    if not out.get("built"):
        return {"built": False, "installable": False}
    ok, _reasons = US.verdict(unit, src, out, "true")
    return {"built": True, "installable": bool(ok),
            "size_equal": out.get("size_equal"),
            "seq_exact": out.get("seq_exact"), "folded_exact": out.get("folded_exact")}


def _better(new: dict, old: dict | None) -> bool:
    if not new.get("built"):
        return False
    if not old or not old.get("built"):
        return True
    key = lambda r: (int(bool(r.get("size_equal"))), r.get("seq_exact") or 0.0,
                     r.get("folded_exact") or 0.0)  # noqa: E731
    return key(new) > key(old)


def _variants(text: str, cap: int, seed: int = 0):
    """Declaration-order permutations of the leading declaration block, best-first.

    The full permutation list is never materialised: a function with ten locals has 3.6 M
    orders, and building that list is what OOM-killed the first run (exit 137).  Sample when
    the space is larger than the budget.
    """
    found = DP.declare_block(text)
    if not found:
        return []
    # declare_block returns (ALL lines, start, end): the run is lines[start:end].  Treating
    # the first value as the declarations permuted the whole file - the includes and externs
    # were shuffled into the function body, every variant failed to compile, and the OOM that
    # killed the first run came from permuting a hundred lines instead of a dozen.
    all_lines, start, end = found
    decls = all_lines[start:end]
    n = len(decls)
    if n < 2:
        return []
    rnd = random.Random(seed)
    lines = all_lines
    orders: list[list[str]] = [[*decls]]           # the body as written comes first
    if n <= 8 and math.factorial(n) <= cap:
        orders += [list(p) for p in itertools.permutations(decls)][1:]
    else:
        seen = {tuple(decls)}
        guard = 0
        while len(orders) < cap and guard < cap * 20:
            guard += 1
            cand = decls[:]
            rnd.shuffle(cand)
            key = tuple(cand)
            if key in seen:
                continue
            seen.add(key)
            orders.append(cand)
    out = []
    for order in orders[:cap]:
        out.append("\n".join(lines[:start] + list(order) + lines[end:]) + "\n")
    return out


def _spelling_variants(text: str, cap: int):
    """Micro-edits, RESTRICT FIRST: the alias lever closed the factory's first unit.

    Measured 2026-12-09: main:auto_fn_8002AC24_text went to exact with a single edit -
    `u8 *arg3` -> `u8 * __restrict arg3` - after declaration order, line edits and statement
    order had all failed. Every other spelling class (signedness, type width, const) has closed
    nothing on its own, so restrict goes first and is tried in combinations.
    """
    out = []
    lines = text.splitlines()
    # (a) `__restrict` on each pointer parameter, then on pairs, then the bare `restrict`
    # spelling for compilers that want it.
    for i, line in enumerate(lines):
        if "(" not in line or ";" in line:
            continue
        m = re.match(r"^(?P<head>.*?\()(?P<args>[^)]*)(?P<tail>\).*)$", line)
        if not m:
            continue
        args = m.group("args").split(",")
        ptr = [j for j, a in enumerate(args) if "*" in a and "restrict" not in a]
        for kw in ("__restrict", "restrict"):
            for j in ptr:
                new_args = args[:]
                new_args[j] = re.sub(r"(\*\s*)", rf"* {kw} ", args[j], count=1)
                v = lines[:]
                v[i] = m.group("head") + ",".join(new_args) + m.group("tail")
                out.append("\n".join(v) + "\n")
                if len(out) >= cap:
                    return out
            for a, b in itertools.combinations(ptr, 2):
                new_args = args[:]
                for j in (a, b):
                    new_args[j] = re.sub(r"(\*\s*)", rf"* {kw} ", args[j], count=1)
                v = lines[:]
                v[i] = m.group("head") + ",".join(new_args) + m.group("tail")
                out.append("\n".join(v) + "\n")
                if len(out) >= cap:
                    return out
    # (b) `__restrict` on pointer LOCALS (declarations inside the body).
    for i, line in enumerate(lines):
        if not DP.DECL.match(line) or "(" in line or "restrict" in line:
            continue
        if "*" not in line:
            continue
        for kw in ("__restrict", "restrict"):
            v = lines[:]
            v[i] = re.sub(r"(\*\s*)", rf"* {kw} ", line, count=1)
            out.append("\n".join(v) + "\n")
            if len(out) >= cap:
                return out
    # (c) type/signedness toggles - cheap, occasionally the last word.
    type_map = {"s32": ["u32", "int"], "u32": ["s32", "int"], "s16": ["u16"],
                "u16": ["s16"], "s8": ["u8"], "u8": ["s8"], "f32": ["f64"],
                "int": ["s32", "u32"]}
    for i, line in enumerate(lines):
        if not DP.DECL.match(line) or "(" in line:
            continue
        for old, alts in type_map.items():
            if not re.search(rf"\b{old}\b", line):
                continue
            for new in alts:
                v = lines[:]
                v[i] = re.sub(rf"\b{old}\b", new, v[i], count=1)
                out.append("\n".join(v) + "\n")
                if len(out) >= cap:
                    return out
    return out[:cap]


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
           wave: str = "factory_shape", proof: bool = True) -> dict:
    with quiet_measurement():
        return _search(unit, src, compiler, flags, max_trials, wave, proof)


def _search(unit: str, src: str, compiler, flags, max_trials: int, wave: str,
            proof: bool = True) -> dict:
    if any(g.exists() for g in GATE_FILES) and not wait_for_gate(120):
        return {"unit": unit, "ok": False, "gated": True, "tried": 0,
                "note": "orchestrator holds the landing window"}
    text = Path(src).read_text()
    OUT.mkdir(parents=True, exist_ok=True)
    stem = unit.replace(":", "__")
    base = _measure(unit, str(src), compiler, flags)
    best = base
    best_text = text
    improved_at = -1
    t0 = time.time()
    tried = 0
    if base.get("installable"):
        return {"unit": unit, "ok": True, "already": True, "tried": 0,
                "best": str(src), "cost_s": 0.0}
    # Order matters: the cheapest, highest-frequency lever first, then the ones that need a
    # different value kind, then statement scheduling.  Each layer is capped by what is left.
    queue = [("decl", t) for t in _variants(text, max_trials)]
    rest = max(0, max_trials - len(queue))
    if rest:
        queue += [("spell", t) for t in _spelling_variants(text, rest)]
    rest = max(0, max_trials - len(queue))
    if rest:
        queue += [("stmt", t) for t in _statement_variants(text, rest)]
    for stage, body in queue:
        if tried >= max_trials:
            break
        tried += 1
        p = OUT / f"{stem}.{stage}{tried:03d}.c"
        p.write_text(body)
        row = _measure(unit, str(p), compiler, flags)
        if row.get("gated"):
            return {"unit": unit, "ok": False, "gated": True, "tried": tried,
                    "note": "landing window opened mid-search"}
        if _better(row, best):
            best, best_text, improved_at = row, body, tried
        if row.get("installable"):
            best, best_text = row, body
            break
    cost = round(time.time() - t0, 1)
    out = OUT / f"{stem}.best.c"
    out.write_text(best_text)
    _record(wave, unit, "srcshape", str(out), best, cost)
    result = {"unit": unit, "ok": bool(best.get("installable")), "tried": tried,
              "improved_at": improved_at, "cost_s": cost, "best": str(out),
              "size_equal": best.get("size_equal"), "seq": best.get("seq_exact"),
              "folded": best.get("folded_exact")}
    if result["ok"]:
        detail = f"srcshape: exact after {tried} trial(s)"
        if proof:
            import factory_proof as FP  # noqa: PLC0415
            got = FP.handoff(unit, str(out), compiler, _norm_flags(flags),
                             best.get("folded_exact"), detail)
            result["ok"] = bool(got.get("ok"))
            result["image_proof"] = "safe" if got.get("ok") else "failed"
            if not got.get("ok"):
                result["demoted"] = True
        else:
            con = sqlite3.connect(DB, timeout=120)
            con.execute(
                "INSERT OR REPLACE INTO installable_handoff(unit, ts, reason, detail, src, "
                "compiler, flags, folded) VALUES (?,?,?,?,?,?,?,?)",
                (unit, time.time(), "bare-exact", detail,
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
    ap.add_argument("--proof", dest="proof", action="store_true", default=True,
                    help="prove the image before queueing the body (default)")
    ap.add_argument("--no-proof", dest="proof", action="store_false")
    a = ap.parse_args(argv)
    # Pass the raw string: _norm_flags understands both the JSON list the DB stores and the
    # one-line form a CLI prints. Splitting here turned '["-O4,p",' into a flag token.
    print(json.dumps(search(a.unit, a.src, a.compiler, a.flags, a.max,
                            proof=a.proof), indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
