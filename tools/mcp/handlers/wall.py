#!/usr/bin/env python3
"""Wall triage: replace free-text "potentially exhausted" with a cause and a lever.

111 open units carry a `wall` finding. Those findings are evidence-rich but unstructured:
one says the switch dispatch is a compiler-invariant, another says the frame is faked, a
third says the body is an unfaithful lift. `wall_triage(unit)` reads the same evidence and
returns a ranked cause list, each with the table that proves it and the tool that could
still move it. `wall_triage()` groups every open wall unit the same way, so the orchestrator
can see which levers cover the most bytes instead of reading 111 claims.

A unit is never called dead. A wall with no lever behind it is `needs-evidence`, and only a
unit that is both leverless and explicitly recorded as exhausted is `potentially exhausted`.
"""
from __future__ import annotations

import re
import time

import paths

ROOT = paths.ROOT
_LEVERS = {
    "switch": {"tool": "jumptable_adopt", "fixer": "dispatch_tree",
               "why": "the dispatch table is the blocker; plan the table adoption"},
    "paired-single": {"tool": "psq_author", "fixer": "fpr_save_pair",
                      "why": "retail uses paired-single; author or pair the FPR work"},
    "frame": {"tool": "post_chain", "fixer": "frame_adopt",
              "why": "the frame size/save area is the measured residual"},
    "signature": {"tool": "signature_pack", "fixer": "",
                  "why": "the callee arity/signature is the measured residual"},
    "extab": {"tool": "linkage_advice", "fixer": "extab_len",
              "why": "exception tables / linkage decide the object shape"},
    "pool": {"tool": "pool_adopt", "fixer": "pool_sym",
             "why": "a compiler-private literal pool needs the retail name"},
    "schedule": {"tool": "sched_block_move", "fixer": "sched_move",
                 "why": "retail keeps a block together that the candidate splits"},
    "register": {"tool": "post_chain", "fixer": "reg_split",
                 "why": "the residual is register colouring"},
    "no-body": {"tool": "unit_triage", "fixer": "",
                "why": "no body compiles; triage the unit before searching"},
    "source-shape": {"tool": "unit_triage", "fixer": "",
                     "why": "the recorded claim says the lift's source shape is wrong"},
    "recipe": {"tool": "recipe_solve", "fixer": "",
               "why": "the compiler/flags are not settled"},
    "unknown": {},
}
_KW = {
    "switch": r"\bswitch\b|\bjump ?table\b|\bdispatch\b",
    "paired-single": r"paired[- ]single|\bpsq|ps_mul|ps_add|psq_l|psq_st",
    "frame": r"\bframe\b|\bstwu\b|\bsave area\b|\bsaved FPR",
    "signature": r"\barity\b|\bsignature\b|\bparameter|\bargument register",
    "extab": r"\bextab\b|\bexception table|\bCpp_exceptions\b",
    "pool": r"\bpool\b|@\d+|\bsdata2\b",
    "schedule": r"\bschedul|\bhoist|\bword order|\bstatement order|\bsched_",
    "register": r"register[- ]home|color[- ]conflict|colouring|\breg_split\b",
    "no-body": r"no[- ]compiling[- ]body|does not compile|unfaithful lift",
    "source-shape": r"source shape|reconstruct|not closable from the body|fake[sd]? a ",
    "recipe": r"compiler[- ]version|\bflags\b|\brecipe\b|\bGC/\d",
}


def _resolve(unit: str):
    resolved = paths.resolve_unit(unit)
    return resolved["module"], resolved["unit"], f"{resolved['module']}:{resolved['unit']}"


def _first(con, sql: str, args: tuple) -> dict | None:
    try:
        row = con.execute(sql, args).fetchone()
        return dict(row) if row else None
    except Exception:  # noqa: BLE001
        return None


def _all(con, sql: str, args: tuple, limit: int = 12) -> list[dict]:
    try:
        return [dict(r) for r in con.execute(sql, args)][:limit]
    except Exception:  # noqa: BLE001
        return []


