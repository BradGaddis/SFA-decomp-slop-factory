#!/usr/bin/env python3
"""Derive the home of each *local* by moving it to the end of its declaration run.

Retail objects have no names, so "which local got r31" cannot be read off directly. It can be
read off *differentially*, and one edit answers it per declaration:

    take the function's run of top-level declarations, move declaration k to the end of the
    run, recompile with the unit's own installed recipe, and diff the two instruction streams.

If the last declaration to be processed is the one that gets the highest callee-saved
register - the rule the corpus suggests (parameters are handed r31, r30, ... in reverse
signature order, 260 of 308 multi-home functions) - then the moved declaration lands in r31 and
the register it used to hold is visible as the one whose image is r31 in the induced map.

So the label is `H(d_k) = x  where  pi(x) = 31`, and every probe simultaneously tests the rule:
a probe whose map is not "x -> 31 plus a shift" refutes it for that function and is recorded as
a refutation, not discarded.

    python3 tools/w_alloc_lab.py run --limit 150 --jobs 4
    python3 tools/w_alloc_lab.py analyse
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_alloc_corpus as C  # noqa: E402
import w_alloc_probe as P  # noqa: E402

DB = ROOT / "scratch" / "data" / "w_alloc.db"
CONF = ROOT / "config" / "GF7E01"
OUT = Path("/var/tmp/w_alloc/lab")

SCHEMA = """
CREATE TABLE IF NOT EXISTS lab (
  unit TEXT, func TEXT, decl TEXT, dtype TEXT, idx INT, n_run INT, klass TEXT,
  moved_to INT, home INT, regmap TEXT, err TEXT, ts REAL,
  PRIMARY KEY (unit, func, idx));
