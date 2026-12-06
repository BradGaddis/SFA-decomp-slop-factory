#!/usr/bin/env python3
"""Read-only database access for the MCP server."""
from __future__ import annotations

import re
import sqlite3

import db
import db_retry

READ_ONLY = re.compile(
    r"^\s*(select|with|explain\s+select|pragma\s+(table_info|table_list|index_list|"
    r"index_info|foreign_key_list|database_list|compile_options)\s*\()",
    re.IGNORECASE)
FORBIDDEN = re.compile(
    r"\b(insert|update|delete|drop|alter|create|replace|attach|detach|vacuum|pragma)\b",
    re.IGNORECASE,
)


def _without_literals(sql: str) -> str:
    """Blank string literals and comments so a keyword inside them is not a write.

    `SELECT * FROM finding WHERE claim LIKE '%update%'` is a read, and refusing it made
    the tool answer wrongly for exactly the searches a wave runs over its own findings.
    `PRAGMA query_only` plus sqlite's one-statement-per-execute rule still stop the write.
    """
    out: list[str] = []
    i, n = 0, len(sql)
    while i < n:
        ch = sql[i]
        if ch in ("'", '"'):
            quote = ch
            i += 1
            while i < n:
                if sql[i] == quote:
                    if i + 1 < n and sql[i + 1] == quote:
                        i += 2
                        continue
                    i += 1
                    break
                i += 1
            out.append(" ")
        elif ch == "-" and i + 1 < n and sql[i + 1] == "-":
            end = sql.find("\n", i)
            i = n if end < 0 else end
            out.append(" ")
        elif ch == "/" and i + 1 < n and sql[i + 1] == "*":
            end = sql.find("*/", i + 2)
            i = n if end < 0 else end + 2
            out.append(" ")
        else:
            out.append(ch)
            i += 1
    return "".join(out)


def _sha1_only_scan_hint(statement: str) -> str:
    """Explain the one query shape that cannot fit the db_query handler budget.

    `w_cand_src` has ~406k rows and a (unit, sha1) primary key. A sha1-only predicate cannot
    use that index; measured locally: 28 s in `execute`, 50 s in `fetchmany` for one 4 KB body.
    Every caller that has a sha1 also has the unit (body_measure / candidate_frontier rows), so
    the rewrite is always available.
    """
    scanned = _without_literals(statement).lower()
    if "w_cand_src" not in scanned:
        return ""
    if re.search(r"\bsha1\s*=", scanned) and not re.search(r"\bunit\s*=", scanned):
        return ("w_cand_src is keyed on (unit, sha1); a sha1-only predicate scans ~406k "
                "bodies and exceeds the 30 s handler budget (measured: 28 s execute + 50 s "
                "fetch for one 4 KB body). Add the leading key column: "
                "SELECT src FROM w_cand_src WHERE unit='m10:fn_13_85E4' AND sha1='<sha>'. "
                "The unit comes from the body_measure / candidate_frontier row that yielded "
                "the sha1; an equivalent query with unit returns instantly.")
    return ""


