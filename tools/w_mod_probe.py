#!/usr/bin/env python3
"""Measure one candidate body against one unit under a matrix of recipes.

`lever_sweep` answers the same question cheaply but compiles without the
project base flags, so its word counts do not line up with what the installer
will build (a unit that measures 0/33 there scores 30 % here). This tool
compiles with `match.CFLAGS` exactly like an install, scores with `match.score`,
and prints the first differing word for each recipe, so a body can be iterated
against the real compiler recipe without a full `unit_score` round trip.

    python3 tools/w_mod_probe.py m0:fn_4_34C8 /var/tmp/w_mod/m0/v/c.c
    python3 tools/w_mod_probe.py m0:fn_4_34C8 c.c --compilers GC/1.3 GC/1.2.5n
    python3 tools/w_mod_probe.py m0:fn_4_34C8 c.c --optimize   # flag sets too

Every measurement is one row in scratch/data/project.db:w_mod_probe.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_mod_probe (
  ts real, unit text, src text, compiler text, flags text, built int, pct real,
  reloc int, first_diff int, retail_insn text, cand_insn text);
"""

COMPILERS = ["GC/1.0", "GC/1.1", "GC/1.1p1", "GC/1.2.5", "GC/1.2.5n",
             "GC/1.3", "GC/2.0", "GC/2.6", "GC/3.0a3"]
FLAGSETS: dict[str, list[str]] = {
    "O4p": ["-O4,p"],
    "O4s": ["-O4,s"],
    "O3p": ["-O3,p"],
    "O3s": ["-O3,s"],
    "O2p": ["-O2,p"],
    "O1p": ["-O1,p"],
    "noprop": ["-O4,p", "-opt", "nopropagation"],
    "nocse": ["-O4,p", "-opt", "nocse"],
    "nopeep": ["-O4,p", "-opt", "nopeephole"],
    "nosched": ["-O4,p", "-opt", "noschedule"],
    "noglobal": ["-O4,p", "-opt", "noglobal"],
    "lmw_off": ["-O4,p", "-use_lmw_stmw", "off"],
    "noinline": ["-O4,p", "-inline", "off"],
}


def unit_paths(unit: str) -> tuple[str, str]:
    mod, name = unit.split(":", 1) if ":" in unit else ("main", unit)
    return mod, name


def insn_word(obj: Path, off: int) -> str:
    import subprocess  # noqa: PLC0415
    out = subprocess.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "-EB",
                          f"--start-address={off}", f"--stop-address={off + 4}",
                          str(obj)], capture_output=True, text=True).stdout
    for line in out.splitlines():
        if line.startswith(" ") and ":\t" in line:
            return line.split("\t", 2)[-1].strip()
    return "-"


def measure(unit: str, src: Path, comp: str, tag: str, flags: list[str]) -> dict:
    mod, name = unit_paths(unit)
    paths = M.unit_paths(mod, name)
    retail = paths["retail"]
    tmp = Path(tempfile.mkdtemp(prefix="probe-")) / f"{name}.o"
    # A REL module was built with small data off (no SDA21 anywhere in its
    # relocations); scoring it under main's memory model cannot match.
    if mod != "main":
        flags = list(flags) + ["-sdata", "0", "-sdata2", "0"]
    ok, log = M.build(src, tmp, comp, flags)
    rec = {"unit": unit, "src": str(src), "compiler": comp, "flags": tag,
           "built": int(ok), "pct": 0.0, "reloc": 0, "first_diff": None,
           "retail_insn": "", "cand_insn": ""}
    if not ok:
        rec["retail_insn"] = (log or "").strip().splitlines()[-1][:200] if log else "no log"
        return rec
    sc = M.score(mod, name, tmp, retail)
    rec["pct"] = sc.get("pct") or 0.0
    rec["reloc"] = int(bool(sc.get("reloc_equal")))
    fd = sc.get("first_diff")
    if fd is not None and fd < 1 << 30:
        rec["first_diff"] = fd
        rec["retail_insn"] = insn_word(retail, fd)
        rec["cand_insn"] = insn_word(tmp, fd)
    return rec


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--compilers", nargs="*", default=["GC/1.3"])
    ap.add_argument("--flagsets", nargs="*", default=["O4p"])
    ap.add_argument("--optimize", action="store_true",
                    help="stage flags: every set at the best-scoring compiler")
    ap.add_argument("--jobs", type=int, default=4)
    args = ap.parse_args(argv)
    src = Path(args.src)
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)

    jobs = [(c, t) for c in args.compilers for t in args.flagsets]
    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        rows = list(pool.map(lambda ct: measure(args.unit, src, ct[0], ct[1],
                                               FLAGSETS.get(ct[1], [])), jobs))
    best = None
    for r in rows:
        print(f"{r['compiler']:10} {r['flags']:9} "
              f"pct={r['pct']:6.2f} reloc={r['reloc']} "
              f"diff={r['first_diff']} {r['retail_insn']!r} vs {r['cand_insn']!r}")
        if best is None or (r["pct"], r["reloc"]) > (best["pct"], best["reloc"]):
            best = r
    ts = time.time()
    for r in rows:
        conn.execute("insert into w_mod_probe values (?,?,?,?,?,?,?,?,?,?,?)",
                     (ts, r["unit"], r["src"], r["compiler"], r["flags"],
                      r["built"], r["pct"], r["reloc"], r["first_diff"],
                      r["retail_insn"], r["cand_insn"]))
    conn.commit()
    if best:
        print("best", json.dumps({k: best[k] for k in
                                  ("compiler", "flags", "pct", "reloc")}))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
