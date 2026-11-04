#!/usr/bin/env python3
"""w_tri_rest_try.py - score many candidate bodies for one unit, cheapest first.

A wave iterates one body dozens of times; `mbg_quick.py` re-runs the whole install chain
per file, which is right for the final gate and too slow for a sweep.  This compiles each
variant directly with the unit's fixed recipe (GC/1.3 -O4,p -sdata 0 -sdata2 0
-use_lmw_stmw off), compares .text word by word against the retail split object, and
prints the first differing words with both sides' instructions.

    python3 tools/w_tri_rest_try.py mbg0:fn_19_8580 'b/v*.c'
    python3 tools/w_tri_rest_try.py mbg0:fn_19_8580 a.c b.c --pool
"""
from __future__ import annotations

import argparse
import glob
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from insn_diff import _capstone  # noqa: E402

TMP = Path("/var/tmp/w_tri_rest/tmp/try")
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def score_one(unit: str, src: Path, show: int, flags: list[str] | None = None,
              compiler: str = "GC/1.3") -> dict:
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    rw = words(M.section_bytes(retail).get(".text", b""))
    tag = "" if not flags and compiler == "GC/1.3" else "_" + compiler.replace("/", "_")
    obj = TMP / f"{src.stem}{tag}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, _ = M.build_like_install(src, obj, compiler, flags or FLAGS, retail)
    if not ok:
        return {"src": src, "ok": False,
                "why": (log.strip().splitlines() or ["?"])[-1][:160]}
    cw = words(M.section_bytes(obj).get(".text", b""))
    diffs = [i for i in range(min(len(rw), len(cw))) if rw[i] != cw[i]]
    pct = 100.0 * (len(cw) - len(diffs)) / max(len(rw), 1)
    rows = []
    if show:
        ri = _capstone(b"".join(rw))
        ci = _capstone(b"".join(cw))
        for i in diffs[:show]:
            rows.append((i, ri[i] if i < len(ri) else "?",
                         ci[i] if i < len(ci) else "?"))
        if len(cw) != len(rw):
            rows.append(("len", f"{len(rw)} words retail", f"{len(cw)} words candidate"))
    rel = M.relocations(retail) == M.relocations(obj)
    return {"src": src, "ok": True, "pct": pct, "diffs": len(diffs), "rel": rel,
            "n": len(cw), "rn": len(rw), "rows": rows, "obj": obj}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("paths", nargs="+")
    ap.add_argument("--show", type=int, default=6)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--flags", default="")
    ap.add_argument("--compiler", default="GC/1.3")
    a = ap.parse_args(argv)
    flags = a.flags.split() if a.flags else None
    files = []
    for p in a.paths:
        files.extend(sorted(Path(f) for f in glob.glob(p)))
    if not files:
        print("no candidates")
        return 1

    def job(f: Path):
        return score_one(a.unit, f, a.show, flags, a.compiler)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(job, files))
    res.sort(key=lambda r: (not r["ok"], r.get("diffs", 9999)))
    for r in res:
        if not r["ok"]:
            print(f"{r['src'].name:24s} FAIL {r['why']}")
            continue
        print(f"{r['src'].name:24s} pct={r['pct']:6.2f} diffs={r['diffs']:3d} "
              f"words={r['n']}/{r['rn']} reloc={r['rel']}")
        for i, x, y in r["rows"]:
            print(f"    {str(i):>5} retail {x:<28s} | cand {y}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
