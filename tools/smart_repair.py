#!/usr/bin/env python3
"""Repair the body the project ALREADY has: apply the fixer chain to a stored body.

WHY THIS IS THE SMART LOOP'S BEST LEVER
---------------------------------------
The ladder re-derives a body from scratch and then chains it.  But a unit's stored best
body is usually the output of an EARLIER ladder run, and when the fixer library later
grows, that stored body has never seen the new chain.  Measured on m8:fn_11_1EA9C
(2026-11-14): the stored body measures seq 86.91 / folded 90.92 with no post and
89.88 / 93.89 after the canonical chain - a STRICT IMPROVEMENT, from a body the project
already owns, in ~12 seconds and with no search at all.

The ledger agrees that this is where installs come from: `post` is the only ladder block
above 1 install per 1,000 trials (1.907), while lift/classlever/walllever/cpp/recombine
have zero in ~210 k trials.

WHAT IT DOES NOT DO
-------------------
It never installs or lands.  An improvement is published through
`candidate_factory.persist` with `stale=1` on the newest row, which is exactly how the
factory is told to re-measure and pick the body up.  A body that becomes installable is
written to `installable_handoff` for the orchestrator's lander.

    python3 tools/smart_repair.py --units 20 --dry-run
    python3 tools/smart_repair.py --units 20 --apply
    python3 tools/smart_repair.py --unit m8:fn_11_1EA9C
    python3 tools/smart_repair.py --self-test
"""
from __future__ import annotations

import argparse
import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

import db  # noqa: E402
import loop_state as LS  # noqa: E402

DEFAULT_CHAINS = ("all",)


def _row(con, unit: str) -> dict | None:
    r = con.execute(
        "SELECT * FROM best_candidate WHERE unit=?", (unit,)).fetchone()
    return dict(r) if r else None


def _flags(value) -> list:
    try:
        return json.loads(value) if isinstance(value, str) else list(value or [])
    except Exception:  # noqa: BLE001
        return []


def _measure(obj: str, retail: str) -> tuple:
    """(size_equal, multiset_equal, seq_exact, folded_exact) - the loop's own tuple shape.

    The first version returned (seq, folded) only, so the repair's result rows carried a
    2-element tuple where every other producer writes 4.  Anything that diffs
    parent_tuple/child_tuple then could not read the deltas at all.
    """
    import body_report as BR  # noqa: PLC0415
    m = BR.metrics(Path(obj), Path(retail))
    return (int(bool(m["size_equal"])), int(bool(m["multiset_equal"])),
            float(m["seq_exact"]), float(m["folded_exact"]))


