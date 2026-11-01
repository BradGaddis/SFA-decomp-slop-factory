#!/usr/bin/env python3
"""Score a manifest of near-miss candidates and store per-instruction blame in a database.

The finishing lane starts from a recorded best (attempt / reloclass / shortpath /
wide_unit) and needs one thing the tables do not hold: which single instruction
still differs, for every candidate, in one pass. This tool builds each row through
`match.build_like_install` plus the build's post chain, scores it, and writes the
first diverging instructions into a sqlite table so the next attempt reads blame
instead of re-deriving it.

    python3 tools/finish_scan.py --manifest /var/tmp/w_finish/manifest.json \
        --db /var/tmp/w_finish/finish.db --jobs 8
    python3 tools/finish_scan.py --db /var/tmp/w_finish/finish.db --list
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import insn_diff  # noqa: E402
import match as M  # noqa: E402
import reloclass as R  # noqa: E402

SCHEMA = """
CREATE TABLE IF NOT EXISTS cand (
  unit TEXT, src TEXT, compiler TEXT, flags TEXT, pct REAL, text TEXT, reloc INTEGER,
  size_ok INTEGER, cand_bytes INTEGER, retail_bytes INTEGER, ndiff INTEGER,
  ok INTEGER, verdict TEXT, classes TEXT, blame TEXT, extra TEXT,
  PRIMARY KEY (unit, src, compiler, flags)
)
"""


def score_one(row: dict) -> dict:
    module, name = "main", row["unit"]
    if ":" in row["unit"]:
        module, name = row["unit"].split(":", 1)
    src = Path(row["src"])
    base = {"unit": name, "module": module, "src": str(src),
            "compiler": row.get("compiler") or "GC/1.3",
            "flags": list(row.get("flags") or ["-O4,p"])}
    out = {**base, "pct": 0.0, "ok": 0}
    if not src.is_file():
        return {**out, "verdict": "no-source"}
    paths_ = M.unit_paths(module, name)
    retail = Path(paths_["retail"])
    if not retail.is_file():
        return {**out, "verdict": "no-retail"}
    obj = Path("/var/tmp/w_finish/obj") / f"{module}__{name}__{abs(hash(str(src)))%99999}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(src, obj, base["compiler"], base["flags"], retail)
    if not ok:
        return {**out, "verdict": "compile", "blame": log[-400:]}
    R.chain(obj, retail, module, name)
    sc = M.score(module, name, obj)
    d = insn_diff.diff(obj, retail, limit=8)
    blame = " | ".join(
        f"0x{r['offset']} want[{r['retail']}] got[{r['candidate']}]"
        for r in d.get("first_differences") or [])
    verdict = "clean" if sc.get("ok") else (
        "text-exact-reloc-diff" if sc.get("sections", {}).get(".text") == "ok" else "text-diff")
    return {**out, "flags": used, "pct": sc.get("pct") or 0.0,
            "text": sc.get("sections", {}).get(".text"),
            "reloc": 1 if sc.get("reloc_equal") else 0,
            "size_ok": 1 if d.get("size_match") else 0,
            "cand_bytes": d.get("candidate_bytes"), "retail_bytes": d.get("retail_bytes"),
            "ndiff": d.get("difference_count"), "ok": 1 if sc.get("ok") else 0,
            "verdict": verdict,
            "classes": ",".join(R.classify(obj, retail)[0]) if verdict == "text-exact-reloc-diff" else "",
            "blame": blame, "extra": ",".join(sc.get("extra_sections") or [])}


def write(db_path: str, results: list[dict]) -> None:
    con = sqlite3.connect(db_path)
    con.executescript(SCHEMA)
    for r in results:
        con.execute("""INSERT OR REPLACE INTO cand
            (unit,src,compiler,flags,pct,text,reloc,size_ok,cand_bytes,retail_bytes,
             ndiff,ok,verdict,classes,blame,extra) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)""",
                    (r["unit"], r["src"], r["compiler"], json.dumps(r["flags"]),
                     r["pct"], r.get("text"), r.get("reloc"), r.get("size_ok"),
                     r.get("cand_bytes"), r.get("retail_bytes"), r.get("ndiff"),
                     r["ok"], r["verdict"], r.get("classes"), r.get("blame"),
                     r.get("extra")))
    con.commit()
    con.close()


def need_flags(text: str) -> list[str]:
    return text.split() if text else ["-O4,p"]


LADDER = [
    ["-O4,p"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O3,p"],
    ["-O4,s"],
    ["-O4,p", "-fp_contract", "off"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-inline", "noauto"],
    ["-O4,p", "-schedule", "off"],
    ["-O4,p", "-opt", "nocse"],
    ["-O4,p", "-opt", "nopropagation"],
]
COMPILERS = ["GC/1.3", "GC/2.6", "GC/1.2.5n", "GC/1.0", "GC/2.0", "GC/3.0a3", "GC/2.5"]


def sweep_one(row: dict) -> dict:
    """Score one candidate over the flag/compiler ladder and keep the best build."""
    best = None
    tries = [(row.get("compiler") or "GC/1.3", list(row.get("flags") or ["-O4,p"]))]
    for comp in COMPILERS:
        for flags in LADDER:
            tries.append((comp, flags))
    seen = set()
    for comp, flags in tries:
        key = (comp, tuple(flags))
        if key in seen:
            continue
        seen.add(key)
        r = score_one({**row, "compiler": comp, "flags": flags})
        if best is None or (r.get("pct") or 0) > (best.get("pct") or 0):
            best = r
        if r.get("ok"):
            break
    return best or score_one(row)


def one(unit: str, src: str, compiler: str, flags: list[str]) -> int:
    """Build, chain, score and print the aligned edit list for a single candidate."""
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = Path(M.unit_paths(module, stem)["retail"])
    obj = Path("/var/tmp/w_finish/obj") / f"{module}__{stem}__one.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(Path(src), obj, compiler, flags, retail)
    if not ok:
        print(log[-2000:], file=sys.stderr)
        return 1
    R.chain(obj, retail, module, stem)
    sc = M.score(module, stem, obj)
    print(json.dumps({k: sc.get(k) for k in ("pct", "ok", "reloc_equal",
                                             "extra_sections", "sections")}, indent=1))
    print(insn_diff.align(obj, retail))
    return 0 if sc.get("ok") else 2


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", default="")
    ap.add_argument("--one", default="")
    ap.add_argument("--src", default="")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p", help="space-separated mwcc flags")
    ap.add_argument("--db", default="/var/tmp/w_finish/finish.db")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--detail", default="")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--no-sweep", action="store_true")
    args = ap.parse_args(argv)
    if args.one:
        return one(args.one, args.src, args.compiler, need_flags(args.flags))
    if args.list or not args.manifest:
        con = sqlite3.connect(args.db)
        con.row_factory = sqlite3.Row
        q = "SELECT unit,pct,ndiff,size_ok,reloc,verdict,extra,blame FROM cand"
        rows = con.execute(q).fetchall()
        if args.detail:
            rows = [r for r in rows if r["unit"] == args.detail]
        rows.sort(key=lambda r: (-(r["pct"] or 0), r["ndiff"] or 0))
        for r in rows:
            print(f"{r['pct']:6.2f} d={r['ndiff']} sz={r['size_ok']} rel={r['reloc']} "
                  f"{r['verdict']:22s} {r['unit']}")
            if r["blame"] and r["ndiff"]:
                print(f"        {r['blame'][:300]}")
        return 0
    rows = json.loads(Path(args.manifest).read_text())
    if args.limit:
        rows = rows[: args.limit]
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = list(pool.map(score_one if args.no_sweep else sweep_one, rows))
    write(args.db, results)
    clean = [r for r in results if r["ok"]]
    print(json.dumps({"scored": len(results), "clean": len(clean),
                      "clean_units": [r["unit"] for r in clean]}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
