#!/usr/bin/env python3
"""w_slice10 reuse: re-measure prior candidate sources for the slice, then rank them.

Recorded scores are stale (the tree is re-split by every install, and flags/compilers were
recorded by whichever wave wrote the row). This tool takes the recorded sources, rebuilds them
under the recorded recipe *and* under the two levers that most often finish a near-miss
(`-opt nopropagation`, `-sdata 0 -sdata2 0`), and reports, per unit, the best measured
(pct, text size, sections-differing, relocation equality).

    python3 tools/w_slice10_reuse.py /tmp/opencode/slice10c.json --min-pct 70 \
        --out /var/tmp/w_slice10/reuse.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import w_slice10_build as B  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OBJ = Path("/var/tmp/w_slice10/obj")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("slice", nargs="?", default="/tmp/opencode/slice10c.json")
    ap.add_argument("--min-pct", type=float, default=70.0)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--out", default="/var/tmp/w_slice10/reuse.json")
    a = ap.parse_args(argv)
    units = json.loads(Path(a.slice).read_text())["units"]
    want = {}
    for u in units:
        m, _, n = u.rpartition(":")
        want.setdefault(m, set()).add(n)
    conn = sqlite3.connect(DB)
    rows = []
    for m, names in want.items():
        q = ",".join("?" * len(names))
        for r in conn.execute(
                f"select module,unit,best_pct,best_compiler,best_flags,best_src from wall_atlas_unit "
                f"where module=? and unit in ({q}) and best_src is not null", (m, *names)):
            rows.append({"module": r[0], "unit": r[1], "rec_pct": r[2], "compiler": r[3],
                         "rec_flags": r[4], "src": r[5]})
    rows = [r for r in rows if Path(r["src"]).is_file()]
    rows.sort(key=lambda r: -(r["rec_pct"] or 0))
    if a.limit:
        rows = rows[:a.limit]
    OBJ.mkdir(parents=True, exist_ok=True)
    out = []
    for r in rows:
        unit = f"{r['module']}:{r['unit']}"
        base = (r["rec_flags"] or "-O4,p").split()
        variants = [base]
        for extra in (["-opt", "nopropagation"], ["-sdata", "0", "-sdata2", "0"],
                      ["-opt", "nopropagation", "-sdata", "0", "-sdata2", "0"]):
            cand = base + [x for x in extra if x not in base]
            if cand not in variants:
                variants.append(cand)
        best = None
        for flags in variants:
            obj = OBJ / f"{r['module']}__{r['unit']}__reuse.o"
            if obj.exists():
                obj.unlink()
            comp = r["compiler"] or "GC/1.3"
            ok, log = M.build(Path(r["src"]), obj, comp, flags)
            if not ok:
                continue
            sc = M.score(r["module"], r["unit"], obj)
            ca, cb = M.section_bytes(obj), M.section_bytes(M.unit_paths(r["module"], r["unit"])["retail"])
            rec = {"unit": unit, "src": r["src"], "compiler": comp, "flags": flags,
                   "pct": sc.get("pct"), "reloc_equal": sc.get("reloc_equal"),
                   "text": len(ca.get(".text") or b""), "retail_text": len(cb.get(".text") or b""),
                   "sections_differ": sorted(k for k in set(ca) | set(cb) if ca.get(k) != cb.get(k))}
            key = (rec["reloc_equal"], rec["pct"], rec["text"] == rec["retail_text"])
            if best is None or key > best[0]:
                best = (key, rec)
        if best:
            out.append(best[1])
    out.sort(key=lambda r: (not r["reloc_equal"], -r["pct"]))
    Path(a.out).write_text(json.dumps(out, indent=1))
    print(f"{len(out)} re-measured -> {a.out}")
    for r in out[:25]:
        print(f"{r['unit']:<24} pct={r['pct']:6.2f} reloc={r['reloc_equal']} "
              f"text={r['text']}/{r['retail_text']} sec={r['sections_differ']} "
              f"{' '.join(r['flags'])}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
