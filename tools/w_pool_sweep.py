#!/usr/bin/env python3
"""Sweep body spellings for several functions of one joined TU in a single pass.

`w_tujoin_sweep.py` varies one marker; a translation unit has several open
members and the very same object compile prices all of them. This driver takes a
template whose markers are `/*@F1@*/`, `/*@F2@*/`, ... and a JSON object
`{"variant": {"F1": "body", "F2": "body"}}`, compiles each combination once and
prints every member's match, best first. A missing key keeps the template body.

    python3 tools/w_pool_sweep.py --template tu.c --variants v.json \
        --units main:a,main:b --flags "-Cpp_exceptions on"

The exit code is 0 when some variant makes every member exact; `--keep` writes the
best variant beside the template as `<stem>.best.c`.
"""
from __future__ import annotations

import argparse
import itertools
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
import tu_join as J  # noqa: E402

MARK = re.compile(r"/\*@(F\d+)@\*/")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--template", required=True)
    ap.add_argument("--variants", required=True)
    ap.add_argument("--units", required=True)
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="")
    ap.add_argument("--show", type=int, default=10)
    ap.add_argument("--keep", action="store_true")
    a = ap.parse_args(argv)

    tpl = Path(a.template).read_text()
    keys = MARK.findall(tpl)
    if not keys:
        raise SystemExit("template has no /*@F1@*/ markers")
    variants = json.loads(Path(a.variants).read_text())

    units = [u if ":" in u else f"main:{u}" for u in a.units.split(",")]
    module = units[0].rpartition(":")[0] or "main"
    parts, names, anchors = [], [], []
    for u in units:
        stem = u.rpartition(":")[2]
        obj = (ROOT / "build" / "GF7E01" / "obj" if module == "main"
               else ROOT / "build" / "GF7E01" / module / "obj") / f"{stem}.o"
        parts.append(M.section_bytes(obj).get(".text", b""))
        names.append(stem)
        anchors.append(M.defined_global_text(obj))
    total = sum(len(p) for p in parts)

    out = ROOT / "build" / "scratch" / "tujoin"
    out.mkdir(parents=True, exist_ok=True)
    obj = out / f"{module}__{names[0]}.sweep.o"
    results = []
    for name, var in variants.items():
        src = tpl
        for k in keys:
            if k in var:
                src = src.replace(f"/*@{k}@*/", var[k])
        cand = out / f"{module}__{names[0]}.sweep_{name}.c"
        cand.write_text(src)
        ok, log = M.build(cand, obj, a.compiler, a.flags.split())
        if not ok:
            print(f"{name:28s} COMPILE FAIL {(log or '').strip().splitlines()[-1][:60]}")
            continue
        got = M.section_bytes(obj).get(".text", b"")
        at = {}
        for sym, _b, _t, shndx, value, _s in J.elf_symbols(obj):
            if sym and shndx:
                at.setdefault(sym, value)
        row, exact = [], 0
        for stem, want, rn in zip(names, parts, anchors):
            off = next((at[n] for n in rn if n in at), None)
            mine = got[off:off + len(want)] if off is not None else b""
            if mine == want:
                exact += 1
                row.append("100.0")
                continue
            n = sum(1 for x, y in zip(mine, want) if x == y)
            row.append(f"{100.0 * n / max(1, len(want)):.1f}")
        results.append((exact, sum(float(x) for x in row), len(got), name, row, src))
    results.sort(key=lambda r: (-r[0], -r[1], abs(r[2] - total)))
    for exact, _sc, size, name, row, _src in results[:a.show]:
        flag = " *" if exact == len(names) else "  "
        print(f"{flag}{name:28s} {exact}/{len(names)}  "
              + " ".join(f"{n[:10]}={v}" for n, v in zip(names, row))
              + f"  size={size}/{total}")
    if results and a.keep:
        best = results[0][5]
        Path(a.template).with_suffix(".best.c").write_text(best)
        print(f"wrote {Path(a.template).with_suffix('.best.c')}")
    return 0 if results and results[0][0] == len(names) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
