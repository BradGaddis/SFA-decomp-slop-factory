#!/usr/bin/env python3
"""The remaining interpreter wall: which spellings were measured, and what is left.

The three interpreter units (fn_801BE2FC, fn_801C2794, fn_801C69C4) are at
81/86 bodies instruction-identical and 97.7/97.7/97.9 % full-operand agreement.
The five residual bodies are the same five in all three units: op 0, op 1,
op 2-3, op 4-7, op 32-39 -- exactly the bodies that (a) look their bit count up
instead of using a literal and (b) end in the `val * 2 (+1)` tail sample.

This tool exists so that the next session does not re-measure the same
spellings.  It owns two tables:

    interp_wall          one row per (unit, experiment): the score and the
                         residual per-body operand counts.
    interp_residual_insn one row per differing instruction of every residual
                         body, retail beside candidate, branch destinations
                         folded out.  This is the *exact* remaining work.

    python3 tools/interp_wall.py --record          # run the matrix, ~30 s
    python3 tools/interp_wall.py --residuals       # rewrite interp_residual_insn
    python3 tools/interp_wall.py --list            # what was measured

Experiments are (name, list of (old, new) source edits, extra flags).  An
experiment whose edits do not apply to the unit's base source is recorded as
"n/a" rather than silently scoring the unmodified source, so a matrix row is
never a lie about what was compiled.

Two findings worth keeping:

  * Edits confined to NOTE_V are *local*: they change only the five residual
    bodies and leave the other 81 alone (they add no live range).  Edits that
    change the live range of `w`/`w2` -- every attempt to force retail's
    `slwi rX,rX,1` window -- reallocate the *whole* function and drop full
    agreement from 97.7 % to 32.2 %, no matter which body they touch.  The
    declaration-permutation matrix does not recover from that; it changes
    nothing at all on this base source.
  * Every pure spelling of the tail sample (`v*2+1`, `(v<<1)+1`, `2*v+1`,
    named temps, three temps, `(u32)` casts, re-associated products) compiles
    to the identical instruction stream.  The remaining difference is one
    coalescing tie-break mwcc will not take from C.
"""
from __future__ import annotations

import argparse
import difflib
import json
import re
import sqlite3
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import interp_cases as IC  # noqa: E402
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SRC = ROOT / "scratch" / "interp" / "final"
OUT = ROOT / "build" / "scratch" / "interp_wall"
DRV = Path("/var/tmp/w_interp6/drv.py")  # session driver; not required to exist
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0"]

UNITS = [
    ("main:fn_801BE2FC", [], "fn_801BE2FC"),
    ("main:fn_801C2794", ["-opt", "nolifetimes"], "fn_801C2794"),
    ("main:fn_801C69C4", [], "fn_801C69C4"),
]

# The five residual bodies, in the order they appear in the case table.
RESIDUAL_OPS = [0, 1, 2, 4, 32]

V_TAIL = "    q_ = (s32)((((obj->mul * (obj->val * 2 + 1) * obj->tab[obj->idx]) >> 4) - 1) | 1); \\"
SITE_W2 = """            w2 = w << 1;
            sym = w2 >> 24;"""

SYM8W = """#define ESCAPE2(q) do { \\
    x = (q) & 0xFFFF; \\
    obj->bits = 20; \\
    x = x >> 2; \\
    obj->op = (s8)((u32)x >> 8); \\
    x = (s8)x; \\
    if ((x & 0x7F) == 0) { \\
        obj->bits += 8; \\
        x = (x << 1) | ((w2 >> 5) & 0xFF); \\
    } \\
    if (x < 0) { \\
        obj->sgn = 1; \\
        x = -x; \\
    } else { \\
        obj->sgn = 0; \\
    } \\
    obj->val = x; \\
} while (0)

#define SYM8W() do { \\
    e = ctx->t0[sym>>1]; \\
    obj->op = e & 0xFF; \\
    if (obj->op != 0x40) { \\
        obj->bits = ((u32)e) >> 16; \\
        obj->val = (s8)(((u32)e) >> 8); \\
        obj->sgn = (w2 >> (33 - obj->bits)) & 1; \\
    } else { \\
        ESCAPE2(w2 >> 11); \\
    } \\
} while (0)

s32 fn_801BE2FC(Ctx *ctx, Obj *obj) {"""


