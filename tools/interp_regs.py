#!/usr/bin/env python3
"""Register-home experiments for the interpreter family.

`tools/interp_cases.py` regenerates the C of fn_801BE2FC / fn_801C2794 /
fn_801C69C4 from the retail case table.  The case bodies already match their
retail sizes; what is left is the register rotation in the bit reader.  Retail
keeps

    acc=r7  acc2=r8  nbits=r9  bp=r10  p=r6      (contiguous r6..r10)

while mwcc on the naive source gives

    acc=r7  acc2=r6  nbits=r8  bp=r9   p=r10

so every `SKIP`/`PEEK` uses different registers and the word diff stays at
~4.3k even though the instruction stream is the same shape.

This tool turns the "register wall" hypotheses into measured experiments: it
emits the base source, applies one transform per variant, compiles it with the
real mwcc, diffs it word by word against retail, and records the outcome in
`interp_variant`.  Nothing is guessed: a variant that does not move the diff
count is reported as such.

    python3 tools/interp_regs.py --unit main:fn_801BE2FC                 # run all
    python3 tools/interp_regs.py --unit main:fn_801BE2FC --variant g_pfirst
    python3 tools/interp_regs.py --unit main:fn_801BE2FC --list
    python3 tools/interp_regs.py --unit main:fn_801BE2FC --best 3        # write best sources
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402
import interp_cases as IC  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "interp"
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0"]

# The declaration/init block the emitter writes, exactly as `interp_cases.py`
# produces it.  Every variant rewrites this block (and only this block) unless
# it also has to change how PEEK/SKIP address the reader.
DECL = """    f64 *out;
    s32 i;
    u32 acc, acc2;
    s32 nb;
    u32 *bp;
    u8 *p;
    u32 w, w2, sym, op;
    s32 e, x;

    out = (f64 *)obj->out;
    for (i = 0; i < 32; i++) {
        out[i] = 0.0;
    }
    acc = ctx->acc;
    acc2 = ctx->acc2;
    nb = ctx->nbits;
    bp = ctx->ptr;
"""

PEEK = """#define PEEK() do { \\
    w = acc; \\
    if (nb) { \\
        w |= acc2 >> (32 - nb); \\
    } \\
} while (0)
"""

SKIP = """#define SKIP(n) do { \\
    nb += (n); \\
    if (nb >= 32) { \\
        nb -= 32; \\
        acc = acc2 << nb; \\
        acc2 = *bp++; \\
    } else { \\
        acc <<= (n); \\
    } \\
} while (0)
"""

PEEKR = """#define PEEK() do { \\
    w = R->acc; \\
    if (R->nb) { \\
        w |= R->acc2 >> (32 - R->nb); \\
    } \\
} while (0)
"""

SKIPR = """#define SKIP(n) do { \\
    R->nb += (n); \\
    if (R->nb >= 32) { \\
        R->nb -= 32; \\
        R->acc = R->acc2 << R->nb; \\
        R->acc2 = *R->bp++; \\
    } else { \\
        R->acc <<= (n); \\
    } \\
} while (0)
"""

RD_STRUCT = """struct Rd {
    u32 acc;
    u32 acc2;
    s32 nb;
    u32 *bp;
};
"""


def with_reader_struct(src, volatile=False, name="R", declare_after=False):
    """(a)/(b): hold the bit reader in a struct, optionally volatile members."""
    v = "volatile " if volatile else ""
    st = RD_STRUCT.replace("    u32 acc;", "    %su32 acc;" % v)
    st = st.replace("    u32 acc2;", "    %su32 acc2;" % v)
    st = st.replace("    s32 nb;", "    %ss32 nb;" % v)
    st = st.replace("    u32 *bp;", "    %su32 *bp;" % v)
    decl = """    f64 *out;
    s32 i;
    struct Rd rr;
    struct Rd *%s;
    u8 *p;
    u32 w, w2, sym, op;
    s32 e, x;

    out = (f64 *)obj->out;
    for (i = 0; i < 32; i++) {
        out[i] = 0.0;
    }
    %s = &rr;
    %s->acc = ctx->acc;
    %s->acc2 = ctx->acc2;
    %s->nb = ctx->nbits;
    %s->bp = ctx->ptr;
