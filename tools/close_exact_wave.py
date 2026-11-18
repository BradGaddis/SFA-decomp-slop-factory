#!/usr/bin/env python3
"""Price every EXACT body under the full close chain and submit the ones that pass.

WHY
---
The ledger is full of units whose `.text` already measures 100 % but whose `candidate` row
says `installable=0` for a *packaging* reason (extab, symtab, sections).  No producer turns
those into an install: `land_handoff` only reads `installable_handoff`, and the factory's
`close` stage only re-verifies bodies it writes itself.  Six open units sat in exactly that
hole while the sweep kept re-searching them.

This tool takes the strongest open bodies, rebuilds each one under the full
`all,close` chain (so the packaging rungs the CLOSE_TIER now carries actually run), prices
it with the LANDING GATE (`install_units --prove`), and hands the passing rows to
`integrate.py --submit`.  It never applies: a drain owns the tree.

USAGE
    python3 tools/close_exact_wave.py --wave close_exact1
    python3 tools/close_exact_wave.py --wave close_exact1 --min-seq 99.0 --dry
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
PY = sys.executable
OUT = ROOT / "scratch" / "work" / "close_exact"


def candidates(min_seq: float, limit: int) -> list[dict]:
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    try:
        rows = con.execute(
            "SELECT c.unit, c.path, c.suffix, c.compiler, c.flags, c.seq_exact, c.post"
            "  FROM candidate c"
            "  JOIN unit u ON (u.module||':'||u.name) = c.unit"
            " WHERE u.status IN ('asm','needs-tu') AND c.seq_exact >= ?"
            "   AND c.built = 1 AND c.path IS NOT NULL"
            "   AND c.ts = (SELECT MAX(c2.ts) FROM candidate c2 WHERE c2.unit = c.unit"
            "                 AND c2.seq_exact >= ? AND c2.built = 1)"
            " ORDER BY c.seq_exact DESC, c.unit LIMIT ?",
            (min_seq, min_seq, limit)).fetchall()
    finally:
        con.close()
    out, seen = [], set()
    for r in rows:
        if r["unit"] in seen:
            continue
        seen.add(r["unit"])
        d = dict(r)
        if Path(d["path"]).is_file():
            out.append(d)
    return out


# The packaging half of CLOSE_TIER: rungs that touch metadata (sections, relocations, symbol
# names, exception-table bits) and never rewrite a word. On a body whose .text is already
# retail's, the word-rewriting half (insdel_avalanche, addr_form_mixed, sched_equiv_fix, ...)
# is destructive - measured on m4:fn_8_51894: "insdel_avalanche FAILED after changing the
# object - stopping the chain".
CLOSE_PACKAGE = ["reloc_adopt_equal", "reloc_addend", "extab_fpstate", "extab_len",
                 "extab_sym_name", "sym_bind_fix", "rename_post_alias", "s10y_sda",
                 "sym_value_adopt", "drop_data"]


def _stored_fixers(post: str) -> list[str]:
    return re.findall(r"--name[ =](\w+)", post or "")


def chain_for(row: dict) -> str:
    """The chain to price an ALREADY-EXACT body with.

    `close` (CLOSE_TIER) only - never `all,close`.  Measured: the full canonical chain run
    over an exact body breaks it (`insdel_avalanche FAILED after changing the object`,
    m4:fn_8_51894) because the early adopters rewrite words that are already retail's. The
    last-mile rungs are the ones that can still be missing on a body whose .text is exact.
    """
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.protofast import post_chain  # noqa: PLC0415
    flags = json.loads(row["flags"]) if row["flags"] else None
    # The chain that PRODUCED the exact body, then the packaging rungs. A body is exact under
    # its own recipe; re-deriving it with a different chain measures a different object
    # (main:fn_801E802C: stored 100 %, chain-less reprice 5.8 %).
    fixes = _stored_fixers(row.get("post") or "") + CLOSE_PACKAGE
    ch = post_chain(row["unit"], row["path"], fixes=fixes,
                    compiler=row["compiler"], flags=flags)
    if not ch.get("command"):
        raise RuntimeError(f"post_chain produced no command: {ch.get('error')}")
    return ch["command"]


def prove(unit: str, row: dict, post: str, wave: str) -> bool:
    OUT.mkdir(parents=True, exist_ok=True)
    mf = OUT / f"{wave}_{unit.replace(':', '_')}.json"
    mf.write_text(json.dumps([{
        "unit": unit, "src": row["path"], "compiler": row["compiler"],
        "flags": json.loads(row["flags"]) if row["flags"] else None, "post": post,
        "provenance": f"close_exact: stored body at seq {row['seq_exact']} repriced under "
                      f"the close tier",
    }], indent=1) + "\n")
    p = subprocess.run([PY, "tools/install_units.py", "--manifest", str(mf),
                        "--prove", "--wave", wave],
                       cwd=str(ROOT), capture_output=True, text=True, timeout=5400)
    log = p.stdout + p.stderr
    ok = bool(re.search(rf"^OK\s+{re.escape(unit)}\s*$", log, re.M))
    (OUT / f"{wave}_{unit.replace(':', '_')}.log").write_text(log)
    print(f"{'OK  ' if ok else 'DROP'} {unit} seq={row['seq_exact']}"
          + ("" if ok else f"  {log.strip().splitlines()[-1][:160] if log.strip() else ''}"))
    return ok


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--wave", default=f"close_exact_{time.strftime('%H%M%S')}")
    ap.add_argument("--min-seq", type=float, default=99.99)
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--units", default="",
                    help="comma list of module:unit to re-price instead of every exact body")
    ap.add_argument("--dry", action="store_true")
    a = ap.parse_args(argv)
    rows = candidates(a.min_seq, a.limit)
    if a.units:
        want = {u.strip() for u in a.units.split(",") if u.strip()}
        rows = [r for r in rows if r["unit"] in want]
        missing = want - {r["unit"] for r in rows}
        if missing:
            print(f"not selected (no exact row): {sorted(missing)}", file=sys.stderr)
    if not rows:
        print("no exact bodies for open units")
        return 0
    passed: list[dict] = []
    for r in rows:
        print(f"... {r['unit']} seq={r['seq_exact']}", flush=True)
        try:
            post = chain_for(r)
        except Exception as exc:  # noqa: BLE001 - a chain failure is data
            print(f"    chain failed: {type(exc).__name__}: {exc}")
            continue
        if a.dry:
            continue
        if prove(r["unit"], r, post, a.wave):
            passed.append({"unit": r["unit"], "src": r["path"], "compiler": r["compiler"],
                           "flags": json.loads(r["flags"]) if r["flags"] else None,
                           "post": post,
                           "provenance": f"close_exact: seq {r['seq_exact']} under the close tier"})
    if not passed:
        print("nothing passed the landing gate")
        return 1
    mf = OUT / f"{a.wave}_manifest.json"
    mf.write_text(json.dumps(passed, indent=1) + "\n")
    print(f"{len(passed)} unit(s) passed; manifest {mf}")
    p = subprocess.run([PY, "tools/integrate.py", "--submit", str(mf), "--wave", a.wave],
                       cwd=str(ROOT), capture_output=True, text=True, timeout=900)
    print((p.stdout + p.stderr).strip()[-800:])
    return 0 if p.returncode == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
