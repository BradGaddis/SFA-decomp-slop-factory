#!/usr/bin/env python3
"""Re-score prior candidates for the extab lane with exception tables switched on.

The extab blocker is not a source-shape problem: MWCC derives the whole 8-byte extab
record (saved-GPR count, saved-FPR count, frame flag, elf-vector flag) from the code it
emits, so a byte-exact .text reproduces extab and extabindex for free - provided the
compile has `-Cpp_exceptions on`. Every other recall lane builds `.c` candidates with the
default `-Cpp_exceptions off`, so a unit that owns exception tables can never be seen as
exact there: .text matches, the two sections are absent, and the unit stays in the queue.

This tool is that missing lane: it walks the queue's extab units, gathers the sources
earlier waves already wrote, and scores each distinct body with exceptions on, applying the
build's own post chain (link_alias + autopost + private jump table / pool constant) and the
compiler-local `@N` -> `@etb_/@eti_` extab symbol mapping before comparing.

    python3 tools/extab_recall.py --min-bytes 256 --max-bytes 4096 --jobs 8 \
        --manifest /var/tmp/w_extab2/recall.json

A hit is only reported when the object matches every section the retail object owns
(M.score ok), relocations are equal, and there are no extra sections - exactly what
tools/install_units.py verifies again before it touches the tree.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sqlite3
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
CONF = ROOT / "config" / VERSION
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "build" / "scratch" / "extab_recall"
COMPILERS = ["GC/1.3", "GC/2.6", "GC/1.2.5n", "GC/1.3.2", "GC/2.0", "GC/1.0"]
FLAGSETS = [
    ["-O4,p", "-Cpp_exceptions", "on"],
    ["-O4,p", "-Cpp_exceptions", "on", "-opt", "nopeephole"],
    ["-O4,p", "-Cpp_exceptions", "on", "-sdata", "0", "-sdata2", "0"],
    ["-O3,p", "-Cpp_exceptions", "on"],
]
POST = ["link_alias.py", "autopost.py", "jumptable_sym.py", "pool_sym.py"]
ASM_DEF = re.compile(r"^\s*(?:static\s+)?asm\s+(?:static\s+)?(?:void|u32|s32)\s+(\w+)\s*\(", re.M)
LOCAL_SYM = re.compile(r"^@\d+$")


def queue_units(module: str, lo: int, hi: int) -> list[tuple[str, int]]:
    con = sqlite3.connect(DB)
    rows = con.execute(
        "select unit, bytes from queue where module=? and blocker='extab'"
        " and bytes between ? and ? order by bytes", (module, lo, hi)).fetchall()
    con.close()
    return rows


def gather(roots: list[str], names: set[str], skip: list[str]) -> dict[str, list[Path]]:
    """unit -> candidate sources, de-duplicated by content, newest first."""
    best: dict[str, dict[str, tuple[float, Path]]] = {}
    for root in roots:
        if not os.path.isdir(root):
            continue
        for dirpath, _dirs, files in os.walk(root):
            if any(s in dirpath for s in skip):
                continue
            for f in files:
                if not f.endswith((".c", ".cp")):
                    continue
                stem = f.rsplit(".", 1)[0]
                if stem not in names:
                    continue
                path = Path(dirpath) / f
                try:
                    text = path.read_text(errors="replace")
                except OSError:
                    continue
                # A transposed disassembly is not a reconstruction; install_units would
                # reject it, so never spend a compile on it.
                if ASM_DEF.search(text):
                    continue
                digest = hashlib.sha256(text.encode()).hexdigest()
                slot = best.setdefault(stem, {})
                prev = slot.get(digest)
                mtime = path.stat().st_mtime
                if prev is None or mtime > prev[0]:
                    slot[digest] = (mtime, path)
    out: dict[str, list[Path]] = {}
    for stem, slot in best.items():
        out[stem] = [p for _m, p in sorted(slot.values(), key=lambda x: -x[0])]
    return out


def extab_pairs(obj: Path, retail: Path) -> list[str]:
    """Positional map of the candidate's @N extab labels onto retail's @etb_/@eti_ names."""
    tr, cr = M.relocations(retail), M.relocations(obj)
    pairs: list[str] = []
    for section in ("extab", "extabindex"):
        a = [line.split()[-1].split("+")[0] for line in tr.get(section, [])]
        b = [line.split()[-1].split("+")[0] for line in cr.get(section, [])]
        if len(a) != len(b):
            return []
        for want, have in zip(a, b):
            if want == have:
                continue
            if LOCAL_SYM.match(have) and want.startswith("@et"):
                pairs.append(f"{have}={want}")
            else:
                return []
    return pairs


def post_chain(obj: Path, retail: Path) -> None:
    for tool in POST:
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)
    pairs = extab_pairs(obj, retail)
    if pairs:
        subprocess.run([sys.executable, str(ROOT / "tools" / "extab_rename.py"),
                        str(obj), *pairs], capture_output=True, check=False)


def one(job: tuple[str, str, list[str], list[str], list[list[str]]]) -> dict | None:
    module, unit, srcs, compilers, flagsets = job
    retail = M.unit_paths(module, unit)["retail"]
    WORK.mkdir(parents=True, exist_ok=True)
    best: dict | None = None
    for i, name in enumerate(srcs):
        src = Path(name)
        if not src.is_file():
            continue
        obj = WORK / f"{unit}_{i}.o"
        for cc in compilers:
            for flags in flagsets:
                ok, _log = M.build(src, obj, cc, flags)
                if not ok:
                    continue
                post_chain(obj, retail)
                r = M.score(module, unit, obj)
                cand = {"unit": unit, "src": str(src), "compiler": cc, "flags": list(flags),
                        "pct": r.get("pct"), "reloc_equal": r.get("reloc_equal"),
                        "extra": r.get("extra_sections"),
                        "exact": bool(r.get("ok") and r.get("pct") == 100.0
                                      and r.get("reloc_equal")
                                      and not r.get("extra_sections"))}
                if best is None or (cand["pct"] or 0) > (best["pct"] or 0):
                    best = cand
                if cand["exact"]:
                    return cand
                if (r.get("pct") or 0) < 60.0:
                    # A wrong body does not improve under another flag set.
                    break
    if best is None:
        return {"unit": unit, "pct": None}
    best["exact"] = bool(best["pct"] == 100.0 and best["reloc_equal"] and not best["extra"])
    return best


def verify_sweep(args) -> int:
    """Re-verify every 100% .text row of a sweep database as a whole unit.

    The sweep compares `.text` only, which is the right thing to do a hundred thousand times
    cheaply, but it is not the install criterion: a hit is only real if the post chain resolves
    every symbol, the relocations match retail, the extab/extabindex sections come out equal and
    no extra section appears. This rebuilds each text-exact row and keeps the ones that survive.
    """
    db = sqlite3.connect(args.from_sweep)
    rows = db.execute("select unit, path, compiler, flags, sha from score where text_pct=100"
                      " group by unit order by unit").fetchall()
    db.close()
    ready, seen = [], set()
    for unit, path, compiler, flags, sha in rows:
        if unit in seen:
            continue
        src = Path(path)
        if not src.is_file():
            continue
        obj = WORK / "verify" / f"{unit}.o"
        obj.parent.mkdir(parents=True, exist_ok=True)
        ok, _log = M.build(src, obj, compiler, flags.split())
        if not ok:
            print(f"  rebuild-fail {unit} {src}")
            continue
        post_chain(obj, M.unit_paths(args.module, unit)["retail"])
        r = M.score(args.module, unit, obj)
        if r.get("ok") and r.get("pct") == 100.0 and r.get("reloc_equal") \
                and not r.get("extra_sections"):
            seen.add(unit)
            ready.append({"unit": unit, "src": str(src), "compiler": compiler,
                          "flags": flags.split()})
            print(f"  READY {unit} {compiler} {flags} {src}", flush=True)
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(ready, indent=1) + "\n")
    print(f"{len(ready)} ready of {len(rows)} text-exact rows")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--min-bytes", type=int, default=256)
    ap.add_argument("--max-bytes", type=int, default=4096)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--roots", nargs="*", default=["/var/tmp", "/tmp/opencode"])
    ap.add_argument("--skip", nargs="*", default=["w_extab2", "build/scratch"])
    ap.add_argument("--compilers", nargs="*", default=COMPILERS)
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--report", default="")
    ap.add_argument("--candidates", type=int, default=0, help="newest N candidates per unit (0=all)")
    ap.add_argument("--maxcompilers", type=int, default=0, help="first N compilers (0=all)")
    ap.add_argument("--maxflags", type=int, default=0, help="first N flag sets (0=all)")
    ap.add_argument("--from-report", default="",
                    help="restrict to units a previous --report scored >= --min-pct")
    ap.add_argument("--min-pct", type=float, default=50.0,
                    help="keep units whose previous best was at least this percent")
    ap.add_argument("--from-sweep", default="",
                    help="verify the 100%% .text rows of an extab_sweep database and emit "
                         "the manifest from them")
    args = ap.parse_args(argv)

    if args.from_sweep:
        return verify_sweep(args)

    rows = queue_units(args.module, args.min_bytes, args.max_bytes)
    names = {u for u, _b in rows}
    if args.from_report:
        prev = json.loads(Path(args.from_report).read_text())
        keep = {r["unit"] for r in prev if (r.get("pct") or 0) >= args.min_pct}
        names &= keep
        rows = [(u, b) for u, b in rows if u in names]
    cands = gather(args.roots, names, args.skip)
    flagsets = FLAGSETS[: args.maxflags] if args.maxflags else FLAGSETS
    compilers = args.compilers[: args.maxcompilers] if args.maxcompilers else args.compilers
    jobs = [(args.module, u, cands[u][: args.candidates] if args.candidates else cands[u], compilers, flagsets)
            for u in names if u in cands]
    jobs.sort(key=lambda j: len(j[2]))
    if args.limit:
        jobs = jobs[: args.limit]
    print(f"{len(jobs)} units with prior candidates out of {len(rows)} queued", flush=True)
    hits: list[dict] = []
    report: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            if res is None:
                continue
            report.append(res)
            if res.get("exact"):
                hits.append({k: res[k] for k in ("unit", "src", "compiler", "flags")})
                print(f"  hit {res['unit']} {res['compiler']} {' '.join(res['flags'])} {res['src']}",
                      flush=True)
    hits.sort(key=lambda h: h["unit"])
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(hits, indent=1) + "\n")
    if args.report:
        Path(args.report).parent.mkdir(parents=True, exist_ok=True)
        Path(args.report).write_text(json.dumps(report, indent=1) + "\n")
    print(f"{len(hits)} exact of {len(jobs)} units with prior candidates")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
