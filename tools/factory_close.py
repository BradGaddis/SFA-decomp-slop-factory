#!/usr/bin/env python3
"""Try to CLOSE a unit before accepting that it was merely improved.

WHY THIS EXISTS
---------------
A pass that improves a body by three words and moves on is not closing anything: the session's
closes all came from spending a few minutes on ONE unit with the source-shape levers and then
proving the result.  The factory's sweep optimises a tuple; this stage optimises a finish.

Per unit, in order, until the clock runs out:

  1. every body the unit already owns (all distinct sha1s, newest first) measured with
     post='true' - a body that is exact but hidden behind a chain row is a close, not work;
  2. the committed source in src/ if it exists;
  3. declaration-order permutations (the highest-frequency lever: fn_801FCA0C 21 -> 0 words,
     fn_15_AE8 464 -> 450, fn_17_6B84 84.6 -> 91.3);
  4. spelling: signedness/type per declaration, `__restrict` per pointer parameter;
  5. statement order in the short runs where reordering is legal.

A trial that becomes exact stops the search and goes to the image proof.  Proof SAFE -> queued
in installable_handoff as a close.  Proof FAILED -> demoted (the body is not installable) and
the search continues with the remaining budget, because a different body may still prove.

When the budget expires without an exact body, the best improvement is written as a candidate
row with post='true' (so the next pass starts from the honest score, not the chain's) and the
unit gets a `close-attempt-exhausted` wall row naming the axes that were spent.

Never installs. Never edits src/. Never runs the shared build except through factory_proof.

    python3 tools/factory_close.py --unit main:fn_X --budget 60
    python3 tools/factory_close.py --sweep --limit 8 --budget 60 --shuffled
"""
from __future__ import annotations

import argparse
import contextlib
import glob
import json
import os as _os
import random
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"

import cand_search as CS  # noqa: E402
import factory_shape as FS  # noqa: E402
import unit_sections as US  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402

OUT = ROOT / "build" / "scratch" / "factory_close"


@contextlib.contextmanager
def quiet_measurement():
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


def _measure(unit: str, src: str, compiler, flags) -> dict:
    # A close budget is tens of seconds; waiting two minutes for a landing window inside one
    # trial is how a 40 s budget turned into a 145 s wall clock (measured m4:fn_8_D61C). Wait
    # briefly, then report gated so the caller aborts the unit and comes back after the drain.
    if any(g.exists() for g in FS.GATE_FILES) and not FS.wait_for_gate(20):
        return {"built": False, "installable": False, "gated": True}
    out = prepare_candidate(unit, src, compiler, FS._norm_flags(flags), "true")
    if not out.get("built"):
        return {"built": False, "installable": False,
                "error": (out.get("error") or "")[:200]}
    ok, reasons = US.verdict(unit, src, out, "true")
    return {"built": True, "installable": bool(ok),
            "size_equal": out.get("size_equal"), "seq_exact": out.get("seq_exact"),
            "folded_exact": out.get("folded_exact"),
            "not_installable": reasons[:3]}


def _better(new: dict, old: dict | None) -> bool:
    if not new.get("built"):
        return False
    if not old or not old.get("built"):
        return True
    key = lambda r: (int(bool(r.get("size_equal"))), r.get("seq_exact") or 0.0,
                     r.get("folded_exact") or 0.0)  # noqa: E731
    return key(new) > key(old)



