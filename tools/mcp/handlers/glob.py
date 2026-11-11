#!/usr/bin/env python3
"""Instruction globbing over an indexed corpus, with a learning loop.

WHY THIS EXISTS
---------------
An agent's real question about a residual is a SHAPE question: "which units contain
`stwu r1, -0x??(r1)` then `mflr r0`?", "which candidate bodies end with `li r3, -1` then
`b *`?" Answering it by decoding 7,142 objects on every call is impossible; answering it by
exact symbol name misses everything.

  insn_index   (job) decode retail objects and/or best candidate bodies into insn_corpus:
               one row per instruction, incremental by object/body hash.
  insn_glob    a shell-style pattern over that corpus: `*` any run, `?` one character,
               `#` any numeric literal. Instructions in a pattern are separated by `;`.
               Modes: line (one instruction anywhere), block (the sequence at consecutive
               offsets), exact (the unit's whole .text).
  insn_patterns  which patterns have actually led to a better body.

The learning loop is the point of the tables, not a side effect:
  * every query is upserted into insn_pattern and its matches into insn_pattern_hit, so
    "this shape also lives in these units" is a join and a pattern accumulates a record of
    how often it was asked for and what came of it;
  * matches in units with residual become tool_suggestion rows (action `glob:<pattern>`);
  * the shared oracle closes them when a later measurement improves the unit, so
    tool_effect scores PATTERNS and tool_value scores this tool - no self-grading.

No compiles at query time and no tree build. insn_index compiles ONE translation unit per
candidate body, never the project.
"""
from __future__ import annotations

import hashlib
import re
import sqlite3
import time
from pathlib import Path

import match as M
import paths

ROOT = paths.ROOT
_NUM = r"-?(?:0x[0-9A-Fa-f]+|\d+)"
_SCANS = ("retail", "candidate")
_MODES = ("line", "block", "exact")
_SCAN_CAP = 400_000
_FIRST_CAP = 6_000
_FIRST_UNITS = 400
# Bump when the decoded instruction TEXT changes without the object bytes changing.
# The index is keyed by object hash, so a decoder fix (e.g. `bl 0x14` -> `bl @reloc`)
# otherwise stays invisible forever: the object hash matches and the stale text is kept.
INSN_TEXT_VERSION = "2"


# --------------------------------------------------------------------------- db

def _connect():
    import db  # noqa: PLC0415
    con = db.connect()
    db.ensure_schema(con)
    con.row_factory = sqlite3.Row
    return con


def _split_unit(unit: str) -> tuple[str, str]:
    module, _, name = str(unit).rpartition(":")
    return (module or "main"), name


# --------------------------------------------------------------------------- patterns

def pattern_parts(pattern: str) -> list[str]:
    return [p.strip() for p in str(pattern or "").split(";") if p.strip()]


def normalize_pattern(pattern: str) -> str:
    return "; ".join(pattern_parts(pattern))


def compile_instruction(instruction: str) -> re.Pattern:
    """Shell glob with `#` for a numeric literal; everything else is literal text."""
    out = []
    for char in instruction:
        if char == "*":
            out.append(".*")
        elif char == "?":
            out.append(".")
        elif char == "#":
            out.append(_NUM)
        else:
            out.append(re.escape(char))
    return re.compile("^" + "".join(out) + "$", re.IGNORECASE)


def mnemonic_prefix(instruction: str) -> str | None:
    """The literal mnemonic a pattern starts with, or None when it starts wild."""
    token = instruction.strip().split(" ", 1)[0]
    if not token or any(c in token for c in "*?#"):
        return None
    return token.lower()


# --------------------------------------------------------------------------- index

def _sha(path: Path) -> str:
    try:
        return hashlib.sha1(path.read_bytes()).hexdigest()[:16]
    except OSError:
        return ""


def _sha_text(text: str) -> str:
    return hashlib.sha1(text.encode()).hexdigest()[:16]


def _instructions(obj: Path) -> list[str]:
    try:
        import insn_diff  # noqa: PLC0415
        return [x.strip() for x in insn_diff.instructions(obj) if x and x.strip()]
    except Exception:  # noqa: BLE001 - a broken object is reported, not hidden
        return []


