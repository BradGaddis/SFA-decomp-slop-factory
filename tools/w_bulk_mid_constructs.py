#!/usr/bin/env python3
"""Sweep the three expression-shape constructs across the 257-512 B band.

Two constructs closed units in this band and both are source *shape*, not register
allocation, so they are mechanically generatable:

  C1  term reassociation.  `a + (F + c)` emits `lwz r0,F; add rD,r0,a; addi rD,rD,c`
      where `a + F + c` emits the `addi` first.  Four spellings are generated for every
      `... + <literal>` tail: trailing-paren, left-paren, flat, and two-statement.

  C2  struct at the real offset.  `*(T *)(base + idx*S + OFF)` folds OFF into the address
      register (`addi rX,rX,OFF; stwx`); retail uses `add rX,rB,rX; stw rD,OFF(rX)`, which
      is a *member access*.  For every `*(T *)(EXPR + OFF)` this emits a synthesized
      `struct { u8 pad[OFF]; T f; }` typedef and rewrites the access as `((S *)EXPR)->f`.

  C3  the inverse: collapse a two-step pointer computation (`q = A + B; q2 = q + OFF;`) into
      one expression, which recovers retail's folded `addi`.

Every variant is measured with `match.score` at the unit's own best recipe (`sweep_state`),
the module's real addressing mode applied, and a variant is only accepted when it still has
retail's .text length.  Exact variants are written to `auth/` and submitted at once.

    python3 tools/w_bulk_mid_constructs.py --jobs 12
    python3 tools/w_bulk_mid_constructs.py --report
"""
from __future__ import annotations

import argparse
import itertools
import json
import os
import re
import sqlite3
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import integrate as I  # noqa: E402
from unit_sections import parse_flags  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WDB = ROOT / "scratch" / "work" / "w_bulk_mid" / "slice.db"
WORK = ROOT / "scratch" / "work" / "w_bulk_mid" / "cons"
TMP = WORK / "tmp"
AUTH = ROOT / "scratch" / "work" / "w_bulk_mid" / "auth"

SCHEMA = """
create table if not exists construct_try(
  unit text primary key, baseline real, best real, best_form text, forms int,
  exact int, compiler text, flags text, ts real);
create table if not exists construct_hit(
  unit text, form text, compiler text, flags text, src text, ts real,
  primary key(unit));
"""

TYPES = ("u8", "u16", "s16", "u32", "s32", "f32", "f64", "u64", "s64",
         "undefined1", "undefined2", "undefined4", "undefined8", "M2C_UNK",
         "M2C_UNK8", "M2C_UNK16", "M2C_UNK32", "M2C_UNK64", "char", "short",
         "int", "uint", "long", "ulong", "float", "double", "byte", "uchar",
         "ushort", "undefined")
LIT = re.compile(r"\b(?:0x[0-9A-Fa-f]+|\d+)\b")
BUILTIN = {"u8": "unsigned char", "s8": "signed char", "undefined1": "unsigned char",
           "byte": "unsigned char", "char": "char", "uchar": "unsigned char",
           "u16": "unsigned short", "s16": "short", "undefined2": "unsigned short",
           "short": "short", "ushort": "unsigned short",
           "u32": "unsigned int", "s32": "int", "undefined4": "unsigned int",
           "M2C_UNK": "unsigned int", "M2C_UNK32": "unsigned int", "int": "int",
           "uint": "unsigned int", "long": "long", "ulong": "unsigned long",
           "float": "float", "f32": "float",
           "u64": "unsigned long long", "s64": "long long",
           "undefined8": "unsigned long long", "M2C_UNK64": "unsigned long long",
           "double": "double", "f64": "double"}
ALIGN = {"u8": 1, "s8": 1, "undefined1": 1, "byte": 1, "char": 1, "uchar": 1,
         "u16": 2, "s16": 2, "undefined2": 2, "short": 2, "ushort": 2,
         "u32": 4, "s32": 4, "undefined4": 4, "M2C_UNK": 4, "M2C_UNK32": 4,
         "int": 4, "uint": 4, "long": 4, "ulong": 4, "float": 4, "f32": 4,
         "u64": 8, "s64": 8, "undefined8": 8, "M2C_UNK64": 8, "double": 8, "f64": 8}


