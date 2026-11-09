#!/usr/bin/env python3
"""Callee/arity almanac: what this unit's signature is, and how it calls what it calls.

WHY THIS EXISTS
---------------
A hand lift has to answer three questions before a line of C is written: how many
arguments does this function take, what does each call site pass, and does the callee
return anything. The project measured all of it -- `relift_sig` has a row for every open
unit (2,354 of them) and `relift_call` has 25,493 call edges -- and no MCP tool read
either table, so lanes scanned the disassembly per target or guessed.

`callee_signature` answers the caller side for ONE target at a time; this answers the whole
unit in one call and adds the reverse lookup (who else calls this callee, with what arity),
which is how an unknown prototype is inferred.

    python3 tools/lift_context.py m9:fn_12_156AC
    python3 tools/lift_context.py --callers fn_80121C0C
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"


def connect() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=60)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=60000")
    return con


def _split(key: str) -> tuple[str, str]:
    module, _, name = key.partition(":")
    return (module, name) if name else ("main", module)


def _function_row(con: sqlite3.Connection, callee: str) -> dict | None:
    row = con.execute(
        "SELECT module, unit, name, address, size, kind, status, match_pct "
        "FROM function WHERE name=? ORDER BY size DESC LIMIT 1", (callee,)).fetchone()
    return dict(row) if row else None


def _derive_signature(unit: str) -> dict:
    """Argument registers read before they are written, from the retail .text itself.

    `relift_sig` is a lift-time record and can be a defaulted row (gpr 0 / calls 0) for a
    unit whose lift failed. A lane was handed exactly that for mbg0:fn_19_1088, a function
    that reads r3/r4/r5/r7 and returns a u32. This derivation is cheap and uses the same
    register-effects model the scheduler fixer relies on.
    """
    import match as M  # noqa: PLC0415
    import w_sched_swap as S  # noqa: PLC0415
    module, name = _split(unit)
    retail = M.unit_paths(module, name)["retail"]
    text = (M.section_bytes(retail) or {}).get(".text") or b""
    if not text:
        return {}
    seen: set[str] = set()
    args_gpr: list[str] = []
    args_fpr: list[str] = []
    calls = 0
    for i in range(0, len(text) - 3, 4):
        w = int.from_bytes(text[i:i + 4], "big")
        if (w >> 26) == 18 and (w & 1):
            calls += 1
        try:
            reads, writes, _mem, _opaque = S.effects(w)
        except Exception:  # noqa: BLE001 - an unmodelled word is not fatal here
            continue
        for reg in sorted(reads, key=lambda r: int(r[1:]) if r[1:].isdigit() else 0):
            if reg in seen:
                continue
            if reg.startswith("f"):
                num = int(reg[1:])
                if 1 <= num <= 13 and reg not in args_fpr:
                    args_fpr.append(reg)
            else:
                num = int(reg[1:]) if reg[1:].isdigit() else 0
                if 3 <= num <= 10 and reg not in args_gpr:
                    args_gpr.append(reg)
        seen |= writes
    return {"gpr_registers": args_gpr, "fpr_registers": args_fpr, "gpr": len(args_gpr),
            "fpr": len(args_fpr), "calls": calls,
            "source": "derived from retail .text (read-before-write)"}


def context(unit: str, callers_limit: int = 6) -> dict:
    """The unit's own signature, every call it makes, and the evidence behind each arity."""
    module, name = _split(unit)
    full = f"{module}:{name}"
    con = connect()
    try:
        sig = con.execute("SELECT * FROM relift_sig WHERE unit=?", (full,)).fetchone()
        if sig is None:
            sig = con.execute("SELECT * FROM relift_sig WHERE stem=? ORDER BY ts DESC LIMIT 1",
                              (name,)).fetchone()
        calls = [dict(r) for r in con.execute(
            "SELECT callee, gpr, fpr, varargs, ret FROM relift_call WHERE caller=? "
            "ORDER BY gpr DESC, callee", (full,))]
        phantom = [dict(r) for r in con.execute(
            "SELECT callee, arity, positions, regs, evidence FROM phantom_arg WHERE unit=? "
            "ORDER BY arity DESC LIMIT 20", (name,))]
        for call in calls:
            target = _function_row(con, call["callee"])
            call["target"] = ({k: target[k] for k in ("unit", "status", "size", "kind")}
                              if target else None)
            audit = next((p for p in phantom if p["callee"] == call["callee"]), None)
            call["audit"] = audit
            call["agrees"] = (None if not audit else
                              (int(audit["arity"]) == int(call["gpr"]) +
                               (1 if call["varargs"] else 0)))
            rows = con.execute(
                "SELECT caller, gpr, varargs, ret FROM relift_call WHERE callee=? LIMIT ?",
                (call["callee"], callers_limit)).fetchall()
            call["callers"] = [dict(r) for r in rows]
            call["caller_count"] = con.execute(
                "SELECT COUNT(*) FROM relift_call WHERE callee=?", (call["callee"],)).fetchone()[0]
    finally:
        con.close()
    derived = _derive_signature(full)
    out = {
        "unit": full,
        "signature": ({k: sig[k] for k in ("gpr", "fpr", "stack", "varargs", "ret", "calls",
                                           "insns", "unset")} if sig else None),
        "derived_signature": derived,
        "signature_agrees": (None if not sig or not derived else
                             (int(sig["gpr"]) == derived["gpr"]
                              and int(sig["fpr"]) == derived["fpr"])),
        "calls": calls,
        "call_count": len(calls),
        "phantoms": phantom,
        "advice": [],
    }
    sig = out["signature"]
    if out["signature_agrees"] is False:
        out["advice"].append(
            f"the stored relift_sig says {sig['gpr']} integer / {sig['fpr']} float argument(s) "
            f"but the retail body reads {derived['gpr']} / {derived['fpr']} - trust the "
            f"derived registers and treat the stored row as a failed lift")
    if sig is None:
        out["advice"].append("no relift_sig row: run tools/relift.py to populate the "
                             "signature and call inventory")
    else:
        args = sig["gpr"] + sig["fpr"]
        out["advice"].append(
            f"declare it with {sig['gpr']} integer and {sig['fpr']} float argument(s)"
            + (", variadic" if sig["varargs"] else "")
            + f", returning {sig['ret']}; stack args: {sig['stack']}")
    disagreed = [c["callee"] for c in calls if c.get("agrees") is False]
    if disagreed:
        out["advice"].append(f"arity audit disagrees with the lifted call for: "
                            f"{', '.join(disagreed[:6])} - check the argument registers "
                            f"before writing the call")
    unset = [c["callee"] for c in calls if c.get("target")
             and c["target"]["status"] != "matched"]
    if unset:
        out["advice"].append(f"{len(unset)} callee(s) are not matched yet; their arity here "
                             f"is evidence for their own lift")
    return out


def callers(callee: str, limit: int = 40) -> dict:
    """Who calls this callee, with the argument-register count and return type of each site."""
    name = callee.partition(":")[2] or callee
    con = connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT caller, gpr, fpr, varargs, ret FROM relift_call WHERE callee=? "
            "ORDER BY gpr DESC LIMIT ?", (name, max(1, limit)))]
        target = _function_row(con, name)
        arities: dict[int, int] = {}
        for row in rows:
            n = int(row["gpr"]) + (1 if row["varargs"] else 0)
            arities[n] = arities.get(n, 0) + 1
    finally:
        con.close()
    return {"callee": name, "callers": rows, "count": len(rows),
            "arity_histogram": {str(k): v for k, v in sorted(arities.items())},
            "target": target,
            "advice": ("the most common arity is the best prototype evidence; a caller with "
                       "more argument registers than the rest is the one that revealed a "
                       "dropped argument" if rows else "no lifted caller measured")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("--callers")
    ap.add_argument("--limit", type=int, default=40)
    a = ap.parse_args(argv)
    if a.callers:
        out = callers(a.callers, a.limit)
    elif a.unit:
        out = context(a.unit)
    else:
        ap.error("need a unit or --callers")
    print(json.dumps(out, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
