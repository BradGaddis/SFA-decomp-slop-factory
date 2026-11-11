#!/usr/bin/env python3
"""Verdict refresh and verdict provenance.

The audit findings are blunt: 5,566 database rows present a verdict as current, but no
verdict row carries the tool, commit and input hash that produced it, and 22 units show
"atlas drift" - the staged source no longer scores what the atlas says it scores.

  verdict_refresh     re-checks a recorded verdict against the file and, only with
                      measure=true, against one compile of that file. It marks
                      source-changed / missing / atlas-drift / finding-newer and never
                      updates the candidate row itself.
  verdict_provenance  the durable side: a `verdict_provenance` table (tool, commit, input
                      sha1, recipe, tuple) and a read that says which rows are still backed
                      by the file on disk.

Neither tool builds the tree, installs, or writes source. measure=true spends one compile
per refreshed body and is capped by `limit`.
"""
from __future__ import annotations

import hashlib
import json
import subprocess
import time

import paths

ROOT = paths.ROOT
_REFRESH_DDL = (
    "CREATE TABLE IF NOT EXISTS verdict_refresh ("
    "ts REAL, unit TEXT, kind TEXT, recorded TEXT, measured TEXT, source TEXT, "
    "sha TEXT, tool TEXT, note TEXT)"
)
_PROV_DDL = (
    "CREATE TABLE IF NOT EXISTS verdict_provenance ("
    "ts REAL, unit TEXT, kind TEXT, tool TEXT, commit_sha TEXT, input_sha TEXT, "
    "compiler TEXT, flags TEXT, tuple TEXT, verdict TEXT, detail TEXT)"
)


def _con():
    import db  # noqa: PLC0415
    return db.connect()


def _ensure(con) -> None:
    con.execute(_REFRESH_DDL)
    con.execute(_PROV_DDL)
    con.execute("CREATE INDEX IF NOT EXISTS idx_verdict_prov_unit "
                "ON verdict_provenance(unit, ts)")
    con.commit()


def _resolve(unit: str):
    resolved = paths.resolve_unit(unit)
    return resolved["module"], resolved["unit"], f"{resolved['module']}:{resolved['unit']}"


def _tuple(row: dict | None) -> list | None:
    if not row:
        return None
    return [row.get("size_equal"), row.get("multiset_equal"),
            row.get("seq_exact"), row.get("folded_exact")]


def _file_sha(path: str | None) -> str | None:
    if not path:
        return None
    target = ROOT / path
    if not target.is_file():
        return None
    return hashlib.sha1(target.read_bytes()).hexdigest()


def _commit() -> str | None:
    try:
        return subprocess.run(["git", "-C", str(ROOT), "rev-parse", "HEAD"],
                              capture_output=True, text=True, timeout=15).stdout.strip() or None
    except Exception:  # noqa: BLE001
        return None


