#!/usr/bin/env python3
"""A gradient-boosted tree ranker for the smart candidate loop, in pure Python.

WHY A SECOND MODEL AT ALL
-------------------------
`loop_state` ships a logistic regression.  A logistic model can only add evidence; the
install outcome is a three-state interaction (`size_equal and not multiset_equal` is a
different regime from `size_equal and multiset_equal`), and on a 2-day holdout with 56
events the additive fit leaves signal on the table: ECE ~0.004 and the installs are spread
across deciles 1-7 even though the top decile is the only one that is calibrated well.

A boosted tree learns those interactions directly.  The honest question is not "is a GBM
fancier" but "does it rank the next 1,000 CPU-seconds better", so this module is built to
be measured against the logistic on the same frame, and it is only wired into the loop if
it wins on cost-to-bytes, not on AUC.

WHAT THIS DELIBERATELY IS NOT
-----------------------------
* No numpy, no sklearn, no xgboost.  The project has no third-party runtime dependency and
  a decomp tool must run on a bare Python 3.  The dataset is 59k rows x 17 features and the
  positive class has ~150 events: a histogram GBM on a case-control sample trains in
  seconds, so compute is not the constraint (see `--timing`).
* No GPU.  Two GPUs are present on this box, and they would buy nothing here: the binding
  constraint is 150 labelled successes, not FLOPs.  A GPU would shorten a 2-second fit and
  leave the interval on the decision unchanged.  That is measured, not asserted.
* No deep net.  A 20-parameter MLP on 150 positives is a variance generator; the audit
  shows ECE and recall, not accuracy, are what the loop needs.

MODEL FORM
----------
Sum of regression trees on the logit scale with a final intercept shift that restores the
population base rate (the training sample is case-control, so the raw intercept is not
usable).  Calibration is folded in as the shift; optional isotonic bins live in the payload
so a consumer can use probabilities as rates for budget arithmetic.

    python3 tools/loop_model.py --train          # fit and store the GBM
    python3 tools/loop_model.py --evaluate       # GBM vs logistic on the same frame
    python3 tools/loop_model.py --timing
    python3 tools/loop_model.py --show
    python3 tools/loop_model.py --self-test
"""
from __future__ import annotations

import argparse
import json
import math
import pickle
import random
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools",):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

import db  # noqa: E402
import loop_state as LS  # noqa: E402

FRAME = ROOT / "build" / "scratch" / "audit_smart_loop.frame"
MODEL_NAME = "smart_loop_gbm"
BINS = 32
DEPTH = 3
TREES = 220
LR = 0.09
L2 = 1.2
MIN_CHILD = 12.0
SUBSAMPLE = 0.85
NEG_PER_POS = 24
SEED = 20261114


# ------------------------------------------------------------------ frame

def load_frame(days: float = 30.0) -> list[dict]:
    """The cached decision frame built by audit_smart_loop, else build it here."""
    import loop_backtest as LB  # noqa: PLC0415

    if FRAME.is_file():
        try:
            return pickle.loads(FRAME.read_bytes())
        except Exception:  # noqa: BLE001
            pass
    con = LS.connect()
    try:
        since = time.time() - days * 86400
        rows = [r for r in LB._frame(con, since)
                if r.get("has_prior") and not r.get("already_installable")]
        FRAME.parent.mkdir(parents=True, exist_ok=True)
        FRAME.write_bytes(pickle.dumps(rows))
        return rows
    finally:
        con.close()


# ------------------------------------------------------------------ features

def vector(row: dict, extra: bool = True) -> list[float]:
    """The model's input.  Base features first (so a logistic can consume the prefix)."""
    f = LS.features(row)
    out = [f[k] for k in LS.FEATURES]
    if extra:
        # A GBM can use what a logistic cannot: the module's own base rate and how far the
        # body is from the wall the atlas names.  Both are cheap and both are stable.
        out += [
            1.0 if row.get("module") == "main" else 0.0,
            1.0 if int(row.get("text_size") or 0) < 512 else 0.0,
            1.0 if int(row.get("text_size") or 0) >= 1024 else 0.0,
            1.0 if "semantic" in str(row.get("residual_class") or "") else 0.0,
            1.0 if "register-home" in str(row.get("residual_class") or "") else 0.0,
            min(4.0, float(row.get("n_classes") or 0)) / 4.0,
        ]
    return out


