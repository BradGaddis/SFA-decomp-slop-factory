#!/usr/bin/env python3
"""Lift never-attempted units in bulk, score them under a module-aware recipe ladder.

`lift_batch.py` exists but sweeps a 7-compiler x 12-flag matrix (84 compiles/unit)
against the `queue` table and never dedupes. On the REL modules that price is
prohibitive and the matrix is mostly known: every REL object has zero SDA21
relocations, so the memory model is fixed, and the compiler is one of two
candidates. This tool:

  * lifts each *distinct* retail `.text` once and shares the lift across units
    that are byte-identical (mbg0/1/2 are triplets; 171 units share 60 texts),
  * repairs compile failures with mwcc's own diagnostics before scoring,
  * scores a short ladder first and only expands it when the body is close,
  * records every attempt with the exact first differing word so the next pass
    knows which class to attack.

    python3 tools/w_corpus_sweep.py --no-attempt --module m8 --jobs 4
"""
from __future__ import annotations

import argparse
import contextlib
import hashlib
import io
import json
import os
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "m2c"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_corpus/sweep")


def reltext(module: str, unit: str) -> bytes | None:
    from w_corpus_objjoin import text_of  # noqa: PLC0415
    return text_of(M.unit_paths(module, unit)["retail"])


def lift_text(module: str, unit: str, gotos: bool = False) -> str | None:
    from m2c import main as m2c_main  # noqa: PLC0415
    path = M.unit_paths(module, unit)["asm"]
    buf = io.StringIO()
    old = sys.argv
    try:
        ctx = ROOT / "build" / "GF7E01" / "ctx.h"
        sys.argv = ["m2c", "-t", "ppc-mwcc", "--valid-syntax"]
        if gotos:
            sys.argv.append("--gotos-only")
        if ctx.is_file():
            sys.argv += ["--context", str(ctx)]
        sys.argv.append(str(path))
        with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(io.StringIO()):
            m2c_main.main()
    except SystemExit:
        pass
    except Exception:  # noqa: BLE001
        return None
    finally:
        sys.argv = old
    text = buf.getvalue()
    if not text.strip() or "Decompilation failure" in text:
        return None
    return '#include "types.h"\n\n' + M.sanitize_source(text, module)


def has_extab(retail: Path) -> bool:
    return " extab " in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW",
                               str(retail)]).stdout


def recipes(module: str, retail: Path) -> list[tuple[str, list[str]]]:
    base = M.default_flags(module)
    exc = ["-Cpp_exceptions", "on"] if has_extab(retail) else []
    out = [
        ("GC/1.3", ["-O4,p", *base, *exc]),
        ("GC/1.2.5n", ["-O4,p", *base, *exc]),
        ("GC/1.3", ["-O4,p", *base, "-func_align", "8", *exc]),
    ]
    if module in ("mbg0", "mbg1", "mbg2", "mb05", "mb01a", "mb01b", "mb02", "mb10a"):
        out.append(("GC/1.3", ["-O4,s", *base, "-func_align", "8", *exc]))
        out.append(("GC/1.2.5n", ["-O4,p", *base, "-func_align", "8", *exc]))
    else:
        out.append(("GC/1.3.2", ["-O4,p", *base, *exc]))
    return out


WIDE = [
    ("GC/1.0", ["-O4,p"]), ("GC/1.1p1", ["-O4,p"]), ("GC/2.6", ["-O4,p"]),
    ("GC/3.0a3", ["-O4,p"]),
]


