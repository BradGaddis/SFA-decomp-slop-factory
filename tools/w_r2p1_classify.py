#!/usr/bin/env python3
"""Split a wave's residual into 'semantic' and 'allocator' walls by mnemonic sequence.

A body whose mnemonic stream equals retail's is blocked on register homes, which no source
rewrite has moved; a body whose mnemonic stream differs is blocked on what the C says, which
is fixable. Sorting a slice that way is what tells a lane where the next close is.

    python3 tools/w_r2p1_classify.py --min 20
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import insn_diff as D  # noqa: E402
import match as M  # noqa: E402
import w_r2p1_harvest as H  # noqa: E402


def mnems(obj: Path) -> list[str]:
    code = M.section_bytes(obj).get(".text", b"")
    return [i.mnemonic for i in D.Cs(D.CS_ARCH_PPC, D.CS_MODE_32 | D.CS_MODE_BIG_ENDIAN)
            .disasm(code, 0)]


def lcs(a: list[str], b: list[str]) -> int:
    # cheap: longest common subsequence on mnemonic names
    if not a or not b:
        return 0
    prev = [0] * (len(b) + 1)
    for x in a:
        cur = [0]
        for j, y in enumerate(b, 1):
            cur.append(prev[j - 1] + 1 if x == y else max(prev[j], cur[j - 1]))
        prev = cur
    return prev[-1]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min", type=float, default=20.0)
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--all", action="store_true")
    a = ap.parse_args(argv)
    sc = H.db()
    rows = sc.execute("select unit,src,compiler,flags,best_pct from residual "
                      "where best_pct>=? and best_pct<100 order by bytes asc",
                      (a.min,)).fetchall()
    out = []
    for unit, src, comp, flags, pct in rows:
        m, _, stem = unit.rpartition(":")
        try:
            obj = Path(f"/var/tmp/w_r2p1/cls_{stem}.o")
            ok, _ = M.build(Path(src), obj, comp, M.with_module_flags(m, flags.split()))
            if not ok:
                continue
            retail = M.unit_paths(m, stem)["retail"]
            ra, ca = mnems(retail), mnems(obj)
            score = lcs(ra, ca) / max(len(ra), 1)
        except Exception:
            continue
        kind = "allocator" if score >= 0.90 else "semantic"
        out.append((unit, pct, len(ra), score, kind, src, comp, flags))
    out.sort(key=lambda r: (r[4] != "semantic", -r[3]))
    for r in out[:a.limit]:
        print(f"{r[4]:9s} lcs={r[3]*100:5.1f} pct={r[1]:6.2f} n={r[2]:3d} {r[0]}")
    n_sem = sum(1 for r in out if r[4] == "semantic")
    print(f"-- {n_sem} semantic / {len(out)} measured")
    sc.commit()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