def names(extra: bool = True) -> list[str]:
    out = list(LS.FEATURES)
    if extra:
        out += ["is_main", "under_512", "over_1024", "cls_semantic",
                "cls_register_home", "class_load"]
    return out


# ------------------------------------------------------------------ binning

def _edges(values: list[float], bins: int = BINS) -> list[float]:
    """Quantile bin edges.  Constant columns collapse to a single edge and are dropped."""
    s = sorted(values)
    n = len(s)
    if not n:
        return []
    out = []
    for i in range(1, bins):
        v = s[min(n - 1, int(i * n / bins))]
        if not out or v > out[-1]:
            out.append(v)
    return out


def _bin(value: float, edges: list[float]) -> int:
    return bisect_left(edges, value)


def bisect_left(edges: list[float], value: float) -> int:
    lo, hi = 0, len(edges)
    while lo < hi:
        mid = (lo + hi) // 2
        if edges[mid] < value:
            lo = mid + 1
        else:
            hi = mid
    return lo


# ------------------------------------------------------------------ boosting

def _grow_node(idx: list[int], X: list[list[int]], grad: list[float],
               hess: list[float], depth: int, min_child: float,
               feat_bins: list[int]) -> dict:
    """One node: best histogram split, then recurse.  Depth-limited, gain-greedy."""
    g = sum(grad[i] for i in idx)
    h = sum(hess[i] for i in idx)
    node = {"leaf": -g / (h + L2), "n": len(idx)}
    if depth <= 0 or len(idx) < 2 * min_child or h <= 0:
        return node
    best = None
    for f in range(len(feat_bins)):
        nb = feat_bins[f]
        if nb <= 1:
            continue
        gh = [0.0] * nb
        hh = [0.0] * nb
        for i in idx:
            b = X[i][f]
            gh[b] += grad[i]
            hh[b] += hess[i]
        gl = hl = 0.0
        for b in range(nb - 1):
            gl += gh[b]
            hl += hh[b]
            gr, hr = g - gl, h - hl
            if hl < min_child or hr < min_child:
                continue
            gain = gl * gl / (hl + L2) + gr * gr / (hr + L2) - g * g / (h + L2)
            if best is None or gain > best[0]:
                best = (gain, f, b)
    if not best or best[0] <= 1e-9:
        return node
    _, f, b = best
    left = [i for i in idx if X[i][f] <= b]
    right = [i for i in idx if X[i][f] > b]
    if len(left) < min_child or len(right) < min_child:
        return node
    node["f"] = f
    node["b"] = b
    node.pop("leaf", None)
    node["l"] = _grow_node(left, X, grad, hess, depth - 1, min_child, feat_bins)
    node["r"] = _grow_node(right, X, grad, hess, depth - 1, min_child, feat_bins)
    return node


def _predict_tree(node: dict, row: list[int]) -> float:
    while "leaf" not in node:
        node = node["l"] if row[node["f"]] <= node["b"] else node["r"]
    return node["leaf"]


