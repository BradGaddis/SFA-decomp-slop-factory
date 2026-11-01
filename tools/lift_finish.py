#!/usr/bin/env python3
"""Finish m2c lifts automatically: repair, profile, then hill-climb to byte-exact.

`tools/lift_batch.py` stops at "best compiler and flags" and hands the draft to a human. Most
of those drafts are one expression away from exact, so the last step is mechanical: after the
lift and the compile repairs, search the small semantic-preserving mutations (statement order,
operand order, signedness, temp folding, parenthesisation, parameter width) with the score as
the objective, and keep only a strictly improving candidate.

The result is the same shape `tools/install_units.py` consumes, plus a per-unit record so the
next wave starts from the best draft instead of the raw lift.

    python3 tools/lift_finish.py --module main --band 1024 --band-min 256 --limit 60 --jobs 6
    python3 tools/lift_finish.py --units fn_801AAEE8 fn_801824C4

Measured yield is recorded per (blocker, band) in the `attempt` table, so a wave can tell
whether this lane is still worth its compile budget before spending it.
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "liftfin"

COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]
FLAGSETS = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O4,s"], ["-O3,s"],
            ["-O4,p", "-sdata", "0"], ["-O4,p", "-opt", "nopeephole"]]


def variants(text: str) -> list[tuple[str, str]]:
    """Semantics-preserving rewrites that change MWCC's expression trees."""
    out: list[tuple[str, str]] = []
    lines = text.splitlines()
    # adjacent statement swap
    for i in range(len(lines) - 1):
        a, b = lines[i], lines[i + 1]
        if (a.rstrip().endswith(";") and b.rstrip().endswith(";") and a.strip() and b.strip()
                and not a.strip().startswith(("if", "for", "while", "}", "return", "goto"))
                and not b.strip().startswith(("if", "for", "while", "}", "return", "goto"))
                and a.startswith("    ") and b.startswith("    ")
                and not a.lstrip().startswith(("}", "{", "block_", "loop_"))):
            out.append(("swap", "\n".join(lines[:i] + [b, a] + lines[i + 2:]) + "\n"))
    # commutative operand swap
    binop = re.compile(r"(?P<a>[A-Za-z_]\w*(?:\[\w+\]|->\w+|\.\w+)*)\s*(?P<op>[+*&|^])\s*(?P<b>[A-Za-z_]\w*(?:\[\w+\]|->\w+|\.\w+)*)")
    for m in binop.finditer(text):
        out.append(("commute", text[:m.start()] + f"{m.group('b')} {m.group('op')} {m.group('a')}" + text[m.end():]))
    # signedness on casts
    for m in re.finditer(r"\(s32\)", text):
        out.append(("cast-u32", text[:m.start()] + "(u32)" + text[m.end():]))
    for m in re.finditer(r"\(u32\)", text):
        out.append(("cast-s32", text[:m.start()] + "(s32)" + text[m.end():]))
    # parameter width: u32 <-> s32 in the definition head
    head = re.search(r"^[A-Za-z_][\w \*]*\b(\w+)\s*\(([^)]*)\)\s*\{", text, re.M)
    if head:
        params = head.group(2)
        for old, new in (("u32", "s32"), ("s32", "u32"), ("u8", "u32"), ("s16", "s32")):
            if old in params:
                out.append(("param", text[:head.start(2)] + params.replace(old, new) + text[head.end(2):]))
                break
    # fold a single-use temp into its use
    for i, line in enumerate(lines):
        m = re.match(r"\s+(\w+) = (.+);$", line)
        if not m:
            continue
        name, expr = m.group(1), m.group(2)
        if sum(len(re.findall(rf"\b{name}\b", l)) for l in lines[i + 1:]) != 1:
            continue
        body = "\n".join(lines[:i] + lines[i + 1:])
        out.append(("inline-temp", re.sub(rf"\b{name}\b", f"({expr})", body, count=1) + "\n"))
    return out


