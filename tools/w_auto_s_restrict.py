#!/usr/bin/env python3
"""w_auto_s: apply the `__restrict` prologue lever and re-measure under GC/2.6.

The census over the 3,193 objects already in `build/GF7E01/src/` found 28 matched units
whose prologue interleaves a memory read between `mflr` and the LR store, which is the
exact shape the 60 allocation-class units in this slice were missing. Reading the closest
one (`auto_fn_800D1468_text`, same 0x800Dxxxx region) showed the two ingredients:

  * the pointer parameter is declared `void *__restrict`, and
  * the unit builds at GC/2.6 - the compiler `build.ninja` registers for `main`
    (`mw_version = GC/2.6`), not the GC/1.3 that `unit_mw.json`'s absence made this
    wavelet default to.

Measured on `main:auto_fn_800D2A50_text` (51 words):

    u32 arg0        + GC/1.3   94.12 %   u32 arg0        + GC/2.6   94.12 %
    void *arg0      + GC/2.6   94.12 %   void *__restrict+ GC/1.3   94.12 %
    void *__restrict+ GC/2.6  100.00 %   sections/reloc/symbols all ok

So neither ingredient alone moves the scheduler; both together do. This tool rewrites the
first pointer-shaped parameter to `void *__restrict <name>` and scores the result against
the untouched lift at GC/2.6, keeping whichever is better.

    python3 tools/w_auto_s_restrict.py --all --jobs 3
    python3 tools/w_auto_s_restrict.py --only auto_fn_800D2988_text
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_auto_s")
SRC = WORK / "src"

SIG = re.compile(r"^(?P<lead>[A-Za-z_][\w \t\*]*?)\b(?P<name>fn_[0-9A-Fa-f]+)\s*\((?P<params>[^)]*)\)\s*\{",
                 re.M)
PTRISH = re.compile(r"^(?:void|u8|s8|u16|s16|u32|s32|f32|f64)(?:\s*\*)?\s+(?P<name>\w+)$")
ANY = re.compile(r"^(?P<type>[A-Za-z_][\w]*)\s*\*?\s*(?P<name>\w+)$")


def restrict_first(src: str) -> tuple[str, str]:
    """Rewrite the first pointer-shaped parameter to `void *__restrict name`."""
    m = SIG.search(src)
    if not m:
        return src, ""
    params = [p.strip() for p in m.group("params").split(",")]
    if not params:
        return src, ""
    first = params[0]
    pm = ANY.match(first)
    if not pm:
        return src, ""
    name = pm.group("name")
    body = src[m.end():]
    used_as_ptr = (f"M2C_FIELD({name}," in body or f"*{name}" in body
                   or re.search(rf"\b{name}\s*\+", body) is not None)
    if not used_as_ptr:
        return src, ""
    params[0] = f"void *__restrict {name}"
    out = src[:m.start("params")] + ", ".join(params) + src[m.end("params"):]
    return out, name


def unit_flags(stem: str) -> list[str]:
    try:
        uf = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text())
    except (OSError, ValueError):
        return []
    return list(uf.get(stem) or [])


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="/tmp/opencode/auto_small.json")
    ap.add_argument("--only", nargs="*", default=[])
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    os.environ.setdefault("SFA_NO_RECORD", "1")
    conn = sqlite3.connect(DB)
    conn.executescript("""
    create table if not exists w_auto_s_restrict(
      unit text primary key, module text, src text, compiler text, flags text,
      pct real, sections_ok int, reloc_ok int, defined_ok int, shape real,
      base_pct real, ts real);
    """)
    blen = {r[0]: r[1] for r in conn.execute("select name, text_size from unit")}
    units = a.only or [u.split(":")[-1] for u in
                       json.loads(Path(a.units).read_text())["units"]]
    from w_auto_b_probe import measure  # noqa: PLC0415

    def work(stem: str):
        src = SRC / f"{stem}.c"
        if not src.is_file():
            return stem, None
        text, name = restrict_first(src.read_text())
        if not name:
            return stem, None
        rs = SRC / f"{stem}.r.c"
        rs.write_text(text)
        extra = unit_flags(stem)
        rows = []
        for comp in ("GC/2.6", "GC/1.3"):
            for path, tag in ((src, "base"), (rs, "restrict")):
                r = measure(f"main:{stem}", path, comp,
                            ["-O4,p"] + extra)
                rows.append((tag, comp, r))
        return stem, rows

    stems = sorted(units, key=lambda s: blen.get(s, 0))
    if a.limit:
        stems = stems[:a.limit]
    exact = []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for stem, rows in ex.map(work, stems):
            if not rows:
                continue
            best = max(rows, key=lambda t: (t[2].get("pct") or 0))
            tag, comp, r = best
            base = next((x[2].get("pct") or 0 for x in rows if x[0] == "base"), 0)
            pct = r.get("pct") or 0
            ok = (pct == 100.0 and r.get("sections_ok") and r.get("reloc_equal")
                  and r.get("defined_ok"))
            conn.execute("insert or replace into w_auto_s_restrict values"
                         "(?,?,?,?,?,?,?,?,?,?,?,?)",
                         (stem, "main", str(SRC / f"{stem}.r.c"), comp,
                          " ".join(["-O4,p"] + unit_flags(stem)), pct,
                          int(bool(r.get("sections_ok"))), int(bool(r.get("reloc_equal"))),
                          int(bool(r.get("defined_ok"))), r.get("shape") or 0, base,
                          time.time()))
            conn.commit()
            if ok:
                exact.append(stem)
            if pct > base or ok:
                print(f"{stem:28s} {blen.get(stem,0):4d}  {tag:8s} {comp:8s} "
                      f"{pct:6.2f} (was {base:6.2f})"
                      f"{'  EXACT' if ok else ''}", flush=True)
    print(f"exact: {len(exact)} {' '.join(exact)}", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