""" % (name, name, name, name, name, name)
    src = src.replace(DECL, decl)
    src = src.replace(PEEK, PEEKR.replace("R->", name + "->"))
    src = src.replace(SKIP, SKIPR.replace("R->", name + "->"))
    # the epilogue writes the reader back
    src = src.replace("""    ctx->acc = acc;
    ctx->acc2 = acc2;
    ctx->nbits = nb;
    ctx->ptr = bp;""",
                      """    ctx->acc = %s->acc;
    ctx->acc2 = %s->acc2;
    ctx->nbits = %s->nb;
    ctx->ptr = %s->bp;""" % (name, name, name, name))
    return src.replace('#include "types.h"', '#include "types.h"\n\n' + st, 1)


def decl_variant(src, order, extra=""):
    """(g)/(c): permute the reader declarations and the pointer's position."""
    names = {"acc": "u32 acc", "acc2": "u32 acc2", "nb": "s32 nb",
             "bp": "u32 *bp", "p": "u8 *p"}
    lines = ["    f64 *out;", "    s32 i;"]
    lines += ["    %s;" % names[n] for n in order]
    if extra:
        lines.append("    " + extra)
    lines += ["    u32 w, w2, sym, op;", "    s32 e, x;", ""]
    body = """    out = (f64 *)obj->out;
    for (i = 0; i < 32; i++) {
        out[i] = 0.0;
    }
"""
    for n in order:
        if n == "acc":
            body += "    acc = ctx->acc;\n"
        elif n == "acc2":
            body += "    acc2 = ctx->acc2;\n"
        elif n == "nb":
            body += "    nb = ctx->nbits;\n"
        elif n == "bp":
            body += "    bp = ctx->ptr;\n"
    return src.replace(DECL, "\n".join(lines) + "\n" + body)


ALT_DECLS = {
    "acc": "    u32 acc;",
    "acc2": "    u32 acc2;",
    "nb": "    s32 nb;",
    "bp": "    u32 *bp;",
    "p": "    u8 *p;",
}


def alt_decl(src, order):
    """(g) for the units whose prologue is their own: same lever, other block."""
    import re as _re
    block = "    u32 acc, acc2;\n    s32 nb;\n    u32 *bp;\n    u8 *p;\n"
    if block not in src:
        block = block.replace("\n", "\r\n")
        if block not in src:
            return src
    nl = "\r\n" if "\r\n" in block else "\n"
    new = nl.join(ALT_DECLS[n] for n in order) + nl
    return src.replace(block, new)


def add_param(src, decl):
    """(e): extra formal parameters; shifts mwcc's home assignment."""
    return re.sub(r"s32 (fn_\w+)\(Ctx \*ctx, Obj \*obj\) \{",
                  lambda m: "s32 %s(%s) {" % (m.group(1), decl), src)


def opt_variant(src, flags):
    return src, FLAGS + flags


def refill_pointer(src):
    """(d): a static inline refill() the reader is passed to (address-taken)."""
    helper = """static inline void refill(u32 *acc, u32 *acc2, s32 *nb, u32 **bp, s32 n) {
    *nb += n;
    if (*nb >= 32) {
        *nb -= 32;
        *acc = *acc2 << *nb;
        *acc2 = **bp;
        *bp += 1;
    } else {
        *acc <<= n;
    }
}

"""
    src = src.replace('#include "types.h"', '#include "types.h"\n\n' + helper, 1)
    src = src.replace(SKIP, "#define SKIP(n) refill(&acc, &acc2, &nb, &bp, (n))\n")
    return src


