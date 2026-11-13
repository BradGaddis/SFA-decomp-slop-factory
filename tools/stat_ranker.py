#!/usr/bin/env python3
"""Statistical ranker (C4): a small logistic prior over the ladder.

WHY
---
1.2M candidate_try rows with features and ~300 installs is enough for a tiny
logistic model to rank units better than the canonical order, even if it is never
trusted as an install oracle.  This tool trains it in pure Python (no sklearn
dependency) and stores the weights in `ranker_weight`.  `candidate_factory`
uses it with `--order model`.

The model is one more opinion: it never overrides the install predicate.
"""
from __future__ import annotations

import argparse
import json
import math
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """CREATE TABLE IF NOT EXISTS ranker_weight (
    feature TEXT PRIMARY KEY,
    weight  REAL NOT NULL DEFAULT 0,
    ts      REAL NOT NULL DEFAULT 0
);
"""


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


FEATURES = ["bias", "log_text_size", "best_seq", "best_size_equal",
            "log_trials", "n_strategies"]


def _features(con, unit: str) -> dict:
    text_size = 0
    try:
        r = con.execute("SELECT text_size FROM unit WHERE module||':'||name=?", (unit,)).fetchone()
        text_size = int(r["text_size"] or 0) if r else 0
    except sqlite3.Error:
        pass
    trials = 0
    best_seq = 0.0
    best_size_equal = 0
    try:
        r = con.execute(
            "SELECT COUNT(*) n, COALESCE(MAX(seq_exact),0) mx, "
            "COALESCE(MAX(size_equal),0) se FROM candidate_try WHERE unit=?",
            (unit,)).fetchone()
        trials = int(r["n"] or 0)
        best_seq = float(r["mx"] or 0.0)
        best_size_equal = int(r["se"] or 0)
    except sqlite3.Error:
        pass
    n_strat = 0
    try:
        n_strat = int(con.execute(
            "SELECT COUNT(DISTINCT strategy) FROM candidate_try WHERE unit=?",
            (unit,)).fetchone()[0] or 0)
    except sqlite3.Error:
        pass
    return {
        "bias": 1.0,
        "log_text_size": math.log1p(text_size),
        "best_seq": best_seq / 100.0,
        "best_size_equal": float(best_size_equal),
        "log_trials": math.log1p(trials),
        "n_strategies": float(n_strat),
    }


def train(con, epochs: int = 200, lr: float = 0.05) -> dict:
    # Build labeled examples: one per unit, label = 1 if any installable row.
    units = [r[0] for r in con.execute(
        "SELECT DISTINCT unit FROM candidate_try").fetchall()]
    X: list[list[float]] = []
    y: list[int] = []
    for u in units:
        f = _features(con, u)
        X.append([f[k] for k in FEATURES])
        lab = 0
        try:
            lab = 1 if con.execute(
                "SELECT 1 FROM candidate_try WHERE unit=? AND installable=1 LIMIT 1",
                (u,)).fetchone() else 0
        except sqlite3.Error:
            lab = 0
        y.append(lab)
    if not X:
        return {"trained": 0}
    # Standardize.
    means = [sum(row[i] for row in X) / len(X) for i in range(len(FEATURES))]
    stds = [math.sqrt(sum((row[i] - means[i]) ** 2 for row in X) / len(X)) or 1.0
            for i in range(len(FEATURES))]
    Xn = [[(row[i] - means[i]) / stds[i] for i in range(len(FEATURES))] for row in X]
    w = [0.0] * len(FEATURES)
    for _ in range(epochs):
        grad = [0.0] * len(FEATURES)
        for xi, yi in zip(Xn, y):
            z = sum(w[i] * xi[i] for i in range(len(FEATURES)))
            p = 1.0 / (1.0 + math.exp(-max(-30.0, min(30.0, z))))
            err = p - yi
            for i in range(len(FEATURES)):
                grad[i] += err * xi[i]
        for i in range(len(FEATURES)):
            w[i] -= lr * grad[i] / len(X)
    # Store unstandardized-ish: keep means/stds in bias? Simpler: store raw weights
    # and a (mean,std) sidecar in the first feature row. We store weights only; scoring
    # re-standardizes with the same population stats recomputed at score time.
    con.executescript(SCHEMA)
    con.execute("DELETE FROM ranker_weight")
    ts = time.time()
    for name, weight in zip(FEATURES, w):
        con.execute("INSERT OR REPLACE INTO ranker_weight(feature, weight, ts) VALUES (?,?,?)",
                    (name, weight, ts))
    # Store standardization params as pseudo-features for reproducibility.
    for i, name in enumerate(FEATURES):
        con.execute("INSERT OR REPLACE INTO ranker_weight(feature, weight, ts) VALUES (?,?,?)",
                    (f"_mean_{name}", means[i], ts))
        con.execute("INSERT OR REPLACE INTO ranker_weight(feature, weight, ts) VALUES (?,?,?)",
                    (f"_std_{name}", stds[i], ts))
    con.commit()
    # Accuracy on training set.
    correct = sum(
        1 for xi, yi in zip(Xn, y)
        if (1 if sum(w[i] * xi[i] for i in range(len(FEATURES))) >= 0 else 0) == yi)
    return {"trained": len(X), "positives": sum(y), "accuracy": round(correct / len(X), 4),
            "weights": dict(zip(FEATURES, [round(x, 4) for x in w]))}


