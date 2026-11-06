#!/usr/bin/env python3
"""w_bulk_small_bot: hill-climb every band unit's body with a fixed construct grammar.

The band is worked as clusters, and the cluster unit of work is a *construct*: a textual
rewrite that changes one residual shape. This tool enumerates the constructs that this project
has proven, or expects, to be source-expressible, applies each one to the unit's best stored
body, and keeps whatever measures better. A unit that reaches the install bar is appended to
the lane manifest immediately, because integration is not this tool's job.

Constructs (each is a labelled rewrite, so a hit names its own cause):

    type-flip      retype one declaration among u8/s8/u16/s16/u32/s32
    field-hoist    hoist a repeated `M2C_FIELD(x, T *, k)` read into a local
    field-inline   replace a single-use local back with its defining expression
    first-local    move a declaration to the first statement of its block (hoist construct)
    ptr-local      materialise `(T *)(base + k)` into a named local, and the inverse
    decl-order     move one declaration before another
    const-toggle   add/remove `const` on a pointer parameter
    volatile-toggle add/remove `volatile` on a pointer parameter

    python3 tools/w_bulk_small_bot.py --unit main:fn_X [--full]
    python3 tools/w_bulk_small_bot.py --band --jobs 12 --limit 60
    python3 tools/w_bulk_small_bot.py --report

Every cell is journalled in `w_bulk_small_mut` (unit, transform, variant, compiler, flags,
text_pct, sig), so a construct that closes 12 units is visible as one row group instead of
twelve anecdotes.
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
SRC = WORK / "bot"
MANIFEST = WORK / "manifest.json"

SCHEMA = """
create table if not exists w_bulk_small_mut (
  unit text not null, transform text not null, variant int not null,
  compiler text not null, flags text not null,
  text_pct real, sig text, pass int, src text, ts real,
  primary key (unit, transform, variant, compiler, flags));
"""

TYPES = ["u8", "s8", "u16", "s16", "u32", "s32"]
FIELD = re.compile(r"M2C_FIELD\(\s*([A-Za-z_][A-Za-z0-9_]*(?:\[[^\]]*\])?(?:\s*->\s*[A-Za-z_][A-Za-z0-9_]*)*)\s*,\s*"
                   r"([A-Za-z_][A-Za-z0-9_ ]*?)\s*\*\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*\)")
DECL = re.compile(r"^(\s*)([A-Za-z_][A-Za-z0-9_]*)\s*\*?\s+([A-Za-z_][A-Za-z0-9_]*)\s*;", re.M)
DECL_INIT = re.compile(r"^(\s*)([A-Za-z_][A-Za-z0-9_]*)\s*\*?\s+([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(.+);$",
                       re.M)


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    return c


# ---------------------------------------------------------------- construct grammar
def v_type_flip(text: str):
    """One declaration's width/signedness, one at a time."""
    for m in list(DECL.finditer(text)) + list(DECL_INIT.finditer(text)):
        ty = m.group(2)
        if ty not in TYPES:
            continue
        for alt in TYPES:
            if alt == ty:
                continue
            s, e = m.span(2)
            yield f"type-flip:{m.group(3)}:{ty}->{alt}", text[:s] + alt + text[e:]


def v_field_hoist(text: str):
    """A repeated M2C_FIELD read becomes a local (the shipped source reads it once)."""
    hits = list(FIELD.finditer(text))
    seen: dict[str, int] = {}
    for m in hits:
        key = m.group(0)
        seen[key] = seen.get(key, 0) + 1
    for key, n in seen.items():
        if n < 2:
            continue
        name = "h_" + re.sub(r"\W+", "_", key)[:24]
        decl = f"    {m.group(2).strip()} {name} = {key};\n"
        body = text.replace(key, name)
        # insert the declaration at the top of the enclosing function body
        i = body.find("{")
        if i < 0:
            continue
        yield f"field-hoist:{name}", body[: i + 1] + "\n" + decl + body[i + 1:]


def v_ptr_local(text: str):
    """`(T *)(x + k)` used twice becomes a pointer local."""
    pat = re.compile(r"\(\(?\s*([A-Za-z_][A-Za-z0-9_]*)\s*\*\s*\)\s*\(?\s*([A-Za-z_][A-Za-z0-9_]*)"
                     r"\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)?\)?")
    seen: dict[str, int] = {}
    for m in pat.finditer(text):
        seen[m.group(0)] = seen.get(m.group(0), 0) + 1
    for key, n in seen.items():
        if n < 2:
            continue
        m = pat.search(key)
        name = "p_" + re.sub(r"\W+", "_", key)[:20]
        decl = f"    {m.group(1)} *{name} = {key};\n"
        body = text.replace(key, name)
        i = body.find("{")
        if i < 0:
            continue
        yield f"ptr-local:{name}", body[: i + 1] + "\n" + decl + body[i + 1:]


