#!/usr/bin/env python3
"""w_switch lane: lift -> autofix -> sweep -> aligned residual, writing only to its own db.

The wave tools (jt_lane, lift_score, ...) each write the shared project database, which a
read-only wave cannot use. This lane keeps the same measurement but records in
/var/tmp/w_switch/w_switch.db so a dozen units can be screened without touching scratch/.

    python3 tools/w_switch_lane.py --unit main:fn_801BE2FC --compiler GC/1.3 --flag -O4,p
    python3 tools/w_switch_lane.py --unit m2:fn_6_FA40 --sweep
    python3 tools/w_switch_lane.py --unit main:fn_801BE2FC --source c.c --blame 6
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

OUT = Path("/var/tmp/w_switch")
DB = OUT / "w_switch.db"
POST = ("link_alias.py", "reloc_offset_alias.py", "autopost.py")

COMPILERS = ["GC/1.3", "GC/1.2.5n", "GC/1.3.2", "GC/2.6", "GC/1.0", "GC/3.0a3"]
FLAGSETS = [
    ["-O4,p"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-Cpp_exceptions", "off"],
    ["-O4,p", "-opt", "noloop"],
    ["-O4,s"],
]


def db() -> sqlite3.Connection:
    OUT.mkdir(parents=True, exist_ok=True)
    c = sqlite3.connect(DB)
    c.execute("""create table if not exists run(
        ts text default current_timestamp, unit text, compiler text, flags text,
        pct real, size int, retail int, words int, diff int, reloc_ok int,
        sections text, src text)""")
    c.commit()
    return c


def post_chain(obj: Path, retail: Path) -> None:
    import subprocess
    for tool in POST:
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, cwd=ROOT, check=False)


def lift_one(module: str, unit: str) -> Path | None:
    dst = OUT / "lift" / f"{module}__{unit}.c"
    if dst.is_file() and dst.stat().st_size:
        return dst
    try:
        M.lift(module, unit, dst)
    except (Exception, SystemExit):
        return None
    return dst if dst.is_file() else None


def make_compiling(src: Path) -> Path | None:
    fixed = src.with_suffix(".fixed.c")
    if fixed.is_file() and fixed.stat().st_size:
        return fixed
    txt = src.read_text()
    try:
        fx = M.autofix_compile(txt, work=src.with_suffix(".af"))
    except Exception:
        return None
    fixed.write_text(fx)
    return fixed if fixed.is_file() else None


def build_score(module: str, unit: str, src: Path, comp: str,
                flags: list[str]) -> dict | None:
    retail = M.unit_paths(module, unit)["retail"]
    obj = OUT / "obj" / f"{module}__{unit}_{comp.replace('/', '_')}_{abs(hash(tuple(flags))) % 10**6}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, obj, comp, flags)
    if not ok:
        return None
    post_chain(obj, retail)
    try:
        r = M.score(module, unit, obj)
    except SystemExit:
        return None
    r["obj"] = str(obj)
    secs = r.get("sections") or {}
    r["text_ok"] = secs.get(".text") == "ok"
    try:
        d = D.diff(obj, retail, 1)
        r["size"] = d["candidate_bytes"]
        r["retail"] = d["retail_bytes"]
        r["words"] = d["retail_bytes"] // 4
        r["diff"] = d["difference_count"]
        r["first"] = (d["first_differences"] or [{}])[0]
        r["notes"] = d["relocation_deltas"][:2]
    except Exception:
        pass
    return r


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--sweep", action="store_true")
    ap.add_argument("--blame", type=int, default=0)
    args = ap.parse_args(argv)

    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = M.unit_paths(module, stem)["retail"]

    if args.source:
        src = Path(args.source)
    else:
        src = lift_one(module, stem)
        if src is None:
            print(f"{args.unit}: lift failed")
            return 1
        src = make_compiling(src) or src
    print(f"source {src}")

    grid = ([(c, f) for c in COMPILERS for f in FLAGSETS] if args.sweep
            else [(args.compiler, args.flag or ["-O4,p"])])
    best = None
    conn = db()
    for comp, flags in grid:
        r = build_score(module, stem, src, comp, flags)
        if r is None:
            print(f"  {comp} {' '.join(flags)}  COMPILE-FAIL")
            continue
        pct = r.get("pct") or 0.0
        print(f"  {comp:12s} {' '.join(flags):34s} pct={pct:7.2f} "
              f"size={r.get('size')}/{r.get('retail')} reloc={int(bool(r.get('reloc_equal')))} "
              f"text_ok={int(r['text_ok'])}")
        conn.execute("""insert into run(unit,compiler,flags,pct,size,retail,words,diff,
                        reloc_ok,sections,src) values(?,?,?,?,?,?,?,?,?,?,?)""",
                     (args.unit, comp, " ".join(flags), pct, r.get("size"),
                      r.get("retail"), r.get("words"), r.get("diff"),
                      int(bool(r.get("reloc_equal"))),
                      json.dumps(r.get("sections") or {}), str(src)))
        conn.commit()
        key = (r["text_ok"], pct)
        if best is None or key > best[0]:
            best = (key, r, comp, flags, src)
    if best and args.blame:
        _, r, comp, flags, src = best
        print(D.align(Path(r["obj"]), retail, args.blame))
        print(f"best {comp} {' '.join(flags)} pct={r.get('pct'):.2f}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
