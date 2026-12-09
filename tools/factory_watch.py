#!/usr/bin/env python3
"""Live terminal dashboard for all three factories.

The watcher is READ-ONLY: it opens the project database with `mode=ro`, never
claims a unit, never writes a row, and never starts a build or an install.  It
shows the candidate factory, the monkey factory and the smart-loop companion,
each with its own work table; `Enter` expands the selected row of the focused
table into that unit's body and diff, in place.

KEYS
    q                 quit                       p        pause/resume sampling
    Tab / 1 / 2 / 3   focus factory/monkey/smart  w        collapse the FOCUSED work
                                                     table
    W                 collapse all three work tables at once
    ↑/↓ j/k           move the selection         Enter    expand the focused row
    PgUp/PgDn wheel   scroll (the wheel never moves the selection)
                                                 Esc      close details / unpin
    d diff   s score   c 100%   n near   a accept   e events   m smart block
                                                     u        run summary on/off
                                                     r        refresh now

    python3 tools/factory_watch.py
    python3 tools/factory_watch.py --interval 1
    python3 tools/factory_watch.py --factory-unit main:fn_8017AF20
    python3 tools/factory_watch.py --monkey-unit m9:fn_12_1CCAC
    python3 tools/factory_watch.py --once
    python3 tools/factory_watch.py --once --json
    python3 tools/factory_watch.py --self-test

The live view needs a TTY.  `--once` prints a snapshot and `--json` emits the
same data for scripts.  `factory_activity` and `monkey_progress` are written by
the factories at stage boundaries; when they are absent the watcher falls back
to the last candidate/result row.

Each work row carries an IMPR cell (also `improved` in `--json`): whether the
body the stage just measured is BETTER, the SAME, or WORSE than the unit's best
previously measured body (▲/=/▼ with the seq_exact delta, or `new` when the unit
had no earlier measurement).  A stage that reports a low tuple for a unit that
already holds a 100% stored body therefore reads ▼, which is the signal that the
row is not worth attention.
"""
from __future__ import annotations

import argparse
import curses
import difflib
import json
import os
import re
import shutil
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
FACTORY_LOCK = ROOT / "build" / "scratch" / "queue" / "factory.loop.lock"
MONKEY_LOCK = ROOT / "build" / "scratch" / "queue" / "monkey.lock"
SMART_LOCK = ROOT / "build" / "scratch" / "queue" / "smart_loop.lock"
ACTIVE_WINDOW = 300.0
EVENT_WINDOW = 3600.0


# ------------------------------------------------------------------ db helpers

def _connect(path: Path | None = None) -> sqlite3.Connection:
    con = sqlite3.connect(f"file:{path or DB}?mode=ro", uri=True, timeout=5)
    con.row_factory = sqlite3.Row
    try:
        con.execute("PRAGMA busy_timeout=2000")
    except sqlite3.Error:
        pass
    return con


def _rows(con, sql: str, args=()) -> list[dict]:
    try:
        return [dict(r) for r in con.execute(sql, args)]
    except sqlite3.Error:
        return []


def _one(con, sql: str, args=()):
    rows = _rows(con, sql, args)
    return rows[0] if rows else None


def _pid_alive(pid) -> bool:
    try:
        pid = int(pid)
    except (TypeError, ValueError):
        return False
    if pid <= 0:
        return False
    try:
        os.kill(pid, 0)
        return True
    except OSError:
        return False


def _lock_pid(path: Path) -> int | None:
    try:
        return int(path.read_text().strip().split()[0])
    except (OSError, ValueError):
        return None


def _heartbeat(con, table: str) -> dict | None:
    return _one(con, f"SELECT * FROM {table} ORDER BY ts DESC LIMIT 1")


def _f(value, default: float = 0.0) -> float:
    try:
        return float(value)
    except (TypeError, ValueError):
        return default


def _ago(ts, now) -> float | None:
    try:
        return round(now - float(ts), 1)
    except (TypeError, ValueError):
        return None


def _tuple(value) -> list:
    if isinstance(value, (list, tuple)):
        return [value[0] if len(value) > 0 else 0,
                value[1] if len(value) > 1 else 0,
                value[2] if len(value) > 2 else None,
                value[3] if len(value) > 3 else None]
    try:
        obj = json.loads(value or "[]")
        return _tuple(obj)
    except (TypeError, ValueError):
        return [0, 0, None, None]


def _fmt_tuple(value) -> str:
    t = _tuple(value)
    seq = "?" if t[2] is None else f"{float(t[2]):.1f}"
    fold = "?" if t[3] is None else f"{float(t[3]):.1f}"
    return f"s{int(t[0] or 0)} m{int(t[1] or 0)} seq {seq} fold {fold}"


def _pair_tuple(value) -> str:
    """Compact size/bag plus the two percentages, for width-constrained tables."""
    t = _tuple(value)
    seq = "?" if t[2] is None else f"{float(t[2]):.1f}"
    fold = "?" if t[3] is None else f"{float(t[3]):.1f}"
    return f"s{int(t[0] or 0)} m{int(t[1] or 0)} {seq}/{fold}"


def _tuple_delta(cur, prev) -> str:
    a, b = _tuple(cur), _tuple(prev)
    bits = []
    if int(a[0] or 0) != int(b[0] or 0):
        bits.append(f"size {int(b[0] or 0)}->{int(a[0] or 0)}")
    if int(a[1] or 0) != int(b[1] or 0):
        bits.append(f"multi {int(b[1] or 0)}->{int(a[1] or 0)}")
    for idx, name in ((2, "seq"), (3, "fold")):
        try:
            d = float(a[idx]) - float(b[idx])
        except (TypeError, ValueError):
            continue
        if abs(d) >= 0.05:
            bits.append(f"{name} {d:+.1f}")
    return ", ".join(bits)


def _row_tuple(row: dict) -> list[float | None]:
    """A work row's progress tuple, from its own columns or its serialised `tuple`."""
    values: list = [row.get("size_equal"), row.get("multiset_equal"),
                    row.get("seq_exact"), row.get("folded_exact")]
    if all(v is None for v in values) and row.get("tuple"):
        values = _tuple(row.get("tuple"))
    values = (values + [None, None, None, None])[:4]
    out: list[float | None] = []
    for value in values:
        try:
            out.append(None if value is None else float(value))
        except (TypeError, ValueError):
            out.append(None)
    return out


def _improvement(con, rows: list[dict]) -> dict[str, dict]:
    """Did THIS stage's body beat the unit's previous best? (IMPR column)

    The work tables show what the stage just measured, but not whether that measurement is
    progress: a row can read `seq 48.0` while the unit already has a stored body at 73 and be
    a regression the operator cannot see.  Compare each live row's tuple against the best
    `body_measure` row for the same unit measured BEFORE it, using the same ordering the
    factory ranks by (size_equal, multiset_equal, seq_exact, folded_exact).

    `state` is one of better / same / worse / new (no earlier measurement), and `delta` is the
    seq_exact difference when both sides carry one.  The query is per visible row only (the
    tables cap at eight) and hits `body_measure_unit_ts(unit, ts)`.
    """
    out: dict[str, dict] = {}
    for row in rows:
        unit = row.get("unit")
        if not unit or unit in out:
            continue
        cur = _row_tuple(row)
        ts = row.get("ts") or 0
        try:
            prev = con.execute(
                "SELECT size_equal, multiset_equal, seq_exact, folded_exact "
                "FROM body_measure WHERE unit=? AND ts<? "
                "ORDER BY size_equal DESC, multiset_equal DESC, "
                "COALESCE(seq_exact,-1) DESC, COALESCE(folded_exact,-1) DESC LIMIT 1",
                (unit, ts)).fetchone()
        except sqlite3.Error:
            prev = None
        if not prev:
            out[unit] = {"state": "new", "delta": None}
            continue
        prev_t = [(-1.0 if v is None else float(v)) for v in prev]
        cur_t = [(-1.0 if v is None else v) for v in cur]
        delta = None
        if cur[2] is not None and prev[2] is not None:
            delta = float(cur[2]) - float(prev[2])
        # WHICH axis moved matters: a body can gain seq_exact while losing size_equal, and a
        # cell that printed "▼ +6.6" (a down arrow beside a gain) read as a bug. Name the axis
        # that decided the verdict.
        axis = None
        for idx, name in ((0, "size"), (1, "multi"), (2, "seq"), (3, "fold")):
            if cur_t[idx] != prev_t[idx]:
                axis = name
                break
        if cur_t > prev_t:
            out[unit] = {"state": "better", "delta": delta, "axis": axis}
        elif cur_t == prev_t:
            out[unit] = {"state": "same", "delta": 0.0 if delta is not None else None,
                         "axis": None}
        else:
            out[unit] = {"state": "worse", "delta": delta, "axis": axis}
    return out


def _impr_text(info: dict | None) -> str:
    """One compact cell: did the body improve on the unit's previous best?"""
    if not info:
        return "?"
    state = info.get("state")
    if state == "new":
        return "new"
    if state == "same":
        return "="
    mark = "▼" if state == "worse" else "▲"
    axis = info.get("axis")
    # A size/multiset move outranks the numeric delta: printing "▼ +6.6" (down arrow, positive
    # seq) looked like a contradiction, when the body actually lost size_equal.
    if axis in ("size", "multi"):
        return f"{mark} {axis}"
    delta = info.get("delta")
    if delta is None:
        return mark
    return f"{mark} {delta:+.1f}"


def _read_body(path: str | None, limit: int = 60) -> tuple[str, bool]:
    if not path:
        return "", False
    target = Path(path)
    if not target.is_absolute():
        target = ROOT / target
    try:
        text = target.read_text(errors="replace")
    except OSError:
        return "", False
    lines = text.splitlines()
    return "\n".join(lines[:limit]), len(lines) > limit


def _body_slice(text: str, limit: int = 120) -> tuple[str, bool]:
    """Skip the prelude so the pane shows the function body, not the extern block."""
    if not text:
        return "", False
    lines = text.splitlines()
    start = 0
    for i, line in enumerate(lines):
        stripped = line.strip()
        if (stripped.startswith("asm ") or stripped.startswith("__asm")) and "{" in line:
            start = i
            break
        if re.search(r"\)\s*\{\s*$", line) and not line.lstrip().startswith(("if ", "for ",
                                                                            "while ", "switch ")):
            start = i
            break
    body = lines[start:]
    return "\n".join(body[:limit]), len(body) > limit


def _sha_text(text: str) -> str:
    import hashlib  # noqa: PLC0415
    return hashlib.sha1(text.encode("utf-8", "replace")).hexdigest()


# ------------------------------------------------------------------ snapshot

def _scoreboard(con, now: float) -> dict:
    """Current project scoreboard, read from the unit census; no progress sampling."""
    row = _one(con, """
        SELECT COALESCE(SUM(text_size),0) total_code,
               COALESCE(SUM(CASE WHEN status='matched' THEN text_size END),0) code_bytes,
               COALESCE(SUM(data_size),0) total_data,
               COALESCE(SUM(CASE WHEN status='matched' THEN data_size END),0) data_bytes,
               COUNT(*) total_units,
               COALESCE(SUM(CASE WHEN status='matched' THEN 1 ELSE 0 END),0) matched_units
        FROM unit""") or {}
    total = row.get("total_code") or 0
    matched = row.get("code_bytes") or 0
    total_data = row.get("total_data") or 0
    matched_data = row.get("data_bytes") or 0
    total_units = row.get("total_units") or 0
    matched_units = row.get("matched_units") or 0
    samples = _rows(con, "SELECT ts, code_pct, code_bytes, matched_units FROM progress "
                         "ORDER BY ts DESC LIMIT 2")
    last = samples[0] if samples else {}
    prev = samples[1] if len(samples) > 1 else {}
    delta_bytes = (matched - (prev.get("code_bytes") or matched)) if prev else 0
    delta_units = (matched_units - (prev.get("matched_units") or matched_units)) if prev else 0
    modules = _rows(con, """
        SELECT module,
               COALESCE(SUM(text_size),0) total,
               COALESCE(SUM(CASE WHEN status='matched' THEN text_size END),0) matched,
               COUNT(*) total_units,
               COALESCE(SUM(CASE WHEN status='matched' THEN 1 ELSE 0 END),0) matched_units
        FROM unit GROUP BY module ORDER BY total DESC""")
    for item in modules:
        item["code_pct"] = (100.0 * (item.get("matched") or 0) / item["total"]
                            if item.get("total") else 0.0)
    installs = _rows(con, "SELECT ts, units, installed, verdict FROM integration "
                          "ORDER BY ts DESC LIMIT 5")
    for item in installs:
        item["age_s"] = _ago(item.get("ts"), now)
    # Hypothetical completion: if every remaining unit landed at its current best
    # folded_exact, what share of the code bytes would be exact?  A unit with no stored
    # body contributes 0, so the number is a floor on the frontier's quality, not a wish.
    rem = _one(con, """
        WITH open AS (
            SELECT module||':'||name AS unit, text_size
            FROM unit
            WHERE status!='matched' AND kind='code' AND text_size>0
        ), best AS (
            SELECT c.unit, c.folded_exact,
                   ROW_NUMBER() OVER (
                       PARTITION BY c.unit
                       ORDER BY COALESCE(c.asm_block,0) ASC, c.size_equal DESC,
                                c.multiset_equal DESC, COALESCE(c.seq_exact,-1) DESC,
                                COALESCE(c.folded_exact,-1) DESC, c.ts DESC
                   ) AS rn
            FROM candidate c JOIN open o ON o.unit=c.unit
        )
        SELECT COUNT(*) units,
               COALESCE(SUM(o.text_size),0) bytes,
               COALESCE(SUM(COALESCE(b.folded_exact,0) * o.text_size),0) weighted
        FROM open o
        LEFT JOIN best b ON b.unit=o.unit AND b.rn=1""") or {}
    remaining_units = rem.get("units") or 0
    remaining_bytes = rem.get("bytes") or 0
    remaining_weighted = rem.get("weighted") or 0
    remaining_score = (remaining_weighted / remaining_bytes if remaining_bytes else 0.0)
    hypothetical_pct = (100.0 * (matched + remaining_weighted / 100.0) / total
                        if total else 0.0)
    return {
        "total_code": total, "code_bytes": matched,
        "code_pct": 100.0 * matched / total if total else 0.0,
        "total_data": total_data, "data_bytes": matched_data,
        "data_pct": 100.0 * matched_data / total_data if total_data else 0.0,
        "total_units": total_units, "matched_units": matched_units,
        "unit_pct": 100.0 * matched_units / total_units if total_units else 0.0,
        "remaining_units": remaining_units, "remaining_bytes": remaining_bytes,
        "remaining_score": remaining_score, "hypothetical_pct": hypothetical_pct,
        "delta_bytes": delta_bytes, "delta_units": delta_units,
        "last_sample_ts": last.get("ts") if last else None,
        "last_sample_pct": last.get("code_pct") if last else None,
        "modules": modules[:6], "installs": installs,
    }


