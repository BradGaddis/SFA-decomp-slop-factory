#!/usr/bin/env python3
"""Score a whole batch of hand-written candidates in one command.

The small-unit lane is write-source, compile, compare, edit -- and doing that one
unit per invocation costs a shell round trip per candidate.  This takes a JSON
list of {unit, src} plus the compiler/flag matrix worth trying for that unit and
reports one line each: the best score, the compiler that produced it and the
first differing instructions, so the next edit is informed by a measurement
rather than a guess.

    python3 tools/tiny_bench.py --manifest /var/tmp/w/m.json
    python3 tools/tiny_bench.py --manifest m.json --compilers GC/1.3 GC/1.2.5n \
        --flaglines "-O4,p" "-O3,p" "--json"

Manifest entries: {"unit": "fn_801D11A8", "src": "/var/tmp/w/a.c",
                   "compiler": "GC/1.3", "flags": ["-O4,p"], "posts": [...]}
`compiler`/`flags` (optional) pin one configuration; otherwise the matrix runs.
Exit code is 0 when every unit reached 100% with equal relocations, 2 otherwise,
so a loop over a batch can branch on it without parsing the output.
"""
from __future__ import annotations

import argparse
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import insn_diff  # noqa: E402
import match as M  # noqa: E402

COMPILERS = ["GC/1.3", "GC/1.2.5n", "GC/1.0", "GC/1.1p1", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]
FLAGLINES = ["-O4,p", "-O3,p", "-O2,p", "-O1,p", "-O4,s", "-O4,p -sdata 0", "-O3,p -sdata 0"]


def score_one(entry: dict, compilers: list[str], flaglines: list[str], limit: int) -> dict:
    unit = entry["unit"]
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    key = f"{module}:{stem}" if module != "main" else stem
    src = Path(entry["src"])
    if not src.is_file():
        return {"unit": key, "error": f"missing source {src}"}
    comps = [entry["compiler"]] if entry.get("compiler") else compilers
    if entry.get("flags"):
        flagsets = [entry["flags"]]
    elif entry.get("flagline"):
        flagsets = [entry["flagline"].split()]
    else:
        flagsets = [f.split() for f in flaglines]
    best = None
    tried = 0
    for comp in comps:
        for flags in flagsets:
            obj = M.WORK / f"tinybench__{module}__{stem}.o"
            # A flag the compiler does not know makes `M.build` raise (match.check_flags
            # rejects it before mwcc runs, and an mwcc usage error raises too). Letting that
            # escape aborted the whole batch — one bad cell in one manifest entry discarded
            # every other unit's measurement. A bad cell is a per-cell FAIL, not a crash.
            try:
                ok, log = M.build(src, obj, comp, flags)
            except Exception as exc:  # noqa: BLE001 - any build refusal is a cell failure
                tried += 1
                best = best or {"unit": key, "error": str(exc).strip().splitlines()[:1] or ["build refused"],
                                "compiler": comp, "flags": flags}
                continue
            tried += 1
            if not ok:
                best = best or {"unit": key, "error": log.strip().splitlines()[-1:] or ["compile failed"],
                                "compiler": comp, "flags": flags}
                continue
            r = M.score(module, stem, obj)
            cand = {"unit": key, "pct": round(r["pct"], 2), "ok": bool(r["ok"]),
                    "reloc_equal": r.get("reloc_equal"), "compiler": comp, "flags": flags,
                    "cand_bytes": len(M.section_bytes(obj).get(".text", b"")),
                    "retail_bytes": len(M.section_bytes(M.unit_paths(module, stem)["retail"]).get(".text", b""))}
            if r["ok"]:
                cand["src"] = str(src)
                cand["unit_key"] = unit
                return cand
            if best is None or cand["pct"] > best.get("pct", -1) or (
                    best.get("error") and cand.get("pct", -1) >= 0):
                if best is not None and not best.get("error") and best.get("diff"):
                    pass
                try:
                    cand["diff"] = insn_diff.diff(obj, M.unit_paths(module, stem)["retail"],
                                                  limit).get("first_differences", [])
                except Exception:  # noqa: BLE001 - the diagnosis is optional, the score is not
                    cand["diff"] = []
                best = cand
    best = best or {"unit": key, "error": "no configuration"}
    best.setdefault("tried", tried)
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--compilers", nargs="*", default=COMPILERS)
    ap.add_argument("--flaglines", nargs="*", default=FLAGLINES,
                    help="flag strings; each may also carry several sets separated by ';' "
                         "so an option-looking value never has to be quoted ('-O4,p;-O3,p')")
    ap.add_argument("--limit", type=int, default=6)
    ap.add_argument("--jobs", type=int, default=1)
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    entries = json.loads(Path(args.manifest).read_text())
    if isinstance(entries, dict):
        entries = entries.get("units", [])
    flaglines: list[str] = []
    for value in args.flaglines:
        flaglines.extend(part for part in value.split(";") if part.strip())
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = list(pool.map(lambda e: score_one(e, args.compilers, flaglines, args.limit), entries))
    wins = [r for r in results if r.get("ok")]
    if args.json:
        print(json.dumps(results, indent=1))
    else:
        for r in results:
            if r.get("error"):
                print(f"  FAIL {r['unit']:26s} {str(r['error'])[:110]}")
            elif r.get("ok"):
                print(f"  MATCH {r['unit']:26s} {r['compiler']} {' '.join(r['flags'])} "
                      f"{r['cand_bytes']}B")
            else:
                print(f"  {r['pct']:6.2f}% {r['unit']:24s} {r['compiler']} {' '.join(r['flags'])} "
                      f"({r['cand_bytes']}/{r['retail_bytes']}B) "
                      f"reloc={'ok' if r['reloc_equal'] else 'DIFF'}")
                for row in (r.get("diff") or [])[:args.limit]:
                    print(f"        {row['offset']} retail[{row['retail']}] cand[{row['candidate']}]")
    print(f"{len(wins)}/{len(results)} exact", file=sys.stderr)
    return 0 if len(wins) == len(results) else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