def _line_variants(text: str, cap: int):
    """Semantics-preserving rephrasings of ONE line at a time.

    These are the single-word residuals the lanes fix by hand once the whole-body levers are
    spent: a commutative operand order that changes which register is the destination, a
    comparison written as `x != 0` vs `x`, a literal in decimal vs hex. Each edit is applied
    alone, so a winning body differs from the base by one readable line.
    """
    out = []
    lines = text.splitlines()
    hex_to_dec = lambda m: str(int(m.group(0), 16))  # noqa: E731
    for i, line in enumerate(lines):
        if line.strip().startswith("#") or ";" not in line:
            continue
        cands = []
        # Commutative operand order: `a + b` -> `b + a` (same for * & | ^).
        m = re.search(r"(-?\w+(?:\([^)]*\))?)\s*([+*&|^])\s*(-?\w+(?:\([^)]*\))?)", line)
        if m:
            cands.append(line[:m.start()] + f"{m.group(3)} {m.group(2)} {m.group(1)}"
                         + line[m.end():])
        # `x != 0` <-> `x`, `x == 0` <-> `!x`.
        if re.search(r"!=\s*0\b", line):
            cands.append(re.sub(r"!=\s*0\b", "", line).replace("( )", "").replace("()", ""))
        if re.search(r"==\s*0\b", line):
            cands.append(re.sub(r"(\w[\w\[\].>-]*)\s*==\s*0\b", r"!\1", line))
        # Integer literal spelling.
        if re.search(r"\b0[xX][0-9a-fA-F]+\b", line):
            cands.append(re.sub(r"\b0[xX][0-9a-fA-F]+\b", hex_to_dec, line))
        for c in cands:
            if c == line:
                continue
            v = lines[:]
            v[i] = c
            out.append("\n".join(v) + "\n")
            if len(out) >= cap:
                return out
    return out[:cap]


def _find_body(module: str, sha1: str) -> Path | None:
    """Locate a body by sha prefix with a SHALLOW glob.

    `cand_search._climb_glob` walks the whole scratch tree and was measured to run past 120 s
    on this checkout, which silently ate the close budget. Bodies live at
    scratch/cand/<wave>/<module>/<sha12>.c and scratch/granular/<module>/*<sha12>*, so look
    there first and verify the prefix against the file's own digest.
    """
    import hashlib  # noqa: PLC0415
    prefix = sha1[:12]
    mod = module if module not in ("main", "") else "main"
    patterns = [ROOT / "scratch" / "cand" / "*" / mod / f"{prefix}*",
                ROOT / "scratch" / "granular" / mod / f"*{prefix}*",
                ROOT / "scratch" / "cand" / "*" / mod / f"*{prefix}*"]
    for pat in patterns:
        for cand in sorted(glob.glob(str(pat)))[:6]:
            fp = Path(cand)
            if not fp.is_file():
                continue
            try:
                if hashlib.sha1(fp.read_bytes()).hexdigest().startswith(prefix[:8]):
                    return fp
            except OSError:
                continue
    return None


def _bodies(con, unit: str) -> list[dict]:
    """Every distinct body the unit owns, newest first, plus its committed source."""
    module, _, name = unit.partition(":")
    rows = con.execute(
        "SELECT path, compiler, flags, post, size_equal, seq_exact, folded_exact, installable, "
        "sha1 FROM candidate WHERE unit=? AND path IS NOT NULL ORDER BY ts DESC",
        (unit,)).fetchall()
    seen, out = set(), []
    for path, compiler, flags, post, se, seq, fold, inst, sha1 in rows:
        p = Path(path)
        p = p if p.is_absolute() else ROOT / p
        if not p.is_file():
            continue
        key = sha1 or str(p)
        if key in seen:
            continue
        seen.add(key)
        out.append({"src": str(p), "compiler": compiler, "flags": flags,
                    "post": post, "size_equal": se, "seq_exact": seq,
                    "folded_exact": fold, "installable": inst, "sha1": sha1})
    # Bodies that `body_measure` already judged EXACT with a no-op post but that the candidate
    # table does not name: the factory measured them and lost the path. They are the closest
    # thing to a close the unit owns, so resolve the sha back to a file and try them too.
    exact = con.execute(
        "SELECT sha1, compiler, flags FROM body_measure WHERE unit=? AND post='true' "
        "AND size_equal=1 AND seq_exact>=99.9 AND folded_exact>=99.9 "
        "ORDER BY ts DESC LIMIT 6", (unit,)).fetchall()
    for sha1, compiler, flags in exact:
        if not sha1 or sha1 in seen:
            continue
        p = _find_body(module, sha1)
        if p:
            seen.add(sha1)
            out.append({"src": str(p), "compiler": compiler, "flags": flags,
                        "post": "true", "sha1": sha1, "exact_measure": True})
    for ext in (".c", ".cp"):
        p = ROOT / "src" / "GF7E01" / ("" if module in ("main", "") else module) / f"{name}{ext}"
        if p.is_file():
            out.append({"src": str(p), "compiler": None, "flags": None,
                        "post": (rows[0][3] if rows else ""), "sha1": "src"})
            break
    return out


