#!/usr/bin/env python3
"""w_bulk_small_construct: apply a named source construct to EVERY band unit and measure.

The lane's first grammar was per-unit and local (single edits). This one carries the constructs
that a near-miss actually needed, as whole-body transforms that are cheap enough to run against
the entire band:

    decl-reverse     reverse the leading local-declaration block. MWCC hands stack slots (and,
                     for the accumulator case, callee-saved registers) out in declaration order,
                     so a lift that names locals in address order lays the frame out backwards.
                     Measured: main:fn_8017D754 43.90 -> 58.54 %.
    unsigned-locals  retype every `int X;` local to `undefined4` (unsigned). A comparison against
                     a call's result is `cmplwi` when the result is unsigned and `cmpwi` when it is
                     not. Measured: main:fn_8017D754 cmplwi/cmpwi gone.
    invert-ifelse    swap the arms of an `if/else` so the zero arm is the branch target. Measured:
                     main:fn_8017D754 60.98 -> 100.00 % (byte-exact).
    all-three        the composition above; the unit installs.

    python3 tools/w_bulk_small_construct.py --jobs 12 [--max-bytes 256]

Rows land in `w_bulk_small_construct`; anything that reaches the install bar is written to the
lane manifest.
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
OUT = WORK / "construct"
MANIFEST = WORK / "manifest.json"

SCHEMA = """
create table if not exists w_bulk_small_construct (
  unit text not null, construct text not null, compiler text not null, flags text not null,
  text_pct real, sig text, pass int, src text, ts real,
  primary key (unit, construct, compiler, flags));