def db_query(sql: str, limit: int = 200) -> dict:
    """Run one SELECT/WITH statement. Writes are refused, not attempted."""
    statement = sql.strip().rstrip(";")
    if not READ_ONLY.match(statement):
        # Schema introspection is a read. `PRAGMA table_info(x)` was refused, so a lane
        # could not discover a table's columns without shell access. Only the introspection
        # pragmas are allowed; anything that sets a pragma is still refused.
        raise ValueError("read-only tool: the statement must start with SELECT, WITH, or an "
                         "introspection PRAGMA (table_info/table_list/index_list/index_info/"
                         "foreign_key_list/database_list/compile_options)")
    # The scalar function replace(x, a, b) is a read. The statement has already been required
    # to start with SELECT/WITH, so a `replace` followed by `(` cannot be a write statement;
    # blanking it before the keyword scan is what lets a normal analysis query through.
    scanned = re.sub(r"\breplace\s*\(", " ", _without_literals(statement), flags=re.IGNORECASE)
    # The leading introspection PRAGMA is the read; drop it before the keyword scan, which
    # refuses the word "pragma" outright.
    scanned = re.sub(r"^\s*pragma\s+\w+", " ", scanned, flags=re.IGNORECASE)
    if FORBIDDEN.search(scanned):
        raise ValueError("read-only tool: write/DDL keywords are not allowed")
    # DEFECT #1814: w_cand_src's PRIMARY KEY is (unit, sha1), so `WHERE sha1='...'` cannot use
    # it and scans 406k bodies with multi-KB `src` values: 28 s to execute and 50 s to fetch,
    # past the 30 s MCP handler budget. The equivalent query WITH unit is instant. Fail before
    # opening the connection, with the rewrite, instead of burning the budget and returning a
    # transport timeout that looks like a locked database.
    slow = _sha1_only_scan_hint(statement)
    if slow:
        raise ValueError(slow)
    if limit < 1 or limit > 5000:
        raise ValueError("limit must be between 1 and 5000")
    conn = db.connect()
    db.init(conn)
    conn.execute("PRAGMA query_only=1")
    try:
        cur = conn.execute(statement)
    except sqlite3.Error as exc:
        # A wrong column or table is a normal query mistake, not a server fault: raising it
        # as a bare sqlite3.OperationalError sent the whole Python traceback (with absolute
        # paths) back as the tool error, while every other bad argument is one clean line.
        msg = str(exc)
        if "no such column" in msg:
            # Listing ~400 table names for a COLUMN mistake dumped thousands of tokens and
            # still did not answer the question. Name the columns of the referenced tables.
            refs = sorted(set(re.findall(r"\b(?:from|join)\s+([A-Za-z_][\w]*)", statement,
                                        re.IGNORECASE)))
            detail = []
            for table in refs[:6]:
                try:
                    cols = [r[1] for r in conn.execute(f"PRAGMA table_info({table})")]
                except sqlite3.Error:
                    continue
                if cols:
                    detail.append(f"{table}({', '.join(cols[:14])}"
                                  f"{', ...' if len(cols) > 14 else ''})")
            hint = ""
            if re.search(r"no such column:\s*[A-Za-z_]+\.[A-Za-z_]", msg):
                # Key SHAPE, not a typo: body_measure/finding_unit store 'module:unit' in one
                # `unit` column while `queue` and `unit` store module and name separately, so
                # the join is q.module||':'||q.unit. A qualified column that does not exist is
                # what that mismatch looks like (laneExtabK #1036).
                hint = ("; the reference is qualified, so this may be a KEY-SHAPE mismatch "
                        "rather than a typo: body_measure/finding_unit/candidate store "
                        "'module:unit' in one `unit` column, while `queue` stores module and "
                        "unit separately - join on q.module||':'||q.unit (the queue_measured "
                        "view already does)")
            raise ValueError(f"{msg}; columns of the referenced tables: "
                             + ("; ".join(detail) if detail else "none resolved")
                             + hint) from None
        tables = ", ".join(sorted(t[0] for t in conn.execute(
            "SELECT name FROM sqlite_master WHERE type='table'")))
        raise ValueError(f"{exc}; available tables: {tables}") from None
    if cur.description is None:
        raise ValueError("statement returned no columns")
    columns = [d[0] for d in cur.description]
    rows = [dict(zip(columns, row)) for row in cur.fetchmany(limit + 1)]
    truncated = len(rows) > limit
    out = {
        "columns": columns,
        "rows": rows[:limit],
        "row_count": min(len(rows), limit),
        "truncated": truncated,
    }
    if not rows:
        # DEFECT #1084: `join body_measure m on m.unit = q.unit` is valid SQL and returns ZERO
        # rows forever, because body_measure/finding_unit/candidate key on 'module:unit' while
        # queue/unit store module and name separately. An empty answer reads as "no such
        # unit" and the lane goes away believing it. The qualified-column path already
        # explains the key shape; say the same thing here.
        hint = _empty_join_hint(statement)
        if hint:
            out["hint"] = hint
    return out


_COLON_KEYED = ("body_measure", "finding_unit", "candidate", "unit", "unit_class",
                "wall_atlas_unit", "permute_try", "attempt")