def _record(con, wave: str, unit: str, src: str, recipe: dict, row: dict,
            cost: float, note: str) -> None:
    module, _, name = unit.partition(":")
    try:
        con.execute(
            "INSERT OR REPLACE INTO candidate(wave, unit, module, name, path, sha1, compiler, "
            "flags, post, built, size_equal, seq_exact, folded_exact, installable, ts, "
            "residual_class, next_lever, cost_s) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (wave, unit, module, name, str(Path(src).resolve().relative_to(ROOT))
             if Path(src).is_absolute() else src,
             CS._sha(Path(src).read_text()) if Path(src).is_file() else "",
             recipe.get("compiler"), " ".join(FS._norm_flags(recipe.get("flags"))),
             "true", 1, 1 if row.get("size_equal") else 0, row.get("seq_exact"),
             row.get("folded_exact"), 1 if row.get("installable") else 0, time.time(),
             note[:60], "close-attempt", cost))
        con.commit()
    except sqlite3.Error:
        pass


def close_unit(unit: str, budget_s: float = 60.0, wave: str = "factory_close") -> dict:
    """Spend up to `budget_s` trying to make this unit a CLOSE. Returns the attempt record."""
    t0 = time.time()
    with quiet_measurement():
        con = sqlite3.connect(DB, timeout=30)
        con.row_factory = sqlite3.Row
        try:
            bodies = _bodies(con, unit)
        finally:
            con.close()
        if not bodies:
            return {"unit": unit, "closed": False, "why": "no body to work from"}
        OUT.mkdir(parents=True, exist_ok=True)
        stem = unit.replace(":", "__")
        trials = 0
        axes: list[str] = []
        best = None
        best_src = None
        best_recipe = None
        closed = False
        demoted = False
        base_row = None
        # Scan only the newest few bodies: the close budget belongs to the levers, not to
        # re-measuring a hundred historical bodies (measured: 262 trials on m4:fn_8_D61C
        # with the whole 90 s eaten before the piece lever could run).
        for body in bodies[:6]:
            if time.time() - t0 > budget_s:
                break
            recipe = {"compiler": body.get("compiler"), "flags": body.get("flags")}
            row = _measure(unit, body["src"], recipe["compiler"], recipe["flags"])
            trials += 1
            axes.append("stored-body")
            if base_row is None:
                base_row = row
            if _better(row, best):
                best, best_src, best_recipe = row, body["src"], recipe
            if row.get("installable"):
                ok = _prove(unit, body["src"], recipe)
                if ok:
                    closed = True
                    break
                demoted = True
                continue
            text = Path(body["src"]).read_text()
            recipe_key = _recipe_key(recipe.get("compiler"), recipe.get("flags"))
            seen = _seen_load(unit, recipe_key)
            tried_shas: list[str] = []
            # SPELL FIRST. The only close this factory has produced was a single
            # __restrict edit (main:auto_fn_8002AC24_text); declaration order, line edits and
            # statement order had all failed on it first.
            for axis, variants in (("spell", FS._spelling_variants(text, 10)),
                                   ("decl", FS._variants(text, 8)),
                                   ("line", _line_variants(text, 8)),
                                   ("stmt", FS._statement_variants(text, 4))):
                if time.time() - t0 > budget_s:
                    break
                if axis not in axes:
                    axes.append(axis)
                chunk: list[tuple[str, object, object]] = []
                chunk_paths: list[str] = []
                for body_text in variants:
                    import hashlib as _hl  # noqa: PLC0415
                    body_sha = _hl.sha1(body_text.encode("utf-8")).hexdigest()
                    if body_sha in seen:
                        continue
                    seen.add(body_sha)
                    tried_shas.append(body_sha)
                    p = OUT / f"{stem}.{axis}{trials + len(chunk):03d}.c"
                    p.write_text(body_text)
                    chunk.append((str(p), recipe["compiler"], recipe["flags"]))
                    chunk_paths.append(str(p))
                    if len(chunk) < 6:
                        continue
                    got_list = _measure_many(unit, chunk)
                    trials += len(chunk)
                    for path, got in zip(chunk_paths, got_list):
                        if got.get("gated"):
                            break
                        if _better(got, best):
                            best, best_src, best_recipe = got, path, recipe
                        if got.get("installable"):
                            if _prove(unit, path, recipe):
                                closed = True
                                best_src, best = path, got
                            else:
                                demoted = True
                            break
                    chunk, chunk_paths = [], []
                    if closed or time.time() - t0 > budget_s:
                        break
                if chunk and not closed and time.time() - t0 <= budget_s:
                    got_list = _measure_many(unit, chunk)
                    trials += len(chunk)
                    for path, got in zip(chunk_paths, got_list):
                        if got.get("gated"):
                            break
                        if _better(got, best):
                            best, best_src, best_recipe = got, path, recipe
                        if got.get("installable"):
                            if _prove(unit, path, recipe):
                                closed = True
                                best_src, best = path, got
                            else:
                                demoted = True
                            break
                _seen_save(unit, recipe_key, tried_shas)
                if closed:
                    break
            if closed:
                break
        # THE PIECE LEVER: where does a better LINE come from?
        # ~266k bodies already measured; two near bodies of one unit often differ from retail
        # in DIFFERENT words, so the line that reproduces retail's word is usually sitting in
        # another measured body. body_try_piece maps the base's lines to retail's words, finds
        # donor lines that emit retail's word, and compiles the replacements. Measured with
        # post='true' here, because a close must survive a no-op post.
        if not closed and best_src and time.time() - t0 < budget_s - 10:
            try:
                import body_try_piece as BP  # noqa: PLC0415
                plan = BP.analyse(unit, best_src, 4)
                glob = BP.glob_plan(unit, plan) if isinstance(plan, dict) else None
                slots = glob if isinstance(glob, list) else (plan.get("plan") if isinstance(
                    plan, dict) else [])
                if _os.environ.get("SFA_CLOSE_DEBUG"):
                    print(f"piece: {unit}: plan slots={len(slots) if slots else 0}", flush=True)
                if slots and time.time() - t0 < budget_s - 5:
                    axes.append("piece")
                    att = BP.try_plan(unit, slots, 5, best_recipe.get("compiler"),
                                      FS._norm_flags(best_recipe.get("flags")), "true")
                    for res in (att.get("results") or []):
                        if time.time() - t0 > budget_s:
                            break
                        src2 = res.get("source")
                        if not src2 or not Path(src2).is_file():
                            continue
                        trials += 1
                        got = _measure(unit, src2, best_recipe.get("compiler"),
                                       best_recipe.get("flags"))
                        if _better(got, best):
                            best, best_src = got, src2
                        if got.get("installable"):
                            if _prove(unit, src2, best_recipe):
                                closed = True
                                best_src, best = src2, got
                            else:
                                demoted = True
                            break
            except Exception as exc:  # noqa: BLE001 - a piece plan must never end the attempt
                if _os.environ.get("SFA_CLOSE_DEBUG"):
                    print(f"piece: {unit}: {type(exc).__name__}: {exc}", flush=True)
        cost = round(time.time() - t0, 1)
        # Attach any runtime evidence a probe recorded: an argument's format string or a
        # struct dump is the one thing the bytes cannot show, and it is what a lane needs to
        # finish an interface residual this stage could not.
        runtime_note = ""
        try:
            import factory_runtime as FR  # noqa: PLC0415
            ev = FR.evidence(unit)
            if ev:
                for slot, key in (("r3", "r3_mem"), ("r4", "r4_mem")):
                    text = (ev.get(key) or "")
                    if "|" in text:
                        runtime_note += f" runtime {slot}='{text.split('|')[1][:40]}'"
        except Exception:  # noqa: BLE001 - evidence is optional
            runtime_note = ""
        if not closed and best_src:
            # Keep the improvement, but as a BARE row: the next pass must not inherit a chain's
            # score. The wall row says which axes were spent, so a lane or a later pass does
            # not repeat them blindly.
            con = sqlite3.connect(DB, timeout=30)
            try:
                _record(con, wave, unit, best_src, best_recipe or {}, best or {}, cost,
                        "close attempt: " + ",".join(axes))
                con.execute(
                    "INSERT OR REPLACE INTO source_wall_handoff(unit, wall_class, wave, ts, "
                    "seq_exact, residual_blocks, built_sha1, compiler, flags, lever) "
                    "VALUES (?,?,?,?,?,?,?,?,?,?)",
                    (unit, "close-attempt-exhausted", wave, time.time(),
                     (best or {}).get("seq_exact"), (best or {}).get("residual_blocks"),
                     (best or {}).get("sha1") or "",
                     (best_recipe or {}).get("compiler") or "",
                     " ".join(FS._norm_flags((best_recipe or {}).get("flags"))),
                     ("spent: " + ",".join(axes) +
                      (" |" + runtime_note if runtime_note else "") + " | " +
                      "; ".join((best or {}).get("not_installable") or [])[:220])))
                con.commit()
            except sqlite3.Error:
                pass
            finally:
                con.close()
    improved = bool(best and _better(best, base_row))
    return {"unit": unit, "closed": closed, "demoted": demoted, "improved": improved,
            "trials": trials, "cost_s": cost, "axes": axes,
            "best": {"size_equal": (best or {}).get("size_equal"),
                     "seq": (best or {}).get("seq_exact"),
                     "folded": (best or {}).get("folded_exact")}}