# ---------------------------------------------------------------- source scanning

def match_paren(s: str, i: int) -> int:
    """Index just past the `)` that closes the `(` at s[i]."""
    depth = 0
    while i < len(s):
        if s[i] == "(":
            depth += 1
        elif s[i] == ")":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return -1


def deref_accesses(text: str):
    """Yield (start, end, T, expr) for every `*(T *)(EXPR)` in the body."""
    out = []
    alt = "|".join(sorted(TYPES, key=len, reverse=True))
    for m in re.finditer(r"\*\(\s*(" + alt + r")\s*\*\)\s*\(", text):
        open_paren = m.end() - 1
        close = match_paren(text, open_paren)
        if close < 0:
            continue
        inner = text[open_paren + 1:close - 1]
        out.append((m.start(), close, m.group(1), inner))
    return out


def split_last_add(inner: str):
    """Split `EXPR + OFF` / `OFF + EXPR` at the last top-level `+` with a literal side.

    Returns (base_expr, off_literal, op) or None.
    """
    depth = 0
    last = -1
    for i, ch in enumerate(inner):
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif ch == "+" and depth == 0:
            last = i
    if last < 0:
        return None
    left, right = inner[:last].strip(), inner[last + 1:].strip()
    if re.fullmatch(r"0x[0-9A-Fa-f]+|\d+", right):
        return left, right, "+"
    if re.fullmatch(r"0x[0-9A-Fa-f]+|\d+", left):
        return right, left, "+"
    return None


M2CF = re.compile(r"M2C_FIELD\s*\(\s*([^,]+?)\s*,\s*([A-Za-z_]\w*)\s*\*\s*,\s*"
                  r"(0x[0-9A-Fa-f]+|\d+)\s*\)")


def c2m_variants(text: str):
    """M2C_FIELD(base, T*, OFF) is the same flattened access; re-spell it as a member."""
    outs = []
    for m in M2CF.finditer(text):
        base, typ, off = m.group(1), m.group(2), int(m.group(3), 0)
        if off == 0 or typ not in TYPES:
            continue
        align = ALIGN.get(typ, 1)
        if off % align:
            continue
        name = f"_S_{typ}_{off:X}"
        typedef = f"typedef struct {{ unsigned char _p[{off}]; {BUILTIN.get(typ, typ)} f; }} {name};\n"
        new = text[:m.start()] + f"(({name} *) ({base}))->f" + text[m.end():]
        outs.append(("C2M", name, typedef, new))
    return outs


def top_terms(expr: str):
    terms, depth, cur = [], 0, ""
    for ch in expr:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "+" and depth == 0:
            terms.append(cur.strip())
            cur = ""
        else:
            cur += ch
    terms.append(cur.strip())
    return terms


def c2idx_variants(text: str):
    """`*(T *)(B + I*S + OFF)` -> `((S *)B)->a[I]` - the index INSIDE the subscript.

    This is the spelling that actually closed fn_8016A9B0: a member array indexed by the
    caller's index.  The flat member form `((S *)(B + I*S))->f` is NOT equivalent - MWCC
    lowers the address arithmetic differently - which is why the generic rewrite alone
    scored 87 % on the unit a hand-authored member-array body takes to 100 %.
    """
    outs = []
    for start, end, typ, inner in deref_accesses(text):
        terms = top_terms(inner)
        if len(terms) != 3:
            continue
        b, mid, off = terms
        m = re.fullmatch(r"(.+?)\s*\*\s*(0x[0-9A-Fa-f]+|\d+)", mid)
        if not m:
            continue
        idx, _stride = m.group(1).strip(), m.group(2)
        try:
            offn = int(off, 0)
        except ValueError:
            continue
        if offn == 0 or offn % ALIGN.get(typ, 1):
            continue
        name = f"_A_{typ}_{offn:X}"
        typedef = f"typedef struct {{ unsigned char _p[{offn}]; {BUILTIN.get(typ, typ)} a[1]; }} {name};\n"
        new = text[:start] + f"(({name} *) ({b}))->a[{idx}]" + text[end:]
        outs.append(("C2idx", name, typedef, new))
    return outs