def _empty_join_hint(statement: str) -> str:
    """Explain the zero-row case that is a KEY-SHAPE mismatch, not an empty table."""
    scanned = _without_literals(statement).lower()
    pair = re.search(r"(\w+)\.unit\s*=\s*(\w+)\.unit", scanned)
    if not pair or "join" not in scanned:
        return ""
    aliases = dict(re.findall(r"(?:from|join)\s+([a-z_][\w]*)(?:\s+(?:as\s+)?([a-z_]\w*))?",
                              scanned))
    tables = {}
    for table, alias in aliases.items():
        tables[alias or table] = table
    left, right = tables.get(pair.group(1), pair.group(1)), tables.get(pair.group(2),
                                                                      pair.group(2))
    colon = {"body_measure", "finding_unit", "candidate", "wall_atlas_unit", "permute_try"}
    split = {"queue"}
    sides = {left, right}
    if not (sides & colon and sides & split):
        return ""
    return ("0 rows is a KEY-SHAPE mismatch, not an empty table: body_measure/finding_unit/"
            "candidate/wall_atlas_unit store 'module:unit' in one `unit` column, while queue "
            "stores module and unit separately. Join on q.module||':'||q.unit = m.unit (the "
            "queue_measured view already does), or select the unmatched rows first to confirm "
            "the table is not empty.")


def finding_add(claim: str, topic: str = "wave", evidence: str = "", confidence: str = "medium",
                unit: str | None = None, module: str | None = None, klass: str | None = None,
                offset: int | None = None, recipe: str | None = None,
                wave: str | None = None, author: str | None = None) -> dict:
    """Record a measured claim, so the next wave inherits it instead of rediscovering it.

    The required arguments write the classic free-text row (what `knowledge_playbook` and the
    fuzzy finding search read). Supplying `unit`/`klass`/`offset` additionally writes a
    STRUCTURED row to `finding_unit`, which the per-bad-word diagnostics in
    `residual_class`/`unit_diff`/`try_body`/`region_diff` look up exactly: the next wave sees
    this claim attached to the same unit and word class instead of a substring coincidence.
    """
    import time

    con = _write_con()
    ts = time.time()
    structured = bool(unit or klass)
    # Defect #1544: the first locked INSERT used to drop the filing outright; retry
    # inside the tool's 60 s budget instead (a prune can hold the lock for minutes,
    # but most contended writes clear in a checkpoint or two).
    try:
        def _commit():
            con.execute(
                "INSERT INTO finding(ts, topic, claim, evidence, confidence) VALUES(?,?,?,?,?)",
                (ts, topic, claim, evidence, confidence))
            if structured:
                mod = module
                u = unit or ""
                if ":" in u:
                    mod, _, u = u.partition(":")
                con.execute(
                    "INSERT INTO finding_unit(ts, module, unit, klass, off, topic, claim, "
                    "evidence, confidence, recipe, source, wave, author) "
                    "VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (ts, mod or "", u, klass or "general", offset, topic, claim, evidence,
                     confidence, recipe or "", "", wave or "", author or "mcp:finding_add"))
            con.commit()
            return con.execute("SELECT COUNT(*) FROM finding").fetchone()[0]
        row = db_retry.write_with_retry(con, _commit, budget_s=45.0)
    except sqlite3.OperationalError as exc:
        return {"ok": False, "error": f"project.db write-locked: {exc}",
                "retry": "call finding_add again; the row was NOT recorded"}
    finally:
        con.close()
    return {"recorded": True, "topic": topic, "structured": structured, "findings_total": row}


def _ensure_finding_unit(conn):
    """Create the structured findings sidecar once per connection.

    `finding` stays the human-readable playbook; it cannot carry unit/class/offset columns
    because positional INSERTs across the tree assume its five-column shape. This sidecar is
    additive: (module, unit) + the residual-class vocabulary + the byte offset of the bad word.

    The table usually EXISTS, and `CREATE TABLE IF NOT EXISTS` still asks for the schema
    write lock even when it changes nothing (defect #1109 is the same pattern in db.py).
    Check with a read first so a findings call never contends with a running writer.
    """
    have = conn.execute(
        "SELECT 1 FROM sqlite_master WHERE type='table' AND name='finding_unit'").fetchone()
    if have:
        return conn
    conn.execute(
        "CREATE TABLE IF NOT EXISTS finding_unit ("
        "ts REAL, module TEXT, unit TEXT, klass TEXT, off INTEGER, topic TEXT, claim TEXT, "
        "evidence TEXT, confidence TEXT, recipe TEXT, source TEXT, wave TEXT, author TEXT)")
    conn.execute("CREATE INDEX IF NOT EXISTS idx_finding_unit_unit "
                 "ON finding_unit(module, unit)")
    return conn


