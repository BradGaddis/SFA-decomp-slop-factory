#!/usr/bin/env python3
"""Vary the *type* of every field access and cast in a body - signedness and width.

`M2C_FIELD(p, s32 *, 0x1C)` and `*(u16 *)(p + 0x8)` carry a type that decides three
instructions this project loses units to: `lha` against `lhz` (signed vs unsigned halfword),
`cmpw` against `cmplw` (signed vs unsigned compare) and `lfs` against `lfd`. The type is a
one-token edit and the search is 7 candidates per site, so it is cheaper to enumerate than to
reason about - which is the whole point: an u16 field read through an s16 pointer is invisible
in every other signal a body carries.

    python3 tools/w_finish_fields.py --max-bad 12 --jobs 10
    python3 tools/w_finish_fields.py --unit main:auto_fn_8009FA68_text
"""
from __future__ import annotations

import argparse
import io
import json
import os
import re
import sys
import time
from concurrent.futures import ProcessPoolExecutor, as_completed
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_finish_screen as S  # noqa: E402
from w_finish_locals import _job  # noqa: E402

WORK = S.WORK / "fields"
_TYPES = ["u8", "s8", "u16", "s16", "u32", "s32", "f32", "f64", "M2C_UNK"]

# `M2C_FIELD(expr, T *, 0xNN)` and `*(T *)(expr)` and `(T)` casts in expressions.
_FIELD = re.compile(r"(M2C_FIELD\(\s*[^,]+,\s*)([A-Za-z_][\w ]*?)(\s*\*)")
_CAST = re.compile(r"(\*\s*\(\s*)([A-Za-z_][\w ]*?)(\s*\*\s*\))")


def variants(text: str, limit: int) -> list[tuple[str, str]]:
    out: list[tuple[str, str]] = []
    seen_span = set()
    for rx, gtype in ((_FIELD, 2), (_CAST, 2)):
        for m in rx.finditer(text):
            a, b = m.start(gtype), m.end(gtype)
            if (a, b) in seen_span:
                continue
            seen_span.add((a, b))
            cur = m.group(gtype).strip()
            for typ in _TYPES:
                if typ == cur:
                    continue
                out.append((f"{cur}->{typ}@{a}", text[:a] + typ + text[b:]))
                if len(out) >= limit:
                    return out
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--max-bad", type=int, default=12)
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--limit-variants", type=int, default=500)
    ap.add_argument("--emit", default=str(S.WORK / "manifest_fields.json"))
    a = ap.parse_args(argv)

    c = S.conn()
    rows = c.execute("select unit, compiler, flags, bad from w_finish_residual "
                     "where bad <= ? order by bad asc", (a.max_bad,)).fetchall()
    want = set(a.unit)
    out = Path(a.emit)
    entries = json.loads(out.read_text()) if out.is_file() else []
    exact = {e["unit"] for e in entries}
    os.environ["MWCC_TMP"] = str(S.WORK / "tmp")
    tried = 0
    for unit, comp, flags, bad in rows:
        if want and unit not in want:
            continue
        if unit in exact:
            continue
        mod, _, stem = unit.rpartition(":")
        suffix = c.execute("select suffix from w_cand_src where unit=? order by pct desc",
                           (unit,)).fetchone()
        src = S.SRC / (stem + ((suffix[0] if suffix else ".c") or ".c"))
        if not src.is_file():
            continue
        vs = variants(src.read_text(), a.limit_variants)
        if not vs:
            continue
        tried += 1
        retail = str(M.unit_paths(mod, stem)["retail"])
        outdir = WORK / f"{mod}__{stem}"
        batch = [{"tag": f"v{i:04d}", "label": lab, "text": body, "compiler": comp,
                  "flags": S.split_flags(flags), "retail": retail, "outdir": str(outdir)}
                 for i, (lab, body) in enumerate(vs)]
        t0 = time.time()
        best = {"pct": -2.0, "bad": 10 ** 9, "label": ""}
        hits = []
        with ProcessPoolExecutor(max_workers=a.jobs) as ex:
            for f in as_completed([ex.submit(_job, b) for b in batch]):
                r = f.result()
                if not r.get("built") or r["pct"] < 0:
                    continue
                if (r["pct"], -r["bad"]) > (best["pct"], -best["bad"]):
                    best = r
                if r["bad"] == 0:
                    hits.append(r)
        verdict = "no better"
        if hits:
            import unit_sections  # noqa: PLC0415
            for r in hits[:4]:
                buf = io.StringIO()
                with redirect_stdout(buf):
                    rc = unit_sections.one(unit, r["src"], comp, S.split_flags(flags), "")
                if rc == 0:
                    entries.append({"unit": unit, "src": r["src"], "compiler": comp,
                                    "flags": S.split_flags(flags)})
                    out.parent.mkdir(parents=True, exist_ok=True)
                    out.write_text(json.dumps(entries, indent=1))
                    exact.add(unit)
                    verdict = f"EXACT via {r['label']}"
                    print(f"{unit}: {verdict}", flush=True)
                    break
                verdict = f"text exact ({r['label']}) but not installable"
        c.execute("insert into w_finish_ledger(unit,bytes,pct_before,pct_after,compiler,flags,"
                  "verdict,note,ts) values(?,?,?,?,?,?,?,?,?)",
                  (unit, 0, 0.0, best.get("pct", 0.0), comp, flags, verdict,
                   f"fields search {len(vs)} variants, best {best.get('label')} "
                   f"bad={best.get('bad')} in {time.time() - t0:.1f}s", time.time()))
        c.commit()
        if verdict != "no better":
            print(f"{unit:38s} {len(vs):4d} variants -> bad={best.get('bad')} {verdict}",
                  flush=True)
    print(f"{len(exact)} exact in {out} ({tried} units searched)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
