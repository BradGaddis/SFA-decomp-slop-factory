"""Measure `insdel_to_fixpoint` on size-equal / multiset-unequal bodies.

The factory's fixpoint rung is gated on `not body["size_equal"]`, so the population it is
written for - a body of retail's LENGTH whose instruction multiset has words to trade - has
never run it. This probe runs the recorded fixpoint spec on the seven bodies that pass
auto59_195014 spent its post CPU on and reports the measured tuple before/after.
"""
import os
import sqlite3
import sys

sys.path.insert(0, "tools")
sys.path.insert(0, "tools/mcp")
os.environ["SFA_NO_RECORD"] = "1"

import cand_search as CS  # noqa: E402
from handlers import protofast as PF  # noqa: E402

UNITS = [
    "m0:fn_4_16C",
    "m9:fn_12_DEE4",
    "main:fn_8016F9D4",
    "main:auto_fn_801096AC_text",
    "main:auto_fn_800A1460_text",
    "main:auto_fn_80088B00_text",
    "main:fn_8015E050",
]

SPECS = {
    "fixpoint": "insdel_to_fixpoint,reg_copy,order_adopt,reloc_adopt_equal",
    "insdel_pair": "insdel_word",
    "fixpoint_plain": "insdel_to_fixpoint",
}

conn = sqlite3.connect("file:scratch/data/project.db?mode=ro", uri=True)
conn.row_factory = sqlite3.Row

for unit in UNITS:
    row = conn.execute(
        "SELECT path, compiler, flags, seq_exact, multiset_equal FROM candidate "
        "WHERE unit=? ORDER BY ts DESC LIMIT 1", (unit,)).fetchone()
    if not row or not row["path"]:
        print(f"{unit}: no body")
        continue
    src = row["path"]
    if not os.path.isabs(src):
        src = os.path.join(os.getcwd(), src)
    comp = row["compiler"]
    flags = (row["flags"] or "").split() or None
    before = CS.measure(unit, src, comp, flags, "")
    def _fmt(r):
        return (f"seq={r.get('seq_exact')} me={r.get('multiset_equal')} "
                f"se={r.get('size_equal')} blocks={r.get('residual_blocks')} "
                f"keys={sorted(k for k in r if 'seq' in k or 'pct' in k)}")
    print(f"\n{unit}  before {_fmt(before)}")
    for name, spec in SPECS.items():
        try:
            ch = PF.post_chain(unit, src, fixes=[spec], order="explicit",
                               compiler=comp, flags=flags)
        except Exception as exc:  # noqa: BLE001
            print(f"  {name:14s} ERROR {type(exc).__name__}: {exc}")
            continue
        print(f"  {name:14s} ok={ch.get('after_ok')} pct={ch.get('after_pct')} "
              f"steps={len(ch.get('applied') or [])}")
        if ch.get("command"):
            after = CS.measure(unit, src, comp, flags, ch["command"])
            print(f"  {name:14s} after {_fmt(after)}")