def one(job: tuple[str, str, str | None]) -> dict:
    """job = (module, unit, lifted source text or None)."""
    module, unit, lifted = job
    stem = f"{module}__{unit}"
    work = WORK / "src"
    work.mkdir(parents=True, exist_ok=True)
    src = work / f"{stem}.c"
    obj = WORK / "obj" / f"{stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    retail = M.unit_paths(module, unit)["retail"]
    res = {"module": module, "unit": unit, "stem": stem, "pct": 0.0, "ok": False,
           "compiler": None, "flags": None, "first_diff": None, "why": "",
           "extra_sections": None, "reloc_equal": None, "src": None}
    text = lifted if lifted is not None else lift_text(module, unit)
    if text is None:
        text = lift_text(module, unit, gotos=True)
        if text is None:
            res["why"] = "m2c failed"
            return res
    src.write_text(text)
    best = None
    ladder = recipes(module, retail)
    i = 0
    while i < len(ladder):
        comp, flags = ladder[i]
        i += 1
        ok, log = M.build(src, obj, comp, flags)
        if not ok:
            continue
        r = M.score(module, unit, obj)
        if best is None or (r.get("pct") or 0) > best[0]:
            best = (r.get("pct") or 0, comp, flags, r)
        if r.get("pct") == 100.0 and r.get("reloc_equal") and not r.get("extra_sections"):
            res.update(pct=100.0, ok=True, compiler=comp, flags=",".join(flags),
                       src=str(src), reloc_equal=True, extra_sections=[])
            keep = WORK / "hit" / f"{stem}.c"
            keep.parent.mkdir(parents=True, exist_ok=True)
            keep.write_text(src.read_text())
            res["src"] = str(keep)
            return res
        if i == len(ladder) and best and best[0] >= 75.0 and len(ladder) < 12:
            # close body: widen before giving up
            ladder.extend(recipes(module, retail) + WIDE)
            if not any(f == ["-O4,p", "-sdata", "0"] for _c, f in ladder):
                ladder.append(("GC/1.3", ["-O4,p", "-sdata", "0"]))
            ladder.append(("GC/1.3", ["-O4,s", *M.default_flags(module)]))
    if best is None:
        # nothing compiled: run the diagnostic-driven repair once, then retry the ladder
        try:
            fixed = M.autofix_compile(text, work=WORK / "fix" / stem)
        except Exception:  # noqa: BLE001
            fixed = None
        if fixed:
            src.write_text(fixed)
            for comp, flags in recipes(module, retail):
                ok, _log = M.build(src, obj, comp, flags)
                if not ok:
                    continue
                r = M.score(module, unit, obj)
                if best is None or (r.get("pct") or 0) > best[0]:
                    best = (r.get("pct") or 0, comp, flags, r)
                if r.get("pct") == 100.0 and r.get("reloc_equal") and not r.get("extra_sections"):
                    res.update(pct=100.0, ok=True, compiler=comp, flags=",".join(flags),
                               src=str(src), reloc_equal=True, extra_sections=[])
                    keep = WORK / "hit" / f"{stem}.c"
                    keep.parent.mkdir(parents=True, exist_ok=True)
                    keep.write_text(src.read_text())
                    res["src"] = str(keep)
                    return res
    if best is None:
        res["why"] = "does not compile"
        return res
    pct, comp, flags, r = best
    res.update(pct=pct, compiler=comp, flags=",".join(flags),
               first_diff=r.get("first_diff"), extra_sections=r.get("extra_sections"),
               reloc_equal=r.get("reloc_equal"), src=str(src))
    best_path = WORK / "best" / f"{stem}.c"
    best_path.parent.mkdir(parents=True, exist_ok=True)
    best_path.write_text(src.read_text())
    res["src"] = str(best_path)
    return res


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", action="append", default=[])
    ap.add_argument("--no-attempt", action="store_true")
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--max-bytes", type=int, default=1 << 30)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--out", default="/var/tmp/w_corpus/sweep.db")
    ap.add_argument("--order", default="bytes", choices=["bytes", "size"])
    a = ap.parse_args(argv)
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    where = ["u.status!='matched'", "u.text_size>=?", "u.text_size<=?"]
    args: list = [a.min_bytes, a.max_bytes]
    if a.module:
        where.append(f"u.module in ({','.join('?' * len(a.module))})")
        args.extend(a.module)
    if a.no_attempt:
        where.append("not exists(select 1 from attempt x where x.unit=u.name)")
    q = (f"select u.module, u.name, u.text_size from unit u where {' and '.join(where)} "
         f"order by u.text_size {'asc' if a.order == 'size' else 'desc'}")
    rows = conn.execute(q, args).fetchall()
    if a.limit:
        rows = rows[:a.limit]
    # share one lift across units whose retail .text is identical
    groups: dict[str, list[tuple[str, str]]] = {}
    order: list[str] = []
    for module, name, _sz in rows:
        t = reltext(module, name)
        key = hashlib.sha1(t).hexdigest() if t else f"?{module}:{name}"
        if key not in groups:
            groups[key] = []
            order.append(key)
        groups[key].append((module, name))
    print(f"{len(rows)} units, {len(groups)} distinct texts", flush=True)
    out = sqlite3.connect(a.out)
    out.executescript(
        "create table if not exists sweep(module text, unit text, stem text, pct real, ok int,"
        " compiler text, flags text, first_diff int, extra_sections text, reloc_equal int,"
        " src text, why text, ts real, primary key(module, unit));")
    t0 = time.time()
    n = 0
    hits = 0
    jobs: list[tuple[str, str, str | None]] = []
    for key in order:
        leader = groups[key][0]
        jobs.append((leader[0], leader[1], None))
    # Lift leaders first (in-process per job), then the followers reuse the hit text.
    done_text: dict[str, str] = {}

    def emit(res: dict) -> None:
        nonlocal n, hits
        out.execute("insert or replace into sweep values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (res["module"], res["unit"], res["stem"], res["pct"], int(res["ok"]),
                     res["compiler"], res["flags"], res.get("first_diff"),
                     json.dumps(res.get("extra_sections")),
                     int(bool(res.get("reloc_equal"))), res.get("src"), res.get("why"),
                     time.time()))
        n += 1
        if res["ok"]:
            hits += 1
            print(f"  HIT {res['module']}:{res['unit']} {res['compiler']} {res['flags']}",
                  flush=True)
        if n % 20 == 0:
            out.commit()
            print(f"  {n}/{len(jobs)} {time.time()-t0:.0f}s hits={hits}", flush=True)

    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            emit(res)
            key = None
            for k, v in groups.items():
                if v and v[0][0] == res["module"] and v[0][1] == res["unit"]:
                    key = k
                    break
            if key and res.get("src") and Path(res["src"]).is_file():
                done_text[key] = Path(res["src"]).read_text()
            if key and len(groups[key]) > 1:
                followers = []
                for m2, n2 in groups[key][1:]:
                    followers.append((m2, n2, done_text.get(key)))
                for r2 in pool.map(one, followers, chunksize=1):
                    emit(r2)
    out.commit()
    tot = out.execute("select count(distinct unit),sum(1) from sweep where ok=1").fetchone()
    print(f"done {n} units in {time.time()-t0:.0f}s, {hits} exact")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