def _compile_body(module: str, name: str, text: str) -> tuple[Path | None, str]:
    """Compile ONE candidate body for indexing; no tree build, no install."""
    import db  # noqa: PLC0415
    from handlers.lanes import resolve_recipe  # noqa: PLC0415
    suffix = M.stage_suffix(module, name, text)
    digest = _sha_text(text)
    work = ROOT / "scratch" / "tmp" / "glob_index" / module
    work.mkdir(parents=True, exist_ok=True)
    src = work / f"{name}.{digest}{suffix}"
    if not src.is_file() or src.read_text(errors="replace") != text:
        src.write_text(text)
    obj = work / f"{name}.{digest}.o"
    if obj.is_file():
        return obj, ""
    comp, flags = resolve_recipe(module, name)
    # build_like_install retries with exceptions on when retail owns .extab; a plain build
    # would index the TEXT of an extab body but silently drop the exception tables.
    ok, log, _used = M.build_like_install(src, obj, comp, list(flags or []),
                                          M.unit_paths(module, name)["retail"])
    if not ok:
        return None, (log or "compile failed")[-400:]
    return obj, ""


def _store_unit(con, scope: str, module: str, name: str, sha: str,
                instructions: list[str], ts: float) -> None:
    unit = f"{module}:{name}"
    con.execute("DELETE FROM insn_corpus WHERE scope=? AND unit=?", (scope, unit))
    rows = []
    for index, text in enumerate(instructions):
        mnemonic, _, operands = text.partition(" ")
        rows.append((scope, unit, module, name, sha, index * 4, mnemonic.lower(),
                     operands, text, ts))
    if rows:
        con.executemany(
            "INSERT OR REPLACE INTO insn_corpus"
            "(scope, unit, module, name, sha1, off, mnemonic, operands, text, ts) "
            "VALUES (?,?,?,?,?,?,?,?,?,?)", rows)
    con.execute(
        "INSERT OR REPLACE INTO insn_index_state(scope, unit, sha1, instructions, ts, "
        "version) VALUES (?,?,?,?,?,?)",
        (scope, unit, sha, len(rows), ts, INSN_TEXT_VERSION))


def _indexed(con, scope: str, unit: str) -> tuple[str, str]:
    row = con.execute("SELECT sha1, version FROM insn_index_state "
                      "WHERE scope=? AND unit=?", (scope, unit)).fetchone()
    return (row[0], row[1]) if row else ("", "")


def _indexed_sha(con, scope: str, unit: str) -> str:
    """Backwards-compatible accessor; callers that care about freshness use _indexed."""
    return _indexed(con, scope, unit)[0]


def _is_current(con, scope: str, unit: str, sha: str) -> bool:
    old_sha, old_version = _indexed(con, scope, unit)
    return old_sha == sha and old_version == INSN_TEXT_VERSION


def _index_retail_unit(con, module: str, name: str, force: bool) -> dict:
    unit = f"{module}:{name}"
    obj = M.retail_obj(name, module)
    if not obj.is_file():
        return {"unit": unit, "status": "missing-object"}
    sha = _sha(obj)
    if not force and _is_current(con, "retail", unit, sha):
        return {"unit": unit, "status": "current"}
    insns = _instructions(obj)
    if not insns:
        return {"unit": unit, "status": "decode-failed"}
    _store_unit(con, "retail", module, name, sha, insns, time.time())
    return {"unit": unit, "status": "indexed", "instructions": len(insns)}


_CANDIDATE_BEST = """
SELECT c.unit, c.module, c.name, c.path, c.sha1, c.size_equal, c.multiset_equal,
       c.seq_exact, c.folded_exact, c.ts
FROM candidate c
WHERE c.path IS NOT NULL AND c.ts >= ?
  {filter}
ORDER BY c.ts DESC
"""


def _best_candidate_bodies(con, modules, units, days: float, limit: int) -> list[sqlite3.Row]:
    where, args = "", [time.time() - max(1.0, days) * 86400.0]
    if modules:
        where += " AND c.module IN (%s)" % ",".join("?" * len(modules))
        args += list(modules)
    if units:
        where += " AND c.unit IN (%s)" % ",".join("?" * len(units))
        args += list(units)
    rows = con.execute(_CANDIDATE_BEST.format(filter=where), args).fetchall()
    best: dict[str, sqlite3.Row] = {}
    for row in rows:
        tup = (row["size_equal"] or 0, row["multiset_equal"] or 0,
               round(row["seq_exact"] or 0.0, 4), round(row["folded_exact"] or 0.0, 4))
        prev = best.get(row["unit"])
        if prev is None:
            best[row["unit"]] = row
            continue
        ptup = (prev["size_equal"] or 0, prev["multiset_equal"] or 0,
                round(prev["seq_exact"] or 0.0, 4), round(prev["folded_exact"] or 0.0, 4))
        if tup > ptup or (tup == ptup and (row["ts"] or 0) > (prev["ts"] or 0)):
            best[row["unit"]] = row
    out = sorted(best.values(), key=lambda r: (r["size_equal"] or 0, r["seq_exact"] or 0),
                 reverse=True)
    return out[:max(1, int(limit))]


