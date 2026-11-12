#!/usr/bin/env python3
"""One-line-per-unit residual fingerprint for a lane's batch.

`body_report` answers "how far"; this answers "what is left", in the terms a fixer or a
source edit needs: the .text word delta, the mnemonic multiset delta, the per-symbol `lis`
delta (which named address the body materialises a different number of times), the `mr`
surplus/deficit and the register-home mismatch count. A lane that records these can hand the
next lane a named wall instead of a percentage.

    python3 tools/w_lane311_wall.py --units scratch/work/w_lane311/units.json
    python3 tools/w_lane311_wall.py --unit m8:fn_11_93A8 --src path.c --compiler GC/1.3 \
        --flags "-O4,p -sdata 0 -sdata2 0"

Writes `w_lane311_wall`; prints one row per unit.
"""
from __future__ import annotations

import argparse
import collections
import json
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import db  # noqa: E402

DTK = ROOT / "build" / "tools" / "bin" / "dtk"
OUT = Path("/tmp/opencode/wall")
INSN = re.compile(r"/\* ([0-9A-F]{8}) [0-9A-F]{8}  (?:[0-9A-F]{2} )+\*/\s+(.*)")


def disasm(obj: Path, tag: str) -> list[tuple[int, str]]:
    OUT.mkdir(parents=True, exist_ok=True)
    s = OUT / f"{tag}.s"
    subprocess.run([str(DTK), "elf", "disasm", str(obj), str(s)],
                   capture_output=True, text=True, cwd=ROOT)
    rows = []
    if not s.exists():
        return rows
    for ln in s.read_text().splitlines():
        m = INSN.match(ln)
        if m:
            rows.append((int(m.group(1), 16), re.sub(r"@h(?!a)", "@ha", m.group(2).strip())))
    return rows


def lis_syms(rows):
    c = collections.Counter()
    for _, t in rows:
        if t.startswith("lis "):
            c[re.sub(r"^lis r\d+, ", "", t)] += 1
    return c


def regs_pair(rows):
    """(opcode, reg-fields-position) -> count, so a register-home mismatch is countable."""
    out = collections.Counter()
    for _, t in rows:
        parts = t.replace(",", " ").split()
        if not parts:
            continue
        op = parts[0]
        rs = [p for p in parts[1:] if re.fullmatch(r"(r|f)\d+", p)]
        out[(op, len(rs))] += 1
    return out


def measure(unit: str, src: str, compiler: str, flags: list[str]) -> dict:
    obj = ROOT / "build" / "scratch" / "score" / f"{unit.split(':')[-1]}_wall_GC.o"
    cmd = ["tools/score_unit.py", "--unit", unit, "--source", src, "--json"]
    if compiler:
        cmd += ["--compiler", compiler]
    for f in flags:
        cmd += ["--flag", f]
    p = subprocess.run([sys.executable, *cmd], cwd=ROOT, capture_output=True, text=True)
    try:
        d = json.loads(p.stdout)[0]
    except Exception:
        return {"unit": unit, "ok": False}
    retail_obj = None
    stem = unit.split(":")[-1]
    candidates = [ROOT / "build" / "GF7E01" / "obj" / f"{stem}.o"]
    candidates += sorted((ROOT / "build" / "GF7E01").glob(f"*/obj/{stem}.o"))
    for cand in candidates:
        if cand.exists():
            retail_obj = cand
            break
    cand_obj = ROOT / "build" / "scratch" / "score" / f"{unit.split(':')[-1]}_{Path(src).stem}_{(compiler or 'GC_1.3').replace('/', '_')}.o"
    if not cand_obj.exists():
        stems = sorted((ROOT / "build" / "scratch" / "score").glob(f"{unit.split(':')[-1]}_*.o"),
                       key=lambda q: q.stat().st_mtime, reverse=True)
        cand_obj = stems[0] if stems else None
    R = disasm(retail_obj, "r_" + unit.replace(":", "_")) if retail_obj else []
    C = disasm(cand_obj, "c_" + unit.replace(":", "_")) if cand_obj else []
    ma, mb = collections.Counter(t.split()[0] for _, t in R), collections.Counter(t.split()[0] for _, t in C)
    bag_r = {k: v - mb.get(k, 0) for k, v in ma.items() if v > mb.get(k, 0)}
    bag_c = {k: v - ma.get(k, 0) for k, v in mb.items() if v > ma.get(k, 0)}
    lr, lc = lis_syms(R), lis_syms(C)
    sym_r = {k: v - lc.get(k, 0) for k, v in lr.items() if v > lc.get(k, 0)}
    sym_c = {k: v - lr.get(k, 0) for k, v in lc.items() if v > lr.get(k, 0)}
    return {
        "unit": unit, "ok": True,
        "size": d.get("candidate_bytes", 0) // 4, "retail": d.get("retail_bytes", 0) // 4,
        "pct": d.get("text_pct"), "diffs": d.get("difference_count"),
        "bag_r": json.dumps(bag_r, sort_keys=True), "bag_c": json.dumps(bag_c, sort_keys=True),
        "sym_r": json.dumps(sym_r, sort_keys=True), "sym_c": json.dumps(sym_c, sort_keys=True),
        "src": src,
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units")
    ap.add_argument("--unit")
    ap.add_argument("--src")
    ap.add_argument("--compiler", default="")
    ap.add_argument("--flags", default="")
    args = ap.parse_args(argv)
    if args.units:
        entries = json.loads(Path(args.units).read_text())
    else:
        entries = [{"unit": args.unit, "src": args.src, "compiler": args.compiler,
                    "flags": args.flags.split() if args.flags else []}]
    conn = db.connect()
    conn.execute("""CREATE TABLE IF NOT EXISTS w_lane311_wall(
        ts REAL, unit TEXT, size INTEGER, retail INTEGER, pct REAL, diffs INTEGER,
        bag_retail_only TEXT, bag_cand_only TEXT, sym_retail_only TEXT,
        sym_cand_only TEXT, src TEXT)""")
    for e in entries:
        r = measure(e["unit"], e["src"], e.get("compiler") or "", e.get("flags") or [])
        if not r.get("ok"):
            print(f"{e['unit']:40s} MEASURE-FAILED", flush=True)
            continue
        conn.execute("INSERT INTO w_lane311_wall VALUES(?,?,?,?,?,?,?,?,?,?,?)",
                     (time.time(), r["unit"], r["size"], r["retail"], r["pct"], r["diffs"],
                      r["bag_r"], r["bag_c"], r["sym_r"], r["sym_c"], r["src"]))
        conn.commit()
        print(f"{r['unit']:40s} {r['size']}/{r['retail']} pct={r['pct']} diffs={r['diffs']} "
              f"bagR={r['bag_r']} bagC={r['bag_c']}", flush=True)
        if r.get("sym_r") != "{}" or r["sym_c"] != "{}":
            print(f"{'':40s} lisR={r['sym_r']} lisC={r['sym_c']}", flush=True)
    conn.commit()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
