#!/usr/bin/env python3
"""Final measurement pass: one build per pooled unit from its best-known source.

The probe table holds every variant ever tried, and the kept objects collide by name across
sources. This pass rebuilds each unit's best source exactly once, so the delivery numbers
(percent, section diff, first differing word) all come from the same, current object.

    MWCC_TMP=/var/tmp/w_near90/tmp python3 tools/w_near90_finalize.py --band a --jobs 3
"""
from __future__ import annotations

import argparse
import difflib
import json
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
DB = Path("/var/tmp/w_near90/work/w_near90.db")

SCHEMA = """
create table if not exists final (
  module text, unit text, band text, bytes int, pct real, reloc_equal int,
  section_diff text, groups int, first_off int, first_retail text, first_cand text,
  cls text, src text, compiler text, flags text, err text, ts real,
  primary key (module, unit));
"""


def stream(obj: Path) -> list[str]:
    import match as M
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "-r", "--section=.text", str(obj)])
    out = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                bytes.fromhex(p[1].replace(" ", ""))
            except ValueError:
                continue
            out.append(p[2].strip())
        elif len(p) >= 2 and p[0].strip().endswith(":") and "R_PPC" in p[-1]:
            if out:
                out[-1] += "  [" + p[-1].strip().replace("R_PPC_", "") + "]"
    return out


def work(e: dict) -> dict:
    import time
    import match as M
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import w_near90_survey as S
    rec = {"module": e["module"], "unit": e["unit"], "band": e["band"], "bytes": e["bytes"],
           "pct": None, "reloc_equal": None, "section_diff": "", "groups": 0,
           "first_off": None, "first_retail": "", "first_cand": "", "cls": "",
           "src": e["src"], "compiler": e["compiler"], "flags": e["flags"],
           "err": "", "ts": time.time()}
    if not e.get("src"):
        rec["err"] = "no body"
        rec["cls"] = "no-body"
        return rec
    try:
        out = prepare_candidate(f"{e['module']}:{e['unit']}", e["src"], e["compiler"],
                                e["flags"].split())
    except Exception as exc:  # noqa: BLE001
        rec["err"] = f"{type(exc).__name__}: {exc}"[-300:]
        return rec
    if not out.get("built"):
        rec["err"] = (out.get("error") or "no compile")[-300:]
        return rec
    sc = out["score"]
    rec["pct"] = sc.get("pct")
    rec["reloc_equal"] = 1 if sc.get("reloc_equal") else 0
    ca, ra = M.section_bytes(Path(out["obj"])), M.section_bytes(Path(out["retail"]))
    rec["section_diff"] = ",".join(
        f"{k}:{len(ca.get(k) or b'')}/{len(ra.get(k) or b'')}"
        for k in sorted(set(ca) | set(ra)) if ca.get(k) != ra.get(k))
    sa, sr = stream(Path(out["obj"])), stream(Path(out["retail"]))
    sm = difflib.SequenceMatcher(None, sr, sa, autojunk=False)
    groups = []
    for t, i1, i2, j1, j2 in sm.get_opcodes():
        if t == "equal":
            continue
        groups.append((t, i1, i2, j1, j2))
        if t == "replace" and (i2 - i1) == (j2 - j1):
            for x, y in zip(sr[i1:i2], sa[j1:j2]):
                groups[-1] = groups[-1] + (S.classify(x, y),)
    rec["groups"] = len(groups)
    if groups:
        t, i1, i2, j1, j2 = groups[0][:5]
        rec["first_off"] = i1 * 4
        rec["first_retail"] = " ;; ".join(sr[i1:i2])[:120]
        rec["first_cand"] = " ;; ".join(sa[j1:j2])[:120]
        kinds = [g[5] for g in groups if len(g) > 5]
        if kinds:
            rec["cls"] = max(set(kinds), key=kinds.count)
        else:
            rec["cls"] = {"insert": "insert", "delete": "delete"}.get(t, "replace-block")
    else:
        rec["cls"] = "equal"
    return rec


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--band", default="a")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    c = sqlite3.connect(DB, timeout=120)
    c.execute("pragma busy_timeout=120000")
    c.executescript(SCHEMA)
    rows = list(c.execute("""
        select o.module, o.unit, o.band, o.bytes, p.src, p.compiler, p.flags
        from pool o left join probe p on p.module=o.module and p.unit=o.unit
          and p.built=1
          and p.pct=(select max(q.pct) from probe q where q.module=o.module and q.unit=o.unit)
        where o.band=?
        group by o.module, o.unit""", (a.band,)))
    if a.limit:
        rows = rows[:a.limit]
    entries = [{"module": m, "unit": u, "band": b, "bytes": sz, "src": src,
                "compiler": comp or "GC/1.3", "flags": flags or "-O4,p"}
               for m, u, b, sz, src, comp, flags in rows]
    print(f"{len(entries)} units", flush=True)
    with ProcessPoolExecutor(max_workers=a.jobs) as ex:
        for rec in ex.map(work, entries, chunksize=1):
            c.execute("insert or replace into final values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                      (rec["module"], rec["unit"], rec["band"], rec["bytes"], rec["pct"],
                       rec["reloc_equal"], rec["section_diff"], rec["groups"],
                       rec["first_off"], rec["first_retail"], rec["first_cand"],
                       rec["cls"], rec["src"], rec["compiler"], rec["flags"],
                       rec["err"], rec["ts"]))
            c.commit()
    n, = c.execute("select count(*) from final where band=?", (a.band,)).fetchone()
    print(f"final rows for band {a.band}: {n}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
