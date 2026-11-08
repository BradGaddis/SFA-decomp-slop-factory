#!/usr/bin/env python3
"""Re-measure units whose candidate body never compiled, after a declaration repair.

The database records 1,881 open units as `no-compiling-body`: every lane that ever looked
at them stopped at the compiler, so their score was never measured. A large part of that is
mechanical, not structural — the body calls callees and touches globals that are simply not
declared in the translation unit, and mwcc reports one undefined identifier per run, which
is why the old repair path gave up. This tool:

  1. finds the best existing body for each open unit (the m2c lift corpus and the scaffold
     repair trees, several variants per unit);
  2. adds an `extern u32 name();` / `extern u32 name;` for every undefined identifier the
     compiler names, in a loop, so a body with thirty undeclared symbols costs thirty
     compiler runs once and then compiles forever;
  3. scores it under the unit's registered recipe and a small set of proven variants;
  4. writes the best result to `rescore_fix`.

Nothing is installed. A row with ok=1 and best_pct=100 is a byte-exact unit.

    python3 tools/lift_repair_rescore.py --module m4 --jobs 10
    python3 tools/lift_repair_rescore.py --module main --jobs 10 --limit 300
"""
from __future__ import annotations

import argparse
import json
import multiprocessing as mp
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch/data/project.db"
CFG = ROOT / "config" / "GF7E01"
UNDEF = re.compile(r"undefined identifier '([^']+)'")
IDENT = re.compile(r"\b((?:fn_|FUN_|lbl_|DAT_|PTR_|UNK_|sub_|jumptable_|jpt_|caseD_|"
                   r"switchD_|LAB_|thunk_|obj_)[A-Za-z0-9_]*)\b")

CANDIDATE_DIRS = [
    ROOT / "build" / "scratch" / "lift",
    Path("/var/tmp/w_scaffold/fixed2"),
    Path("/var/tmp/w_scaffold/fixed"),
]

VARIANTS = [
    ("", []),
    ("-nop", ["-O4"]),
    ("-nopee", ["-O4,p", "-opt", "nopeephole"]),
    ("-sched-off", ["-O4,p", "-schedule", "off"]),
    ("-nocse", ["-O4,p", "-opt", "nocse"]),
]
COMPILERS = ["GC/1.3", "GC/2.6", "GC/3.0a3", "GC/1.2.5n", "GC/1.0"]


def load_recipes() -> tuple[dict, dict]:
    return (json.loads((CFG / "unit_mw.json").read_text()),
            json.loads((CFG / "unit_flags.json").read_text()))


def find_body(module: str, unit: str, known_src: str = "") -> Path | None:
    """Best known source first (wall_atlas registers it), then the repair corpora."""
    if known_src and Path(known_src).is_file():
        return Path(known_src)
    prefix = f"{module}__{unit}"
    for d in CANDIDATE_DIRS:
        for cand in (d / f"{prefix}.c", d / "src" / f"{prefix}.c", d / f"{prefix}.cp"):
            if cand.is_file():
                return cand
    return None


def declare(body: str, module: str, unit: str, work: Path, compiler: str,
            flags: list[str]) -> Path | None:
    """Write the body with externs for every symbol it names, then compile until clean."""
    name = f"{module}__{unit}.c"
    src = work / name
    text = body if '#include' in body.splitlines()[0] else '#include "types.h"\n' + body
    obj = work / f"{module}__{unit}.o"
    src.write_text(text)
    seen: set[str] = set()
    for _ in range(60):
        ok, log = M.build(src, obj, compiler, flags)
        if ok:
            return src
        names = [n for n in dict.fromkeys(UNDEF.findall(log)) if n not in seen]
        if not names:
            return src          # different error class: leave it to the scorer
        add = []
        for n in names:
            seen.add(n)
            add.append(f"extern u32 {n}();" if re.search(rf"\b{re.escape(n)}\s*\(", text)
                       else f"extern u32 {n};")
        text = text.replace('#include "types.h"',
                            '#include "types.h"\n' + "\n".join(add), 1) \
            if '#include "types.h"' in text else "\n".join(add) + "\n" + text
        src.write_text(text)
    return src