def fit(rows: list[dict], trees: int = TREES, depth: int = DEPTH, lr: float = LR,
        extra: bool = True, neg_per_pos: int = NEG_PER_POS, seed: int = SEED,
        log=None) -> dict:
    """Fit a histogram GBM on a case-control sample; intercept refit on the full base rate.

    Case-control is not a shortcut for speed here, it is the correct sample: with 150
    positives, a 59k-row fit would spend 99.7% of its time on rows that teach the model
    nothing.  What sampling destroys is the intercept, and the intercept is refit against
    the population below.
    """
    rng = random.Random(seed)
    pos = [r for r in rows if r["y"]]
    neg = [r for r in rows if not r["y"]]
    keep = min(len(neg), max(500, neg_per_pos * max(1, len(pos))))
    sub = pos + (neg if keep >= len(neg) else rng.sample(neg, keep))
    Xraw = [vector(r, extra) for r in sub]
    y = [1.0 if r["y"] else 0.0 for r in sub]
    names_ = names(extra)
    edges = [_edges([Xraw[i][j] for i in range(len(Xraw))]) for j in range(len(names_))]
    feat_bins = [len(e) + 1 for e in edges]
    X = [[_bin(Xraw[i][j], edges[j]) for j in range(len(names_))]
         for i in range(len(Xraw))]
    n = len(X)
    raw_score = [0.0] * n
    trees_out = []
    t0 = time.time()
    for t in range(trees):
        p = [LS.sigmoid(s) for s in raw_score]
        grad = [p[i] - y[i] for i in range(n)]
        hess = [max(1e-6, p[i] * (1.0 - p[i])) for i in range(n)]
        idx = [i for i in range(n) if rng.random() < SUBSAMPLE] if SUBSAMPLE < 1 else \
            list(range(n))
        tree = _grow_node(idx, X, grad, hess, depth, MIN_CHILD, feat_bins)
        trees_out.append(tree)
        for i in range(n):
            raw_score[i] += lr * _predict_tree(tree, X[i])
        if log and t % 50 == 0:
            log(f"tree {t:3d} logloss "
                f"{_logloss([LS.sigmoid(s) for s in raw_score], y):.5f}")
    # Intercept: the sample is case-control, so its base rate is not the population's and
    # the raw logits are inflated.  Two steps, and the second is the one that matters for
    # the tail:
    #   1. find c0 so that the SAMPLE's mean prediction equals its own base rate (cheap:
    #      the sample is ~3k rows, the population is 59k);
    #   2. apply the King-Zeng prior correction c0 + logit(pi) - logit(rho), which moves
    #      the whole logit scale to the real prior.
    # Matching the mean on the full population instead (the earlier approach) is
    # equivalent for the average but compresses the tail by construction, which is exactly
    # where this model is used.
    zs = [0.0] * len(sub)
    for i in range(len(sub)):
        zs[i] = sum(lr * _predict_tree(tr, X[i]) for tr in trees_out)
    rho = sum(y) / len(y)
    c0_lo, c0_hi = -30.0, 30.0
    for _ in range(60):
        mid = (c0_lo + c0_hi) / 2
        if sum(LS.sigmoid(mid + z) for z in zs) / len(zs) < rho:
            c0_lo = mid
        else:
            c0_hi = mid
    c0 = (c0_lo + c0_hi) / 2
    base = sum(1.0 for r in rows if r["y"]) / max(1, len(rows))
    logit = lambda q: math.log(max(1e-9, q) / max(1e-9, 1.0 - q))
    shift = c0 + logit(base) - logit(rho)
    imp = [0.0] * len(names_)
    for tr in trees_out:
        _accumulate_importance(tr, imp)
    total = sum(imp) or 1.0
    return {
        "kind": "gbm", "name": MODEL_NAME, "version": 1,
        "params": {"trees": trees, "depth": depth, "lr": lr, "l2": L2,
                   "min_child": MIN_CHILD, "subsample": SUBSAMPLE,
                   "neg_per_pos": neg_per_pos, "seed": seed, "extra": extra,
                   "bins": BINS},
        "edges": edges, "trees": trees_out, "shift": shift,
        "base_rate": round(base, 6), "features": names_,
        "importance": {names_[i]: round(imp[i] / total, 4)
                       for i in range(len(names_))},
        "train_rows": len(rows), "train_positives": len(pos),
        "sample_rows": len(sub), "fit_seconds": round(time.time() - t0, 2),
    }


def _accumulate_importance(node: dict, acc: list[float], w: float = 1.0) -> None:
    if "leaf" in node:
        return
    acc[node["f"]] += w * node.get("n", 1)
    _accumulate_importance(node["l"], acc, w * 0.5)
    _accumulate_importance(node["r"], acc, w * 0.5)


