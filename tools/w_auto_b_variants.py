#!/usr/bin/env python3
"""w_auto_b: sweep small textual variants of one candidate and report the best.

The residual on this wave's units is register allocation, and the only lever that moves
it is the shape of the source: statement order, declaration order, expression
associativity. This applies one `old -> new` substitution at a time (and the full
cross-product of a named pair of axes) and prints the scoring table, so a search is a
data problem rather than a hand-editing loop.

    python3 tools/w_auto_b_variants.py main:auto_fn_8007B510_text base.c \
        --axis a='old1=>new1' --axis b='old2=>new2' --compiler GC/1.3 --flags '-O4,p|-Cpp_exceptions|on' \
        --post 'python3 tools/data_extern.py <obj> ...'
"""
from __future__ import annotations

import argparse
import itertools
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

from w_auto_b_probe import measure  # noqa: E402

WORK = Path("/var/tmp/w_auto_b/variants")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--axis", action="append", default=[])
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p|-Cpp_exceptions|on")
    ap.add_argument("--post", default="")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--top", type=int, default=12)
    a = ap.parse_args(argv)
    base = Path(a.source).read_text()
    axes: list[tuple[str, list[tuple[str, str]]]] = []
    for spec in a.axis:
        name, _, body = spec.partition("=")
        pairs = []
        for chunk in body.split(";;"):
            old, _, new = chunk.partition("=>")
            pairs.append((old.replace("\\n", "\n"), new.replace("\\n", "\n")))
        if not base.count(pairs[0][0]) == 1:
            print(f"axis {name}: first pattern must occur exactly once: {pairs[0][0]!r}",
                  file=sys.stderr)
            return 2
        axes.append((name, pairs))
    flags = [p for p in a.flags.split("|") if p]
    WORK.mkdir(parents=True, exist_ok=True)
    combos = list(itertools.product(*[p for _, p in axes])) if axes else [()]
    jobs = []
    for i, combo in enumerate(combos):
        text = base
        for (old, new) in combo:
            text = text.replace(old, new)
        path = WORK / f"v{i}.c"
        path.write_text(text)
        jobs.append((i, path))
    os.environ.setdefault("SFA_NO_RECORD", "1")

    def run(job):
        i, path = job
        r = measure(a.unit, path, a.compiler, flags, a.post)
        return i, r

    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        rows = list(ex.map(run, jobs))
    rows.sort(key=lambda t: (-(t[1].get("pct") or 0), t[1].get("words_off") or 10**9))
    for i, r in rows[:a.top]:
        tag = []
        for (name, pairs), chosen in zip(axes, combos[i]):
            tag.append(f"{name}#{pairs.index(chosen)}")
        print(f"v{i:<3d} {' '.join(tag):28s} pct {r.get('pct', 0):6.2f} "
              f"words {r.get('words_off', 0):4d}/{r.get('retail_words', 0)} "
              f"len {r.get('cand_len', 0)}/{r.get('retail_len', 0)} "
              f"sim {r.get('sim', 0):.3f} sec {r.get('sections_ok')}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