VARIANTS = {
    # name: (label, transform)
    "base": ("emitted source as-is", lambda s, f: (s, f)),
    "g_pfirst": ("declare p before acc/acc2/nb/bp", lambda s, f: (
        decl_variant(s, ["p", "acc", "acc2", "nb", "bp"]), f)),
    "g_pfirst_r": ("p,acc,acc2,bp,nb", lambda s, f: (
        decl_variant(s, ["p", "acc", "acc2", "bp", "nb"]), f)),
    "g_accs_first": ("acc,acc2,nb,bp,p (baseline order, restated)", lambda s, f: (
        decl_variant(s, ["acc", "acc2", "nb", "bp", "p"]), f)),
    "g_p_last": ("acc,acc2,nb,bp then p", lambda s, f: (
        decl_variant(s, ["acc", "acc2", "nb", "bp", "p"]), f)),
    "g_pb_acc": ("p,bp,acc,acc2,nb", lambda s, f: (
        decl_variant(s, ["p", "bp", "acc", "acc2", "nb"]), f)),
    "g_nb_first": ("nb,acc,acc2,bp,p", lambda s, f: (
        decl_variant(s, ["nb", "acc", "acc2", "bp", "p"]), f)),
    "g_acc2_after_bp": ("acc,nb,bp,acc2,p", lambda s, f: (
        decl_variant(s, ["acc", "nb", "bp", "acc2", "p"]), f)),
    "a_struct": ("reader in a struct local", lambda s, f: (
        with_reader_struct(s), f)),
    "a_struct_ptr": ("reader in a struct, accessed through a pointer", lambda s, f: (
        with_reader_struct(s), f)),
    "b_volatile_struct": ("reader in a volatile struct", lambda s, f: (
        with_reader_struct(s, volatile=True), f)),
    "d_refill_ptr": ("SKIP through refill() with address-taken reader", lambda s, f: (
        refill_pointer(s), f)),
    "e_dummy_param": ("extra leading dummy parameter", lambda s, f: (
        add_param(s, "s32 unused, Ctx *ctx, Obj *obj"), f)),
    "e_trail_param": ("extra trailing dummy parameter", lambda s, f: (
        add_param(s, "Ctx *ctx, Obj *obj, s32 unused"), f)),
    "h_acc_last": ("acc declared after acc2/nb/bp/p", lambda s, f: (
        alt_decl(s, ["acc2", "nb", "bp", "p", "acc"]), f)),
    "h_acc_after_p": ("acc2,nb,bp,p then acc (same)", lambda s, f: (
        alt_decl(s, ["acc2", "nb", "bp", "p", "acc"]), f)),
    "h_p_first": ("p,acc,acc2,nb,bp", lambda s, f: (
        alt_decl(s, ["p", "acc", "acc2", "nb", "bp"]), f)),
    "h_bp_last": ("acc,acc2,nb,p,bp", lambda s, f: (
        alt_decl(s, ["acc", "acc2", "nb", "p", "bp"]), f)),
    "h_nb_last": ("acc,acc2,bp,p,nb", lambda s, f: (
        alt_decl(s, ["acc", "acc2", "bp", "p", "nb"]), f)),
    "h_p_last_acc_mid": ("acc2,nb,bp,acc,p", lambda s, f: (
        alt_decl(s, ["acc2", "nb", "bp", "acc", "p"]), f)),
    "g_pfirst_nosched": ("p first + -opt noschedule", lambda s, f: (
        decl_variant(s, ["p", "acc", "acc2", "nb", "bp"]), f + ["-opt", "noschedule"])),
    "g_pfirst_nocse": ("p first + -opt nocse", lambda s, f: (
        decl_variant(s, ["p", "acc", "acc2", "nb", "bp"]), f + ["-opt", "nocse"])),
    "g_pfirst_noprop": ("p first + -opt nopropagation", lambda s, f: (
        decl_variant(s, ["p", "acc", "acc2", "nb", "bp"]), f + ["-opt", "nopropagation"])),
    "g_pfirst_nolife": ("p first + -opt nolifetimes", lambda s, f: (
        decl_variant(s, ["p", "acc", "acc2", "nb", "bp"]), f + ["-opt", "nolifetimes"])),
    "f_nolifetimes": ("-opt nolifetimes", lambda s, f: (s, f + ["-opt", "nolifetimes"])),
    "f_nocse": ("-opt nocse", lambda s, f: (s, f + ["-opt", "nocse"])),
    "f_noprop": ("-opt nopropagation", lambda s, f: (s, f + ["-opt", "nopropagation"])),
    "f_noschedule": ("-opt noschedule", lambda s, f: (s, f + ["-opt", "noschedule"])),
}


def homes(obj: Path) -> dict:
    """Which register each reader variable ended up in, read off the code.

    The loop head is the block that ends in `mtctr`/`bctr`: `cmpwi rN,0`
    (nbits), `mr rA,acc`, `srw rT,acc2,rT`.  `bp` is the `lwz rB,12(r3)` of the
    prologue and `p` the second operand of the `add rP,rO,rP` in TAIL.
    """
    if not obj.is_file():
        return {}
    ins = []
    for line in M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", str(obj)]).stdout.splitlines():
        if ":\t" not in line:
            continue
        cols = [c.strip() for c in line.split("\t")]
        body = cols[-1]
        parts = body.split(None, 1)
        ins.append((parts[0], parts[1] if len(parts) > 1 else ""))
    res = {}
    # The prologue's own switch also dispatches through mtctr, so taking the
    # first one measured the *first* switch and reported the wrong homes (it
    # read the prologue's `mr`/`srw` pair, not the reader's).  The main loop's
    # dispatch is the one guarded by the `cmplwi rX,0xff` bounds test.
    for i, (mn, ops) in enumerate(ins):
        if mn != "mtctr":
            continue
        if not any(m == "cmplwi" and o.endswith(",255") for m, o in ins[max(i - 6, 0):i]):
            continue
        for j in range(i, max(i - 20, -1), -1):
            m2, o2 = ins[j]
            if m2 == "cmpwi" and o2.endswith(",0"):
                res["nb"] = o2.split(",")[0]
                for k in range(j, i):
                    m3, o3 = ins[k]
                    if m3 == "mr":
                        res["acc"] = o3.split(",")[1]
                    if m3 == "srw":
                        res["acc2"] = o3.split(",")[1]
                break
        break
    for mn, ops in ins[:80]:
        if mn == "lwz" and ops.endswith(",12(r3)"):
            res["bp"] = ops.split(",")[0]
            break
    for i, (mn, ops) in enumerate(ins):
        if mn == "add" and i and ins[i - 1][0] == "lwz" and ins[i - 1][1].startswith("r0,0(r4)"):
            res["p"] = ops.split(",")[0]
            break
    return res


