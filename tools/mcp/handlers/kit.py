"""Lane-facing composition tools: the kit, the finish, the report, the asm gate.

WHY THIS MODULE EXISTS
----------------------
The catalogue already had every measurement primitive, and lanes still spent their first
ten calls re-discovering state that the database holds: the registered recipe, the best
stored body (which `candidate_body` returns as TEXT, not a path), what earlier lanes
measured, what the residual class is, and whether they hold a claim. Three separate
failures this session came from that gap rather than from codegen:

  * a body measured 64/65 words at `-O4,p` and 100% under its registered recipe;
  * eleven "exact" rows were inline-asm transcriptions nobody had flagged;
  * two lanes ended with claims still held and one could not record its findings at all
    because the MCP server had dropped.

So these are compositions, not new measurements:

    close_kit(unit)      one call: recipe, best body ON DISK, measured tuple, residual
                         classes, prior findings, claim state, next step.
    lane_finish(...)     write the wave's findings, release the claims, say what is left.
    lane_report(lane)    what am I holding, what did I just measure, what is in my dir.
    asm_scan(...)        is this body an asm transcription (and is the block allowed)?
    frontier_refresh()   re-measure the best stored body of open units never measured.

Installing is NOT here: a lane never installs. `lane_finish` only releases; promotion is
the orchestrator's job and lives in tools/integrate.py, which refuses a unit held by a
live lane - so a lane cannot promote its own work even if it tried.
"""
from __future__ import annotations

import json
import sqlite3
import time
from pathlib import Path

import paths

DB = paths.ROOT / "scratch" / "data" / "project.db"


# ------------------------------------------------------------------ helpers

def _post_for(module: str, name: str) -> str:
    import handlers.lanes as L  # noqa: PLC0415
    _, _, post = L._conf()
    return post.get(f"{module}:{name}") or post.get(name) or ""


def _recipe(module: str, name: str) -> tuple[str, list[str], str]:
    import handlers.lanes as L  # noqa: PLC0415
    compiler, flags = L.resolve_recipe(module, name, None, None)
    return compiler, flags, _post_for(module, name)


def _ranked_bodies(unit: str) -> list[dict]:
    """Stored bodies, best first, by the progress tuple then pct (see handlers.memo)."""
    import cand_store  # noqa: PLC0415
    try:
        import handlers.memo as MEMO  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        MEMO = None
    rows = cand_store.get(unit, min_pct=0.0)

    def key(r):
        m = (MEMO.best_for(unit, r["sha1"]) if MEMO else None) or {}
        return (0 if m.get("size_equal") else 1,
                -(m.get("seq_exact") if m.get("seq_exact") is not None else -1),
                -(m.get("folded_exact") if m.get("folded_exact") is not None else -1),
                -(r.get("pct") or 0))
    return sorted(rows, key=key)


def _materialise(unit: str, row: dict, out_dir: Path) -> str:
    """Write a stored body (cand_store returns TEXT, not a path) and return its path."""
    stem = unit.rpartition(":")[2]
    d = out_dir / stem
    d.mkdir(parents=True, exist_ok=True)
    suffix = row.get("suffix") or ".c"
    path = d / f"{row['sha1'][:10]}{suffix}"
    if not path.is_file() or path.read_text(errors="replace") != row["src"]:
        path.write_text(row["src"])
    try:
        return str(path.relative_to(paths.ROOT))
    except ValueError:
        return str(path)


def _asm_info(text: str, unit: str) -> dict:
    """Asm blocks with line numbers and whether the allow-list covers them."""
    try:
        import faithful  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        return {"asm_block": False, "blocks": [], "note": "faithful.py unavailable"}
    allowed = faithful.allow_list()
    module, _, stem = unit.partition(":")
    permitted = set(allowed.get(unit) or []) | set(allowed.get(stem) or [])
    blocks = []
    for name, pos in faithful.find_asm_positions(text):
        line = text.count("\n", 0, pos) + 1
        ok = "*" in permitted or name in permitted
        blocks.append({"name": name, "line": line, "allowed": ok})
    return {"asm_block": bool(blocks), "blocks": blocks,
            "allow_listed": all(b["allowed"] for b in blocks) if blocks else True}