def _bar(pct: float, width: int = 24) -> str:
    filled = max(0, min(width, int(round((pct or 0.0) / 100.0 * width))))
    return "[" + "#" * filled + "-" * (width - filled) + "]"


def _sweep(con, now: float) -> dict:
    """How far along the current candidate-factory sweep is.

    `wave_plan` is written by candidate_factory when it starts a wave (wave, selected,
    workers, budget); `candidate` holds one row per unit the wave has FINISHED.  Progress is
    therefore `distinct units in the wave / selected`, both real numbers - not an estimate
    from the scoreboard.  The rate is measured over the wave's own elapsed time, so the ETA
    reflects this run rather than a historical average.
    """
    plan = None
    try:
        plan = _one(con, "SELECT wave, ts, selected, workers, budget_s, rounds, order_ "
                         "FROM wave_plan ORDER BY ts DESC LIMIT 1")
    except sqlite3.Error:
        plan = None  # table not created yet (a factory that predates this row)
    if not plan:
        # Fallback: the newest wave that actually wrote rows, with the open-unit count as a
        # denominator. Less exact (a unit may have installed since), but never blank.
        row = _one(con, "SELECT wave, MIN(ts) first_ts, COUNT(DISTINCT unit) units "
                        "FROM candidate GROUP BY wave ORDER BY MAX(ts) DESC LIMIT 1")
        if not row:
            return {}
        total = _one(con, "SELECT COUNT(*) n FROM unit") or {}
        plan = {"wave": row["wave"], "ts": row["first_ts"], "selected": None,
                "workers": None, "order_": ""}
    wave = plan["wave"]
    done = _one(con, "SELECT COUNT(DISTINCT unit) n, MAX(ts) last_ts FROM candidate "
                     "WHERE wave=?", (wave,)) or {}
    plan_ts = float(plan.get("ts") or 0)
    # PROGRESS HAS THREE SOURCES, and reading only `candidate` made a running
    # `factory_loop.py` look idle: candidate_factory appends a `candidate` row per finished
    # unit, but factory_loop writes `factory_activity` at stage boundaries and measures into
    # `body_measure`, so a lane-scoped pass showed 0/50 for its whole life while it was
    # working.  Count the union, and include every unit measured since this pass started
    # whichever wave name the writer used.
    progress: set[str] = set()
    last_ts = done.get("last_ts")
    for sql in ("SELECT DISTINCT unit FROM candidate WHERE wave=?",
                "SELECT DISTINCT unit FROM factory_activity WHERE wave=?"):
        try:
            progress |= {r["unit"] for r in _rows(con, sql, (wave,))}
        except sqlite3.Error:
            pass
    if plan_ts:
        try:
            for r in _rows(con, "SELECT DISTINCT unit, MAX(ts) last FROM body_measure "
                                "WHERE ts>=? GROUP BY unit", (plan_ts,)):
                progress.add(r["unit"])
                if r.get("last"):
                    last_ts = max(last_ts or 0, float(r["last"]))
        except sqlite3.Error:
            pass
    finished = max(int(done.get("n") or 0), len(progress))
    selected = int(plan.get("selected") or 0)
    # A lane-scoped pass plans a full sweep (50) but works only its claimed subset; using the
    # plan as the denominator made 4 done units read 8% of 50 instead of 4 of 6.
    claimed = 0
    try:
        claimed_units = {r["unit"] for r in _rows(
            con, "SELECT unit FROM lane_claim WHERE expires_at>?", (now,))}
        claimed = len(claimed_units)
    except sqlite3.Error:
        claimed_units = set()
        claimed = 0
    # The pass scope comes from the heartbeat's own words. Live leases are NOT a scope: other
    # lanes hold leases all the time, and treating them as this pass's denominator made a
    # 50-unit pass report "13/13".
    scoped = _claimed_in_note(con)
    if scoped:
        # A lane-scoped pass only owes progress on the units it claimed; counting everything
        # measured since the pass started let a 6-unit pass read "12/12 done".
        within = progress & claimed_units
        if within:
            finished = len(within)
    if scoped and (not selected or scoped < selected):
        selected = max(scoped, finished)
    elif selected and finished > selected:
        selected = finished
    elapsed = max(0.0, now - plan_ts)
    rate = (finished / (elapsed / 60.0)) if elapsed > 30 and finished else 0.0
    pct = min(100.0, (100.0 * finished / selected)) if selected else 0.0
    eta_s = ((selected - finished) / rate * 60.0) if rate > 0 and selected else None
    last_age = _ago(last_ts, now)
    # Liveness is the pass, not the last candidate row: factory_activity/body_measure rows and
    # the pass start are all evidence that something is happening.
    if plan_ts:
        started_age = _ago(plan_ts, now)
        if started_age is not None:
            last_age = started_age if last_age is None else min(last_age, started_age)
    if last_age is not None:
        last_age = max(0.0, last_age)
    return {
        "wave": wave, "selected": selected, "finished": finished, "pct": pct,
        "elapsed_s": elapsed, "rate_per_min": rate, "eta_s": eta_s,
        "workers": plan.get("workers"), "order": plan.get("order_") or "",
        "last_age_s": last_age,
        # A sweep that has written nothing for ten minutes is not "running".
        "live": last_age is not None and last_age < 600,
        "planned": bool(selected),
    }


def _claimed_in_note(con) -> int:
    """`lane-scoped pass over N claimed unit(s)` from the factory heartbeat, if present.

    factory_loop states its own scope in the note; reading it is cheaper and more accurate
    than inferring the denominator from leases, which expire mid-pass.
    """
    try:
        row = _one(con, "SELECT note FROM factory_heartbeat ORDER BY ts DESC LIMIT 1") or {}
    except sqlite3.Error:
        return 0
    match = re.search(r"over (\d+) claimed unit", str(row.get("note") or ""))
    return int(match.group(1)) if match else 0


def _tuple_best(rows: list[dict]) -> dict[str, tuple]:
    """unit -> its best progress key among `rows` (the RUN table's ordering)."""
    best: dict[str, tuple] = {}
    for r in rows:
        unit = r.get("unit")
        if not unit:
            continue
        key = _run_key(r)
        if unit not in best or key > best[unit]:
            best[unit] = key
    return best


def _sweep_impact(con, wave: str) -> dict:
    """What this wave has actually moved: improved, closed, installable, first-measured.

    IMPROVED is the OBJECTIVE TUPLE (admissibility, size, bag, seq, folded), not `seq_exact`.
    MEASURED 2026-12-04 (auto261_202013): main:fn_801D027C moved (0,0,84.50,84.50) ->
    (1,0,45.28,79.18) - the size_equal half of the install tuple, the thing the factory
    exists to find - and this pane reported `IMPROVED 0` while the RUN pane reported
    `improved 1/7` about the same wave.  A seq-only comparison hides every size/bag gain
    behind the seq loss that usually pays for it, and the sweep table is the one the
    operator watches.  The gate that decides whether `--while-progress` continues
    (`factory_loop.pass_progress`) already compares the tuple; this pane now uses the same
    ordering, so the table and the loop cannot disagree about a wave.
    """
    if not wave:
        return {}
    try:
        rows = _rows(con, """
            SELECT unit, wave, asm_block, size_equal, multiset_equal, seq_exact,
                   folded_exact FROM candidate
            WHERE wave=? OR (wave<>? AND unit IN (SELECT unit FROM candidate WHERE wave=?))""",
                     (wave, wave, wave))
    except sqlite3.Error:
        rows = []
    w_best = _tuple_best([r for r in rows if r.get("wave") == wave])
    p_best = _tuple_best([r for r in rows if r.get("wave") != wave])
    # factory_loop does not append `candidate` rows while it works - it records stages in
    # `factory_activity` - so IMPROVED/CLOSED read 0 for a pass that is still running.
    # Measure both and report whichever has seen more of this wave.
    try:
        act = _rows(con, "SELECT unit, size_equal, multiset_equal, seq_exact, folded_exact "
                         "FROM factory_activity WHERE wave=?", (wave,))
    except sqlite3.Error:
        act = []
    a_best = _tuple_best(act)
    by_activity = len(a_best) > len(w_best)
    if by_activity:
        w_best = a_best
        first = _one(con, "SELECT MIN(ts) ts FROM factory_activity WHERE wave=?", (wave,)) or {}
        marks = ",".join("?" * len(a_best))
        try:
            before = _rows(con, "SELECT unit, asm_block, size_equal, multiset_equal, "
                                "seq_exact, folded_exact FROM candidate "
                                f"WHERE ts<? AND unit IN ({marks})",
                           [float(first.get("ts") or 0.0), *a_best])
        except sqlite3.Error:
            before = []
        p_best = _tuple_best(before)
    units = len(w_best)
    improved = sum(1 for u, k in w_best.items() if u in p_best and k > p_best[u])
    first_measured = sum(1 for u in w_best if u not in p_best)
    table = "factory_activity" if by_activity else "candidate"
    closed = _one(con, f"""
        SELECT COUNT(*) n FROM (
            SELECT DISTINCT x.unit FROM {table} x
            JOIN unit u ON (u.module||':'||u.name)=x.unit
            WHERE x.wave=? AND u.status='matched')""", (wave,)) or {}
    inst = _one(con, """
        SELECT COUNT(DISTINCT c.unit) n,
               COUNT(DISTINCT CASE WHEN u.status!='matched' THEN c.unit END) open
        FROM candidate c JOIN unit u ON (u.module||':'||u.name)=c.unit
        WHERE c.wave=? AND c.installable=1""", (wave,)) or {}
    return {"units": units,
            "improved": improved,
            "first_measured": first_measured,
            "closed": int(closed.get("n") or 0),
            "installable": int(inst.get("n") or 0),
            "installable_open": int(inst.get("open") or 0)}


def _sweep_impact_line(im: dict) -> str:
    if not im:
        return ""
    return (f"IMPACT  improved {im['improved']:5d}   closed {im['closed']:4d}   "
            f"installable {im['installable']:4d} ({im['installable_open']} still open)   "
            f"first-measured {im['first_measured']:4d}   "
            f"of {im['units']} finished units")


def _eta_text(eta_s) -> str:
    if eta_s is None:
        return "--"
    eta_s = float(eta_s)
    if eta_s >= 3600:
        return f"{int(eta_s // 3600)}h{int(eta_s % 3600 // 60):02d}m"
    return f"{int(eta_s // 60)}m{int(eta_s % 60):02d}s"


SWEEP_HEADERS = ["WAVE", "PROGRESS", "DONE/TOTAL", "PCT", "U/MIN", "ETA",
                 "IMPROVED", "CLOSED", "YIELD/100", "INSTALLABLE", "FIRST", "LAST ROW"]
SWEEP_WIDTHS = [18, 52, 12, 7, 7, 8, 9, 8, 10, 15, 6, 9]


def _sweep_cells(sw: dict, im: dict) -> list[str]:
    """One row: the sweep's position and what it has moved, side by side."""
    last = sw.get("last_age_s")
    return [
        sw.get("wave") or "-",
        _bar(sw.get("pct") or 0.0, 52),
        (f"{sw.get('finished') or 0}/{sw.get('selected')}" if sw.get("planned")
         else f"{sw.get('finished') or 0}/?"),
        f"{sw.get('pct') or 0.0:.1f}%",
        f"{sw.get('rate_per_min') or 0.0:.1f}",
        _eta_text(sw.get("eta_s")),
        # The denominator is part of the claim: `1/7` says the wave found one gain among
        # seven measured units, where a bare `1` next to the SWEEP row's 79/79 read like a
        # different population (defect: the row's finished count includes every unit measured
        # since the pass started, while IMPROVED is measured over the pass's own units).
        (f"{im.get('improved', 0)}/{im.get('units', 0)}" if im.get("units") else "-"),
        str(im.get("closed", "-")),
        # UTILITY, not throughput: units the wave MOVED per 100 it finished. A sweep that
        # finishes 1,000 units and moves none has a yield of 0 however fast it ran.
        (f"{(100.0 * ((im.get('improved') or 0) + (im.get('closed') or 0))
             / im['units']):.1f}" if im.get("units") else "-"),
        f"{im.get('installable', '-')} ({im.get('installable_open', '-')} open)",
        str(im.get("first_measured", "-")),
        "--" if last is None else f"{last:.0f}s",
    ]


