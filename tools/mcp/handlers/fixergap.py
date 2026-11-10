#!/usr/bin/env python3
"""Rank the fixer gaps the factory is actually hitting.

WHY THIS EXISTS
---------------
`needs_new_fixer` is never set, so "which fixer do we need next?" was a judgement call. The
data is already there: every post stage records WHY it refused, and every unmatched unit's
latest candidate records the residual classes it still carries. This report joins them:

  * refusal clusters - normalised refusal reasons per fixer and per wave, with units;
  * near misses      - unmatched units with <= `near` differing blocks, the closest bodies a
                       post fixer could actually close;
  * class demand     - which residual classes those near misses carry, and whether the
                       project already has a lever for the class.

Read-only. No compiles.

    fixer_gaps(limit=20, days=7, near=5)
"""
from __future__ import annotations

import re
import sqlite3
import time

import paths

ROOT = paths.ROOT
_NUM = re.compile(r"0x[0-9A-Fa-f]+|-?\d+")


def _connect():
    import db  # noqa: PLC0415
    con = db.connect()
    con.row_factory = sqlite3.Row
    return con


def _normalise(reason: str) -> str:
    text = _NUM.sub("#", (reason or "").strip())
    text = re.sub(r"\s+", " ", text)
    return text[:140]


def _fixer_of(reason: str) -> str:
    match = re.match(r"^(w_[a-z0-9_]+?)(?:\.py)?:", reason or "")
    if match:
        return match.group(1).removesuffix(".py")
    match = re.match(r"^([a-z][a-z0-9_]+):", reason or "")
    return match.group(1) if match else "(chain)"