def _index_candidate_unit(con, row, force: bool) -> dict:
    unit = row["unit"]
    try:
        text = (ROOT / row["path"]).read_text(errors="replace")
    except OSError:
        return {"unit": unit, "status": "missing-body"}
    sha = _sha_text(text)
    if not force and _is_current(con, "candidate", unit, sha):
        return {"unit": unit, "status": "current"}
    obj, error = _compile_body(row["module"], row["name"], text)
    if obj is None:
        return {"unit": unit, "status": "compile-failed", "error": error}
    insns = _instructions(obj)
    if not insns:
        return {"unit": unit, "status": "decode-failed"}
    _store_unit(con, "candidate", row["module"], row["name"], sha, insns, time.time())
    return {"unit": unit, "status": "indexed", "instructions": len(insns)}


def _unit_list(con, modules) -> list[sqlite3.Row]:
    sql = "SELECT module, name FROM unit WHERE kind='code'"
    args: list = []
    if modules:
        sql += " AND module IN (%s)" % ",".join("?" * len(modules))
        args += list(modules)
    return con.execute(sql + " ORDER BY module, name", args).fetchall()


def _resolve_units(units) -> list[tuple[str, str]]:
    out = []
    for raw in units or []:
        text = str(raw).strip()
        if not text:
            continue
        if ":" in text:
            module, _, name = text.rpartition(":")
            out.append((module, name))
        else:
            out.append(("main", text))
    return out


def insn_index(scope: str = "retail", modules: list[str] | None = None,
               units: list[str] | None = None, force: bool = False,
               candidate_limit: int = 250, candidate_days: float = 30.0) -> dict:
    """Index instructions into insn_corpus. A job: the retail pass is ~40 s.

    `scope` is retail, candidate or both. Retail decodes the split object; candidate picks
    the best stored body per unit (bounded by candidate_limit) and compiles ONE unit per
    body. Incremental: an object/body whose hash is already indexed is skipped unless
    force=true. No tree build, no install.
    """
    scopes = _SCANS if scope == "both" else (scope,)
    if any(s not in _SCANS for s in scopes):
        return {"tool": "insn_index", "error": f"scope must be one of {_SCANS} or 'both'"}
    started = time.time()
    con = _connect()
    result = {"tool": "insn_index", "scopes": list(scopes), "modules": modules,
              "indexed": 0, "current": 0, "failed": [], "instructions": 0,
              "units_seen": 0, "candidate_compiles": 0}
    try:
        pending = 0
        if "retail" in scopes:
            wanted = _resolve_units(units)
            targets = ([{"module": m, "name": n} for m, n in wanted] if wanted
                       else _unit_list(con, modules))
            for row in targets:
                result["units_seen"] += 1
                out = _index_retail_unit(con, row["module"], row["name"], force)
                status = out.get("status")
                if status == "indexed":
                    result["indexed"] += 1
                    result["instructions"] += out.get("instructions") or 0
                    pending += 1
                elif status == "current":
                    result["current"] += 1
                else:
                    result["failed"].append(out)
                if pending >= 60:
                    con.commit()
                    pending = 0
        if "candidate" in scopes:
            wanted = _resolve_units(units)
            unit_names = [f"{m}:{n}" for m, n in wanted] or None
            rows = _best_candidate_bodies(con, modules, unit_names, candidate_days,
                                          candidate_limit)
            for row in rows:
                result["units_seen"] += 1
                out = _index_candidate_unit(con, row, force)
                status = out.get("status")
                if status == "indexed":
                    result["indexed"] += 1
                    result["instructions"] += out.get("instructions") or 0
                    result["candidate_compiles"] += 1
                    pending += 1
                elif status == "current":
                    result["current"] += 1
                else:
                    result["failed"].append(out)
                if pending >= 30:
                    con.commit()
                    pending = 0
        con.commit()
    finally:
        con.close()
    result["elapsed_s"] = round(time.time() - started, 2)
    result["failed"] = result["failed"][:20]
    result["next"] = ("query with insn_glob; the pattern's hits are recorded so later "
                      "queries and the efficacy ledger can reuse them"
                      if result["indexed"] else "index is current for this selection")
    return result