# ------------------------------------------------------------------ parallel measurement
#
# One compile is 0.2-1.5 s and a 60 s budget spends all of it serially: measured 40-260 trials
# per unit. The machine has cores idle during that, so a batch of variants is compiled in
# parallel and the results are consumed IN ORDER (the first exact body still wins, and the
# improvement ordering is unchanged). prepare_candidate stages each call in its own temp dir,
# so concurrent calls do not share state; the install lock is still honoured per call.
_MEASURE_CACHE: dict[tuple, dict] = {}


def _cache_key(unit: str, path: str, compiler, flags) -> tuple:
    try:
        st = Path(path).stat()
        stamp = (st.st_size, int(st.st_mtime))
    except OSError:
        stamp = (0, 0)
    return (unit, Path(path).name, stamp, str(compiler),
            " ".join(FS._norm_flags(flags)))


def _measure_cached(unit: str, src: str, compiler, flags) -> dict:
    key = _cache_key(unit, src, compiler, flags)
    got = _MEASURE_CACHE.get(key)
    if got is None:
        got = _measure(unit, src, compiler, flags)
        _MEASURE_CACHE[key] = got
    return got


def _measure_many(unit: str, jobs: list[tuple[str, object, object]], workers: int = 6) -> list[dict]:
    """Compile a batch of (src, compiler, flags) cells concurrently, results in order."""
    from concurrent.futures import ThreadPoolExecutor  # noqa: PLC0415
    if len(jobs) <= 1:
        return [_measure_cached(unit, s, c, f) for s, c, f in jobs]
    with ThreadPoolExecutor(max_workers=min(workers, len(jobs))) as pool:
        futures = [pool.submit(_measure_cached, unit, s, c, f) for s, c, f in jobs]
        return [fut.result() for fut in futures]


