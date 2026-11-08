#!/usr/bin/env python3
"""w_bulk_small_scale: repair m2c's pointer-scale error, band-wide.

`M2C_FIELD(base, T *, k)` is safe - the macro casts its base to `s8 *` first. What is NOT safe
is *plain* pointer arithmetic on a lifted pointer local whose C element type is wider than a
byte: `(u32) (temp_r6 + 0x20)` with `int *temp_r6` compiles to `addi r4, r7, 0x80`, because
C scales the 0x20 by the element size. Retail's displacement is in bytes, so every such
expression is off by the element size.

main:fn_8017CA9C was closed by exactly this repair: `(u32) (temp_r6 + 0x20)` ->
`(u32) ((u8 *) temp_r6 + 0x20)` took it 78.95 -> 82.46 % and was one of the four steps to
100.00 %.

    python3 tools/w_bulk_small_scale.py --jobs 12 [--max-bytes 256]
    python3 tools/w_bulk_small_scale.py --report

Only the *improving* rewrite is kept: every unit is measured before and after, so a legitimate
`int *p + 2` (a real element offset) is rejected by the measurement, not by a guess.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_bulk_small"
OUT = WORK / "scale"
MANIFEST = WORK / "manifest.json"

SIZE = {"int": 4, "uint": 4, "u32": 4, "s32": 4, "M2C_UNK": 4, "M2C_UNK32": 4,
        "f32": 4, "u16": 2, "s16": 2, "M2C_UNK16": 2, "u64": 8, "s64": 8, "f64": 8,
        "M2C_UNK64": 8}
DECL = re.compile(r"^[ \t]*([A-Za-z_][A-Za-z0-9_]*)[ \t]*\*[ \t]*([A-Za-z_][A-Za-z0-9_]*)"
                  r"[ \t]*(\[[^\]]*\])?[ \t]*;", re.M)

SCHEMA = """
create table if not exists w_bulk_small_scale (
  unit text primary key, module text, ptr text, elemsize int, uses int,
  compiler text, flags text, before_pct real, after_pct real, pass int,
  sig text, src text, ts real);
