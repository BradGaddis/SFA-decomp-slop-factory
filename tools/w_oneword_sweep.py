#!/usr/bin/env python3
"""w_oneword_sweep: substitute site A / site B statement blocks in a template,
build with mwcc, and report exactly which .text words differ from retail.

    python3 /var/tmp/w_oneword/w_oneword_sweep.py --unit mbg0:fn_19_51A4 \
        --tmpl /var/tmp/w_oneword/tmpl.c --grid /var/tmp/w_oneword/grid.json

grid.json: {"A": ["stmt block", ...], "B": ["stmt block", ...]}
Prints one JSON line per attempt to stdout (and a JSON file with --out).
"""
from __future__ import annotations
import argparse, json, sys, os
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

WORK = Path("/var/tmp/w_oneword/sweep")
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]


def run(unit: str, tmpl: Path, a: str, b: str, tag: str, extra: dict | None = None) -> dict:
    module, _, stem = unit.rpartition(":")
    text = tmpl.read_text().replace("/*@A@*/", a).replace("/*@B@*/", b)
    for k, v in (extra or {}).items():
        text = text.replace(f"/*@{k}@*/", v)
    WORK.mkdir(parents=True, exist_ok=True)
    src = WORK / f"{tag}.c"
    obj = WORK / f"{tag}.o"
    src.write_text(text)
    flags = M.with_module_flags(module, FLAGS)
    ok, log = M.build(src, obj, "GC/1.3", flags)
    if not ok:
        return {"tag": tag, "A": a, "B": b, "error": log[-300:]}
    retail = Path(M.unit_paths(module, stem)["retail"])
    r = M.score(module, stem, obj)
    ta = M.section_bytes(obj).get(".text") or b""
    tb = M.section_bytes(retail).get(".text") or b""
    d = [i for i in range(0, min(len(ta), len(tb)), 4) if ta[i:i + 4] != tb[i:i + 4]]
    return {"tag": tag, "A": a, "B": b, "pct": round(r.get("pct") or 0, 4),
            "reloc": r.get("reloc_equal"), "diffs": len(d) + abs(len(ta) - len(tb)) // 4,
            "at": [hex(x) for x in d[:8]], "bytes": [len(ta), len(tb)]}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", default="mbg0:fn_19_51A4")
    ap.add_argument("--tmpl", default="/var/tmp/w_oneword/tmpl.c")
    ap.add_argument("--grid", required=True)
    ap.add_argument("--out")
    a = ap.parse_args()
    g = json.loads(Path(a.grid).read_text())
    As, Bs = g["A"], g["B"]
    Xs = g.get("X") or [{}]
    res = []
    n = 0
    for av in As:
        for bv in Bs:
          for xv in Xs:
            tag = f"t{n:04d}"
            n += 1
            r = run(a.unit, Path(a.tmpl), av, bv, tag, xv)
            r.update({"X": xv})
            res.append(r)
            print(json.dumps(r))
            sys.stdout.flush()
    if a.out:
        Path(a.out).write_text(json.dumps(res, indent=1))
    best = sorted(res, key=lambda x: x.get("diffs", 999))
    print("BEST:", json.dumps(best[0]) if best else None)
    return 0


if __name__ == "__main__":
    sys.exit(main())
