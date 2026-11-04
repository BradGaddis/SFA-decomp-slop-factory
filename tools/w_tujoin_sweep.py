#!/usr/bin/env python3
"""Try many spellings of one function body against a joined TU, and rank them.

A body that is instruction-for-instruction right except for two registers is
usually a *statement-shape* problem, not a logic problem: the order of operands
in an add decides which temporary gets `r0`, two statements instead of one
expression decide whether MWCC re-associates, a temp vs a direct call decides
whether the call is hoisted above a branch. Searching that space by hand costs a
compile per guess and a hand-edited file per guess.

This tool takes a template containing the marker line

    /*@BODY@*/

and a JSON object {name: snippet}, writes one source per snippet, scores each
with the same compile+compare path as `tu_join --score`, and prints them best
first with the exact failure (`pct`, size, first diverging word count).

    python3 tools/w_tujoin_sweep.py --template tu.c --variants v.json \
        --units main:a,main:b --compiler GC/1.3 --flags "-O4,p"
    python3 tools/w_tujoin_sweep.py --template tu.c --variants v.json ... --all
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

OUT = ROOT / "build" / "scratch" / "tujoin"
MARK = "/*@BODY@*/"


def score(units: list[str], obj: Path, want: bytes) -> tuple[float, int, str]:
    got = M.section_bytes(obj).get(".text", b"")
    if len(got) != len(want):
        n = sum(1 for a, b in zip(got, want) if a == b)
        return (100.0 * n / max(1, len(want)), len(got) - len(want), "size")
    exact = got == want
    n = sum(1 for a, b in zip(got, want) if a == b)
    return (100.0 * n / max(1, len(want)), 0 if exact else 1, "exact" if exact else "diff")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--template", required=True)
    ap.add_argument("--variants", required=True, help="JSON {name: snippet}")
    ap.add_argument("--units", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="")
    ap.add_argument("--show", type=int, default=8)
    ap.add_argument("--keep", action="store_true", help="keep the best source")
    a = ap.parse_args(argv)
    tpl = Path(a.template).read_text()
    if MARK not in tpl:
        raise SystemExit(f"template has no {MARK} marker")
    variants = json.loads(Path(a.variants).read_text())
    units = [u if ":" in u else f"main:{u}" for u in a.units.split(",")]
    module = units[0].rpartition(":")[0] or "main"
    stems = [u.rpartition(":")[2] for u in units]
    want = b"".join(M.section_bytes(M.unit_paths(module, s)["retail"]).get(".text", b"")
                    for s in stems)
    flags = a.flags.split() if a.flags else []
    results = []
    for name, snippet in variants.items():
        src = OUT / "sweep" / f"{Path(a.template).stem}__{name}.c"
        src.parent.mkdir(parents=True, exist_ok=True)
        # the marker indents the snippet where it sits
        prefix = tpl[:tpl.index(MARK)]
        indent = prefix[prefix.rfind("\n") + 1:]
        body = "\n".join(indent + line if line.strip() else line
                         for line in snippet.splitlines())
        src.write_text(tpl.replace(MARK, body))
        obj = OUT / f"{module}__sweep.o"
        ok, log = M.build(src, obj, a.compiler, flags)
        if not ok:
            results.append((0.0, 0, "compile", name, (log or "")[-160:]))
            continue
        pct, delta, how = score(units, obj, want)
        results.append((pct, -abs(delta), how, name, ""))
    results.sort(reverse=True)
    best = results[0][3] if results else None
    for pct, _d, how, name, note in results[:a.show]:
        print(f"{pct:7.2f}%  {how:8s} {name:24s} {note}")
    if a.keep and best:
        print(f"best: {OUT / 'sweep' / (Path(a.template).stem + '__' + best + '.c')}")
    return 0 if results and results[0][0] == 100.0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
