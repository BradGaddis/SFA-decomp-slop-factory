#!/usr/bin/env python3
"""TU join workspace: rank joinable clusters, inspect one, verify a join, preview a merge.

WHY THIS EXISTS
---------------
`needs-tu` is 456 KB of open text that a lane can reconstruct and the drain will still
refuse, because the unit is one member of a translation unit that has not been joined.
The project already computed the plan -- `w_tujoin_residual` (464 TUs), `w_tujoin_plan`
(ranked by open members), `w_tujoin_tu_member` (8,177 rows), `tu_index`, `tu_edge` -- but no
MCP tool read any of it, so a lane could neither see the cluster it belongs to nor price
the join. Measured: the 464 plans cover 1,739,660 open bytes.

    python3 tools/tu_plan.py                       # top of the ranking
    python3 tools/tu_plan.py --cluster m4:fn_8_10770
    python3 tools/tu_plan.py --verify <manifest.json>
    python3 tools/tu_plan.py --join m4:fn_8_A,m4:fn_8_B --name tu_8_A

Read-only except `join --write`, which edits splits.txt and is byte-neutral by construction
(tu_join.join refuses when a non-member owns a byte inside the merged range).
"""
from __future__ import annotations

import argparse
import contextlib
import io
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"


def connect() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=60)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=60000")
    return con


def _json_list(value) -> list:
    try:
        data = json.loads(value or "[]")
    except (ValueError, TypeError):
        return []
    return data if isinstance(data, list) else []


def plan(limit: int = 20, module: str | None = None) -> dict:
    """Joinable clusters, cheapest first: few open members, small open text, real payoff."""
    con = connect()
    try:
        query = ("SELECT p.*, r.residual, r.pool_clean, r.note AS residual_note, "
                 "       r.foreign_whole, r.pool_entries "
                 "  FROM w_tujoin_plan p LEFT JOIN w_tujoin_residual r "
                 "    ON r.tu = p.cluster WHERE p.open_members > 0")
        params: list = []
        if module:
            query += " AND p.module = ?"
            params.append(module)
        total = con.execute("SELECT COUNT(*), COALESCE(SUM(open_bytes),0) FROM w_tujoin_plan "
                            "WHERE open_members > 0" + (" AND module=?" if module else ""),
                            params).fetchone()
        query += " ORDER BY p.open_members ASC, p.open_bytes DESC LIMIT ?"
        params.append(max(1, limit))
        rows = [dict(r) for r in con.execute(query, params)]
        for row in rows:
            row["contentious"] = bool(row.get("pool_edges") or row.get("jt_edges"))
            row["next"] = ("join + reconstruct one combined source; the cluster's pool is "
                           "shared" if row.get("pool_edges") else
                           "reconstruct the open members; no shared pool edge")
    finally:
        con.close()
    return {"clusters": len(rows), "total_clusters": total[0],
            "total_open_bytes": total[1], "plan": rows}


def cluster(name: str) -> dict:
    """One TU: members with status, its text range, edges, residual and the open bytes."""
    con = connect()
    try:
        residual = con.execute("SELECT * FROM w_tujoin_residual WHERE tu=?", (name,)).fetchone()
        planned = con.execute("SELECT * FROM w_tujoin_plan WHERE cluster=?", (name,)).fetchone()
        residual = dict(residual) if residual else None
        planned = dict(planned) if planned else None
        members = [dict(r) for r in con.execute(
            "SELECT member, status, bytes FROM w_tujoin_tu_member WHERE tu=? "
            "ORDER BY bytes DESC", (name,))]
        tu = con.execute("SELECT * FROM tu_cluster WHERE cluster=?", (name,)).fetchone()
        tu = dict(tu) if tu else None
        edges = [dict(r) for r in con.execute(
            "SELECT a, b, kind, symbol FROM tu_edge WHERE a=? OR b=? LIMIT 50",
            (name, name))]
        if not members:
            # `tu_cluster.units` is the authoritative member list when the plan's member
            # table has not been populated for this cluster.
            for unit in (_json_list(tu["units"]) if tu else []):
                m, _, stem = unit.partition(":")
                row = con.execute("SELECT status, text_size FROM unit WHERE module=? AND name=?",
                                  (m, stem)).fetchone()
                members.append({"member": unit, "status": row["status"] if row else "?",
                                "bytes": row["text_size"] if row else 0})
    finally:
        con.close()
    if residual is None and planned is None and tu is None:
        return {"cluster": name, "error": "not a known TU cluster"}
    open_members = [m for m in members if m["status"] != "matched"]
    info = residual or {}
    detail = {
        "cluster": name,
        "module": (planned or residual or tu or {}).get("module"),
        "members": len(members),
        "open_members": len(open_members),
        "open_bytes": sum(m["bytes"] or 0 for m in open_members),
        "member_list": members[:80],
        "text": ({"start": hex(tu["text_start"]), "end": hex(tu["text_end"]),
                  "bytes": tu["text_bytes"], "gaps": tu["gaps"],
                  "unmatched_bytes": tu["unmatched_bytes"]} if tu else None),
        "edges": edges,
        "residual": {k: info.get(k) for k in
                     ("residual", "pool_clean", "pool_entries", "foreign_whole", "note")
                     if info},
    }
    if not open_members:
        detail["next"] = "all members matched (or this cluster is already installed)"
    elif info.get("residual") == "pool_tiles":
        detail["next"] = ("one combined source reproduces the cluster's pool; write the TU "
                          "source and verify with w_tujoin_verify")
    elif info.get("residual") == "pool_foreign_ok":
        detail["next"] = ("the members reference pool literals they do not own; a join with "
                          "take_foreign claims those spans (byte-neutral)")
    else:
        detail["next"] = "reconstruct the open members and join the split block"
    return detail