# ------------------------------------------------------------------ close_kit

def close_kit(unit: str, lane: str | None = None, out_dir: str | None = None,
              bodies: int = 2, measure: bool = True) -> dict:
    """Everything needed to start on one unit, in one call, with the body on disk.

    The body is materialised because `candidate_body` returns body TEXT; every lane that
    tried to compile it directly fed source code to `prepare_candidate` as a path.
    """
    import handlers.protofast as PF  # noqa: PLC0415
    import handlers.lanes as L  # noqa: PLC0415

    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    full = f"{module}:{name}"
    compiler, flags, post = _recipe(module, name)
    rows = _ranked_bodies(full)
    out = Path(out_dir) if out_dir else (paths.ROOT / "scratch" / "work"
                                         / f"w_{lane or 'kit'}" / "kit")
    if not out.is_absolute():
        out = paths.ROOT / out
    kits = []
    for row in rows[:max(1, bodies)]:
        path = _materialise(full, row, out)
        kits.append({"src": path, "sha1": row["sha1"], "pct": row.get("pct"),
                     "compiler": row.get("compiler"), "flags": row.get("flags")})
    kit = {"unit": full, "status": (resolved["row"] or {}).get("status"),
           "text_size": (resolved["row"] or {}).get("text_size"),
           "recipe": {"compiler": compiler, "flags": flags, "post": post},
           "bodies": kits, "measured": None, "arm": None}
    if kits and measure:
        best = kits[0]["src"]
        try:
            rep = PF.body_report(full, best, None, None, None, lane=lane)
        except TypeError:
            rep = PF.body_report(full, best, None, None, None)
        if rep.get("built"):
            kit["measured"] = {k: rep.get(k) for k in
                               ("size", "size_equal", "seq_exact", "folded_exact",
                                "multiset_equal", "first_structural", "positional_pct",
                                "reloc_equal")}
            kit["measured"]["opcode_bag"] = dict(
                list((rep.get("opcode_bag") or {}).items())[:8])
            kit["measured"]["opcode_bag_retail_only"] = dict(
                list((rep.get("opcode_bag_retail_only") or {}).items())[:8])
            text = ""
            try:
                text = (paths.ROOT / best).read_text(errors="replace")
            except OSError:
                pass
            if text:
                kit["arm"] = _asm_info(text, full)
        else:
            kit["measured"] = {"error": (rep.get("error") or "")[-400:]}
    triage = PF.unit_triage(full)
    kit["findings"] = triage.get("findings", [])[:6]
    kit["atlas"] = triage.get("atlas")
    kit["claim"] = triage.get("claim")
    kit["verdict"] = triage.get("verdict")
    if lane:
        try:
            kit["notices"] = PF._lane_touch(lane)
        except Exception:  # noqa: BLE001
            kit["notices"] = []
    m = kit.get("measured") or {}
    if m.get("size_equal") and m.get("seq_exact") == 100.0:
        step = "installable as-is: hand it to the orchestrator (a lane never installs)"
    elif m.get("error"):
        step = "the best stored body does not compile; read the error, then the findings"
    elif not kits:
        step = "no stored body: this is a cold lift; family_lookup for a sibling shape"
    else:
        first = (m.get("first_structural") or {})
        step = (f"start from {kits[0]['src']}; first structural word "
                f"{first.get('off')} R {first.get('retail')} C {first.get('cand')}; "
                f"classes via diff_report, fixers via post_chain")
    kit["next"] = step
    return kit


# ------------------------------------------------------------------ lane_finish

