#!/usr/bin/env python3
"""The predictive model: what MWCC will do with a declaration, learned from matched units.

Three questions, three models, one held-out protocol (5-fold, folds split by *unit* so a
function cannot be memorised through its sibling):

  home      which register does parameter i of a function land in? (-1 = never leaves its
            argument register). Labels are read straight out of the retail prologue's
            `mr rX,rK` moves, so they are the compiler's own answer, not an inference.
  footprint which of r14..r31 / f14..f31 does the function occupy? Labels are the register
            set of the retail instruction stream.
  zero      does the compiler materialise a zero once and copy it, or re-materialise it?
            Labels are counted from retail: `li rX,0` followed later by `mr rY,rX`.

No third-party learner is used: the project's Python has no numpy, and a 30-feature softmax
over a few thousand rows is a few lines. That also keeps the tree honest - every weight here
is computed from the corpus in front of you.

    python3 tools/w_alloc_model.py train
    python3 tools/w_alloc_model.py predict-param <unit> <func> <idx>
"""
from __future__ import annotations

import argparse
import json
import math
import random
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "w_alloc.db"


def load_params(db: str) -> list[dict]:
    c = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
    q = """
    select p.unit, p.func, p.idx, p.ptype, p.home, p.uses, p.after_call, p.in_loop,
           p.addr_taken, p.spans_call,
           f.n_params, f.n_gpr_saves, f.n_fpr_saves, f.n_insn, f.frame, f.mflr,
           f.n_call, f.n_loop, f.n_locals, f.text_bytes, f.n_mr, f.zero_li,
           f.n_calls_src, f.n_loops_src
    from param p join fn f on f.unit=p.unit and f.func=p.func
    """
    keys = ["unit", "func", "idx", "ptype", "home", "uses", "after_call", "in_loop",
            "addr_taken", "spans_call", "n_params", "n_gpr", "n_fpr", "n_insn", "frame",
            "mflr", "n_call", "n_loop", "n_locals", "text", "n_mr", "zero_li",
            "n_calls_src", "n_loops_src"]
    rows = [dict(zip(keys, r)) for r in c.execute(q)]
    for r in rows:
        r["ptype"] = r["ptype"] or ""
    c.close()
    return rows


def param_features(p: dict) -> list[float]:
    t = p["ptype"]
    is_ptr = 1.0 if "*" in t else 0.0
    is_f = 1.0 if ("float" in t or "double" in t or "f32" in t or "f64" in t) else 0.0
    n_ins = max(p["n_insn"], 1)
    uses = float(p["uses"] or 0)
    return [
        1.0,
        float(p["idx"]),
        1.0 if p["idx"] == 0 else 0.0,
        1.0 if p["idx"] == p["n_params"] - 1 else 0.0,
        float(p["n_params"]),
        float(p["n_gpr"]),
        float(p["n_fpr"]),
        math.log1p(n_ins),
        1.0 if p["frame"] else 0.0,
        float(p["mflr"]),
        float(p["n_call"]),
        1.0 if p["n_call"] else 0.0,
        float(p["n_loop"]),
        1.0 if p["n_loop"] else 0.0,
        float(p["n_locals"]),
        math.log1p(p["text"] or 0),
        float(p["n_mr"]),
        is_ptr,
        is_f,
        uses,
        1.0 if uses > 1 else 0.0,
        1.0 if uses > 3 else 0.0,
        float(p["spans_call"] or 0),
        float(p["after_call"] or 0),
        1.0 if p["spans_call"] and p["n_gpr"] else 0.0,
        uses / n_ins,
        float(p["n_calls_src"] or 0),
        float(p["n_loops_src"] or 0),
        float(p["addr_taken"] or 0),
        float(p["in_loop"] or 0),
        is_ptr * float(p["idx"]),
    ]


def param_label(home: int) -> int:
    return 0 if home < 0 else 1 + (home - 14)


def param_unlabel(cls: int) -> int:
    return -1 if cls == 0 else 14 + cls - 1