def _classify(evidence: dict, claims: str) -> str:
    for klass in ("switch", "paired-single", "extab", "pool", "signature", "frame",
                  "schedule", "register", "no-body", "source-shape", "recipe"):
        if evidence.get(klass):
            return klass
        if re.search(_KW[klass], claims, re.I):
            return klass
    return "unknown"


def _unit_evidence(con, full: str, module: str, name: str) -> dict:
    row = con.execute("SELECT status, text_size, c_path FROM unit "
                      "WHERE module=? AND name=?", (module, name)).fetchone()
    status = dict(row) if row else {}
    cand = _first(con, "SELECT * FROM candidate WHERE unit=? AND path IS NOT NULL "
                       "ORDER BY ts DESC LIMIT 1", (full,))
    findings = _all(con, "SELECT klass, claim, evidence, confidence, ts, source FROM "
                         "finding_unit WHERE (module||':'||unit)=? ORDER BY ts DESC LIMIT 40",
                    (full,), 40)
    measured = _first(con, "SELECT * FROM queue_measured WHERE (module||':'||unit)=? "
                           "ORDER BY ts DESC LIMIT 1", (full,))
    atlas = _first(con, "SELECT * FROM wall_atlas_unit WHERE module=? AND unit=? LIMIT 1",
                   (module, name))
    psq = _first(con, "SELECT psq, psq_save, ps_arith FROM psq_false_wall "
                      "WHERE module=? AND unit=?", (module, name))
    jt = _first(con, "SELECT klass, text_pct, note FROM jt_class "
                     "WHERE (module||':'||unit)=? ORDER BY ts DESC LIMIT 1", (full,))
    jt_lane = _first(con, "SELECT * FROM jt_lane WHERE unit=? ORDER BY ts DESC LIMIT 1",
                     (full,))
    pool = _first(con, "SELECT * FROM w_pool_family WHERE module=? AND unit=? LIMIT 1",
                  (module, name))
    pool_score = _first(con, "SELECT * FROM w_pool_score WHERE module=? AND unit=? "
                             "ORDER BY ts DESC LIMIT 1", (module, name))
    poolfam = _first(con, "SELECT klass, pct, detail FROM poolfam_class "
                          "WHERE module=? AND unit=? ORDER BY ts DESC LIMIT 1",
                     (module, name))
    extab = _first(con, "SELECT extab, text_size FROM cpp_unit WHERE module=? AND unit=?",
                   (module, name))
    sig = _first(con, "SELECT gpr, fpr, stack, varargs, ret FROM relift_sig "
                      "WHERE unit=? LIMIT 1", (full,))
    return {"unit_row": status, "candidate": cand, "findings": findings,
            "measured": measured, "atlas": atlas, "psq": psq, "jt": jt,
            "jt_lane": jt_lane, "pool": pool, "pool_score": pool_score,
            "poolfam": poolfam, "extab": extab, "signature": sig}