def lane_finish(lane: str, findings: list[dict] | None = None, release: bool = True,
                wave: str | None = None, force: bool = False) -> dict:
    """Record a lane's findings and release its claims, in one call.

    The protocol is "findings before you release", so the default refuses to release a
    lane that still holds units and has written no findings: a parked unit without a
    blocker is the state that made four units get re-diagnosed three or four times.
    `force` releases anyway and says so.
    """
    import handlers.database as DBH  # noqa: PLC0415
    import handlers.protofast as PF  # noqa: PLC0415

    if not lane:
        return {"ok": False, "error": "lane is required"}
    status = PF.lane_status(lane)
    held = [u.get("unit") for u in status.get("units", [])]
    findings = findings or []
    if held and not findings and not force:
        return {"ok": False, "held": held,
                "error": ("refusing to finish: you hold units and recorded no findings. "
                          "Write the blocker for each unit (klass + claim + evidence), then "
                          "call again. Use force=true only if the units genuinely do not "
                          "need a note."),
                "manifest": _manifest_info(lane)}
    recorded = 0
    for f in findings:
        claim = (f.get("claim") or "").strip()
        if not claim:
            continue
        DBH.finding_add(claim=claim, topic=f.get("topic") or (wave or lane),
                        evidence=f.get("evidence") or "",
                        confidence=f.get("confidence") or "medium",
                        unit=f.get("unit"), module=f.get("module"),
                        klass=f.get("klass") or "general",
                        offset=f.get("offset"), recipe=f.get("recipe"),
                        wave=wave or lane, author=lane)
        recorded += 1
    released = PF.lane_release(lane=lane) if release else {"released": 0}
    after = PF.lane_status(lane)
    return {"ok": True, "lane": lane, "findings_recorded": recorded,
            "released": released.get("released", 0),
            "still_held": [u.get("unit") for u in after.get("units", [])],
            "manifest": _manifest_info(lane),
            "pending_notices": _pending_notices(lane)}


def _manifest_info(lane: str) -> dict:
    base = paths.ROOT / "scratch" / "work" / f"w_{lane}"
    out = {"dir": str(base.relative_to(paths.ROOT)), "manifest": None, "rows": 0,
           "clean": None, "clean_rows": 0}
    for key, name in (("manifest", "manifest.json"), ("clean", "manifest.clean.json")):
        p = base / name
        try:
            data = json.loads(p.read_text())
        except (OSError, ValueError):
            continue
        out[key] = str(p.relative_to(paths.ROOT))
        out["rows" if key == "manifest" else "clean_rows"] = (
            len(data) if isinstance(data, list) else len(data.get("units") or []) or 1)
    return out


def _pending_notices(lane: str) -> int:
    con = sqlite3.connect(DB, timeout=60)
    con.execute("PRAGMA busy_timeout=60000")
    try:
        return con.execute("SELECT COUNT(*) FROM lane_notice WHERE lane=? "
                           "AND delivered IS NULL", (lane,)).fetchone()[0]
    except sqlite3.Error:
        return 0
    finally:
        con.close()


# ------------------------------------------------------------------ lane_report

