#!/usr/bin/env python3
"""w_slice10 order sweep: permute the *statement* order of a body's initialisations.

Declaration order alone gave two outcomes for m8:fn_11_41FDC (50.7 / 53.5 %). The webs of an
optimised float body are coloured when they are created, so the lever that is left is the order
of the initialising statements, not the declarations. This sweeps every order of a set of
independent statement blocks (respecting the dependencies named in the spec) and reports the
best, keeping the winning source.

    python3 tools/w_slice10_order_sweep.py spec.json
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
    slot = spec.get("slot", "@STMT@")
    retail = M.unit_paths(module, stem)["retail"]
    retail_text = len(M.section_bytes(retail).get(".text") or b"")
    obj = Path("/var/tmp/w_slice10/obj") / f"{module}__{stem}__os.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    out = Path(spec.get("out", "/var/tmp/w_slice10/order_sweep.c"))
    blocks = spec["blocks"]          # [{"name":..., "text":"...", "after":[...]}]
    by_name = {b["name"]: b for b in blocks}
    rows = []
    n = 0
    for perm in itertools.permutations(by_name):
        pos = {nm: i for i, nm in enumerate(perm)}
        if any(pos[b["name"]] < pos[dep] for b in blocks for dep in b.get("after", [])):
            continue
        body = "".join(by_name[nm]["text"] for nm in perm)
        out.write_text(tpl.replace(slot, body))
        if obj.exists():
            obj.unlink()
        ok, log = M.build(out, obj, comp, opts)
        if not ok:
            continue
        n += 1
        sc = M.score(module, stem, obj)
        size = len(M.section_bytes(obj).get(".text") or b"")
        rows.append({"order": list(perm), "pct": sc.get("pct"), "text": size,
                     "size_ok": size == retail_text, "src": str(out)})
        if size == retail_text and (sc.get("pct") or 0) >= 99.99:
            out.write_text(tpl.replace(slot, body))
            keep = Path(str(out).replace(".c", f"_pct100.c"))
            keep.write_text(tpl.replace(slot, body))
            print(f"EXACT {sc.get('pct'):.2f} -> {keep}  order={list(perm)}")
            break
    rows.sort(key=lambda r: (not r["size_ok"], -(r["pct"] or 0)))
    print(f"{n} built")
    for r in rows[:6]:
        print(f"  pct={r['pct']:6.2f} text={r['text']}/{retail_text} {r['order']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