def _sweep_line(sw: dict) -> str:
    if not sw or not sw.get("wave"):
        return "SWEEP  (no wave recorded yet)"
    eta = sw.get("eta_s")
    eta_txt = ("--" if eta is None else
               (f"{int(eta // 3600)}h{int(eta % 3600 // 60):02d}m" if eta >= 3600
                else f"{int(eta // 60)}m{int(eta % 60):02d}s"))
    total = f"{sw['finished']}/{sw['selected']}" if sw.get("planned") else f"{sw['finished']}/?"
    last = sw.get("last_age_s")
    return (f"SWEEP  {sw['wave']}  {_bar(sw.get('pct') or 0.0, 28)}  {total}  "
            f"{sw.get('pct') or 0.0:5.1f}%  {sw.get('rate_per_min') or 0.0:5.1f} u/min  "
            f"ETA {eta_txt}  workers {sw.get('workers') or '-'}  order {sw.get('order') or '-'}"
            f"  last row {('?' if last is None else f'{last:.0f}s')} ago")


RUN_SPARK = "▁▂▃▄▅▆▇█"


def _dur(seconds) -> str:
    try:
        seconds = max(0.0, float(seconds))
    except (TypeError, ValueError):
        return "--"
    if seconds >= 86400:
        return f"{int(seconds // 86400)}d{int(seconds % 86400 // 3600):02d}h"
    if seconds >= 3600:
        return f"{int(seconds // 3600)}h{int(seconds % 3600 // 60):02d}m"
    return f"{int(seconds // 60)}m{int(seconds % 60):02d}s"


def _spark(values, width: int = 72) -> str:
    """One-line density strip; down-sample by MAX so a one-pass spike survives."""
    vals = [max(0.0, _f(v)) for v in (values or [])]
    if not vals:
        return ""
    if len(vals) > width:
        step = len(vals) / float(width)
        vals = [max(vals[int(i * step):max(int((i + 1) * step), int(i * step) + 1)])
                for i in range(width)]
    hi = max(vals) or 1.0
    top = len(RUN_SPARK) - 1
    return "".join(RUN_SPARK[min(top, int(round(v / hi * top)))] for v in vals)


def _wave_prefix(wave: str) -> str:
    """`auto254_153346` / `auto254_153346-stored` -> `auto254`."""
    match = re.match(r"^(.*)_\d{6}(?:-.*)?$", str(wave or ""))
    return match.group(1) if match else ""


def _wave_parent(wave: str) -> str:
    """`auto254_153346-piece` -> `auto254_153346` (the pass a sub-wave belongs to)."""
    return str(wave or "").split("-", 1)[0]


def _current_run_prefix(con) -> str:
    """The prefix of the newest pass, i.e. the run the operator is watching now."""
    for sql in ("SELECT wave FROM candidate_wave ORDER BY started DESC LIMIT 1",
                "SELECT wave FROM wave_plan ORDER BY ts DESC LIMIT 1",
                "SELECT wave FROM candidate ORDER BY ts DESC LIMIT 1",
                "SELECT wave FROM factory_heartbeat WHERE wave<>'' ORDER BY ts DESC LIMIT 1"):
        row = _one(con, sql)
        prefix = _wave_prefix((row or {}).get("wave"))
        if prefix:
            return prefix
    return ""


def _run_key(row) -> tuple:
    """Run-level comparison key: admissibility, size, bag, seq, folded.

    Blocks are deliberately excluded.  A row written before the residual-block counter
    existed carries 0, and reading that as "fewer blocks" makes every later body look
    like a regression; the block count is shown separately when it is meaningful.
    """
    return (0 if row.get("asm_block") else 1,
            1 if row.get("size_equal") else 0,
            1 if row.get("multiset_equal") else 0,
            round(_f(row.get("seq_exact"), -1.0), 4),
            round(_f(row.get("folded_exact"), -1.0), 4))


def _run_summary(con, now: float) -> dict:
    """What the WHOLE current run has moved, not what the newest pass claims.

    A pass can report a "gain" against a prior body whose path was invalidated, or by
    cycling several stored bodies through one unit; neither is progress for the run.
    This compares every run body against the best body the same unit held BEFORE the
    run's first pass, then reports:

      improved   units whose best run body beats their run-start baseline
      gain event one per pass on which a unit set a new run-wide best
      churn      units re-measured many times without ever beating the baseline
      first      units with no pre-run body at all
      regressed  units whose best run body is below the baseline

    It also returns per-pass gain and measurement series for the sparkline.  The
    comparison key omits `residual_blocks` (see `_run_key`), so a pre-run row from
    before the block counter existed cannot invent a regression.
    """
    prefix = _current_run_prefix(con)
    if not prefix:
        return {}
    # Main passes only for the denominator; sub-waves (`-stored`, `-piece`) are spend
    # inside a pass, not extra passes.
    pattern = prefix + "_[0-9][0-9][0-9][0-9][0-9][0-9]"
    waves = _rows(con, "SELECT wave, started, finished, units, exact, installable, "
                       "new_installable, cpu_s FROM candidate_wave "
                       "WHERE wave GLOB ? ORDER BY started", (pattern,))
    if not waves:
        waves = _rows(con, "SELECT wave, MIN(ts) started, NULL finished, "
                           "COUNT(DISTINCT unit) units, 0 exact, 0 installable, "
                           "0 new_installable, 0 cpu_s FROM candidate "
                           "WHERE wave GLOB ? GROUP BY wave ORDER BY started", (pattern,))
    if not waves:
        return {}
    starts = [float(w["started"]) for w in waves if w.get("started")]
    started = min(starts) if starts else now
    # A resumable wave is stamped `started` when the supervisor adopts it, which can be
    # after its first child row.  Sub-wave rows carry the true start of that pass.
    first_start = (_one(con, "SELECT MIN(started) ts FROM candidate_wave "
                             "WHERE wave GLOB ?", (pattern + "*",)) or {}).get("ts")
    if first_start:
        started = min(started, float(first_start))
    wave_names = [w["wave"] for w in waves]
    # Include this run's sub-waves but not a lane's unrelated rows that happen to be
    # written while the factory is live.
    run = _rows(con, """
        SELECT unit, wave, ts, size_equal, multiset_equal, seq_exact, folded_exact,
               residual_blocks, asm_block, installable, built, next_lever
        FROM candidate
        WHERE ts>=? AND wave GLOB ?
        ORDER BY ts""", (started, pattern + "*"))
    units = sorted({r["unit"] for r in run if r.get("unit")})
    prior_rows: list[dict] = []
    if units:
        prior_rows = _rows(con, """
            SELECT c.unit, c.size_equal, c.multiset_equal, c.seq_exact, c.folded_exact,
                   c.residual_blocks, c.asm_block, c.installable
            FROM candidate c
            JOIN (SELECT DISTINCT unit FROM candidate WHERE ts>=?) u ON u.unit=c.unit
            WHERE c.ts<?""",
            (started, started))
    before: dict[str, tuple] = {}
    before_row: dict[str, dict] = {}
    for row in prior_rows:
        unit = row.get("unit")
        if not unit:
            continue
        key = _run_key(row)
        if unit not in before or key > before[unit]:
            before[unit] = key
            before_row[unit] = row
    # Walk the run in time order, so a "gain" is a new run-wide best and cannot be
    # manufactured by bouncing between two stored bodies.
    best: dict[str, tuple] = {}
    best_row: dict[str, dict] = {}
    max_run: dict[str, tuple] = {}
    max_run_row: dict[str, dict] = {}
    attempts: dict[str, int] = {}
    passes_per_unit: dict[str, set] = {}
    run_installable: set[str] = set()
    latest: dict[str, dict] = {}
    gains: dict[str, int] = {}
    wave_rows: dict[str, int] = {}
    for row in run:
        unit = row.get("unit")
        if not unit:
            continue
        parent = _wave_parent(row.get("wave"))
        wave_rows[parent] = wave_rows.get(parent, 0) + 1
        attempts[unit] = attempts.get(unit, 0) + 1
        passes_per_unit.setdefault(unit, set()).add(parent)
        latest[unit] = row
        if row.get("installable"):
            run_installable.add(unit)
        key = _run_key(row)
        if unit not in max_run or key > max_run[unit]:
            max_run[unit] = key
            max_run_row[unit] = row
        floor = best.get(unit, before.get(unit))
        if floor is None or key > floor:
            best[unit] = key
            best_row[unit] = row
            if unit in before:  # a first-ever body is `first`, not `improved`
                gains[parent] = gains.get(parent, 0) + 1
    improved = sorted(u for u in before if u in best and best[u] > before[u])
    regressed = sorted(u for u in before if u in best and best[u] < before[u])
    first_units = sorted(u for u in units if u not in before)
    before_installable = {r.get("unit") for r in prior_rows if r.get("installable")}
    new_installable = sorted(run_installable - before_installable)
    movers = []
    for unit in improved:
        a, b = before_row[unit], best_row.get(unit) or {}
        movers.append({
            "unit": unit,
            "before": [a.get("size_equal"), a.get("multiset_equal"),
                       a.get("seq_exact"), a.get("folded_exact")],
            "best": [b.get("size_equal"), b.get("multiset_equal"),
                     b.get("seq_exact"), b.get("folded_exact")],
            "dsize": int(b.get("size_equal") or 0) - int(a.get("size_equal") or 0),
            "dmulti": int(b.get("multiset_equal") or 0) - int(a.get("multiset_equal") or 0),
            "dseq": _f(b.get("seq_exact"), -1.0) - _f(a.get("seq_exact"), -1.0),
            "dfold": _f(b.get("folded_exact"), -1.0) - _f(a.get("folded_exact"), -1.0),
            "attempts": attempts.get(unit, 0),
            "passes": len(passes_per_unit.get(unit, ())),
        })
    movers.sort(key=lambda m: (m["dsize"], m["dmulti"], m["dseq"], m["dfold"]),
                reverse=True)
    churn = []
    for unit in sorted(attempts, key=lambda u: (-attempts[u], u)):
        if attempts[unit] < 2 or unit in improved or unit not in before:
            continue
        base = before_row.get(unit) or {}
        top = max_run_row.get(unit) or {}
        churn.append({
            "unit": unit,
            "attempts": attempts[unit],
            "passes": len(passes_per_unit.get(unit, ())),
            "best_seq": top.get("seq_exact"),
            "best_fold": top.get("folded_exact"),
            "net": _f(top.get("seq_exact"), -1.0) - _f(base.get("seq_exact"), -1.0),
            "last_lever": (latest.get(unit) or {}).get("next_lever") or "",
        })
    completed = sum(1 for w in waves if w.get("finished"))
    closed = 0
    if units:
        closed = int((_one(con, """
            SELECT COUNT(*) n FROM unit
            WHERE status='matched'
              AND (module||':'||name) IN (SELECT DISTINCT unit FROM candidate
                                          WHERE ts>=? AND wave GLOB ?)""",
            (started, pattern + "*")) or {}).get("n") or 0)
    return {
        "prefix": prefix, "started": started, "elapsed_s": max(0.0, now - started),
        "passes": len(waves), "completed": completed, "in_flight": len(waves) - completed,
        "wave": wave_names[-1] if wave_names else "",
        "cpu_s": sum(_f(w.get("cpu_s")) for w in waves),
        "measurements": len(run), "units": len(units),
        "first_units": len(first_units),
        "improved_units": len(improved), "gain_events": sum(gains.values()),
        "regressed_units": len(regressed),
        "installable_units": len(run_installable),
        "new_installable": len(new_installable),
        "closed": closed,
        "attempts_per_pass": (len(run) / len(waves)) if waves else 0.0,
        "gain_series": [gains.get(w, 0) for w in wave_names],
        "attempt_series": [wave_rows.get(w, 0) for w in wave_names],
        "movers": movers, "churn": churn,
    }


def _correctness(con, units: list[str]) -> dict[str, float | None]:
    """Best stored correctness (folded_exact) for each unit, in one restricted query.

    The `best_candidate` view ranks every candidate row in the project; joined to a list of
    eight active units that is wasted work.  Filtering the window to those units uses the
    candidate(unit, ts) index and returns in milliseconds.
    """
    wanted = sorted({u for u in units if u})
    if not wanted:
        return {}
    marks = ",".join("?" * len(wanted))
    rows = _rows(con, f"""
        WITH best AS (
            SELECT c.unit, c.folded_exact,
                   ROW_NUMBER() OVER (
                       PARTITION BY c.unit
                       ORDER BY COALESCE(c.asm_block,0) ASC, c.size_equal DESC,
                                c.multiset_equal DESC, COALESCE(c.seq_exact,-1) DESC,
                                COALESCE(c.folded_exact,-1) DESC, c.ts DESC
                   ) AS rn
            FROM candidate c WHERE c.unit IN ({marks})
        )
        SELECT unit, folded_exact FROM best WHERE rn=1""", wanted)
    return {r["unit"]: r.get("folded_exact") for r in rows}