VARIANT_SCHEMA = """
CREATE TABLE IF NOT EXISTS unit_variant_seen(
  unit TEXT, sha1 TEXT, recipe TEXT, ts REAL, PRIMARY KEY(unit, sha1, recipe))
"""


def _recipe_key(compiler, flags) -> str:
    return f"{compiler or ''}|{' '.join(FS._norm_flags(flags))}"


def _seen_load(unit: str, recipe: str) -> set[str]:
    """Variant hashes this unit already compiled under this recipe.

    A pass regenerates the same declaration/spelling/line variants every time, so pass 2+ was
    paying to recompile bodies whose verdict was already known. Loaded per unit (one query) and
    written back in one batch at the end, so the hot loop never touches the database.
    """
    try:
        import factory_db as FDB  # noqa: PLC0415
        con = FDB.connect()
        rows = con.execute("SELECT sha1 FROM unit_variant_seen WHERE unit=? AND recipe=?",
                           (unit, recipe)).fetchall()
        con.close()
        return {r[0] for r in rows}
    except sqlite3.Error:
        return set()


def _seen_save(unit: str, recipe: str, shas: list[str]) -> None:
    if not shas:
        return
    try:
        import factory_db as FDB  # noqa: PLC0415
        con = FDB.connect()
        now = time.time()
        con.executemany(
            "INSERT OR IGNORE INTO unit_variant_seen(unit, sha1, recipe, ts) VALUES (?,?,?,?)",
            [(unit, sha, recipe, now) for sha in shas])
        con.commit()
        con.close()
    except sqlite3.Error:
        pass


