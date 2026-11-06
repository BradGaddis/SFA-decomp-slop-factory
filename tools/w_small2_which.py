#!/usr/bin/env python3
"""Why a 100 %-text candidate still fails: bucket the residual so repairs can be batched.

`w_small2_recipe` has a `sections` bucket: bodies whose `.text` is byte-identical to retail
but whose object is refused for something else - an extra `.sdata2`, a `.bss` symbol layout,
a defined-symbol set that names a helper retail kept local, a relocation to a different
symbol. Those are *mechanical* differences, unlike a text residual, and each class has one
repair, so bucketing them is the difference between 209 separate investigations and a handful
of rules.

    python3 tools/w_small2_which.py -j 12
    python3 tools/w_small2_which.py --show sections
"""
from __future__ import annotations

import argparse
import io
import multiprocessing as mp
import os
import re
import sqlite3
import sys
import time
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_small2_sweep as S  # noqa: E402


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    c.execute("""CREATE TABLE IF NOT EXISTS w_small2_why (
        unit TEXT PRIMARY KEY, compiler TEXT, flags TEXT, reason TEXT, detail TEXT, ts REAL)""")
    c.commit()
    return c


def buckets(text: str) -> str:
    """A stable class name for the residual, from `unit_sections`' own words."""
    t = text.lower()
    for key, name in (
            ("asm block", "asm-block"),
            ("relocations differ", "reloc"),
            ("defined symbols", "symbols"),
            (".bss: symbol layout", "bss-layout"),
            (".bss: candidate", "bss-size"),
            (".sbss", "sbss"),
            ("extra section", "extra-section"),
            (".sdata2", "sdata2"),
            (".data", "data"),
            (".rodata", "rodata"),
            ("extab", "extab"),
            ("stale", "stale"),
            ("does not compile", "nocompile"),
    ):
        if key in t:
            return name
    return "other"


def work(job: dict) -> dict:
    from unit_sections import one  # noqa: PLC0415
    buf = io.StringIO()
    try:
        with redirect_stdout(buf):
            rc = one(job["unit"], job["src"], job["compiler"], job["flags"].split(), "")
    except Exception as exc:  # noqa: BLE001
        return {"unit": job["unit"], "compiler": job["compiler"], "flags": job["flags"],
                "reason": "raised", "detail": repr(exc), "rc": 2}
    text = buf.getvalue()
    return {"unit": job["unit"], "compiler": job["compiler"], "flags": job["flags"],
            "reason": "exact" if rc == 0 else buckets(text), "detail": text.strip()[:900],
            "rc": rc}


def _init(root: str) -> None:
    os.environ["MWCC_TMP"] = root


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--show", default=None)
    ap.add_argument("-j", "--jobs", type=int, default=max(2, os.cpu_count() - 4))
    a = ap.parse_args(argv)
    c = conn()
    if a.show:
        rows = c.execute("SELECT unit, reason, detail FROM w_small2_why WHERE reason=? "
                         "ORDER BY unit", (a.show,)).fetchall()
        for unit, reason, detail in rows[:25]:
            print(f"== {unit} [{reason}]")
            print("   " + (detail or "").replace("\n", "\n   ")[:400])
        print(f"{len(rows)} unit(s) in bucket {a.show}")
        return 0
    rows = c.execute(
        "SELECT unit, compiler, flags FROM w_small2_recipe "
        "WHERE verdict IN ('sections','exact','near') "
        "ORDER BY unit, pct DESC, length(flags)").fetchall()
    picked: dict[str, tuple[str, str]] = {}
    for unit, compiler, flags in rows:
        if unit not in picked:
            picked[unit] = (compiler, flags)
    jobs = []
    for unit, (compiler, flags) in picked.items():
        f = flags.split()
        path = S.src_path(unit, compiler, f)
        if path.is_file():
            jobs.append({"unit": unit, "compiler": compiler, "flags": flags, "src": str(path)})
    print(f"{len(jobs)} unit(s) to re-judge")
    tmp = ROOT / "scratch" / "work" / "w_small2" / ".tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    with mp.Pool(a.jobs, initializer=_init, initargs=(str(tmp),)) as pool:
        res = pool.map(work, jobs, chunksize=1)
    for r in res:
        c.execute("INSERT OR REPLACE INTO w_small2_why VALUES (?,?,?,?,?,?)",
                  (r["unit"], r["compiler"], r["flags"], r["reason"], r["detail"], time.time()))
    c.commit()
    from collections import Counter
    counts = Counter(r["reason"] for r in res)
    for reason, n in counts.most_common():
        print(f"  {reason:14s} {n:5d}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
