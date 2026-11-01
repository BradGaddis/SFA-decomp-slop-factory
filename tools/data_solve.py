#!/usr/bin/env python3
"""Score data-unit candidates in bulk and say why the ones that miss, miss.

`data_transcribe.py` emits up to three candidate sources per data unit (padding kept,
dropped, or kept only where mwcc can reproduce it); `data_gen.py` emits one. Nothing
decided which candidate a unit needs, or what is left when none of them scores. This
compiles every candidate under the small set of compiler/flag combinations data units
have actually needed, applies the object-level fixes the build itself applies
(data_fix / data_sym / autopost), scores each result against the retail split object with
`match.score`, and writes:

* a manifest of the units that scored exactly (ready for `install_units.py`), and
* a report, one row per unit, with the measured reason it stayed open: match percent,
  which sections differ, the first differing offset, whether relocations and NOBITS
  symbol layouts agree, and the exact compiler/flags that got closest.

The report is also written into the project database (`data_solve`) so the next wave
reads a query instead of a text file.

    python3 tools/data_solve.py --candidates /var/tmp/w_data2/cand.json \
        --out /var/tmp/w_data2/solve.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

WORK = ROOT / "build" / "scratch" / "solve"
DB = ROOT / "scratch" / "data" / "project.db"

# Data units carry no code, so the optimiser level does not matter; what does matter is the
# small-data threshold (whether a sub-8-byte object lands in .sdata/.sbss or stays in the
# section the split unit actually owns) and the compiler version, which changes only the
# .comment stamp. These are the combinations that have scored exact in this project.
COMBOS = [
    ("GC/1.3", ["-O4,p"]),
    ("GC/1.3", ["-O4,p", "-sdata", "0"]),
    ("GC/2.6", ["-O4,p"]),
    ("GC/2.6", ["-O4,p", "-sdata", "0"]),
    ("GC/1.3", ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    ("GC/1.3", ["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"]),
]


def post_steps(obj: Path, module: str, stem: str) -> None:
    """The same object-level chain the build runs for an auto data unit.

    In order: data_fix (drop .comment, take retail's section alignment), data_reloc (repoint
    mwcc's same-section alias relocations at the named symbol) and data_sym (rename symbols to
    dtk's names). The build runs no autopost/link_alias for these units, so neither does this:
    verifying a different chain than the build applies is how a wave believes a unit is ready.
    """
    retail = M.unit_paths(module, stem)["retail"]
    steps = [("data_fix.py", [str(obj), stem, "--force"]),
             ("data_reloc.py", [str(obj)]),
             ("data_sym.py", [str(obj), str(retail)])]
    for tool, args in steps:
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), *args], capture_output=True, check=False)


def build_post(module: str, stem: str) -> str:
    """The post chain for the real build, with the paths configure.py will compile to."""
    if module == "main":
        obj = f"build/GF7E01/src/{stem}.o"
        retail = f"build/GF7E01/obj/{stem}.o"
    else:
        obj = f"build/GF7E01/{module}/src/{stem}.o"
        retail = f"build/GF7E01/{module}/obj/{stem}.o"
    return (f"$python tools/data_fix.py {obj} {stem} --force"
            f" && $python tools/data_reloc.py {obj}"
            f" && $python tools/data_sym.py {obj} {retail}")


def one(cand: dict) -> dict:
    module, stem = cand["module"], cand["unit"]
    src = Path(cand["src"])
    if not src.is_file():
        return {**cand, "ok": False, "why": "candidate source missing"}
    WORK.mkdir(parents=True, exist_ok=True)
    best = None
    tried = []
    for compiler, flags in COMBOS:
        # One object per candidate, not per unit: a unit has up to three candidates and the
        # pool runs them concurrently, so a shared path lets one worker read an object another
        # is rewriting (FileNotFoundError on the score).
        obj = WORK / f"{module}__{stem}__{src.parent.name}.o"
        ok, log = M.build(src, obj, compiler, flags)
        if not ok:
            tried.append({"compiler": compiler, "flags": flags, "why": "does not compile"})
            continue
        post_steps(obj, module, stem)
        r = M.score(module, stem, obj)
        entry = {"compiler": compiler, "flags": flags, "pct": r.get("pct"),
                 "sections": {k: v for k, v in r.get("sections", {}).items() if v != "ok"},
                 "reloc_equal": r.get("reloc_equal"),
                 "extra_sections": r.get("extra_sections"),
                 "first_diff": r.get("first_diff")}
        tried.append(entry)
        good = (r.get("ok") and r.get("pct") == 100.0 and r.get("reloc_equal")
                and not r.get("extra_sections"))
        if good:
            return {**cand, "ok": True, "compiler": compiler, "flags": flags,
                    "pct": 100.0, "post": build_post(module, stem), "tried": tried}
        # Symbol names are the last difference: renaming our object's symbols to retail's
        # dtk names changes no byte and no relocation kind, only the string table.
        if not good and r.get("ok") is False and r.get("reloc_equal") is False:
            t = ROOT / "tools" / "data_sym.py"
            if t.is_file():
                subprocess.run([sys.executable, str(t), str(obj),
                                str(M.unit_paths(module, stem)["retail"])],
                               capture_output=True, check=False)
                r2 = M.score(module, stem, obj)
                if (r2.get("ok") and r2.get("pct") == 100.0 and r2.get("reloc_equal")
                        and not r2.get("extra_sections")):
                    return {**cand, "ok": True, "compiler": compiler, "flags": flags,
                            "pct": 100.0, "post": build_post(module, stem), "tried": tried}
        if best is None or (r.get("pct") or 0) > (best.get("pct") or 0):
            best = entry
    return {**cand, "ok": False, "tried": tried, "best": best or {},
            "why": (best or {}).get("why") or "no candidate scored exactly"}


def report(rows: list[dict]) -> None:
    conn = sqlite3.connect(DB)
    conn.execute("""CREATE TABLE IF NOT EXISTS data_solve(
        ts REAL, module TEXT, name TEXT, size INTEGER, ok INTEGER, pct REAL,
        compiler TEXT, flags TEXT, sections TEXT, reloc_equal INTEGER,
        extra_sections TEXT, first_diff INTEGER, why TEXT)""")
    for r in rows:
        b = r.get("best") or {}
        conn.execute(
            "INSERT INTO data_solve(ts,module,name,size,ok,pct,compiler,flags,sections,"
            "reloc_equal,extra_sections,first_diff,why) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (time.time(), r.get("module"), r.get("unit"), r.get("size"),
             1 if r.get("ok") else 0, r.get("pct") or b.get("pct"),
             r.get("compiler") or b.get("compiler"),
             json.dumps(r.get("flags") or b.get("flags") or []),
             json.dumps(b.get("sections") or {}),
             1 if b.get("reloc_equal") else 0,
             json.dumps(b.get("extra_sections") or []),
             b.get("first_diff"), r.get("why") or ""))
    conn.commit()
    conn.close()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--candidates", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--no-db", action="store_true")
    args = ap.parse_args(argv)
    cands = json.loads(Path(args.candidates).read_text())
    rows: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(one, cands, chunksize=1):
            rows.append(res)
    hits = [{"unit": f"{r['module']}:{r['unit']}" if r["module"] != "main" else r["unit"],
             "src": r["src"], "compiler": r["compiler"], "flags": r["flags"],
             **({"post": r["post"]} if r.get("post") else {})}
            for r in rows if r.get("ok")]
    Path(args.out).write_text(json.dumps(hits, indent=1) + "\n")
    path = Path(str(args.out).replace(".json", "_report.json"))
    path.write_text(json.dumps(rows, indent=1) + "\n")
    if not args.no_db:
        report(rows)
    print(f"{len(hits)} exact of {len(rows)} candidates -> {args.out}")
    for r in rows:
        if not r.get("ok"):
            b = r.get("best") or {}
            print(f"  open {r['module']}:{r['unit']} {r.get('size')}B "
                  f"best={b.get('pct')}% sections={b.get('sections')} "
                  f"reloc={b.get('reloc_equal')} extra={b.get('extra_sections')} "
                  f"first_diff={b.get('first_diff')}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