def c2_variants(text: str):
    """Struct-at-real-offset rewrite for every deref whose address has a literal offset."""
    outs = []
    acc = deref_accesses(text)
    for start, end, typ, inner in acc:
        sp = split_last_add(inner)
        if not sp:
            continue
        base, off, _ = sp
        try:
            offn = int(off, 0)
        except ValueError:
            continue
        align = ALIGN.get(typ, 1)
        if offn % align:
            continue
        name = f"_S_{typ}_{offn:X}"
        typedef = f"typedef struct {{ u8 _p[{offn}]; {typ} f; }} {name};\n"
        repl = f"(({name} *) ({base}))->f"
        new = text[:start] + repl + text[end:]
        outs.append(("C2", name, typedef, new))
    return outs


C1_TAIL = re.compile(r"(=)\s*(.+?)\s*\+\s*(\d+|0x[0-9A-Fa-f]+)\s*;")
NUM = re.compile(r"^(?:0x[0-9A-Fa-f]+|\d+)$")


def c1_variants(text: str):
    """Trailing-constant add chains: every associativity, both term orders."""
    outs = []
    for m in C1_TAIL.finditer(text):
        whole, rhs, c = m.group(0), m.group(2), m.group(3)
        head = whole.split("=", 1)[0] + "= "
        if " + " in rhs:
            p0, p1 = rhs.rsplit(" + ", 1)
            forms = {
                "C1flat":  f"{p0} + {p1} + {c}",
                "C1tail":  f"{p0} + ({p1} + {c})",
                "C1swap":  f"{p1} + ({p0} + {c})",
                "C1comm":  f"({p1} + {p0}) + {c}",
            }
        else:
            forms = {"C1flat": f"{rhs} + {c}"}
        for tag, expr in forms.items():
            new = text.replace(whole, f"{head}{expr};", 1)
            if new != text:
                outs.append((tag, None, None, new))
    # line-level: any expression with >= 3 top-level terms, one of the tail two numeric
    for line in text.splitlines(keepends=True):
        if line.count("+") < 2 or ";" not in line:
            continue
        body = line.rstrip("\n")
        eq = body.find("=")
        if eq < 0:
            continue
        head, expr = body[:eq + 1], body[eq + 1:].rstrip().rstrip(";")
        terms, depth, cur = [], 0, ""
        for ch in expr:
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
            if ch == "+" and depth == 0:
                terms.append(cur.strip())
                cur = ""
            else:
                cur += ch
        terms.append(cur.strip())
        if len(terms) < 3 or not any(NUM.match(t) for t in terms[-2:]):
            continue
        a, b, c = terms[-3], terms[-2], terms[-1]
        pre = " + ".join(terms[:-3] + [""]).rstrip()
        prefix = (pre + " + ") if pre else ""
        for tag, e in (("C1flat", f"{prefix}{a} + {b} + {c}"),
                       ("C1tail", f"{prefix}{a} + ({b} + {c})"),
                       ("C1swap", f"{prefix}{b} + ({a} + {c})"),
                       ("C1comm", f"{prefix}({b} + {a}) + {c}")):
            new = text.replace(body, f"{head} {e};", 1)
            if new != text:
                outs.append((tag, None, None, new))
    return outs


C3_PAIR = re.compile(
    r"(\w+)\s*=\s*\((\w+) \*\)\s*\(([^;]+)\);\s*\n(\s*)\1\s*=\s*\((\w+) \*\)\s*\(\([^;]*\)\1\s*\+\s*([^;)]+)\);")


def c3_variants(text: str):
    """Collapse `q = A; q = q + OFF;` into one expression."""
    outs = []
    for m in C3_PAIR.finditer(text):
        q, t1, base, indent, t2, off = m.groups()
        new_stmt = f"{q} = ({t2} *) (({t1} *) ({base}) + {off});"
        new = text.replace(m.group(0), new_stmt, 1)
        if new != text:
            outs.append(("C3", None, None, new))
    return outs