def one(job: tuple[str, str]) -> dict | None:
    module, unit = job
    OUT.mkdir(parents=True, exist_ok=True)
    stem = f"{module}__{unit}"
    src = OUT / f"{stem}.c"
    obj = OUT / f"{stem}.o"
    try:
        M.lift(module, unit, src)
    except SystemExit:
        return None
    text = src.read_text()
    if not M.build(src, obj, "GC/1.3", ["-O4,p"])[0]:
        fixed = M.autofix_compile(text)
        if not fixed:
            return None
        text = fixed
        src.write_text(text)
        if not M.build(src, obj, "GC/1.3", ["-O4,p"])[0]:
            return None
    best = {"pct": -1.0, "compiler": "GC/1.3", "flags": ["-O4,p"]}
    for comp in COMPILERS:
        for flags in FLAGSETS:
            if not M.build(src, obj, comp, flags)[0]:
                continue
            r = M.score(module, unit, obj)
            if (r.get("pct") or 0.0) > best["pct"]:
                best = {"pct": r["pct"], "compiler": comp, "flags": flags}
    exact = lambda r: (r.get("pct") == 100.0 and r.get("reloc_equal")
                       and not r.get("extra_sections"))
    if not M.build(src, obj, best["compiler"], best["flags"])[0]:
        return None
    r = M.score(module, unit, obj)
    if exact(r):
        name = f"{stem}.c"
        keep = OUT / name
        keep.write_text(src.read_text())
        return {"unit": f"{module}:{unit}" if module != "main" else unit, "src": str(keep),
                "compiler": best["compiler"], "flags": best["flags"], "pct": 100.0, "exact": True}
    for _round in range(3):
        improved = False
        for tag, cand in variants(text):
            path = OUT / f"{stem}.{tag}.c"
            path.write_text(cand)
            if not M.build(path, obj, best["compiler"], best["flags"])[0]:
                continue
            r = M.score(module, unit, obj)
            pct = r.get("pct") or 0.0
            if pct > best["pct"]:
                best["pct"] = pct
                text = cand
                src.write_text(text)
                improved = True
                if exact(r):
                    keep = OUT / f"{stem}.c"
                    keep.write_text(text)
                    return {"unit": f"{module}:{unit}" if module != "main" else unit,
                            "src": str(keep), "compiler": best["compiler"],
                            "flags": best["flags"], "pct": 100.0, "exact": True}
                break
        if not improved:
            break
    return {"unit": f"{module}:{unit}" if module != "main" else unit, "src": str(src),
            "compiler": best["compiler"], "flags": best["flags"],
            "pct": best["pct"], "exact": False}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--band", type=int, default=1024)
    ap.add_argument("--band-min", type=int, default=256)
    ap.add_argument("--blocker", default="text")
    ap.add_argument("--units", nargs="*")
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    ap.add_argument("--best", default=str(OUT / "best.json"))
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    if args.units:
        jobs = [(args.module, u) for u in args.units]
    else:
        q = ("SELECT module, unit FROM queue WHERE blocker = ? AND band <= ? AND bytes >= ?"
             " AND module = ? ORDER BY bytes ASC LIMIT ?")
        jobs = conn.execute(q, (args.blocker, args.band, args.band_min, args.module,
                                args.limit)).fetchall()
    if not jobs:
        print("empty work list")
        return 0
    hits: list[dict] = []
    near: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            if not res:
                continue
            conn.execute("INSERT INTO attempt (ts, unit, approach, tool, match_pct, bytes_equal,"
                         " notes) VALUES (strftime('%s','now'), ?, 'lift-finish', 'lift_finish',"
                         " ?, 0, ?)", (res["unit"], res["pct"], res["src"]))
            if res["exact"]:
                hits.append(res)
                print(f"  exact {res['unit']} {res['compiler']} {' '.join(res['flags'])}")
            else:
                near.append(res)
    conn.commit()
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(hits, indent=1) + "\n")
    Path(args.best).write_text(json.dumps(sorted(near, key=lambda x: -x["pct"]), indent=1) + "\n")
    print(f"{len(hits)} exact / {len(jobs)} attempted -> {args.manifest}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
