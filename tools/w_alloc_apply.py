#!/usr/bin/env python3
"""Apply the register-home model to real near-miss units: score, read the residual, vary.

The residual is the only thing worth acting on. This tool turns `pct 99.2` into one of four
statements a wave can use:

    identical    nothing to do
    rename       every differing word is the same instruction with a different register, and
                 the difference is one consistent bijection -> the *colouring* is wrong, the
                 body is right. Declaration order is the only lever, so sweep it.
    schedule     same instruction multiset, different order -> placement, not colour.
    structural   the body differs; no declaration permutation can rescue it.

The sweep is driven by the rule the corpus established: the callee-saved home block is handed
out along the run of top-level declarations, so permuting that run permutes the block. Every
variant is compiled and scored, and the winners are written to the database with the exact
source text, so a later step can install without re-deriving anything.

    python3 tools/w_alloc_apply.py probe <unit> <src> [--compiler C] [--flags ...]
    python3 tools/w_alloc_apply.py sweep <unit> <src> [--compiler C] [--flags ...] [--max 40]
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_alloc_corpus as C  # noqa: E402
import w_alloc_probe as P  # noqa: E402

DB = ROOT / "scratch" / "data" / "w_alloc.db"
CONF = ROOT / "config" / "GF7E01"
WORK = Path("/var/tmp/w_alloc/apply")

SCHEMA = """
CREATE TABLE IF NOT EXISTS apply (
  unit TEXT, variant TEXT, pct REAL, words_off INT, size_off INT, klass TEXT,
  src TEXT, compiler TEXT, flags TEXT, ts REAL, PRIMARY KEY (unit, variant));
"""


def module_flags(module: str, flags: list[str]) -> list[str]:
    return M.with_module_flags(module, flags)


def build_score(unit: str, src_text: str, compiler: str, flags: list[str],
                tag: str) -> dict:
    module, name = unit.split(":", 1)
    WORK.mkdir(parents=True, exist_ok=True)
    d = WORK / unit.replace(":", "__")
    d.mkdir(parents=True, exist_ok=True)
    p = d / f"{tag}.c"
    p.write_text(src_text)
    obj = d / f"{tag}.o"
    ok, log = M.build(p, obj, compiler, module_flags(module, list(flags)))
    if not ok:
        return {"ok": False, "pct": 0.0, "err": log[-400:]}
    r = M.score(module, name, obj)
    r["ok"] = True
    r["obj"] = str(obj)
    return r


def diff_words(cand: Path, retail: Path) -> list[tuple[int, str, str]]:
    """(index, candidate instruction text, retail instruction text) for differing words."""
    ca = P.disasm_words(cand)
    ra = P.disasm_words(retail)
    out = []
    for i, ((m1, o1), (m2, o2)) in enumerate(zip(ca, ra)):
        if m1 != m2 or o1 != o2:
            out.append((i, f"{m1} {','.join(o1)}", f"{m2} {','.join(o2)}"))
    return out


def classify(cand: Path, retail: Path) -> tuple[str, dict, list]:
    ca = P.disasm_words(cand)
    ra = P.disasm_words(retail)
    d = diff_words(cand, retail)
    if not d:
        return "identical", {}, []
    klass, gmap, why = P.compare(ra, ca)     # A=retail, B=candidate
    if klass == "rename":
        return "rename", {k: v for k, v in gmap.items()}, d
    if len(ca) == len(ra):
        from collections import Counter
        if Counter((m, tuple(o)) for m, o in ra) == Counter((m, tuple(o)) for m, o in ca):
            return "schedule", {}, d
        # every differing word the same instruction with only register fields moved: the
        # allocator disagreed even if the bijection is not globally consistent (a register
        # reused for two roles defeats `compare`, the residual is still colouring)
        regonly = True
        for a, b in zip(ra, ca):
            if a == b:
                continue
            sa, ma = P.regsplit(a[1])
            sb, mb = P.regsplit(b[1])
            if a[0] != b[0] or ma != mb:
                regonly = False
                break
        if regonly:
            return "regonly", {}, d
    return "structural", {}, d


def probe(unit: str, src: Path, compiler: str, flags: list[str]) -> int:
    module, name = unit.split(":", 1)
    text = src.read_text(errors="replace")
    r = build_score(unit, text, compiler, flags, "base")
    if not r.get("ok"):
        print(f"{unit}: does not compile\n{r['err']}")
        return 1
    retail = M.unit_paths(module, name)["retail"]
    klass, gmap, d = classify(Path(r["obj"]), retail)
    print(f"{unit}: {r['pct']:.2f}%  size {len(P.disasm_words(Path(r['obj'])))}"
          f" vs {len(P.disasm_words(retail))}  residual={klass}")
    if gmap:
        print("  register map (retail -> candidate): "
              + ", ".join(f"r{k}->r{v}" for k, v in sorted(gmap.items())))
    for i, c, t in d[:20]:
        print(f"  [{i:4d}] cand: {c:32s} retail: {t}")
    return 0


def variants(text: str, max_n: int) -> list[tuple[str, str]]:
    """Declaration-run permutations of the file's largest function."""
    funcs = C.parse_functions(C.strip_source(text))
    if not funcs:
        return []
    fn = max(funcs, key=lambda f: len(f["body"]))
    spans = P.decl_run(P.decl_spans(fn, text), text)
    spans = P.reorderable(spans) if len(spans) > 1 else spans
    if len(spans) < 2:
        return []
    texts = [t for _, _, t in spans]
    n = len(texts)
    first = spans[0][0]
    region_end = spans[-1][1]
    gaps = [text[first:spans[0][0]]]
    for (s, e, t), (s2, _, _) in zip(spans, spans[1:]):
        gaps.append(text[e:s2])

    def render(order):
        out = text[:first]
        for pos, i in enumerate(order):
            out += gaps[pos] + texts[i]
        return out + text[region_end:]

    outs = []
    outs.append(("rev", render(list(reversed(range(n))))))
    for k in range(1, n):
        outs.append((f"rot{k}", render(list(range(k, n)) + list(range(k)))))
    for i in range(n):
        for j in range(i + 1, n):
            o = list(range(n))
            o[i], o[j] = o[j], o[i]
            outs.append((f"sw{i}{j}", render(o)))
    return outs[:max_n]