def _write_con(busy_ms: int = 4000):
    """A connection for a bookkeeping INSERT: short lock wait, so a held lock is an answer
    ("project.db write-locked") instead of a capture-cap timeout (defect #983)."""
    con = db.connect()
    con.execute(f"PRAGMA busy_timeout={int(busy_ms)}")
    return _ensure_finding_unit(con)


_FINDING_CLASSES = {"register-home", "color-conflict", "color-tie", "extra-word",
                    "missing-word", "displacement", "semantic", "prologue", "recipe",
                    "extern-c", "extab", "missing-definer", "cascade", "wall", "general",
                    # The classes the project's own findings use; a lane that wrote one of
                    # these had its row silently skipped ("unknown klass 'folded-base'").
                    "folded-base", "blocked", "dead-end", "close", "tooling"}


def wave_findings(findings: list, wave: str = "") -> dict:
    """Record a wave's end-of-run findings in ONE call: structured + playbook rows.

    The final-report tool. Each entry:
      {unit: "m4:fn_X" | "", klass: <residual vocabulary or process class>, offset?: int,
       claim: str, evidence: str, confidence?: low|medium|high, recipe?: str, source?: str,
       topic?: str}
    Rows land in `finding_unit` (exact per-unit/per-word recall for future diff diagnostics)
    AND in `finding` (so knowledge_playbook and the fuzzy search keep seeing them). Claims
    about a unit you did not close are the most valuable ones: they are what stops the next
    wave from re-walking the same wall.
    """
    import time

    # DEFECT #1813: under a running factory a writer can hold project.db past _write_con's
    # 4 s busy window, and the whole wave report is lost on the first "database is locked".
    # Retry with a growing busy window; a lock that survives all attempts still raises, so
    # this never turns a write failure into a silent success.
    con = None
    for attempt in range(4):
        try:
            con = _write_con(busy_ms=4000 + attempt * 4000)
            break
        except Exception as _lock_exc:  # noqa: BLE001
            if "locked" not in str(_lock_exc).lower() or attempt == 3:
                raise
            time.sleep(0.25 * (attempt + 1))
    ts = time.time()
    kept, skipped = 0, []
    per_unit: dict[str, int] = {}
    unclassified: list[str] = []
    for i, row in enumerate(findings or []):
        if not isinstance(row, dict):
            skipped.append({"index": i, "why": "not an object"})
            continue
        claim = (row.get("claim") or "").strip()
        if not claim:
            skipped.append({"index": i, "why": "claim is required"})
            continue
        unit = (row.get("unit") or "").strip()
        module = (row.get("module") or "").strip()
        if ":" in unit:
            module, _, unit = unit.partition(":")
        klass = (row.get("klass") or "general").strip()
        if klass not in _FINDING_CLASSES:
            # A free-form class is still evidence; store it and say it was not in the
            # vocabulary. Skipping the row lost the finding entirely.
            unclassified.append(klass)
        confidence = (row.get("confidence") or "medium").strip()
        if confidence not in ("low", "medium", "high"):
            confidence = "medium"
        off = row.get("offset")
        if off is not None:
            try:
                off = int(off)
            except (TypeError, ValueError):
                skipped.append({"index": i, "why": "offset is not an integer"})
                continue
        recipe = (row.get("recipe") or "").strip()
        evidence = (row.get("evidence") or "").strip()
        source = (row.get("source") or "").strip()
        topic = (row.get("topic") or f"wave:{klass}").strip()
        label = f"{module}:{unit}" if unit else "general"
        text = f"[{label}] {claim}"
        con.execute(
            "INSERT INTO finding(ts, topic, claim, evidence, confidence) VALUES(?,?,?,?,?)",
            (ts, topic, text, evidence, confidence))
        con.execute(
            "INSERT INTO finding_unit(ts, module, unit, klass, off, topic, claim, evidence, "
            "confidence, recipe, source, wave, author) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (ts, module, unit, klass, off, topic, claim, evidence, confidence, recipe,
             source, wave, "mcp:wave_findings"))
        kept += 1
        per_unit[label] = per_unit.get(label, 0) + 1
    for attempt in range(4):
        try:
            con.commit()
            break
        except Exception as _lock_exc:  # noqa: BLE001
            if "locked" not in str(_lock_exc).lower() or attempt == 3:
                raise
            time.sleep(0.25 * (attempt + 1))
    total = con.execute("SELECT COUNT(*) FROM finding_unit").fetchone()[0]
    return {"recorded": kept, "skipped": skipped, "bags_total": total,
            "per_unit": per_unit, "wave": wave,
            **({"unclassified_klasses": sorted(set(unclassified))} if unclassified else {}),
            "note": ("These rows are what the next wave's per-word diagnostics will show as "
                     "`guess[wave_finding]` - write the blocker even when the unit did not "
                     "close; that is the part that saves the next agent time.")}