def wall_triage(unit: str | None = None, limit: int = 30, module: str | None = None,
                include_atlas: bool = False) -> dict:
    """Name the wall's cause and its lever for one unit, or group every open wall unit."""
    started = time.time()
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        if unit:
            mod, name, full = _resolve(unit)
            ev = _unit_evidence(con, full, mod, name)
            claims = " ".join((f.get("claim") or "") + " " + (f.get("evidence") or "")
                              for f in ev["findings"])
            causes = []
            for klass in ("switch", "paired-single", "extab", "pool", "signature", "frame",
                          "schedule", "register", "no-body", "source-shape", "recipe"):
                proof = None
                if klass == "switch" and (ev["jt"] or ev["jt_lane"]):
                    proof = {"table": "jt_class/jt_lane", **{k: v for k, v in
                                                             (ev["jt"] or {}).items()}}
                elif klass == "paired-single" and ev["psq"]:
                    proof = {"table": "psq_false_wall", **ev["psq"]}
                elif klass == "extab" and (ev["extab"] or {}).get("extab"):
                    proof = {"table": "cpp_unit", **ev["extab"]}
                elif klass == "pool" and (ev["pool"] or ev["pool_score"]):
                    proof = {"table": "w_pool_family/w_pool_score",
                             **(ev["pool"] or ev["pool_score"])}
                elif klass == "signature" and ev["signature"]:
                    proof = {"table": "relift_sig", **ev["signature"]}
                elif klass == "frame" and ev["poolfam"] and \
                        ev["poolfam"].get("klass") == "frame-size":
                    proof = {"table": "poolfam_class", **ev["poolfam"]}
                elif klass == "register":
                    residual = (ev["candidate"] or {}).get("residual_class") or ""
                    if "register" in residual or "color" in residual:
                        proof = {"table": "candidate", "residual_class": residual}
                elif klass == "no-body":
                    if not ev["candidate"] or (ev["atlas"] or {}).get("wall") == \
                            "no-compiling-body":
                        proof = {"table": "candidate/wall_atlas_unit",
                                 "has_candidate": bool(ev["candidate"])}
                if proof is None and re.search(_KW[klass], claims, re.I):
                    proof = {"table": "finding_unit", "claim": True}
                if proof is None:
                    continue
                lever = _LEVERS.get(klass) or {}
                causes.append({"class": klass, "proof": proof,
                               "lever": lever.get("tool"),
                               "fixer": lever.get("fixer"),
                               "why": lever.get("why")})
            # A named claim is evidence too, even when no table backs the class.
            if not causes:
                causes.append({"class": "unknown",
                               "proof": {"table": "none", "claim": bool(claims)},
                               "lever": None, "fixer": None,
                               "why": "no structured table and no keyword match"})
            exhausted = sum(1 for f in ev["findings"]
                            if re.search(r"potentially exhausted|exhausted", f.get("claim") or "",
                                         re.I))
            breakable = [c for c in causes if c.get("lever")]
            if breakable:
                verdict = "breakable"
            elif exhausted:
                verdict = "potentially exhausted"
            else:
                verdict = "needs-evidence"
            actions = []
            seen = set()
            for cause in breakable:
                tool = cause["lever"]
                if tool in seen:
                    continue
                seen.add(tool)
                args = {"unit": full}
                if tool == "post_chain" and cause.get("fixer"):
                    args["fixes"] = [cause["fixer"]]
                actions.append({
                    "tool": tool, "args": args,
                    "why": cause["why"], "expected_gain": 3, "cost": 1,
                })
            if not actions:
                actions.append({"tool": "unit_triage", "args": {"unit": full},
                                "why": "no lever is proven; re-triage before declaring a wall",
                                "expected_gain": 1, "cost": 1})
            return {
                "tool": "wall_triage", "mode": "unit", "unit": full,
                "summary": {"verdict": verdict, "causes": [c["class"] for c in causes],
                            "breakable": len(breakable), "exhausted_claims": exhausted,
                            "findings": len(ev["findings"]),
                            "status": (ev["unit_row"] or {}).get("status"),
                            "bytes": (ev["unit_row"] or {}).get("text_size"),
                            "tuple": ([ev["candidate"].get("size_equal"),
                                       ev["candidate"].get("multiset_equal"),
                                       ev["candidate"].get("seq_exact"),
                                       ev["candidate"].get("folded_exact")]
                                      if ev["candidate"] else None)},
                "causes": causes,
                "evidence": {"candidate": ev["candidate"], "atlas": ev["atlas"],
                             "measured": ev["measured"],
                             "findings": ev["findings"][:10]},
                "actions": actions,
                "diagnostics": {"elapsed_ms": round((time.time() - started) * 1000.0, 1)},
                "next": ("take actions[0]; it names the table that proves the cause"
                         if breakable else
                         "the wall has no proven lever; `needs-evidence` is not `dead`"),
            }

        # Global: join the wall census to the structured evidence tables once.
        where = ["u.status!='matched'"]
        args: list = []
        if module:
            where.append("w.module=?")
            args.append(module)
        join_wall = ("" if include_atlas else
                     "JOIN (SELECT DISTINCT module, unit FROM finding_unit "
                     "      WHERE klass='wall') wf "
                     "  ON wf.module=w.module AND wf.unit=w.unit ")
        rows = [dict(r) for r in con.execute(
            "SELECT w.module, w.unit, w.bytes, w.wall, w.wall_basis, w.note, "
            "       w.best_pct, w.measured, "
            "       p.psq, p.psq_save, p.ps_arith, "
            "       j.klass AS jt_klass, j.text_pct AS jt_pct, "
            "       c.residual_class, c.blocker, c.seq_exact, c.folded_exact, "
            "       pf.klass AS poolfam_klass, "
            "       e.extab AS extab "
            "FROM wall_atlas_unit w "
            + join_wall +
            "JOIN unit u ON u.module=w.module AND u.name=w.unit "
            "LEFT JOIN psq_false_wall p ON p.module=w.module AND p.unit=w.unit "
            "LEFT JOIN jt_class j ON j.unit=(w.module||':'||w.unit) "
            "LEFT JOIN candidate c ON c.unit=(w.module||':'||w.unit) "
            "LEFT JOIN poolfam_class pf ON pf.module=w.module AND pf.unit=w.unit "
            "LEFT JOIN cpp_unit e ON e.module=w.module AND e.unit=w.unit "
            "WHERE " + " AND ".join(where), args)]
        # Latest candidate per unit wins; the join can multiply rows.
        latest: dict[str, dict] = {}
        for row in rows:
            key = f"{row['module']}:{row['unit']}"
            if key not in latest or (row.get("seq_exact") or -1) > \
                    (latest[key].get("seq_exact") or -1):
                latest[key] = row
        groups: dict[str, dict] = {}
        for key, row in latest.items():
            claims = f"{row.get('note') or ''} {row.get('wall') or ''}"
            if row.get("psq"):
                klass = "paired-single"
            elif row.get("jt_klass"):
                klass = "switch"
            elif row.get("extab"):
                klass = "extab"
            elif row.get("poolfam_klass") == "frame-size":
                klass = "frame"
            elif row.get("residual_class") and "register" in row["residual_class"]:
                klass = "register"
            elif (row.get("wall") or "") == "no-compiling-body":
                klass = "no-body"
            elif re.search(_KW["pool"], claims, re.I):
                klass = "pool"
            elif re.search(_KW["signature"], claims, re.I):
                klass = "signature"
            elif re.search(_KW["schedule"], claims, re.I):
                klass = "schedule"
            elif re.search(_KW["source-shape"], claims, re.I):
                klass = "source-shape"
            elif re.search(_KW["recipe"], claims, re.I):
                klass = "recipe"
            else:
                klass = "unknown"
            group = groups.setdefault(klass, {
                "class": klass, "units": 0, "bytes": 0, "measured": 0,
                "examples": [], "lever": (_LEVERS.get(klass) or {}).get("tool"),
                "fixer": (_LEVERS.get(klass) or {}).get("fixer"),
                "why": (_LEVERS.get(klass) or {}).get("why"),
            })
            group["units"] += 1
            group["bytes"] += int(row.get("bytes") or 0)
            group["measured"] += int(row.get("measured") or 0)
            if len(group["examples"]) < 6:
                group["examples"].append(key)
        ordered = sorted(groups.values(), key=lambda g: (-g["bytes"], -g["units"]))
        covered = sum(g["bytes"] for g in ordered if g.get("lever"))
        total = sum(g["bytes"] for g in ordered)
        return {
            "tool": "wall_triage", "mode": "census",
            "summary": {"classes": len(ordered), "units": len(latest),
                        "bytes": total, "bytes_with_a_lever": covered,
                        "coverage_pct": round(100.0 * covered / total, 1) if total else 0.0,
                        "module": module},
            "groups": ordered[:max(1, min(int(limit), 60))],
            "diagnostics": {"elapsed_ms": round((time.time() - started) * 1000.0, 1)},
            "next": ("a class with a lever is work; a class without one is the next tool "
                     "to build, not a place to spend compiles"),
        }
    finally:
        con.close()
