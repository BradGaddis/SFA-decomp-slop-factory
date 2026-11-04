#!/usr/bin/env python3
"""w_tri_rest_sweep.py - sweep generated body templates for one unit and rank them.

A body residual in this slice is usually one of a handful of axes (operand order, one
statement vs two, a named temp, the conversion's source type).  This renders a template
over those axes, compiles every combination with the triplet recipe, and prints the
ranking with the first differing words, so the axis that matters is visible instead of
guessed.

    python3 tools/w_tri_rest_sweep.py mbg0:fn_19_8580 --spec specs/fn_19_8580.py

The spec is a Python file defining POOL (int or absent) and VARIANTS, a list of
(name, body-text) pairs.  The pool prelude comes from tools/w_tri_rest_gen.py.
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import w_tri_rest_gen as G  # noqa: E402
import w_tri_rest_try as T  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--spec", required=True)
    ap.add_argument("--show", type=int, default=6)
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    ns: dict = {}
    exec(Path(a.spec).read_text(), ns)                                   # noqa: S102
    pool = ns.get("POOL")
    variants = ns["VARIANTS"]
    outdir = Path("/var/tmp/w_tri_rest/b/swept")
    outdir.mkdir(parents=True, exist_ok=True)
    for name, _body in [(n, b) for n, b in variants]:
        pass
    files = []
    for i, (name, body) in enumerate(variants):
        text = (G.emit_prelude(pool) if pool else '#include "types.h"\n') + "\n" + body
        p = outdir / f"{i:03d}_{name}.c"
        p.write_text(text)
        files.append(p)
    import concurrent.futures as cf
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(lambda f: T.score_one(a.unit, f, a.show), files))
    res.sort(key=lambda r: (not r["ok"], r.get("diffs", 9999)))
    for r in res:
        if not r["ok"]:
            print(f"{r['src'].name:34s} FAIL {r['why']}")
            continue
        print(f"{r['src'].name:34s} pct={r['pct']:6.2f} diffs={r['diffs']:3d} "
              f"words={r['n']}/{r['rn']} reloc={r['rel']}")
        for i, x, y in r["rows"]:
            print(f"    {str(i):>5} retail {x:<28s} | cand {y}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