# --------------------------------------------------------------------------- queries

def _scope_sql(scopes) -> tuple[str, list]:
    return "c.scope IN (%s)" % ",".join("?" * len(scopes)), list(scopes)


def _filter_sql(where, args, module, unit, status, min_size, max_size) -> None:
    if module:
        where.append("c.module=?")
        args.append(module)
    if unit:
        where.append("c.unit=?")
        args.append(unit)
    if status:
        where.append("u.status=?")
        args.append(status)
    if min_size is not None:
        where.append("u.text_size>=?")
        args.append(int(min_size))
    if max_size is not None:
        where.append("u.text_size<=?")
        args.append(int(max_size))


def _line_scan(con, scopes, regex, prefix, module, unit, status, min_size, max_size,
               want: int) -> tuple[list[dict], bool, int]:
    scope_sql, args = _scope_sql(scopes)
    where = [scope_sql]
    _filter_sql(where, args, module, unit, status, min_size, max_size)
    if prefix:
        where.append("c.mnemonic=?")
        args.append(prefix)
    sql = ("SELECT c.scope, c.unit, c.module, c.name, c.off, c.text FROM insn_corpus c "
           "JOIN unit u ON u.module=c.module AND u.name=c.name "
           "WHERE " + " AND ".join(where) + " ORDER BY c.unit, c.off LIMIT ?")
    args.append(_SCAN_CAP)
    rows, scanned, truncated = [], 0, False
    for row in con.execute(sql, args):
        scanned += 1
        if regex.match(row["text"]):
            rows.append(dict(row))
            if len(rows) >= want:
                break
    # `want` reached means more matches MAY exist past the page; say so rather than
    # presenting a full page as the complete answer.
    if scanned >= _SCAN_CAP or len(rows) >= want:
        truncated = True
    return rows, truncated, scanned


def _first_matches(con, scopes, regex, prefix, module, unit, status, min_size,
                   max_size) -> tuple[list[dict], bool]:
    scope_sql, args = _scope_sql(scopes)
    where = [scope_sql]
    _filter_sql(where, args, module, unit, status, min_size, max_size)
    if prefix:
        where.append("c.mnemonic=?")
        args.append(prefix)
    sql = ("SELECT c.scope, c.unit, c.module, c.name, c.off, c.text FROM insn_corpus c "
           "JOIN unit u ON u.module=c.module AND u.name=c.name "
           "WHERE " + " AND ".join(where) + " ORDER BY c.unit, c.off LIMIT ?")
    args.append(_SCAN_CAP)
    out, units, scanned = [], set(), 0
    for row in con.execute(sql, args):
        scanned += 1
        if regex.match(row["text"]):
            key = (row["scope"], row["unit"])
            if key not in units and len(units) >= _FIRST_UNITS:
                continue
            units.add(key)
            out.append(dict(row))
            if len(out) >= _FIRST_CAP:
                break
    return out, scanned >= _SCAN_CAP


def _rows_for_units(con, pairs: list[tuple[str, str]]) -> dict:
    """{ (scope, unit): {off: text} } for the given units, in chunks."""
    out: dict = {}
    for start in range(0, len(pairs), 200):
        chunk = pairs[start:start + 200]
        sql = ("SELECT scope, unit, off, text FROM insn_corpus WHERE "
               + " OR ".join(["(scope=? AND unit=?)"] * len(chunk)))
        args: list = []
        for scope, unit in chunk:
            args += [scope, unit]
        for row in con.execute(sql, args):
            out.setdefault((row["scope"], row["unit"]), {})[row["off"]] = row["text"]
    return out


def _matches_sequence(con, firsts, parts, regexes, mode) -> list[dict]:
    pairs = sorted({(row["scope"], row["unit"]) for row in firsts})
    by_unit = _rows_for_units(con, pairs)
    meta = {(row["scope"], row["unit"]): row for row in firsts}
    out = []
    span = len(parts)
    for (scope, unit), first in meta.items():
        insns = by_unit.get((scope, unit)) or {}
        starts = sorted({row["off"] for row in firsts
                         if row["scope"] == scope and row["unit"] == unit})
        if mode == "exact":
            starts = [0] if len(insns) == span else []
        for off in starts:
            ok = True
            for index in range(span):
                text = insns.get(off + index * 4)
                if text is None or not regexes[index].match(text):
                    ok = False
                    break
            if ok:
                out.append({"scope": scope, "unit": unit, "module": first["module"],
                            "name": first["name"], "off": off,
                            "text": " ; ".join(insns[off + i * 4] for i in range(span))})
    return out