def _tail(expr: str):
    return [(V_TAIL, "    q_ = (s32)((((%s) >> 4) - 1) | 1); \\" % expr)]


EXPERIMENTS = [
    # --- the shipped base: 81/86 identical, the number every row is measured
    # against -------------------------------------------------------------
    ("base", [], ""),

    # --- lever: the tail sample expression ------------------------------
    ("tail_shl", _tail("obj->mul * ((obj->val << 1) + 1) * obj->tab[obj->idx]"), ""),
    ("tail_2v", _tail("obj->mul * (2 * obj->val + 1) * obj->tab[obj->idx]"), ""),
    ("tail_cast", _tail("obj->mul * ((u32)obj->val * 2 + 1) * obj->tab[obj->idx]"), ""),
    ("tail_assoc", _tail("((obj->mul * (obj->val * 2 + 1)) * obj->tab[obj->idx])"), ""),
    ("tail_valshlu", _tail("obj->mul * (s32)(((u32)obj->val << 1) + 1u) * obj->tab[obj->idx]"), ""),
    ("tail_named2", [(V_TAIL,
                      "    s32 d_; \\\n"
                      "    d_ = obj->val * 2 + 1; \\\n"
                      "    q_ = (s32)((((obj->mul * d_ * obj->tab[obj->idx]) >> 4) - 1) | 1); \\")], ""),
    ("tail_named3", [(V_TAIL,
                      "    s32 d_, m_; \\\n"
                      "    d_ = obj->val * 2 + 1; \\\n"
                      "    m_ = obj->mul * d_; \\\n"
                      "    q_ = (s32)((((m_ * obj->tab[obj->idx]) >> 4) - 1) | 1); \\")], ""),

    # --- lever: the 9-bit window, at the case 32-39 site only ------------
    ("win_mul", [(SITE_W2, "            w2 = w * 2;\n            sym = w2 >> 24;")], ""),
    ("win_copy", [(SITE_W2, "            w2 = w;\n            w2 <<= 1;\n            sym = w2 >> 24;")], ""),
    ("win_u32", [(SITE_W2, "            w2 = (u32)(w << 1);\n            sym = w2 >> 24;")], ""),
    ("win_inplace", [(SITE_W2, "            w = w << 1;\n            sym = w >> 24;")], ""),
    ("win_sym8w", [("s32 fn_801BE2FC(Ctx *ctx, Obj *obj) {", SYM8W),
                   ("""            w2 = w << 1;
            sym = w2 >> 24;
            SYM8();
            TAIL();""",
                    """            w2 = w << 1;
            sym = w2 >> 24;
            SYM8W();
            TAIL();""")], ""),

    # --- the pre-loop decode block: the only *non-body* excess ----------
    # fn_801BE2FC reloads obj->first out of memory to store obj->idx (mwcc
    # keeps it when the value goes through the already-declared `e`).  This
    # is the one change measured here that is a strict improvement: -2 words
    # of diff, -1 word of size, and the 81 identical bodies stay identical.
    ("first_via_e", [("""    obj->first = (s8)*p;
    obj->idx = obj->first;""",
                      """    e = (s8)*p;
    obj->first = e;
    obj->idx = e;""")], ""),

    # --- lever: whole-unit flags ----------------------------------------
    ("flag_nocse", [], "-opt nocse"),
    ("flag_nolifetimes", [], "-opt nolifetimes"),
    ("flag_nodeadcode", [], "-opt nodeadcode"),
    ("flag_nopeephole", [], "-opt nopeephole"),
    ("flag_nopropagation", [], "-opt nopropagation"),
    ("flag_nostrength", [], "-opt nostrength"),
    ("flag_noloop", [], "-opt noloop"),
]


