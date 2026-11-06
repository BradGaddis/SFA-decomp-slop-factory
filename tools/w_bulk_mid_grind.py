#!/usr/bin/env python3
"""Residual-driven micro-edit hill climb: finish a near-miss body without a human.

The band's remaining bodies are not blank - 40 of them are 75-99 % and differ from retail
by one or two instruction words. Those words are chosen by a handful of source-level
facts (a signed vs unsigned load, an `|` vs a mask-and-set, a pointer vs an index, a
float width) and every wave so far rediscovered them by hand, one unit at a time.

This tool closes that loop mechanically. It reads the best stored body for a unit, then
hill-climbs over a catalog of *reversible source spellings*: each round it applies every
catalog edit at every match, compiles and scores each variant, and keeps the edit that
raises the score. It stops on exact, or when a full round produces no improvement.

Scoring is `match.score` (sections + relocations + positional words), then the module's
real addressing mode via `with_module_flags`, so a verdict here is one a drain would act
on. An improvement is only accepted when the object still has retail's `.text` length -
a variant that gains words by duplicating code is not progress.

    python3 tools/w_bulk_mid_grind.py --min-pct 60 --jobs 12
    python3 tools/w_bulk_mid_grind.py --unit main:auto_fn_80051344_text --rounds 4 -v
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WDB = ROOT / "scratch" / "work" / "w_bulk_mid" / "slice.db"
WORK = ROOT / "scratch" / "work" / "w_bulk_mid" / "grind"
TMP = WORK / "tmp"

SCHEMA = """
create table if not exists grind_state(
  unit text primary key, module text, base_pct real, pct real, rounds int,
  edits text, compiler text, flags text, exact int, ts real);