"""


def recipes():
    mw = json.loads((CONF / "unit_mw.json").read_text())
    fl = json.loads((CONF / "unit_flags.json").read_text())
    return {n: (c, list(fl.get(n) or ["-O4,p"])) for n, c in mw.items()}


def build_variant(src: str, spans, k: int) -> str:
    """Same text as <src> with declaration k moved to the end of its run."""
    texts = [t for _, _, t in spans]
    order = [i for i in range(len(texts)) if i != k] + [k]
    first = spans[0][0]
    region_end = spans[-1][1]
    gaps = [src[first:spans[0][0]]]
    for (s, e, t), (s2, _, _) in zip(spans, spans[1:]):
        gaps.append(src[e:s2])
    out = src[:first]
    for pos, i in enumerate(order):
        out += gaps[pos] + texts[i]
    return out + src[region_end:]


def probe_fn(unit: str, func: str, src: str, fn: dict, recipe, workdir: Path) -> list[dict]:
    spans = P.decl_run(P.decl_spans(fn, src), src)
    spans = P.reorderable(spans) if len(spans) > 1 else spans
    if len(spans) < 2:
        return []
    ra = M.unit_paths(unit.split(":", 1)[0], unit.split(":", 1)[1])["retail"]
    a = P.disasm_words(ra)
    module, name = unit.split(":", 1)
    comp, flags = recipe[name]
    flags = M.with_module_flags(module, list(flags))
    out = []
    base = [d for d in C.parse_locals(fn["body"])]
    for k, (s, e, text) in enumerate(spans):
        d = C._declarator(text)
        decl_name = d[1] if d else "?"
        dtype = d[0] if d else "?"
        workdir.mkdir(parents=True, exist_ok=True)
        variant = build_variant(src, spans, k)
        vp = workdir / f"v{k}.c"
        vp.write_text(variant)
        obj = workdir / f"v{k}.o"
        ok, log = M.build(vp, obj, comp, flags)
        rec = {"unit": unit, "func": func, "decl": decl_name, "dtype": dtype,
               "idx": k, "n_run": len(spans), "klass": "", "moved_to": -1, "home": -1,
               "regmap": "", "err": ""}
        if not ok:
            rec["klass"] = "build-fail"
            rec["err"] = log[-200:]
            out.append(rec)
            continue
        b = P.disasm_words(obj)
        klass, gmap, why = P.compare(a, b)
        rec["klass"] = klass
        rec["regmap"] = json.dumps(gmap)
        rec["err"] = why
        if klass == "rename":
            m = {int(k2): v for k2, v in gmap.items()}
            block = set(m) | set(m.values())
            low = min(block)
            pre = [x for x, y in m.items() if y == low]
            if len(pre) == 1:
                # the moved declaration is the one that came to rest on the lowest register
                # of the block, so its *old* register is the preimage of that minimum
                rec["home"] = pre[0]
                rec["moved_to"] = low
        out.append(rec)
    return out


def run(limit: int, jobs: int) -> int:
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    rec = recipes()
    rows = conn.execute(
        "SELECT unit, func, n_gpr_saves, n_locals FROM fn WHERE n_locals BETWEEN 2 AND 9 "
        "ORDER BY n_gpr_saves DESC, n_locals DESC").fetchall()
    todo = []
    for unit, func, ns, nl in rows:
        name = unit.split(":", 1)[1]
        if name not in rec:
            continue
        todo.append((unit, func))
        if limit and len(todo) >= limit:
            break
    print(f"lab on {len(todo)} functions", file=sys.stderr)
    conn.close()

    def job(t):
        unit, func = t
        c = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
        row = c.execute("SELECT src FROM unitrow WHERE unit=?", (unit,)).fetchone()
        c.close()
        if not row:
            return []
        src = (ROOT / row[0]).read_text(errors="replace")
        strip = C.strip_source(src)
        fn = {f["name"]: f for f in C.parse_functions(strip)}.get(func)
        if fn is None:
            return []
        try:
            return probe_fn(unit, func, src, fn, rec, OUT / unit.replace(":", "__"))
        except Exception as e:  # noqa: BLE001
            return [{"unit": unit, "func": func, "decl": "", "dtype": "", "idx": -1,
                     "n_run": 0, "klass": "error", "moved_to": -1, "home": -1,
                     "regmap": "", "err": str(e)[:200]}]

    w = sqlite3.connect(DB)
    done = 0
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        for recs in ex.map(job, todo):
            done += 1
            if done % 10 == 0:
                print(f"  {done}/{len(todo)}", file=sys.stderr, flush=True)
            for r in recs:
                w.execute("INSERT OR REPLACE INTO lab VALUES (?,?,?,?,?,?,?,?,?,?,?,0)",
                          (r["unit"], r["func"], r["decl"], r["dtype"], r["idx"],
                           r["n_run"], r["klass"], r["moved_to"], r["home"],
                           r["regmap"], r["err"]))
            w.commit()
    return 0


def analyse() -> int:
    c = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    print("lab probe classes")
    for k, n in c.execute("SELECT klass, COUNT(*) FROM lab GROUP BY 1 ORDER BY 2 DESC"):
        print(f"  {k:16s} {n}")
    tot = c.execute("SELECT COUNT(*) FROM lab WHERE klass='rename'").fetchone()[0]
    got = c.execute("SELECT COUNT(*) FROM lab WHERE home>=0").fetchone()[0]
    print(f"  labels recovered (moved_to r31 unique): {got}/{tot}")
    print("\nrecovered homes")
    for r in c.execute("SELECT home, COUNT(*) FROM lab WHERE home>=0 GROUP BY 1 ORDER BY 1"):
        print(f"  {'arg-reg' if r[0] < 14 else 'r%d' % r[0]:>8s} {r[1]}")
    print("\nsample rows")
    for r in c.execute("SELECT unit,func,decl,dtype,idx,n_run,klass,home FROM lab LIMIT 12"):
        print("  ", r)
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["run", "analyse"])
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args()
    return run(a.limit, a.jobs) if a.cmd == "run" else analyse()


if __name__ == "__main__":
    sys.exit(main())