def score(src_text: str, unit: str, name: str, flags: list[str], outdir: Path):
    outdir.mkdir(parents=True, exist_ok=True)
    path = outdir / ("%s.c" % name)
    path.write_text(src_text)
    obj = outdir / ("%s.o" % name)
    ok, log = M.build(path, obj, "GC/1.3", flags)
    if not ok:
        return {"variant": name, "compile": False,
                "log": (log.strip().splitlines() or ["?"])[-1][:200]}
    mod, _, stem = unit.rpartition(":")
    retail = M.unit_paths(mod or "main", stem)["retail"]
    d = D.diff(obj, retail, 6)
    d.update({"variant": name, "compile": True})
    d.update(body_score(obj, retail))
    stem = unit.rpartition(":")[2]
    d["bodies"] = IC.compare(stem, IC.base_addr(stem), obj, quiet=True)
    return d


def body_score(cand: Path, retail: Path) -> dict:
    """Per-body agreement that survives body-order/offset shifts."""
    import difflib
    try:
        cb = IC.cand_bodies(cand)
    except Exception:
        return {"body_exact": -1, "shape_pct": 0.0}
    if cb is None:
        return {"body_exact": -1, "shape_pct": 0.0}
    ctab, cspans = cb
    stem = retail.stem
    g, words = IC.table(stem, IC.base_addr(stem))
    exact = 0; same_size = 0; tot = 0; shape = 0
    for t, b in g.items():
        R = [x["mn"] + " " + re.sub(r"r\d+", "r", x["ops"]) for x in b["ins"]]
        C = [x["mn"] + " " + re.sub(r"r\d+", "r", x["ops"])
             for x in cspans.get(ctab[b["ops"][0]], [])]
        tot += len(R)
        if len(R) == len(C):
            same_size += 1
        sm = difflib.SequenceMatcher(None, R, C, autojunk=False)
        shape += sum(bl.size for bl in sm.get_matching_blocks())
        if R == C:
            exact += 1
    return {"body_exact": exact, "body_same_size": same_size,
            "shape_pct": 100.0 * shape / max(tot, 1)}


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--variant", action="append")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--store", action="store_true")
    a = ap.parse_args(argv)

    unit, _, stem = a.unit.rpartition(":")
    unit = unit or "main"
    if a.list:
        for k, (label, _) in VARIANTS.items():
            print("%-18s %s" % (k, label))
        return 0

    base = IC._emit_text(stem, IC.base_addr(stem))
    outdir = OUT / stem
    wanted = a.variant or list(VARIANTS)
    results = []
    for name in wanted:
        label, fn = VARIANTS[name]
        src, flags = fn(base, list(FLAGS))
        if src == base and flags == FLAGS:
            print("%-18s n/a (unit has its own preamble)" % name)
            continue
        d = score(src, a.unit, name, flags, outdir)
        if not d.get("compile"):
            print("%-18s COMPILE-FAIL %s" % (name, d.get("log", "")))
            results.append(d)
            continue
        print("%-18s diff=%-5d shape=%-5.1f bodies=%d/%d size=%d/%d  homes=%s" % (
            name, d["difference_count"], d["shape_pct"], d["body_exact"],
            len(d["bodies"] or []), d["candidate_bytes"], d["retail_bytes"],
            homes(outdir / ("%s.o" % name))))
        results.append(d)

    if a.store:
        con = sqlite3.connect(DB)
        con.execute("""CREATE TABLE IF NOT EXISTS interp_variant (
            ts REAL, unit TEXT, variant TEXT, label TEXT, compile INTEGER,
            difference_count INTEGER, text_pct REAL, candidate_bytes INTEGER,
            retail_bytes INTEGER, homes TEXT, shape_pct REAL, body_exact INTEGER,
            body_count INTEGER, PRIMARY KEY (unit, variant, ts))""")
        for d in results:
            con.execute("INSERT INTO interp_variant VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                        (time.time(), stem, d["variant"], VARIANTS[d["variant"]][0],
                         1 if d.get("compile") else 0, d.get("difference_count", -1),
                         d.get("text_pct") or 0, d.get("candidate_bytes", 0),
                         d.get("retail_bytes", 0),
                         str(homes(outdir / ("%s.o" % d["variant"])))
                         if d.get("compile") else "",
                         d.get("shape_pct", 0), d.get("body_exact", -1),
                         len(d.get("bodies") or [])))
        con.commit()
        print("stored %d rows in interp_variant" % len(results))
    return 0


def homes_or_empty(p):
    return homes(p) if p.is_file() else ""


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
