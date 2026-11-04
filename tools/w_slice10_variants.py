#!/usr/bin/env python3
"""w_slice10 sweep: generate source variants from a template and score each one.

    python3 tools/w_slice10_variants.py sweep.json

sweep.json:
  {"unit": "main:fn_X", "flags": "-O4,p,-sdata,0", "compiler": "GC/1.3",
   "template": "/var/tmp/w_slice10/tpl.c",
   "outs": "/var/tmp/w_slice10/v",
   "grid": [{"__C0__": "lbl_80219F68", ...}, ...]}

Every variant is written to `<outs>/v000.c`, built at a stable object path and scored; the
result table is written to `<outs>/results.json` and the best variants are printed. This exists
because the decisive choice in these bodies is usually a declaration order, and each build is
cheap enough that a grid beats a guess.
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


def expand(grid) -> list[dict[str, str]]:
    """Either an explicit list of substitution dicts, or {slot: [values]} to cross."""
    if isinstance(grid, list):
        return grid
    keys = list(grid)
    return [dict(zip(keys, combo)) for combo in itertools.product(*(grid[k] for k in keys))]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("spec")
    a = ap.parse_args(argv)
    spec = json.loads(Path(a.spec).read_text())
    unit = spec["unit"]
    tpl = Path(spec["template"]).read_text()
    outs = Path(spec.get("outs", "/var/tmp/w_slice10/v"))
    outs.mkdir(parents=True, exist_ok=True)
    objdir = Path("/var/tmp/w_slice10/obj")
    objdir.mkdir(parents=True, exist_ok=True)
    # A unit's recipe is per-unit: the same body can be exact under one flag set and 21 words
    # out under another, so a sweep that fixes the flags cannot answer the question it asks.
    flag_sets = spec.get("flags_list") or [spec.get("flags")]
    rows = []
    n = 0
    for flags in flag_sets:
        module, stem, comp, opts = B.resolve_recipe(unit, spec.get("compiler"), flags)
        retail = M.unit_paths(module, stem)["retail"]
        for sub in expand(spec["grid"]):
            src = outs / f"v{n:03d}.c"
            n += 1
            text = tpl
            for k, v in sub.items():
                text = text.replace(k, v)
            src.write_text(text)
            obj = objdir / f"{module}__{stem}__v{n - 1:03d}.o"
            if obj.exists():
                obj.unlink()
            ok, log = M.build(src, obj, comp, opts)
            if not ok:
                rows.append({"n": n - 1, "sub": sub, "flags": opts, "ok": False,
                             "err": log[-300:]})
                continue
            sc = M.score(module, stem, obj)
            ca, cb = M.section_bytes(obj), M.section_bytes(retail)
            rows.append({"n": n - 1, "sub": sub, "flags": opts, "ok": True, "src": str(src),
                         "pct": sc.get("pct"), "reloc_equal": sc.get("reloc_equal"),
                         "text": len(ca.get(".text") or b""),
                         "retail_text": len(cb.get(".text") or b""),
                         "sections_differ": [k for k in set(ca) | set(cb)
                                             if ca.get(k) != cb.get(k)]})
    rows.sort(key=lambda r: (not r.get("ok"), -r.get("pct", -1), r.get("text", 0)))
    (outs / "results.json").write_text(json.dumps(rows, indent=1))
    for r in rows[:8]:
        if not r.get("ok"):
            print(f"v{r['n']:03d} BUILD FAIL {r.get('err','')[-120:]}")
        else:
            print(f"v{r['n']:03d} pct={r['pct']:6.2f} text={r['text']}/{r['retail_text']} "
                  f"reloc={r['reloc_equal']} sec={r['sections_differ']} {r['sub']}")
    print(f"{len(rows)} variants -> {outs/'results.json'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