create table if not exists grind_src(unit text primary key, src text, ts real);
"""

# (label, compiled regex, replacement) - every edit is applied at every match, one label at
# a time, so a body with three `s16 *` sites gets one variant, not three.
CATALOG = [
    ("s16u16", re.compile(r"\bs16\b"), "u16"),
    ("u16s16", re.compile(r"\bu16\b"), "s16"),
    ("s8u8", re.compile(r"\bs8\b"), "u8"),
    ("u8s8", re.compile(r"\bu8\b"), "s8"),
    ("s32u32", re.compile(r"\bs32\b"), "u32"),
    ("u32s32", re.compile(r"\bu32\b"), "s32"),
    ("cmplwi", re.compile(r"(M2C_FIELD\([^)]*\))\s*!=\s*0\b"), r"(u32) \1 != 0"),
    ("cmpwi", re.compile(r"\(u32\) (\(M2C_FIELD\([^)]*\)\)) != 0"), r"\1 != 0"),
    ("le0lt1", re.compile(r"<=\s*0\b"), "== 0"),
    ("lt0", re.compile(r"<\s*0\b"), "== 0"),
    ("mask_or", re.compile(r"\(([^;()]+)\s*\|\s*(\d+)\)"), r"(((\1) & ~\2) | \2)"),
    ("and_not", re.compile(r"\(([^;()]+)\s*&\s*~(\d+)\)"), r"(\1)"),
    ("ptr_index", re.compile(r"M2C_FIELD\((\w+), (\w+) \*, (0x[0-9A-Fa-f]+|\d+)\)"),
     r"*({\2} *)((u8 *)(\1) + \3)"),
    ("f32f64", re.compile(r"\bf32\b"), "f64"),
    ("f64f32", re.compile(r"\bf64\b"), "f32"),
    ("uint", re.compile(r"\(u32\)"), ""),
    ("neg", re.compile(r"-\((M2C_FIELD\([^)]*\))\)"), r"(0 - \1)"),
    ("not", re.compile(r"!\((M2C_FIELD\([^)]*\))\)"), r"\1 == 0"),
]


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=60)
    c.execute("pragma journal_mode=wal")
    return c


def score_text(unit: str, module: str, text: str, suffix: str,
               compiler: str, flags: list[str], tag: str) -> tuple[float, bool, int]:
    d = TMP / f"{abs(hash((unit, tag))) % 10**12}"
    d.mkdir(parents=True, exist_ok=True)
    p = d / f"u{suffix}"
    p.write_text(text)
    obj = d / "u.o"
    if obj.exists():
        obj.unlink()
    full = M.with_module_flags(module, flags)
    ok, _log = M.build(p, obj, compiler, full)
    if not ok:
        return -1.0, False, 0
    r = M.score(module, unit.split(":")[-1], obj)
    nbytes = len(M.section_bytes(obj).get(".text", b""))
    return r["pct"], r["ok"], nbytes


def variants(text: str) -> list[tuple[str, str]]:
    """Line-scoped source spellings, plus the whole-body type swaps.

    A whole-body regex is the wrong granularity: a body with three `s16` sites gets one
    variant whether or not all three are wrong, and nested parentheses defeat the pattern.
    Mutating one line at a time gives the hill climb a unit of change that matches the
    thing being tested - one comparison, one cast, one store width.
    """
    out = []
    seen = {text}
    lines = text.splitlines(keepends=True)
    single = [
        ("ne", lambda s: s.replace("!=", "==") if "!=" in s else None),
        ("eq", lambda s: s.replace("==", "!=") if "==" in s else None),
        ("le", lambda s: s.replace("<=", ">") if "<=" in s else None),
        ("lt", lambda s: s.replace(" < ", " <= ") if " < " in s else None),
        ("ge", lambda s: s.replace(">=", "<") if ">=" in s else None),
        ("gt", lambda s: s.replace(" > ", " >= ") if " > " in s else None),
        ("or2and", lambda s: s.replace(" | ", " & ") if " | " in s else None),
        ("and2or", lambda s: s.replace(" & ", " | ") if " & " in s else None),
        ("s16", lambda s: s.replace("s16", "u16") if "s16" in s else None),
        ("u16", lambda s: s.replace("u16", "s16") if "u16" in s else None),
        ("s8", lambda s: re.sub(r"\bs8\b", "u8", s) if re.search(r"\bs8\b", s) else None),
        ("u8", lambda s: re.sub(r"\bu8\b", "s8", s) if re.search(r"\bu8\b", s) else None),
        ("s32", lambda s: s.replace("s32", "u32") if "s32" in s else None),
        ("u32", lambda s: s.replace("u32", "s32") if "u32" in s else None),
        ("f32", lambda s: s.replace("f32", "f64") if "f32" in s else None),
        ("u32cast", lambda s: re.sub(r"(M2C_FIELD\([^;]*?\)) != 0",
                                     r"(u32) \1 != 0", s) if "!= 0" in s else None),
        ("nou32cast", lambda s: s.replace("(u32) ", "") if "(u32) " in s else None),
        ("cast8", lambda s: re.sub(r"= (.+);$", r"= (u8) (\1);", s.strip())
         if " = " in s and s.rstrip().endswith(";") else None),
        ("cast16", lambda s: re.sub(r"= (.+);$", r"= (u16) (\1);", s.strip())
         if " = " in s and s.rstrip().endswith(";") else None),
        ("cast32", lambda s: re.sub(r"= (.+);$", r"= (s32) (\1);", s.strip())
         if " = " in s and s.rstrip().endswith(";") else None),
        ("maskor", lambda s: re.sub(r"\(([^;]+?) \| (\d+)\)", r"((\1 & ~\2) | \2)", s)
         if " | " in s else None),
    ]
    for idx, line in enumerate(lines):
        for label, fn in single:
            new = fn(line)
            if not new or new == line:
                continue
            cand = "".join(lines[:idx] + [new + ("\n" if line.endswith("\n") else "")] +
                           lines[idx + 1:])
            if cand in seen:
                continue
            seen.add(cand)
            out.append((f"L{idx}:{label}", cand))
    # whole-body type swap, for the cases where the lift guessed one type everywhere
    for label, rx, rep in CATALOG:
        if rx.search(text):
            new = rx.sub(rep, text)
            if new != text and new not in seen:
                seen.add(new)
                out.append((label, new))
    return out


def best_body(c, uid, module):
    row = c.execute("select src, compiler, flags from w_cand_src where unit=? "
                    "order by pct desc, ts desc limit 1", (uid,)).fetchone()
    if row:
        return row
    g = c.execute("select src from grind_src where unit=?", (uid,)).fetchone()
    if g:
        return (g[0], "GC/1.3", "-O4,p")
    return None


def grind(row, args):
    module, unit = row
    uid = f"{module}:{unit}"
    c = conn()
    b = best_body(c, uid, module)
    c.close()
    if not b:
        return uid, module, None
    text, stored_comp, stored_flags = b
    suffix = ".cp" if 'extern "C"' in text else ".c"
    retail_n = len(M.section_bytes(M.unit_paths(module, unit)["retail"]).get(".text", b""))
    # recipe: prefer the stored one, but verify; fall back to the sweep's best cell
    cells = [(stored_comp, M.parse_flags(stored_flags) if hasattr(M, "parse_flags") else
              stored_flags.split())]
    try:
        from unit_sections import parse_flags
        cells = [(stored_comp, parse_flags(stored_flags))]
    except Exception:
        cells = [(stored_comp, stored_flags.split())]
    best_pct, best_ok, best_text, best_cell = -2.0, False, text, cells[0]
    edits = []
    for comp, flags in cells:
        pct, ok, nb = score_text(uid, module, text, suffix, comp, flags, "base")
        if nb == retail_n and pct > best_pct:
            best_pct, best_ok, best_cell = pct, ok, (comp, flags)
    if best_pct < 0:
        return uid, module, {"pct": -1.0, "note": "base does not build"}
    for rnd in range(args.rounds):
        if best_ok:
            break
        cand = []
        for label, new in variants(best_text):
            for comp, flags in cells:
                cand.append((label, new, comp, flags))
        improved = None
        for label, new, comp, flags in cand:
            pct, ok, nb = score_text(uid, module, new, suffix, comp, flags,
                                     f"{rnd}:{label}")
            if nb != retail_n:
                continue
            if pct > best_pct + 1e-9 or (ok and not best_ok):
                best_pct, best_ok, best_text, best_cell = pct, ok, new, (comp, flags)
                improved = label
                if ok:
                    break
        if improved is None:
            break
        edits.append(improved)
    c = conn()
    c.execute("insert or replace into grind_src values(?,?,?)", (uid, best_text, time.time()))
    c.execute("insert or replace into grind_state values(?,?,?,?,?,?,?,?,?,?)",
              (uid, module, -1.0, best_pct, len(edits), ",".join(edits),
               best_cell[0], " ".join(best_cell[1]), 1 if best_ok else 0, time.time()))
    c.commit()
    c.close()
    return uid, module, {"pct": best_pct, "ok": best_ok, "edits": edits,
                         "compiler": best_cell[0], "flags": " ".join(best_cell[1])}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--unit")
    ap.add_argument("--min-pct", type=float, default=60.0)
    ap.add_argument("--rounds", type=int, default=3)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("-v", action="store_true")
    a = ap.parse_args()
    c = conn()
    c.executescript(SCHEMA)
    c.commit()
    s = sqlite3.connect(WDB)
    all_units = {m + ":" + u: (m, u) for m, u in s.execute("select module,unit from slice")}
    if a.unit:
        rows = [all_units[a.unit]]
    else:
        rows = []
        for uid, best in c.execute("select unit, best from sweep_state where best>=? "
                                   "order by best desc", (a.min_pct,)):
            if uid in all_units:
                rows.append(all_units[uid])
        if a.limit:
            rows = rows[:a.limit]
    print(f"{len(rows)} units, rounds={a.rounds}", flush=True)
    TMP.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(TMP / "wibo"))
    wins = 0
    t0 = time.time()
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = {ex.submit(grind, r, a): r for r in rows}
        for f in as_completed(futs):
            uid, module, res = f.result()
            if res is None:
                continue
            if res.get("ok"):
                wins += 1
                print(f"EXACT {uid} {res['compiler']} {res['flags']} "
                      f"edits={','.join(res['edits'])}", flush=True)
            elif a.v and res["pct"] > 0:
                print(f"  {uid} {res['pct']:.2f} {','.join(res['edits'])}", flush=True)
    print(f"done {len(rows)} units wins={wins} in {time.time()-t0:.0f}s", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