def verdict_refresh(unit: str | None = None, limit: int = 20, measure: bool = False,
                    include_matched: bool = False) -> dict:
    """Find recorded verdicts that no longer reproduce, and optionally re-measure them.

    DB-only by default. `measure=true` compiles at most `limit` bodies (default 20 is an
    upper bound; pass a small limit) and records the comparison in `verdict_refresh`.
    """
    started = time.time()
    import db  # noqa: PLC0415
    con = _con()
    diag: dict = {"errors": {}, "compiled": 0, "measured": []}
    items: list[dict] = []
    try:
        _ensure(con)
        if unit:
            module, name, full = _resolve(unit)
            where, args = "c.unit=?", [full]
        else:
            where = "u.status!='matched'" if not include_matched else "1=1"
            args = []
        # One pass for the latest candidate per unit; correlated subqueries per unit made
        # the global audit ~22 s when the same information is three grouped queries.
        rows = [dict(r) for r in con.execute(
            "SELECT * FROM ("
            "  SELECT c.*, u.status AS live_status, u.text_size, "
            "         ROW_NUMBER() OVER (PARTITION BY c.unit ORDER BY c.ts DESC) AS rn "
            "  FROM candidate c JOIN unit u ON u.module||':'||u.name=c.unit "
            "  WHERE " + where + ") WHERE rn=1", args)]
        finding_ts = {r["unit"]: r["ts"] for r in con.execute(
            "SELECT (module||':'||unit) AS unit, MAX(ts) AS ts FROM finding_unit "
            "GROUP BY module, unit")}
        atlas_latest = {r["unit"]: dict(r) for r in con.execute(
            "SELECT * FROM ("
            "  SELECT (module||':'||unit) AS unit, stated_pct, measured_pct, stated_wall, ok, "
            "         ts, ROW_NUMBER() OVER (PARTITION BY module||':'||unit "
            "                                ORDER BY ts DESC) AS rn "
            "  FROM atlas_truth) WHERE rn=1")}
        for row in rows:
            full = row["unit"]
            source = row.get("path")
            file_sha = _file_sha(source)
            recorded = _tuple(row)
            kinds = []
            detail = {}
            if not source or file_sha is None:
                kinds.append("missing-source")
                detail["missing"] = source
            elif row.get("sha1") and file_sha != row["sha1"]:
                kinds.append("source-changed")
                detail["recorded_sha"] = row["sha1"]
                detail["file_sha"] = file_sha
            if finding_ts.get(full) and float(finding_ts[full]) > float(row["ts"] or 0):
                kinds.append("finding-newer")
                detail["finding_ts"] = finding_ts[full]
                detail["candidate_ts"] = row["ts"]
            atlas = atlas_latest.get(full)
            if atlas:
                try:
                    stated = float(atlas.get("stated_pct") or 0)
                    measured = float(atlas.get("measured_pct") or 0)
                except (TypeError, ValueError):
                    stated = measured = 0.0
                if abs(stated - measured) > 0.5:
                    kinds.append("atlas-drift")
                    detail["atlas"] = atlas
            if not kinds:
                kinds.append("current")
            items.append({
                "unit": full, "kinds": kinds, "source": source,
                "sha": row.get("sha1"), "file_sha": file_sha,
                "recorded": recorded, "compiler": row.get("compiler"),
                "flags": row.get("flags"), "ts": row.get("ts"),
                "installable": bool(row.get("installable")),
                "status": row.get("live_status"), "detail": detail,
            })
        stale = [i for i in items if i["kinds"] != ["current"]]
        stale.sort(key=lambda i: (0 if "source-changed" in i["kinds"] else
                                  1 if "missing-source" in i["kinds"] else
                                  2 if "atlas-drift" in i["kinds"] else 3,
                                  -(i.get("ts") or 0)))
        checks = stale if measure else stale[:max(1, min(int(limit), 100))]
        for item in checks:
            if not measure:
                break
            if not item.get("source") or item["file_sha"] is None:
                continue
            if len(diag["measured"]) >= max(1, min(int(limit), 20)):
                break
            try:
                from handlers.lanes import unit_score  # noqa: PLC0415
                out = unit_score(item["unit"], source=item["source"],
                                 compiler=item.get("compiler"),
                                 flags=item.get("flags"))
                diag["compiled"] += 1 if out.get("built") else 0
                score = out.get("score") or {}
                measured = [score.get("size_equal"), score.get("multiset_equal"),
                            score.get("seq_exact"), score.get("folded_exact")]
                verdict = ("reproduced" if out.get("ok") else
                           "drift" if out.get("built") else "no-build")
                item["measured"] = measured
                item["verdict"] = verdict
                diag["measured"].append({"unit": item["unit"], "verdict": verdict,
                                         "recorded": item["recorded"],
                                         "measured": measured})
                con.execute("INSERT INTO verdict_refresh VALUES (?,?,?,?,?,?,?,?,?)",
                            (time.time(), item["unit"], ",".join(item["kinds"]),
                             json.dumps(item["recorded"]), json.dumps(measured),
                             item["source"], item["file_sha"], "unit_score",
                             verdict))
                con.commit()
            except Exception as exc:  # noqa: BLE001
                diag["errors"][item["unit"]] = f"{type(exc).__name__}: {exc}"[:240]
        counts: dict[str, int] = {}
        for item in stale:
            for kind in item["kinds"]:
                counts[kind] = counts.get(kind, 0) + 1
        return {
            "tool": "verdict_refresh", "unit": unit,
            "summary": {"units": len(items), "stale": len(stale),
                        "kinds": counts, "measured": len(diag["measured"]),
                        "measure": measure},
            "items": stale[:max(1, min(int(limit), 100))],
            "measured": diag["measured"],
            "diagnostics": {**diag, "elapsed_ms": round((time.time() - started) * 1000.0, 1)},
            "next": ("measure=true re-scores the listed bodies with their recorded recipe; "
                     "a source-changed row must be re-searched, not trusted"
                     if stale else "every recorded verdict still matches its input file"),
        }
    finally:
        con.close()