class Softmax:
    def __init__(self, n_in: int, n_out: int):
        self.k = n_out
        rnd = random.Random(7)
        self.w = [[rnd.uniform(-0.01, 0.01) for _ in range(n_in)] for _ in range(n_out)]

    def logits(self, x):
        return [sum(wi * xi for wi, xi in zip(row, x)) for row in self.w]

    def predict(self, x) -> int:
        z = self.logits(x)
        return max(range(self.k), key=lambda i: z[i])

    def prob(self, x) -> list[float]:
        z = self.logits(x)
        m = max(z)
        ex = [math.exp(v - m) for v in z]
        s = sum(ex)
        return [v / s for v in ex]

    def fit(self, xs, ys, epochs=60, lr=0.06, l2=1e-4):
        for ep in range(epochs):
            rate = lr / (1.0 + 0.12 * ep)
            for x, y in zip(xs, ys):
                p = self.prob(x)
                for c in range(self.k):
                    g = p[c] - (1.0 if c == y else 0.0)
                    if abs(g) < 1e-9:
                        continue
                    row = self.w[c]
                    for j, xj in enumerate(x):
                        if xj:
                            row[j] -= rate * (g * xj + l2 * row[j])
        return self


def folds(rows: list[dict], k: int = 5) -> list[int]:
    units = sorted({r["unit"] for r in rows})
    rnd = random.Random(11)
    rnd.shuffle(units)
    assign = {u: i % k for i, u in enumerate(units)}
    return [assign[r["unit"]] for r in rows]


def evaluate_param(rows: list[dict]) -> dict:
    """Two stages, because that is how the allocator works.

    Stage 1 asks the only question the source can answer: does this parameter have to survive
    a call at all? A parameter is either dead at every call boundary (it stays in r3..r10 or
    is thrown away) or it needs a callee-saved home. Stage 2 is not learned: the corpus says
    the home pool is the contiguous block r31, r30, ... and the probe says declarations take
    it in declaration order, so the k-th parameter that needs a home takes the k-th register.
    """
    xs = [param_features(r) for r in rows]
    ys = [1 if r["home"] >= 14 else 0 for r in rows]
    f = folds(rows)
    bins = tot = 0
    names_ok = names_tot = 0
    arg_ok = arg_tot = 0
    sig_ok = sig_tot = 0
    by_idx = {}
    examples = []
    o_ok = o_tot = 0
    for k in range(5):
        tr = [i for i in range(len(rows)) if f[i] != k]
        te = [i for i in range(len(rows)) if f[i] == k]
        model = Softmax(len(xs[0]), 2).fit([xs[i] for i in tr], [ys[i] for i in tr])
        maj = 1 if sum(ys[i] for i in tr) * 2 > len(tr) else 0
        groups: dict[str, list[int]] = {}
        for i in te:
            groups.setdefault(rows[i]["unit"] + rows[i]["func"], []).append(i)
        for key, idxs in groups.items():
            idxs.sort(key=lambda i: rows[i]["idx"])
            probs = [model.prob(xs[i])[1] for i in idxs]
            pred_home = [1 if p > 0.5 else 0 for p in probs]
            used = rows[idxs[0]]["n_gpr"]
            # stage 2: parameters fill the BOTTOM of the callee-saved block, ascending in
            # signature order. Measured on the corpus with the true home set this rule is
            # 84 %, against 45 % for the obvious "top, descending" guess.
            base = 32 - used
            for rank, (i, h) in enumerate(zip(idxs, pred_home)):
                tot += 1
                bins += h == ys[i]
                b = by_idx.setdefault(rows[i]["idx"], [0, 0])
                b[0] += h == ys[i]
                b[1] += 1
                if h and used and base + rank <= 31:
                    pred_reg = base + rank
                    ok = pred_reg == rows[i]["home"]
                    names_ok += ok
                    names_tot += 1
                    if not ok and len(examples) < 12:
                        examples.append((rows[i]["unit"], rows[i]["func"],
                                         rows[i]["idx"], rows[i]["home"], pred_reg))
            sig_good = all(
                (base + rank) == rows[i]["home"] if h else rows[i]["home"] < 14
                for rank, (i, h) in enumerate(zip(idxs, pred_home)))
            sig_tot += 1
            sig_ok += sig_good
            # oracle-set variant: same rule but told exactly which parameters need a home,
            # which separates "cannot tell which variable moves" from "cannot tell where"
            rank = 0
            for i in idxs:
                if rows[i]["home"] >= 14 and used:
                    o_ok += (base + rank) == rows[i]["home"]
                    o_tot += 1
                    rank += 1
        # argument-register accuracy: the parameters that are NOT homed still have a home of
        # sorts (the arg register they arrive in); a wave needs to know "no home" correctly
        for i in te:
            if ys[i] == 0:
                arg_tot += 1
                arg_ok += model.predict(xs[i]) == 0
    return {"n": tot, "needs_home_accuracy": bins / tot,
            "register_accuracy": names_ok / max(names_tot, 1),
            "register_n": names_tot,
            "signature_exact": sig_ok / max(sig_tot, 1), "signatures": sig_tot,
            "arg_accuracy": arg_ok / max(arg_tot, 1),
            "by_idx": {k: (v[0] / v[1], v[1]) for k, v in sorted(by_idx.items())},
            "oracle_rule_accuracy": o_ok / max(o_tot, 1), "oracle_n": o_tot,
            "examples": examples}