def _exact_units(con, scopes, count, module, unit, status, min_size, max_size):
    scope_sql, args = _scope_sql(scopes)
    where = [scope_sql, "s.instructions=?"]
    args.append(int(count))
    if module:
        where.append("c.module=?")
        args.append(module)
    if unit:
        where.append("c.unit=?")
        args.append(unit)
    if status:
        where.append("u.status=?")
        args.append(status)
    if min_size is not None:
        where.append("u.text_size>=?")
        args.append(int(min_size))
    if max_size is not None:
        where.append("u.text_size<=?")
        args.append(int(max_size))
    sql = ("SELECT c.scope, c.unit, c.module, c.name, 0 AS off, c.text "
           "FROM insn_index_state s JOIN insn_corpus c "
           "  ON c.scope=s.scope AND c.unit=s.unit AND c.off=0 "
           "JOIN unit u ON u.module=c.module AND u.name=c.name WHERE "
           + " AND ".join(where) + " LIMIT 2000")
    return [dict(row) for row in con.execute(sql, args)]


def _row_get(row, key, default=None):
    if row is None:
        return default
    try:
        return row[key]
    except (KeyError, IndexError):
        return default


def _unit_filters(con, units: list[str]) -> dict:
    if not units:
        return {}
    out = {}
    for start in range(0, len(units), 400):
        chunk = units[start:start + 400]
        sql = ("SELECT c.unit, c.residual_class, c.installable, u.status "
               "FROM candidate c JOIN unit u ON (u.module || ':' || u.name) = c.unit "
               "WHERE c.unit IN (%s) ORDER BY c.ts" % ",".join("?" * len(chunk)))
        for row in con.execute(sql, chunk):
            out[row["unit"]] = row
    return out


def _levers_for(residual_class: str | None) -> list[str]:
    if not residual_class:
        return []
    try:
        from handlers.piece import _LEVER  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        return []
    classes = [c.strip() for c in str(residual_class).split(",") if c.strip()]
    seen = []
    for cls in classes:
        lever = _LEVER.get(cls)
        if lever and lever not in seen:
            seen.append(lever)
    return seen


def _record_pattern(con, norm: str, compiled: str, matches: list[dict]) -> None:
    now = time.time()
    con.execute(
        "INSERT INTO insn_pattern(pattern, compiled, first_ts, last_ts, uses, author) "
        "VALUES (?,?,?,?,1,'') ON CONFLICT(pattern) DO UPDATE SET "
        "last_ts=excluded.last_ts, uses=uses+1, compiled=excluded.compiled",
        (norm, compiled, now, now))
    per: dict = {}
    for row in matches:
        key = (row["scope"], row["unit"])
        per[key] = per.get(key, 0) + 1
    con.executemany(
        "INSERT INTO insn_pattern_hit(pattern, scope, unit, matches, first_ts, last_ts) "
        "VALUES (?,?,?,?,?,?) ON CONFLICT(pattern, scope, unit) DO UPDATE SET "
        "matches=excluded.matches, last_ts=excluded.last_ts",
        [(norm, scope, unit, count, now, now) for (scope, unit), count in per.items()])


def _related_patterns(con, norm: str, units: list[str], limit: int = 8) -> list[dict]:
    if not units:
        return []
    hits: dict[str, int] = {}
    for start in range(0, len(units), 400):
        chunk = units[start:start + 400]
        sql = ("SELECT pattern, COUNT(DISTINCT unit) n FROM insn_pattern_hit "
               "WHERE unit IN (%s) AND pattern<>? GROUP BY pattern ORDER BY n DESC LIMIT 40"
               % ",".join("?" * len(chunk)))
        for row in con.execute(sql, [*chunk, norm]):
            hits[row["pattern"]] = row["n"]
    if not hits:
        return []
    yield_by = {}
    actions = [f"glob:{p}" for p in hits]
    for start in range(0, len(actions), 200):
        chunk = actions[start:start + 200]
        sql = ("SELECT s.action, COUNT(*) suggestions, "
               "  SUM(CASE WHEN o.suggestion_id IS NOT NULL THEN 1 ELSE 0 END) followed, "
               "  SUM(COALESCE(o.improved,0)) improved "
               "FROM tool_suggestion s LEFT JOIN ("
               "  SELECT suggestion_id, MAX(improved) improved FROM tool_outcome "
               "  GROUP BY suggestion_id) o ON o.suggestion_id=s.id "
               "WHERE s.tool='insn_glob' AND s.action IN (%s) GROUP BY s.action"
               % ",".join("?" * len(chunk)))
        for row in con.execute(sql, chunk):
            yield_by[row["action"]] = dict(row)
    out = []
    for pattern, shared in hits.items():
        # A whole-body blob is a hit, not a reusable shape; keep related patterns short.
        if len(pattern) > 160 or len(pattern.split(";")) > 6:
            continue
        data = yield_by.get(f"glob:{pattern}") or {}
        out.append({"pattern": pattern, "shared_units": shared,
                    "suggestions": data.get("suggestions") or 0,
                    "improved": data.get("improved") or 0,
                    "followed": data.get("followed") or 0,
                    "ucb": (data.get("improved") or 0) / max(data.get("followed") or 0, 1)})
    out.sort(key=lambda r: (-r["improved"], -r["shared_units"]))
    return out[:max(1, min(int(limit), 40))]


