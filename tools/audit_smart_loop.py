#!/usr/bin/env python3
"""Adversarial audit of the smart candidate loop: is the shipped policy actually the best
achievable ordering, and where does the evidence stop supporting the claim?

WHY THIS EXISTS
---------------
`loop_backtest` answers "does the policy beat size-ascending on the pooled holdout?"  That
is one question, and a favourable answer to it is not the same as "the loop is optimal".
This tool asks the questions that can falsify it:

  1. COST MODEL     does `cost_est(size)` predict the real CPU of a search?
  2. REWARD MODEL   what is the byte value of a success, and does a reward-aware ordering
                    beat a probability-only one?
  3. ELIGIBILITY    does the live parking gate keep the units where the installs are?
  4. CALIBRATION    are the predicted probabilities usable as rates (budget arithmetic)?
  5. STABILITY      does the gate hold on every rolling-origin day, or only pooled?
  6. ORDERINGS      p vs p/cost vs ev vs p*E[bytes]/cost vs size, on cost-to-bytes and on
                    budgeted capture.
  7. ALLOCATION     does the shipped 70/20/10 slice split help or hurt?
  8. POWER          how many events is each conclusion standing on?

Every number is printed AND stored in `loop_backtest` under study='audit', so a later run
compares against a record instead of a memory.

    python3 tools/audit_smart_loop.py --all
    python3 tools/audit_smart_loop.py --all --days 30 --hold 2 --apply
    python3 tools/audit_smart_loop.py --self-test
"""
from __future__ import annotations

import argparse
import bisect
import collections
import json
import math
import pickle
import random
import statistics
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools",):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

import db  # noqa: E402
import loop_backtest as LB  # noqa: E402
import loop_state as LS  # noqa: E402

FRAME = ROOT / "build" / "scratch" / "audit_smart_loop.frame"
AUDIT_STUDY = "audit"


# ------------------------------------------------------------------ helpers

def _key_p(w):
    return lambda u: (-round(LS.score(u, w), 9), u["unit"])


def _key_ev(w):
    return lambda u: (-round(LS.expected_value(u, w), 9), u["unit"])


def _key_size(u):
    return (u["text_size"], u["unit"])


def _key_incumbent(u):
    return (u["ts"], u["unit"])


def _cost_at(order, mark, kind="bytes"):
    """CPU-s spent before the ordering has produced `mark` fresh bytes / installs."""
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


def _capture(order, budget):
    """(installs, fresh bytes) obtainable inside `budget` CPU-s of real cost."""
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


def _frame(con, days: float, rebuild: bool = False):
    """The decision frame, cached: building it is a 1.6 M-row scan."""
    if FRAME.is_file() and not rebuild:
        try:
            cached = pickle.loads(FRAME.read_bytes())
            if time.time() - FRAME.stat().st_mtime < 6 * 3600:
                return cached
        except Exception:  # noqa: BLE001 - a corrupt cache is just a rebuild
            pass
    since = time.time() - days * 86400
    rows = [r for r in LB._frame(con, since)
            if r.get("has_prior") and not r.get("already_installable")]
    # unaccounted bodies at DECISION time: the eligibility rule reads this, so the audit
    # must reconstruct it per row rather than from today's state.
    body_ts: dict[str, list] = collections.defaultdict(list)
    for unit, ts in con.execute("SELECT unit, ts FROM body_measure WHERE ts>=?",
                                (since - 7 * 86400,)):
        body_ts[unit].append(ts)
    for v in body_ts.values():
        v.sort()
    for row in rows:
        v = body_ts.get(row["unit"]) or []
        row["unacc"] = (bisect.bisect_right(v, row["ts"])
                        - bisect.bisect_right(v, row["best_ts"])) if v else 0
    FRAME.parent.mkdir(parents=True, exist_ok=True)
    FRAME.write_bytes(pickle.dumps(rows))
    return rows


