#!/usr/bin/env python3
"""Vary each declared local's size and width - the residual a wrong *declaration* leaves.

Two units in this pool differed from retail in six words, all of them stack offsets:
`stwu r1,-0x30` against `stwu r1,-0x40`, `lwz r0,0x34(r1)` against `0x44(r1)`. The body
matched instruction for instruction; the frame was 16 bytes larger because the source
declared `short local_18[10]` where the original declared `short local_18[8]`. A local that
is never read still occupies the frame, so a wrong array length is invisible in the code and
visible only in the prologue - and no text-matching tool can see it, because every
instruction that uses the local is offset-correct.

The same argument holds for width: `lhz` against `lha` is `u16` against `s16`, and `cmpw`
against `cmplw` is a signedness that a cast can change. So this tool varies what the
*declarations* say, recompiles, and keeps a body only when `unit_sections.py` accepts it.

    python3 tools/w_finish_locals.py --max-bad 12 --jobs 10
    python3 tools/w_finish_locals.py --unit main:fn_80199D4C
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

WORK = S.WORK / "locals"

_TYPES = ["u8", "s8", "u16", "s16", "u32", "s32", "int", "unsigned int", "short", "char"]
_SIZES = [1, 2, 3, 4, 5, 6, 8, 10, 12, 16, 20, 24, 32]

_DECL = re.compile(
    r"^(\s*)([A-Za-z_][\w ]*?)\s*\*{0,2}\s*([A-Za-z_]\w*)\s*"
    r"(\[\s*(\d+)\s*\])?\s*;\s*$", re.M)


def decls(text: str) -> list[dict]:
    """Function-scope declarations, at depth 1 of the outermost body."""
    start = text.find("{")
    if start < 0:
        return []
    depth = 0
    end = len(text)
    for i, ch in enumerate(text[start:], start):
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                end = i
                break
    body = text[start:end]
    out = []
    for m in _DECL.finditer(body):
        indent, typ, name, _arr, n = m.groups()
        t = typ.strip()
        if t in ("return", "else", "case") or t.endswith(")"):
            continue
        if "(" in t:
            continue
        # `m.end(4)` is -1 when the declaration has no array: taking it unconditionally
        # produced a span that ran backwards and duplicated the function header into the
        # body, which compiled to "';' expected" on every variant.
        end = m.end(4) if m.group(4) else m.end(3)
        out.append({"span": (start + m.start(2), start + end),
                    "type": t, "name": name, "n": int(n) if n else None,
                    "text": m.group(0)})
    return out


def variants(text: str, limit: int) -> list[tuple[str, str]]:
    out: list[tuple[str, str]] = []
    for d in decls(text):
        a, b = d["span"]
        if d["n"] is not None:
            for size in _SIZES:
                if size == d["n"]:
                    continue
                new = f"{d['type']} {d['name']} [{size}]"
                out.append((f"{d['name']}[{size}]", text[:a] + new + text[b:]))
                if len(out) >= limit:
                    return out
        else:
            for typ in _TYPES:
                if typ == d["type"]:
                    continue
                new = f"{typ} {d['name']}"
                out.append((f"{d['name']}:{typ}", text[:a] + new + text[b:]))
                if len(out) >= limit:
                    return out
    return out


def _job(args: dict) -> dict:
    p = Path(args["outdir"]) / f"{args['tag']}.c"
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(args["text"])
    obj = Path(args["outdir"]) / f"{args['tag']}.o"
    ok, _log = M.build(p, obj, args["compiler"], args["flags"])
    if not ok:
        return {"tag": args["tag"], "label": args["label"], "pct": -1.0, "bad": 10 ** 9,
                "src": str(p), "built": False}
    a = M.section_bytes(obj).get(".text", b"")
    b = M.section_bytes(Path(args["retail"])).get(".text", b"")
    words = min(len(a), len(b)) // 4
    bad = [i for i in range(words) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4]]
    return {"tag": args["tag"], "label": args["label"], "built": True,
            "pct": 100.0 * (words - len(bad)) / words if words else 0.0,
            "bad": len(bad) + abs(len(a) - len(b)) // 4, "src": str(p)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--max-bad", type=int, default=12)
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--limit-variants", type=int, default=240)
    ap.add_argument("--max-units", type=int, default=0)
    ap.add_argument("--emit", default=str(S.WORK / "manifest_locals.json"))
    a = ap.parse_args(argv)

    c = S.conn()
    rows = c.execute("select unit, compiler, flags, bad from w_finish_residual "
                     "where bad <= ? order by bad asc", (a.max_bad,)).fetchall()
    want = set(a.unit)
    jobs = []
    for unit, comp, flags, bad in rows:
        if want and unit not in want:
            continue
        mod, _, stem = unit.rpartition(":")
        suffix = c.execute("select suffix from w_cand_src where unit=? order by pct desc",
                           (unit,)).fetchone()
        src = S.SRC / (stem + ((suffix[0] if suffix else ".c") or ".c"))
        if src.is_file():
            jobs.append({"unit": unit, "compiler": comp, "flags": flags, "src": src,
                         "bad": bad})
    if a.max_units:
        jobs = jobs[:a.max_units]
    if not jobs:
        print("nothing to try")
        return 1

    os.environ["MWCC_TMP"] = str(S.WORK / "tmp")
    out = Path(a.emit)
    entries = json.loads(out.read_text()) if out.is_file() else []
    exact = {e["unit"] for e in entries}
    for j in jobs:
        unit = j["unit"]
        if unit in exact:
            continue
        text = j["src"].read_text()
        vs = variants(text, a.limit_variants)
        if not vs:
            continue
        mod, _, stem = unit.rpartition(":")
        retail = str(M.unit_paths(mod, stem)["retail"])
        outdir = WORK / f"{mod}__{stem}"
        batch = [{"tag": f"v{i:04d}", "label": lab, "text": body,
                  "compiler": j["compiler"], "flags": S.split_flags(j["flags"]),
                  "retail": retail, "outdir": str(outdir)}
                 for i, (lab, body) in enumerate(vs)]
        t0 = time.time()
        best = {"pct": -2.0, "bad": 10 ** 9, "label": "", "src": ""}
        hits = []
        with ProcessPoolExecutor(max_workers=a.jobs) as ex:
            futs = [ex.submit(_job, b) for b in batch]
            for f in as_completed(futs):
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
                    rc = unit_sections.one(unit, r["src"], j["compiler"],
                                           S.split_flags(j["flags"]), "")
                if rc == 0:
                    entries.append({"unit": unit, "src": r["src"],
                                    "compiler": j["compiler"],
                                    "flags": S.split_flags(j["flags"])})
                    out.parent.mkdir(parents=True, exist_ok=True)
                    out.write_text(json.dumps(entries, indent=1))
                    exact.add(unit)
                    verdict = f"EXACT via {r['label']}"
                    break
                verdict = f"text exact ({r['label']}) but not installable"
        c.execute("insert into w_finish_ledger(unit,bytes,pct_before,pct_after,compiler,flags,"
                  "verdict,note,ts) values(?,?,?,?,?,?,?,?,?)",
                  (unit, 0, 0.0, best.get("pct", 0.0), j["compiler"], j["flags"], verdict,
                   f"locals search {len(vs)} variants, best {best.get('label')} "
                   f"bad={best.get('bad')} in {time.time() - t0:.1f}s", time.time()))
        c.commit()
        if verdict != "no better" or best.get("bad", 99) <= max(2, j["bad"]):
            print(f"{unit:38s} {len(vs):4d} variants -> bad={best.get('bad'):3d} "
                  f"{verdict} ({best.get('label')})", flush=True)
    print(f"{len(exact)} exact in {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