"""


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    return c


def rewrites(text: str):
    """(pointer, elemsize, uses, new_text) for every scaled pointer arithmetic found."""
    out = []
    for m in DECL.finditer(text):
        ty, name, is_array = m.group(1), m.group(2), m.group(3)
        if is_array:
            continue
        size = SIZE.get(ty)
        if not size or size == 1:
            continue
        pat = re.compile(r"(?<![\w>.])" + re.escape(name) + r"[ \t]*\+[ \t]*"
                         r"(0x[0-9A-Fa-f]+|\d+)(?![\w.])")
        pat2 = re.compile(r"(?<![\w>.])(0x[0-9A-Fa-f]+|\d+)[ \t]*\+[ \t]*"
                          + re.escape(name) + r"(?![\w.])")
        uses = len(pat.findall(text)) + len(pat2.findall(text))
        if not uses:
            continue
        body = pat.sub(lambda mm: f"((u8 *) {name} + {mm.group(1)})", text)
        body = pat2.sub(lambda mm: f"((u8 *) {name} + {mm.group(1)})", body)
        out.append((name, size, uses, body))
    return out


def _one(job) -> dict:
    unit, ptr, size, uses, src, comp, flags, before_src = job
    import w_bulk_small as B
    try:
        r = B.measure(unit, src, comp, flags, obj_tag="sc")
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "ptr": ptr, "elemsize": size, "uses": uses,
                "compiler": comp, "flags": " ".join(flags), "before_pct": 0.0,
                "after_pct": 0.0, "pass": 0, "sig": f"ERR {type(exc).__name__}", "src": src}
    return {"unit": unit, "ptr": ptr, "elemsize": size, "uses": uses, "compiler": comp,
            "flags": " ".join(flags), "before_pct": before_src,
            "after_pct": r.get("text_pct") or 0.0,
            "pass": int(bool(r.get("installable"))), "sig": r.get("sig") or "", "src": src}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--max-bytes", type=int, default=256)
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args()
    import w_bulk_small as B
    import w_small2_registry as R
    c = conn()
    if a.report:
        rows = list(c.execute("select unit, ptr, elemsize, uses, before_pct, after_pct, pass "
                              "from w_bulk_small_scale where after_pct > before_pct + 0.01 "
                              "order by after_pct - before_pct desc"))
        print(f"{len(rows)} unit(s) improved by the byte-offset repair")
        for r in rows[:20]:
            print(f"  {r[4]:>6.2f} -> {r[5]:>6.2f}  {r[0]:<34} {r[1]} ({r[2]}B) x{r[3]}"
                  + ("  INSTALL" if r[6] else ""))
        n = c.execute("select count(*), sum(pass) from w_bulk_small_scale").fetchone()
        print(f"total carried the defect: {n[0]}, installs: {n[1] or 0}")
        c.close()
        return 0
    if a.limit:
        units = [f"{m}:{u}" for m, u in c.execute(
            "select module, unit from queue where bytes<=? order by bytes limit ?",
            (a.max_bytes, a.limit))]
    else:
        units = [r[0] for r in c.execute("select unit from w_bulk_small_best "
                                         "where size_ok=1 order by text_pct desc")]
    jobs = []
    for u in units:
        row = c.execute("select src_text, text_pct from w_bulk_small_best where unit=?",
                        (u,)).fetchone()
        if not row or not row[0] or not row[0].strip():
            continue
        text, before = row[0], row[1] or 0.0
        try:
            comp, flags = R.home(u)
        except Exception:  # noqa: BLE001
            comp, flags = "GC/2.6", ["-O4,p"]
        d = OUT / u.replace(":", "__")
        for i, (ptr, size, uses, body) in enumerate(rewrites(text)):
            d.mkdir(parents=True, exist_ok=True)
            p = d / f"{i}-{(ptr)}{size}.cp" if 'extern "C"' in body else d / f"{i}-{ptr}{size}.c"
            p.write_text(body)
            jobs.append((u, ptr, size, uses, str(p), comp, list(flags), before))
    if not jobs:
        print("scale: no scaled pointer arithmetic in the set")
        return 0
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.makedirs(os.environ["MWCC_TMP"], exist_ok=True)
    print(f"scale: {len(jobs)} rewrite(s) over {len({j[0] for j in jobs})} unit(s)", flush=True)
    from concurrent.futures import ProcessPoolExecutor
    t0 = time.time()
    rows, hits = [], []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for i, r in enumerate(pool.map(_one, jobs, chunksize=1), 1):
            rows.append(r)
            if r["pass"]:
                hits.append(r)
                print(f"  INSTALL {r['unit']}  {r['before_pct']:.2f} -> "
                      f"{r['after_pct']:.2f}", flush=True)
            if len(rows) >= 50:
                _store(rows)
                rows.clear()
            if i % 200 == 0:
                print(f"  {i}/{len(jobs)} {time.time()-t0:.0f}s", flush=True)
    _store(rows)
    print(f"done {time.time()-t0:.0f}s  installs={len(hits)}")
    if hits:
        old = json.loads(MANIFEST.read_text()) if MANIFEST.is_file() else []
        have = {e["unit"] for e in old}
        for r in hits:
            if r["unit"] in have:
                continue
            old.append({"unit": r["unit"], "module": r["unit"].rpartition(":")[0],
                        "src": r["src"], "compiler": r["compiler"],
                        "flags": r["flags"].split() or ["-O4,p"]})
        MANIFEST.write_text(json.dumps(old, indent=1) + "\n")
        print(f"manifest: {len(old)} entr(ies)")
    c.close()
    return 0


def _store(rows) -> None:
    if not rows:
        return
    c = conn()
    now = time.time()
    c.executemany("insert or replace into w_bulk_small_scale "
                  "(unit,module,ptr,elemsize,uses,compiler,flags,before_pct,after_pct,pass,"
                  "sig,src,ts) values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                  [(r["unit"], r["unit"].rpartition(":")[0], r["ptr"], r["elemsize"],
                    r["uses"], r["compiler"], r["flags"], float(r["before_pct"] or 0),
                    float(r["after_pct"] or 0), int(r["pass"] or 0), r["sig"], r["src"], now)
                   for r in rows])
    c.commit()
    c.close()


if __name__ == "__main__":
    raise SystemExit(main())
