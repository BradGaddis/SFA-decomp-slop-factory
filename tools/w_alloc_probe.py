#!/usr/bin/env python3
"""Probe MWCC's declaration-order lever directly, on units the corpus already matches.

The question is "which variable gets which callee-saved register". The retail object of a
matched unit cannot answer it by itself: there are no names in the object. But a matched
unit is the perfect lab animal, because its source is *exactly* the source that produced
retail, so any edit to it is a controlled experiment on the compiler.

This tool runs one edit: reverse the order of the function's local declarations, recompile
with the unit's own installed recipe, and compare the two instruction streams.

Three outcomes, all recorded:

  identical     the declaration order does not reach the allocator for this function
  rename        the two streams are the same instruction multiset with a *consistent*
                bijection of register numbers - the declarations moved the colouring and
                nothing else. The bijection is the measurement.
  structural    the edit changed more than colouring; discarded, not explained away

The bijection is the payload: if local declarations are handed out in declaration order
from the top of the callee-saved pool, reversing them must induce exactly the reversal of
the saved-register sequence. That is a falsifiable prediction, and `analyse` counts it.

    python3 tools/w_alloc_probe.py run [--limit N] [--jobs 4] [--modules m4 m8]
    python3 tools/w_alloc_probe.py analyse
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_alloc_corpus as C  # noqa: E402

DB = ROOT / "scratch" / "data" / "w_alloc.db"
CONF = ROOT / "config" / "GF7E01"
OUT = Path("/var/tmp/w_alloc/probe")

SCHEMA = """
CREATE TABLE IF NOT EXISTS probe (
  unit TEXT, func TEXT, n_rev INT, klass TEXT, regmap TEXT,
  pct REAL, ok INT, err TEXT, ts REAL,
  PRIMARY KEY (unit, func));