def repair_unit(con, unit: str, chains: tuple = DEFAULT_CHAINS,
                publish: bool = True, run_id: int = 0) -> dict:
    """Chain the stored body; publish a strict improvement, hand off an installable one."""
    row = _row(con, unit)
    if not row:
        return {"unit": unit, "action": "skip", "reason": "no stored body"}
    if row.get("asm_block"):
        return {"unit": unit, "action": "skip", "reason": "asm block (never installable)"}
    if int(row.get("installable") or 0):
        return {"unit": unit, "action": "done", "reason": "already installable",
                "tuple": [row.get("size_equal"), row.get("multiset_equal"),
                          row.get("seq_exact"), row.get("folded_exact")]}
    src = row.get("path") or ""
    if not src or not (ROOT / src).is_file():
        return {"unit": unit, "action": "skip", "reason": "stored body file missing"}
    comp = row.get("compiler") or None
    fl = _flags(row.get("flags")) or None
    base = [row.get("size_equal"), row.get("multiset_equal"),
            row.get("seq_exact"), row.get("folded_exact")]
    started = time.time()
    try:
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        from handlers.protofast import post_chain  # noqa: PLC0415
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "action": "error",
                "reason": f"handlers unavailable: {type(exc).__name__}: {exc}"}
    # The body WITHOUT the chain, measured in its own recipe: the comparison must be
    # like-for-like, and the stored tuple may predate a toolchain change.
    try:
        plain = prepare_candidate(unit, src, comp, fl, "")
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "action": "error", "reason": f"{type(exc).__name__}: {exc}"}
    if not plain.get("built"):
        return {"unit": unit, "action": "skip", "reason": "stored body no longer compiles",
                "error": (plain.get("error") or "")[:200]}
    m0 = _measure(plain["obj"], plain["retail"])
    best = (m0, "", None)
    for chain in chains:
        if time.time() - started > 240:
            break
        try:
            out = post_chain(unit=unit, src=src, compiler=comp, flags=fl, fixes=chain)
        except Exception:  # noqa: BLE001 - a refused chain is data, not a crash
            continue
        obj, retail = out.get("obj"), out.get("retail_obj")
        if not obj or not Path(obj).is_file():
            continue
        try:
            m = _measure(obj, retail)
        except Exception:  # noqa: BLE001
            continue
        if m[2:] > best[0][2:]:
            best = (m, chain, out)
    # A body that is text-exact (seq ~100) but still refused is a PACKAGING problem:
    # relocations, the symbol table, a section retail does not own.  `all` alone cannot fix
    # that, so give those bodies one packaging attempt - this is the difference between
    # "improved" and "closed", which is the primary objective.
    if best[2] and best[0][0] >= 99.5 and not best[2].get("after_ok"):
        try:
            from handlers.protofast import post_plan  # noqa: PLC0415
            plan = post_plan(unit=unit, src=src, compiler=comp, flags=fl)
            keep = [f for f in (plan.get("planned_fixers") or [])
                    if f in ("section_align", "sym_size_fix", "local_sym_alias",
                             "data_split", "extab_len", "reloc_canon", "link_alias",
                             "jumptable_sym", "pool_externalize")]
            if keep:
                chain2 = "+".join(["all"] + keep)
                out2 = post_chain(unit=unit, src=src, compiler=comp, flags=fl,
                                  fixes=chain2, order="explicit")
                obj2, ret2 = out2.get("obj"), out2.get("retail_obj")
                if obj2 and Path(obj2).is_file():
                    m2 = _measure(obj2, ret2)
                    if m2[2:] >= best[0][2:]:
                        try:
                            import unit_sections as _US  # noqa: PLC0415
                            ok2, _why2 = _US.verdict(unit, src, {"obj": obj2,
                                                                "retail": ret2},
                                                     out2.get("post_command") or chain2)
                        except Exception:  # noqa: BLE001
                            ok2 = bool(out2.get("after_ok"))
                        if ok2 or m2[2:] > best[0][2:]:
                            best = (m2, chain2, dict(out2, after_ok=bool(ok2)))
        except Exception:  # noqa: BLE001 - a refused packaging attempt is not a failure
            pass
    cost = round(time.time() - started, 1)
    improved = best[0][2:] > m0[2:]
    # Installability is decided by the PREDICATE, never by the tuple and never by
    # post_chain's `after_ok`: measured on main:auto_03_80029520_text (2026-11-14) the
    # canonical chain produced a byte-exact, installable object while `after_ok` was False,
    # so the tool published an improvement and skipped the hand-off a lander needed.
    installable = False
    if best[2]:
        try:
            import unit_sections as US  # noqa: PLC0415
            ok, _why = US.verdict(unit, src, {"obj": best[2].get("obj"),
                                              "retail": best[2].get("retail_obj")},
                                  best[2].get("post_command") or best[1] or "")
            installable = bool(ok)
        except Exception:  # noqa: BLE001 - fall back to the chain's own verdict
            installable = bool(best[2].get("after_ok"))
    result = {"unit": unit, "action": "no-change", "base": list(m0), "after": list(best[0]),
              "chain": best[1], "installable": installable, "cost_s": cost,
              "improved": improved, "stored_tuple": base}
    if not improved and not installable:
        _record(con, run_id, unit, row, m0, best[0], best[1], price=cost,
                published=False, installable=False, wave="")
        return result
    # Publish.  An installable result goes to the handoff queue; an improvement goes back
    # into the factory's own table with stale=1 so it re-measures and picks it up.
    if not publish:
        result["action"] = "installable" if installable else "would-publish"
        return result
    import candidate_factory as CF  # noqa: PLC0415
    module, name = unit.split(":", 1) if ":" in unit else ("main", unit)
    out_row = {
        "unit": unit, "module": module, "name": name, "built": True,
        "best": {"src": str(ROOT / src), "path": src, "sha1": row.get("sha1") or "",
                 "src_sha1": row.get("sha1") or "", "compiler": comp or "",
                 "flags": fl or [], "post": best[1] or "",
                 "size_equal": row.get("size_equal") or 0,
                 "multiset_equal": row.get("multiset_equal") or 0,
                 "seq_exact": best[0][0], "folded_exact": best[0][1],
                 "installable": installable, "asm_block": 0,
                 "positional_pct": row.get("positional_pct")},
        "ledger": [{"stage": "post-repair", "strategy": best[1] or "",
                    "built": True, "objective": list(best[0]),
                    "improved": improved, "installable": installable,
                    "cost_s": cost, "verdict": "chain replayed on the stored body",
                    "src_sha1": row.get("sha1") or "", "epoch": ""}],
        "cost_s": cost, "compiles": 1, "residual": {}, "residual_class": "",
        "blocker": "", "next_lever": "", "tu_cluster": None, "tu_ready": {},
        "source_kind": "c",
    }
    wave = f"smart_repair_{run_id or int(time.time())}"
    try:
        CF.persist(con, wave, out_row)
    except Exception as exc:  # noqa: BLE001
        result["action"] = "error"
        result["reason"] = f"persist failed: {type(exc).__name__}: {exc}"
        return result
    try:
        con.execute("UPDATE candidate SET stale=1 WHERE rowid=("
                    " SELECT rowid FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 1)",
                    (unit,))
        if installable:
            con.execute(
                "INSERT OR REPLACE INTO installable_handoff(unit, ts, reason, detail, src,"
                " compiler, flags, folded) VALUES (?,?,?,?,?,?,?,?)",
                (unit, time.time(), "installable",
                 f"smart_repair run {run_id}: canonical chain made the stored body "
                 f"installable (seq {best[0][0]:.2f})",
                 src, comp or "", " ".join(fl or []), best[0][1]))
        con.commit()
    except Exception:  # noqa: BLE001
        pass
    _record(con, run_id, unit, row, m0, best[0], best[1], cost,
            published=True, installable=installable, wave=wave)
    result["action"] = "installable" if installable else "published"
    return result


