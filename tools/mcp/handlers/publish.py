#!/usr/bin/env python3
"""Persist a measured body so the factories and later lanes can use it.

Measurement tools returned the winning body's path and stopped: `experiment` wrote a
`candidate_try` row (only when given a wave) and `body_measure`, but never `w_cand_src` or
a finding.  The factory acquires bodies from `w_cand_src`, so a body found by an experiment
was invisible to the next sweep unless a lane happened to publish it.

This is the one publishing path for those tools: content-addressed body store, a candidate
row attributed to the measuring wave, a finding, and a stale mark on the unit's previous
candidate so the next factory pass re-measures the new body.
"""
from __future__ import annotations

import hashlib
import json
import time
from pathlib import Path

import paths


def _relative(path) -> str:
    p = Path(path)
    try:
        return str(p.resolve().relative_to(paths.ROOT))
    except (ValueError, OSError):
        return str(p)


def publish_measured_body(unit: str, text: str, *, row: dict, compiler: str | None,
                          flags, post: str = "", suffix: str = "", path: str | None = None,
                          wave: str, label: str, author: str,
                          previous: dict | None = None,
                          installable: bool | None = None,
                          source_kind: str = "experiment",
                          record_finding: bool = True) -> dict:
    """Store one measured body and tell the factory why it matters.

    Best effort: a persistence failure returns an `error` field and never fails the tool.
    """
    import db  # noqa: PLC0415
    import cand_store  # noqa: PLC0415

    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    full = f"{module}:{name}"
    text = text or ""
    if not text.strip():
        return {"published": False, "error": "empty body"}
    try:
        import faithful  # noqa: PLC0415
        asm_block = bool(faithful.find_asm(text))
    except Exception:  # noqa: BLE001 - a missing detector is not permission to publish
        asm_block = bool(__import__("re").search(r"^\s*(?:asm|__asm)\b", text,
                                                __import__("re").M))
    if asm_block:
        # No factory path may publish a transcribed asm block as a candidate.  Proven-asm
        # units are installed from their .s source by the orchestrator, not through the
        # body store; storing one here would hand the next sweep a body it must refuse.
        return {"published": False, "asm_block": True,
                "error": "inline asm block: not a factory body"}
    digest = hashlib.sha1(text.encode("utf-8", "replace")).hexdigest()
    exact = bool(row.get("installable")) if installable is None else bool(installable)
    suffix = suffix or Path(path or "x.c").suffix or ".c"
    rel = _relative(path) if path else ""
    now = time.time()
    out = {"published": False, "body": False, "candidate": False, "finding": False,
           "sha1": digest, "wave": wave}
    try:
        stored = cand_store.save(full, text, compiler=compiler or "", flags=flags or [],
                                 pct=float(row.get("pct") or row.get("folded_exact") or 0.0),
                                 module=module, suffix=suffix)
        out["body"] = bool(stored)
    except Exception as exc:  # noqa: BLE001 - persistence is best effort
        out["error"] = f"cand_store: {type(exc).__name__}: {exc}"[:300]
    con = None
    try:
        con = db.connect()
        db.ensure_schema(con)
        con.execute(
            "INSERT OR REPLACE INTO candidate("
            "wave, unit, module, name, unit_status, path, sha1, suffix, compiler, flags, "
            "post, built, size_equal, multiset_equal, seq_exact, folded_exact, "
            "positional_pct, residual_blocks, installable, not_installable, residual_json, "
            "residual_class, blocker, asm_block, tu_cluster, tu_members, tu_ready, "
            "next_lever, source_kind, trials, cost_s, stale, inputs_epoch, ts) "
            "VALUES (?,?,?,?,?,?,?,?,?,?,?,1,?,?,?,?,?,NULL,?,?,?,?,?,0,NULL,0,0,?,?,1,0,1,0,?)",
            (wave, full, module, name, (resolved.get("row") or {}).get("status") or "",
             rel, digest, suffix, compiler or "", json.dumps(flags or []), post,
             1 if row.get("size_equal") else 0,
             1 if row.get("multiset_equal") else 0,
             row.get("seq_exact"), row.get("folded_exact"), row.get("positional_pct"),
             1 if exact else 0, json.dumps(row.get("not_installable") or []),
             json.dumps(row.get("residual") or {}, default=str),
             row.get("residual_class") or "", "", "", f"{source_kind}:{label}", now))
        out["candidate"] = True
        con.execute(
            "INSERT OR REPLACE INTO candidate_wave(wave, started, finished, units, exact, "
            "installable, params_json) VALUES (?,?,?,?,?,?,?)",
            (wave, now, now, 1, 1 if exact else 0, 1 if exact else 0,
             json.dumps({"stage": source_kind, "label": label})))
        # Reopen the unit: the factory's freshness window would otherwise treat the wave
        # that produced this body as "already searched" and skip the improvement.
        con.execute(
            "UPDATE candidate SET stale=1 WHERE rowid=("
            "  SELECT rowid FROM candidate WHERE unit=? AND wave<>? "
            "  ORDER BY ts DESC LIMIT 1)", (full, wave))
        if record_finding:
            tuple_value = [row.get("size_equal"), row.get("multiset_equal"),
                           row.get("seq_exact"), row.get("folded_exact")]
            before = ([previous.get("size_equal"), previous.get("multiset_equal"),
                       previous.get("seq_exact"), previous.get("folded_exact")]
                      if previous else None)
            claim = (f"{source_kind.upper()} {'EXACT' if exact else 'IMPROVED'} {full}: "
                     f"{before} -> {tuple_value} via {label}")
            evidence = (f"body {rel or digest}; compiler {compiler or '?'}; "
                        f"flags {' '.join(flags or [])}; post {post or '(registered)'}; "
                        f"wave {wave}")
            con.execute(
                "INSERT INTO finding_unit(ts, module, unit, klass, off, topic, claim, "
                "evidence, confidence, recipe, source, wave, author) "
                "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                (now, module, name, "recipe", None, f"{full}-{source_kind}", claim,
                 evidence, "high" if exact else "medium",
                 " ".join([compiler or ""] + list(flags or [])).strip(), rel, wave, author))
            con.execute("INSERT INTO finding(ts, topic, claim, evidence, confidence) "
                        "VALUES (?,?,?,?,?)",
                        (now, f"{full}-{source_kind}", claim, evidence,
                         "high" if exact else "medium"))
            out["finding"] = True
        con.commit()
    except Exception as exc:  # noqa: BLE001 - the body is already saved; report the rest
        out["error"] = f"db: {type(exc).__name__}: {exc}"[:300]
    finally:
        if con is not None:
            try:
                con.close()
            except Exception:  # noqa: BLE001
                pass
    out["published"] = bool(out["body"] and out["candidate"])
    out["exact"] = exact
    return out