"""


def recipes() -> dict[str, tuple[str, list[str]]]:
    mw = json.loads((CONF / "unit_mw.json").read_text())
    fl = json.loads((CONF / "unit_flags.json").read_text())
    out = {}
    for name, comp in mw.items():
        out[name] = (comp, list(fl.get(name) or ["-O4,p"]))
    return out


def decl_spans(fn: dict, src: str) -> list[tuple[int, int, str]]:
    """(start, end, text) of each declaration statement, with its brace depth in the body.

    Only declarations at one depth and in the same unbroken run are safe to permute: moving a
    declaration out of its block changes its scope, and the variant stops compiling.
    """
    body = fn["body"]
    base = src.find(body)
    if base < 0:
        return []
    spans = []
    stmt_start = 0
    depth = 0
    for i, ch in enumerate(body):
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif ch == "{":
            depth += 1
            stmt_start = i + 1
        elif ch == "}":
            depth -= 1
            stmt_start = i + 1
        elif ch == ";":
            if depth == 0:
                text = body[stmt_start:i]
                lead = len(text) - len(text.lstrip())
                d = C._declarator(text)
                if d:
                    spans.append((base + stmt_start + lead, base + i + 1,
                                  body[stmt_start: i + 1].strip()))
                stmt_start = i + 1
    return spans


def decl_run(spans: list[tuple[int, int, str]], src: str) -> list[tuple[int, int, str]]:
    """The longest run of declarations separated only by whitespace or a comment."""
    best: list[tuple[int, int, str]] = []
    cur: list[tuple[int, int, str]] = []
    for i, sp in enumerate(spans):
        if not cur:
            cur = [sp]
            continue
        gap = src[cur[-1][1]:sp[0]]
        stripped = re.sub(r"/\*.*?\*/", "", gap, flags=re.S)
        stripped = re.sub(r"//[^\n]*", "", stripped)
        if stripped.strip() == "":
            cur.append(sp)
        else:
            if len(cur) > len(best):
                best = cur
            cur = [sp]
    if len(cur) > len(best):
        best = cur
    return best


LOCAL_REF = re.compile(r"[A-Za-z_]\w*")


def reorderable(spans: list[tuple[int, int, str]]) -> list[tuple[int, int, str]]:
    """Declarations that can move without changing the meaning of any initialiser.

    Two directions matter: a declaration whose initialiser reads a later local cannot move
    down, and a declaration that a later initialiser reads cannot move down past it. Both
    ends of such an edge are pinned; everything else is free.
    """
    names = []
    for s, e, t in spans:
        d = C._declarator(t)
        names.append(d[1] if d else "")
    pinned = set()
    for i, (s, e, t) in enumerate(spans):
        d = C._declarator(t)
        init = d[2] if d else ""
        if not init:
            continue
        for j, n in enumerate(names):
            if j != i and n and re.search(rf"\b{re.escape(n)}\b", init):
                pinned.add(i)
                pinned.add(j)
    return [sp for k, sp in enumerate(spans) if k not in pinned]


def disasm_words(obj: Path) -> list[tuple[str, list[str]]]:
    fs = C.disasm(obj)
    return [(mn, ops) for f in fs for _, mn, ops, _ in f["insn"]]


BARE_R = re.compile(r"^r(\d+)$")
BARE_F = re.compile(r"^f(\d+)$")
BASE_R = re.compile(r"\(r(\d+)\)$")


def regsplit(ops: list[str]) -> tuple[list[tuple | None], list[str]]:
    """Register slots of an instruction and its operand text with registers masked.

    A register can appear bare (`mr r31,r3`) or as a memory-operand base (`lwz r4,8(r31)`),
    and both are colouring decisions that a declaration permutation can move. Missing the
    base form made every memory-heavy function look "structural" when it was a pure rename.
    """
    slots = []
    masked = []
    for o in ops:
        m = BARE_R.match(o)
        if m:
            slots.append(("gpr", int(m.group(1))))
            masked.append("r?")
            continue
        m = BARE_F.match(o)
        if m:
            slots.append(("fpr", int(m.group(1))))
            masked.append("f?")
            continue
        m = BASE_R.search(o)
        if m:
            slots.append(("gpr", int(m.group(1))))
            masked.append(o[: m.start()] + "(r?)")
            continue
        slots.append(None)
        masked.append(o)
    return slots, masked


def compare(a, b) -> tuple[str, dict, str]:
    """Positional classification of the reversal variant against retail.

    The edit is a full reversal of one run of declarations, so if homes are handed out in
    declaration order the induced register map must be an involution that reverses the home
    sequence. Positional comparison is the right test here: a pure colour change keeps the
    instruction order. When the order also moves the probe says so and is discarded, because a
    scheduler change cannot be attributed to the declaration edit alone.
    """
    if len(a) != len(b):
        return "structural", {}, f"len {len(a)}!={len(b)}"
    gmap: dict[int, int] = {}
    fmap: dict[int, int] = {}
    for (m1, o1), (m2, o2) in zip(a, b):
        if m1 != m2:
            return "structural", {}, f"mnemonic {m1}!={m2}"
        s1, k1 = regsplit(o1)
        s2, k2 = regsplit(o2)
        if k1 != k2:
            return "structural", {}, f"operand {k1[:2]}!={k2[:2]}"
        for x, y in zip(s1, s2):
            if x is None:
                continue
            kind, ra = x
            kind2, rb = y
            if kind != kind2:
                return "structural", {}, "reg class"
            m = gmap if kind == "gpr" else fmap
            if m.setdefault(ra, rb) != rb:
                return "structural", {}, f"inconsistent r{ra}"
    moved = {k: v for k, v in gmap.items() if k != v}
    moved.update({k: v for k, v in fmap.items() if k != v})
    if not moved:
        return "identical", {}, ""
    vals = list(moved.values())
    if len(set(vals)) != len(vals):
        return "structural", {}, "not injective"
    return "rename", {str(k): v for k, v in sorted(moved.items())}, ""


def one(unit: str, func: str, recipe: dict, workdir: Path) -> dict:
    module, name = unit.split(":", 1)
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    row = conn.execute("SELECT src FROM unitrow WHERE unit=?", (unit,)).fetchone()
    conn.close()
    if not row:
        return {"unit": unit, "func": func, "klass": "nosrc", "err": ""}
    srcp = ROOT / row[0]
    src = srcp.read_text(errors="replace")
    fns = {f["name"]: f for f in C.parse_functions(src)}
    fn = fns.get(func)
    if fn is None:
        return {"unit": unit, "func": func, "klass": "nofn", "err": ""}
    spans = decl_run(decl_spans(fn, src), src)
    spans = reorderable(spans) if len(spans) > 1 else spans
    if len(spans) < 2:
        return {"unit": unit, "func": func, "klass": "fewdecl", "err": ""}
    texts = [t for _, _, t in spans]
    rev = list(reversed(texts))
    # Rebuild the contiguous region that holds the declarations as: gap0 + decl0 + gap1 +
    # decl1 + ... with the declarations reversed. The gaps (newlines, indentation, comments)
    # stay where they were, so the file's formatting survives and only order changes.
    first = spans[0][0]
    region_end = spans[-1][1]
    gaps = [src[first:spans[0][0]]]
    for (s, e, t), (s2, _, _) in zip(spans, spans[1:]):
        gaps.append(src[e:s2])
    out_text = src[:first]
    for i, decl in enumerate(rev):
        out_text += gaps[i] + decl
    out_text += src[region_end:]
    workdir.mkdir(parents=True, exist_ok=True)
    (workdir / f"{name}.c").write_text(out_text)
    comp, flags = recipe[name]
    flags = M.with_module_flags(module, list(flags)) if hasattr(M, "with_module_flags") \
        else list(flags)
    # No baseline compile: the unit is matched, so its retail object IS the compile of its
    # source. Compiling it again would only re-derive a known answer at 1 s per unit.
    ra = M.unit_paths(module, name)["retail"]
    pctA = 100.0
    objB = workdir / f"{name}_b.o"
    okB, logB = M.build(workdir / f"{name}.c", objB, comp, flags)
    if not okB:
        return {"unit": unit, "func": func, "klass": "build-variant-fail",
                "err": logB[-300:]}
    a = disasm_words(ra)
    b = disasm_words(objB)
    klass, gmap, why = compare(a, b)
    return {"unit": unit, "func": func, "klass": klass, "regmap": json.dumps(gmap),
            "n_rev": len(spans), "pct": pctA, "ok": 1, "err": why}


def run(limit: int, jobs: int, modules: list[str]) -> int:
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    rec = recipes()
    rows = conn.execute(
        "SELECT unit, func, n_gpr_saves, n_locals FROM fn WHERE n_locals>=2 "
        "ORDER BY n_gpr_saves DESC, n_locals DESC").fetchall()
    todo = []
    for unit, func, ns, nl in rows:
        module = unit.split(":", 1)[0]
        if modules and module not in modules:
            continue
        name = unit.split(":", 1)[1]
        if name not in rec:
            continue
        todo.append((unit, func))
        if limit and len(todo) >= limit:
            break
    print(f"probing {len(todo)} functions", file=sys.stderr)
    done = 0
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        def call(t):
            unit, func = t
            return one(unit, func, rec, OUT / unit.replace(":", "__"))
        for r in ex.map(call, todo):
            done += 1
            if done % 50 == 0:
                print(f"  {done}/{len(todo)}", file=sys.stderr, flush=True)
            conn.execute("INSERT OR REPLACE INTO probe VALUES (?,?,?,?,?,?,?,?,?)",
                         (r["unit"], r["func"], r.get("n_rev", 0), r.get("klass", ""),
                          r.get("regmap", ""), r.get("pct"), r.get("ok", 0),
                          r.get("err", ""), 0))
            conn.commit()
    return 0


def analyse() -> int:
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    print("probe outcomes")
    for k, n in conn.execute("SELECT klass, COUNT(*) FROM probe GROUP BY 1 ORDER BY 2 DESC"):
        print(f"  {k:22s} {n}")
    rows = conn.execute("SELECT unit, func, regmap, n_rev FROM probe WHERE klass='rename'"
                        ).fetchall()
    print(f"\nrename probes: {len(rows)}")
    rev_ok = 0
    for unit, func, rm, nrev in rows:
        m = {int(k): v for k, v in json.loads(rm).items()}
        # a reversal of the saved sequence must be an involution on the saved set
        if all(m.get(v) == k for k, v in m.items() if k in m):
            rev_ok += 1
    print(f"  involution (reversal-shaped) {rev_ok}/{len(rows)}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["run", "analyse"])
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--modules", nargs="*", default=[])
    a = ap.parse_args()
    if a.cmd == "run":
        return run(a.limit, a.jobs, a.modules)
    return analyse()


if __name__ == "__main__":
    sys.exit(main())