def _unit_sizes(con, units: list[str]) -> dict[str, int | None]:
    """Retail text size in bytes for the active units, keyed by module:name."""
    wanted = sorted({u for u in units if u})
    if not wanted:
        return {}
    pairs = [u.partition(":") for u in wanted]
    clause = " OR ".join("(module=? AND name=?)" for _ in pairs)
    params: list = []
    for module, _, name in pairs:
        params.extend([module, name])
    rows = _rows(con, f"SELECT module||':'||name unit, text_size FROM unit "
                      f"WHERE {clause}", params)
    return {r["unit"]: r.get("text_size") for r in rows}


def _active(con, table: str, now: float, limit: int = 20) -> list[dict]:
    rows = _rows(con,
                 f"SELECT * FROM {table} WHERE ts>=? ORDER BY ts DESC LIMIT 200",
                 (now - ACTIVE_WINDOW,))
    seen = set()
    out = []
    for row in rows:
        unit = row.get("unit")
        if not unit or unit in seen:
            continue
        seen.add(unit)
        out.append(row)
        if len(out) >= limit:
            break
    out.sort(key=lambda r: (r.get("unit") or ""))
    return out


def _queue_running(con) -> list[dict]:
    return _rows(con, "SELECT unit, module, parent_sha, priority, attempts, state "
                      "FROM monkey_queue WHERE state='running' ORDER BY last_ts DESC")


def _factory_fallback(con, now: float, limit: int = 20) -> list[dict]:
    """When the running factory predates factory_activity, use its measurements."""
    rows = _rows(con, "SELECT unit, ts, size_equal, multiset_equal, seq_exact, "
                       "folded_exact, tool FROM body_measure WHERE ts>=? "
                       "AND COALESCE(tool,'') NOT LIKE 'monkey%' "
                       "ORDER BY ts DESC LIMIT 200", (now - ACTIVE_WINDOW,))
    seen = set()
    out = []
    for row in rows:
        unit = row.get("unit")
        if not unit or unit in seen:
            continue
        seen.add(unit)
        out.append({"unit": unit, "stage": "measure", "strategy": row.get("tool") or "",
                    "ts": row.get("ts"), "body_path": "", "body_sha": "",
                    "size_equal": row.get("size_equal"),
                    "multiset_equal": row.get("multiset_equal"),
                    "seq_exact": row.get("seq_exact"),
                    "folded_exact": row.get("folded_exact"),
                    "detail": "inferred from body_measure (factory process predates "
                              "factory_activity)"})
        if len(out) >= limit:
            break
    out.sort(key=lambda r: (r.get("unit") or ""))
    return out


def _activity_row(con, table: str, unit: str) -> dict | None:
    return _one(con, f"SELECT * FROM {table} WHERE unit=? ORDER BY ts DESC LIMIT 1",
                (unit,))


def _candidate_row(con, unit: str) -> dict | None:
    return _one(con, "SELECT * FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 1",
                (unit,))


def _monkey_row(con, unit: str) -> dict | None:
    return _one(con, "SELECT * FROM monkey_result WHERE unit=? ORDER BY ts DESC LIMIT 1",
                (unit,))


def _detail(con, unit: str | None, kind: str, now: float,
            seed: dict | None = None) -> dict | None:
    if not unit:
        return None
    table = "factory_activity" if kind == "factory" else "monkey_progress"
    activity = _activity_row(con, table, unit)
    cand = _candidate_row(con, unit)
    monkey = _monkey_row(con, unit) if kind == "monkey" else None
    if not activity and not cand and not monkey and not seed:
        return None
    unit_row = _one(con, "SELECT status, text_size FROM unit "
                         "WHERE module||':'||name=?", (unit,))
    body_path = ((activity or {}).get("body_path") or (seed or {}).get("body_path") or
                 (cand or {}).get("path") or (monkey or {}).get("src_path"))
    body_sha = ((activity or {}).get("body_sha") or (seed or {}).get("body_sha") or
                (cand or {}).get("sha1") or (monkey or {}).get("child_sha"))
    def _pick_num(key):
        for source in (seed, activity, cand):
            value = (source or {}).get(key)
            if value is not None:
                return value
        return None
    cur_tuple = _tuple([_pick_num("size_equal") or 0,
                        _pick_num("multiset_equal") or 0,
                        _pick_num("seq_exact"),
                        _pick_num("folded_exact")])
    if kind == "monkey" and monkey and not cand:
        cur_tuple = _tuple(monkey.get("child_tuple"))
    base = activity or seed or monkey or cand or {}
    # previous body: the newest different candidate path for the unit, or the monkey parent.
    previous_path = None
    for row in _rows(con, "SELECT path, sha1 FROM candidate WHERE unit=? AND path IS NOT NULL "
                           "ORDER BY ts DESC LIMIT 8", (unit,)):
        if row.get("path") and row.get("path") != body_path:
            previous_path = row["path"]
            break
    if not previous_path and monkey and monkey.get("parent_sha"):
        prev = _one(con, "SELECT path FROM candidate WHERE unit=? AND sha1=? "
                         "ORDER BY ts DESC LIMIT 1", (unit, monkey["parent_sha"]))
        previous_path = prev.get("path") if prev else None
    current_full, _ = _read_body(body_path, 1000)
    current_text, current_cut = _body_slice(current_full, 120)
    previous_text, _ = _read_body(previous_path, 1000)
    diff = []
    if current_full and previous_text:
        diff = list(difflib.unified_diff(previous_text.splitlines(),
                                         current_full.splitlines(),
                                         fromfile="previous", tofile="current", n=2))
    delta = _tuple_delta(cur_tuple, _tuple(monkey.get("parent_tuple"))) if \
        kind == "monkey" and monkey else ""
    return {
        "unit": unit, "kind": kind,
        "status": (unit_row or {}).get("status"),
        "text_size": (unit_row or {}).get("text_size"),
        "stage": ((activity or {}).get("stage") or (seed or {}).get("stage") or
                  ("publish" if kind == "monkey" and monkey and monkey.get("accepted") else "")),
        "strategy": (activity or {}).get("strategy") or (seed or {}).get("strategy") or "",
        "operator": ((activity or {}).get("operator") or (seed or {}).get("operator") or
                     (monkey or {}).get("operator") or ""),
        "ts": base.get("ts"),
        "age_s": _ago(base.get("ts"), now),
        "body_path": body_path, "body_sha": body_sha,
        "body": current_text, "body_truncated": current_cut,
        "previous_path": previous_path, "diff": diff[:80],
        "tuple": cur_tuple,
        "parent_tuple": _tuple(monkey.get("parent_tuple")) if monkey else [],
        "delta": delta,
        "compiler": (cand or {}).get("compiler") or (activity or {}).get("compiler") or "",
        "flags": (cand or {}).get("flags") or "",
        "wave": (cand or {}).get("wave") or "",
        "detail": ((activity or {}).get("detail") or (seed or {}).get("detail") or
                   (monkey or {}).get("reason") or ""),
    }


def _pick(con, active: list[dict], pinned: str | None, kind: str,
          now: float) -> dict | None:
    if pinned:
        for row in active:
            if row.get("unit") == pinned:
                return _detail(con, pinned, kind, now, seed=row)
        return _detail(con, pinned, kind, now)
    if active:
        return _detail(con, active[0].get("unit"), kind, now, seed=active[0])
    return None


def _factory_adoption(con, unit: str, child_sha: str, since: float):
    """A non-monkey factory candidate row for the same body, written after the result."""
    return _one(con, "SELECT wave, ts FROM candidate WHERE unit=? AND sha1=? "
                     "AND wave NOT LIKE 'monkey%' AND ts>=? ORDER BY ts LIMIT 1",
                (unit, child_sha, since))


_TRANSCRIPTION_CACHE: dict[str, bool] = {}


def _is_transcription(path: str | None, unit: str) -> bool:
    """True when this body is exact only because an unproven `__asm` block copies retail.

    Uses the same rule the submitter enforces (`faithful.reject_reason`), so the dashboard and
    the installer cannot disagree about whether a body is installable. Cached because a TUI
    refresh calls this on every pass.
    """
    if not path:
        return False
    key = f"{path}|{unit}"
    if key in _TRANSCRIPTION_CACHE:
        return _TRANSCRIPTION_CACHE[key]
    verdict = False
    try:
        text = Path(path).read_text(errors="replace")
        if "asm" in text:
            try:
                sys.path.insert(0, str(Path(__file__).resolve().parent))
                from faithful import reject_reason  # noqa: PLC0415
                verdict = bool(reject_reason(text, unit))
            except Exception:  # noqa: BLE001
                verdict = False
    except OSError:
        verdict = False
    _TRANSCRIPTION_CACHE[key] = verdict
    return verdict


def _completed(con, now: float, limit: int = 5000) -> list[dict]:
    """Exact bodies that are NOT installed yet: the 100% work we have produced.

    Matched units are deliberately excluded: this is a work-in-hand table, not a copy of
    the installed source tree.  One row per unit, newest exact body.

    A TRANSCRIPTION IS NOT WORK IN HAND. `candidate.installable` is written by measuring
    tools that do not consult provenance, so 24 of the 25 rows this table showed on
    2026-12-06 were `__asm` blocks whose object is exact only because retail's bytes were
    copied by hand. The submitter refuses them by the faithfulness rule, so the dashboard was
    advertising units that can never install - the operator went looking for 25 lost rows and
    found 1. Filter them where the claim is presented, cached by path.
    """
    rows = _rows(con, """
        SELECT c.unit, c.sha1, c.wave, c.source_kind, c.ts, u.text_size, c.path, c.post,
               (SELECT h.reason FROM installable_handoff h WHERE h.unit=c.unit) handoff_reason
        FROM candidate c
        JOIN unit u ON u.module=c.module AND u.name=c.name
        WHERE c.installable=1 AND u.status!='matched'
        ORDER BY c.ts DESC""")
    seen = set()
    out = []
    for row in rows:
        unit = row.get("unit")
        if not unit or unit in seen:
            continue
        if _is_transcription(row.get("path"), unit):
            continue
        seen.add(unit)
        kind = (row.get("source_kind") or "").strip()
        source = kind if kind and kind not in ("stored", "prior-wave", "twin") \
            else (row.get("wave") or kind)
        # `installable=1` is the OLD predicate: it was measured through the cell's fixer
        # chain. Only a body that survived post='true' AND an image proof is installable, and
        # the dashboard must say so or the operator goes looking for 500 closes that do not
        # exist. Measured 2026-12-08: 567 open units carried installable=1, every one chain-
        # or empty-post, none post='true'.
        post = (row.get("post") or "").strip().lower()
        reason = (row.get("handoff_reason") or "").strip()
        if reason.startswith("bare-exact"):
            klass = "image-proven"
        elif post == "true":
            klass = "bare-unproven"
        else:
            klass = "adoption"
        out.append({"unit": unit, "sha1": row.get("sha1"),
                    "bytes": row.get("text_size"),
                    "source": source, "wave": row.get("wave"),
                    "provenance_class": klass,
                    "age_s": _ago(row.get("ts"), now)})
        if len(out) >= limit:
            break
    return out


def _near_misses(con, now: float, limit: int = 500) -> list[dict]:
    """Open units whose best non-exact body is already >90% folded-exact.

    These are the closest work in hand: not installable, not installed, and one or two
    residual classes from a close.  Exact bodies are excluded (they are the 100% table).
    """
    rows = _rows(con, """
        SELECT c.unit, c.sha1, c.wave, c.source_kind, c.ts, c.size_equal,
               c.multiset_equal, c.seq_exact, c.folded_exact, u.text_size
        FROM candidate c
        JOIN unit u ON u.module=c.module AND u.name=c.name
        WHERE u.status!='matched' AND COALESCE(c.installable,0)=0
          AND c.folded_exact > 90
        ORDER BY c.folded_exact DESC, c.ts DESC""")
    seen = set()
    out = []
    for row in rows:
        unit = row.get("unit")
        if not unit or unit in seen:
            continue
        seen.add(unit)
        kind = (row.get("source_kind") or "").strip()
        source = kind if kind and kind not in ("stored", "prior-wave", "twin") \
            else (row.get("wave") or kind)
        out.append({"unit": unit, "sha1": row.get("sha1"),
                    "bytes": row.get("text_size"),
                    "tuple": [row.get("size_equal"), row.get("multiset_equal"),
                              row.get("seq_exact"), row.get("folded_exact")],
                    "source": source, "wave": row.get("wave"),
                    "age_s": _ago(row.get("ts"), now)})
        if len(out) >= limit:
            break
    return out


def _acceptance(con, now: float, pending_limit: int = 10) -> dict:
    rows = _rows(con, "SELECT unit, child_sha, child_tuple, ts, operator, superseded "
                       "FROM monkey_result WHERE accepted=1 ORDER BY ts DESC")
    adopted = []
    pending = []
    superseded = closed = 0
    units: dict[str, dict] = {}
    for row in rows:
        unit = row.get("unit")
        child_sha = row.get("child_sha") or ""
        factory = _factory_adoption(con, unit, child_sha, _f(row.get("ts")))
        if factory:
            adopted.append({"unit": unit, "child_tuple": row.get("child_tuple"),
                            "ts": row.get("ts"), "operator": row.get("operator"),
                            "waves": (factory or {}).get("wave"),
                            "age_s": _ago(row.get("ts"), now)})
            continue
        state = units.get(unit)
        if state is None:
            state = _one(con, "SELECT status, kind, text_size FROM unit "
                              "WHERE module||':'||name=?", (unit,)) or {}
            units[unit] = state
        if (not state or state.get("status") == "matched" or
                state.get("kind") != "code" or int(state.get("text_size") or 0) < 8):
            closed += 1
            continue
        best = _one(con, "SELECT sha1, ts, wave FROM best_candidate WHERE unit=?", (unit,))
        if (best and (best.get("sha1") or "") != child_sha
                and _f(best.get("ts")) > _f(row.get("ts"))
                and not str(best.get("wave") or "").startswith("monkey")):
            superseded += 1
            continue
        pending.append({"unit": unit, "child_tuple": row.get("child_tuple"),
                        "ts": row.get("ts"), "operator": row.get("operator"),
                        "age_s": _ago(row.get("ts"), now),
                        "best_seq": (best or {}).get("seq_exact") if best else None,
                        "best_fold": (best or {}).get("folded_exact") if best else None})
    accepted = len(rows)
    return {"accepted": accepted, "adopted": len(adopted), "pending": len(pending),
            "superseded": superseded, "closed": closed,
            "rate": round(len(adopted) / accepted, 3) if accepted else None,
            "pending_rows": pending[:max(1, pending_limit)],
            "adopted_rows": adopted[:6]}

