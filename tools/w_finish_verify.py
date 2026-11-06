#!/usr/bin/env python3
"""Verify candidate bodies at the install bar and emit a submit manifest.

`unit_sections.one()` is the only verdict that counts, so this tool *calls it* rather than
re-implementing any part of it: no second truth, no drift. What it adds is the two things a
wave needs around that call:

  * it feeds the recipe the measurement actually used (`prepare_candidate` can and does
    retry with `-Cpp_exceptions on`), because a manifest that omits the recipe is refused by
    `integrate.py --submit` and, worse, a manifest that carries the *wrong* recipe installs a
    body nobody measured;
  * it records every verdict in `w_finish_ledger`, so the next wave asks the database which
    residual class a unit died with instead of re-deriving it.

    python3 tools/w_finish_verify.py --from-measure --max-bad 12 --emit scratch/work/w_finish/manifest.json
    python3 tools/w_finish_verify.py --unit main:fn_8017D290 --recipe "GC/2.6|-O4,p"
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

import unit_sections as US  # noqa: E402
import w_finish_screen as S  # noqa: E402


def verify(unit: str, src: Path, compiler: str, flags: str) -> tuple[bool, str, str]:
    """Run the install bar. Returns (installable, message, recipe used)."""
    built: list = []
    try:
        rc = US.one(unit, str(src), compiler, S.split_flags(flags), "", built)
    except Exception as exc:  # noqa: BLE001 - a crashed measurement is a red verdict, named
        return False, f"measurement failed: {exc}", f"{compiler} {flags}"
    used = f"{compiler} {flags}"
    if built:
        b = built[0]
        used = f"{b.get('compiler') or compiler} {' '.join(b.get('flags') or S.split_flags(flags))}"
    return rc == 0, ("exact" if rc == 0 else "rejected"), used


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--recipe", default="", help="compiler|flags override")
    ap.add_argument("--max-bad", type=int, default=0)
    ap.add_argument("--from-measure", action="store_true")
    ap.add_argument("--emit", default="")
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)

    c = S.conn()
    rows = []
    if a.unit:
        for u in a.unit:
            mod, _, name = u.rpartition(":")
            r = c.execute(
                "select unit, compiler, flags, pct, bad from w_finish_measure where unit=? "
                "order by bad asc, pct desc limit 1", (u,)).fetchone()
            if not r:
                print(f"{u}: no measurement", file=sys.stderr)
                continue
            rows.append(r)
    else:
        # Best measured cell per unit, only cells whose residual is small enough that a
        # verdict is plausible. `bad` is the word count, so this is a filter, not a promise.
        rows = c.execute(
            "select unit, compiler, flags, max(pct), min(bad) from w_finish_measure "
            "group by unit having min(bad) <= ? order by min(bad) asc, max(pct) desc",
            (a.max_bad,)).fetchall()
    if a.limit:
        rows = rows[:a.limit]

    entries, exact = [], []
    for unit, comp, flags, pct, bad in rows:
        mod, _, name = unit.rpartition(":")
        suffix = c.execute("select suffix from w_cand_src where unit=? order by pct desc",
                           (unit,)).fetchone()
        src = S.SRC / (name + ((suffix[0] if suffix else ".c") or ".c"))
        if not src.is_file():
            print(f"{unit}: missing source {src}", file=sys.stderr)
            continue
        ok, msg, used = verify(unit, src, comp, flags)
        comp_used, _, flag_used = used.partition(" ")
        c.execute("insert into w_finish_ledger(unit,bytes,pct_before,pct_after,compiler,flags,"
                  "verdict,note,ts) values(?,?,?,?,?,?,?,?,?)",
                  (unit, 0, pct, pct, comp_used, flag_used, msg,
                   f"bad={bad} {comp} {flags}", time.time()))
        c.commit()
        print(f"{unit:38s} bad={bad:3d} {'EXACT' if ok else 'reject'} {used}")
        if ok:
            exact.append(unit)
            entries.append({"unit": unit, "src": str(src), "compiler": comp_used,
                            "flags": S.split_flags(flag_used)})

    print(f"\n{len(exact)}/{len(rows)} installable")
    if a.emit and entries:
        Path(a.emit).parent.mkdir(parents=True, exist_ok=True)
        Path(a.emit).write_text(json.dumps(entries, indent=1))
        print(f"wrote {len(entries)} entries to {a.emit}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