def sweep(unit: str, src: Path, compiler: str, flags: list[str], max_n: int) -> int:
    module, name = unit.split(":", 1)
    text = src.read_text(errors="replace")
    retail = M.unit_paths(module, name)["retail"]
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    best = None
    vs = [("base", text)] + variants(text, max_n)
    print(f"{unit}: {len(vs)} variants")
    for tag, vtext in vs:
        r = build_score(unit, vtext, compiler, flags, tag)
        if not r.get("ok"):
            conn.execute("INSERT OR REPLACE INTO apply VALUES (?,?,?,?,?,?,?,?,?,?)",
                         (unit, tag, 0.0, -1, -1, "build-fail", "", compiler,
                          " ".join(flags), time.time()))
            continue
        klass, gmap, d = classify(Path(r["obj"]), retail)
        words_off = len(d)
        conn.execute("INSERT OR REPLACE INTO apply VALUES (?,?,?,?,?,?,?,?,?,?)",
                     (unit, tag, r["pct"], words_off, r.get("size_delta", 0), klass,
                      vtext if r["pct"] >= 99.0 else "", compiler, " ".join(flags),
                      time.time()))
        if best is None or r["pct"] > best[1]:
            best = (tag, r["pct"], words_off)
        print(f"  {tag:6s} {r['pct']:7.3f}%  off={words_off:2d}  {klass}")
    conn.commit()
    print(f"best: {best}")
    return 0


def survey(lo: float, hi: float, limit: int, jobs: int) -> int:
    """Re-measure and classify the near-miss pool from `wall_atlas_unit`."""
    from concurrent.futures import ThreadPoolExecutor
    conn = sqlite3.connect(f"file:{ROOT/'scratch/data/project.db'}?mode=ro", uri=True)
    matched = {(m, n) for m, n in conn.execute(
        "SELECT module, name FROM unit WHERE status='matched'")}
    mw = json.loads((CONF / "unit_mw.json").read_text())
    fl = json.loads((CONF / "unit_flags.json").read_text())
    rows = []
    for mod, unit, pct, comp, flags, src in conn.execute(
            "SELECT module, unit, best_pct, best_compiler, best_flags, best_src"
            " FROM wall_atlas_unit WHERE best_pct >= ? AND best_pct < ?"
            " ORDER BY best_pct DESC", (lo, hi)):
        if not src or not Path(src).is_file() or (mod, unit) in matched:
            continue
        rows.append((f"{mod}:{unit}", comp or mw.get(unit) or "GC/1.3",
                     (flags.split() if flags else (fl.get(unit) or ["-O4,p"])), Path(src)))
        if limit and len(rows) >= limit:
            break
    print(f"surveying {len(rows)} units")
    w = sqlite3.connect(DB)
    w.executescript(SCHEMA)

    def job(t):
        unit, comp, flags, src = t
        mod, name = unit.split(":", 1)
        retail = M.unit_paths(mod, name)["retail"]
        text = src.read_text(errors="replace")
        r = build_score(unit, text, comp, flags, "base")
        if not r.get("ok"):
            return (unit, 0.0, -1, -1, "build-fail", str(src), comp, " ".join(flags))
        klass, gmap, d = classify(Path(r["obj"]), retail)
        return (unit, r["pct"], len(d),
                len(P.disasm_words(Path(r["obj"]))) - len(P.disasm_words(retail)),
                klass, str(src), comp, " ".join(flags))

    with ThreadPoolExecutor(max_workers=jobs) as ex:
        for res in ex.map(job, rows):
            w.execute("INSERT OR REPLACE INTO apply VALUES (?,?,?,?,?,?,?,?,?,?)",
                      (res[0], "base", res[1], res[2], res[3], res[4], "", res[6],
                       res[7], time.time()))
            w.commit()
            print(f"  {res[0]:28s} {res[1]:7.3f}%  off={res[2]:3d}  {res[4]}")
    return 0