def _events(con, now: float, limit: int = 40) -> list[dict]:
    since = now - EVENT_WINDOW
    out: list[dict] = []
    for row in _rows(con, "SELECT ts, unit, wave, source_kind, size_equal, multiset_equal, "
                           "seq_exact, folded_exact, installable FROM candidate "
                           "WHERE ts>=? ORDER BY ts DESC LIMIT ?", (since, limit)):
        out.append({"ts": row["ts"], "kind": "F", "unit": row["unit"],
                    "text": f"candidate {row.get('wave') or ''} "
                            f"{_fmt_tuple([row.get('size_equal'), row.get('multiset_equal'), row.get('seq_exact'), row.get('folded_exact')])}"
                            f"{' INSTALLABLE' if row.get('installable') else ''}"})
    for row in _rows(con, "SELECT ts, unit, size_equal, multiset_equal, seq_exact, "
                           "folded_exact, tool FROM body_measure WHERE ts>=? "
                           "ORDER BY ts DESC LIMIT ?", (since, limit)):
        out.append({"ts": row["ts"], "kind": "F", "unit": row["unit"],
                    "text": f"measure {_fmt_tuple([row.get('size_equal'), row.get('multiset_equal'), row.get('seq_exact'), row.get('folded_exact')])}"
                            f" {row.get('tool') or ''}"})
    for row in _rows(con, "SELECT ts, unit, accepted, superseded, child_tuple, operator, "
                           "reason FROM monkey_result WHERE ts>=? ORDER BY ts DESC LIMIT ?",
                     (since, limit)):
        state = ("accepted" if row.get("accepted") else
                 "superseded" if row.get("superseded") else "rejected")
        out.append({"ts": row["ts"], "kind": "M", "unit": row["unit"],
                    "text": f"{state} {_fmt_tuple(row.get('child_tuple'))} "
                            f"{(row.get('operator') or '')[:40]}"})
    for row in _rows(con, "SELECT ts, module, unit, klass, claim FROM finding_unit "
                           "WHERE ts>=? ORDER BY ts DESC LIMIT ?", (since, min(limit, 20))):
        out.append({"ts": row["ts"], "kind": "F", "unit": f"{row.get('module')}:{row.get('unit')}",
                    "text": f"finding {row.get('klass') or ''}: {(row.get('claim') or '')[:90]}"})
    for row in _rows(con, "SELECT ts, unit, stage, strategy, objective FROM candidate_try "
                           "WHERE ts>=? AND improved=1 ORDER BY ts DESC LIMIT ?",
                     (since, min(limit, 20))):
        out.append({"ts": row["ts"], "kind": "F", "unit": row["unit"],
                    "text": f"improved {row.get('stage')}/{row.get('strategy')}"})
    out.sort(key=lambda e: e.get("ts") or 0, reverse=True)
    return out[:max(1, limit)]


def _smart(con, now: float, limit: int = 8) -> dict:
    """The companion loop's own state: heartbeat, latest run, recent decisions, gate.

    Read-only and tolerant: the smart loop is a separate process that may not exist yet,
    and a watcher that crashes because a companion has never run is a worse watcher.  The
    tables are created by `loop_state.ensure`, so absence means "never run", not "error".
    """
    out: dict = {"alive": False, "pid": None, "phase": None, "run_id": None,
                 "age_s": None, "note": "", "run": None, "results": [],
                 "totals": {}, "state": {}, "gate": [], "policy": None}
    try:
        beat = con.execute("SELECT * FROM smart_loop_heartbeat ORDER BY ts DESC LIMIT 1"
                           ).fetchone()
    except sqlite3.Error:
        return out
    beat = dict(beat) if beat else {}
    pid = _lock_pid(SMART_LOCK) or beat.get("pid")
    out.update({"pid": pid, "phase": beat.get("phase"), "run_id": beat.get("run_id"),
                "age_s": _ago(beat.get("ts"), now), "note": beat.get("note") or "",
                "alive": _pid_alive(pid)})
    try:
        run = con.execute("SELECT * FROM smart_loop_run ORDER BY ts DESC LIMIT 1").fetchone()
        out["run"] = dict(run) if run else None
        out["policy"] = (out["run"] or {}).get("policy")
    except sqlite3.Error:
        pass
    try:
        # Live work, same 5-minute window as the other two tables.  A companion that
        # renders no rows while it is running cannot be told from a hung one.
        rows = [dict(r) for r in con.execute(
            "SELECT unit, slice, stage, note, tuple, cost_s, ts FROM smart_loop_progress "
            "WHERE ts>=? ORDER BY ts DESC LIMIT 200", (now - ACTIVE_WINDOW,))]
        seen = set()
        out["active"] = []
        for row in rows:
            if row["unit"] in seen or row.get("stage") in ("published", "done",
                                                          "skipped"):
                continue
            seen.add(row["unit"])
            tup = _tuple(row.get("tuple"))
            tup = (tup + [None, None, None, None])[:4] if tup else [None] * 4
            out["active"].append({"unit": row["unit"], "slice": row.get("slice") or "",
                                  "stage": row.get("stage") or "-",
                                  "strategy": row.get("note") or "",
                                  "ts": row.get("ts"), "tuple": row.get("tuple"),
                                  "size_equal": tup[0], "multiset_equal": tup[1],
                                  "seq_exact": tup[2], "folded_exact": tup[3]})
        out["active"].sort(key=lambda r: (r.get("unit") or ""))
    except sqlite3.Error:
        out["active"] = []
    try:
        out["results"] = [dict(r) for r in con.execute(
            "SELECT unit, slice, published, exact, adopted, superseded, cost_s, "
            "parent_tuple, child_tuple, reason, ts FROM smart_loop_result "
            "ORDER BY ts DESC LIMIT ?", (max(1, limit),))]
        t = con.execute(
            "SELECT COUNT(*), COALESCE(SUM(published),0), COALESCE(SUM(adopted),0), "
            "COALESCE(SUM(superseded),0) FROM smart_loop_result").fetchone()
        out["totals"] = {"decisions": int(t[0] or 0), "published": int(t[1] or 0),
                         "adopted": int(t[2] or 0), "superseded": int(t[3] or 0)}
    except sqlite3.Error:
        pass
    try:
        st = con.execute(
            "SELECT COUNT(*), COALESCE(SUM(parked),0), COALESCE(SUM(lane<>''),0) "
            "FROM smart_loop_unit_state").fetchone()
        out["state"] = {"units": int(st[0] or 0), "parked": int(st[1] or 0),
                        "lane_held": int(st[2] or 0)}
    except sqlite3.Error:
        pass
    try:
        # The gate is stored one row per test at the latest timestamp; older rows are
        # history, and mixing them in would show a superseded verdict beside a current one.
        out["gate"] = [dict(r) for r in con.execute(
            "SELECT bucket, value, note FROM loop_backtest WHERE study='gate' "
            "AND ts=(SELECT MAX(ts) FROM loop_backtest WHERE study='gate')")]
    except sqlite3.Error:
        pass
    return out


def read_snapshot(factory_unit: str | None = None, monkey_unit: str | None = None,
                  pending_limit: int = 10, event_limit: int = 40,
                  path: Path | None = None) -> dict:
    now = time.time()
    con = _connect(path)
    try:
        fbeat = _heartbeat(con, "factory_heartbeat")
        mbeat = _heartbeat(con, "monkey_heartbeat")
        fpid = _lock_pid(FACTORY_LOCK) or (fbeat or {}).get("pid")
        mpid = _lock_pid(MONKEY_LOCK) or (mbeat or {}).get("pid")
        factory_active = _active(con, "factory_activity", now)
        known = {row.get("unit") for row in factory_active}
        # THE FALLBACK IS ONLY FOR A LIVE FACTORY.  It infers "the factory is working on X"
        # from any recent `body_measure` row that is not the monkey's - so when the factory
        # was killed, a LANE's measurements (tool='mcp', from
        # scratch/work/laneP_extab/multi_pass.py) filled the FACTORY WORK panel and made a
        # dead factory look busy.  `factory_activity` is the factory's own instrumentation;
        # the fallback exists only for a factory old enough to predate it.
        if _pid_alive(fpid):
            for row in _factory_fallback(con, now):
                if row.get("unit") not in known:
                    factory_active.append(row)
        factory_active.sort(key=lambda r: (r.get("unit") or ""))
        monkey_active = _active(con, "monkey_progress", now)
        # Same rule as the factory: a `monkey_queue` row left in state='running' by a monkey
        # that has since died is not work in progress.  `monkey_progress` is the live signal;
        # the queue is only consulted while the monkey process exists.
        for row in (_queue_running(con) if _pid_alive(mpid) else []):
            if not any(x.get("unit") == row.get("unit") for x in monkey_active):
                monkey_active.append({"unit": row.get("unit"), "stage": "running",
                                      "ts": now, "module": row.get("module"),
                                      "operator": "", "body_path": "",
                                      "tuple": []})
        monkey_active.sort(key=lambda r: (r.get("unit") or ""))
        # One correctness value per active row: the best of the in-flight measurement and the
        # unit's best stored body.  The tuple column shows what this stage just measured; this
        # column answers "how correct is the unit".
        best = _correctness(con, [r.get("unit") for r in factory_active + monkey_active])
        sizes = _unit_sizes(con, [r.get("unit") for r in factory_active + monkey_active])
        for row in factory_active + monkey_active:
            values = [v for v in (row.get("folded_exact"), best.get(row.get("unit")))
                      if v is not None]
            row["correctness"] = max(values) if values else None
            row["unit_bytes"] = sizes.get(row.get("unit"))
        # IMPR: is this stage's body better than what the unit already had?  The tables rank
        # by tuple but a row could be a regression against a stored body the operator cannot
        # see; this answers that in the row itself.
        moved = _improvement(con, factory_active + monkey_active)
        for row in factory_active + monkey_active:
            row["improved"] = moved.get(row.get("unit"))
        factory_sel = _pick(con, factory_active, factory_unit, "factory", now)
        monkey_sel = _pick(con, monkey_active, monkey_unit, "monkey", now)
        queue = {r["state"]: r["n"] for r in _rows(
            con, "SELECT state, COUNT(*) n FROM monkey_queue GROUP BY state")}
        claims = _one(con, "SELECT COUNT(*) n FROM lane_claim WHERE expires_at>?",
                      (now,))["n"]
        smart_state = _smart(con, now)
        # The smart rows carry no tuple of their own until the search returns, so borrow
        # the unit's best stored body for the CORRECT column: "how good is this unit".
        smart_best = _correctness(con, [r.get("unit") for r in smart_state.get("active") or []])
        smart_sizes = _unit_sizes(con, [r.get("unit") for r in smart_state.get("active") or []])
        smart_moved = _improvement(con, smart_state.get("active") or [])
        for row in smart_state.get("active") or []:
            row["correctness"] = smart_best.get(row.get("unit"))
            row["unit_bytes"] = smart_sizes.get(row.get("unit"))
            row["improved"] = smart_moved.get(row.get("unit"))
        db_size = DB.stat().st_size if DB.is_file() else 0
        wal = DB.with_name(DB.name + "-wal")
        # One probe per refresh: the plan row, the finished count and this wave's impact.
        _sweep_now = _sweep(con, now)
        if not _pid_alive(fpid):
            # NO PROCESS, NO SWEEP.  `live` used to be a pure age test on the latest wave's
            # rows, so an abandoned wave (cf06, selected 1,023) read as live long after the
            # factory died - the watchdog displayed a running pass while no python process
            # existed.  Measured 2026-11-18: heartbeat pid dead, age 5,002 s, sweep live=True
            # with last_age_s=440 from unrelated rows.  A sweep is only live if the factory
            # that runs it exists.
            _sweep_now["live"] = False
        if _sweep_now.get("wave"):
            _sweep_now["impact"] = _sweep_impact(con, _sweep_now["wave"])
        return {
            "now": now,
            "factory": {
                "pid": fpid, "alive": _pid_alive(fpid),
                "heartbeat": fbeat,
                "age_s": _ago((fbeat or {}).get("ts"), now),
                "phase": (fbeat or {}).get("phase"),
                "pass": (fbeat or {}).get("pass"),
                "wave": (fbeat or {}).get("wave"),
                "note": (fbeat or {}).get("note"),
            },
            "monkey": {
                "pid": mpid, "alive": _pid_alive(mpid),
                "heartbeat": mbeat,
                "age_s": _ago((mbeat or {}).get("ts"), now),
                "phase": (mbeat or {}).get("phase"),
                "run_id": (mbeat or {}).get("run_id"),
                "note": (mbeat or {}).get("note"),
            },
            "active": {"factory": factory_active, "monkey": monkey_active,
                       "smart": (smart_state or {}).get("active") or []},
            # The smart table has no detail panel, but it still needs a cursor: without
            # a selected row the table shows no ▶ and the user cannot tell it is focused.
            "selected": {"factory": factory_sel, "monkey": monkey_sel,
                         "smart": ({"unit": (smart_state.get("active") or [{}])[0]
                                    .get("unit")}
                                   if (smart_state.get("active") or []) else None)},
            "acceptance": _acceptance(con, now, pending_limit),
            "completed": _completed(con, now),
            "near_misses": _near_misses(con, now),
            "scoreboard": _scoreboard(con, now),
            "sweep": _sweep_now,
            "run": _run_summary(con, now),
            "events": _events(con, now, event_limit),
            "smart": smart_state,
            "queue": queue, "claims": claims,
            "db": {"path": str(DB), "bytes": db_size,
                   "wal_bytes": wal.stat().st_size if wal.is_file() else 0},
        }
    finally:
        con.close()


