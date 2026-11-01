#!/usr/bin/env python3
"""Report the register home of named values across a directory of candidates.

A residual of one or two words is usually a *home* difference, not an
instruction-selection difference, and the ordinary word diff hides it: seven
words scattered through a 444-byte body read as "seven differences" whether the
cause is one swapped pair or seven independent choices. This tool answers the
question that actually predicts the residual -- which register each named value
landed in -- for every candidate at once, next to the sequential-diff cost.

Each `--home NAME=REGEX` names a value and the instruction that defines it; the
regex must capture the register number in group 1. With no `--home` the defaults
match the inlined `lwalloc` free size block, which is where the swap was found:

    size  = first `addi rN,r4,16`        (shift result plus the 16-byte header)
    limit = the `cmplw` guarding it      (rN, group 1 is the second operand)
    idx   = the `lwz rN,8(r3)` field load

    python3 tools/reg_homes.py m4:fn_8_42A3C --dir /var/tmp/w/lwalloc
    python3 tools/reg_homes.py m4:fn_8_42A3C --dir w --home 'sel=cmplw r2,r(\\d+)'
    python3 tools/reg_homes.py m4:fn_8_42A3C --dir w --jobs 12 --json

Exit 0 when some candidate is byte-exact with equal relocations.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

OUT = ROOT / "build" / "scratch" / "reghomes"

# The guard `cmplw rIDX, rLIMIT` that precedes the size add must be searched
# backwards from the size definition, because every basic block in the blob has
# a cmplw and the first one in the file is the alignment test.
DEFAULT_HOMES = [
    ("size", r"addi\s+r(\d+),\s*r4,\s*16\b"),
    ("limit", r"cmplw\s+r\d+,\s*r(\d+)\s*$", "before:size"),
    ("idx", r"lwz\s+r(\d+),\s*8\(r3\)"),
]


def instruction_rows(obj: Path, section: str) -> list[str]:
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                 "--section", section, str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\t(.*)$", line)
        if m:
            rows.append(m.group(2).strip())
    return rows


def locate(rows: list[str], pattern: str) -> int | None:
    rx = re.compile(pattern)
    for i, text in enumerate(rows):
        if rx.search(text):
            return i
    return None


def home(rows: list[str], pattern: str, anchor: str | None) -> int | None:
    """Register in group 1 of the first match, or of the last match before anchor."""
    rx = re.compile(pattern)
    start = 0
    if anchor and anchor.startswith("before:"):
        anchors = DEFAULT_HOMES
        name = anchor.split(":", 1)[1]
        pat = next(p for n, p, *_ in ((n, p) + tuple(r[2:]) for n, p, *r in anchors)
                   if n == name)
        at = locate(rows, pat)
        if at is None:
            return None
        found = None
        for i in range(at - 1, -1, -1):
            m = rx.search(rows[i])
            if m:
                found = int(m.group(1))
                break
        return found
    for i in range(start, len(rows)):
        m = rx.search(rows[i])
        if m:
            return int(m.group(1))
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", help="module:unit of the retail reference object")
    ap.add_argument("--dir", help="score every *.c and *.cp in this directory")
    ap.add_argument("--source", action="append", default=[])
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[], help="mwcc flag")
    ap.add_argument("--home", action="append", default=[],
                    help="NAME=REGEX, or NAME=REGEX=ANCHOR (repeatable)")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--record", action="store_true",
                    help="store every measured candidate in the variant_home table")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = Path(M.unit_paths(module, stem)["retail"])
    if not retail.is_file():
        raise SystemExit(f"no retail object for {args.unit}: {retail}")
    flags = args.flag or ["-O4,p"]

    homes = []
    for spec in args.home or []:
        parts = spec.split("=")
        homes.append((parts[0], parts[1], parts[2] if len(parts) > 2 else None))
    if not homes:
        homes = [(n, p, (a if len(r) > 0 else None))
                 for n, p, *r in DEFAULT_HOMES for a in (r or [None])]

    sources = [Path(p) for p in args.source]
    if args.dir:
        sources += sorted(Path(args.dir).glob("*.c")) + \
            sorted(Path(args.dir).glob("*.cp"))
    sources = sorted({s.resolve() for s in sources})
    if not sources:
        raise SystemExit("need --dir or --source")

    OUT.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(OUT / "tmp"))

    def one(src: Path) -> dict:
        obj = OUT / f"{stem}_{src.stem}_{args.compiler.replace('/', '_')}.o"
        if len(src.stem) > 60:
            obj = OUT / f"{stem}_{abs(hash(str(src))) % 100000}.o"
        ok, log = M.build(src, obj, args.compiler, flags)
        if not ok:
            return {"source": str(src), "stem": src.stem, "compile": False,
                    "error": (log.strip().splitlines() or [""])[-1][:160]}
        rows = instruction_rows(obj, ".text")
        d = D.diff(obj, retail, 400)
        return {"source": str(src), "stem": src.stem, "compile": True,
                "homes": {n: home(rows, p, a) for n, p, a in homes},
                "diff": d["difference_count"], "bytes": d["candidate_bytes"],
                "retail_bytes": d["retail_bytes"],
                "reloc": d["relocations_equal"]}

    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        results = list(pool.map(one, sources))

    results.sort(key=lambda r: (not r["compile"], r.get("diff", 1 << 30), r["stem"]))
    names = [n for n, _, _ in homes]
    width = max((len(r["stem"]) for r in results), default=8)
    for r in results:
        if not r["compile"]:
            print(f"{r['stem']:{width}s} COMPILE-FAIL {r['error']}")
            continue
        cells = " ".join(f"{n}=r{r['homes'][n]}" for n in names)
        exact = " EXACT" if r["diff"] == 0 and r["reloc"] else ""
        print(f"{r['stem']:{width}s} {cells:<34s} diff={r['diff']:<4} "
              f"{r['bytes']}/{r['retail_bytes']} "
              f"reloc={'ok' if r['reloc'] else 'NO'}{exact}")
    if args.json:
        print(json.dumps(results, indent=1))
    if args.record:
        record(results, args.unit, args.compiler, flags)
    return 0 if any(r["compile"] and r["diff"] == 0 and r["reloc"]
                    for r in results) else 2


def record(results: list[dict], unit: str, compiler: str, flags: list[str]) -> None:
    """Persist the matrix so the next campaign reads it instead of re-measuring."""
    import time
    try:
        import db
    except ImportError:  # db.py lives beside this tool
        sys.path.insert(0, str(ROOT / "tools"))
        import db  # noqa: F811
    conn = db.connect()
    db.init(conn)
    now = time.time()
    key = ",".join(flags)
    with conn:
        for r in results:
            if not r["compile"]:
                continue
            conn.execute(
                "INSERT OR REPLACE INTO variant_home (ts, unit, stem, compiler,"
                " flags, homes, diff_words, bytes, retail_bytes, reloc_ok, source)"
                " VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (now, unit, r["stem"], compiler, key,
                 json.dumps(r["homes"], sort_keys=True), r["diff"], r["bytes"],
                 r["retail_bytes"], int(bool(r["reloc"])), r["source"]))
    print(f"recorded {sum(1 for r in results if r['compile'])} rows in variant_home")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