def _rows_to_pop(con):
    """The traffic model actually used by the factory, for the cost table."""
    return list(con.execute("SELECT text_size, COALESCE(cost_s,0) FROM candidate "
                            "WHERE cost_s IS NOT NULL"))


# ------------------------------------------------------------------ checks

def check_cost_model(con, rows: list[dict]) -> dict:
    """Does the expected-cost curve predict a real search's CPU?

    It is used inside `expected_value` and nowhere else that matters, but a cost model
    that is wrong by a factor of two silently turns a bytes-per-second objective into
    something else.  Reported as R^2 and as mean-actual/mean-estimated per band, because
    a slope near 1 with a bad intercept still mis-ranks.
    """
    pairs = [(LS.cost_est(r["text_size"]), max(1.0, float(r["cost_s"] or 1.0)))
             for r in rows]
    n = len(pairs)
    mx = sum(a for a, _ in pairs) / n
    my = sum(b for _, b in pairs) / n
    sxy = sum((a - mx) * (b - my) for a, b in pairs)
    sxx = sum((a - mx) ** 2 for a, _ in pairs)
    syy = sum((b - my) ** 2 for _, b in pairs)
    r2 = (sxy * sxy) / (sxx * syy) if sxx and syy else 0.0
    bands = []
    for lo, hi in ((0, 256), (256, 512), (512, 1024), (1024, 2048), (2048, 10 ** 9)):
        sub = [max(1.0, float(r["cost_s"] or 1.0)) for r in rows
               if lo <= r["text_size"] < hi]
        if sub:
            bands.append({"band": f"{lo}-{hi if hi < 10 ** 9 else 'inf'}",
                          "n": len(sub), "mean_actual": round(statistics.mean(sub), 1),
                          "mean_est": round(LS.cost_est(lo), 1)})
    return {"n": n, "mean_est": round(mx, 1), "mean_actual": round(my, 1),
            "slope": round(sxy / sxx, 3) if sxx else None, "r2": round(r2, 4),
            "bands": bands}


