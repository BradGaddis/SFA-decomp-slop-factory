#!/usr/bin/env python3
"""Mechanical first pass over a lane's batch: compiler/flag grid, then declaration search.

WHY THIS EXISTS
---------------
A lane that starts by hand-editing a body burns its first hours on a question a machine
answers: is the residual in the source at all, or just the compiler version, a flag, or the
declaration order that decides callee-saved register homes? `body_report` is the metric
(a TUPLE: size, seq, folded, opcode bag), `body_sweep` owns the compiler/flag grid, and
`decl_permute` owns the declaration search. This driver runs all three in one pass and
writes one row per unit per stage into `w_lane311_grind`, so the next lane reads a table
instead of re-running the sweep.

    python3 tools/w_lane311_grind.py --units scratch/work/w_lane311/units.json
    python3 tools/w_lane311_grind.py --units ... --job 3 --jobs 4

Each unit entry is {"unit": "...", "src": "...", "compiler": "...", "flags": [...]}; the
stored best body is filled in by the caller. Nothing is installed; this only measures.
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import db  # noqa: E402

DEFAULT_COMPILERS = "GC/1.2.5n,GC/1.3,GC/1.3.2,GC/2.6"


def run_json(args: list[str]) -> dict | list | None:
    p = subprocess.run([sys.executable, *args], cwd=ROOT, capture_output=True, text=True)
    out = p.stdout.strip()
    if not out:
        return None
    try:
        return json.loads(out)
    except json.JSONDecodeError:
        return None


def baseline(unit: str, src: str, compiler: str, flags: list[str]) -> dict:
    args = ["tools/body_report.py", unit, "--src", src]
    if compiler:
        args += ["--compiler", compiler]
    if flags:
        args += ["--flags", " ".join(flags)]
    d = run_json(args)
    if not isinstance(d, dict):
        return {"stage": "baseline", "unit": unit, "ok": False, "note": "body_report failed"}
    return {
        "stage": "baseline",
        "unit": unit,
        "ok": bool(d.get("built")),
        "compiler": compiler,
        "flags": " ".join(flags),
        "size": d.get("size", {}).get("cand"),
        "retail": d.get("size", {}).get("retail"),
        "seq": d.get("seq_exact"),
        "fold": d.get("folded_exact"),
        "installable": bool(d.get("installable")),
        "src": src,
        "note": "",
    }


def sweep(unit: str, src: str, compilers: str, flagsets: list[list[str]]) -> dict:
    args = ["tools/body_sweep.py", "--unit", unit, "--src", src,
            "--compilers", compilers, "--json", "--top", "1", "--jobs", "6"]
    for f in flagsets:
        args += ["--flags", " ".join(f)]
    d = run_json(args)
    if not isinstance(d, dict):
        return {"stage": "sweep", "unit": unit, "ok": False, "note": "body_sweep failed"}
    rows = d.get("ranked") or []
    best = rows[0] if rows else {}
    return {
        "stage": "sweep",
        "unit": unit,
        "ok": bool(best),
        "compiler": best.get("compiler"),
        "flags": " ".join(best.get("effective_flags") or best.get("flags") or []),
        "size": (best.get("size") or {}).get("cand"),
        "retail": (best.get("size") or {}).get("retail"),
        "seq": best.get("seq_exact"),
        "fold": best.get("folded_exact"),
        "installable": bool(best.get("installable")),
        "src": src,
        "note": f"cells={d.get('measured_cells')}",
    }


def decl(unit: str, src: str, compiler: str, flags: list[str], out: Path) -> dict:
    args = ["tools/decl_permute.py", "--unit", unit, "--source", src,
            "--jobs", "6", "--max", "720", "--out", str(out)]
    if compiler:
        args += ["--compiler", compiler]
    if flags:
        args += ["--flags", " ".join(flags)]
    subprocess.run([sys.executable, *args], cwd=ROOT, capture_output=True, text=True)
    if not out.exists():
        return {"stage": "decl", "unit": unit, "ok": False, "note": "decl_permute wrote nothing"}
    rel = out.relative_to(ROOT) if str(out).startswith(str(ROOT)) else out
    row = baseline(unit, str(rel), compiler, flags)
    row["stage"] = "decl"
    row["note"] = "declaration order search, 720 orders"
    return row


def one(entry: dict, compilers: str, flagsets: list[list[str]], outdir: Path) -> list[dict]:
    unit = entry["unit"]
    src = entry["src"]
    compiler = entry.get("compiler") or ""
    flags = entry.get("flags") or []
    rows = [baseline(unit, src, compiler, flags), sweep(unit, src, compilers, flagsets)]
    best = max(rows, key=lambda r: (r.get("fold") or -1))
    out = outdir / (unit.replace(":", "_") + ".dp.c")
    d = decl(unit, src, best.get("compiler") or compiler,
             (best.get("flags") or "").split() or flags, out)
    rows.append(d)
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--outdir", default="scratch/work/w_lane311/dp")
    ap.add_argument("--job", type=int, default=0, help="0-based slice index")
    ap.add_argument("--jobs", type=int, default=1, help="number of slices")
    ap.add_argument("--compilers", default=DEFAULT_COMPILERS)
    ap.add_argument("--parallel", type=int, default=4)
    args = ap.parse_args(argv)

    entries = json.loads(Path(args.units).read_text())
    mine = entries[args.job::args.jobs]
    outdir = ROOT / args.outdir
    outdir.mkdir(parents=True, exist_ok=True)

    conn = db.connect()
    conn.execute("""CREATE TABLE IF NOT EXISTS w_lane311_grind(
        ts REAL, unit TEXT, stage TEXT, ok INTEGER, compiler TEXT, flags TEXT,
        size INTEGER, retail INTEGER, seq REAL, fold REAL, installable INTEGER,
        src TEXT, note TEXT)""")

    def work(e):
        flagsets = [e.get("flags") or [],
                    (e.get("flags") or []) + ["-Cpp_exceptions", "off"],
                    ["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"],
                    ["-O4,p", "-sdata", "0", "-sdata2", "8", "-Cpp_exceptions", "off"]]
        seen, uniq = set(), []
        for f in flagsets:
            k = tuple(f)
            if k not in seen:
                seen.add(k)
                uniq.append(f)
        return one(e, args.compilers, uniq, outdir)

    with ThreadPoolExecutor(max_workers=args.parallel) as ex:
        for rows in ex.map(work, mine):
            for r in rows:
                conn.execute("INSERT INTO w_lane311_grind VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?)",
                             (__import__("time").time(), r.get("unit"), r.get("stage"),
                              1 if r.get("ok") else 0, r.get("compiler"), r.get("flags"),
                              r.get("size"), r.get("retail"), r.get("seq"), r.get("fold"),
                              1 if r.get("installable") else 0, r.get("src"), r.get("note")))
                print(f"{r.get('unit'):40s} {r.get('stage'):9s} "
                      f"fold={r.get('fold')} seq={r.get('seq')} "
                      f"size={r.get('size')}/{r.get('retail')} "
                      f"{r.get('compiler')} {r.get('note')}", flush=True)
            conn.commit()
    conn.commit()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