def sweep_pool(klasses: list[str], max_n: int, jobs: int) -> int:
    """Run the declaration-run permutation sweep over every unit in a residual class."""
    from concurrent.futures import ThreadPoolExecutor
    pool = sqlite3.connect(f"file:{ROOT/'scratch/data/project.db'}?mode=ro", uri=True)
    srcs = {f"{m}:{n}": (s, c, f) for m, n, s, c, f in pool.execute(
        "SELECT module, unit, best_src, best_compiler, best_flags FROM wall_atlas_unit")}
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    todo = [(u, p) for u, p, k in conn.execute(
        "SELECT unit, pct, klass FROM apply WHERE variant='base' ORDER BY pct DESC")
        if k in klasses]
    print(f"sweeping {len(todo)} units in {klasses}")
    best_rows = []

    def job(t):
        unit = t[0]
        rec = srcs.get(unit)
        if not rec or not rec[0] or not Path(rec[0]).is_file():
            return None
        src, comp, flags = rec
        name = unit.split(":", 1)[1]
        mw = json.loads((CONF / "unit_mw.json").read_text())
        fl = json.loads((CONF / "unit_flags.json").read_text())
        compiler = comp or mw.get(name) or "GC/1.3"
        flg = flags.split() if flags else (fl.get(name) or ["-O4,p"])
        text = Path(src).read_text(errors="replace")
        mod, nm = unit.split(":", 1)
        retail = M.unit_paths(mod, nm)["retail"]
        best = (0.0, "base", "")
        for tag, vt in [("base", text)] + variants(text, max_n):
            r = build_score(unit, vt, compiler, flg, tag)
            if not r.get("ok"):
                continue
            if r["pct"] > best[0]:
                best = (r["pct"], tag, vt)
        return (unit, best[0], best[1], best[2], compiler, " ".join(flg))

    w = sqlite3.connect(DB)
    w.executescript(SCHEMA)
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        for res in ex.map(job, todo):
            if not res:
                continue
            unit, pct, tag, vt, compiler, flags = res
            w.execute("INSERT OR REPLACE INTO apply VALUES (?,?,?,?,?,?,?,?,?,?)",
                      (unit, "best", pct, 0, 0, "sweep", vt if pct >= 99.5 else "",
                       compiler, flags, time.time()))
            w.commit()
            print(f"  {unit:30s} {pct:7.3f}%  ({tag})")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["probe", "sweep", "survey", "pool", "sweep-pool"])
    ap.add_argument("unit", nargs="?", default="")
    ap.add_argument("src", nargs="?", default="")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--max", type=int, default=40)
    ap.add_argument("--min", type=float, default=99.0)
    ap.add_argument("--pmax", type=float, default=101.0)
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args()
    if a.cmd == "sweep-pool":
        return sweep_pool(["rename", "regonly"], a.max if a.max != 40 else 40, a.jobs)
    if a.cmd == "survey":
        return survey(a.min, a.pmax, 0, a.jobs)
    unit = a.unit if ":" in a.unit else f"main:{a.unit}"
    name = unit.split(":", 1)[1]
    mw = json.loads((CONF / "unit_mw.json").read_text())
    fl = json.loads((CONF / "unit_flags.json").read_text())
    compiler = a.compiler or mw.get(name) or "GC/1.3"
    flags = (a.flags.split() if a.flags else (fl.get(name) or ["-O4,p"]))
    src = Path(a.src)
    if a.cmd == "probe":
        return probe(unit, src, compiler, flags)
    return sweep(unit, src, compiler, flags, a.max)


if __name__ == "__main__":
    sys.exit(main())
