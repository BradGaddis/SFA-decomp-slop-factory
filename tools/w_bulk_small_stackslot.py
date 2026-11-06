#!/usr/bin/env python3
"""w_bulk_small_stackslot: give m2c's undeclared stack slots their real size, band-wide.

m2c names a local buffer `M2C_UNK spXX;` - a *4-byte* local - even when the shipped function
declares a 0x30-byte structure there. The frame is then too small and every `addi rN, r1, k`
in the function is wrong, which is exactly the `stwu r1, -0x50` vs `-0x30` residual that
dominates the SIZE-negative clusters. Declaring the slot at its real size and casting the
address at the call sites is source-expressible and is not a guess about codegen.

Measured: main:auto_fn_80093594_text 51.22 % -> 80.49 % (decl-reverse) -> 95.12 % (slot is a
0x30-byte buffer, `stwu r1,-0x50` reproduced).

    python3 tools/w_bulk_small_stackslot.py --jobs 12 [--max-bytes 256]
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
OUT = WORK / "stackslot"
MANIFEST = WORK / "manifest.json"

SLOT = re.compile(r"^([ \t]*)M2C_UNK (sp[0-9A-Fa-f]+);", re.M)
SIZES = (0x40, 0x30, 0x20, 0x18, 0x10, 0x8, 0xC, 0x28)

SCHEMA = """
create table if not exists w_bulk_small_slot (
  unit text not null, slot text not null, size int not null,
  compiler text not null, flags text not null,
  text_pct real, sig text, pass int, src text, ts real,
  primary key (unit, slot, size, compiler, flags));
"""


def variants(text: str):
    """One variant per (slot, size); the address cast follows the slot to every use."""
    slots = {m.group(2) for m in SLOT.finditer(text)}
    for slot in sorted(slots):
        for size in SIZES:
            body = SLOT.sub(lambda m: f"{m.group(1)}u8 {m.group(2)}[{hex(size)}];"
                            if m.group(2) == slot else m.group(0), text, count=1)
            body = re.sub(rf"\(&{slot}\b", f"((M2C_UNK *)  &{slot}", body)
            body = re.sub(rf"([,(]\s*)&{slot}\b", rf"\1(M2C_UNK *) &{slot}", body)
            yield slot, size, body


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    return c


def _one(job) -> dict:
    unit, slot, size, src, comp, flags = job
    import w_bulk_small as B
    try:
        r = B.measure(unit, src, comp, flags, obj_tag="s" + slot[-3:] + f"{size:02x}")
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "slot": slot, "size": size, "compiler": comp,
                "flags": " ".join(flags), "text_pct": 0.0,
                "sig": f"ERR {type(exc).__name__}", "pass": 0, "src": src}
    return {"unit": unit, "slot": slot, "size": size, "compiler": comp,
            "flags": " ".join(flags), "text_pct": r.get("text_pct") or 0.0,
            "sig": r.get("sig") or "", "pass": int(bool(r.get("installable"))), "src": src}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--max-bytes", type=int, default=256)
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args()
    import w_bulk_small as B
    import w_small2_registry as R
    c = conn()
    units = [f"{m}:{u}" for m, u in c.execute(
        "select module, unit from queue where bytes<=? order by bytes, unit", (a.max_bytes,))]
    done = {r[0] for r in c.execute("select distinct unit from w_bulk_small_slot")}
    c.close()
    units = [u for u in units if u not in done]
    if a.limit:
        units = units[: a.limit]
    jobs = []
    for u in units:
        # Start from the best body the lane has actually MEASURED, not from whatever
        # `w_cand_src` ranks first: those are different rows, and starting from the wrong one
        # made the construct look inert on units it had already improved by hand.
        row = c.execute("select src_text from w_bulk_small_best where unit=?", (u,)).fetchone()
        if row and row[0] and row[0].strip():
            text = row[0]
        else:
            bodies = B.stored_bodies(u)
            if not bodies:
                continue
            text = bodies[0]["text"]
        if not text.strip():
            continue
        suffix = ".cp" if "extern \"C\"" in text else ".c"
        d = OUT / u.replace(":", "__")
        d.mkdir(parents=True, exist_ok=True)
        try:
            comp, flags = R.home(u)
        except Exception:  # noqa: BLE001
            comp, flags = "GC/2.6", ["-O4,p"]
        for slot, size, body in variants(text):
            p = d / f"{slot}-{size:02x}{suffix}"
            p.write_text(body)
            jobs.append((u, slot, size, str(p), comp, list(flags)))
    if not jobs:
        print("stackslot: nothing to try")
        return 0
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.makedirs(os.environ["MWCC_TMP"], exist_ok=True)
    print(f"stackslot: {len(jobs)} cell(s) over {len(units)} unit(s), jobs={a.jobs}",
          flush=True)
    from concurrent.futures import ProcessPoolExecutor
    t0 = time.time()
    hits, rows = [], []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for i, r in enumerate(pool.map(_one, jobs, chunksize=2), 1):
            rows.append(r)
            if r["pass"]:
                hits.append(r)
                print(f"  INSTALL {r['unit']}  {r['slot']}={hex(r['size'])}", flush=True)
            if len(rows) >= 100:
                _store(rows)
                rows.clear()
            if i % 1000 == 0:
                print(f"  {i}/{len(jobs)} {time.time()-t0:.0f}s hits={len(hits)}", flush=True)
    _store(rows)
    print(f"done {time.time()-t0:.0f}s  hits={len(hits)}")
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
    return 0


def _store(rows) -> None:
    if not rows:
        return
    c = conn()
    now = time.time()
    c.executemany("insert or replace into w_bulk_small_slot "
                  "(unit,slot,size,compiler,flags,text_pct,sig,pass,src,ts) "
                  "values (?,?,?,?,?,?,?,?,?,?)",
                  [(r["unit"], r["slot"], r["size"], r["compiler"], r["flags"],
                    float(r["text_pct"] or 0), r["sig"], int(r["pass"] or 0), r["src"], now)
                   for r in rows])
    c.commit()
    c.close()


if __name__ == "__main__":
    raise SystemExit(main())