def _prove(unit: str, src: str, recipe: dict) -> bool:
    import factory_proof as FP  # noqa: PLC0415
    got = FP.handoff(unit, src, recipe.get("compiler"), FS._norm_flags(recipe.get("flags")),
                     None, "factory_close")
    return bool(got.get("ok"))


def sweep(limit: int, budget_s: float, shuffled: bool, seed: int | None = None) -> dict:
    con = sqlite3.connect(DB, timeout=60)
    con.row_factory = sqlite3.Row
    rows = con.execute(
        "SELECT module || ':' || name unit FROM unit WHERE status='asm'").fetchall()
    con.close()
    units = [r["unit"] for r in rows]
    if shuffled:
        rnd = random.Random(seed)
        rnd.shuffle(units)
    done = []
    for unit in units[:limit]:
        res = close_unit(unit, budget_s)
        done.append(res)
        print(json.dumps(res), flush=True)
    return {"units": len(done),
            "closed": [d["unit"] for d in done if d.get("closed")],
            "improved": [d["unit"] for d in done
                         if not d.get("closed") and d.get("best", {}).get("folded")],
            "cost_s": round(sum(d.get("cost_s") or 0 for d in done), 1)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit")
    ap.add_argument("--sweep", action="store_true")
    ap.add_argument("--limit", type=int, default=8)
    ap.add_argument("--budget", type=float, default=60.0,
                    help="seconds to spend trying to CLOSE one unit before moving on")
    ap.add_argument("--shuffled", action="store_true")
    ap.add_argument("--seed", type=int)
    a = ap.parse_args(argv)
    if a.sweep:
        print(json.dumps(sweep(a.limit, a.budget, a.shuffled, a.seed), indent=1))
    elif a.unit:
        print(json.dumps(close_unit(a.unit, a.budget), indent=1))
    else:
        ap.print_help()
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