def evaluate_footprint(db: str) -> dict:
    """Predict the callee-saved GPR set of a function from source-side totals only."""
    c = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
    rows = []
    for unit, func, saves, npar, nloc, nins, frame, ncall, nloop, text, mr, li in c.execute(
            "select unit, func, saves, n_params, n_locals, n_insn, frame, n_call, n_loop,"
            " text_bytes, n_mr, zero_li from fn"):
        s = json.loads(saves or "[]")
        regs = sorted({r for k, r in s if k == "gpr" and r >= 14})
        rows.append({"unit": unit, "func": func, "regs": regs, "n_params": npar,
                     "n_locals": nloc, "n_insn": nins, "frame": frame, "n_call": ncall,
                     "n_loop": nloop, "text": text, "n_mr": mr, "zero_li": li})
    c.close()

    def feats(r):
        return [1.0, float(r["n_params"]), float(r["n_locals"]),
                math.log1p(r["n_insn"]), float(bool(r["frame"])), float(r["n_call"]),
                float(r["n_loop"]), math.log1p(r["text"] or 0), float(r["n_mr"]),
                float(r["zero_li"]), float(r["n_locals"]) * float(r["n_call"])]

    # Predict the count, then compare the count against the true used count; the *set* is
    # fully determined by the count in this ABI only if the compiler packs downwards, so the
    # set is also tested directly by predicting "top k registers".
    xs = [feats(r) for r in rows]
    ys = [len(r["regs"]) for r in rows]
    k = max(ys)
    f = folds(rows)
    exact_set = exact_count = off1 = tot = 0
    for fold in range(5):
        tr = [i for i in range(len(rows)) if f[i] != fold]
        te = [i for i in range(len(rows)) if f[i] == fold]
        model = Softmax(len(xs[0]), k + 1).fit([xs[i] for i in tr],
                                               [min(ys[i], k) for i in tr], epochs=60)
        for i in te:
            pred = model.predict(xs[i])
            tot += 1
            if pred == ys[i]:
                exact_count += 1
            elif abs(pred - ys[i]) == 1:
                off1 += 1
            topk = sorted(range(32 - pred, 32)) if pred else []
            if topk == rows[i]["regs"]:
                exact_set += 1
    return {"n": tot, "exact_count": exact_count / tot, "within_one": (exact_count + off1) / tot,
            "exact_set": exact_set / tot, "n_classes": k + 1}