def _suggest(con, norm: str, matches: list[dict], scope: str, mode: str,
             limit: int = 5) -> list[dict]:
    units = []
    for row in matches:
        if row["unit"] not in units:
            units.append(row["unit"])
    if not units:
        return []
    info = _unit_filters(con, units)
    # A suggestion on an already-matched unit can never close, and a unit with no
    # residual class has nothing the pattern explains; both would sit in the ledger forever
    # and make the glob's "followed" denominator lie. Only suggest real, open work.
    picks = [u for u in units if info.get(u) is not None
             and _row_get(info[u], "status") != "matched"
             and not _row_get(info[u], "installable")
             and _row_get(info[u], "residual_class")]
    if not picks:
        return []
    try:
        from handlers.efficacy import suggestion_add  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        return []
    out = []
    for unit in picks[:max(1, min(int(limit), 20))]:
        row = info.get(unit)
        gain = sum(1 for m in matches if m["unit"] == unit)
        try:
            result = suggestion_add(
                "insn_glob", unit, f"glob:{norm}",
                {"mode": mode, "scope": scope, "matches": gain,
                 "sample": next((m["text"] for m in matches if m["unit"] == unit), "")},
                expected_gain=gain, cost=1.0)
            out.append({"unit": unit, "suggestion_id": result.get("suggestion_id"),
                        "lever": _levers_for(_row_get(row, "residual_class")),
                        "expected_gain": gain})
        except Exception:  # noqa: BLE001
            continue
    return out


def _ensure_unit(con, scopes, unit: str) -> list[dict]:
    """Index the unit's RETAIL object on demand; never compile on a query path.

    A candidate body needs a compile, so a missing candidate index is reported (the caller
    runs insn_index) instead of silently turning a read into a build.
    """
    module, name = _split_unit(unit)
    done = []
    if "retail" in scopes:
        out = _index_retail_unit(con, module, name, False)
        if out.get("status") == "indexed":
            done.append(out)
            con.commit()
    return done


def _seed_pattern(con, unit: str, scopes) -> str:
    """The first place this unit's body differs from retail, as a 2-instruction pattern."""
    rows = con.execute(
        "SELECT scope, off, text FROM insn_corpus WHERE unit=? AND scope IN (%s) "
        "ORDER BY off" % ",".join("?" * len(scopes)), (unit, *scopes)).fetchall()
    retail = {r["off"]: r["text"] for r in rows if r["scope"] == "retail"}
    cand = {r["off"]: r["text"] for r in rows if r["scope"] == "candidate"}
    offsets = sorted(retail)
    if not offsets:
        return ""
    start = offsets[0]
    if cand:
        for off in offsets:
            if cand.get(off) != retail.get(off):
                start = off
                break
    picked = [retail[o] for o in offsets if start <= o < start + 8][:2]
    return "; ".join(picked)


# --------------------------------------------------------------------------- tools

