#!/usr/bin/env python3
"""Sweep every candidate .c in a directory against its unit, and submit the exact ones.

File names are `<module>__<unit>.c`; the module:unit key comes from the name, so a
candidate cannot drift onto the wrong unit.

    python3 tools/w_part1_auto.py --dir /var/tmp/w_part1/src [--submit] [--jobs 3]

For each candidate it tries, in order: the unit's registered recipe (unit_mw.json /
unit_flags.json), then every GC compiler with `-O4,p`, `-O3,p`, `-O4,s` and (for a REL
module) its addressing-mode flags.  A candidate that reaches 100 % text, a full section
match and equal defined text symbols is queued through integrate.py --submit.
"""
from __future__ import annotations

import argparse
import json
import multiprocessing as mp
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "build" / "scratch" / "w_part1.db"
OUT = Path("/var/tmp/w_part1/obj")
COMPILERS = ["GC/1.0", "GC/1.1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2",
             "GC/2.0", "GC/2.5", "GC/2.6", "GC/2.7"]


def split_flags(spec: str) -> list[str]:
    out: list[str] = []
    for piece in spec.split(","):
        if not piece:
            continue
        if piece.startswith("-") or not out:
            out.append(piece)
        elif out[-1].startswith("-O") and out[-1] != "-opt":
            out[-1] += "," + piece
        else:
            out.append(piece)
    return out


def _worker_init(tmp: str) -> None:
    os.environ["MWCC_TMP"] = tmp


def resolve_flags(module: str, flags: list[str]) -> list[str]:
    out = list(flags)
    if module != "main" and not any(f.startswith("-sdata") for f in out):
        out += ["-sdata", "0", "-sdata2", "0"]
    if module in ("mbg0", "mbg1", "mbg2") and "-use_lmw_stmw" not in out:
        out += ["-use_lmw_stmw", "off"]
    return out


def measure(job: tuple) -> tuple:
    unit, src, compiler, flags = job
    module, name = unit.split(":", 1)
    import match as M  # noqa: PLC0415
    retail = M.unit_paths(module, name)["retail"]
    if not retail.is_file():
        return (unit, src, compiler, ",".join(flags), -1.0, 0, 0, [])
    tag = f"{module}__{name}__{compiler.replace('/', '_')}__{abs(hash(tuple(flags))) & 0xffff:x}"
    obj = OUT / f"{tag}.o"
    try:
        ok, log, used = M.build_like_install(Path(src), obj, compiler,
                                             resolve_flags(module, flags), retail)
    except Exception:  # noqa: BLE001
        return (unit, src, compiler, ",".join(flags), -1.0, 0, 0, [])
    if not ok:
        return (unit, src, compiler, ",".join(flags), -1.0, 0, 0, [])
    res = M.score(module, name, obj)
    pct = res.get("pct", 0.0)
    syms = []
    if pct == 100.0:
        a = M.defined_symbols(obj)
        b = M.defined_symbols(retail)
        syms = sorted(a ^ b)
    return (unit, src, compiler, ",".join(used), pct,
            1 if res.get("reloc_equal") else 0,
            1 if (pct == 100.0 and not syms) else 0, syms)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", required=True)
    ap.add_argument("--submit", action="store_true")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--wave", default="w_part1")
    ap.add_argument("--only", default="", help="comma separated unit list")
    ap.add_argument("--matrix", action="store_true",
                    help="also sweep the extended flag matrix")
    ap.add_argument("--list", default="", help="JSON list of {unit,src} to use")
    a = ap.parse_args(argv)

    conn = sqlite3.connect(DB)
    conn.execute("""CREATE TABLE IF NOT EXISTS score(
        unit TEXT, src TEXT, compiler TEXT, flags TEXT, pct REAL, reloc INT,
        sections_ok INT, ts REAL, PRIMARY KEY(unit, src, compiler, flags))""")
    mw = json.loads((ROOT / "config/GF7E01/unit_mw.json").read_text())
    fl = json.loads((ROOT / "config/GF7E01/unit_flags.json").read_text())
    only = set(u for u in a.only.split(",") if u)
    EXTRA = ["-O4,p,-opt,off", "-O4,p,-opt,nopeephole", "-O4,p,-opt,nocse",
             "-O4,p,-opt,nopropagation", "-O4,p,-inline,off", "-O4,p,-schedule,off",
             "-O4,p,-Cpp_exceptions,on", "-O3,p,-opt,off", "-O3,p,-inline,off",
             "-O2,p", "-O1,p", "-O4,s,-inline,off", "-O4,p,-opt,off,-inline,off",
             "-O4,p,-proc,750", "-O4,p,-fp,off"]
    pairs = []
    if a.list:
        for e in json.loads(Path(a.list).read_text()):
            pairs.append((e["unit"], e["src"]))
    for src in ([] if a.list else sorted(Path(a.dir).glob("*.c"))):
        module, _, name = src.stem.partition("__")
        if not name:
            continue
        unit = f"{module}:{name}"
        if only and unit not in only:
            continue
        pairs.append((unit, str(src)))
    jobs = []
    for unit, src in pairs:
        name = unit.split(":", 1)[1]
        reg = mw.get(unit) or mw.get(name)
        regf = fl.get(unit) or fl.get(name) or ["-O4,p"]
        seen = set()
        base = [(reg, regf)] if reg else []
        base += [(c, split_flags(f)) for c in COMPILERS
                 for f in ("-O4,p", "-O3,p", "-O4,s")]
        if a.matrix:
            base += [(c, split_flags(f)) for c in ("GC/1.3", "GC/2.6", "GC/1.2.5n")
                     for f in EXTRA]
        for comp, flags in base:
            key = (comp, tuple(flags))
            if key in seen:
                continue
            seen.add(key)
            jobs.append((unit, src, comp, list(flags)))
    print(f"{len(pairs)} candidates -> {len(jobs)} measurements", flush=True)
    best: dict[str, tuple] = {}
    done = 0
    t0 = time.time()
    with mp.get_context("spawn").Pool(a.jobs, initializer=_worker_init,
                                     initargs=("/var/tmp/w_part1/tmp",)) as pool:
        for res in pool.imap_unordered(measure, jobs, chunksize=1):
            conn.execute("insert or replace into score values(?,?,?,?,?,?,?,?)",
                         res[:7] + (time.time(),))
            done += 1
            unit = res[0]
            if unit not in best or res[4] > best[unit][4]:
                best[unit] = res
            if done % 200 == 0:
                conn.commit()
    conn.commit()
    wins = [r for r in best.values() if r[6]]
    wins.sort(key=lambda r: r[0])
    print(f"{done} measurements in {time.time()-t0:.0f}s; exact: {len(wins)}/{len(pairs)}")
    for w in wins:
        print(f"  WIN {w[0]:34s} {w[2]:10s} {w[3]}")
    for u, r in sorted(best.items()):
        if not r[6]:
            print(f"  ---- {u:32s} best {r[4]:6.2f} {r[2]:10s} {r[3]}")
    if a.submit and wins:
        man = [{"unit": w[0], "src": w[1], "compiler": w[2],
                "flags": [f for f in w[3].split(",") if f]} for w in wins]
        path = Path(f"/var/tmp/w_part1/manifest_{int(time.time())}.json")
        path.write_text(json.dumps(man, indent=1))
        import subprocess  # noqa: PLC0415
        subprocess.run([sys.executable, str(ROOT / "tools" / "integrate.py"),
                        "--submit", str(path), "--wave", a.wave], check=False)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
