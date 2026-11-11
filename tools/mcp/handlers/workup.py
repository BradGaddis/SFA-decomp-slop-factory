#!/usr/bin/env python3
"""One call that assembles a unit's decision pack, so an agent stops walking ten tools.

WHY THIS EXISTS
---------------
The call ledger shows the same opening sequence for every unit:

    unit_functions -> unit_info/unit_brief -> artifact -> knowledge_screen -> unit_class
    -> unit_build_flags -> interp_table -> symbol_search -> unit_class_row
    -> unit_class_summary -> tu_members -> candidate_brief -> search_plan
    -> probe/body_sweep -> post_plan

Each step appears ~75-85 times. The agent then has to reconcile ten answers. `unit_workup`
answers the same questions in one envelope and, when asked, spends ONE compile to add the
piece map that turns the residual into editable lines.

WHAT IT COMPOSES
----------------
  identity   unit_info, unit_class, unit_build_flags, tu_members
  evidence   artifact, knowledge_screen
  candidate  candidate_brief (best body, tuple, residual classes, trail, plan)
  prior      unit_timeline, reuse.dead_end (what was already tried and what failed)
  claims     lane_claims for this unit (so a lane does not duplicate another lane's work)
  siblings   insn_glob(from_unit=...) against the indexed corpus (zero compiles)
  pieces     body_piece_map (ONE compile, only with measure=true)
  fixers     _CLASS_FIXERS -> CANONICAL_ORDER, the same plan post_plan would build, without
             a second compile

Every section is isolated: a failing sub-tool reports its error in `sections` instead of
failing the pack. Nothing here installs, builds the tree, or runs more than one compile.

Ranked `actions` name the exact tool call, why, expected gain and cost; the top ones are
recorded as tool_suggestion rows so the oracle can close them when a later measurement
improves the unit.
"""
from __future__ import annotations

import re
import time

import paths

ROOT = paths.ROOT
ALL_SECTIONS = ("identity", "evidence", "candidate", "prior", "claims", "siblings",
                "findings", "fixers", "actions", "pieces", "plan")
# `plan` is opt-in: search_plan walks every prior-work view (~10 s on this tree). The default
# pack is DB/index reads only, so an agent gets an answer in under a second.
DEFAULT_SECTIONS = ("identity", "evidence", "candidate", "prior", "claims", "siblings",
                    "findings", "fixers", "actions")


def _resolve(unit: str):
    from paths import resolve_unit  # noqa: PLC0415
    resolved = resolve_unit(unit)
    return resolved["module"], resolved["unit"], f"{resolved['module']}:{resolved['unit']}"


def _safe(sections: dict, name: str, fn) -> None:
    try:
        sections[name] = fn()
    except Exception as exc:  # noqa: BLE001 - one broken section must not break the pack
        sections[name] = {"error": f"{type(exc).__name__}: {exc}"[:300]}


def _class_list(candidate: dict | None) -> list[str]:
    raw = (candidate or {}).get("residual_class") or ""
    return [c.strip() for c in raw.split(",") if c.strip()]


def _focus_for(classes: list[str]) -> str | None:
    if {"register-home", "color-conflict"} & set(classes):
        return "register"
    if "displacement" in classes:
        return "immediate"
    if "branch" in classes:
        return "branch"
    if "semantic" in classes:
        return "opcode"
    return None


def _planned_fixers(classes: list[str]) -> list[str]:
    try:
        from handlers import protofast  # noqa: PLC0415
        wanted: list[str] = []
        for cls in classes:
            for fixer in protofast._CLASS_FIXERS.get(cls) or []:
                name = fixer.split()[0]
                if name not in wanted:
                    wanted.append(name)
        return [f for f in protofast.CANONICAL_ORDER if f in wanted]
    except Exception:  # noqa: BLE001
        return []