def verdict_provenance(unit: str | None = None, kind: str | None = None,
                       record: bool = False, limit: int = 50) -> dict:
    """Read (or record) the tool/commit/input-hash behind a verdict."""
    started = time.time()
    con = _con()
    try:
        _ensure(con)
        written = None
        if record and unit:
            module, name, full = _resolve(unit)
            row = con.execute("SELECT * FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 1",
                              (full,)).fetchone()
            if not row:
                return {"tool": "verdict_provenance", "unit": full,
                        "error": "no candidate row to record"}
            row = dict(row)
            file_sha = _file_sha(row.get("path"))
            commit = _commit()
            value = json.dumps(_tuple(row))
            con.execute("INSERT INTO verdict_provenance VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                        (time.time(), full, kind or "candidate", "candidate_row", commit,
                         file_sha, row.get("compiler"), row.get("flags"), value,
                         "installable" if row.get("installable") else "staged",
                         f"wave={row.get('wave')} path={row.get('path')}"))
            con.commit()
            written = {"unit": full, "commit": commit, "input_sha": file_sha,
                       "tuple": json.loads(value)}
        where, args = [], []
        if unit:
            module, name, full = _resolve(unit)
            where.append("unit=?")
            args.append(full)
        if kind:
            where.append("kind=?")
            args.append(kind)
        sql = "SELECT * FROM verdict_provenance"
        if where:
            sql += " WHERE " + " AND ".join(where)
        sql += " ORDER BY ts DESC LIMIT ?"
        rows = []
        for r in con.execute(sql, (*args, max(1, min(int(limit), 200)))):
            item = dict(r)
            try:
                item["tuple"] = json.loads(item.get("tuple") or "null")
            except (TypeError, ValueError):
                pass
            item["input_present"] = bool(item.get("input_sha"))
            rows.append(item)
        # Current candidate for the unit(s) being read, so a stale row is visible.
        current = {}
        for item in rows[:10]:
            if item["unit"] in current:
                continue
            row = con.execute("SELECT sha1, path, ts FROM candidate WHERE unit=? "
                              "ORDER BY ts DESC LIMIT 1", (item["unit"],)).fetchone()
            if row:
                current[item["unit"]] = {"candidate_sha": row["sha1"],
                                         "file_sha": _file_sha(row["path"]),
                                         "ts": row["ts"]}
        stale = [item for item in rows
                 if current.get(item["unit"], {}).get("candidate_sha")
                 and item.get("input_sha")
                 and current[item["unit"]]["candidate_sha"] != item["input_sha"]]
        return {
            "tool": "verdict_provenance", "unit": unit, "kind": kind,
            "summary": {"rows": len(rows), "stale": len(stale),
                        "written": written, "commit": _commit()},
            "rows": rows,
            "current": current,
            "diagnostics": {"elapsed_ms": round((time.time() - started) * 1000.0, 1)},
            "next": ("record=true stamps the freshest candidate row; a stale row is "
                     "history, not a current verdict" if rows else
                     "no provenance rows yet; record one before quoting a verdict"),
        }
    finally:
        con.close()