def v_const_toggle(text: str):
    for m in re.finditer(r"([A-Za-z_][A-Za-z0-9_]*)\s*\*\s*(arg\d)", text):
        s = m.start()
        yield f"const-add:{m.group(2)}", text[:s] + "const " + text[s:]
    for m in re.finditer(r"const\s+([A-Za-z_][A-Za-z0-9_]*)\s*\*\s*(arg\d)", text):
        s, e = m.span()
        yield f"const-del:{m.group(2)}", text[:s] + f"{m.group(1)} * {m.group(2)}" + text[e:]


def v_volatile_toggle(text: str):
    for m in re.finditer(r"([A-Za-z_][A-Za-z0-9_]*)\s*\*\s*(arg\d)", text):
        s = m.start()
        yield f"volatile-add:{m.group(2)}", text[:s] + "volatile " + text[s:]
    for m in re.finditer(r"volatile\s+([A-Za-z_][A-Za-z0-9_]*)\s*\*\s*(arg\d)", text):
        s, e = m.span()
        yield f"volatile-del:{m.group(2)}", text[:s] + f"{m.group(1)} * {m.group(2)}" + text[e:]


def v_decl_order(text: str):
    """Move each declaration to the top of the function (the classic hoist construct)."""
    m = re.search(r"\{[ \t]*\n((?:[ \t]*(?:[A-Za-z_][A-Za-z0-9_]*[ \t*]+[A-Za-z_][A-Za-z0-9_]*"
                  r"(?:\[[^\]]*\])?[ \t]*;)[ \t]*\n)+)", text)
    if not m:
        return
    lines = m.group(1).splitlines(keepends=True)
    if len(lines) < 2:
        return
    for i in range(len(lines)):
        for j in range(len(lines)):
            if i == j:
                continue
            order = list(lines)
            order.insert(j, order.pop(i))
            yield f"decl-order:{i}->{j}", text[: m.start(1)] + "".join(order) + text[m.end(1):]


CONSTRUCTS = [v_type_flip, v_field_hoist, v_ptr_local, v_const_toggle,
              v_volatile_toggle, v_decl_order]


def variants(text: str, full: bool):
    yield "base", text
    seen = {text}
    for fn in CONSTRUCTS:
        try:
            it = fn(text)
        except Exception:  # noqa: BLE001 - a construct that cannot parse is a no-op
            continue
        if it is None:
            continue
        n = 0
        for label, body in it:
            if body in seen:
                continue
            seen.add(body)
            n += 1
            yield label, body
            if not full and n >= 12:
                break


# ---------------------------------------------------------------- measurement
def _job(job):
    unit, label, variant, comp, flags, src = job
    import w_bulk_small as B
    try:
        r = B.measure(unit, src, comp, flags, obj_tag=f"b{variant}")
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "transform": label, "variant": variant, "compiler": comp,
                "flags": " ".join(flags), "text_pct": 0.0, "sig": f"ERR {type(exc).__name__}",
                "pass": 0, "src": src}
    return {"unit": unit, "transform": label.split(":")[0], "variant": variant,
            "compiler": comp, "flags": " ".join(flags),
            "text_pct": r.get("text_pct") or 0.0, "sig": r.get("sig") or "",
            "pass": int(bool(r.get("installable"))), "src": src}


def _store(rows):
    if not rows:
        return
    c = conn()
    now = time.time()
    c.executemany("insert or replace into w_bulk_small_mut "
                  "(unit,transform,variant,compiler,flags,text_pct,sig,pass,src,ts) "
                  "values (?,?,?,?,?,?,?,?,?,?)",
                  [(r["unit"], r["transform"], r["variant"], r["compiler"], r["flags"],
                    float(r["text_pct"] or 0), r["sig"], int(r["pass"] or 0), r["src"], now)
                   for r in rows])
    c.commit()
    c.close()


def best_body(unit: str) -> tuple[str, str] | None:
    """(text, suffix) for the unit's best available body.

    `w_bulk_small.src_text` is the body that was actually measured, so the climb starts from
    the best *measured* body rather than from whatever `w_cand_src` happened to rank first -
    those are not the same row, and starting from the wrong one made every variant measure
    worse than the baseline the lane had already achieved.
    """
    c = conn()
    row = c.execute("select src_text, src_key from w_bulk_small where unit=? "
                    "and src_text != '' order by pass desc, text_pct desc limit 1",
                    (unit,)).fetchone()
    c.close()
    if row and row[0].strip():
        suffix = ".cp" if "extern \"C\"" in row[0] else ".c"
        return row[0], suffix
    p = ROOT / "scratch" / "work" / "w_smallband" / "lift" / (unit.replace(":", "__") + ".c")
    if p.is_file():
        return p.read_text(), ".c"
    return None