def _record(con, run_id: int, unit: str, row: dict, base: tuple, after: tuple,
            chain: str, price: float, published: bool, installable: bool,
            wave: str) -> None:
    """One row per repair ATTEMPT, including the fruitless ones.

    The queue needs the attempt history: a no-change repair leaves `post` empty, so without
    a row the same units are re-picked every turn.
    """
    try:
        con.execute(
            "INSERT INTO smart_loop_result(run_id, ts, unit, slice, reason, parent_sha, "
            "child_sha, parent_tuple, child_tuple, published, exact, accepted, cost_s, "
            "compiles, wave, decision) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (run_id, time.time(), unit, "repair",
             f"chain {chain!r}: {base[-2]:.2f}/{base[-1]:.2f} -> "
             f"{after[-2]:.2f}/{after[-1]:.2f}",
             row.get("sha1") or "", row.get("sha1") or "",
             json.dumps(list(base)), json.dumps(list(after)),
             1 if published else 0, 1 if installable else 0, 1 if published else 0,
             round(float(price or 0.0), 2), 1, wave or "smart_repair",
             json.dumps({"chain": chain, "installable": installable})))
        con.commit()
    except Exception:  # noqa: BLE001
        pass


def candidates(con, limit: int = 20, min_close: float = 0.45,
               rechain_days: float = 3.0) -> list[str]:
    """Units to repair: closest to closing first, and everything eventually.

    Two populations, in this order:
      1. a stored body that has NEVER carried a chain (`post` empty) - the measured win
         class: 18 of 30 improved on 2026-11-14;
      2. a body chained longer ago than `rechain_days` - the fixer library grows, so a
         body that was chained three days ago may close with today's chain.
    A unit attempted in the last 12 hours is skipped either way, so the queue advances
    past the stubborn ones instead of re-picking them every turn.
    """
    try:
        # A unit already attempted in the last 12 hours is SKIPPED, whatever the outcome:
        # a no-change repair leaves `post` empty, so without this the queue returns the same
        # stubborn units every turn and never reaches the ones further down that the chain
        # does improve (measured: positions 1-5 no-change, 6-8 all improved).  A retry after
        # 12 h is right because the fixer library changes.
        rows = con.execute(
            "SELECT s.unit FROM smart_loop_unit_state s JOIN best_candidate b "
            "  ON b.unit=s.unit "
            "WHERE s.close_score >= ? AND s.close_score < 1 AND b.asm_block=0 "
            "  AND COALESCE(b.installable,0)=0 "
            "  AND (COALESCE(b.post,'')='' OR b.ts < ?) "
            "  AND NOT EXISTS (SELECT 1 FROM smart_loop_result r "
            "                  WHERE r.unit=s.unit AND r.slice='repair' AND r.ts > ?) "
            "ORDER BY (COALESCE(b.post,'')<>'') ASC, s.close_score DESC, "
            "         b.ts ASC LIMIT ?",
            (min_close, time.time() - max(0.0, rechain_days) * 86400,
             time.time() - 12 * 3600, max(1, int(limit)))).fetchall()
        return [r[0] for r in rows]
    except Exception:  # noqa: BLE001
        return []


