#!/usr/bin/env python3
"""Close text-exact units by writing the split's *names* into the source.

A unit whose candidate already reproduces every `.text` byte can still fail the
gate for a reason that has nothing to do with code generation: its relocations
name a symbol differently from the retail object. Two shapes dominate:

  * `__AXNumVoices` (the SDK name the source uses) vs `lbl_80386840` (the name the
    split gave that address),
  * `cbForStateError` vs `cbForStateError_8013CCC0` (dtk suffixes local symbols).

Both are pure spellings of the same address. `tools/link_alias.py` handles a
subset as a *post* step on the object, which cannot help here: an install rebuilds
the source, so the fix has to be in the source. Renaming the identifier in the
source changes no instruction and makes the object's relocations equal retail's
by construction, which is exactly the installability bar.

    python3 tools/w_corpus_refer.py --jobs 4
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
DB = ROOT / "scratch" / "data" / "project.db"
OUT = Path("/var/tmp/w_corpus/refer")

IDENT = re.compile(r"^[A-Za-z_]\w*$")


LADDER = [None, ["-O4,p", "-Cpp_exceptions", "off"], ["-O4,p", "-opt", "noloop"],
          ["-O4,p", "-func_align", "8"], ["-O4,s"]]


def _diag(unit: str, src: str, ladder: bool = False) -> dict:
    """Compile, then return the rename map source->retail and the sections status."""
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = prepare_candidate(unit, src, None, None)
    if ladder and out.get("built") and (out["score"].get("pct") or 0) < 100.0:
        for flags in LADDER[1:]:
            alt = prepare_candidate(unit, src, None, flags)
            if alt.get("built") and (alt["score"].get("pct") or 0) > (out["score"].get("pct") or 0):
                out = alt
            if out.get("built") and (out["score"].get("pct") or 0) >= 100.0:
                break
    if not out.get("built"):
        return {"unit": unit, "why": "does not compile"}
    sc = out["score"]
    if sc.get("pct") != 100.0:
        return {"unit": unit, "why": f"pct {sc.get('pct')}"}
    o, r = Path(out["obj"]), Path(out["retail"])
    ra, rb = M.relocations(o), M.relocations(r)
    ca = [(sec, line) for sec, lst in ra.items() for line in lst]
    cb = [(sec, line) for sec, lst in rb.items() for line in lst]
    if len(ca) != len(cb):
        return {"unit": unit, "why": f"reloc count {len(ca)}/{len(cb)}"}
    renames: dict[str, str] = {}
    for a, b in zip(ca, cb):
        pa, pb = a[1].split(), b[1].split()
        if len(pa) < 3 or len(pb) < 3:
            continue
        if a[0] != b[0] or pa[0] != pb[0] or pa[1] != pb[1]:
            return {"unit": unit, "why": f"reloc shape {a[1]} vs {b[1]}"}
        sa = pa[2].split("+")[0]
        sb = pb[2].split("+")[0]
        if sa == sb:
            continue
        if not IDENT.match(sa) or not IDENT.match(sb):
            return {"unit": unit, "why": f"non-identifier {sa}->{sb}"}
        if renames.get(sa, sb) != sb:
            return {"unit": unit, "why": f"conflict {sa}"}
        renames[sa] = sb
    extra = [k for k, v in M.section_map(o).items()
             if k not in M.section_map(r) and v[1]]
    return {"unit": unit, "why": "", "renames": renames, "extra": extra,
            "compiler": out.get("compiler"), "flags": out.get("flags"),
            "src": src, "ok": bool(sc.get("ok"))}


def _diag_job(job: tuple[str, str, bool]) -> dict:
    return _diag(job[0], job[1], job[2])


def _apply(job: tuple[str, str, dict, str]) -> tuple:
    unit, src, renames, tag = job
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    text = Path(src).read_text(errors="replace")
    new = text
    for old, rep in renames.items():
        new = re.sub(rf"(?<![\w.>]){re.escape(old)}(?![\w])", rep, new)
    if new == text:
        return (unit, src, tag, None, None, 0, 0, "", "identifier not in source")
    OUT.mkdir(parents=True, exist_ok=True)
    dest = OUT / f"{unit.replace(':', '__')}__{tag}.c"
    dest.write_text(new)
    out = prepare_candidate(unit, str(dest), None, None)
    if not out.get("built"):
        return (unit, src, tag, None, None, 0, 0, "", "does not compile after rename")
    sc = out["score"]
    return (unit, src, tag, sc.get("pct"), sc.get("compiler"), int(bool(sc.get("reloc_equal"))),
            int(bool(sc.get("ok"))), json.dumps(sc.get("extra_sections")),
            "" if sc.get("ok") else f"pct {sc.get('pct')} reloc {sc.get('reloc_equal')}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--verify", default="/var/tmp/w_corpus/verify.db")
    ap.add_argument("--out", default="/var/tmp/w_corpus/refer.db")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--min-pct", type=float, default=100.0)
    ap.add_argument("--all-sources", action="store_true")
    ap.add_argument("--ladder", action="store_true",
                    help="try alternative recipes before diagnosing a source")
    ap.add_argument("--tables", action="store_true",
                    help="take (unit, source) pairs from every scoring table in the database, "
                         "not just the join's verify table")
    a = ap.parse_args(argv)
    rows = []
    if a.tables:
        # The scoring tables carry sources the object join never sees: a wave's own
        # measurement names the file it compiled even when its object is gone.
        from flag_rescan import TABLES  # noqa: PLC0415
        db = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
        unmatched = {(m, n) for m, n in db.execute(
            "select module, name from unit where status!='matched'")}
        for table, (mc, uc, sc, pc) in TABLES.items():
            if sc is None:
                continue
            try:
                got = db.execute(
                    f"select {mc}, {uc}, {sc}, {pc} from {table} where {pc}>=?",
                    (min(a.min_pct, 99.0),)).fetchall()
            except sqlite3.Error:
                continue
            for m, u, src, pct in got:
                m = m or "main"
                u = str(u).split(":")[-1]
                if (m, u) in unmatched and src and Path(src).is_file():
                    rows.append((f"{m}:{u}", str(src), float(pct)))
        db.close()
    else:
        v = sqlite3.connect(a.verify)
        rows = v.execute("select unit, src, pct from result where pct>=? and ok=0",
                         (a.min_pct,)).fetchall()
    best: dict[str, str] = {}
    for unit, src, pct in rows:
        if a.unit and unit not in a.unit:
            continue
        best.setdefault(unit, src)
    if a.all_sources:
        # A unit that failed with its first source may close with another: the pool
        # records 2-6 different sources per text-exact unit, and only one of them has
        # the right declaration set.
        multi: list[tuple[str, str]] = []
        seen_content: set[tuple[str, str]] = set()
        for unit, src, pct in rows:
            if a.unit and unit not in a.unit:
                continue
            try:
                sha = hashlib.sha1(Path(src).read_bytes()).hexdigest()[:10]
            except OSError:
                continue
            if (unit, sha) in seen_content:
                continue
            seen_content.add((unit, sha))
            multi.append((unit, src))
        print(f"{len(multi)} (unit, source) rows from {len(best)} units", flush=True)
        pairs = multi
    else:
        pairs = list(best.items())
    pairs = [(u, s, a.ladder) for u, s in pairs]
    print(f"{len(best)} text-exact units to diagnose", flush=True)
    diags = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for d in pool.map(_diag_job, pairs):
            diags.append(d)
            if d.get("renames"):
                print(f"  {d['unit']}: {len(d['renames'])} renames "
                      f"{list(d['renames'].items())[:2]} extra={d['extra']}", flush=True)
            else:
                print(f"  {d['unit']}: {d['why']}", flush=True)
    conn = sqlite3.connect(a.out)
    conn.executescript(
        "create table if not exists refer(unit text, src text, tag text, pct real, compiler text,"
        " reloc_equal int, ok int, extra text, why text, primary key(unit, tag));")
    jobs = []
    for d in diags:
        if not d.get("renames") and d.get("ok"):
            # already installable with this source; nothing to rename
            conn.execute("insert or replace into refer values (?,?,?,?,?,?,?,?,?)",
                         (d["unit"], d["src"], "clean", 100.0, d.get("compiler"),
                          1, 1, "[]", ""))
            print(f"  EXACT(clean) {d['unit']} ({d['src']})", flush=True)
            continue
        if not d.get("renames"):
            continue
        tag = "ren" + hashlib.sha1(d["src"].encode()).hexdigest()[:8]
        jobs.append((d["unit"], d["src"], d["renames"], tag))
    print(f"{len(jobs)} rename attempts", flush=True)
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(_apply, jobs, chunksize=1):
            conn.execute("insert or replace into refer values (?,?,?,?,?,?,?,?,?)", r)
            if r[6]:
                print(f"  EXACT {r[0]} ({r[1]})", flush=True)
    conn.commit()
    n = conn.execute("select count(*) from refer where ok=1").fetchone()[0]
    print(f"{n} exact of {len(jobs)} in {time.time()-t0:.0f}s")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