def score(con, unit: str) -> float:
    w_map = {}
    try:
        for r in con.execute("SELECT feature, weight FROM ranker_weight"):
            w_map[r["feature"]] = r["weight"]
    except sqlite3.Error:
        return 0.0
    if not w_map:
        return 0.0
    f = _features(con, unit)
    z = 0.0
    for name in FEATURES:
        mean = w_map.get(f"_mean_{name}", 0.0)
        std = w_map.get(f"_std_{name}", 1.0) or 1.0
        z += w_map.get(name, 0.0) * ((f[name] - mean) / std)
    try:
        return 1.0 / (1.0 + math.exp(-max(-30.0, min(30.0, z))))
    except OverflowError:
        return 0.0


def _self_test() -> dict:
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript("""
    CREATE TABLE unit (module text, name text, text_size int);
    CREATE TABLE candidate_try (wave text, unit text, stage text, strategy text,
      src_sha1 text, built int, objective text, improved int, installable int,
      cost_s real, verdict text, ts real, epoch text, primary key (wave,unit,stage,strategy,src_sha1));
    """)
    # 5 small units, 2 of them installed
    for i in range(5):
        con.execute("INSERT INTO unit VALUES (?,?,?)", ("m", f"u{i}", 100 + i * 50))
    for i in range(5):
        for t in range(3):
            inst = 1 if i in (1, 3) else 0
            con.execute("INSERT INTO candidate_try VALUES (?,?,?,?,?,?,?,?,?,?,?,?,'')",
                        ("w", f"m:u{i}", "lift", "s", f"sh{i}{t}", 1, "[]", 0, inst, 0.1, "", 1.0))
    out = train(con)
    failures = []
    if out["trained"] != 5:
        failures.append(f"trained: {out}")
    s1 = score(con, "m:u1")
    s0 = score(con, "m:u0")
    if not (s1 > s0):
        failures.append(f"ranking wrong: u1={s1} u0={s0}")
    con.close()
    return {"self_test": "ok" if not failures else "fail", "failures": failures,
            "trained": out["trained"]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--train", action="store_true")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--epochs", type=int, default=200)
    a = ap.parse_args(argv)
    if a.self_test:
        print(__import__("json").dumps(_self_test()))
        return 0
    con = _connect()
    try:
        if a.train:
            t0 = __import__("time").time()
            out = train(con, epochs=a.epochs)
            out["scan_s"] = round(__import__("time").time() - t0, 2)
            print(__import__("json").dumps(out))
        if a.stats or not a.train:
            try:
                r = con.execute("SELECT COUNT(*) n FROM ranker_weight").fetchone()
                print(__import__("json").dumps(dict(r)))
            except sqlite3.Error as exc:
                print(__import__("json").dumps({"error": str(exc)}))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))