def insn_glob(pattern: str | None = None, scope: str = "retail", mode: str = "line",
              module: str | None = None, unit: str | None = None,
              status: str | None = None, min_size: int | None = None,
              max_size: int | None = None, limit: int = 50, offset: int = 0,
              feedback: str = "brief", record: bool = True,
              from_unit: str | None = None) -> dict:
    """Glob the instruction corpus. `*` any run, `?` one char, `#` any number.

    One instruction for mode=line; `;`-separated instructions for mode=block (consecutive
    offsets) and mode=exact (the unit's whole .text). Returns matches with context, the
    unit's tuple/residual lever, suggestion ids for the actionable matches, and related
    patterns that paid before. Zero compiles.
    """
    scopes = _SCANS if scope == "both" else (scope,)
    started = time.time()
    diag = {"scopes": list(scopes), "mode": mode, "scan_cap": _SCAN_CAP,
            "truncated": False, "scanned": 0, "auto_indexed": [], "seeded": None,
            "error": ""}
    if any(s not in _SCANS for s in scopes):
        diag["error"] = f"scope must be one of {_SCANS} or 'both'"
        return {"tool": "insn_glob", "error": diag["error"], "diagnostics": diag}
    if mode not in _MODES:
        diag["error"] = f"mode must be one of {_MODES}"
        return {"tool": "insn_glob", "error": diag["error"], "diagnostics": diag}
    con = _connect()
    try:
        target = unit or from_unit
        if target and ":" not in str(target):
            target = f"main:{target}"
        if target:
            diag["auto_indexed"] = _ensure_unit(con, scopes, target)
            if "candidate" in scopes and not con.execute(
                    "SELECT 1 FROM insn_index_state WHERE scope='candidate' AND unit=?",
                    (target,)).fetchone():
                diag["candidate_unindexed"] = (
                    f"{target} has no candidate index; run "
                    f"insn_index(scope='candidate', units=['{target}'])")
        if module and not target:
            have = con.execute(
                "SELECT 1 FROM insn_index_state WHERE unit LIKE ? LIMIT 1",
                (f"{module}:%",)).fetchone()
            if not have:
                diag["error"] = (f"no instruction index for module {module!r}; run "
                                 f"insn_index(scope='{scope}', modules=['{module}'])")
                return {"tool": "insn_glob", "error": diag["error"],
                        "diagnostics": diag}
        if not pattern and target:
            pattern = _seed_pattern(con, target, scopes)
            diag["seeded"] = pattern or None
        parts = pattern_parts(pattern or "")
        if not parts:
            diag["error"] = ("empty pattern: pass pattern= or from_unit= for a seeded one")
            return {"tool": "insn_glob", "error": diag["error"], "diagnostics": diag}
        if mode == "line" and len(parts) != 1:
            diag["error"] = ("mode=line takes ONE instruction; use mode=block for a "
                             f"sequence ({len(parts)} given)")
            return {"tool": "insn_glob", "error": diag["error"], "diagnostics": diag}
        regexes = [compile_instruction(p) for p in parts]
        prefix = mnemonic_prefix(parts[0]) if mode != "exact" else None
        want = max(1, int(limit)) + max(0, int(offset))
        filters = (module, target, status, min_size, max_size)
        if mode == "line":
            rows, truncated, scanned = _line_scan(con, scopes, regexes[0], prefix,
                                                  *filters, want)
            diag["scanned"] = scanned
            diag["truncated"] = truncated
        elif mode == "block":
            firsts, truncated = _first_matches(con, scopes, regexes[0], prefix, *filters)
            diag["truncated"] = truncated
            rows = _matches_sequence(con, firsts, parts, regexes, "block")
        else:
            firsts = _exact_units(con, scopes, len(parts), *filters)
            rows = _matches_sequence(con, firsts, parts, regexes, "exact")
        rows.sort(key=lambda r: (r["unit"], r["off"], r["scope"]))
        if len(rows) > max(0, int(offset)) + max(1, int(limit)):
            diag["truncated"] = True
        norm = normalize_pattern(pattern)
        total = len(rows)
        page = rows[max(0, int(offset)):max(0, int(offset)) + max(1, int(limit))]
        # Context and residual lever per match; one query per unit, deduped.
        units = list(dict.fromkeys(r["unit"] for r in page))
        info = _unit_filters(con, units)
        context: dict = {}
        if page:
            pairs = list({(r["scope"], r["unit"]) for r in page})
            by_unit = _rows_for_units(con, pairs)
            for (scope_, unit_), insns in by_unit.items():
                context[(scope_, unit_)] = insns
        for row in page:
            insns = context.get((row["scope"], row["unit"])) or {}
            before = insns.get(row["off"] - 4)
            after = insns.get(row["off"] + 4 * len(parts))
            row["before"] = before
            row["after"] = after
            cand = info.get(row["unit"])
            row["levers"] = _levers_for(_row_get(cand, "residual_class"))
            row["installable"] = bool(_row_get(cand, "installable"))
        if record and rows:
            _record_pattern(con, norm, " ; ".join(p.pattern for p in regexes), rows)
            con.commit()
        suggestions = _suggest(con, norm, page, scope, mode) if record else []
        related = _related_patterns(con, norm, units)
        diag["index"] = {s: _index_counts(con, s) for s in scopes}
    finally:
        con.close()
    diag["matches_are"] = ("matches found up to this page; truncated=true means more exist")
    diag["elapsed_ms"] = round((time.time() - started) * 1000.0, 1)
    fb = []
    if feedback != "none" and page:
        classes: dict[str, int] = {}
        for row in page:
            for lever in row.get("levers") or []:
                classes[lever] = classes.get(lever, 0) + 1
        fb = [{"lever": lever, "matches": count,
               "why": "the matched units still carry this residual class"}
              for lever, count in sorted(classes.items(), key=lambda kv: -kv[1])[:8]]
    return {
        "tool": "insn_glob", "unit": target,
        "summary": {"pattern": norm, "matches": total, "returned": len(page),
                    "units": len(units), "mode": mode, "scope": scope},
        "diagnostics": diag, "feedback": fb,
        "next": ("widen the pattern or lower the filters; related_patterns lists shapes "
                 "that already paid on these units" if not total else
                 "map the matched unit's hot line, edit one statement, and let the oracle "
                 "close the suggestion"),
        "diff": {"matches": page, "suggestions": suggestions,
                 "related_patterns": related},
    }