def findings_query(unit: str | None = None, module: str | None = None,
                   klass: str | None = None, text: str | None = None,
                   limit: int = 50) -> dict:
    """Read back what past waves recorded - structured rows first, free-text findings second."""
    con = _ensure_finding_unit(db.connect())
    con.row_factory = sqlite3.Row
    where, args = [], []
    if unit:
        if ":" in unit:
            module, _, unit = unit.partition(":")
        where.append("unit = ?")
        args.append(unit)
    if module:
        where.append("(module = ? OR module = '')")
        args.append(module)
    if klass:
        where.append("klass = ?")
        args.append(klass)
    if text:
        where.append("(claim LIKE ? OR evidence LIKE ?)")
        args += [f"%{text}%", f"%{text}%"]
    sql = ("SELECT ts, module, unit, klass, off, claim, evidence, confidence, recipe, wave "
           "FROM finding_unit")
    if where:
        sql += " WHERE " + " AND ".join(where)
    sql += " ORDER BY ts DESC LIMIT ?"
    rows = [dict(r) for r in con.execute(sql, (*args, min(int(limit), 500)))]
    legacy = []
    if text or unit:
        pat = f"%{text or unit}%"
        legacy = [dict(r) for r in con.execute(
            "SELECT ts, topic, claim, evidence, confidence FROM finding "
            "WHERE claim LIKE ? OR evidence LIKE ? ORDER BY ts DESC LIMIT ?",
            (pat, pat, min(int(limit), 100)))]
    # `count` reported only the structured rows; a unit with four legacy findings answered
    # count:0 and read as "no findings" (lane22). Count both, and say which.
    return {"structured": rows, "legacy": legacy, "count": len(rows) + len(legacy),
            "structured_count": len(rows), "legacy_count": len(legacy)}


def drain_status() -> dict:
    """What the install queue is doing right now, and what is left in it.

    One call instead of a shell pipeline: phase and last event from the watchdog's status file,
    how many manifests are pending, how many of their units are genuinely unmatched, and the
    current matched totals. A wave or an operator should never have to poll the filesystem to know
    whether the drain is working, stuck, or idle.
    """
    import json  # noqa: PLC0415
    import sqlite3  # noqa: PLC0415
    from pathlib import Path  # noqa: PLC0415
    queue = Path("build/scratch/queue")
    out: dict = {}
    try:
        out.update(json.loads((queue / "status.json").read_text()))
    except (OSError, ValueError):
        out["phase"] = "unknown"
    manifests = sorted(queue.glob("pending/*.json"))
    out["pending_manifests"] = len(manifests)
    try:
        conn = sqlite3.connect("file:scratch/data/project.db?mode=ro", uri=True)
        matched = {(m, n) for m, n in conn.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        size = {(m, n): b for m, n, b in conn.execute(
            "SELECT module, name, text_size FROM unit")}
        total = conn.execute("SELECT count(*), coalesce(sum(text_size),0) FROM unit").fetchone()
        got = conn.execute(
            "SELECT count(*), coalesce(sum(text_size),0) FROM unit WHERE status='matched'").fetchone()
    except Exception as exc:  # noqa: BLE001
        return {**out, "error": str(exc)}
    seen: set[tuple[str, str]] = set()
    bytes_left = 0
    for path in manifests:
        try:
            entries = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        for e in entries:
            unit = e.get("unit", "")
            module, _, name = unit.rpartition(":")
            if not name:
                module, name = e.get("module", "main"), unit
            key = (module or "main", name)
            if key not in matched:
                seen.add(key)
    bytes_left = sum(size.get(k, 0) for k in seen)
    out.update({
        "units": total[0], "text_bytes": total[1],
        "matched_units": got[0], "matched_bytes": got[1],
        "pct": round(100.0 * got[1] / total[1], 2) if total[1] else 0.0,
        "queued_unmatched_units": len(seen), "queued_unmatched_bytes": bytes_left,
    })
    return out