def fixer_gaps(limit: int = 20, days: float = 7.0, near: int = 5) -> dict:
    """Refusal clusters, near-miss bodies and residual-class demand, ranked."""
    cutoff = time.time() - max(0.1, float(days)) * 86400.0
    con = _connect()
    try:
        refusals = con.execute(
            "SELECT wave, unit, strategy, verdict, ts FROM candidate_try "
            "WHERE stage='post' AND ts >= ? AND COALESCE(verdict,'') != '' "
            "ORDER BY ts DESC LIMIT 20000", (cutoff,)).fetchall()
        latest = con.execute(
            "WITH latest AS (SELECT unit, MAX(ts) ts FROM candidate GROUP BY unit) "
            "SELECT c.unit, c.module, c.name, c.residual_blocks, c.seq_exact, "
            "       c.size_equal, c.multiset_equal, c.residual_class, c.blocker, c.path, "
            "       c.residual_json, c.ts "
            "FROM candidate c JOIN latest l ON l.unit=c.unit AND l.ts=c.ts "
            "JOIN unit u ON (u.module || ':' || u.name)=c.unit "
            "WHERE u.status != 'matched' AND c.residual_blocks IS NOT NULL "
            "  AND c.residual_blocks <= ? AND COALESCE(c.residual_class,'') != '' "
            "ORDER BY c.residual_blocks, c.seq_exact DESC", (max(0, int(near)),)).fetchall()
        status = {}
        for row in con.execute(
                "SELECT module, name, status FROM unit WHERE kind='code'"):
            status[f"{row['module']}:{row['name']}"] = row["status"]
    finally:
        con.close()

    clusters: dict[tuple[str, str], dict] = {}
    for row in refusals:
        fixer = _fixer_of(row["verdict"])
        reason = _normalise(row["verdict"])
        entry = clusters.setdefault((fixer, reason), {
            "fixer": fixer, "reason": reason, "refusals": 0, "units": set(),
            "waves": set(), "last_ts": 0.0})
        entry["refusals"] += 1
        entry["units"].add(row["unit"])
        entry["waves"].add(row["wave"])
        entry["last_ts"] = max(entry["last_ts"], row["ts"] or 0.0)
    ranked = []
    for entry in clusters.values():
        ranked.append({
            "fixer": entry["fixer"], "reason": entry["reason"],
            "refusals": entry["refusals"], "units": len(entry["units"]),
            "waves": len(entry["waves"]),
            "last_seen": entry["last_ts"],
        })
    ranked.sort(key=lambda r: (-r["refusals"], -r["units"]))

    by_fixer: dict[str, dict] = {}
    for row in ranked:
        entry = by_fixer.setdefault(row["fixer"], {
            "fixer": row["fixer"], "refusals": 0, "units": 0, "top_reasons": []})
        entry["refusals"] += row["refusals"]
        entry["units"] += row["units"]
        if len(entry["top_reasons"]) < 3:
            entry["top_reasons"].append({"reason": row["reason"],
                                         "refusals": row["refusals"]})
    fixers = sorted(by_fixer.values(), key=lambda r: -r["refusals"])

    # Residual classes name the SHAPE, not the instruction field; map them to the fixer
    # family that already exists so "no lever" means a real gap, not a vocabulary mismatch.
    class_lever = {
        "semantic": "insn_pair / frame_adopt", "missing-word": "ins_word / block_insert / "
        "fpr_save_pair", "extra-word": "del_word / del_dup_const / insdel_word",
        "displacement": "slot_perm / addr_form_pre / base_mat",
        "register-home": "reg_split / reg_copy", "color-conflict": "reg_copy",
        "reorder": "sched_swap / sched_move / word_move",
    }
    demand: dict[str, int] = {}
    near_misses = []
    for row in latest:
        classes = [c.strip() for c in (row["residual_class"] or "").split(",") if c.strip()]
        for cls in classes:
            demand[cls] = demand.get(cls, 0) + 1
        # Block count lies about distance: a 5-word stub and a 268-word body both align as
        # "one block". Count the differing words the residual JSON recorded, so the queue is
        # ordered by how close a post fixer could actually get.
        words = None
        try:
            import json  # noqa: PLC0415
            payload = json.loads((row["residual_json"] or "")[:4000] or "{}")
            counts = payload.get("classes") if isinstance(payload, dict) else None
            if isinstance(counts, dict):
                words = sum(int(v or 0) for v in counts.values())
            elif isinstance(counts, list):
                words = sum(int((c or {}).get("count") or 0) for c in counts
                            if isinstance(c, dict))
        except (TypeError, ValueError):
            words = None
        closeable = (words is not None and words <= 8) or (
            bool(row["size_equal"]) and words is not None and words <= 20)
        near_misses.append({
            "unit": row["unit"], "blocks": row["residual_blocks"],
            "words": words, "closeable": closeable,
            "seq": round(row["seq_exact"] or 0.0, 2),
            "size_equal": bool(row["size_equal"]),
            "multiset_equal": bool(row["multiset_equal"]),
            "classes": classes, "blocker": row["blocker"],
            "status": status.get(row["unit"]), "path": row["path"],
        })
    near_misses.sort(key=lambda r: (not r["closeable"], r["words"] or 10 ** 9,
                                    -r["seq"]))
    class_demand = [{"class": cls, "units": count,
                     "lever": class_lever.get(cls, "none yet")}
                    for cls, count in sorted(demand.items(), key=lambda kv: -kv[1])]
    no_lever = [c for c in class_demand if c["lever"] == "none yet"]
    return {
        "tool": "fixer_gaps",
        "summary": {
            "window_days": days, "fixers": len(fixers),
            "refusals": sum(r["refusals"] for r in fixers),
            "near_misses": len(near_misses),
            "closeable": sum(1 for r in near_misses if r["closeable"]),
            "classes_without_lever": len(no_lever),
        },
        "diagnostics": {
            "near_miss": f"unmatched units whose newest candidate has <= {near} residual blocks",
            "refusal_source": "candidate_try stage='post' verdict text, normalised",
            "caveat": ("a refusal cluster is where the chain stopped, not always where a new "
                       "fixer is needed; read it beside the near-miss classes"),
        },
        "fixers": fixers[:max(1, min(int(limit), 100))],
        "refusal_clusters": ranked[:max(1, min(int(limit) * 3, 200))],
        "near_misses": near_misses[:max(1, min(int(limit) * 3, 200))],
        "class_demand": class_demand,
        "classes_without_lever": no_lever,
        "next": ("build the fixer whose refusal cluster has the most units while a near-miss "
                 "unit carries the class it would close; a class with no lever is the "
                 "strongest signal of all" if fixers or near_misses else
                 "no post refusals or near misses in this window"),
    }