def lane_report(lane: str) -> dict:
    """What a lane is holding and what it has actually measured, without reading the disk."""
    import handlers.protofast as PF  # noqa: PLC0415

    status = PF.lane_status(lane)
    units = status.get("units", [])
    con = sqlite3.connect(DB, timeout=60)
    con.execute("PRAGMA busy_timeout=60000")
    con.row_factory = sqlite3.Row
    try:
        recent = []
        try:
            recent = [dict(r) for r in con.execute(
                "SELECT unit, compiler, flags, size_equal, seq_exact, folded_exact, ts "
                "FROM body_measure ORDER BY ts DESC LIMIT 8")]
        except sqlite3.Error:
            pass
        claimed = [(r["unit"], r["lane"], r["fence"], r["beat"], r["expires_at"])
                   for r in con.execute(
                       "SELECT unit, lane, fence, beat, expires_at FROM lane_claim "
                       "WHERE lane=? ORDER BY unit", (lane,))]
    except sqlite3.Error:
        claimed = []
    finally:
        con.close()
    now = time.time()
    base = paths.ROOT / "scratch" / "work" / f"w_{lane}"
    files = []
    if base.is_dir():
        for p in sorted(base.rglob("*"), key=lambda p: -p.stat().st_mtime)[:8]:
            if p.is_file():
                files.append({"path": str(p.relative_to(paths.ROOT)),
                              "age_min": round((now - p.stat().st_mtime) / 60, 1),
                              "bytes": p.stat().st_size})
    return {"lane": lane,
            "held": [{"unit": u, "fence": f, "beat_age_min": round((now - b) / 60, 1),
                      "expires_in_min": round((e - now) / 60, 1)}
                     for u, _l, f, b, e in claimed],
            "units": units,
            "pending_notices": _pending_notices(lane),
            "recent_measurements": recent,
            "newest_files": files,
            "manifest": _manifest_info(lane),
            "note": ("`recent_measurements` is the whole tree's latest rows - your lane's "
                     "units are the ones in `held`; if a held unit has no measurement row in "
                     "this list, you have not measured it yet")}


# ------------------------------------------------------------------ asm_scan

def asm_scan(src: str | None = None, unit: str | None = None,
             text: str | None = None) -> dict:
    """Is this source an inline-asm transcription, and is the block allow-listed?

    Eleven of nineteen "exact" rows a fleet sweep found were asm transcriptions that the
    submit guard rejected. This is that check, callable before a lane spends a pass.
    """
    body = text
    path = None
    full = unit or ""
    if src:
        p = Path(src)
        if not p.is_absolute():
            p = paths.ROOT / p
        try:
            body = p.read_text(errors="replace")
            path = str(p.relative_to(paths.ROOT))
        except OSError as exc:
            return {"error": f"cannot read {src}: {exc}"}
        if not full:
            full = p.stem
    if body is None:
        if not unit:
            return {"error": "pass src, unit or text"}
        resolved = paths.resolve_unit(unit)
        full = f"{resolved['module']}:{resolved['unit']}"
        d = paths.ROOT / "src" / "GF7E01" / ("" if resolved["module"] == "main"
                                            else resolved["module"])
        for suffix in (".c", ".cp"):
            p = d / f"{resolved['unit']}{suffix}"
            if p.is_file():
                body = p.read_text(errors="replace")
                path = str(p.relative_to(paths.ROOT))
                break
        if body is None:
            return {"unit": full, "error": "no installed source; pass src or text"}
    info = _asm_info(body, full)
    return {"unit": full, "src": path, **info,
            "verdict": ("ASM TRANSCRIPTION - not installable; write C"
                        if info.get("asm_block") and not info.get("allow_listed")
                        else ("asm block, allow-listed" if info.get("asm_block")
                              else "no asm block"))}


# ------------------------------------------------------------------ frontier_refresh

def _fail_reason(error: str) -> str:
    """The compiler's first real diagnostic, not the tail of its abort banner.

    mwcc prints `<source line>`, then `#   Error:   ^^`, then the MESSAGE on the next line,
    so the useful text is the line AFTER the marker. Taking the last line returned
    "User break, cancelled..." and taking the Error line returned a row of carets.
    """
    lines = [ln.rstrip() for ln in (error or "").splitlines()]
    for i, ln in enumerate(lines):
        if "error:" in ln.lower():
            for nxt in lines[i + 1:]:
                t = nxt.strip().lstrip("#").strip()
                if t and not t.startswith(("^", "Too many errors", "User break")):
                    return t[:180]
            return ln.strip()[:180]
    for ln in reversed(lines):
        t = ln.strip()
        if t and not t.startswith(("###", "User break", "Too many errors")):
            return t[:180]
    return ""


