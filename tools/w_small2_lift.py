#!/usr/bin/env python3
"""Lift a band of unmatched code units and score each one under its *own* recipe.

The lift is the same m2c pass the project already uses; what is new is the scoring order.
`lift_batch` compiles every unit against a 7-compiler x 12-flag-set matrix, which is 84
compiles per unit and still starts at GC/2.6 for a module the build compiles with GC/1.3.
This tool compiles against the unit's own `mw_version` (read from build.ninja) and varies
only the three things that have ever mattered here: `-O` level, `-proc`, and the module's
addressing mode. A unit that lifts well then costs 4 compiles, not 84.

    python3 tools/w_small2_lift.py --band 128 --limit 40 -j 12
    python3 tools/w_small2_lift.py --module mbg0 --band 512 --limit 100 --autofix

Every attempt is stored in `w_cand_src` (body + recipe + score) so a later wave starts from
the draft, and exact units are recorded in `w_small2_recipe`/`w_small2_exact`.
"""
from __future__ import annotations

import argparse
import hashlib
import io
import multiprocessing as mp
import os
import sqlite3
import sys
import time
import traceback
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "scratch" / "work" / "w_small2" / "lift"


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=60)
    c.execute("""CREATE TABLE IF NOT EXISTS w_cand_src (
        unit TEXT NOT NULL, src TEXT NOT NULL, compiler TEXT NOT NULL DEFAULT '',
        flags TEXT NOT NULL DEFAULT '', pct REAL NOT NULL DEFAULT 0, ts REAL NOT NULL,
        sha1 TEXT NOT NULL, suffix TEXT NOT NULL DEFAULT '.c', PRIMARY KEY (unit, sha1))""")
    c.execute("""CREATE TABLE IF NOT EXISTS w_small2_recipe (
        unit TEXT, compiler TEXT, flags TEXT, pct REAL, verdict TEXT, ts REAL,
        PRIMARY KEY (unit, compiler, flags))""")
    c.commit()
    return c


def band_units(band: int, module: str | None, limit: int, order: str) -> list[tuple[str, str, int]]:
    c = sqlite3.connect(DB)
    q = ("SELECT module, name, text_size FROM unit WHERE status!='matched' AND kind='code' "
         "AND text_size>0 AND text_size<=?")
    args: list = [band]
    if module:
        q += " AND module=?"
        args.append(module)
    q += f" ORDER BY text_size {order} LIMIT ?"
    args.append(limit if limit else 100000)
    return c.execute(q, args).fetchall()


def variants(unit: str) -> list[tuple[str, list[str]]]:
    import w_small2_registry as R  # noqa: PLC0415
    comp, extras = R.home(unit)
    extras, skip, out = [], False, []
    for tok in (extras if False else (R.home(unit)[1] or [])):
        if skip:
            skip = False
            continue
        if tok == "-i":
            skip = True
            continue
        extras.append(tok)
    module = unit.split(":", 1)[0]
    base = M.with_module_flags(module, extras)
    out.append((comp, base))
    out.append((comp, base + ["-proc", "604"]))
    out.append((comp, [f for f in base if not f.startswith("-O")] + ["-O3,p", "-proc", "604"]))
    out.append((comp, [f for f in base if not f.startswith("-O")] + ["-O2,p"]))
    seen, uniq = set(), []
    for c2, f2 in out:
        k = (c2, tuple(f2))
        if k not in seen:
            seen.add(k)
            uniq.append((c2, f2))
    return uniq


def score_text(unit: str, cpath: Path, compiler: str, flags: list[str]) -> tuple[bool, float, str]:
    module, _, stem = unit.rpartition(":")
    obj = cpath.with_suffix(".o")
    ok, log = M.build(cpath, obj, compiler, flags)
    if not ok:
        return False, 0.0, log[-400:]
    try:
        a = M.section_bytes(obj).get(".text", b"")
        b = M.section_bytes(M.unit_paths(module, stem)["retail"]).get(".text", b"")
    except Exception as exc:  # noqa: BLE001
        return False, 0.0, f"section read failed: {exc!r}"
    words = min(len(a), len(b)) // 4
    if not words:
        return True, 0.0, "empty text"
    bad = sum(1 for i in range(words) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4])
    return True, 100.0 * (words - bad) / words, f"size {len(a)}/{len(b)} diffs={bad}"