def compile_unit(unit: str, source: Path, flags: list[str], tag: str) -> dict:
    out = OUT / tag
    out.mkdir(parents=True, exist_ok=True)
    obj = out / (unit.rpartition(":")[2] + ".o")
    ok, log = M.build(source, obj, "GC/1.3", FLAGS + flags)
    if not ok:
        return {"compile": False, "log": (log.strip().splitlines() or ["?"])[-1][:200]}
    retail = M.unit_paths(unit.rpartition(":")[0] or "main",
                          unit.rpartition(":")[2])["retail"]
    import interp_regs as IR
    # .text words, not object bytes: the object also carries .data/.sdata and
    # relocations, so st_size/4 is not the function length and reads ~1.4x high.
    res = {"compile": True, "obj": obj, "retail": retail,
           "cand_words": len(IC.listing_obj(obj)),
           "retail_words": len(IC.listing_obj(retail))}
    res.update(IR.body_score(obj, retail))
    res["per_body"] = IR.IC.compare(unit.rpartition(":")[2],
                                    IC.base_addr(unit.rpartition(":")[2]),
                                    obj, quiet=True)
    import interp_probe as P
    res.update(P.analyse(obj, retail))
    return res


def run_one(unit: str, base_flags: list[str], exp: tuple) -> dict:
    name, edits, extra = exp
    stem = unit.rpartition(":")[2]
    src = SRC / (stem + ".c")
    text = src.read_text()
    for old, new in edits:
        if old not in text:
            return {"experiment": name, "unit": stem, "applied": False,
                    "reason": "edit does not apply"}
        text = text.replace(old, new, 1)
    tag = "%s__%s" % (stem, re.sub(r"\W+", "_", name))
    work = OUT / tag
    work.mkdir(parents=True, exist_ok=True)
    cand = work / "x.c"
    cand.write_text(text)
    flags = base_flags + (extra.split() if extra else [])
    t0 = time.time()
    res = compile_unit(unit, cand, flags, tag)
    res.update({"experiment": name, "unit": stem, "applied": True,
                "flags": " ".join(flags), "seconds": time.time() - t0})
    return res


def record(only: str | None, jobs: int) -> int:
    con = sqlite3.connect(DB)
    con.execute("""CREATE TABLE IF NOT EXISTS interp_wall (
        ts REAL, unit TEXT, experiment TEXT, flags TEXT, applied INTEGER,
        body_exact INTEGER, body_same_size INTEGER, body_count INTEGER,
        full_match REAL, shape_nobranch REAL, cand_words INTEGER,
        retail_words INTEGER, residual TEXT, note TEXT,
        PRIMARY KEY (unit, experiment, ts))""")
    exps = [e for e in EXPERIMENTS if not only or e[0] == only]
    jobs_list = [(u, f, e) for u, f, _ in UNITS for e in exps]
    with ThreadPoolExecutor(jobs) as pool:
        results = list(pool.map(lambda a: run_one(*a), jobs_list))
    now = time.time()
    for r in results:
        note = "" if r.get("compile", True) else ("COMPILE-FAIL " + r.get("log", ""))
        if not r.get("applied", True):
            note = r.get("reason", "not applied")
        con.execute("INSERT INTO interp_wall VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)", (
            now, r["unit"], r["experiment"], r.get("flags", ""),
            int(r.get("applied", False)), r.get("body_exact", -1),
            r.get("body_same_size", -1), len(r.get("per_body") or []) or -1,
            r.get("full_match", -1.0), r.get("shape_nobranch", -1.0),
            r.get("cand_words", -1), r.get("retail_words", -1),
            json.dumps({o: pb for o, pb in (r.get("per_body") or {}).items()
                        if pb[0] != pb[1]}), note))
    con.commit()
    print("%-16s %-12s %-6s %-7s %-6s %s" % (
        "experiment", "unit", "full", "ident", "size", "residual op:got/total"))
    for r in sorted(results, key=lambda r: (-r.get("full_match", 0), r["unit"],
                                            r["experiment"])):
        if not r.get("applied", True):
            print("%-16s %-12s %s" % (r["experiment"], r["unit"],
                                      r.get("reason", "not applied")))
            continue
        if not r.get("compile", True):
            print("%-16s %-12s COMPILE-FAIL %s" % (r["experiment"], r["unit"],
                                                   r.get("log", "")))
            continue
        pb = r.get("per_body") or {}
        exact = sum(1 for g, n in pb.values() if g == n)
        residual = " ".join("%d:%d/%d" % (o, pb[o][0], pb[o][1])
                            for o in RESIDUAL_OPS if o in pb)
        print("%-16s %-12s %6.2f %3d/%-3d %2d/%-2d %s" % (
            r["experiment"], r["unit"], r["full_match"], exact, len(pb),
            r["body_same_size"], len(pb), residual))
    return 0