def verify(manifest: str) -> dict:
    """Run the pre-submit check for a joined-TU manifest (the same four facts, per member)."""
    import w_tujoin_verify as V  # noqa: PLC0415

    path = Path(manifest)
    if not path.is_absolute():
        path = ROOT / path
    data = json.loads(path.read_text())
    rows = data if isinstance(data, list) else (data.get("units") or data.get("closed") or [])
    out = []
    for entry in rows:
        if not isinstance(entry, dict) or not entry.get("unit"):
            continue
        with contextlib.redirect_stdout(io.StringIO()):
            try:
                reasons = V.check(entry)
            except Exception as exc:  # noqa: BLE001
                reasons = [f"{type(exc).__name__}: {exc}"]
        out.append({"unit": entry["unit"], "ok": not reasons, "reasons": reasons[:4]})
    return {"manifest": str(path.relative_to(ROOT)) if ROOT in path.parents else str(path),
            "entries": len(out), "ok": all(r["ok"] for r in out), "results": out}


def join(units: list[str], name: str | None = None, write: bool = False,
         take_foreign: bool = False) -> dict:
    """Merge a cluster's split blocks. Preview by default; `write` edits splits.txt."""
    import tu_join as TJ  # noqa: PLC0415

    units = [u.strip() for u in units if u and u.strip()]
    if len(units) < 2:
        raise ValueError("a join needs at least two units")
    if name is None:
        module = units[0].partition(":")[0] or "main"
        name = "tu_" + units[0].rpartition(":")[2].lower()
        if module != "main":
            name = f"tu_{module}_{units[0].rpartition(':')[2]}"
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(buf):
        rc = TJ.join(units, name, write, take_foreign)
    return {"units": units, "name": name, "write": bool(write),
            "take_foreign": bool(take_foreign), "rc": rc, "ok": rc == 0,
            "log": buf.getvalue()[-4000:]}


def score(units: list[str], source: str, compiler: str, flags: list[str] | None = None) -> dict:
    """Compile one source for the whole cluster and report the per-member split."""
    import tu_join as TJ  # noqa: PLC0415

    path = Path(source)
    if not path.is_absolute():
        path = ROOT / path
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(buf):
        rc = TJ.score([u.strip() for u in units if u.strip()], path, compiler, flags or [])
    return {"units": units, "source": str(path.relative_to(ROOT)) if ROOT in path.parents
            else str(path), "rc": rc, "ok": rc == 0, "log": buf.getvalue()[-4000:]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=20)
    ap.add_argument("--module")
    ap.add_argument("--cluster")
    ap.add_argument("--verify")
    ap.add_argument("--join", nargs="+")
    ap.add_argument("--name")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--foreign", action="store_true")
    # The module docstring advertised --score but argparse never accepted it; a lane
    # followed the doc and got "unrecognized arguments". Accept both spellings of the member
    # list (`a,b` and `a b`) because the brief showed the comma form.
    ap.add_argument("--score", action="store_true")
    ap.add_argument("--units")
    ap.add_argument("--source")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", action="append")
    a = ap.parse_args(argv)
    def _units(raw):
        return [x for token in (raw or []) for x in token.split(",") if x]

    if a.score:
        units = _units(a.units.split(",") if a.units else a.join)
        if not units or not a.source or not a.compiler:
            ap.error("--score needs --units a,b --source FILE --compiler VER")
        flags = [t for group in (a.flags or []) for t in group.split()]
        out = score(units, a.source, a.compiler, flags)
    elif a.cluster:
        out = cluster(a.cluster)
    elif a.verify:
        out = verify(a.verify)
    elif a.join:
        out = join(_units(a.join), a.name, a.write, a.foreign)
    else:
        out = plan(a.limit, a.module)
    print(json.dumps(out, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