def _actions(candidate: dict | None, classes: list[str], fixers: list[str],
             pieces: dict | None, plan: dict | None, claim_state: dict | None,
             unit: str, limit: int, tried: set | None = None,
             status: str | None = None) -> list[dict]:
    path = (candidate or {}).get("path") or ""
    actions: list[dict] = []
    base = {"unit": unit}
    if status == "matched":
        # Nothing to do on a closed unit; naming a fixer or a piece edit here would spend
        # compiles and pollute the efficacy ledger.
        return []
    if path:
        base["src"] = path

    if (candidate or {}).get("installable"):
        actions.append({
            "tool": "installable_ready", "args": base,
            "why": "the stored body already passes the install predicate",
            "expected_gain": 10, "cost": 0,
        })
        if candidate.get("unit_status") == "matched":
            return actions[:max(1, min(int(limit), 20))]
    if status == "needs-tu" or (candidate or {}).get("blocker") == "tu":
        actions.append({
            "tool": "tu_members", "args": {"unit": unit},
            "why": "the split gives this unit a TU cluster; joining it changes what compiles",
            "expected_gain": 5, "cost": 0,
        })
    if (candidate or {}).get("blocker") == "compile":
        actions.append({
            "tool": "unit_triage", "args": {"unit": unit},
            "why": "the body does not compile; recipe/source triage precedes any fixer",
            "expected_gain": 3, "cost": 1,
        })
    if fixers:
        actions.append({
            "tool": "post_chain",
            "args": {**base, "fixes": fixers},
            "why": f"residual classes {classes[:3]} map to {len(fixers)} planned fixer(s)",
            "expected_gain": 4, "cost": 1,
        })
    if pieces and not pieces.get("error"):
        hot = (pieces.get("summary") or {}).get("hot_lines") or []
        piece_rows = [p for p in (pieces.get("diff") or {}).get("pieces") or []
                      if p.get("line") in hot[:2] and p.get("span")]
        for row in piece_rows:
            start, end = row["span"]
            actions.append({
                "tool": "piece_edit",
                # No replacement: the agent writes the statement. Supplying a placeholder
                # would delete or corrupt the span if it were executed verbatim.
                "args": {**base, "line": start, "end_line": end, "expand": False},
                "why": (f"line {row['line']} owns {row['residual']} residual word(s) "
                        f"({', '.join(sorted(row.get('classes') or {}))}); span "
                        f"{start}-{end}"),
                "expected_gain": row.get("residual") or 1, "cost": 1,
            })
            if row.get("role") == "body" and row.get("classes"):
                actions.append({
                    "tool": "piece_strategies",
                    "args": {**base, "line": start, "end_line": end, "budget": 8},
                    "why": "registered transforms confined to this statement",
                    "expected_gain": max(1, row.get("residual") or 1), "cost": 2,
                })
    # The prior-work plan already ranks fixer/strategy/recipe/transfer actions.
    kind_tool = {"fixer": "post_chain", "strategy": "permute_run"}
    tried = set(tried or ())
    for item in (plan or {}).get("actions") or []:
        tool = kind_tool.get(item.get("kind"))
        if not tool:
            continue
        name = item.get("name") or ""
        # Only register an executable action for a name the target tool really knows. The old
        # search_plan used "lift" as a strategy, which permute_run does not accept.
        if tool == "post_chain" and name not in (fixers or []) and name in tried:
            continue
        args = dict(base)
        if name:
            if tool == "post_chain":
                args["fixes"] = [name]
            else:
                args["strategies"] = [name]
        actions.append({
            "tool": tool, "args": args,
            "why": item.get("why") or f"{item.get('kind')} prior",
            "expected_gain": item.get("expected_gain") or 1,
            "cost": item.get("cost") or 1,
        })
    if not actions:
        actions.append({
            "tool": "unit_triage", "args": {"unit": unit},
            "why": ("no candidate body and no fixer plan: triage the unit before spending "
                    "compiles"),
            "expected_gain": 1, "cost": 1,
        })
    # Deduplicate by (tool, fixes/line) and rank by gain per compile, then gain.
    seen = set()
    ranked = []
    for action in actions:
        key = (action["tool"], str(action["args"].get("fixes")),
               action["args"].get("line"), action["args"].get("strategy"))
        if key in seen:
            continue
        seen.add(key)
        ranked.append(action)
    ranked.sort(key=lambda a: (-(a.get("expected_gain") or 0) / max(a.get("cost") or 1, 1),
                               -(a.get("expected_gain") or 0)))
    return ranked[:max(1, min(int(limit), 20))]