def work_one(job) -> dict:
    module, unit, mw, fl, known_src = job
    src0 = find_body(module, unit, known_src)
    if src0 is None:
        return {"module": module, "unit": unit, "best_pct": None, "why": "no body"}
    retail = M.unit_paths(module, unit)["retail"]
    if not retail.is_file():
        return {"module": module, "unit": unit, "best_pct": None, "why": "no retail"}
    work = Path("/var/tmp/w_rescue") / module / unit
    work.mkdir(parents=True, exist_ok=True)
    reg_c = mw.get(unit) or "GC/1.3"
    reg_f = fl.get(unit) or ["-O4,p"]
    best = {"module": module, "unit": unit, "src": str(src0), "best_pct": -1.0,
            "compiler": "", "flags": "", "reloc": 0, "extra": "", "ok": 0, "why": ""}
    for comp in dict.fromkeys([reg_c] + COMPILERS):
        base = reg_f if comp == reg_c else ["-O4,p"]
        for _tag, extra in VARIANTS:
            trimmed = [f for f in base if not (extra and f.startswith("-O"))]
            flags = M.with_module_flags(module, trimmed + extra)
            try:
                src = declare(src0.read_text(errors="replace"), module, unit, work,
                              comp, flags)
            except Exception as e:                       # noqa: BLE001
                best["why"] = f"repair: {e}"[:160]
                continue
            if src is None:
                continue
            obj = work / f"{module}__{unit}.o"
            ok, log, used = M.build_like_install(src, obj, comp, flags, retail)
            if not ok:
                best["why"] = (log.strip().splitlines() or ["?"])[-1][:160]
                continue
            sc = M.score(module, unit, obj, retail)
            pct = float(sc.get("pct") or 0.0)
            if pct > best["best_pct"]:
                best.update({"best_pct": pct, "compiler": comp, "flags": " ".join(used),
                             "reloc": int(bool(sc.get("reloc_equal"))),
                             "extra": ",".join(sc.get("extra_sections") or []),
                             "src": str(src), "why": ""})
            if sc.get("ok") and sc.get("reloc_equal"):
                best.update({"best_pct": 100.0, "ok": 1})
                break
        if best["ok"]:
            break
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", required=True)
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--min-pct", type=float, default=0.0,
                    help="skip units whose wall_atlas best_pct is already this high")
    ap.add_argument("--near", type=float, default=0.0,
                    help="only units whose wall_atlas best_pct is at least this value "
                         "(the near-miss corpus)")
    ap.add_argument("--table", default="rescore_fix")
    a = ap.parse_args(argv)
    mw, fl = load_recipes()
    conn = sqlite3.connect(DB)
    known = {r[0]: (r[1], r[2]) for r in conn.execute(
        "SELECT unit, best_pct, best_src FROM wall_atlas_unit")}
    names = [r[0] for r in conn.execute(
        "SELECT name FROM unit WHERE module=? AND status!='matched' ORDER BY name", (a.module,))]
    jobs = []
    for u in names:
        pct, src = known.get(u, (0.0, "") or (0.0, ""))
        if a.min_pct and (pct or 0) >= a.min_pct:
            continue
        if a.near and (pct or 0) < a.near:
            continue
        jobs.append((a.module, u, mw, fl, src or ""))
    if a.limit:
        jobs = jobs[:a.limit]
    conn.execute(f"""CREATE TABLE IF NOT EXISTS {a.table} (
        module TEXT, unit TEXT, best_pct REAL, compiler TEXT, flags TEXT, src TEXT,
        reloc INTEGER, extra TEXT, why TEXT, ok INTEGER, ts REAL,
        PRIMARY KEY (module, unit))""")
    print(f"lift_repair_rescore: {len(jobs)} open {a.module} units", flush=True)
    done = exact = 0
    with mp.Pool(a.jobs) as pool:
        for r in pool.imap_unordered(work_one, jobs):
            conn.execute(
                f"INSERT OR REPLACE INTO {a.table} (module,unit,best_pct,compiler,flags,src,"
                "reloc,extra,why,ok,ts) VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (r["module"], r["unit"], r["best_pct"], r.get("compiler", ""),
                 r.get("flags", ""), r.get("src", ""), r.get("reloc", 0),
                 r.get("extra", ""), r.get("why", ""), r.get("ok", 0), time.time()))
            done += 1
            exact += int(r.get("ok") or 0)
            if done % 25 == 0:
                conn.commit()
                print(f"  .. {done}/{len(jobs)}  exact={exact}", flush=True)
    conn.commit()
    print(f"lift_repair_rescore: {done} measured, {exact} exact -> {a.table}", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
