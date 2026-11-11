#!/usr/bin/env python3
"""Twin/cascade closure: one body, many units.

Two independent forms of "finish once, install many" already exist in the database:

  * `twin_cluster` - retail `.text` is byte-identical, so `reuse_transplant` can rewrite a
    matched sibling's source for every open member (symbol names are the only delta).
  * `body_twin`   - several open units already carry the *same candidate body* modulo
    registers/constants, so one edit finishes the group.

`cascade_close` joins those with `sib_clone`/`sib_body` (retail window clusters) and returns
one ranked plan: which group to take, which member is the donor, which members are open, the
exact transplant/edit actions, and what is still blocking a member that belongs to no group.

It never installs and never builds the tree. `measure=true` spends at most ONE compile per
call (transplanting a single twin) and only when a unit was named.
"""
from __future__ import annotations

import json
import time

import paths

ROOT = paths.ROOT


def _con():
    import db  # noqa: PLC0415
    return db.connect()


def _rows(con, sql: str, args: tuple = ()) -> list[dict]:
    try:
        return [dict(r) for r in con.execute(sql, args)]
    except Exception:  # noqa: BLE001 - an absent table is not a cascade
        return []


def _statuses(con, units: list[str]) -> dict[str, dict]:
    out: dict[str, dict] = {}
    for unit in units:
        module, _, name = unit.partition(":")
        if not name:
            module, name = "main", unit
        row = con.execute("SELECT status, text_size, c_path, notes FROM unit "
                          "WHERE module=? AND name=?", (module, name)).fetchone()
        out[unit] = dict(row) if row else {"status": "unknown"}
    return out


def _current_body(con, unit: str) -> dict | None:
    row = con.execute(
        "SELECT wave, path, sha1, compiler, flags, post, size_equal, multiset_equal, "
        "seq_exact, folded_exact, blocker, installable, ts FROM candidate "
        "WHERE unit=? AND path IS NOT NULL AND path!='' ORDER BY ts DESC LIMIT 1",
        (unit,)).fetchone()
    return dict(row) if row else None


def _group(kind: str, key: str, members: list[str], con, extra: dict | None = None) -> dict:
    statuses = _statuses(con, members)
    open_members = [u for u, s in statuses.items() if s.get("status") != "matched"]
    matched = [u for u, s in statuses.items() if s.get("status") == "matched"]
    bodies = {u: _current_body(con, u) for u in open_members}
    donors = [u for u in matched if (statuses[u].get("c_path") or "")]
    if not donors:
        # A matched member without an installed source cannot donate; fall back to the
        # open member with the best stored tuple, which is still one body to finish.
        scored = [(u, b) for u, b in bodies.items() if b]
        scored.sort(key=lambda ub: (-(ub[1].get("size_equal") or 0),
                                    -(ub[1].get("seq_exact") or 0),
                                    -(ub[1].get("folded_exact") or 0)))
        donors = [scored[0][0]] if scored else []
    out = {
        "kind": kind, "key": key, "members": members,
        "statuses": {u: s.get("status") for u, s in statuses.items()},
        "open": open_members, "matched": matched, "donor": donors[0] if donors else None,
        "bodies": bodies, "bytes": (extra or {}).get("bytes"),
        "blocked_on": (extra or {}).get("blocked_on") or [],
    }
    out.update(extra or {})
    if donors:
        donor = donors[0]
        out["actions"] = []
        for unit in open_members:
            if unit == donor:
                continue
            if statuses[donor].get("status") == "matched":
                out["actions"].append({
                    "tool": "reuse_transplant",
                    "args": {"unit": unit, "from_unit": donor, "measure": False},
                    "why": (f"{unit} is a .text twin of matched {donor}; "
                            "substitute the symbols and measure"),
                    "expected_gain": 10, "cost": 1,
                })
            else:
                body = bodies.get(donor) or {}
                out["actions"].append({
                    "tool": "transfer_edit",
                    "args": {"to_unit": unit, "from_unit": donor,
                             "src": body.get("path")},
                    "why": (f"{unit} carries the same candidate body as {donor}; "
                            "one edit finishes both"),
                    "expected_gain": 5, "cost": 1,
                })
    return out