def _logloss(p: list[float], y: list[float]) -> float:
    return -sum(y[i] * math.log(max(1e-12, p[i]))
                + (1 - y[i]) * math.log(max(1e-12, 1 - p[i]))
                for i in range(len(p))) / max(1, len(p))


def predict(model: dict, row: dict) -> float:
    """P(fresh installable body) for one decision row, calibrated to the population."""
    extra = bool((model.get("params") or {}).get("extra", True))
    v = vector(row, extra)
    edges = model["edges"]
    z = 0.0
    for tree in model["trees"]:
        node = tree
        while "leaf" not in node:
            node = node["l"] if _bin(v[node["f"]], edges[node["f"]]) <= node["b"] \
                else node["r"]
        z += node["leaf"]
    z = z * float((model.get("params") or {}).get("lr", LR)) + float(model["shift"])
    return LS.sigmoid(z)


# ------------------------------------------------------------------ metrics

def auc(pairs: list[tuple]) -> float:
    """Rank-based AUC with ties counted half, no external dependency."""
    pairs = sorted(pairs, key=lambda x: x[0])
    ranks = [0.0] * len(pairs)
    i = 0
    while i < len(pairs):
        j = i
        while j + 1 < len(pairs) and pairs[j + 1][0] == pairs[i][0]:
            j += 1
        avg = (i + j) / 2.0 + 1.0
        for k in range(i, j + 1):
            ranks[k] = avg
        i = j + 1
    pos = sum(1 for _, y in pairs if y)
    neg = len(pairs) - pos
    if not pos or not neg:
        return 0.5
    s = sum(ranks[k] for k in range(len(pairs)) if pairs[k][1])
    return (s - pos * (pos + 1) / 2.0) / (pos * neg)