# ------------------------------------------------------------------ rendering

_STYLES = ("normal", "header", "ok", "warn", "err", "dim", "sel", "add", "del")


def _attrs(no_color: bool) -> dict:
    if no_color:
        return {s: 0 for s in _STYLES}
    return {
        "normal": 0,
        "header": curses.color_pair(1) | curses.A_BOLD,
        "ok": curses.color_pair(2),
        "warn": curses.color_pair(3),
        "err": curses.color_pair(4),
        "dim": curses.color_pair(5) | curses.A_DIM,
        "sel": curses.color_pair(1) | curses.A_REVERSE | curses.A_BOLD,
        "add": curses.color_pair(2),
        "del": curses.color_pair(4),
    }


def _fit(text, width: int) -> str:
    text = str(text).replace("\n", " ").replace("\r", " ")
    if width <= 0:
        return ""
    if len(text) > width:
        return text[:max(0, width - 1)] + "~"
    return text.ljust(width)


def _scale_widths(widths: list[int], available: int) -> list[int]:
    widths = [max(3, int(w)) for w in widths]
    need = sum(widths) + 3 * (len(widths) - 1) + 2
    guard = 0
    while need > available and guard < 200:
        guard += 1
        idx = max(range(len(widths)), key=lambda i: widths[i])
        if widths[idx] <= 3:
            break
        widths[idx] -= 1
        need -= 1
    if need < available and widths:
        # give the spare room to the widest text column
        idx = max(range(len(widths)), key=lambda i: widths[i])
        widths[idx] += available - need
    return widths


def _table(title: str, headers: list[str], rows: list[list[str]], widths: list[int],
           available: int, row_styles: list[str] | None = None,
           empty: str = "(none)", detail_after: int | None = None,
           detail: list[tuple[str, str]] | None = None) -> list:
    widths = _scale_widths(widths, max(20, available))
    inner = sum(widths) + 3 * (len(widths) - 1) + 2
    style = "dim"
    if title:
        title = title[:max(0, inner - 5)]
        room = max(0, inner - len(title) - 3)
        top = "┌─ " + title + " " + "─" * room + "┐"
    else:
        top = "┌" + "─" * inner + "┐"
    out = [(top, "header"),
           ("│ " + " │ ".join(_fit(h, w) for h, w in zip(headers, widths)) + " │", "header"),
           ("├" + "─" * inner + "┤", style)]
    if not rows:
        out.append(("│ " + _fit(empty, inner - 2) + " │", "dim"))
    for i, row in enumerate(rows):
        cells = [_fit(c, w) for c, w in zip(row, widths)]
        while len(cells) < len(widths):
            cells.append(" " * widths[len(cells)])
        row_style = (row_styles or [])[i] if row_styles and i < len(row_styles) else "normal"
        out.append(("│ " + " │ ".join(cells) + " │", row_style))
        if detail and detail_after is not None and i == detail_after:
            out.append(("├" + "─" * inner + "┤", "dim"))
            for text, line_style in detail:
                out.append(("│ " + _fit(text, inner - 2) + " │", line_style))
            out.append(("├" + "─" * inner + "┤", "dim"))
    out.append(("└" + "─" * inner + "┘", style))
    return out


def _panel(title: str, inner: list, width: int) -> list:
    width = max(24, width)
    body_w = width - 4
    title = title[:max(0, width - 5)]
    room = max(0, width - len(title) - 5)
    out = [("┌─ " + title + " " + "─" * room + "┐", "header")]
    for text, style in inner:
        for line in str(text).splitlines() or [""]:
            out.append(("│ " + _fit(line, body_w) + " │", style))
    out.append(("└" + "─" * (width - 2) + "┘", "dim"))
    return out


def _move_selection(active: list[dict], current: str | None, delta: int) -> str | None:
    """Move the selected unit within an active list, clamped at both ends."""
    if not active:
        return current
    idx = next((i for i, row in enumerate(active) if row.get("unit") == current), 0)
    idx = max(0, min(len(active) - 1, idx + int(delta)))
    return active[idx].get("unit")


def _detail_rows(detail: dict | None, now: float, show_diff: bool) -> list[tuple[str, str]]:
    """The rows an active-table selection expands into.

    This is the old selected-pane content, unchanged: identity, stage/operator/age, tuple,
    status, body path and sha, then the diff (or the body when the diff is off).
    """
    if not detail:
        return [("  (idle / no selected unit)", "dim")]
    inner: list[tuple[str, str]] = []
    inner.append(("▶ " + str(detail.get("unit") or "?"), "header"))
    inner.append((f"{detail.get('stage') or '-'}  "
                  f"{detail.get('operator') or detail.get('strategy') or ''}  "
                  f"age {detail.get('age_s') if detail.get('age_s') is not None else '?'}s",
                  "normal"))
    inner.append((f"{_fmt_tuple(detail.get('tuple'))}  {detail.get('delta') or ''}", "ok"))
    if detail.get("status") and detail["status"] != "asm":
        inner.append((f"status {detail['status']}  {detail.get('compiler') or ''}", "dim"))
    inner.append((f"{detail.get('body_path') or '(no body)'}", "dim"))
    if detail.get("body_sha"):
        inner.append((f"sha {detail['body_sha'][:16]}", "dim"))
    if show_diff and detail.get("diff"):
        for line in detail["diff"][:20]:
            style = "add" if line.startswith("+") and not line.startswith("+++") else \
                    "del" if line.startswith("-") and not line.startswith("---") else "dim"
            inner.append((line, style))
    elif detail.get("body"):
        for line in detail["body"].splitlines()[:20]:
            inner.append((line, "normal"))
        if detail.get("body_truncated"):
            inner.append(("... truncated ...", "dim"))
    else:
        inner.append(("(body not available yet)", "dim"))
    return inner


def _toggle_expanded(expanded: str | None, focus: str) -> str | None:
    """Enter opens the focused table's row, closes it when it is already open, or moves it."""
    return None if expanded == focus else focus


def _score_rows(score: dict) -> tuple[list[list[str]], list[str]]:
    rows = [
        ["code", f"{score.get('code_pct', 0):6.2f}%",
         _bar(score.get("code_pct") or 0.0),
         f"{score.get('code_bytes', 0):,} / {score.get('delta_bytes', 0):+,} B"],
        ["data", f"{score.get('data_pct', 0):6.2f}%",
         _bar(score.get("data_pct") or 0.0),
         f"{score.get('data_bytes', 0):,} B"],
        ["units", f"{score.get('unit_pct', 0):6.2f}%",
         _bar(score.get("unit_pct") or 0.0),
         f"{score.get('matched_units', 0)}/{score.get('total_units', 0)} "
         f"({score.get('delta_units', 0):+d})"],
        ["potential", f"{score.get('hypothetical_pct', 0):6.2f}%",
         _bar(score.get("hypothetical_pct") or 0.0),
         f"{score.get('remaining_units', 0):,} left @ "
         f"{score.get('remaining_score', 0):.1f}% best"],
    ]
    styles = ["ok", "ok", "ok", "warn"]
    return rows, styles


