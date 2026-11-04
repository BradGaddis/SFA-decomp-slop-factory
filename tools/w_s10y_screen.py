#!/usr/bin/env python3
"""w_s10y helper: screen existing candidate sources for a list of units.

For each (unit, src) pair: compile with the given compiler/flags, diff the .text
word by word against retail and report size delta + differing word count. This is
a screening aid only; `unit_sections.py` stays the acceptance test.

    python3 tools/w_s10y_screen.py sweep.json --jobs 3 [--json out.json]

sweep.json: [{"unit": "main:fn_X", "src": "/path.c", "compiler": "GC/1.3", "flags": ["-O4,p"]}, ...]
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = Path("/var/tmp/w_s10y/obj")
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_s10y/tmp")
os.environ.setdefault("SFA_NO_RECORD", "1")


def words(b: bytes) -> list[int]:
    return [int.from_bytes(b[i:i + 4], "big") for i in range(0, len(b) - 3, 4)]


def one(job: dict) -> dict:
    unit = job["unit"]
    module, _, stem = unit.rpartition(":")
    comp = job.get("compiler") or "GC/1.3"
    flags = job.get("flags") or ["-O4,p"]
    OUT.mkdir(parents=True, exist_ok=True)
    tag = (job.get("tag") or comp).replace("/", "_").replace(",", "")
    obj = OUT / f"{module}__{stem}__{abs(hash((tag, tuple(flags))))%10000}.o"
    if obj.exists():
        obj.unlink()
    ok, log = M.build(Path(job["src"]), obj, comp, flags)
    if not ok:
        return {"unit": unit, "src": job["src"], "compiler": comp, "flags": flags,
                "ok": False, "log": log[-400:]}
    retail = M.unit_paths(module, stem)["retail"]
    ca = M.section_bytes(obj).get(".text", b"")
    cb = M.section_bytes(retail).get(".text", b"")
    wa, wb = words(ca), words(cb)
    diff = sum(1 for x, y in zip(wa, wb) if x != y) + abs(len(wa) - len(wb))
    return {"unit": unit, "src": job["src"], "compiler": comp, "flags": flags,
            "ok": True, "words": len(wa), "retail_words": len(wb),
            "size_delta": len(wa) - len(wb), "words_off": diff}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("jobsfile")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--json", default=None)
    a = ap.parse_args(argv)
    jobs = json.loads(Path(a.jobsfile).read_text())
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = list(ex.map(one, jobs))
    rows.sort(key=lambda r: (not r.get("ok"), r.get("words_off", 10 ** 9)))
    for r in rows:
        if not r.get("ok"):
            print(f"FAIL {r['unit']:<22} {r['compiler']} {' '.join(r['flags'])}  {r['log'].splitlines()[-1][:120] if r['log'].strip() else ''}")
        else:
            print(f"{r['words_off']:5d} off  d={r['size_delta']:+4d}  {r['unit']:<22} {r['compiler']:<10} {' '.join(r['flags'])}")
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