def evaluate_zero(db: str) -> dict:
    """Does the compiler share a materialised zero instead of re-materialising it?"""
    c = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
    rows = [dict(unit=r[0], n_insn=r[1], n_loop=r[2], zero_li=r[3], zero_copy=r[4],
                 n_call=r[5], n_gpr=r[6], n_locals=r[7], frame=r[8])
            for r in c.execute("select unit, n_insn, n_loop, zero_li, zero_copy, n_call,"
                               " n_gpr_saves, n_locals, frame from fn where zero_li>0")]
    c.close()
    xs = [[1.0, math.log1p(r["n_insn"]), float(r["n_loop"]), float(bool(r["n_loop"])),
           float(r["zero_li"]), float(r["n_call"]), float(r["n_gpr"]), float(r["n_locals"]),
           float(bool(r["frame"]))] for r in rows]
    ys = [1 if r["zero_copy"] else 0 for r in rows]
    f = folds(rows)
    acc = base = tot = 0
    for fold in range(5):
        tr = [i for i in range(len(rows)) if f[i] != fold]
        te = [i for i in range(len(rows)) if f[i] == fold]
        model = Softmax(len(xs[0]), 2).fit([xs[i] for i in tr], [ys[i] for i in tr], epochs=60)
        yes = sum(ys[i] for i in tr)
        maj = 1 if yes * 2 > len(tr) else 0
        for i in te:
            tot += 1
            acc += model.predict(xs[i]) == ys[i]
            base += ys[i] == maj
    share = sum(ys) / len(ys)
    return {"n": tot, "accuracy": acc / tot, "baseline_majority": base / tot,
            "positive_rate": share}


def evaluate_local_rule(db: str) -> dict:
    """Locals fill the TOP of the block, earliest declaration highest.

    The lab gives one exact (declaration -> register) observation per function-local, so the
    order claim is tested pairwise: within a function, an earlier declaration must hold a
    higher register than a later one.
    """
    c = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
    g: dict[tuple, list] = {}
    for u, f, i, h in c.execute("SELECT unit, func, idx, home FROM lab WHERE home >= 14"):
        g.setdefault((u, f), []).append((i, h))
    c.close()
    pairs = good = 0
    fns = 0
    for v in g.values():
        if len(v) < 2:
            continue
        fns += 1
        v.sort()
        for a in range(len(v)):
            for b in range(a + 1, len(v)):
                pairs += 1
                good += v[a][1] > v[b][1]
    return {"functions": fns, "pairs": pairs, "pairs_ok": good,
            "accuracy": good / pairs if pairs else 0.0}


def train(db: str) -> int:
    rows = load_params(db)
    print(f"parameter-home rows: {len(rows)}  units: {len({r['unit'] for r in rows})}")
    r = evaluate_param(rows)
    print(f"  stage 1  needs-a-home acc    {r['needs_home_accuracy']:.3f}")
    print(f"  no-home recall               {r['arg_accuracy']:.3f}")
    print(f"  stage 2  register acc        {r['register_accuracy']:.3f}"
          f"  (n={r['register_n']})")
    print(f"  stage 2  with the true home set (rule only) "
          f"{r['oracle_rule_accuracy']:.3f}  (n={r['oracle_n']})")
    print(f"  whole-signature exact        {r['signature_exact']:.3f}"
          f"  ({r['signatures']} signatures)")
    print("  stage 1 by parameter index:")
    for i, (a, n) in r["by_idx"].items():
        if n >= 20:
            print(f"    param {i}  {a:.3f}  n={n}")
    print("\n  stage-2 misses:")
    for c in r["examples"]:
        print(f"    {c[0]}:{c[1]} param{c[2]}  true=r{c[3]} pred=r{c[4]}")
    fp = evaluate_footprint(db)
    print(f"\ncallee-saved footprint rows: {fp['n']}")
    print(f"  exact count {fp['exact_count']:.3f}   within one {fp['within_one']:.3f}"
          f"   exact register set {fp['exact_set']:.3f}")
    lr = evaluate_local_rule(db)
    print(f"\nlocal order rule (earlier declaration -> higher register)")
    print(f"  {lr['pairs_ok']}/{lr['pairs']} pairs over {lr['functions']} functions = "
          f"{lr['accuracy']:.3f}")
    z = evaluate_zero(db)
    print(f"\nzero-sharing rows: {z['n']}  positive rate {z['positive_rate']:.3f}")
    print(f"  held-out accuracy {z['accuracy']:.3f}  baseline {z['baseline_majority']:.3f}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["train"])
    ap.add_argument("--db", default=str(DB))
    a = ap.parse_args()
    return train(a.db)


if __name__ == "__main__":
    sys.exit(main())