def render_all(snap: dict, width: int = 180, height: int = 50,
               focus: str = "factory", show_diff: bool = True,
           show_events: bool = True, show_accept: bool = True,
           show_score: bool = True, no_color: bool = True,
           show: dict | None = None, expanded: str | None = None) -> list:
    show = show or {}
    show_events = bool(show.get("events", show_events))
    show_accept = bool(show.get("accept", show_accept))
    show_score = bool(show.get("score", show_score))
    # Three worker tables, collapsible INDEPENDENTLY.  `active` is kept as the legacy
    # key so an older caller's toggle still means "show all three".
    legacy_active = bool(show.get("active", True))
    show_work = {
        "factory": bool(show.get("factory_work", legacy_active)),
        "monkey": bool(show.get("monkey_work", legacy_active)),
        "smart": bool(show.get("smart_work", legacy_active)),
    }
    show_smart = bool(show.get("smart", True))
    show_run = bool(show.get("run", True))
    show_complete = bool(show.get("complete", True))
    show_near = bool(show.get("near", True))
    f, m = snap["factory"], snap["monkey"]
    acc = snap.get("acceptance") or {}
    score = snap.get("scoreboard") or {}
    events = snap.get("events") or []
    now = snap.get("now") or time.time()
    inner_w = max(60, width - 3)
    out: list = []
    out.append((time.strftime("FACTORY WATCH  %Y-%m-%d %H:%M:%S", time.localtime(now)),
                "header"))
    sw = snap.get("sweep") or {}
    if sw.get("wave"):
        out += _table("SWEEP", SWEEP_HEADERS, [_sweep_cells(sw, sw.get("impact") or {})],
                      SWEEP_WIDTHS, inner_w,
                      ["ok" if sw.get("live") else "warn"],
                      empty="(no wave recorded yet)")
    run = snap.get("run") or {}
    if run:
        gains = run.get("gain_series") or []
        measures = run.get("attempt_series") or []
        if not show_run:
            out += _panel("RUN PROGRESS [collapsed]",
                          [(f"{run.get('prefix')}  {run.get('passes')} passes  "
                            f"{run.get('measurements', 0):,} measurements  "
                            f"{run.get('improved_units', 0)} improved / "
                            f"{run.get('units', 0)} units  ({_dur(run.get('elapsed_s'))}); "
                            f"press u to show", "dim")], inner_w)
        else:
            since = time.strftime("%m-%d %H:%M", time.localtime(run.get("started") or now))
            summary = (
                f"improved {run.get('improved_units', 0)}/{run.get('units', 0)} "
                f"(+{run.get('gain_events', 0)} gain)   "
                f"first {run.get('first_units', 0)}   "
                f"installable {run.get('new_installable', 0)}   "
                f"closed {run.get('closed', 0)}   "
                f"regressed {run.get('regressed_units', 0)}")
            out += _panel(f"RUN {run.get('prefix')}  since {since} "
                          f"({_dur(run.get('elapsed_s'))})", [
                (f"{run.get('passes', 0)} passes ({run.get('completed', 0)} done, "
                 f"{run.get('in_flight', 0)} in flight)   "
                 f"{run.get('measurements', 0):,} measurements   "
                 f"{run.get('units', 0)} distinct units   "
                 f"{run.get('cpu_s', 0):,.0f} cpu-s", "normal"),
                (summary, "ok" if run.get("improved_units") else "warn"),
                (f"gains/pass   {_spark(gains, max(16, inner_w - 42))}  "
                 f"max {max(gains) if gains else 0}", "normal"),
                (f"units/pass   {_spark(measures, max(16, inner_w - 42))}  "
                 f"avg {run.get('attempts_per_pass', 0):.1f}", "dim"),
            ], inner_w)
            mrows = []
            for item in (run.get("movers") or [])[:8]:
                change = f"{item['dsize']:+d}" if item["dsize"] else "0"
                if item["dmulti"]:
                    change += f"/m{item['dmulti']:+d}"
                mrows.append([
                    item["unit"], _pair_tuple(item["before"]), _pair_tuple(item["best"]),
                    f"{item['dseq']:+.1f}", f"{item['dfold']:+.1f}", change,
                    str(item["passes"]),
                ])
            out += _table(
                f"RUN MOVERS  net gain since run start  ({run.get('improved_units', 0)})",
                ["UNIT", "BEFORE", "BEST IN RUN", "ΔSEQ", "ΔFOLD",
                 "ΔSIZE", "PASSES"], mrows, [32, 20, 20, 7, 7, 8, 6], inner_w,
                ["ok"] * len(mrows),
                "no unit has beaten its run-start baseline yet")
            crows = []
            for item in (run.get("churn") or [])[:8]:
                pair = ("?" if item.get("best_seq") is None else f"{item['best_seq']:.1f}")
                pair += "/" + ("?" if item.get("best_fold") is None
                               else f"{item['best_fold']:.1f}")
                crows.append([
                    item["unit"], str(item["passes"]), str(item["attempts"]), pair,
                    f"{item['net']:+.1f}", (item.get("last_lever") or "")[:44],
                ])
            out += _table(
                f"RUN CHURN  re-measured, no net gain  "
                f"(top {min(8, len(run.get('churn') or []))} of "
                f"{len(run.get('churn') or [])})",
                ["UNIT", "PASSES", "TRIES", "BEST seq/fold", "NET", "LAST LEVER"],
                crows, [34, 7, 7, 14, 7, 44], inner_w, ["warn"] * len(crows),
                "no repeated re-measurement without a gain")
    # A direct `candidate_factory --wave ...` sweep has no supervisor heartbeat (that is
    # factory_loop's table), so the row said DEAD while a sweep was running. Say SWEEP.
    sweep_live = bool((snap.get("sweep") or {}).get("live"))
    head_rows = [
        ["factory", "RUN" if f.get("alive") else ("SWEEP" if sweep_live else "DEAD"),
         str(f.get("pid") or "-"),
         f"{f.get('age_s') if f.get('age_s') is not None else '?'}s",
         f"pass {f.get('pass') or '-'} {f.get('wave') or '-'}",
         (f.get("note") or "")[:70]],
        ["monkey", "RUN" if m.get("alive") else "DEAD", str(m.get("pid") or "-"),
         f"{m.get('age_s') if m.get('age_s') is not None else '?'}s",
         f"run {m.get('run_id') or '-'}",
         (m.get("note") or "")[:70]],
    ]
    out += _table("FACTORIES", ["WHO", "STATE", "PID", "BEAT", "PASS/RUN", "NOTE"],
                  head_rows, [9, 7, 8, 7, 28, 60], inner_w,
                  ["ok" if (f.get("alive") or sweep_live) else "err",
                   "ok" if m.get("alive") else "err"])
    smart = snap.get("smart") or {}
    if show_smart:
        st = smart.get("state") or {}
        tot = smart.get("totals") or {}
        gate = smart.get("gate") or []
        # One compact token per gate: `A=0.191` passes, `B!0.497` fails, `I~0.44` for
        # the inconclusive install-count test.  The number is the measured ratio, because
        # a bare pass/fail hides how close GATE B actually is.
        def _gate_token(g: dict) -> str:
            name = str(g.get("bucket") or "?")
            letter = name.split(":")[0][:1].upper() or "?"
            tail = name.split(":")[-1]
            mark = {"pass": "", "proven": "", "inconclusive": "~"}.get(tail, "!")
            try:
                return f"{letter}{mark}{float(g.get('value') or 0):.3g}"
            except (TypeError, ValueError):
                return f"{letter}{mark}?"
        gate_txt = "  ".join(_gate_token(g) for g in gate) or "-"
        age = smart.get("age_s")
        srun = smart.get("run") or {}
        out += _table(
            "SMART LOOP  (companion: finds bodies, never installs)",
            ["WHO", "STATE", "PID", "BEAT", "RUN/POLICY", "DECISIONS", "PUBLISHED",
             "ADOPTED", "PARKED", "GATE"],
            [["smart", "RUN" if smart.get("alive") else "STOP",
              str(smart.get("pid") or "-"),
              f"{age if age is not None else '?'}s",
              f"run {smart.get('run_id') or '-'} {srun.get('policy') or '-'}",
              str(tot.get("decisions") or 0),
              f"{tot.get('published') or 0}",
              str(tot.get("adopted") or 0),
              f"{st.get('parked') or 0}/{st.get('units') or 0}",
              gate_txt]],
            [7, 6, 8, 7, 18, 10, 10, 8, 10, 26], inner_w,
            ["ok" if smart.get("alive") else "dim"], "no smart loop row")
    else:
        out += _panel("SMART LOOP [collapsed]",
                      [(f"{(smart.get('totals') or {}).get('published', 0)} published, "
                        f"{(smart.get('totals') or {}).get('adopted', 0)} adopted; "
                        f"press m to show", "dim")], inner_w)
    if show_score:
        srows, sstyles = _score_rows(score)
        out += _table("SCOREBOARD", ["METRIC", "VALUE", "BAR", "MATCHED / Δ"],
                      srows, [10, 9, 30, 28], inner_w, sstyles)
        modules = score.get("modules") or []
        if modules and height >= 62:
            mrows = [[x.get("module") or "?", f"{x.get('code_pct', 0):5.1f}%",
                      f"{x.get('matched_units', 0)}/{x.get('total_units', 0)}",
                      _bar(x.get("code_pct") or 0.0, 16)]
                     for x in modules[:4]]
            out += _table("MODULES", ["MODULE", "CODE", "UNITS", "BAR"], mrows,
                          [10, 8, 10, 20], inner_w)
    else:
        out += _panel("SCOREBOARD [collapsed]",
                      [(f"code {score.get('code_pct', 0):.2f}%   "
                        f"data {score.get('data_pct', 0):.2f}%   "
                        f"units {score.get('unit_pct', 0):.2f}%   "
                        f"potential {score.get('hypothetical_pct', 0):.2f}%   "
                        f"press s to show", "dim")], inner_w)
    done_rows = snap.get("completed") or []
    if show_complete:
        drows = []
        proven = unproven = adoption = 0
        shown = []
        for row in done_rows:
            cls = row.get("provenance_class") or "adoption"
            if cls == "image-proven":
                proven += 1
            elif cls == "bare-unproven":
                unproven += 1
            else:
                adoption += 1
                continue          # a chain-backed body is not work in hand
            shown.append(row)
        for row in shown:
            age = row.get("age_s")
            drows.append([str(row.get("unit") or "?"),
                          f"{int(row['bytes']):,}" if row.get("bytes") else "?",
                          str(row.get("source") or "?")[:38],
                          f"{age if age is not None else '?'}s"])
        out += _table(f"100% BODIES  proven ({proven})  unproven ({unproven})  "
                      f"adoption, excluded ({adoption})",
                      ["UNIT", "BYTES", "SOURCE", "AGE"],
                      drows, [44, 9, 40, 8], inner_w, None,
                      "no uninstalled exact body")
        out += _panel("", [(f"{adoption} chain-backed body(s) are NOT installable: they "
                            "need post='true' and an image proof. See the wall table "
                            "(class adoption-only).", "dim")], inner_w)
    else:
        out += _panel("100% BODIES [collapsed]",
                      [(f"{len(done_rows)} body(s) carry the old installable flag; press c "
                        "to see which are image-proven", "dim")], inner_w)
    def work_table(kind: str, label: str, available: int) -> list:
        rows = []
        styles = []
        selected = (snap.get("selected") or {}).get(kind) or {}
        selunit = selected.get("unit")
        active = (snap.get("active") or {}).get(kind) or []
        names = [row.get("unit") for row in active]
        idx = names.index(selunit) if selunit in names else 0
        cap = 8
        start = max(0, min(max(0, len(active) - cap), idx - cap // 2))
        for row in active[start:start + cap]:
            unit = row.get("unit") or "?"
            age = _ago(row.get("ts"), now)
            fold = row.get("correctness")
            size = row.get("unit_bytes")
            stage_txt = str(row.get("stage") or "-")
            if kind == "smart":
                # The smart loop's rows are decisions, not ladder stages: which budget
                # slice bought this unit matters more than the stage name.
                stage_txt = f"{stage_txt}/{row.get('slice') or '-'}"
            rows.append([
                "▶" if unit == selunit else " ",
                unit,
                f"{size:,}" if size is not None else "?",
                f"{fold:5.1f}%" if fold is not None else "    ?",
                _impr_text(row.get("improved")),
                stage_txt,
                f"{age if age is not None else '?'}s",
                _fmt_tuple([row.get("size_equal"), row.get("multiset_equal"),
                            row.get("seq_exact"), row.get("folded_exact")]),
            ])
            styles.append("sel" if unit == selunit else "normal")
        # DEFECT fixed: with no active rows `idx` stays 0, so this rendered "1/0" and the
        # table looked like it was working on one of nothing.  An empty table is 0/0.
        title = (f"{label}  {idx + 1 if active else 0}/{len(active)}"
                 f"{'  <FOCUS>' if focus == kind else ''}")
        detail = None
        detail_after = None
        if expanded == kind and selunit:
            selected_detail = (snap.get("selected") or {}).get(kind)
            if selected_detail and selected_detail.get("unit") == selunit:
                detail = _detail_rows(selected_detail, now, show_diff)
                if start <= idx < start + len(rows):
                    detail_after = idx - start
        return _table(title, ["", "UNIT", "BYTES", "CORRECT", "IMPR", "STAGE", "AGE",
                              "TUPLE"],
                      rows, [1, 26, 8, 8, 7, 10, 7, 22], available, styles,
                      "no active unit", detail_after=detail_after, detail=detail)
    # Stacked, not side by side: one curses row can carry only one attribute, so a
    # selected factory row used to highlight the monkey table's row too.  Each table now
    # collapses on its own (`w` on the focused table, `W` for all three).
    work_counts = {k: len((snap.get("active") or {}).get(k) or []) for k in show_work}
    for kind, label in (("factory", "FACTORY WORK"), ("monkey", "MONKEY WORK"),
                        ("smart", "SMART WORK")):
        if show_work[kind]:
            out += work_table(kind, label, inner_w)
        else:
            out += _panel(f"{label} [collapsed]",
                          [(f"{work_counts[kind]} unit(s); press w on this table's "
                            f"focus (or W for all) to show", "dim")], inner_w)
    if not show_accept:
        out += _panel("ACCEPTANCE [collapsed]",
                      [(f"accepted {acc.get('accepted', 0)}  adopted {acc.get('adopted', 0)}  "
                        f"pending {acc.get('pending', 0)}  press a to show", "dim")], inner_w)
    if show_accept:
        arows = []
        astyles = []
        for row in (acc.get("pending_rows") or [])[:6]:
            arows.append(["pending", row.get("unit") or "?",
                          _fmt_tuple(row.get("child_tuple")),
                          f"{row.get('age_s') if row.get('age_s') is not None else '?'}s",
                          f"best {row.get('best_seq')}/{row.get('best_fold')}"])
            astyles.append("warn")
        for row in (acc.get("adopted_rows") or [])[:4]:
            arows.append(["adopted", row.get("unit") or "?",
                          _fmt_tuple(row.get("child_tuple")),
                          f"{row.get('age_s') if row.get('age_s') is not None else '?'}s",
                          (row.get("waves") or "")[:40]])
            astyles.append("ok")
        out += _table("ACCEPTANCE",
                      ["STATE", "UNIT", "TUPLE", "AGE", "FACTORY/BEST"],
                      arows, [8, 36, 30, 8, 40], inner_w, astyles, "nothing pending")
    if show_smart:
        srows = []
        sstyles = []
        for row in (smart.get("results") or [])[:8]:
            verdict = ("PUBLISHED" if row.get("published") else
                       "adopted" if row.get("adopted") else
                       "superseded" if row.get("superseded") else
                       (row.get("reason") or "-"))
            srows.append([str(row.get("unit") or "?"),
                          str(row.get("slice") or "-"),
                          _fmt_tuple(row.get("parent_tuple")),
                          _fmt_tuple(row.get("child_tuple")),
                          f"{_f(row.get('cost_s')):.0f}s",
                          verdict[:24]])
            sstyles.append("ok" if row.get("published") or row.get("adopted") else "dim")
        out += _table(f"SMART LOOP RECENT  ({len(srows)} of "
                      f"{(smart.get('totals') or {}).get('decisions', 0)})",
                      ["UNIT", "SLICE", "PARENT", "CHILD", "COST", "VERDICT"],
                      srows, [40, 9, 26, 26, 7, 24], inner_w, sstyles,
                      "no smart-loop decision yet")
    if not show_events:
        out += _panel("EVENT FEED [collapsed]",
                      [(f"{len(events)} recent event(s); press e to show", "dim")], inner_w)
    if show_events:
        erows = []
        estyles = []
        for event in events[:10]:
            stamp = time.strftime("%H:%M:%S", time.localtime(event.get("ts") or now))
            erows.append([stamp, event.get("kind") or "?", event.get("unit") or "?",
                          (event.get("text") or "")[:100]])
            estyles.append("dim")
        out += _table("EVENT FEED", ["TIME", "K", "UNIT", "EVENT"],
                      erows, [9, 2, 38, 100], inner_w, estyles, "no recent event")
    near_rows = snap.get("near_misses") or []
    if show_near:
        nrows = []
        for row in near_rows:
            age = row.get("age_s")
            nrows.append([str(row.get("unit") or "?"),
                          f"{int(row['bytes']):,}" if row.get("bytes") else "?",
                          _fmt_tuple(row.get("tuple")),
                          str(row.get("source") or "?")[:36],
                          f"{age if age is not None else '?'}s"])
        out += _table(f"NEAR MISSES  folded > 90  ({len(near_rows)})",
                      ["UNIT", "BYTES", "TUPLE", "SOURCE", "AGE"],
                      nrows, [42, 8, 30, 36, 8], inner_w, None,
                      "no near miss above 90")
    else:
        out += _panel("NEAR MISSES [collapsed]",
                      [(f"{len(near_rows)} folded >90 body(s); press n to show",
                        "dim")], inner_w)
    out.append(("q quit  p pause  Tab/1-2-3 focus  ↑/↓ j/k select  Enter details  "
                "PgUp/PgDn scroll  w work(focus)  W work(all)  d diff  s score  "
                "c 100%  n near  a accept  e events  m smart  u run  r refresh  "
                "y copy screen  Esc close/unpin",
                "dim"))
    return out


def render(snap: dict, width: int = 180, height: int = 50,
           focus: str = "factory", show_diff: bool = True,
           show_events: bool = True, show_accept: bool = True,
           show_score: bool = True, no_color: bool = True,
           show: dict | None = None, scroll: int = 0,
           expanded: str | None = None) -> list:
    all_lines = render_all(snap, width, height, focus, show_diff, show_events,
                           show_accept, show_score, no_color, show, expanded)
    total = len(all_lines)
    scroll = max(0, min(int(scroll or 0), max(0, total - max(1, height))))
    clipped = [(text[:max(1, width - 1)], style)
               for text, style in all_lines[scroll:scroll + max(1, height)]]
    while len(clipped) < height:
        clipped.append(("", "normal"))
    return clipped


def _wheel_delta(bstate: int) -> int:
    """-1 for wheel up, +1 for wheel down, 0 for anything else.

    Curses reports the wheel as BUTTON4/BUTTON5 and terminals disagree on whether that is
    a press, a release, or both, so all four flags count.  Kept as a pure function because
    a mouse event cannot be exercised from a self-test without a TTY.
    """
    if not bstate:
        return 0
    for flag, delta in (("BUTTON4_PRESSED", -1), ("BUTTON4_RELEASED", -1),
                        ("BUTTON5_PRESSED", 1), ("BUTTON5_RELEASED", 1)):
        if bstate & getattr(curses, flag, 0):
            return delta
    return 0


def _yank(lines: list[tuple[str, str]]) -> str:
    """Put the VISIBLE screen on the system clipboard (or a file), as plain text.

    Curses owns the screen, so the terminal's own selection is the app's to give back: while
    paused the mouse mask is dropped and a drag selects normally. `y` is the explicit path -
    it takes exactly what is on screen, in reading order, with the box drawing intact.
    """
    text = "\n".join(t.rstrip() for t, _ in lines)
    for cmd in (["wl-copy"], ["xclip", "-selection", "clipboard"],
                ["xsel", "--clipboard", "--input"]):
        exe = shutil.which(cmd[0])
        if not exe:
            continue
        try:
            proc = subprocess.run([exe, *cmd[1:]], input=text, text=True, timeout=5)
            if proc.returncode == 0:
                return f"copied {len(lines)} lines to the clipboard ({cmd[0]})"
        except (OSError, subprocess.SubprocessError):
            continue
    path = ROOT / "build" / "scratch" / "factory_watch" / "screen.log"
    try:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text + "\n")
        return f"no clipboard tool; wrote {len(lines)} lines to {path}"
    except OSError as exc:
        return f"copy failed: {exc}"


def _curses_main(stdscr, args) -> int:
    curses.curs_set(0)
    stdscr.keypad(True)
    stdscr.nodelay(True)
    if curses.has_colors() and not args.no_color:
        curses.start_color()
        try:
            curses.use_default_colors()
        except curses.error:
            pass
        curses.init_pair(1, curses.COLOR_CYAN, -1)
        curses.init_pair(2, curses.COLOR_GREEN, -1)
        curses.init_pair(3, curses.COLOR_YELLOW, -1)
        curses.init_pair(4, curses.COLOR_RED, -1)
        curses.init_pair(5, curses.COLOR_WHITE, -1)
    # The wheel scrolls the WINDOW, never the selection: scrolling past a unit must not
    # change which row Enter would expand.  Reporting is best-effort - a terminal without
    # mouse support ignores the mask and every other key keeps working.
    try:
        curses.mousemask(curses.ALL_MOUSE_EVENTS)
        curses.mouseinterval(0)
    except curses.error:
        pass
    attrs = _attrs(args.no_color)
    focus = "factory"
    pins = {"factory": args.factory_unit, "monkey": args.monkey_unit, "smart": None}
    paused = False
    show_diff = True
    expanded: str | None = None
    shown = {"score": True, "factory_work": True, "monkey_work": True,
             "smart_work": True, "accept": True, "events": True,
             "complete": True, "near": True, "smart": True, "run": True}
    snap = None
    last = 0.0
    scroll = 0
    message = ""
    message_until = 0.0
    while True:
        now = time.time()
        if not paused and (snap is None or now - last >= args.interval):
            try:
                snap = read_snapshot(pins["factory"], pins["monkey"],
                                     args.pending_limit, args.events)
            except Exception as exc:  # noqa: BLE001
                snap = {"now": now, "factory": {"pid": None, "alive": False,
                                                "age_s": None, "note": str(exc)},
                        "monkey": {"pid": None, "alive": False, "age_s": None,
                                   "note": ""},
                        "active": {"factory": [], "monkey": []},
                        "selected": {"factory": None, "monkey": None},
                        "acceptance": {"accepted": 0, "adopted": 0, "pending": 0,
                                       "superseded": 0, "closed": 0, "rate": None,
                                       "pending_rows": [], "adopted_rows": []},
                        "scoreboard": {}, "events": [], "queue": {}, "claims": 0,
                        "db": {"path": str(DB), "bytes": 0, "wal_bytes": 0}}
            last = now
        height, width = stdscr.getmaxyx()
        all_lines = render_all(
            snap, max(40, width), max(12, height), focus, show_diff,
            shown["events"], shown["accept"], shown["score"], args.no_color,
            show=shown, expanded=expanded)
        total = len(all_lines)
        scroll = max(0, min(scroll, max(0, total - height)))
        stdscr.erase()
        for row, (text, style) in enumerate(all_lines[scroll:scroll + height]):
            if row >= height:
                break
            try:
                stdscr.addnstr(row, 0, text, max(1, width - 1), attrs.get(style, 0))
            except curses.error:
                pass
        status = ""
        if time.time() < message_until:
            status = message
        elif paused:
            status = ("PAUSED - drag to select, copy with the terminal; `y` copies the whole "
                      "screen, `p` or `r` resumes")
        if status:
            try:
                stdscr.addnstr(height - 1, 0, status.ljust(max(1, width - 1))[:width - 1],
                               max(1, width - 1), attrs.get("warn", 0))
            except curses.error:
                pass
        stdscr.refresh()
        try:
            key = stdscr.getch()
        except curses.error:
            key = -1
        if key == -1:
            time.sleep(0.02)
        if key == 27:
            # Some terminals still send an ESC sequence even with keypad(True).
            seq = []
            for _ in range(8):
                nxt = stdscr.getch()
                if nxt == -1:
                    time.sleep(0.01)
                    continue
                seq.append(nxt)
                if nxt in (ord("A"), ord("B"), ord("C"), ord("D")):
                    break
            if seq[-2:] in ([ord("["), ord("A")], [ord("O"), ord("A")]):
                key = curses.KEY_UP
            elif seq[-2:] in ([ord("["), ord("B")], [ord("O"), ord("B")]):
                key = curses.KEY_DOWN
        if key == curses.KEY_MOUSE:
            try:
                _mid, _mx, _my, _mz, bstate = curses.getmouse()
            except curses.error:
                bstate = 0
            delta = _wheel_delta(bstate)
            if delta:
                step = max(1, height // 6)
                scroll = max(0, min(scroll + delta * step, max(0, total - height)))
            key = -1
        if key == ord("j"):
            key = curses.KEY_DOWN
        elif key == ord("k"):
            key = curses.KEY_UP
        if key in (ord("q"), ord("Q")):
            return 0
        if key == ord("p"):
            paused = not paused
            # WHILE PAUSED THE TERMINAL OWNS THE MOUSE.  The mask is on for wheel scrolling,
            # which also swallows drag-to-select; dropping it in pause makes select-and-copy
            # behave like any other text, and `p`/`r` restores scrolling.
            try:
                curses.mousemask(0 if paused else curses.ALL_MOUSE_EVENTS)
            except curses.error:
                pass
            last = 0.0
        elif key in (ord("r"), ord("R")):
            # `r` is the resume the banner promises: refresh NOW and give the mouse back.
            if paused:
                paused = False
                try:
                    curses.mousemask(curses.ALL_MOUSE_EVENTS)
                except curses.error:
                    pass
            last = 0.0
        elif key == 9:  # Tab cycles all three worker tables
            focus = {"factory": "monkey", "monkey": "smart",
                     "smart": "factory"}[focus]
            last = 0.0
        elif key in (ord("1"),):
            focus = "factory"
            last = 0.0
        elif key in (ord("2"),):
            focus = "monkey"
            last = 0.0
        elif key in (ord("3"),):
            focus = "smart"
            last = 0.0
        elif key in (ord("d"), ord("D")):
            show_diff = not show_diff
        elif key in (ord("a"), ord("A")):
            shown["accept"] = not shown["accept"]
        elif key in (ord("e"), ord("E")):
            shown["events"] = not shown["events"]
        elif key in (ord("s"), ord("S")):
            shown["score"] = not shown["score"]
        elif key in (ord("w"),):
            # Collapse the table you are looking at; `W` collapses all three.
            shown[f"{focus}_work"] = not shown.get(f"{focus}_work", True)
        elif key in (ord("W"),):
            target = not all(shown.get(f"{k}_work", True)
                             for k in ("factory", "monkey", "smart"))
            for kind in ("factory", "monkey", "smart"):
                shown[f"{kind}_work"] = target
        elif key in (ord("c"), ord("C")):
            shown["complete"] = not shown["complete"]
        elif key in (ord("n"), ord("N")):
            shown["near"] = not shown["near"]
        elif key in (ord("m"), ord("M")):
            shown["smart"] = not shown["smart"]
        elif key in (ord("u"), ord("U")):
            shown["run"] = not shown["run"]
        elif key in (curses.KEY_ENTER, 10, 13):
            if focus in ("factory", "monkey"):
                shown[f"{focus}_work"] = True
                expanded = _toggle_expanded(expanded, focus)
            last = 0.0
        elif key == 27:  # Esc closes the expanded row first, then unpins
            if expanded:
                expanded = None
            else:
                pins[focus] = None
            last = 0.0
        elif key in (ord("y"), ord("Y")):
            message = _yank(all_lines[scroll:scroll + height])
            message_until = time.time() + 8
        elif key in (curses.KEY_PPAGE, curses.KEY_NPAGE):
            page = max(1, height - 3)
            scroll = max(0, min(scroll + (-page if key == curses.KEY_PPAGE else page),
                                max(0, total - height)))
        elif key in (curses.KEY_UP, curses.KEY_DOWN):
            active = (snap.get("active") or {}).get(focus) or []
            if active:
                current = pins[focus] or (snap.get("selected") or {}).get(focus, {}).get("unit")
                pins[focus] = _move_selection(active, current,
                                              1 if key == curses.KEY_DOWN else -1)
                last = 0.0


def _plain(snap: dict, args) -> int:
    if args.json:
        print(json.dumps(snap, indent=1, default=str))
        return 0
    width, height = args.width, args.height
    if not width or not height:
        size = shutil.get_terminal_size(fallback=(180, 55))
        width = width or size.columns
        height = height or size.lines
    for text, _style in render(snap, width, height, "factory", True, True, True,
                               True, no_color=True):
        print(text.rstrip())
    return 0


# ------------------------------------------------------------------ self test

def self_test() -> int:
    failures = []
    try:
        snap = read_snapshot(event_limit=5, pending_limit=3)
        for key in ("factory", "monkey", "smart", "active", "selected", "acceptance",
                    "scoreboard", "events", "queue", "claims", "db", "run"):
            if key not in snap:
                failures.append(f"snapshot missing {key}")
        lines = render(snap, 180, 40, no_color=True)
        if len(lines) != 40:
            failures.append(f"render returned {len(lines)} lines, want 40")
        if not any("FACTORIES" in text for text, _ in lines):
            failures.append("render has no FACTORIES header")
        if not any("SMART LOOP" in text for text, _ in lines):
            failures.append("render has no SMART LOOP header")
        if snap.get("run") and not any("RUN " in text for text, _ in lines):
            failures.append("render has no RUN header")
        for key in ("passes", "improved_units", "gain_events", "movers", "churn",
                    "gain_series", "attempt_series"):
            if snap.get("run") and key not in snap["run"]:
                failures.append(f"run summary missing {key}")
        if not isinstance(snap["acceptance"].get("pending"), int):
            failures.append("acceptance pending is not an integer")
        if not isinstance(snap["events"], list):
            failures.append("events is not a list")
        wheel = ((curses.BUTTON4_PRESSED, -1), (curses.BUTTON4_RELEASED, -1),
                 (curses.BUTTON5_PRESSED, 1), (curses.BUTTON5_RELEASED, 1),
                 (curses.BUTTON1_PRESSED, 0), (0, 0))
        for bstate, want in wheel:
            got = _wheel_delta(bstate)
            if got != want:
                failures.append(f"wheel {bstate} -> {got}, want {want}")
    except Exception as exc:  # noqa: BLE001
        failures.append(f"{type(exc).__name__}: {exc}")
    print(json.dumps({"self_test": "fail" if failures else "ok",
                      "failures": failures}, indent=1))
    return 1 if failures else 0


# ------------------------------------------------------------------ cli

def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--interval", type=float, default=2.0)
    ap.add_argument("--factory-unit")
    ap.add_argument("--monkey-unit")
    ap.add_argument("--pending-limit", type=int, default=10)
    ap.add_argument("--events", type=int, default=40)
    ap.add_argument("--once", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--no-color", action="store_true")
    ap.add_argument("--width", type=int, default=0)
    ap.add_argument("--height", type=int, default=0)
    args = ap.parse_args(argv)
    if args.self_test:
        return self_test()
    if args.once or args.json:
        return _plain(read_snapshot(args.factory_unit, args.monkey_unit,
                                    args.pending_limit, args.events), args)
    if not sys.stdout.isatty():
        # A redirected stdout cannot host curses; print one safe snapshot instead.
        return _plain(read_snapshot(args.factory_unit, args.monkey_unit,
                                    args.pending_limit, args.events), args)
    try:
        return curses.wrapper(_curses_main, args)
    except KeyboardInterrupt:
        return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