def check_reward_model(rows: list[dict]) -> dict:
    """Bytes per success, by size band.  If it is flat, p*b/cost ~ p and p is fine."""
    ok = [r for r in rows if r["y"]]
    by = collections.defaultdict(list)
    for r in ok:
        by[min(r["text_size"] // 256 * 256, 2048)].append(r["text_size"])
    return {"installs": len(ok),
            "mean_bytes": round(statistics.mean([r["text_size"] for r in ok]), 1)
            if ok else None,
            "bands": [{"band": b, "n": len(v), "mean": round(statistics.mean(v), 1)}
                      for b, v in sorted(by.items())]}


def _gate_verdict(row: dict) -> str:
    """Would the live parking rules keep this decision row?  Mirrors loop_state.snapshot.

    The rules that remain are `already-solved` and the per-epoch cell dedupe inside
    `cand_search`.  The dedupe cannot be reconstructed from this frame (it depends on the
    inputs fingerprint of the row), so it is deliberately NOT modelled here: this function
    reports the BEST case for the gate, and the measured recall is therefore an upper
    bound on what the live loop can reach.
    """
    if row.get("best_installable"):
        return "already-solved"
    return "open"


def check_eligibility(hold: list[dict]) -> dict:
    """Recall of the live parking gate: how many fresh installs does it leave reachable?"""
    inst = collections.Counter()
    rest = collections.Counter()
    for row in hold:
        (inst if row["y"] else rest)[_gate_verdict(row)] += 1
    total = sum(inst.values())
    open_inst = inst.get("open", 0)
    open_rows = sum(1 for row in hold if _gate_verdict(row) == "open")
    return {"installs": total, "by_verdict": dict(inst),
            "non_installs_by_verdict": dict(rest),
            "open_rows": open_rows, "open_rows_share": round(open_rows / len(hold), 4),
            "open_installs": open_inst,
            "open_recall": round(open_inst / total, 4) if total else None}


def check_calibration(hold: list[dict], weights: dict) -> dict:
    """Predicted vs actual by decile, on the population the policy ranks."""
    dec = sorted(((LS.score(r, weights), r["y"]) for r in hold), key=lambda x: -x[0])
    n = len(dec)
    q = max(1, n // 10)
    out = []
    for i in range(10):
        chunk = dec[i * q:(i + 1) * q] if i < 9 else dec[9 * q:]
        if not chunk:
            continue
        p = sum(x[0] for x in chunk) / len(chunk)
        y = sum(x[1] for x in chunk)
        out.append({"decile": i + 1, "n": len(chunk), "pred": round(p, 5),
                    "actual": round(y / len(chunk), 5), "installs": y})
    # A single summary number: expected calibration error, weighted by decile size.
    ece = sum(abs(o["pred"] - o["actual"]) * o["n"] for o in out) / n
    return {"deciles": out, "ece": round(ece, 5)}


def fit_fast(tr: list[dict], neg_per_pos: int = 12, epochs: int = 200, lr: float = 0.15,
             l2: float = 0.02, seed: int = 7) -> dict:
    """Case-control logistic: all positives, a deterministic negative sample, and the
    intercept recalibrated on the FULL base rate.

    A full-population fit is ~3 minutes in pure Python, which makes a rolling-origin audit
    of several folds impractical.  Case-control sampling keeps every event and is standard
    for rare outcomes; the intercept is then refit on the full population, which is the
    only parameter the sampling changes.
    """
    feats = list(LS.FEATURES)
    rng = random.Random(seed)
    pos = [r for r in tr if r["y"]]
    neg = [r for r in tr if not r["y"]]
    keep = min(len(neg), max(200, neg_per_pos * max(1, len(pos))))
    sub = pos + (neg if keep >= len(neg) else rng.sample(neg, keep))
    X = [[LS.features(r)[k] for k in feats] for r in sub]
    y = [1.0 if r["y"] else 0.0 for r in sub]
    n, d = len(X), len(feats)
    mean = [sum(X[i][j] for i in range(n)) / n for j in range(d)]
    std = []
    for j in range(d):
        v = sum((X[i][j] - mean[j]) ** 2 for i in range(n)) / max(1, n - 1)
        s = math.sqrt(v)
        std.append(1.0 if s < 1e-6 else s)
    Z = [[(X[i][j] - mean[j]) / std[j] for j in range(d)] for i in range(n)]
    bj = feats.index("bias")
    for i in range(n):
        Z[i][bj] = 1.0
    w = [0.0] * d
    for _ in range(epochs):
        g = [0.0] * d
        for i in range(n):
            p = LS.sigmoid(sum(w[j] * Z[i][j] for j in range(d)))
            e = p - y[i]
            for j in range(d):
                g[j] += e * Z[i][j]
        for j in range(d):
            w[j] -= lr * (g[j] / n + (0.0 if j == bj else l2 * w[j]))
    raw = [w[j] / std[j] for j in range(d)]
    zs = [sum(raw[j] * LS.features(r)[feats[j]] for j in range(d) if j != bj) for r in tr]
    base = sum(1.0 for r in tr if r["y"]) / max(1, len(tr))
    lo, hi = -40.0, 40.0
    for _ in range(70):
        mid = (lo + hi) / 2
        if sum(LS.sigmoid(mid + z) for z in zs) / len(zs) < base:
            lo = mid
        else:
            hi = mid
    raw[bj] = (lo + hi) / 2
    return {k: raw[j] for j, k in enumerate(feats)}


def check_stability(rows: list[dict]) -> list[dict]:
    """Rolling origin: fit before a cutoff, evaluate the next 24 hours, repeat.

    The pooled holdout is one sample.  If the policy only wins when two lucky days are
    pooled with two unlucky ones, that is a finding about the claim, not about the day.
    """
    now = max(r["ts"] for r in rows)
    last_day = int((now - min(r["ts"] for r in rows)) // 86400)
    out = []
    for back in range(1, last_day):
        cut = now - back * 86400
        tr = [r for r in rows if r["ts"] < cut]
        ev = [r for r in rows if cut <= r["ts"] < cut + 86400]
        if len(tr) < 2000 or len(ev) < 200:
            continue
        w = fit_fast(tr)
        line = {"day": time.strftime("%Y-%m-%d", time.localtime(cut)),
                "train": len(tr), "eval": len(ev),
                "installs": sum(r["y"] for r in ev)}
        for name, key in (("policy", _key_p(w)), ("size", _key_size),
                          ("incumbent", _key_incumbent), ("ev", _key_ev(w))):
            line[name] = _cost_at(sorted(ev, key=key), 4096)
        out.append(line)
    out.sort(key=lambda x: x["day"])
    for line in out:
        p, s = line.get("policy"), line.get("size")
        line["ratio"] = round(p / s, 3) if p and s else None
    return out


def check_slice_split(hold: list[dict], weights: dict) -> dict:
    """Does a fixed 70/20/10 slice quota beat one global P(install) order?

    Kept as the MEASUREMENT that retired the split, not as support for it.  It is
    emulated exactly: 70% lane (empty in this log), 20% TU-near, 10% exploration, best-P
    first inside each slice.  The live rule now serves lane demand and a 10% draw, then
    one global order - `lane_explore_policy` below.
    """
    def quota_order(rows):
        n = len(rows)
        lane = [r for r in rows if r["lane"]]
        tu = [r for r in rows if not r["lane"]
              and 0 <= (r["tu_distance"] if r["tu_distance"] is not None else -1) <= 2]
        rest = [r for r in rows if r not in lane and r not in tu]
        nl = max(1, int(round(0.7 * n)))
        nt = int(round(0.2 * n))
        used: set[int] = set()
        out: list[dict] = []
        for pool, k in ((lane, nl), (tu, nt), (rest, n)):
            take = [r for r in sorted(pool, key=_key_p(weights)) if id(r) not in used][:k]
            out += take
            used |= {id(r) for r in take}
        return out + [r for r in sorted(rows, key=_key_p(weights)) if id(r) not in used]

    def live_order(rows, share=0.10):
        """Lane demand first, a deterministic draw every 1/share slots, else global P."""
        ranked = sorted(rows, key=_key_p(weights))
        drawn = sorted(rows, key=lambda u: LS.hrand(f"audit:{u['unit']}"))
        lane = [r for r in ranked if r["lane"]]
        out: list[dict] = list(lane)
        used: set[int] = {id(r) for r in lane}
        stride = max(2, int(round(1.0 / share)))
        di = 0
        for i in range(len(rows)):
            if i % stride == stride - 1:
                while di < len(drawn) and id(drawn[di]) in used:
                    di += 1
                if di < len(drawn):
                    out.append(drawn[di])
                    used.add(id(drawn[di]))
                    di += 1
                    continue
            j = i
            while j < len(ranked) and id(ranked[j]) in used:
                j += 1
            if j < len(ranked):
                out.append(ranked[j])
                used.add(id(ranked[j]))
        return out

    plain = sorted(hold, key=_key_p(weights))
    mixed = quota_order(hold)
    live = live_order(hold)
    out = {"cpu_to_4k": {"quota_70_20_10": _cost_at(mixed, 4096),
                         "global_p": _cost_at(plain, 4096),
                         "lane_explore_policy": _cost_at(live, 4096)},
           "capture": {}}
    for b in (3600, 7200, 16000, 32000):
        out["capture"][str(b)] = {
            name: {"installs": _capture(order, b)[0], "bytes": _capture(order, b)[1]}
            for name, order in (("quota_70_20_10", mixed), ("global_p", plain),
                                ("lane_explore_policy", live))}
    return out


def check_orderings(hold: list[dict], weights: dict, reward: dict) -> dict:
    """Every candidate ordering on the same population, same currency."""
    ok = [r for r in hold if r["y"]]
    mean_bytes = statistics.mean([r["text_size"] for r in ok]) if ok else 512.0
    by_band = {}
    for b in reward.get("bands") or []:
        by_band[b["band"]] = b["mean"]

    def ebytes(size):
        key = min(size // 256 * 256, 2048)
        return by_band.get(key, mean_bytes) if by_band else mean_bytes

    def explore_order(rows, share=0.10):
        """Global p order with a deterministic exploration draw in every 1/share slots.

        The shipped loop reserves a slice for exploration; this is that rule without the
        TU quota, measured in the same currency so the two can be compared directly.
        """
        ranked = sorted(rows, key=_key_p(weights))
        drawn = sorted(rows, key=lambda u: LS.hrand(f"audit:{u['unit']}"))
        out = []
        used: set[int] = set()
        stride = max(2, int(round(1.0 / share)))
        di = 0
        for i in range(len(rows)):
            if i % stride == stride - 1:
                while di < len(drawn) and id(drawn[di]) in used:
                    di += 1
                if di < len(drawn):
                    out.append(drawn[di])
                    used.add(id(drawn[di]))
                    di += 1
                    continue
            j = i
            while j < len(ranked) and id(ranked[j]) in used:
                j += 1
            if j < len(ranked):
                out.append(ranked[j])
                used.add(id(ranked[j]))
        return out + [r for r in ranked if id(r) not in used]

    arms = {
        "p": _key_p(weights),
        "p_explore10": lambda u: (0.0, u["unit"]),
        "p_over_cost": lambda u: (-round(LS.score(u, weights)
                                         / LS.cost_est(u["text_size"]), 9), u["unit"]),
        "ev": _key_ev(weights),
        "p_times_ebytes_over_cost": lambda u: (
            -round(LS.score(u, weights) * ebytes(u["text_size"])
                   / LS.cost_est(u["text_size"]), 9), u["unit"]),
        "size_asc": _key_size,
        "incumbent": _key_incumbent,
        "oracle": lambda u: (-float(u["y"]), max(1.0, float(u["cost_s"] or 1.0)),
                             u["unit"]),
    }
    out = {}
    for name, key in arms.items():
        order = explore_order(hold) if name == "p_explore10" else sorted(hold, key=key)
        out[name] = {
            "cpu_to_1_install": _cost_at(order, 1, "install"),
            "cpu_to_5_installs": _cost_at(order, 5, "install"),
            "cpu_to_1024B": _cost_at(order, 1024),
            "cpu_to_4096B": _cost_at(order, 4096),
            "cpu_to_16384B": _cost_at(order, 16384),
            "capture": {str(b): {"installs": _capture(order, b)[0],
                                 "bytes": _capture(order, b)[1]}
                        for b in (600, 1800, 3600, 7200, 16000, 32000)},
        }
    return out


def check_model_family(train: list[dict], hold: list[dict]) -> dict:
    """Is a better model class available at this sample size?

    Two families are compared on the loop's own currency (cost-to-bytes and capture), not
    on AUC alone:

      * logistic, swept over L2 and over feature subsets.  A 19-parameter model on ~95
        training events is already at the edge, so the honest way to improve it is to
        regularise harder or drop dead columns, not to add capacity.
      * gradient-boosted trees (`loop_model`), whose whole point is to learn interactions
        the additive model cannot express.

    If boosting wins here it is wired into the loop; if it loses, that is the answer and
    the loop stays linear.  Both outcomes are recorded with their numbers.
    """
    dead = {"lane_demand", "tu_near", "n_classes", "stagnation"}
    compact = {"bias", "log_text_size", "best_seq", "best_multiset_equal", "near_hi",
               "seq_mult_me", "log_attempts", "last_delta", "log_days", "solved"}
    out: dict = {"variants": {}}

    def evaluate(name, weights):
        pairs = [(LS.score(r, weights), r["y"]) for r in hold]
        order = sorted(hold, key=lambda r: (-round(LS.score(r, weights), 12), r["unit"]))
        out["variants"][name] = {
            "auc": round(_auc(pairs), 4),
            "logloss": round(_logloss(pairs), 6),
            "ece": round(_ece(pairs), 5),
            "cpu_to_4k": _cost_at(order, 4096),
            "capture_7200": _capture(order, 7200),
            "capture_16000": _capture(order, 16000),
        }

    for l2 in (0.005, 0.02, 0.08, 0.3):
        w = fit_fast(train, l2=l2)
        evaluate(f"logistic_l2_{l2}", w)
        w2 = {k: v for k, v in w.items() if k not in dead}
        evaluate(f"logistic_l2_{l2}_no_dead", w2)
        w3 = {k: v for k, v in w.items() if k in compact}
        evaluate(f"logistic_l2_{l2}_compact", w3)
    try:
        import loop_model as LM  # noqa: PLC0415
        for trees, depth, npp, extra in ((30, 2, 6, False), (60, 2, 10, True)):
            model = LM.fit(train, trees=trees, depth=depth, lr=0.05,
                           neg_per_pos=npp, extra=extra)
            pairs = [(LM.predict(model, r), r["y"]) for r in hold]
            order = sorted(hold, key=lambda r: (-round(LM.predict(model, r), 12),
                                                r["unit"]))
            out["variants"][f"gbm_t{trees}_d{depth}_x{int(extra)}"] = {
                "auc": round(LM.auc(pairs), 4),
                "logloss": round(LM._logloss([p for p, _ in pairs],
                                             [float(y) for _, y in pairs]), 6),
                "ece": round(LM.ece(pairs), 5),
                "cpu_to_4k": _cost_at(order, 4096),
                "capture_7200": _capture(order, 7200),
                "capture_16000": _capture(order, 16000),
            }
    except Exception as exc:  # noqa: BLE001 - the audit must still run
        out["gbm_error"] = f"{type(exc).__name__}: {exc}"
    best = min((v for v in out["variants"].values() if v["cpu_to_4k"]),
               key=lambda v: v["cpu_to_4k"], default=None)
    out["best_by_cpu_to_4k"] = next(
        (k for k, v in out["variants"].items() if v is best), None)
    return out


def _auc(pairs: list[tuple]) -> float:
    """Rank AUC with ties half-credited."""
    ordered = sorted(pairs, key=lambda x: x[0])
    ranks = [0.0] * len(ordered)
    i = 0
    while i < len(ordered):
        j = i
        while j + 1 < len(ordered) and ordered[j + 1][0] == ordered[i][0]:
            j += 1
        for k in range(i, j + 1):
            ranks[k] = (i + j) / 2.0 + 1.0
        i = j + 1
    pos = sum(1 for _, y in ordered if y)
    neg = len(ordered) - pos
    if not pos or not neg:
        return 0.5
    return (sum(ranks[k] for k in range(len(ordered)) if ordered[k][1])
            - pos * (pos + 1) / 2.0) / (pos * neg)


def _logloss(pairs: list[tuple]) -> float:
    return -sum(y * math.log(max(1e-12, p)) + (1 - y) * math.log(max(1e-12, 1 - p))
                for p, y in pairs) / max(1, len(pairs))


def _ece(pairs: list[tuple], bins: int = 10) -> float:
    ordered = sorted(pairs, key=lambda x: x[0])
    n = len(ordered)
    q = max(1, n // bins)
    err = 0.0
    for i in range(bins):
        chunk = ordered[i * q:(i + 1) * q] if i < bins - 1 else ordered[(bins - 1) * q:]
        if not chunk:
            continue
        p = sum(c[0] for c in chunk) / len(chunk)
        y = sum(c[1] for c in chunk) / len(chunk)
        err += abs(p - y) * len(chunk)
    return err / max(1, n)


def check_bootstrap(hold: list[dict], weights: dict, mark: int = 4096,
                    reps: int = 200, seed: int = 11) -> dict:
    """Cluster bootstrap over units: the only honest interval at 56 events."""
    by_unit: dict[str, list] = collections.defaultdict(list)
    for row in hold:
        by_unit[row["unit"]].append(row)
    units = list(by_unit)
    rng = random.Random(seed)
    ratios = []
    for _ in range(reps):
        sample: list = []
        for _ in range(len(units)):
            sample.extend(by_unit[rng.choice(units)])
        a = _cost_at(sorted(sample, key=_key_p(weights)), mark)
        b = _cost_at(sorted(sample, key=_key_size), mark)
        if a and b:
            ratios.append(a / b)
    ratios.sort()
    pick = lambda q: round(ratios[min(len(ratios) - 1, int(q * len(ratios)))], 3)
    return {"n": len(ratios), "median": pick(0.5) if ratios else None,
            "p05": pick(0.05) if ratios else None,
            "p95": pick(0.95) if ratios else None, "mark": mark, "reps": reps}


def _store(con, report: dict, ts: float | None = None) -> int:
    now = ts or time.time()
    n = 0
    rows = []

    def add(bucket, value, note=""):
        rows.append((now, AUDIT_STUDY, "smart_loop", bucket, 0, 0, now, 0.0,
                     float(value or 0.0), str(note)[:400]))

    for name, arm in (report.get("orderings") or {}).items():
        for metric in ("cpu_to_4096B", "cpu_to_16384B", "cpu_to_1_install"):
            if arm.get(metric) is not None:
                add(f"{name}:{metric}", arm[metric])
    for line in report.get("stability") or []:
        if line.get("ratio") is not None:
            add(f"stability:{line['day']}", line["ratio"],
                f"policy/size cost-to-4KB on {line['day']}, {line['installs']} installs")
    elig = report.get("eligibility") or {}
    if elig.get("open_recall") is not None:
        add("eligibility:open_recall", elig["open_recall"],
            f"parking gate keeps {elig['open_installs']} of {elig['installs']} installs")
    cal = report.get("calibration") or {}
    if cal.get("ece") is not None:
        add("calibration:ece", cal["ece"])
    cost = report.get("cost_model") or {}
    if cost.get("r2") is not None:
        add("cost_model:r2", cost["r2"])
    fam = report.get("model_family") or {}
    for name, v in (fam.get("variants") or {}).items():
        if v.get("cpu_to_4k"):
            add(f"model:{name}:cpu_to_4k", v["cpu_to_4k"],
                f"auc={v.get('auc')} logloss={v.get('logloss')} ece={v.get('ece')}")
    boot = report.get("bootstrap") or {}
    for k in ("median", "p05", "p95"):
        if boot.get(k) is not None:
            add(f"bootstrap:{k}", boot[k])
    sl = report.get("slice_split") or {}
    c4 = sl.get("cpu_to_4k") or {}
    if c4.get("global_p"):
        for name in ("quota_70_20_10", "lane_explore_policy"):
            if c4.get(name):
                add(f"allocation:{name}_over_global_p", c4[name] / c4["global_p"],
                    "cost-to-4KB relative to one global P(install) order")
    con.executemany(
        "INSERT INTO loop_backtest(ts, study, scope, bucket, n, installs, units, cpu_s, "
        "value, note) VALUES (?,?,?,?,?,?,?,?,?,?)", rows)
    con.commit()
    return len(rows)


# ------------------------------------------------------------------ entry

def audit(days: float = 30.0, hold: float = 2.0, reps: int = 200,
          rebuild: bool = False) -> dict:
    con = LS.connect()
    try:
        rows = _frame(con, days, rebuild=rebuild)
        now = max(r["ts"] for r in rows)
        cut = now - min(hold, days - 0.05) * 86400
        train = [r for r in rows if r["ts"] < cut]
        hold_rows = [r for r in rows if r["ts"] >= cut]
        weights = LS.load_weights(con, LS.DEFAULT_POLICY)
        return {
            "window_days": days, "hold_days": hold,
            "rows": len(rows), "train": len(train), "holdout": len(hold_rows),
            "holdout_installs": sum(r["y"] for r in hold_rows),
            "holdout_fresh_bytes": sum(r["text_size"] for r in hold_rows if r["y"]),
            "policy": LS.DEFAULT_POLICY,
            "policy_version": LS.policy_version(LS.DEFAULT_POLICY, weights),
            "cost_model": check_cost_model(con, rows),
            "reward_model": check_reward_model(rows),
            "eligibility": check_eligibility(hold_rows),
            "calibration": check_calibration(hold_rows, weights),
            "stability": check_stability(rows),
            "slice_split": check_slice_split(hold_rows, weights),
            "orderings": check_orderings(hold_rows, weights, check_reward_model(rows)),
            "bootstrap": check_bootstrap(hold_rows, weights, reps=reps),
            "model_family": check_model_family(train, hold_rows),
        }
    finally:
        con.close()


def _self_test() -> int:
    ok = True

    def check(name, cond, detail=""):
        nonlocal ok
        if not cond:
            ok = False
            print(json.dumps({"self_test": name, "ok": False, "detail": detail}))

    # The gate mirror must agree with loop_state's live parking rule.
    row = {"best_size_equal": 1, "best_multiset_equal": 1, "best_installable": 1,
           "attempts_since_gain": 0, "lane": "", "unacc": 3}
    check("gate_already_solved", _gate_verdict(row) == "already-solved",
          _gate_verdict(row))
    row2 = dict(row, best_multiset_equal=0, attempts_since_gain=5,
                best_installable=0)
    check("gate_stagnation_is_open", _gate_verdict(row2) == "open", _gate_verdict(row2))
    row3 = dict(row, best_multiset_equal=0, attempts_since_gain=1, unacc=0,
                best_installable=0)
    check("gate_no_new_body_is_open", _gate_verdict(row3) == "open", _gate_verdict(row3))

    # Cost/capture must use the same currency as the metric.
    mk = lambda y, c, b=512: {"y": y, "cost_s": c, "text_size": b, "unit": "u",
                              "ts": 0.0}
    order = [mk(0, 10), mk(1, 20, 600), mk(0, 10)]
    check("cost_at_bytes", _cost_at(order, 512) == 30.0, str(_cost_at(order, 512)))
    check("capture_budget", _capture(order, 15) == (0, 0), str(_capture(order, 15)))
    check("capture_hits", _capture(order, 35) == (1, 600), str(_capture(order, 35)))

    check("frame_cache_path_is_project",
          str(FRAME).startswith(str(ROOT)), str(FRAME))
    print(json.dumps({"self_test": "audit_smart_loop", "ok": ok}))
    return 0 if ok else 1


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--all", action="store_true", help="run every check")
    ap.add_argument("--days", type=float, default=30.0)
    ap.add_argument("--hold", type=float, default=2.0)
    ap.add_argument("--reps", type=int, default=200)
    ap.add_argument("--rebuild", action="store_true", help="rebuild the cached frame")
    ap.add_argument("--apply", action="store_true", help="store the numbers")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        return _self_test()
    if not a.all:
        ap.print_help()
        return 2
    report = audit(a.days, a.hold, a.reps, a.rebuild)
    if a.apply:
        con = LS.connect()
        try:
            report["stored"] = _store(con, report)
        finally:
            con.close()
    print(json.dumps(report, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
