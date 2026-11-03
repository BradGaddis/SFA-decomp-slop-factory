#!/usr/bin/env python3
"""Sweep the compiler ladder over a list of candidate bodies and keep the exact ones.

The tree's default compiler for an unmatched unit is GC/1.3, and only 51 of 2,129 unmatched
main units carry a hint, so a body that is byte-exact under GC/2.6 or GC/1.0 is measured at
GC/1.3 and filed as a near-miss. Two call sites in this project actually prove it: 25 units
were recorded at 100 % under their own compiler and were never installed.

    python3 tools/w_main6_ccsweep.py --in cands.json --out hits.json --jobs 4 \
        [--vary-flags] [--compilers GC/1.3,GC/1.2.5n]

Input entries: {"unit", "src", "compiler"?, "flags"?}. Every entry is compiled under every
compiler in the ladder at its recorded flag set (or the four flag sets with --vary-flags).
A hit is pct == 100 with reloc_equal and no extra section, i.e. `score.ok`.
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

FLAG_VARIANTS = ("", "-Cpp_exceptions off", "-opt noloop", "-Cpp_exceptions off -opt noloop")


def ladder() -> list[str]:
    d = ROOT / "build" / "tools" / "compilers" / "GC"
    return [f"GC/{p.name}" for p in sorted(d.iterdir()) if (p / "mwcceppc.exe").is_file()]


def _one(job: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    try:
        out = prepare_candidate(job["unit"], job["src"], job["compiler"], job["flags"], "")
    except Exception as exc:  # noqa: BLE001
        return {**job, "built": 0, "note": f"{type(exc).__name__}: {exc}"[:160]}
    if not out.get("built"):
        return {**job, "built": 0, "note": "".join((out.get("error") or "").splitlines()[-1:])[:160]}
    s = out.get("score") or {}
    return {**job, "built": 1, "pct": s.get("pct"), "ok": bool(s.get("ok")),
            "reloc": bool(s.get("reloc_equal")), "extra": s.get("extra_sections"),
            "sections": s.get("sections"), "first_diff": s.get("first_diff"),
            "flags_used": out.get("flags"), "note": ""}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--in", dest="inp", required=True)
    ap.add_argument("--out", default="")
    ap.add_argument("--report", default="")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--vary-flags", action="store_true")
    ap.add_argument("--compilers", default="")
    ap.add_argument("--min-pct", type=float, default=0.0)
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    entries = json.loads(Path(a.inp).read_text())
    if a.limit:
        entries = entries[:a.limit]
    comps = [c.strip() for c in a.compilers.split(",") if c.strip()] or ladder()
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_main6/mwcctmp")
    Path(os.environ["MWCC_TMP"]).mkdir(parents=True, exist_ok=True)

    jobs = []
    for e in entries:
        base = list(e.get("flags") or ["-O4,p"])
        variants = [base]
        if a.vary_flags:
            strip = list(base)
            for i in range(len(strip) - 1, 0, -1):
                if strip[i - 1] in ("-Cpp_exceptions", "-opt"):
                    del strip[i - 1:i + 1]
            variants = [strip, strip + ["-Cpp_exceptions", "off"],
                        strip + ["-opt", "noloop"],
                        strip + ["-Cpp_exceptions", "off", "-opt", "noloop"]]
        for comp in comps:
            if e.get("compiler") and comp != e["compiler"] and not a.compilers:
                pass  # still sweep: the recorded compiler is a hint, not a fact
            for fs in variants:
                jobs.append({"unit": e["unit"], "src": e["src"], "compiler": comp,
                             "flags": fs, "how": e.get("how", ""), "from": e.get("from", "")})
    print(f"w_main6_ccsweep: {len(entries)} candidates, {len(comps)} compilers, "
          f"{len(jobs)} compiles", flush=True)
    best: dict[str, dict] = {}
    hits: dict[str, dict] = {}
    done = 0
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for r in pool.map(_one, jobs, chunksize=4):
            done += 1
            if r.get("built"):
                b = best.get(r["unit"])
                if b is None or (r.get("pct") or 0) > (b.get("pct") or 0):
                    best[r["unit"]] = r
                if r.get("ok") and r.get("reloc") and not r.get("extra"):
                    hits.setdefault(r["unit"], r)
            if done % 500 == 0:
                print(f"  {done}/{len(jobs)} ({len(hits)} exact)", flush=True)
    out = []
    for unit, r in sorted(hits.items()):
        out.append({"unit": unit, "src": r["src"], "compiler": r["compiler"],
                    "flags": r.get("flags_used"), "pct": r.get("pct"),
                    "how": r.get("how") or "ccsweep", "from": r.get("from")})
    if a.out:
        Path(a.out).write_text(json.dumps(out, indent=1) + "\n")
    if a.report:
        Path(a.report).write_text(json.dumps(
            sorted(({"unit": u, "pct": r.get("pct"), "compiler": r.get("compiler"),
                     "flags": r.get("flags"), "src": r["src"],
                     "sections": r.get("sections"), "first_diff": r.get("first_diff")}
                    for u, r in best.items()), key=lambda x: -(x["pct"] or 0)), indent=1) + "\n")
    print(f"w_main6_ccsweep: {len(hits)} exact of {len(best)} measured -> {a.out or '(none)'}")
    return 0 if out else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