def unit_workup(unit: str, source: str | None = None, text: str | None = None,
                lane: str | None = None, claim: bool = False, measure: bool = False,
                include: list[str] | None = None, limit: int = 5) -> dict:
    """Assemble a unit's identity, evidence, candidate, prior work, claims, siblings, fixer
    plan and (optionally) piece map in ONE call; return ranked actions.

    `measure=true` spends exactly one compile on body_piece_map; without it the pack is pure
    DB/index reads. `lane`+`claim=true` takes the unit's lease first and refuses to duplicate
    a live holder's work.
    """
    started = time.time()
    module, name, full = _resolve(unit)
    wanted = [s for s in (include or DEFAULT_SECTIONS) if s in ALL_SECTIONS]
    if measure and "pieces" not in wanted:
        wanted.append("pieces")
    diag: dict = {"module": module, "name": name, "claimed": None, "measure": measure,
                  "compiled": 0, "errors": {}, "sections": wanted,
                  "note": "one compile at most (measure=true); no tree build, no install"}
    sections: dict = {}

    claim_state = None
    if lane and claim:
        try:
            from handlers.protofast import lane_claim  # noqa: PLC0415
            claim_state = lane_claim(units=[full], lane=lane)
            diag["claimed"] = {
                "lane": lane,
                "granted": full in (claim_state.get("granted") or []),
                "denied": full in (claim_state.get("denied") or []),
                "error": claim_state.get("error"),
            }
            if claim_state.get("error") or full in (claim_state.get("denied") or []):
                diag["errors"]["claim"] = (claim_state.get("error")
                                           or "denied: another live lane holds the unit")
                return {"tool": "unit_workup", "unit": full, "summary": {},
                        "sections": {}, "actions": [], "do_not": [],
                        "diagnostics": diag,
                        "next": "release the other lane or pick an open unit; this pack is "
                                "empty because the work would be duplicated"}
        except Exception as exc:  # noqa: BLE001
            diag["errors"]["claim"] = f"{type(exc).__name__}: {exc}"[:300]

    if "identity" in wanted:
        def identity():
            from handlers.units import unit_info, unit_build_flags  # noqa: PLC0415
            from handlers.lanes import unit_class  # noqa: PLC0415
            from handlers.census import tu_members  # noqa: PLC0415
            info = unit_info(unit)
            klass = unit_class(unit)
            try:
                flags = unit_build_flags(unit)
            except Exception as exc:  # noqa: BLE001
                flags = {"error": f"{type(exc).__name__}: {exc}"[:160]}
            try:
                tu = tu_members(unit)
            except Exception as exc:  # noqa: BLE001
                tu = {"error": f"{type(exc).__name__}: {exc}"[:160]}
            return {
                "status": (info.get("row") or {}).get("status"),
                "module": info.get("module"), "name": info.get("unit"),
                "text_bytes": info.get("text_bytes"), "data_bytes": info.get("data_bytes"),
                "extab": info.get("extab"), "retail": info.get("retail"),
                "asm_exists": info.get("asm_exists"),
                "magic_double": klass.get("magic_double"),
                "whole_tu_only": klass.get("whole_tu_only"),
                "build_flags": flags, "tu": tu,
            }
        _safe(sections, "identity", identity)

    if "evidence" in wanted:
        def evidence():
            from handlers.artifacts import artifact  # noqa: PLC0415
            from handlers.knowledge import knowledge_screen  # noqa: PLC0415
            return {"artifact": artifact(unit, kind="asm", limit=20),
                    "knowledge": knowledge_screen(unit)}
        _safe(sections, "evidence", evidence)

    if "candidate" in wanted:
        def candidate():
            # candidate_brief is the same shape, but it always calls search_plan (~10 s).
            # The pack answers in <1 s, so the plan is an opt-in section instead.
            import json  # noqa: PLC0415
            import db  # noqa: PLC0415
            con = db.connect()
            con.row_factory = __import__("sqlite3").Row
            try:
                row = con.execute(
                    "SELECT * FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 1",
                    (full,)).fetchone()
                if row is None:
                    return {"unit": full, "module": module, "name": name,
                            "candidate": None,
                            "next": ("no factory candidate yet: run candidate_factory for "
                                     "this unit, or use close_kit/unit_triage")}
                cand = dict(row)
                for key in ("not_installable", "residual_json", "flags"):
                    try:
                        cand[key] = json.loads(cand.get(key) or ("[]" if key != "flags"
                                                                else "[]"))
                    except (TypeError, ValueError):
                        pass
                trail = [dict(r) for r in con.execute(
                    "SELECT stage, strategy, built, objective, improved, installable, verdict, "
                    "ts FROM candidate_try WHERE wave=? AND unit=? ORDER BY ts, rowid LIMIT 20",
                    (cand["wave"], full))]
                for item in trail:
                    try:
                        item["objective"] = json.loads(item.get("objective") or "[]")
                    except (TypeError, ValueError):
                        pass
                frontier = con.execute(
                    "SELECT * FROM candidate_frontier WHERE wave=? AND unit=?",
                    (cand["wave"], full)).fetchone()
                unit_row = con.execute(
                    "SELECT * FROM unit WHERE module=? AND name=?",
                    (module, name)).fetchone()
                return {"unit": full, "module": module, "name": name,
                        "unit_row": dict(unit_row) if unit_row else None,
                        "candidate": cand, "trail": trail,
                        "frontier": dict(frontier) if frontier else None,
                        "plan": None,
                        "plan_note": "include=['plan'] for search_plan (~10 s)"}
            finally:
                con.close()
        _safe(sections, "candidate", candidate)

    if "prior" in wanted:
        def prior():
            from handlers.prior import unit_timeline  # noqa: PLC0415
            out = {"timeline": unit_timeline(full, limit=30)}
            try:
                import reuse  # noqa: PLC0415
                out["dead_ends"] = reuse.dead_end(full)
            except Exception as exc:  # noqa: BLE001
                out["dead_ends"] = {"error": f"{type(exc).__name__}: {exc}"[:200]}
            return out
        _safe(sections, "prior", prior)

    if "claims" in wanted:
        def claims():
            from handlers.protofast import lane_claims  # noqa: PLC0415
            data = lane_claims(None)
            mine = [c for c in data.get("claims") or [] if c.get("unit") == full]
            return {"live": [c for c in mine if c.get("verdict") == "live"],
                    "count": len(mine)}
        _safe(sections, "claims", claims)

    if "siblings" in wanted:
        def siblings():
            from handlers.glob import insn_glob  # noqa: PLC0415
            return insn_glob(from_unit=full, mode="block", limit=5, record=False)
        _safe(sections, "siblings", siblings)

    if "findings" in wanted:
        def findings():
            """What past waves already learned, and whether the candidate consumed it."""
            import db  # noqa: PLC0415
            con = db.connect()
            try:
                rows = [dict(r) for r in con.execute(
                    "SELECT ts, klass, off, topic, claim, evidence, confidence, recipe, "
                    "source, wave, author FROM finding_unit "
                    "WHERE (module||':'||unit)=? ORDER BY ts DESC LIMIT 12", (full,))]
                total = con.execute(
                    "SELECT COUNT(*) FROM finding_unit WHERE (module||':'||unit)=?",
                    (full,)).fetchone()[0]
                newest = rows[0]["ts"] if rows else None
                cand_ts = con.execute(
                    "SELECT MAX(ts) FROM candidate WHERE unit=?", (full,)).fetchone()[0]
                classes: dict[str, int] = {}
                for row in rows:
                    classes[row["klass"]] = classes.get(row["klass"], 0) + 1
                return {
                    "rows": rows, "count": total, "classes": classes,
                    "newest_ts": newest, "candidate_ts": cand_ts,
                    "unconsumed": bool(newest and (not cand_ts or newest > cand_ts)),
                    "note": ("a finding newer than the candidate is knowledge the factory "
                             "has not consumed"),
                }
            finally:
                con.close()
        _safe(sections, "findings", findings)

    candidate_row = (sections.get("candidate") or {}).get("candidate") or {}
    classes = _class_list(candidate_row)
    fixers = _planned_fixers(classes)
    status_now = ((sections.get("identity") or {}).get("status")
                  or candidate_row.get("unit_status"))

    if "plan" in wanted:
        def plan_section():
            from handlers.prior import search_plan  # noqa: PLC0415
            return search_plan(full, limit=8)
        _safe(sections, "plan", plan_section)

    if status_now == "matched":
        # A matched unit is not work: a planned post chain or piece edit here would spend
        # compiles on a closed unit and pollute the efficacy ledger.
        fixers = []

    pieces = None
    if "pieces" in wanted and measure and status_now != "matched":
        def pieces_section():
            from handlers.piece import body_piece_map  # noqa: PLC0415
            nonlocal pieces
            pieces = body_piece_map(unit, source=source or candidate_row.get("path"),
                                    text=text, focus=_focus_for(classes), feedback="none")
            diag["compiled"] += 1 if pieces.get("diagnostics", {}).get("compiled") else 0
            diag["cached"] = bool(pieces.get("diagnostics", {}).get("cached"))
            return pieces
        _safe(sections, "pieces", pieces_section)
        pieces = sections.get("pieces") if isinstance(sections.get("pieces"), dict) else None

    plan = sections.get("plan") if isinstance(sections.get("plan"), dict) else None
    tried = set(((sections.get("prior") or {}).get("dead_ends") or {}).get("fixers_tried")
                or [])
    actions = _actions(candidate_row, classes, fixers, pieces, plan, claim_state, full, limit,
                       tried, status_now)
    findings_section = sections.get("findings") if isinstance(sections.get("findings"),
                                                              dict) else {}
    if status_now != "matched" and findings_section.get("unconsumed"):
        newest = (findings_section.get("rows") or [{}])[0]
        klass = newest.get("klass") or ""
        lever = {
            "wall": "wall_triage", "recipe": "recipe_solve",
            "semantic": "unit_triage", "extab": "linkage_advice",
            "cascade": "cascade_close", "codegen": "psq_author",
            "prologue": "post_chain", "register-home": "post_chain",
            "missing-word": "post_chain", "extra-word": "post_chain",
            "displacement": "post_chain",
        }.get(klass, "unit_triage")
        args = {"unit": full}
        actions.insert(0, {
            "tool": lever, "args": args,
            "why": (f"a {klass or 'unit'} finding is newer than the candidate: "
                    f"{(newest.get('claim') or '')[:120]}"),
            "expected_gain": 6, "cost": 0 if lever != "unit_triage" else 1,
        })

    if "fixers" in wanted:
        sections["fixers"] = {
            "planned": fixers,
            "classes": classes,
            "post": ("post_chain {%s}" % ", ".join(fixers)) if fixers else "",
            "note": ("planned from the residual classes via the same map post_plan uses; "
                     "no compile spent"),
        }

    # Record the top actions so the oracle can close them when a measurement improves the unit.
    suggestions = []
    status = (sections.get("identity") or {}).get("status") \
        or (candidate_row.get("unit_status"))
    if actions and status != "matched":
        try:
            from handlers.efficacy import suggestion_add  # noqa: PLC0415
            for action in actions:
                made = suggestion_add(
                    "unit_workup", full, f"{action['tool']}:{action['why'][:60]}",
                    {"args": action["args"], "classes": classes},
                    expected_gain=action.get("expected_gain") or 1,
                    cost=action.get("cost") or 1)
                suggestions.append({"action": action["tool"],
                                    "suggestion_id": made.get("suggestion_id")})
        except Exception as exc:  # noqa: BLE001
            diag["errors"]["suggestions"] = f"{type(exc).__name__}: {exc}"[:200]

    do_not = []
    dead = (sections.get("prior") or {}).get("dead_ends") or {}
    if isinstance(dead, dict):
        for fixer in (dead.get("fixers_tried") or [])[:5]:
            do_not.append({"what": fixer, "why": "already run in a prior post for this unit"})
        for chain in (dead.get("post_chains_tried") or [])[:2]:
            do_not.append({"what": chain[:120], "why": "post chain already measured"})
    for row in (findings_section.get("rows") or []):
        claim = row.get("claim") or ""
        if re.search(r"\bdo not\b|\bnot closable\b|\bnot a source-order\b", claim, re.I):
            do_not.append({"what": claim[:160],
                           "why": f"recorded in a {row.get('klass')} finding"})
        if len(do_not) >= 8:
            break
    summary = {
        "status": status,
        "tuple": [candidate_row.get("size_equal"), candidate_row.get("multiset_equal"),
                  candidate_row.get("seq_exact"), candidate_row.get("folded_exact")]
        if candidate_row else None,
        "residual_classes": classes,
        "blocker": candidate_row.get("blocker"),
        "has_candidate": bool(candidate_row),
        "planned_fixers": fixers,
        "actions": len(actions),
        "measured": bool(pieces and not pieces.get("error")),
        "claim": diag.get("claimed"),
        "findings": findings_section.get("count"),
        "findings_current": not findings_section.get("unconsumed", True)
        if findings_section else None,
    }
    diag["elapsed_ms"] = round((time.time() - started) * 1000.0, 1)
    if status_now == "matched":
        next_text = "unit is matched; nothing to do"
    elif actions:
        next_text = "take actions[0]; each names its tool, args, evidence and cost"
    else:
        next_text = "no action applies; triage the unit before spending compiles"
    return {"tool": "unit_workup", "unit": full, "summary": summary,
            "sections": {k: v for k, v in sections.items() if k in wanted},
            "actions": actions, "do_not": do_not, "suggestions": suggestions,
            "diagnostics": diag, "next": next_text}