def c2_all(text: str):
    """Rewrite EVERY eligible folded access at once - the natural source form.

    One site at a time is the wrong unit: register allocation depends on all of them, so a
    body that is flattened throughout only becomes retail's shape when all sites are
    members.  This is the form that closed fn_8016A9B0 (three arrays, one edit).
    """
    out = []
    for tag, gen in (("C2all", c2_variants), ("C2Mall", c2m_variants)):
        typedefs, new = [], text
        for _tag, name, typedef, _ in list(gen(text)):
            # re-run against the current text so offsets stay valid
            pass
        # rebuild by replacing from the end so indices stay valid
        sites = []
        for _tag, name, typedef, _ in gen(new):
            sites.append((name, typedef))
        # simplest correct approach: repeatedly apply the first remaining site
        changed = True
        guard = 0
        while changed and guard < 400:
            guard += 1
            changed = False
            for vtag, name, typedef, nv in gen(new):
                if nv != new:
                    new = nv
                    typedefs.append(typedef)
                    changed = True
                    break
        if new != text:
            decl = "".join(dict.fromkeys(typedefs))
            new = inject(new, decl)
            out.append((tag, None, None, new))
    return out


def inject(text: str, decl: str) -> str:
    """Insert a typedef after the body's own #include/typedef preamble."""
    lines = text.splitlines(keepends=True)
    at = 0
    for i, ln in enumerate(lines[:80]):
        if re.match(r"\s*(#include|typedef|#define|#ifndef|#endif)", ln):
            at = i + 1
    return "".join(lines[:at]) + decl + "".join(lines[at:])


def all_variants(text: str):
    seen = {text}
    out = []
    for gen in (c1_variants, c3_variants):
        for v in gen(text):
            if v[3] not in seen:
                seen.add(v[3])
                out.append(v)
    # C2 / C2M need their typedefs injected
    for tag, name, typedef, new in (c2_variants(text) + c2m_variants(text) +
                                    c2idx_variants(text) + c2_all(text)):
        if name and typedef:
            new = inject(new, typedef)
        if new not in seen:
            seen.add(new)
            out.append((tag, name, typedef, new))
    return out[:80]


# ---------------------------------------------------------------- measurement

def recipe(unit: str):
    c = sqlite3.connect(DB, timeout=60)
    r = c.execute("select best_compiler, best_flags from sweep_state where unit=?",
                  (unit,)).fetchone()
    c.close()
    return (r[0], parse_flags(r[1])) if r else ("GC/1.3", ["-O4,p"])


def body(unit: str):
    c = sqlite3.connect(DB, timeout=60)
    r = c.execute("select src, suffix, pct from w_cand_src where unit=? "
                  "order by pct desc, ts desc limit 1", (unit,)).fetchone()
    c.close()
    return r


def measure(unit: str, module: str, text: str, suffix: str, comp: str, flags, tag: str):
    d = TMP / f"{abs(hash((unit, tag))) % 10**12}"
    d.mkdir(parents=True, exist_ok=True)
    p = d / f"u{suffix}"
    p.write_text(text)
    obj = d / "u.o"
    if obj.exists():
        obj.unlink()
    ok, _log = M.build(p, obj, comp, M.with_module_flags(module, flags))
    if not ok:
        return None
    r = M.score(module, unit.split(":")[-1], obj)
    return r["pct"], r["ok"], len(M.section_bytes(obj).get(".text", b"")), p


def work(row):
    module, unit = row
    uid = f"{module}:{unit}"
    b = body(uid)
    if not b:
        return uid, module, None
    src, suffix, _pct = b
    comp, flags = recipe(uid)
    retail_n = len(M.section_bytes(M.unit_paths(module, unit)["retail"]).get(".text", b""))
    base = measure(uid, module, src, suffix, comp, flags, "base")
    if base is None:
        return uid, module, None
    if base[1]:
        return uid, module, ("done", "base", src, comp, flags, 0, base[0])
    best = (base[0], "base", src, comp, flags)
    forms = 0
    for tag, _n, _td, new in all_variants(src):
        forms += 1
        res = measure(uid, module, new, suffix, comp, flags, tag)
        if res is None:
            continue
        pct, ok, nb, _path = res
        if nb != retail_n:
            continue
        if ok:
            return uid, module, ("exact", tag, new, comp, flags, forms, base[0])
        if pct > best[0] + 1e-9:
            best = (pct, tag, new, comp, flags)
    return uid, module, ("best", best[1], best[2], best[3], best[4], forms, base[0], best[0])