def _index_counts(con, scope: str) -> dict:
    row = con.execute(
        "SELECT COUNT(*) units, COALESCE(SUM(instructions),0) instructions, MAX(ts) ts "
        "FROM insn_index_state WHERE scope=?", (scope,)).fetchone()
    return {"scope": scope, "units": row["units"], "instructions": row["instructions"],
            "last_build": row["ts"]}


def insn_patterns(limit: int = 30, scope: str | None = None) -> dict:
    """Which instruction patterns paid: uses, units hit, suggestions, improved, UCB."""
    con = _connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT p.pattern, p.uses, p.first_ts, p.last_ts, "
            "  (SELECT COUNT(*) FROM insn_pattern_hit h WHERE h.pattern=p.pattern) units "
            "FROM insn_pattern p ORDER BY p.uses DESC, p.last_ts DESC LIMIT ?",
            (max(1, min(int(limit), 200)),))]
        index = {"retail": _index_counts(con, "retail"),
                 "candidate": _index_counts(con, "candidate")}
        if rows:
            actions = [f"glob:{r['pattern']}" for r in rows]
            yield_by = {}
            for start in range(0, len(actions), 200):
                chunk = actions[start:start + 200]
                sql = ("SELECT s.action, COUNT(*) suggestions, "
                       "  SUM(CASE WHEN o.suggestion_id IS NOT NULL THEN 1 ELSE 0 END) followed, "
                       "  SUM(COALESCE(o.improved,0)) improved, "
                       "  SUM(COALESCE(o.closed,0)) closed "
                       "FROM tool_suggestion s LEFT JOIN ("
                       "  SELECT suggestion_id, MAX(improved) improved, "
                       "         MAX(closed) closed FROM tool_outcome GROUP BY suggestion_id"
                       ") o ON o.suggestion_id=s.id "
                       "WHERE s.tool='insn_glob' AND s.action IN (%s) GROUP BY s.action"
                       % ",".join("?" * len(chunk)))
                for row in con.execute(sql, chunk):
                    yield_by[row["action"]] = dict(row)
            for row in rows:
                data = yield_by.get(f"glob:{row['pattern']}") or {}
                followed = data.get("followed") or 0
                improved = data.get("improved") or 0
                row.update({"suggestions": data.get("suggestions") or 0,
                            "followed": followed, "improved": improved,
                            "closed": data.get("closed") or 0,
                            "improve_rate": round(100.0 * improved / followed, 2)
                            if followed else 0.0})
    finally:
        con.close()
    if scope and scope in index:
        index = {scope: index[scope]}
    rows.sort(key=lambda r: (-(r.get("improved") or 0), -(r.get("uses") or 0)))
    return {"tool": "insn_patterns", "summary": {"patterns": len(rows), "index": index},
            "patterns": rows,
            "next": ("reuse a pattern with improved>0; retire one with followed>=5 and "
                     "improved=0" if rows else
                     "no pattern has been queried yet: run insn_glob")}