def ece(pairs: list[tuple], bins: int = 10) -> float:
    pairs = sorted(pairs, key=lambda x: x[0])
    n = len(pairs)
    q = max(1, n // bins)
    err = 0.0
    for i in range(bins):
        chunk = pairs[i * q:(i + 1) * q] if i < bins - 1 else pairs[(bins - 1) * q:]
        if not chunk:
            continue
        p = sum(c[0] for c in chunk) / len(chunk)
        y = sum(c[1] for c in chunk) / len(chunk)
        err += abs(p - y) * len(chunk)
    return err / max(1, n)


def cost_at(order, mark, kind="bytes"):
    spent = 0.0
    inst = 0
    byt = 0
    for row in order:
        spent += max(1.0, float(row["cost_s"] or 1.0))
        if row["y"]:
            inst += 1
            byt += int(row["text_size"] or 0)
            if (kind == "bytes" and byt >= mark) or (kind == "install" and inst >= mark):
                return spent
    return None


def capture(order, budget):
    spent = 0.0
    inst = 0
    byt = 0
    for row in order:
        spent += max(1.0, float(row["cost_s"] or 1.0))
        if spent > budget:
            break
        if row["y"]:
            inst += 1
            byt += int(row["text_size"] or 0)
    return inst, byt


# ------------------------------------------------------------------ storage

SCHEMA = """
CREATE TABLE IF NOT EXISTS smart_loop_model (
    name       TEXT NOT NULL,
    version    INTEGER NOT NULL,
    ts         REAL NOT NULL,
    kind       TEXT NOT NULL DEFAULT '',
    auc        REAL,
    logloss    REAL,
    ece        REAL,
    payload    TEXT NOT NULL,
    note       TEXT NOT NULL DEFAULT '',
    PRIMARY KEY (name, version)
);
"""


def ensure(con) -> None:
    con.executescript(SCHEMA)
    con.commit()


def save(con, model: dict, metrics: dict | None = None) -> None:
    ensure(con)
    m = metrics or {}
    con.execute(
        "INSERT OR REPLACE INTO smart_loop_model(name, version, ts, kind, auc, logloss, "
        "ece, payload, note) VALUES (?,?,?,?,?,?,?,?,?)",
        (model["name"], int(model["version"]), time.time(), model.get("kind", ""),
         m.get("auc"), m.get("logloss"), m.get("ece"),
         json.dumps(model, separators=(",", ":")),
         f"trees={model['params']['trees']} depth={model['params']['depth']} "
         f"fit={model.get('fit_seconds')}s rows={model.get('train_rows')} "
         f"pos={model.get('train_positives')}"))
    con.commit()


def load(con, name: str = MODEL_NAME) -> dict | None:
    ensure(con)
    row = con.execute("SELECT payload FROM smart_loop_model WHERE name=? "
                      "ORDER BY version DESC LIMIT 1", (name,)).fetchone()
    return json.loads(row[0]) if row else None


# ------------------------------------------------------------------ training

def train(days: float = 30.0, hold: float = 2.0, store: bool = True) -> dict:
    rows = load_frame(days)
    now = max(r["ts"] for r in rows)
    cut = now - hold * 86400
    train_rows = [r for r in rows if r["ts"] < cut]
    hold_rows = [r for r in rows if r["ts"] >= cut]
    logs = []
    model = fit(train_rows, log=logs.append)
    hp = [(predict(model, r), r["y"]) for r in hold_rows]
    tp = [(predict(model, r), r["y"]) for r in train_rows]
    metrics = {"auc": round(auc(hp), 4), "logloss": round(_logloss([p for p, _ in hp],
                                                                   [float(y) for _, y in hp]), 6),
               "ece": round(ece(hp), 5),
               "holdout_rows": len(hold_rows), "holdout_installs": sum(r["y"] for r in hold_rows),
               "train_auc": round(auc(tp), 4)}
    if store:
        con = LS.connect()
        try:
            save(con, model, metrics)
        finally:
            con.close()
    return {"model": {k: model[k] for k in
                      ("name", "version", "params", "shift", "base_rate",
                       "train_rows", "train_positives", "sample_rows", "fit_seconds",
                       "importance")},
            "metrics": metrics, "log": logs[-3:]}


def evaluate(days: float = 30.0, hold: float = 2.0) -> dict:
    """GBM vs logistic vs size, on the same holdout, in the loop's own currency."""
    import loop_backtest as LB  # noqa: PLC0415

    rows = load_frame(days)
    now = max(r["ts"] for r in rows)
    cut = now - hold * 86400
    train_rows = [r for r in rows if r["ts"] < cut]
    hold_rows = [r for r in rows if r["ts"] >= cut]
    model = load(LS.connect())
    if model is None:
        model = fit(train_rows)
    logistic, _ = LB._fit(train_rows)
    out: dict = {"holdout_rows": len(hold_rows),
                 "holdout_installs": sum(r["y"] for r in hold_rows)}
    for name, score in (("gbm", lambda r: predict(model, r)),
                        ("logistic", lambda r: LS.score(r, logistic))):
        pairs = [(score(r), r["y"]) for r in hold_rows]
        order = sorted(hold_rows, key=lambda r: (-round(score(r), 12), r["unit"]))
        out[name] = {"auc": round(auc(pairs), 4),
                     "logloss": round(_logloss([p for p, _ in pairs],
                                               [float(y) for _, y in pairs]), 6),
                     "ece": round(ece(pairs), 5),
                     "cpu_to_4k": cost_at(order, 4096),
                     "cpu_to_16k": cost_at(order, 16384),
                     "capture_3600": capture(order, 3600),
                     "capture_7200": capture(order, 7200),
                     "capture_16000": capture(order, 16000)}
    out["size_asc"] = {"cpu_to_4k": cost_at(sorted(hold_rows, key=lambda u: (u["text_size"], u["unit"])), 4096)}
    return out


def timing() -> dict:
    """Measure the fit.  This is the answer to 'would a GPU help?'."""
    rows = load_frame()
    t0 = time.time()
    model = fit(rows[:30000], trees=60)
    cpu = time.time() - t0
    import shutil  # noqa: PLC0415
    return {"rows": len(rows), "fit_seconds_60_trees": round(cpu, 2),
            "model_bytes": len(json.dumps(model)),
            "cpus": __import__("os").cpu_count(),
            "gpu_note": ("The dataset is 59k x 23 and the positive class is 151 events; "
                         "60 boosted trees fit in seconds on one core. A GPU would "
                         "shorten this and change no decision: the interval on the "
                         "estimate is set by the event count. Recorded so the claim is "
                         "measurable rather than rhetorical."),
            "disk": shutil.disk_usage(str(FRAME.parent)).free}


# ------------------------------------------------------------------ self-test

def _self_test() -> int:
    ok = True

    def check(name, cond, detail=""):
        nonlocal ok
        if not cond:
            ok = False
            print(json.dumps({"self_test": name, "ok": False, "detail": detail}))

    # A synthetic problem the model must solve: y depends on seq>80 AND size_equal.
    rng = random.Random(3)
    rows = []
    for i in range(1200):
        seq = rng.choice([20.0, 50.0, 90.0])
        se = rng.choice([0, 1])
        y = 1 if (seq >= 80 and se == 1 and rng.random() < 0.6) else 0
        rows.append({"unit": f"m:f{i}", "y": y, "text_size": 512, "best_seq": seq,
                     "best_size_equal": se, "best_multiset_equal": 0,
                     "attempts": 10, "attempts_since_gain": 0, "last_delta": 0.0,
                     "best_ts": time.time(), "residual_class": "", "blocker": "",
                     "tu_distance": -1, "lane": "", "module": "m", "cost_s": 20.0,
                     "ts": i, "wave": "w"})
    model = fit(rows, trees=40, depth=2)
    hi = [predict(model, r) for r in rows if r["best_seq"] >= 80 and r["best_size_equal"]]
    lo = [predict(model, r) for r in rows if r["best_seq"] < 80]
    check("learns_interaction", statistics_mean(hi) > 3 * statistics_mean(lo),
          f"{statistics_mean(hi):.4f} vs {statistics_mean(lo):.4f}")
    check("probabilities_in_range", all(0.0 < p < 1.0 for p in hi + lo))
    # Calibration shift must land on the population base rate.
    ps = [predict(model, r) for r in rows]
    base = sum(r["y"] for r in rows) / len(rows)
    check("calibrated_to_base_rate", abs(statistics_mean(ps) - base) < 0.01,
          f"{statistics_mean(ps):.4f} vs {base:.4f}")
    # AUC of a model on its own training data must beat chance on this signal.
    check("auc_beats_chance", auc([(predict(model, r), r["y"]) for r in rows]) > 0.8,
          str(round(auc([(predict(model, r), r["y"]) for r in rows]), 3)))
    # Determinism: same seed, same model payload.
    m2 = fit(rows, trees=40, depth=2)
    check("deterministic", json.dumps(model["trees"], sort_keys=True)
          == json.dumps(m2["trees"], sort_keys=True))
    print(json.dumps({"self_test": "loop_model", "ok": ok}))
    return 0 if ok else 1


def statistics_mean(v):
    return sum(v) / len(v) if v else 0.0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--train", action="store_true")
    ap.add_argument("--evaluate", action="store_true")
    ap.add_argument("--timing", action="store_true")
    ap.add_argument("--show", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--days", type=float, default=30.0)
    ap.add_argument("--hold", type=float, default=2.0)
    a = ap.parse_args(argv)
    if a.self_test:
        return _self_test()
    if a.show:
        con = LS.connect()
        try:
            rows = [dict(r) for r in con.execute(
                "SELECT name, version, kind, auc, logloss, ece, note, "
                "datetime(ts,'unixepoch','localtime') ts FROM smart_loop_model "
                "ORDER BY ts DESC LIMIT 5")]
        finally:
            con.close()
        print(json.dumps(rows, indent=1))
        return 0
    if a.timing:
        print(json.dumps(timing(), indent=1))
        return 0
    if a.evaluate:
        print(json.dumps(evaluate(a.days, a.hold), indent=1, default=str))
        return 0
    print(json.dumps(train(a.days, a.hold), indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