def census() -> int:
    """How many units carry each expression-shape signature, from their bodies alone."""
    import collections
    s = sqlite3.connect(WDB)
    rows = s.execute("select module, unit from slice").fetchall()
    tot = collections.Counter()
    per = collections.Counter()
    none = 0
    for module, unit in rows:
        b = body(f"{module}:{unit}")
        if not b:
            none += 1
            continue
        v = all_variants(b[0])
        classes = {t[0] for t in v}
        if not classes:
            none += 1
            continue
        for c in classes:
            per[c] += 1
        tot["units"] += 1
    print("units with a body:", tot["units"], " no variant:", none)
    for k, n in per.most_common():
        print(f"  {k:7s} {n}")
    return 0


def submit(unit, module, text, suffix, comp, flags):
    AUTH.mkdir(parents=True, exist_ok=True)
    p = AUTH / f"{unit.split(':')[-1]}{suffix}"
    p.write_text(text)
    man = WORK / f"m_{unit.split(':')[-1]}.json"
    man.write_text(json.dumps([{"unit": unit, "src": str(p),
                                "compiler": comp, "flags": flags}], indent=1))
    I.submit(man, "w_bulk_mid")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--unit")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--census", action="store_true")
    a = ap.parse_args()
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    c.commit()
    if a.census:
        return census()
    if a.report:
        print("tried", c.execute("select count(*) from construct_try").fetchone()[0])
        print("exact", c.execute("select count(*) from construct_hit").fetchone()[0])
        for r in c.execute("select best_form, count(*) from construct_try "
                           "where exact=0 group by 1 order by 2 desc limit 10"):
            print("  best-form", r)
        for r in c.execute("select unit, form, compiler, flags from construct_hit"):
            print("  HIT", r)
        return 0
    s = sqlite3.connect(WDB)
    rows = s.execute("select module, unit from slice order by bytes").fetchall()
    if a.unit:
        rows = [r for r in rows if r[0] + ":" + r[1] == a.unit]
    if a.limit:
        rows = rows[:a.limit]
    print(f"{len(rows)} units", flush=True)
    TMP.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(TMP / "wibo"))
    hits = improved = 0
    t0 = time.time()
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = {ex.submit(work, r): r for r in rows}
        for f in as_completed(futs):
            uid, module, res = f.result()
            if res is None:
                continue
            kind = res[0]
            if kind == "done":
                c.execute("insert or replace into construct_try values(?,?,?,?,?,?,?,?,?)",
                          (uid, res[6], res[6], "already-exact", 0, 1, res[3],
                           " ".join(res[4]), time.time()))
                c.commit()
                continue
            if kind == "exact":
                _, tag, text, comp, flags, forms, base_pct = res
                hits += 1
                print(f"EXACT {uid} via {tag} [{comp}] {' '.join(flags)} (was {base_pct:.2f})",
                      flush=True)
                submit(uid, module, text, ".cp" if 'extern "C"' in text else ".c",
                       comp, flags)
                c.execute("insert or replace into construct_hit values(?,?,?,?,?,?)",
                          (uid, tag, comp, " ".join(flags), "submitted", time.time()))
                c.execute("insert or replace into construct_try values(?,?,?,?,?,?,?,?,?)",
                          (uid, base_pct, 100.0, tag, forms, 1, comp, " ".join(flags),
                           time.time()))
            else:
                _, form, text, comp, flags, forms, base_pct, best = res
                if best > base_pct + 1e-9:
                    improved += 1
                    print(f"  IMPROVED {uid} {base_pct:.2f}->{best:.2f} via {form}", flush=True)
                    p = WORK / f"imp_{uid.split(':')[-1]}.src"
                    p.write_text(text)
                c.execute("insert or replace into construct_try values(?,?,?,?,?,?,?,?,?)",
                          (uid, base_pct, best, form, forms, 0, comp, " ".join(flags),
                           time.time()))
            c.commit()
    print(f"done {len(rows)} units exact={hits} improved={improved} "
          f"in {time.time()-t0:.0f}s", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