def work(job: dict) -> dict:
    module, _, stem = job["unit"].rpartition(":")
    d = OUT / f"{module}__{stem}"
    d.mkdir(parents=True, exist_ok=True)
    res = {"unit": job["unit"], "src": "", "compiler": "", "flags": [], "pct": 0.0,
           "verdict": "nolift", "note": ""}
    try:
        lifted = M.lift(module, stem, out=d / f"{stem}.lift.c")
        text = Path(lifted).read_text() if Path(lifted).is_file() else ""
        if not text.strip() or "Decompilation failure" in text:
            res["note"] = "m2c could not lift this unit"
            return res
    except Exception as exc:  # noqa: BLE001
        res["note"] = f"lift raised {exc!r}"
        return res
    ext = M.source_suffix(module, stem)
    body = M.wrap_cpp_linkage(text) if ext == ".cp" else text
    best = None
    for compiler, flags in variants(job["unit"]):
        cpath = d / f"{stem}.{compiler.split('/')[-1]}.{abs(hash(tuple(flags))) % 9973}{ext}"
        cpath.write_text(body)
        ok, pct, note = score_text(job["unit"], cpath, compiler, flags)
        if not ok and job["autofix"]:
            try:
                fixed = M.autofix_compile(body, compiler, flags, rounds=6, work=d / f"{stem}.af")
                if fixed != body:
                    body = M.wrap_cpp_linkage(fixed) if ext == ".cp" else fixed
                    cpath.write_text(body)
                    ok, pct, note = score_text(job["unit"], cpath, compiler, flags)
            except Exception:  # noqa: BLE001
                pass
        if not ok:
            res["note"] = res["note"] or note
            continue
        if best is None or pct > best[0]:
            best = (pct, compiler, flags, str(cpath), note)
        if pct == 100.0:
            break
    if best is None:
        res["verdict"] = "nocompile"
        return res
    pct, compiler, flags, cpath, note = best
    res.update({"src": cpath, "compiler": compiler, "flags": flags, "pct": pct,
                "verdict": "near", "note": note})
    if pct == 100.0:
        # Text is identical; the installer's bar is every section plus relocations and the
        # symbol table, so confirm with the same tool a submission uses.
        from unit_sections import one  # noqa: PLC0415
        buf = io.StringIO()
        try:
            with redirect_stdout(buf):
                rc = one(job["unit"], cpath, compiler, flags, "")
        except Exception:  # noqa: BLE001
            rc = 2
        a = M.section_bytes(Path(cpath).with_suffix(".o")).get(".text", b"")
        b = M.section_bytes(M.unit_paths(module, stem)["retail"]).get(".text", b"")
        if rc == 0 and a == b:
            res["verdict"] = "exact"
        else:
            res["verdict"] = "sections"
            res["note"] = buf.getvalue()[-300:]
    return res


def _init(root: str) -> None:
    os.environ["MWCC_TMP"] = root


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--band", type=int, default=256)
    ap.add_argument("--module", default=None)
    ap.add_argument("--limit", type=int, default=60)
    ap.add_argument("--order", default="ASC", choices=["ASC", "DESC"])
    ap.add_argument("--autofix", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=max(2, os.cpu_count() - 4))
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    units = band_units(a.band, a.module, a.limit, a.order)
    if not units:
        print("no unmatched code unit in that band")
        return 1
    total = sum(u[2] for u in units)
    print(f"{len(units)} unit(s), {total} text byte(s), band<={a.band}"
          + (f", module {a.module}" if a.module else ""))
    if a.dry_run:
        for m, n, sz in units[:20]:
            print(f"  {m}:{n:24s} {sz:5d}")
        return 0
    jobs = [{"unit": f"{m}:{n}", "autofix": a.autofix} for m, n, _ in units]
    tmp = OUT / ".tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    with mp.Pool(a.jobs, initializer=_init, initargs=(str(tmp),)) as pool:
        results = pool.map(work, jobs, chunksize=1)
    c = conn()
    now = time.time()
    for r in results:
        if r["src"]:
            body = Path(r["src"]).read_text()
            sha = hashlib.sha1(body.encode()).hexdigest()
            c.execute("INSERT OR REPLACE INTO w_cand_src VALUES (?,?,?,?,?,?,?,?)",
                      (r["unit"], body, r["compiler"], " ".join(r["flags"]), r["pct"],
                       now, sha, Path(r["src"]).suffix))
            c.execute("INSERT OR REPLACE INTO w_small2_recipe VALUES (?,?,?,?,?,?)",
                      (r["unit"], r["compiler"], " ".join(r["flags"]), r["pct"],
                       r["verdict"], now))
    c.commit()
    exact = [r for r in results if r["verdict"] == "exact"]
    for r in sorted(exact, key=lambda r: r["unit"]):
        print(f"EXACT {r['unit']:30s} {r['compiler']} {' '.join(r['flags'])}")
    near = sorted([r for r in results if r["verdict"] not in ("exact",)],
                  key=lambda r: -r["pct"])[:12]
    for r in near:
        print(f"  {r['pct']:6.2f}% {r['unit']:30s} {r['verdict']:9s} {r['note'][:70]}")
    from collections import Counter
    print(f"\nverdicts: {dict(Counter(r['verdict'] for r in results))}")
    print(f"{len(exact)} exact of {len(results)} lifted")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