def frontier_refresh(limit: int = 40, jobs: int = 3, min_bytes: int = 0,
                     retry_failed: bool = False) -> dict:
    """Measure the best stored body of open units that have no body_measure row yet.

    The measured frontier (`frontier`) is the dispatch signal now, and it goes stale the
    moment units close or new bodies arrive. This is the incremental top-up: it never
    re-measures a unit that already has a row, so repeated calls walk the frontier.
    """
    import multiprocessing as mp  # noqa: PLC0415
    from concurrent.futures import ProcessPoolExecutor  # noqa: PLC0415

    import body_sweep as BS  # noqa: PLC0415
    import cand_store  # noqa: PLC0415

    con = sqlite3.connect(DB, timeout=120)
    con.execute("PRAGMA busy_timeout=120000")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE IF NOT EXISTS frontier_fail ("
                "unit TEXT PRIMARY KEY, reason TEXT, ts REAL)")
    try:
        skip = "" if retry_failed else (
            " AND NOT EXISTS (SELECT 1 FROM frontier_fail ff WHERE ff.unit = w.unit)")
        rows = [dict(r) for r in con.execute(
            "SELECT w.unit AS unit, u.text_size AS size, MAX(w.pct) AS best "
            "FROM w_cand_src w JOIN unit u ON u.module || ':' || u.name = w.unit "
            "WHERE u.status != 'matched' AND u.text_size >= ? "
            "AND NOT EXISTS (SELECT 1 FROM body_measure bm WHERE bm.unit = w.unit)"
            + skip +
            " GROUP BY w.unit ORDER BY u.text_size DESC LIMIT ?", (min_bytes, limit))]
    finally:
        con.close()
    if not rows:
        return {"measured": 0, "note": "every open unit with a stored body is measured"}
    work, out_dir = [], paths.ROOT / "scratch" / "work" / "w_frontier" / "bodies"
    for r in rows:
        ranked = _ranked_bodies(r["unit"])
        if not ranked:
            continue
        work.append((r["unit"], _materialise(r["unit"], ranked[0], out_dir), None, None, ""))
    ctx = mp.get_context("fork" if "fork" in mp.get_all_start_methods() else "spawn")
    with ProcessPoolExecutor(max_workers=max(1, min(jobs, len(work))), mp_context=ctx) as ex:
        results = list(ex.map(BS.one, work))
    measured = [r for r in results if r.get("built")]
    failed = [r for r in results if not r.get("built")]
    # Record the failures too: a unit that does not compile is not measured, so without this
    # the next call picks the same units again and the sweep loops on the same wall.
    try:
        con = sqlite3.connect(DB, timeout=120)
        con.execute("PRAGMA busy_timeout=120000")
        con.execute("CREATE TABLE IF NOT EXISTS frontier_fail ("
                    "unit TEXT PRIMARY KEY, reason TEXT, ts REAL)")
        for r in failed:
            con.execute("INSERT OR REPLACE INTO frontier_fail(unit, reason, ts) VALUES (?,?,?)",
                        (r["unit"], _fail_reason(r.get("error") or ""), time.time()))
        con.commit()
        con.close()
    except sqlite3.Error:
        pass
    measured.sort(key=lambda r: (-(r.get("folded_exact") or 0), -(r.get("seq_exact") or 0)))
    return {"measured": len(measured), "failed": len(failed), "requested": len(rows),
            "exact": [r["unit"] for r in measured if r.get("installable")],
            "transcriptions": [r["unit"] for r in measured if r.get("asm_block")],
            "top": [{"unit": r["unit"], "folded": r.get("folded_exact"),
                     "seq": r.get("seq_exact"), "size_equal": r.get("size_equal"),
                     "bytes": (r.get("size") or {}).get("retail")}
                    for r in measured[:10]],
            "failures": [{"unit": r["unit"],
                          "reason": _fail_reason(r.get("error") or "")}
                         for r in failed[:5]],
            "note": ("rows land in body_measure and compile failures in frontier_fail, so the "
                     "next call continues down the frontier instead of retrying the same wall; "
                     "pass retry_failed=true to revisit them")}