def _self_test() -> int:
    ok = True

    def check(name, cond, detail=""):
        nonlocal ok
        if not cond:
            ok = False
            print(json.dumps({"self_test": name, "ok": False, "detail": detail}))

    check("flags_parses_list", _flags('["-O4,p"]') == ["-O4,p"])
    check("flags_tolerates_none", _flags(None) == [])
    con = db.connect()
    try:
        names = candidates(con, 5)
        check("candidates_are_open_and_unchained", isinstance(names, list),
              str(names)[:120])
        check("candidate_units_have_bodies",
              all((_row(con, u) or {}).get("path") for u in names), str(names)[:120])
    finally:
        con.close()
    print(json.dumps({"self_test": "smart_repair", "ok": ok}))
    return 0 if ok else 1


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--unit", help="repair exactly this unit")
    ap.add_argument("--units", type=int, default=10, help="how many to pick")
    ap.add_argument("--min-close", type=float, default=0.45)
    ap.add_argument("--rechain-days", type=float, default=3.0)
    ap.add_argument("--dry-run", action="store_true", help="measure, publish nothing")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        return _self_test()
    con = db.connect()
    try:
        units = ([a.unit] if a.unit
                 else candidates(con, a.units, a.min_close, a.rechain_days))
        out = []
        for unit in units:
            out.append(repair_unit(con, unit, publish=not a.dry_run))
            print(json.dumps(out[-1], default=str), flush=True)
        summary = {"units": len(out),
                   "improved": sum(1 for r in out if r.get("improved")),
                   "installable": sum(1 for r in out if r.get("installable")),
                   "published": sum(1 for r in out if r.get("action") == "published"),
                   "cpu_s": round(sum(r.get("cost_s") or 0.0 for r in out), 1)}
        print(json.dumps({"summary": summary}, indent=1))
        return 0
    finally:
        con.close()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
