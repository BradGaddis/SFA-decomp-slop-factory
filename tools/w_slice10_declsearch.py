#!/usr/bin/env python3
"""w_slice10 decl search: hill-climb the declaration order of a body's locals.

mwcc's volatile-register allocation is order-sensitive even where its callee-saved allocation is
not: the same body at the same size measured 35.3 %, 38.5 % and 53.5 % under three declaration
orders of the same locals. A full permutation space is out of reach (10 locals = 3.6 M), so this
climbs: try every adjacent transposition plus every "move one to the front" move, keep the best,
repeat until no move improves.

    python3 tools/w_slice10_declsearch.py spec.json

spec.json:
  {"unit":"m4:fn_8_41A4", "template":"/var/tmp/w_slice10/tpl.c", "compiler":"GC/2.6",
   "flags":"-O4,p,-sdata,0,-sdata2,0", "slot":"@DECLS@", "rounds":40,
   "out":"/var/tmp/w_slice10/declsearch.c"}
"""
from __future__ import annotations

import argparse
import itertools
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import w_slice10_build as B  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("spec")
    a = ap.parse_args(argv)
    spec = json.loads(Path(a.spec).read_text())
    unit = spec["unit"]
    module, stem, comp, opts = B.resolve_recipe(unit, spec.get("compiler"), spec.get("flags"))
    tpl = Path(spec["template"]).read_text()
    slot = spec.get("slot", "@DECLS@")
    decls = [ln for ln in spec["decls"]]
    retail = M.unit_paths(module, stem)["retail"]
    retail_text = len(M.section_bytes(retail).get(".text") or b"")
    obj = Path("/var/tmp/w_slice10/obj") / f"{module}__{stem}__ds.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    out = Path(spec.get("out", "/var/tmp/w_slice10/declsearch.c"))
    cache: dict[tuple, tuple] = {}

    def score(order: tuple[str, ...]) -> tuple:
        if order in cache:
            return cache[order]
        body = "".join(ln + "\n" for ln in order)
        out.write_text(tpl.replace(slot, body))
        if obj.exists():
            obj.unlink()
        ok, log = M.build(out, obj, comp, opts)
        if not ok:
            cache[order] = ((-1.0, 0), order)
            return cache[order]
        sc = M.score(module, stem, obj)
        ca = M.section_bytes(obj).get(".text", b"")
        size_ok = 1 if len(ca) == retail_text else 0
        cache[order] = ((size_ok, sc.get("pct") or 0.0), order)
        return cache[order]

    cur = tuple(decls)
    best, _ = score(cur)
    print(f"start {best[1]:6.2f} size_ok={best[0]}")
    for rnd in range(spec.get("rounds", 40)):
        improved = False
        cands = []
        for i in range(len(cur)):
            for j in range(len(cur)):
                if i == j:
                    continue
                order = list(cur)
                item = order.pop(i)
                order.insert(j, item)
                cands.append(tuple(order))
        for order in cands:
            s, _ = score(order)
            if s > best:
                best, cur, improved = s, order, True
                print(f"  round {rnd}: {s[1]:6.2f} size_ok={s[0]}  {list(order)}")
                break
        if not improved:
            break
    print(f"final {best[1]:6.2f} size_ok={best[0]}")
    body = "".join(ln + "\n" for ln in cur)
    out.write_text(tpl.replace(slot, body))
    print(f"best order written to {out}: {list(cur)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