def residuals() -> int:
    """Store the exact remaining instruction of every residual body."""
    import interp_probe as P
    con = sqlite3.connect(DB)
    con.execute("""CREATE TABLE IF NOT EXISTS interp_residual_insn (
        unit TEXT, op INTEGER, seq INTEGER, retail TEXT, cand TEXT, kind TEXT,
        PRIMARY KEY (unit, op, seq))""")
    con.execute("DELETE FROM interp_residual_insn")
    branch = P.BRANCH
    for unit, flags, stem in UNITS:
        src = SRC / (stem + ".c")
        out = OUT / ("%s__base" % stem)
        res = compile_unit(unit, src, flags, "%s__base" % stem)
        if not res.get("compile"):
            print("%s: %s" % (stem, res.get("log")))
            continue
        g, _ = IC.table(stem, IC.base_addr(stem))
        cb = IC.cand_bodies(res["obj"])
        if cb is None:
            print("%s: candidate has no switch table" % stem)
            continue
        ctab, cspans = cb
        for _t, b in g.items():
            op = b["ops"][0]
            if op not in RESIDUAL_OPS:
                continue
            R = [x["mn"] + " " + x["ops"] for x in b["ins"]]
            C = [x["mn"] + " " + x["ops"]
                 for x in cspans.get(ctab[op], [])]

            def fold(s):
                mn, _, rest = s.partition(" ")
                return mn + " *" if mn in branch else s

            sm = difflib.SequenceMatcher(None, [fold(x) for x in R],
                                         [fold(x) for x in C], autojunk=False)
            seq = 0
            for tag, i1, i2, j1, j2 in sm.get_opcodes():
                if tag == "equal":
                    continue
                for k in range(max(i2 - i1, j2 - j1)):
                    con.execute("INSERT OR REPLACE INTO interp_residual_insn"
                                " VALUES (?,?,?,?,?,?)", (
                                    stem, op, seq,
                                    R[i1 + k] if i1 + k < i2 else "",
                                    C[j1 + k] if j1 + k < j2 else "",
                                    "same-mnemonic" if (i1 + k < i2 and j1 + k < j2
                                                        and R[i1 + k].split()[0]
                                                        == C[j1 + k].split()[0])
                                    else "shape"))
                    seq += 1
            print("%-12s op %-3d %d differing instructions" % (stem, op, seq))
    con.commit()
    return 0


def list_experiments() -> int:
    con = sqlite3.connect(DB)
    rows = con.execute("SELECT experiment, COUNT(*), MAX(full_match)"
                       " FROM interp_wall GROUP BY experiment"
                       " ORDER BY MAX(full_match) DESC").fetchall()
    for name, n, best in rows:
        print("%-20s %d units  best full %.2f" % (name, n, best))
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--record", action="store_true")
    ap.add_argument("--residuals", action="store_true")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--experiment", default=None)
    ap.add_argument("--jobs", type=int, default=6)
    a = ap.parse_args(argv)
    if a.record:
        return record(a.experiment, a.jobs)
    if a.residuals:
        return residuals()
    if a.list:
        return list_experiments()
    ap.print_help()
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