"""

LEAD = re.compile(r"^((?:[ \t]*(?:unsigned |signed )?[A-Za-z_][A-Za-z0-9_]*[ \t*]+"
                  r"[A-Za-z_][A-Za-z0-9_]*(?:\[[^\]]*\])?[ \t]*;[ \t]*\n)+)", re.M)
# Indentation-anchored: m2c and Ghidra bodies both indent their blocks, and a pattern that
# requires the closing brace at column 0 matched almost nothing (437 cells over 488 units).
IFELSE = re.compile(
    r"^(?P<ind>[ \t]*)if \((?P<cond>[^;{}]+?)\) \{\n"
    r"(?P<a>.*?)"
    r"^(?P=ind)\}[ \t]*(?:\n[ \t]*)?else[ \t]*\{\n"
    r"(?P<b>.*?)"
    r"^(?P=ind)\}[ \t]*\n",
    re.M | re.S)


def decl_reverse(text: str) -> str:
    m = LEAD.search(text)
    if not m:
        return text
    lines = [ln for ln in m.group(1).splitlines(keepends=True) if ln.strip()]
    if len(lines) < 2:
        return text
    return text[: m.start(1)] + "\n" + "".join(reversed(lines)) + text[m.end(1):]


def unsigned_locals(text: str) -> str:
    return re.sub(r"^([ \t]*)int ([A-Za-z_][A-Za-z0-9_]*)[ \t]*;", r"\1undefined4 \2;",
                  text, flags=re.M)


def invert_ifelse(text: str, which: int = 0) -> str:
    """Swap one `if/else`'s arms so the branch target is the other arm.

    `which` selects the occurrence, so a body with several if/else blocks can be tried at each
    one: the `fn_8017D754` result came from inverting the *only* if/else, but a body with two
    blocks needs both tried before the construct is called inert.
    """
    matches = list(IFELSE.finditer(text))
    if not matches:
        return text
    m = matches[which] if which < len(matches) else matches[0]
    ind = m.group("ind")
    cond = m.group("cond").strip()
    if cond.startswith("!"):
        neg = cond[1:].strip()
    elif " == " in cond:
        neg = cond.replace(" == ", " != ", 1)
    elif " != " in cond:
        neg = cond.replace(" != ", " == ", 1)
    elif " < " in cond:
        neg = cond.replace(" < ", " >= ", 1)
    elif " > " in cond:
        neg = cond.replace(" > ", " <= ", 1)
    else:
        neg = "!" + cond
    body = (f"{ind}if ({neg}) {{\n{m.group('b')}{ind}}}\n"
            f"{ind}else {{\n{m.group('a')}{ind}}}\n")
    return text[: m.start()] + body + text[m.end():]


def _arms(text: str) -> list[tuple[str, str]]:
    n = len(IFELSE.findall(text))
    return [(f"invert-ifelse#{k}", invert_ifelse(text, k)) for k in range(min(n, 4))]


CONSTRUCTS = [
    ("decl-reverse", decl_reverse),
    ("unsigned-locals", unsigned_locals),
    ("invert-ifelse", invert_ifelse),
    ("rev+unsigned", lambda t: unsigned_locals(decl_reverse(t))),
    ("rev+invert", lambda t: invert_ifelse(decl_reverse(t))),
    ("unsigned+invert", lambda t: invert_ifelse(unsigned_locals(t))),
    ("all-three", lambda t: invert_ifelse(unsigned_locals(decl_reverse(t)))),
]


def variants(text: str) -> list[tuple[str, str]]:
    """Every single construct, every pair, and the triple - plus each if/else arm."""
    out: list[tuple[str, str]] = []
    seen = {text}
    for name, fn in CONSTRUCTS:
        try:
            body = fn(text)
        except Exception:  # noqa: BLE001
            continue
        if body != text and body not in seen:
            seen.add(body)
            out.append((name, body))
    for name, body in _arms(text):
        if body != text and body not in seen:
            seen.add(body)
            out.append((name, body))
    for name, body in _arms(decl_reverse(text)):
        if body != text and body not in seen:
            seen.add(body)
            out.append(("rev+" + name, body))
    for name, body in _arms(unsigned_locals(decl_reverse(text))):
        if body != text and body not in seen:
            seen.add(body)
            out.append(("rev+unsigned+" + name, body))
    return out


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    return c


def _one(job) -> dict:
    unit, name, src, comp, flags, idx = job
    import w_bulk_small as B
    try:
        r = B.measure(unit, src, comp, flags, obj_tag=f"c{idx:02d}")
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "construct": name, "compiler": comp, "flags": " ".join(flags),
                "text_pct": 0.0, "sig": f"ERR {type(exc).__name__}", "pass": 0, "src": src}
    return {"unit": unit, "construct": name, "compiler": comp, "flags": " ".join(flags),
            "text_pct": r.get("text_pct") or 0.0, "sig": r.get("sig") or "",
            "pass": int(bool(r.get("installable"))), "src": src}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--max-bytes", type=int, default=256)
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--redo", action="store_true")
    a = ap.parse_args()
    import w_bulk_small as B
    import w_small2_registry as R
    c = conn()
    units = [f"{m}:{u}" for m, u in c.execute(
        "select module, unit from queue where bytes<=? order by bytes, unit", (a.max_bytes,))]
    done = set() if a.redo else {r[0] for r in c.execute(
        "select distinct unit from w_bulk_small_construct")}
    c.close()
    units = [u for u in units if u not in done]
    if a.limit:
        units = units[: a.limit]
    jobs = []
    for u in units:
        base = B.stored_bodies(u)
        if not base:
            continue
        text = base[0]["text"]
        suffix = base[0].get("suffix") or ".c"
        d = OUT / u.replace(":", "__")
        d.mkdir(parents=True, exist_ok=True)
        try:
            comp, flags = R.home(u)
        except Exception:  # noqa: BLE001
            comp, flags = "GC/2.6", ["-O4,p"]
        for i, (name, body) in enumerate(variants(text)):
            p = d / f"{i}-{re.sub(r'[^A-Za-z0-9]+', '_', name)[:40]}{suffix}"
            p.write_text(body)
            jobs.append((u, name, str(p), comp, list(flags), i))
    if not jobs:
        print("construct: nothing to run")
        return 0
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.makedirs(os.environ["MWCC_TMP"], exist_ok=True)
    print(f"construct: {len(jobs)} cell(s) over {len(units)} unit(s), jobs={a.jobs}",
          flush=True)
    from concurrent.futures import ProcessPoolExecutor
    t0 = time.time()
    hits, rows = [], []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for i, r in enumerate(pool.map(_one, jobs, chunksize=1), 1):
            rows.append(r)
            if r["pass"]:
                hits.append(r)
                print(f"  INSTALL {r['unit']}  {r['construct']}", flush=True)
            if len(rows) >= 100:
                _store(rows)
                rows.clear()
            if i % 500 == 0:
                print(f"  {i}/{len(jobs)} {time.time()-t0:.0f}s hits={len(hits)}", flush=True)
    _store(rows)
    print(f"done {time.time()-t0:.0f}s  hits={len(hits)}")
    if hits:
        old = []
        if MANIFEST.is_file():
            try:
                old = json.loads(MANIFEST.read_text())
            except ValueError:
                old = []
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
    c.executemany("insert or replace into w_bulk_small_construct "
                  "(unit,construct,compiler,flags,text_pct,sig,pass,src,ts) "
                  "values (?,?,?,?,?,?,?,?,?)",
                  [(r["unit"], r["construct"], r["compiler"], r["flags"],
                    float(r["text_pct"] or 0), r["sig"], int(r["pass"] or 0), r["src"], now)
                   for r in rows])
    c.commit()
    c.close()


if __name__ == "__main__":
    raise SystemExit(main())