def _dedupe(groups: list[dict]) -> list[dict]:
    seen: set = set()
    out = []
    for group in groups:
        key = (group["kind"], tuple(sorted(group["members"])))
        if key in seen:
            continue
        seen.add(key)
        out.append(group)
    return out


def cascade_close(unit: str | None = None, limit: int = 20, measure: bool = False,
                  include_body_twin: bool = True) -> dict:
    """Rank the twin/cascade groups that one reconstruction would close.

    With `unit`, only groups that contain it. Without, every open group, largest first.
    `measure=true` transplants the named unit from its donor and reports the measured tuple;
    it refuses when no unit was named (a global plan must not spend compiles).
    """
    started = time.time()
    target = None
    if unit:
        resolved = paths.resolve_unit(unit)
        target = f"{resolved['module']}:{resolved['unit']}"
    diag: dict = {"errors": {}, "tables": {}, "compiled": 0}
    groups: list[dict] = []
    con = _con()
    try:
        # 1. Retail-exact twins: one source, symbol substitution only.
        if target:
            rows = _rows(con,
                         "SELECT cluster FROM twin_cluster WHERE unit=? GROUP BY cluster",
                         (target,))
            clusters = [r["cluster"] for r in rows]
        else:
            clusters = [r["cluster"] for r in _rows(
                con, "SELECT cluster FROM twin_cluster GROUP BY cluster "
                     "HAVING COUNT(*)>1 ORDER BY MAX(text_size) DESC")]
        for cluster in clusters:
            rows = _rows(con, "SELECT unit, text_size FROM twin_cluster WHERE cluster=?",
                         (cluster,))
            members = [r["unit"] for r in rows]
            if len(members) < 2:
                continue
            size = max((r.get("text_size") or 0) for r in rows)
            group = _group("retail-twin", cluster, members, con,
                           {"text_size": size, "bytes": size * len(members),
                            "blocked_on": ["one matched donor"]})
            if group.get("matched"):
                group["actions"] = [a for a in group.get("actions") or []
                                    if a["tool"] == "reuse_transplant"]
            elif group.get("donor"):
                # No installed donor among the twins: reconstruct ONE member and every
                # other member follows. This is still a cascade, just not a free one.
                group["actions"] = [{
                    "tool": "unit_triage", "args": {"unit": group["donor"]},
                    "why": (f"no matched member donates a body; reconstruct this one and "
                            f"{len(group['open']) - 1} twin(s) follow by transplant"),
                    "expected_gain": 10, "cost": 1,
                }]
                group["blocked_on"] = ["the first member's body"]
            else:
                group["actions"] = []
            groups.append(group)
        diag["tables"]["twin_cluster"] = len(clusters)

        # 2. Shared candidate bodies: one edit finishes the group.
        if include_body_twin and not target:
            try:
                import factory_ops  # noqa: PLC0415
                data = factory_ops.body_twin(limit=max(1, min(int(limit), 50)), hours=0)
                for i, pack in enumerate(data.get("groups") or []):
                    members = [u["unit"] for u in pack.get("units") or []]
                    if len(members) < 2:
                        continue
                    group = _group("body-twin", f"body-{i}", members, con,
                                   {"bytes": pack.get("bytes"),
                                    "blocked_on": ["one finished body"]})
                    group["actions"] = [a for a in group.get("actions") or []
                                        if a["tool"] == "transfer_edit"]
                    groups.append(group)
                diag["tables"]["body_twin"] = len(data.get("groups") or [])
            except Exception as exc:  # noqa: BLE001
                diag["errors"]["body_twin"] = f"{type(exc).__name__}: {exc}"[:240]
        elif include_body_twin and target:
            try:
                import factory_ops  # noqa: PLC0415
                data = factory_ops.body_twin(limit=200, hours=0)
                for i, pack in enumerate(data.get("groups") or []):
                    members = [u["unit"] for u in pack.get("units") or []]
                    if target in members:
                        group = _group("body-twin", f"body-{i}", members, con,
                                       {"bytes": pack.get("bytes"),
                                        "blocked_on": ["one finished body"]})
                        group["actions"] = [a for a in group.get("actions") or []
                                            if a["tool"] == "transfer_edit"]
                        groups.append(group)
                diag["tables"]["body_twin"] = len(data.get("groups") or [])
            except Exception as exc:  # noqa: BLE001
                diag["errors"]["body_twin"] = f"{type(exc).__name__}: {exc}"[:240]

        # 3. Retail window clusters with a matched template and open members.
        if target:
            rows = _rows(con, "SELECT * FROM sib_clone WHERE members LIKE ? "
                              "AND n_matched>0 AND n_open>0", (f'%"{target}"%',))
        else:
            rows = _rows(con, "SELECT * FROM sib_clone WHERE n_matched>0 AND n_open>0 "
                              "ORDER BY bytes_open DESC LIMIT 200")
        for row in rows[:max(1, min(int(limit), 50))]:
            members = json.loads(row.get("members") or "[]")
            template = row.get("template")
            if not template and row.get("matched"):
                matched = json.loads(row.get("matched") or "[]")
                template = matched[0] if matched else None
            if not template:
                continue
            group = _group("window-cluster", row.get("cluster") or "", members, con,
                           {"bytes": row.get("bytes_open") or row.get("bytes"),
                            "template": template,
                            "blocked_on": [f"a body derived from {template}"]})
            if template:
                group["actions"] = [{
                    "tool": "reuse_unit", "args": {"unit": template},
                    "why": (f"{len(group['open'])} open member(s) share retail windows with "
                            f"matched {template}; derive the body from its source"),
                    "expected_gain": 3, "cost": 0,
                }] + [a for a in group.get("actions") or [] if a["tool"] == "transfer_edit"]
            groups.append(group)
        diag["tables"]["sib_clone"] = len(rows)
    finally:
        con.close()

    groups = _dedupe(groups)
    if target:
        groups = [g for g in groups if target in g["members"]]
    groups.sort(key=lambda g: (-(g.get("bytes") or 0), -len(g.get("open") or [])))

    measured = None
    if measure:
        if not target:
            diag["errors"]["measure"] = ("measure=true needs unit=; a global plan must not "
                                         "spend compiles")
        else:
            for group in groups:
                donor = group.get("donor")
                if (donor and donor != target
                        and group["statuses"].get(donor) == "matched"):
                    try:
                        import reuse  # noqa: PLC0415
                        measured = reuse.transplant(target, from_unit=donor,
                                                    measure=True, write=True)
                        diag["compiled"] += 1 if measured.get("built") else 0
                    except Exception as exc:  # noqa: BLE001
                        diag["errors"]["transplant"] = f"{type(exc).__name__}: {exc}"[:300]
                    break
            if measured is None:
                diag["errors"]["measure"] = ("no matched donor for this unit; a body-twin "
                                             "plan is an edit, not a transplant")

    total_open = sum(len(g.get("open") or []) for g in groups)
    total_bytes = sum((g.get("bytes") or 0) for g in groups)
    return {
        "tool": "cascade_close", "unit": target,
        "summary": {"groups": len(groups), "open_units": total_open,
                    "bytes_in_cascade": total_bytes,
                    "retail_twins": sum(1 for g in groups if g["kind"] == "retail-twin"),
                    "body_twins": sum(1 for g in groups if g["kind"] == "body-twin"),
                    "measured": measured},
        "groups": groups[:max(1, min(int(limit), 50))],
        "measured": measured,
        "diagnostics": diag,
        "next": ("take groups[0].actions[0]; a retail twin is one transplant, a body twin "
                 "is one edit" if groups else
                 "no twin/cascade membership found for this unit; it is single-body work"),
    }