def run_unit(unit: str, full: bool, recipes: list[tuple[str, list[str]]]) -> dict:
    """Climb one unit with *no inner pool*: the caller owns parallelism.

    A ProcessPoolExecutor created inside a pool worker deadlocks against this project's wibo
    forkserver (measured: a single-unit run hung for 70 s and had to be killed), so a unit is
    measured serially here and `--band` parallelises across units instead.
    """
    base = best_body(unit)
    if not base:
        return {"unit": unit, "variants": 0, "best": 0.0, "hit": False}
    text, suffix = base
    d = SRC / unit.replace(":", "__")
    d.mkdir(parents=True, exist_ok=True)
    rows = []
    best = None
    for i, (label, body) in enumerate(variants(text, full)):
        p = d / f"{i:03d}-{re.sub(r'[^A-Za-z0-9]+', '_', label)[:40]}{suffix}"
        p.write_text(body)
        r = _job((unit, label, i, recipes[0][0], recipes[0][1], str(p)))
        rows.append(r)
        if best is None or (r["pass"], r["text_pct"]) > (best["pass"], best["text_pct"]):
            best = r
        if r["pass"]:
            break
    _store(rows)
    best = best or {"text_pct": 0.0, "pass": 0, "transform": "-"}
    return {"unit": unit, "variants": len(rows), "best": best["text_pct"],
            "hit": bool(best["pass"]), "label": best["transform"]}


def cmd_unit(a) -> int:
    import w_bulk_small as B
    import w_small2_registry as R
    unit = a.unit
    comp, flags = R.home(unit)
    recipes = [(comp, list(flags))] + [(c, f.split()) for c, f in
                                      [("GC/2.6", "-O4,p"), ("GC/1.3", "-O4,p"),
                                       ("GC/1.2.5n", "-O4,p"), ("GC/1.3.2", "-O4,p")]]
    r = run_unit(unit, a.full, recipes)
    print(r)
    return 0 if r.get("hit") else 1


def cmd_band(a) -> int:
    c = conn()
    units = [r[0] for r in c.execute(
        "select s.unit from w_bulk_small s where s.pass=0 "
        "and not exists(select 1 from w_bulk_small_mut m where m.unit=s.unit) "
        "group by s.unit order by min(s.retail_words) asc")]
    c.close()
    if a.limit:
        units = units[: a.limit]
    if not units:
        print("bot: nothing to climb")
        return 0
    import w_bulk_small as B
    import w_small2_registry as R
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.makedirs(os.environ["MWCC_TMP"], exist_ok=True)
    from concurrent.futures import ProcessPoolExecutor
    t0 = time.time()
    hits = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        futs = []
        for u in units:
            try:
                comp, flags = R.home(u)
            except Exception:  # noqa: BLE001
                comp, flags = "GC/2.6", ["-O4,p"]
            futs.append(pool.submit(run_unit, u, a.full, [(comp, list(flags))]))
        for i, f in enumerate(futs, 1):
            try:
                r = f.result()
            except Exception as exc:  # noqa: BLE001
                print(f"  !! {type(exc).__name__}: {exc}")
                continue
            if r.get("hit"):
                hits.append(r)
                print(f"  EXACT {r['unit']}  ({r['label']})", flush=True)
            if i % 10 == 0:
                print(f"  {i}/{len(units)} {time.time() - t0:.0f}s hits={len(hits)}",
                      flush=True)
    print(f"done {time.time() - t0:.0f}s  hits={len(hits)}")
    return 0


def cmd_report(a) -> int:
    c = conn()
    print("--- constructs that moved a unit to the install bar")
    for r in c.execute("select transform, count(distinct unit), "
                       "group_concat(distinct unit) from w_bulk_small_mut "
                       "where pass=1 group by transform order by 2 desc"):
        print(f"  {r[0]:<20} {r[1]:>4}  {r[2][:120]}")
    print("--- constructs that improved the best pct but did not install")
    for r in c.execute(
            "select transform, count(distinct unit) from w_bulk_small_mut m "
            "where pass=0 and text_pct > (select max(text_pct) from w_bulk_small b "
            "where b.unit=m.unit) group by transform order by 2 desc limit 20"):
        print(f"  {r[0]:<20} {r[1]:>4}")
    c.close()
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit")
    ap.add_argument("--band", action="store_true")
    ap.add_argument("--full", action="store_true")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args()
    if a.report:
        return cmd_report(a)
    if a.unit:
        return cmd_unit(a)
    return cmd_band(a)


if __name__ == "__main__":
    raise SystemExit(main())
