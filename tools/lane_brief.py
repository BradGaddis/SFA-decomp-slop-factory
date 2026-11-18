#!/usr/bin/env python3
"""One call that replaces a lane's opening sequence.

A lane used to spend its first calls assembling state from `close_kit`, `candidate_body`,
`unit_triage`, `family_lookup` and the DB, and several lost iterations to a number measured
under a different recipe. This returns the whole starting position in one compact answer:
the registered recipe, the best stored body written to a path, its measured tuple WITH the
recipe that produced it, what has already been tried, the twins/transplant options, and
three concrete next actions.

    python3 tools/lane_brief.py m5:fn_9_28E0
"""
from __future__ import annotations

import argparse
import json
import os
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def _split(key: str) -> tuple[str, str]:
    module, _, name = key.partition(":")
    return (module, name) if name else ("main", module)


def _conf_for(module: str, name: str) -> tuple[str, list, str]:
    """The registered compiler/flags/post for a sibling, without compiling."""
    try:
        import handlers.lanes as _L  # noqa: PLC0415
        comp, flags = _L.resolve_recipe(module, name, None, None)
        _mw, _fl, posts = _L._conf()
        return comp, flags, posts.get(f"{module}:{name}") or posts.get(name) or ""
    except Exception:  # noqa: BLE001
        return "", [], ""


def _compiler_family(module: str, name: str) -> dict | None:
    """Which compiler family built this unit's retail object (see tools/comment_version.py)."""
    try:
        import comment_version as CV  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        return None
    base = ROOT / "build" / "GF7E01" / ("obj" if module in ("", "main") else f"{module}/obj")
    obj = base / f"{name}.o"
    if not obj.is_file():
        return None
    out = CV.classify(obj)
    hint = ""
    try:
        # The .comment family says which compiler LINE built retail, but the FRAME HEAD decides
        # whether a 1.x build can match word 0: a `stwu; mflr; stw r0,0x24` prologue is the 2.x
        # head, which no gc-1.x compiler emits (lane151 #415: the unit closed on GC/2.6 first
        # try while the family block recommended 1.0-1.2.5n).
        import insn_diff as _ID  # noqa: PLC0415
        rows = _ID.instructions(obj)
        first = [r for r in rows[:3]]
        if first and first[0].startswith("stwu") and any("mflr" in r for r in first[1:2]):
            hint = ("retail's first word is `stwu` with `mflr` second - the aligned frame "
                    "head. Cross-check GC/2.6 (and another 2.x) even when the .comment says "
                    "gc-1.x. This is a HINT, not a rule: a 1.x build usually emits `mflr` "
                    "first, but an aligned `stmw`/`clrlwi`/`mr`/`subfic`/`stwux` head can also "
                    "come out of the legacy family, so judge by the whole prologue and by what "
                    "actually measures (lane167 #487)")
    except Exception:  # noqa: BLE001 - the hint is advisory
        hint = ""
    return {"family": out.get("family"), "try": out.get("candidates") or [],
            "note": out.get("note"), **({"frame_head_hint": hint} if hint else {})}


def _residual_class_for(sha1: str) -> str:
    """The ledger's residual class for a stored body, by sha1.

    The candidate index that `lane_brief` reads does not carry it, and it is the only signal
    that a high folded score can hide a wrong immediate: an `s16 *` stepped by 2 instead of 1
    scored 97 and a lane tried to "fix" that body (lane136 #350).
    """
    if not sha1:
        return ""
    import sqlite3  # noqa: PLC0415
    try:
        con = sqlite3.connect(Path(__file__).resolve().parents[1] / "scratch" / "data" /
                              "project.db", timeout=10)
        try:
            row = con.execute("SELECT residual_class FROM candidate WHERE sha1=? "
                              "AND residual_class IS NOT NULL AND residual_class<>'' "
                              "ORDER BY folded_exact DESC LIMIT 1", (sha1,)).fetchone()
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - advisory only
        return ""
    return (row[0] if row else "") or ""


WAVE_DB = ROOT / "scratch" / "data" / "wave_index.db"
# A walk of the whole wave archive is a snapshot, not a per-call computation: 469,541 files
# across 639 wave dirs. Fifteen minutes is short enough that a body a lane just wrote shows
# up, long enough that a wave of briefs pays for it once.
WAVE_TTL = float(os.environ.get("SFA_WAVE_INDEX_TTL", "900"))


def _wave_conn():
    """The wave-body index, in its own database so it never takes project.db's write lock."""
    import sqlite3  # noqa: PLC0415

    WAVE_DB.parent.mkdir(parents=True, exist_ok=True)
    con = sqlite3.connect(WAVE_DB, timeout=30)
    con.execute("PRAGMA journal_mode=WAL")
    con.execute("CREATE TABLE IF NOT EXISTS body("
                "path TEXT PRIMARY KEY, name TEXT NOT NULL, mtime REAL NOT NULL)")
    con.execute("CREATE INDEX IF NOT EXISTS body_name ON body(name)")
    # The query that matters is "bodies for THIS unit", and the unit is the file's PARENT
    # directory. `name` holds the file name (a sha), so `name LIKE '%unit%'` could never use an
    # index: 469k rows, a full scan and a sort took 24 s and the selftest caught it. Add the
    # directory column and index it; a schema change forces one rebuild.
    cols = {r[1] for r in con.execute("PRAGMA table_info(body)")}
    if "dir" not in cols:
        con.execute("ALTER TABLE body ADD COLUMN dir TEXT")
        con.execute("DELETE FROM meta")
    con.execute("CREATE INDEX IF NOT EXISTS body_dir ON body(dir)")
    con.execute("CREATE INDEX IF NOT EXISTS body_dir_mtime ON body(dir, mtime DESC)")
    con.execute("CREATE TABLE IF NOT EXISTS meta("
                "id INTEGER PRIMARY KEY CHECK(id=1), ts REAL NOT NULL, rows INTEGER NOT NULL)")
    return con


def refresh_wave_index(con, force: bool = False) -> bool:
    """Rewrite the wave-body index, at most once per WAVE_TTL.

    `_unindexed_bodies` used to run three recursive globs over `scratch/work` per call,
    twice per brief: 469,541 files and 7.7 GB, measured at 13.4 s idle and minutes under a
    build load. The walk does not depend on the unit, so it is done once here and read by
    every brief afterwards.
    """
    import time as _t  # noqa: PLC0415

    now = _t.time()
    row = con.execute("SELECT ts FROM meta WHERE id=1").fetchone()
    if not force and row and now - float(row[0]) < WAVE_TTL:
        return False
    rows = []
    for suffix in (".c", ".cp", ".cpp"):
        for p in ROOT.glob(f"scratch/work/**/*{suffix}"):
            try:
                if not p.is_file():
                    continue
                rows.append((str(p.relative_to(ROOT)), p.name, p.stat().st_mtime,
                             p.parent.name))
            except OSError:
                continue
    con.execute("DELETE FROM body")
    con.executemany("INSERT OR REPLACE INTO body(path,name,mtime,dir) VALUES(?,?,?,?)", rows)
    con.execute("INSERT OR REPLACE INTO meta(id,ts,rows) VALUES(1,?,?)", (now, len(rows)))
    con.commit()
    return True


def _scan_bodies(name: str, cap: int = 8) -> list[str]:
    """The old walk, kept as the fallback when the index cannot be used."""
    out = []
    try:
        for pat in ("*.c", "*.cp", "*.cpp"):
            for p in ROOT.glob(f"scratch/work/**/{pat}"):
                if name not in p.name or not p.is_file():
                    continue
                out.append((p.stat().st_mtime, str(p.relative_to(ROOT))))
    except OSError:
        return []
    out.sort(reverse=True)
    seen: set[str] = set()
    picked: list[str] = []
    for _ts, path in out:
        if path in seen:
            continue
        seen.add(path)
        picked.append(path)
        if len(picked) >= cap:
            break
    return picked


def _unindexed_bodies(name: str, cap: int = 8, wave=None) -> list[str]:
    """Wave-dir bodies for this unit that the candidate index does not hold.

    `lane_brief` pointed a lane at an 87.94 body while a verified 100% body for the same unit
    sat un-landed in another wave's work dir and was found only by hand (lane130 #319).

    Served from the wave index. `wave` lets a wave of briefs share one connection (and one
    refresh); without it the index is opened, and refreshed only if it is due.
    """
    con = wave
    own = False
    try:
        if con is None:
            con = _wave_conn()
            own = True
        refresh_wave_index(con)
        # Exact parent-directory match first: that is the normal layout
        # (`scratch/work/w_<lane>/<unit>/<sha>.c`), it uses body_dir_mtime, and it returns in
        # milliseconds. Only when nothing is indexed under that directory name do we fall back
        # to the old substring scan.
        rows = con.execute(
            "SELECT path FROM body WHERE dir = ? ORDER BY mtime DESC LIMIT ?",
            (name, cap * 4)).fetchall()
        if not rows:
            like = "%" + name.replace("\\", "\\\\").replace("%", "\\%").replace("_", "\\_") + "%"
            rows = con.execute(
                "SELECT path FROM body WHERE path LIKE ? ESCAPE '\\' ORDER BY mtime DESC "
                "LIMIT ?", (like, cap * 4)).fetchall()
        return [r[0] for r in rows if name in r[0]][:cap]
    except Exception:  # noqa: BLE001 - the index is an optimisation, never a reason to fail
        return _scan_bodies(name, cap)
    finally:
        if own and con is not None:
            try:
                con.close()
            except Exception:  # noqa: BLE001
                pass



def _brief_key(unit: str, out_dir: str | None, bodies: int,
               since_ts: float | None) -> list:
    """A cheap fingerprint of everything a brief is derived from.

    The project database is written constantly by the factory, so file mtime is useless as a
    cache key. The per-unit inputs are: the unit's own candidate rows (count, newest ts, best
    folded score), its findings (count, newest ts), and its status.
    """
    import sqlite3 as _sq  # noqa: PLC0415
    module, name = _split(unit)
    full = f"{module}:{name}"
    db = ROOT / "scratch" / "data" / "project.db"
    try:
        con = _sq.connect(f"file:{db}?mode=ro", uri=True)
    except Exception:  # noqa: BLE001 - a cache key must never break a brief
        return [unit, out_dir, bodies, since_ts, 0]
    try:
        # Key on the BEST row, not on every row: the factory writes worse trials constantly,
        # and a brief whose best body is unchanged is the same brief (the first version keyed
        # on max(ts) and never hit while the factory ran).
        cand = con.execute(
            "select coalesce(max(folded_exact),0) from candidate where unit=?",
            (full,)).fetchone()
        bestsha = con.execute(
            "select sha1 from candidate where unit=? order by folded_exact desc, ts desc "
            "limit 1", (full,)).fetchone()
        sib = con.execute("select count(*) from unit where module=? and status='matched'",
                          (module,)).fetchone()
        find = con.execute(
            "select count(*), coalesce(max(ts),0) from finding_unit "
            "where unit=? or unit=?", (full, name)).fetchone()
        st = con.execute("select status from unit where module=? and name=?",
                         (module, name)).fetchone()
    finally:
        con.close()
    return [unit, out_dir, bodies, since_ts, list(cand),
            bestsha[0] if bestsha else "", list(find), sib[0] if sib else 0,
            st[0] if st else ""]


#: How long a cache entry whose inputs have moved may still be served (labelled stale).
_STALE_BRIEF_OK_S = 45 * 60


def _cache_path(unit: str) -> Path:
    module, name = _split(unit)
    d = ROOT / "scratch" / "cache" / "lane_brief"
    d.mkdir(parents=True, exist_ok=True)
    return d / f"{module}__{name}.json"


def _flags_list(value):
    """One flag list, whatever shape the stored row had.

    A candidate row stores `flags` as the STRING "-O4,p -Cpp_exceptions on". The brief used to
    pass that string straight through as `start_from.flags`, and a lane copying it into
    manifest.json produced a row `manifest_lint` rejects (and a build that compiles the whole
    string as one flag) - defect #956. Emit the LIST every consumer wants, and keep the
    original spelling beside it for display.
    """
    if value is None:
        return None
    if isinstance(value, str):
        import shlex as _shlex  # noqa: PLC0415
        return _shlex.split(value)
    return [str(v) for v in value]


#: How many units in ONE batch may pay for a live re-measurement of their start_from body.
#: A cold brief compiles the body it hands over (~20-40 s); fifteen of those in one call closed
#: the MCP transport twice (lane255 #765). Past this count the remaining rows keep the factory's
#: recorded tuple and say so, so a large batch degrades instead of dying.
_REVERIFY_PER_BATCH = 6


def brief_many(units: list[str], out_dir: str | None = None, bodies: int = 2,
               lane: str | None = None, budget_s: float = 90.0,
               reverify_max: int | None = None) -> dict:
    """Brief several units in ONE call, within a wall-clock budget.

    Ten parallel `lane_brief` calls each took ~21 s and the MCP server timed out eight of them
    with `CaptureTimeout` (lane179 #540, lane180 #544); the lane then had no briefs at all.
    This returns what it finished plus the `pending` units to ask for again, so a slow wave
    degrades into two calls instead of nothing.
    """
    import time as _time  # noqa: PLC0415
    t0 = _time.time()
    out: dict[str, dict] = {}
    pending: list[str] = []
    _unit_times: list[float] = []
    # One archive walk for the whole wave, not one per unit: the walk is a snapshot and every
    # unit reads the same files.
    wave = None
    try:
        wave = _wave_conn()
        refresh_wave_index(wave)
    except Exception:  # noqa: BLE001 - the index is an optimisation
        wave = None
    # A batch re-measures at most `reverify_max` bodies; `None` keeps the per-brief default.
    _reverify_left = [_REVERIFY_PER_BATCH if reverify_max is None else int(reverify_max)]
    try:
        for u in units:
            _elapsed = _time.time() - t0
            _est = (sum(_unit_times) / len(_unit_times)) if _unit_times else 0.0
            # Refuse to START a unit that cannot finish inside the budget: checking only the
            # elapsed time let the last unit run past it (282.8 s against budget_s=240 with two
            # units left, no reason given - lane191 #589).
            if _elapsed > budget_s or (_unit_times and _elapsed + _est > budget_s):
                pending.append(u)
                continue
            _t1 = _time.time()
            try:
                # Respect the batch's re-verification budget: past it, the brief keeps the
                # factory's recorded tuple and labels it (cheap, honest) instead of paying a
                # compile per unit (lane255 #765).
                _do_verify = _reverify_left[0] > 0
                if _do_verify:
                    _reverify_left[0] -= 1
                out[u] = brief(u, out_dir, bodies, lane, wave=wave, reverify=_do_verify)
            except Exception as exc:  # noqa: BLE001 - one bad unit must not lose the wave
                out[u] = {"error": f"{type(exc).__name__}: {exc}"}
            _unit_times.append(_time.time() - _t1)
    finally:
        if wave is not None:
            try:
                wave.close()
            except Exception:  # noqa: BLE001
                pass
    # Return a SUMMARY per unit, not the whole brief: ten full briefs is a large payload and
    # carrying it on one long handler closed the MCP connection (lane190 #579). Every brief was
    # written to the cache above, so `lane_brief(unit=...)` is now a file read - the caller asks
    # for the full detail of the units it actually starts on.
    _keep = ("unit", "status", "best_measured", "start_from", "stale", "stale_reason",
             "retail_compiler_family", "error", "cached")
    briefs = {u: {k: b[k] for k in _keep if k in b} for u, b in out.items()}
    _pending_reason = ""
    if pending:
        _pending_reason = (f"{len(pending)} unit(s) not briefed: the budget ({budget_s} s) was "
                           f"reached after {len(out)} unit(s); call again (the finished briefs "
                           f"are cached)")
    return {"briefs": briefs, "pending": pending,
            **({"pending_reason": _pending_reason} if _pending_reason else {}),
            # The next call should ask for EXACTLY the units that did not fit, not repeat the
            # whole wave: a 15-unit wave takes ~130 s per cold unit (lane247 #741).
            **({"continue_with": pending} if pending else {}),
            "seconds": round(_time.time() - t0, 1),
            "briefs_cached": sum(1 for b in out.values() if b.get("cached")),
            "budget_s": budget_s,
            "summary_means": ("one compact row per unit (status, best_measured, start_from). "
                              "The FULL brief for each is cached on disk: call "
                              "lane_brief(unit=...) for it - it is a file read, not a compile")}


def brief(unit: str, out_dir: str | None = None, bodies: int = 2,
          lane: str | None = None, since_ts: float | None = None,
          wave=None, reverify: bool = True) -> dict:
    import reuse  # noqa: PLC0415

    module, name = _split(unit)
    full = f"{module}:{name}"
    # NOT `key`: the brief body rebinds `key` while walking config tables, so the write below
    # stored "main:TRKGetNextEvent" as the fingerprint and the cache never hit.
    ckey = _brief_key(unit, out_dir, bodies, since_ts)
    cpath = _cache_path(unit)
    try:
        hit = json.loads(cpath.read_text())
        brief = hit.get("brief")
        if isinstance(brief, dict):
            if hit.get("key") == ckey:
                # A cached brief written BEFORE the live re-measurement existed carries a
                # recorded tuple with no `reverified` field; serving it would reintroduce exactly
                # the stale baseline this change removes (lane237 #713). Rebuild those once.
                _sf = brief.get("start_from") or {}
                if "start_from" in brief and ("reverified" not in _sf
                                              or _sf.get("reverified") is False):
                    pass
                else:
                    return {**brief, "cached": True}
            # The inputs moved (a factory sweep or a finding landed). Recomputing costs ~20 s,
            # and eight concurrent callers all missing the key timed out with CaptureTimeout and
            # no briefs at all (lane197 #606). Serve the older brief LABELLED as such - a lane
            # measuring for an hour is not helped by losing the brief entirely - unless it is
            # old enough that the inputs have certainly moved on.
            import time as _t  # noqa: PLC0415
            _age = _t.time() - float(hit.get("ts") or 0)
            _sf2 = brief.get("start_from") or {}
            _old_format = ("start_from" in brief
                           and ("reverified" not in _sf2 or _sf2.get("reverified") is False))
            if _age < _STALE_BRIEF_OK_S and not _old_format:
                return {**brief, "cached": True, "stale_key": True,
                        "cached_age_s": round(_age, 1),
                        "cached_note": ("served from the cache although the unit's inputs "
                                        "changed since: start_from may be one sweep old")}
    except (OSError, ValueError):
        pass
    info = reuse.unit(full)
    if info.get("known") is False:
        # The reuse index is a cache. Refusing a real unit because the cache is stale sent a
        # lane to close_kit (mid15); build it once and retry.
        try:
            reuse.build()
        except Exception:  # noqa: BLE001 - the retry below reports the original reason
            pass
        import time as _time  # noqa: PLC0415
        _time.sleep(0.5)
        info = reuse.unit(full)
        if info.get("known") is False:
            raise ValueError(info.get("error") or "unknown unit")
    dead = reuse.dead_end(full, limit=20)
    try:
        import handlers.lanes as L  # noqa: PLC0415
        comp, flags = L.resolve_recipe(module, name, None, None)
        _mw, _fl, posts = L._conf()
        post = posts.get(full) or posts.get(name) or ""
        # resolve_recipe FALLS BACK to a module default when nothing is registered; a brief
        # that presents the fallback as the measured recipe sends a lane down the wrong
        # compiler/optimiser for hours (mid24: the real recipe was -O3,p, found only by
        # reading a matched sibling's build.ninja entry).
        registered = bool(_mw.get(full) or _mw.get(name) or _fl.get(full) or _fl.get(name))
        # Judge the REGISTERED flags, not the resolved ones: resolve_recipe strips `-opt off`
        # (it measures with the optimiser on), so testing its output could never see the
        # placeholder - m8:fn_11_39544 is registered `-O4,p -opt off ...` and was reported as a
        # trusted "registered recipe" (2026-11-18).
        _reg = _fl.get(full) or _fl.get(name)
        _reg_list = (_reg if isinstance(_reg, list) else str(_reg or "").split()) if _reg else []
        fl_txt = " ".join(str(x) for x in (_reg_list or flags or []))
        # A registered entry can still be a PLACEHOLDER: "-opt off", or no -O level at all,
        # or nothing but -Cpp_exceptions. Two lanes lost hours measuring 3% and 17% bodies
        # against such stubs (mid27, auto_fn_8005AE7C_text) before realising it.
        placeholder = (not flags) or ("-opt off" in fl_txt) or (
            not any(t in fl_txt for t in ("-O1", "-O2", "-O3", "-O4")) and
            fl_txt.strip() in ("", "-Cpp_exceptions on"))
        if placeholder:
            source = ("registered but a PLACEHOLDER ("
                      + (fl_txt or "no flags") + "): a real -O level is missing - take the "
                      "nearest matched sibling's recipe or sweep -O3,p / -O4,p / -O4,s")
        elif registered:
            source = "registered recipe"
        else:
            # For a REL unit the module default IS the real recipe, and it is often the same
            # one a matched sibling registered. Saying "nothing registered, try a sibling"
            # then reads as "untrusted", and a lane re-derives a recipe it already had
            # (lane100 #190). Name the sibling that agrees, if one does.
            sibling = None
            try:
                import sqlite3 as _sq  # noqa: PLC0415
                import match as _M  # noqa: PLC0415
                _db = ROOT / "scratch" / "data" / "project.db"
                con = _sq.connect(f"file:{_db}?mode=ro", uri=True)
                rows = con.execute("SELECT name FROM unit WHERE module=? AND status='matched'",
                                   (module,)).fetchall()
                con.close()
                matched_here = {r[0] for r in rows}
                for key in _mw:
                    mod, _, stem = key.partition(":")
                    if not stem or mod != module or stem not in matched_here:
                        continue
                    if _mw.get(key) == comp and (_fl.get(key) or []) == (flags or []):
                        sibling = stem
                        break
            except Exception:  # noqa: BLE001 - a hint must never stop a brief
                sibling = None
            if sibling:
                source = (f"module DEFAULT (= matched sibling {module}:{sibling}'s registered "
                          f"recipe; agree before trusting a different one)")
            else:
                source = ("module DEFAULT (nothing registered for this unit - try a matched "
                          "sibling's recipe before trusting it)")
        recipe = {"compiler": comp, "flags": flags, "post": post,
                  "source": source, "placeholder": bool(placeholder)}
    except Exception as exc:  # noqa: BLE001
        recipe = {"error": f"{type(exc).__name__}: {exc}"}
    materialised = []
    try:
        import cand_store  # noqa: PLC0415
        import match as M  # noqa: PLC0415
        own = reuse._func_names(M.unit_paths(module, name)["retail"])
        target = Path(out_dir) if out_dir else (ROOT / "scratch" / "work" / "w_brief" / name)
        if not target.is_absolute():
            target = ROOT / target
        target.mkdir(parents=True, exist_ok=True)
        rows = cand_store.get(full, min_pct=0.0)
        # The candidate factory sweeps these same units every pass, so a lane that pulled its
        # starting body at t=0 can spend an hour re-deriving a body lifted 20 minutes in. Pair
        # every body with its candidate row (wave, folded_exact, size_equal, ts) so the list is
        # ranked by the progress tuple the factory ranks by, and `since_ts` can answer "what
        # has the factory lifted SINCE my last pull".
        # A sha1 can be measured under SEVERAL recipes, and the tuple is only valid for the
        # recipe that produced it. Taking the newest row per sha1 (as this did) paired a body
        # with a size_equal recorded under a DIFFERENT compiler/flags: fn_11_3FB1C was
        # advertised size-equal (96 words) on a recipe that re-measures 97 (lane112 #269).
        # Keep every row and prefer the one whose recipe matches the body we are showing.
        metas_by_sha: dict[str, list[dict]] = {}
        try:
            import sqlite3 as _sq  # noqa: PLC0415
            con = _sq.connect(f"file:{ROOT / 'scratch' / 'data' / 'project.db'}?mode=ro",
                              uri=True)
            con.row_factory = _sq.Row
            try:
                for r in con.execute(
                        "SELECT sha1, wave, folded_exact, seq_exact, size_equal, ts, "
                        "compiler, flags, post FROM candidate WHERE unit=? ORDER BY ts",
                        (full,)):
                    if r["sha1"]:
                        metas_by_sha.setdefault(r["sha1"], []).append(dict(r))
            finally:
                con.close()
        except Exception:  # noqa: BLE001 - ranking is a convenience, never a blocker
            metas_by_sha = {}

        def _flags(v) -> list[str]:
            # `candidate.flags` is JSON ("[\"-O4,p\"]"); `w_cand_src.flags` is a list. Split the
            # string on whitespace and two identical recipes never compare equal.
            if isinstance(v, str):
                try:
                    import json as _j  # noqa: PLC0415
                    parsed = _j.loads(v)
                    if isinstance(parsed, list):
                        return [str(x) for x in parsed]
                except Exception:  # noqa: BLE001 - fall back to a plain split
                    pass
                return v.split()
            return [str(x) for x in (v or [])]

        def _meta_for(row: dict) -> tuple[dict, str | None]:
            cands = metas_by_sha.get(row.get("sha1")) or []
            if not cands:
                return {}, "no candidate row recorded for this body"
            want = (row.get("compiler"), _flags(row.get("flags")))
            same = [m for m in cands
                    if (m.get("compiler") or None) == (want[0] or None)
                    and _flags(m.get("flags")) == want[1]]
            if same:
                return same[-1], None
            m = cands[-1]
            rec = f"{m.get('compiler') or '?'} {' '.join(_flags(m.get('flags')))}".strip()
            if not m.get("compiler") and not _flags(m.get("flags")):
                # older rows recorded the tuple without a recipe: the value is probably right,
                # but say so rather than pretending the recipe was checked.
                return m, ("the stored tuple has no recorded recipe, so size_equal could not "
                           "be re-attributed - confirm it by measuring this body")
            return m, (f"the stored tuple was measured under a DIFFERENT recipe ({rec}); "
                       f"re-measure with the recipe above before trusting size_equal")
        factory_new: list[dict] = []
        for row in rows:
            meta, mismatch = _meta_for(row)
            row["wave"] = meta.get("wave")
            row["folded_exact"] = meta.get("folded_exact")
            row["size_equal"] = None if mismatch else meta.get("size_equal")
            row["size_equal_recorded"] = meta.get("size_equal")
            row["size_equal_note"] = mismatch
            # Name the recipe the tuple actually belongs to, so a mismatch is a next step
            # ("re-measure with this") rather than a dead end.
            row["tuple_compiler"] = meta.get("compiler")
            row["tuple_flags"] = _flags(meta.get("flags")) or None
            row["ts"] = meta.get("ts")
            if since_ts is not None and (row.get("ts") or 0) >= since_ts:
                entry = {"sha1": row.get("sha1"), "wave": row.get("wave"),
                         "folded_exact": row.get("folded_exact"),
                         "seq_exact": row.get("seq_exact"), "ts": row.get("ts")}
                prior = next((e for e in factory_new if e["sha1"] == entry["sha1"]), None)
                if prior is None:
                    factory_new.append(entry)
                else:  # the same body re-measured in a later wave: keep the newest row
                    prior.update({k: v for k, v in entry.items() if v is not None})
        # `w_cand_src.pct` is POSITIONAL. A body at 64 % positional can be at 92 % folded,
        # and the brief then pointed a lane at the worse body (finish8). Order by the
        # sequence-aligned measure when body_measure has it for the same sha1.
        # Per (sha1, recipe) measurements, not one MAX per sha1: the maximum can belong to a
        # DIFFERENT compiler/flags, and the brief then advertises 555 words for a body that
        # measures 535 under the recipe it hands out (lane164 #458). Prefer the row whose
        # recipe is the one this brief is recommending; say when there is none.
        bm_by_sha: dict[str, list[dict]] = {}
        try:
            import sqlite3  # noqa: PLC0415

            from reuse import connect as _rc  # noqa: PLC0415
            con = _rc()
            con.row_factory = sqlite3.Row
            try:
                for r in con.execute(
                        "SELECT sha1, compiler, flags, post, seq_exact, folded_exact, "
                        "size_equal FROM body_measure WHERE unit=?", (full,)):
                    if r["sha1"]:
                        bm_by_sha.setdefault(r["sha1"], []).append(dict(r))
            finally:
                con.close()
        except Exception:  # noqa: BLE001
            bm_by_sha = {}
        _want_comp = (recipe or {}).get("compiler")
        _want_flags = [str(x) for x in ((recipe or {}).get("flags") or [])]

        def _bm_pick(sha: str) -> tuple[dict, str]:
            rows_ = bm_by_sha.get(sha) or []
            if not rows_:
                return {}, ""
            def same(r):
                return ((r.get("compiler") or None) == (_want_comp or None)
                        and [str(x) for x in _flags(r.get("flags"))] == _want_flags)
            mine = [r for r in rows_ if same(r)]
            if mine:
                return max(mine, key=lambda r: (r.get("folded_exact") or 0,
                                                r.get("seq_exact") or 0)), ""
            best = max(rows_, key=lambda r: (r.get("folded_exact") or 0,
                                             r.get("seq_exact") or 0))
            rec = (f"{best.get('compiler') or '?'} "
                   f"{' '.join(_flags(best.get('flags')))}").strip()
            return best, (f"measured under a DIFFERENT recipe ({rec}) - re-measure with the "
                          f"recipe above before treating this number as a target")
        seq_by_sha = {}
        for sha, rows_ in bm_by_sha.items():
            bm, _why = _bm_pick(sha)
            if bm.get("seq_exact") is not None:
                seq_by_sha[sha] = bm["seq_exact"]
        for row in rows:
            row["seq_exact"] = seq_by_sha.get(row.get("sha1"))
            # `body_measure` carries the folded/size tuple too, and a body measured by a LANE
            # (not the factory) has no `candidate` row at all - so a 95.98-folded body with
            # folded_exact None ranked BELOW a 70.37 body under the tuple sort and the brief
            # handed the lane the worse one while the better body sat in the same list
            # (lane161 #451). Fill from body_measure when the candidate row is missing.
            if row.get("folded_exact") is None:
                bm, why_bm = _bm_pick(row.get("sha1") or "")
                if bm.get("folded_exact") is not None:
                    row["folded_exact"] = bm["folded_exact"]
                    row["folded_source"] = "body_measure"
                    if why_bm:
                        row["folded_note"] = why_bm
                if row.get("size_equal") is None and bm.get("size_equal") is not None:
                    row["size_equal"] = bool(bm["size_equal"])
                    row["size_equal_note"] = row.get("size_equal_note") or (
                        "size_equal comes from body_measure for this body, not from a factory "
                        "row" + (f"; {why_bm}" if why_bm else ""))
        # Rank by the tuple the factory ranks by: a size-equal, folded-exact body beats a
        # body with a prettier positional pct (lane103 had to discover this by hand).
        # Order by the RECORDED tuple (the only signal there is) but never present a value we
        # could not re-attribute as trustworthy: `size_equal` carries the verdict and the note.
        # A body with NO aligned measurement (folded None) must not outrank one that was
        # measured: the old key put `size_equal` first, so a body whose only recorded fact was
        # size-equal landed above an on-disk 88.29 body and the brief hid the better one
        # (lane171 #499). Measured first, then size_equal, then the tuple itself.
        rows.sort(key=lambda r: (r.get("folded_exact") is not None,
                                 r.get("size_equal") is True,
                                 r.get("folded_exact") if r.get("folded_exact") is not None
                                 else -1,
                                 r.get("seq_exact") if r.get("seq_exact") is not None else -1,
                                 r.get("pct") or -1), reverse=True)
        if not any(r.get("seq_exact") is not None for r in rows):
            bodies_note_rank = ("no stored body has an aligned measurement, so this list is "
                                "ranked by POSITIONAL pct (do not use it as a target)")
        else:
            bodies_note_rank = ("ranked by (has an aligned measurement, size_equal, "
                                "folded_exact, seq_exact, positional pct): a body that was "
                                "never measured cannot outrank one that was")
        # An inline-asm body measures 100/100 and can never install: `unit_sections` refuses
        # an asm block that is not allow-listed and land_manifest drops it. Ranking one as
        # `best_measured` sent lanes to "improve" a transcription (lane165 #490). Such bodies
        # are excluded from the list and reported separately by name.
        asm_rejected = []
        for row in rows:
            if not reuse._defines_function(row.get("src") or "", own):
                continue
            if _is_asm_transcription(row.get("src") or "", module, name):
                asm_rejected.append({"sha1": (row.get("sha1") or "")[:10],
                                     "seq_exact": row.get("seq_exact"),
                                     "folded_exact": row.get("folded_exact"),
                                     "why": ("inline asm that is not on the allow-list: "
                                             "measures 100% and cannot install")})
                continue
            suffix = row.get("suffix") or ".c"
            path = target / f"{row['sha1'][:10]}{suffix}"
            if not path.is_file() or path.read_text(errors="replace") != row["src"]:
                path.write_text(row["src"])
            # The stored score is the product of a FIXER CHAIN, and the chain is not the
            # source: handing a lane the source with `post` empty gave it a 57.55% compile
            # where the factory had already reached 98.56% (prove20: fn_800267A4). Carry the
            # chain of the measurement we are advertising, and only when that row is the one
            # that produced the advertised score - a chain from a worse run is not a baseline.
            _pm, _pwhy = _bm_pick(row.get("sha1") or "")
            _pm_post = (_pm.get("post") or "")
            _pm_ok = bool(_pm_post) and (
                row.get("folded_exact") is None
                or _pm.get("folded_exact") is None
                or abs(float(_pm.get("folded_exact")) - float(row.get("folded_exact"))) < 0.005)
            materialised.append({"src": str(path.relative_to(ROOT)),
                                 "sha1": row["sha1"], "pct": row.get("pct"),
                                 "seq_exact": row.get("seq_exact"),
                                 "folded_exact": row.get("folded_exact"),
                                 "size_equal": (None if row.get("size_equal") is None
                                                else bool(row.get("size_equal"))),
                                 "size_equal_recorded": row.get("size_equal_recorded"),
                                 "size_equal_note": row.get("size_equal_note"),
                                 "tuple_compiler": row.get("tuple_compiler"),
                                 "tuple_flags": row.get("tuple_flags"),
                                 "factory_wave": row.get("wave"),
                                 "factory_ts": row.get("ts"),
                                 "pct_kind": "positional (not seq_exact)",
                                 "pct_means": "stored positional score of THIS body, not a "
                                              "sequence-aligned measure",
                                 "compiler": row.get("compiler"),
                                 "flags": _flags_list(row.get("flags")),
                                 "flags_text": row.get("flags"),
                                 # Empty when the score was not produced by a chain, or when
                                 # the only chain on record belongs to a different score.
                                 "post": _pm_post if _pm_ok else "",
                                 "post_source": ("body_measure" if _pm_ok else ""),
                                 "post_dropped": ("" if _pm_ok else
                                                  ("a stored chain exists but belongs to a "
                                                   "different score; re-measure before use"
                                                   if _pm_post else "")),
                                 "tuple_folded_exact": _pm.get("folded_exact") if _pm_ok else None,
                                 # The stored score cannot see a WRONG IMMEDIATE: a body whose
                                 # `s16 *` step is `+= 2` instead of `+= 1` scores 97 folded and
                                 # led a lane to "fix" a body that was already wrong (lane136
                                 # #350). The residual class records it, so pass it through.
                                 "residual_class": row.get("residual_class")})
            if len(materialised) >= bodies:
                break
    except Exception as exc:  # noqa: BLE001
        materialised.append({"error": f"{type(exc).__name__}: {exc}"})

    steps = []
    nxt = info.get("next") or ""
    # The recorded tuple is the FACTORY's, measured on the factory's toolchain and fixer set.
    # Lanes re-measured several of these under exactly the recorded tuple and got 1-9 folded
    # points LESS (lane237 #713), then treated the drop as their own regression. Re-measure the
    # body we are handing over, ONCE (briefs are cached), so start_from is a baseline and not a
    # claim: `recorded_folded_exact` keeps the factory's number beside the live one.
    _reverified = None
    if (reverify and materialised and "src" in materialised[0]
            and materialised[0].get("folded_exact") is not None):
        try:
            import body_report as _BR  # noqa: PLC0415
            from handlers.lanes import prepare_candidate as _pc  # noqa: PLC0415
            _m0 = materialised[0]
            # `flags` arrives from the candidate row as a STRING ("-O4,p -Cpp_exceptions on"),
            # and `list()` on it is a list of characters - which mwcc rejects, so the
            # re-measurement silently failed and the brief kept the factory's number.
            import shlex as _shlex  # noqa: PLC0415
            _fl = _m0.get("flags")
            if isinstance(_fl, str):
                _fl = _shlex.split(_fl)
            _tc = _m0.get("tuple_compiler") or _m0.get("compiler")
            _tf = _m0.get("tuple_flags") or _m0.get("flags")
            if isinstance(_tf, str):
                _tf = _shlex.split(_tf)
            # A candidate row can carry a PARTIAL flag list (the optimisation level lives in
            # the factory tuple). Prefer whichever record actually names an -O level, and say
            # so rather than compiling a different build under the tuple's score.
            for _cand_flags in (_m0.get("flags"), (best or {}).get("flags")):
                if _tf and any(str(f).startswith("-O") for f in _tf):
                    break
                _a = _cand_flags
                _a = _shlex.split(_a) if isinstance(_a, str) else list(_a or ())
                if any(str(f).startswith("-O") for f in _a):
                    _tf = _a
            _reverified_flags = list(_tf or ())
            _out = _pc(f"{module}:{name}", _m0["src"], _tc,
                       list(_tf) if _tf else None, _m0.get("post") or "")
            if _out.get("built"):
                _mm = _BR.metrics(Path(_out["obj"]), Path(_out["retail"]))
                _reverified = {"folded_exact": _mm.get("folded_exact"),
                               "seq_exact": _mm.get("seq_exact"),
                               "size_equal": bool(_mm.get("size_equal")),
                               "compiler": _tc, "flags": _reverified_flags}
        except Exception:  # noqa: BLE001 - never block a brief on a re-measurement
            _reverified = None
    if materialised and "src" in materialised[0]:
        _b0 = materialised[0]
        steps.append(f"measure {_b0['src']} with the registered recipe (body_sweep / "
                     f"measure_batch); body_sweep is a JOB now, so it returns an id - poll "
                     f"job_status, or pass wait=true to block for the rows. It has the "
                     f"highest stored seq_exact among the stored "
                     f"bodies (seq {_b0.get('seq_exact')}, positional "
                     f"{_b0.get('pct')}) - check its size delta, and prefer a NEWER "
                     f"handoff under scratch/work/w_*/ if one exists (the index only holds "
                     f"bodies a previous call stored)")
    if info.get("transplant", {}).get("available"):
        steps.append("reuse_transplant: a matched unit has byte-identical .text")
    elif info.get("transplant", {}).get("open_twins"):
        steps.append("open twins share the .text: one reconstruction installs for all "
                     f"({', '.join(info['transplant']['open_twins'][:4])})")
    if nxt.startswith("diff_report") or nxt.startswith("fixer chain"):
        steps.append("diff_report diagnose:4 for the residual classes, then post_chain "
                     "(chains now skip a no-op fixer)")
    elif nxt.startswith("cold"):
        steps.append("cold lift: use lift_context for arities and unit_frame for the slots")
    if info.get("stale"):
        steps.insert(0, "the indexed best_measured is STALE: re-measure the body below under "
                        "the registered recipe before trusting the headline tuple")
    stored_post = ((info.get("best_measured_recipe") or {}).get("post") or "")
    if stored_post and stored_post != (recipe.get("post") or ""):
        steps.insert(0, "the unit has a STORED measurement chain (best_measured.post); "
                        "measure with it before re-deriving anything")
    if dead.get("compilers_untried"):
        steps.append("untried compilers: " + ", ".join(dead["compilers_untried"][:4]))
    if not steps:
        steps.append("read the findings below; the unit may be exhausted")
    best = info.get("best_measured_recipe") or {}
    # The indexed best is keyed by the index's own ordering and can be BELOW a stored
    # body_measure row (mid31: brief 69.72 while body_measure held 70.65). Take the max from
    # the measurement table itself.
    try:
        import sqlite3 as _sqb  # noqa: PLC0415
        from reuse import connect as _rcb  # noqa: PLC0415
        _cb = _rcb()
        try:
            row = _cb.execute(
                "SELECT sha1, seq_exact, folded_exact, compiler, flags, post, pct "
                "FROM body_measure WHERE unit=? AND seq_exact IS NOT NULL "
                "ORDER BY seq_exact DESC LIMIT 1", (full,)).fetchone()
        finally:
            _cb.close()
        if row and (row["seq_exact"] or 0) > ((best or {}).get("seq_exact") or -1):
            best = {"sha1": row["sha1"], "seq_exact": row["seq_exact"],
                    "folded_exact": row["folded_exact"], "compiler": row["compiler"],
                    "flags": row["flags"], "post": row["post"], "pct": row["pct"],
                    "size_unit": "words"}
        # seq_exact is a ratio over the aligned stream, so a body MISSING a whole block can
        # outrank a nearly-complete one (86.99 on a 2065/2106-word body vs 80.91 on 2101).
        # For "where do I start", the most-complete body wins: size_equal first, then folded.
        measured_under = None
        try:
            _cb2 = _rcb()
            try:
                _sel = ("SELECT sha1, seq_exact, folded_exact, compiler, flags, post, pct, "
                        "size_equal, size_cand, size_retail FROM body_measure WHERE unit=? ")
                _ord = (" ORDER BY size_equal DESC, folded_exact DESC, seq_exact DESC LIMIT 1")
                # The most-complete body is only "where to start" if it was measured under the
                # recipe this brief hands out: the all-recipe max advertised 555 words for a
                # body that is 535 under the recommended recipe and sent a lane to
                # re-transcribe a body that was nearly complete (lane164 #458).
                _wc = (recipe or {}).get("compiler")
                _wf = [str(x) for x in ((recipe or {}).get("flags") or [])]
                roww = None
                if _wc or _wf:
                    for cand_row in _cb2.execute(_sel + _ord.replace(
                            " LIMIT 1", ""), (full,)).fetchall():
                        if ((cand_row["compiler"] or None) != (_wc or None)):
                            continue
                        try:
                            import json as _jj  # noqa: PLC0415
                            _fl = _jj.loads(cand_row["flags"] or "[]")
                            _fl = [str(x) for x in _fl]
                        except Exception:  # noqa: BLE001
                            _fl = str(cand_row["flags"] or "").split()
                        if _fl == _wf:
                            roww = cand_row
                            break
                if roww is None:
                    roww = _cb2.execute(_sel + _ord, (full,)).fetchone()
                    if roww is not None:
                        measured_under = (
                            f"{roww['compiler'] or '?'} {roww['flags'] or ''}".strip())
            finally:
                _cb2.close()
            if roww:
                best = dict(best or {})
                best.update({"sha1": roww["sha1"], "seq_exact": roww["seq_exact"],
                             **({"measured_under": measured_under} if measured_under
                                else {}),
                             "folded_exact": roww["folded_exact"],
                             "compiler": roww["compiler"], "flags": roww["flags"],
                             "post": roww["post"], "pct": roww["pct"],
                             "size_equal": bool(roww["size_equal"]),
                             "size_cand": roww["size_cand"],
                             "size_retail": roww["size_retail"],
                             "ranked_by": "size_equal, then folded_exact, then seq_exact "
                                          "(most-complete body, not the highest ratio)",
                             "size_unit": "words"})
        except Exception:  # noqa: BLE001
            pass
    except Exception:  # noqa: BLE001
        pass
    if best and not info.get("stale"):
        # A body_measure row can carry empty compiler/flags while the body compiles at the
        # recipe in `recipe` below; leaving them empty read as "no recipe" for a unit with a
        # 3,086-word body at 84 seq (big6).
        best = dict(best)
        best.setdefault("compiler", recipe.get("compiler"))
        best.setdefault("flags", recipe.get("flags"))
        if not best.get("compiler"):
            best["compiler"] = recipe.get("compiler")
        if not best.get("flags"):
            best["flags"] = recipe.get("flags")
        if isinstance(best.get("flags"), str):
            # The stored recipe is one command-line string; every other field here is a list.
            import shlex as _shlex  # noqa: PLC0415
            best["flags"] = _shlex.split(best["flags"])
        best["compiler_source"] = "body_measure" if (info.get("best_measured_recipe") or {}).get(
            "compiler") else "registered recipe default"
    try:
        import sqlite3 as _sq3  # noqa: PLC0415
        from reuse import connect as _rc4  # noqa: PLC0415
        _c = _rc4()
        try:
            size = info.get("text_size") or 0
            sib = _c.execute(
                "SELECT name, text_size FROM unit WHERE module=? AND status='matched' "
                "AND ABS(text_size - ?) <= 256 ORDER BY ABS(text_size - ?) LIMIT 1",
                (module, size, size,)).fetchone()
        finally:
            _c.close()
        if sib:
            rel = f"src/GF7E01/{'' if module == 'main' else module + '/'}{sib[0]}.c"
            steps.append(f"nearest matched sibling of similar size is {rel} "
                         f"({sib[1]} B): read its struct/loop shapes before writing a body")
            _m2, _f2, _p2 = _conf_for(module, sib[0])
            if _m2 and (recipe.get("placeholder") or
                        not recipe.get("source", "").startswith("registered")):
                steps.append(f"the recipe above is a DEFAULT: {sib[0]} was matched with "
                             f"{_m2} {' '.join(_f2 or [])} - try that compiler/flags first")
    except Exception:  # noqa: BLE001
        pass
    # One walk per brief, not two: the same call was evaluated twice in this dict and the
    # second evaluation repeated the whole archive scan.
    _ondisk = _unindexed_bodies(name, wave=wave)
    # DEFECT #1034: `start_from` is materialised[0], and materialised is ordered for "most
    # promising to edit", which can be a size-equal body 57 folded points BELOW the unit's best
    # measured body (800FEFBC: 23.29 vs 80.47). A lane that starts from it and "regresses" has
    # simply followed the brief. Name the better body and the sha1 it lives at.
    _floor = None
    try:
        _best_folded = (best or {}).get("folded_exact")
        _start_folded = materialised[0].get("folded_exact") if materialised else None
        if (_best_folded is not None and _start_folded is not None
                and float(_best_folded) - float(_start_folded) > 10.0):
            _floor_path = None
            try:
                import sqlite3 as _sqf  # noqa: PLC0415
                from reuse import connect as _rcf  # noqa: PLC0415
                _cf = _rcf()
                try:
                    _rf = _cf.execute(
                        "SELECT path FROM candidate WHERE unit=? AND sha1=? LIMIT 1",
                        (full, (best or {}).get("sha1"))).fetchone()
                finally:
                    _cf.close()
                _floor_path = _rf["path"] if _rf else None
            except Exception:  # noqa: BLE001 - a floor is advice, never a gate
                _floor_path = None
            _floor = {"folded_exact": _best_folded,
                      "seq_exact": (best or {}).get("seq_exact"),
                      "sha1": (best or {}).get("sha1"),
                      "src": _floor_path,
                      "delta_vs_start_from": round(float(_best_folded) - float(_start_folded), 2),
                      "note": ("the unit's best measured body is above start_from. Do not "
                               "regress below this. If src is null, re-measure the body with "
                               "this sha1 (body_measure has its recipe) and work from that "
                               "file instead of start_from")}
    except Exception:  # noqa: BLE001
        _floor = None
    result = {
        "unit": full,
        "status": info.get("status"),
        "wall_source": ("reuse_index (a recorded wall is a statement about an earlier "
                        "toolchain; a body that compiles now makes it stale)"),
        "text_size": info.get("text_size"),
        "text_size_unit": "bytes",
        "wall": info.get("wall"),
        # The recorded wall is about an EARLIER toolchain. Reporting "no-compiling-body" while
        # naming a body that measures 96.75 is a contradiction a lane had to resolve itself
        # (lane136 #352), so say when the wall is contradicted by the body below.
        **({"wall_stale": True,
            "wall_stale_because": (
                f"the recorded wall says {info.get('wall')!r} but start_from measures "
                f"seq {materialised[0].get('seq_exact')} / folded "
                f"{materialised[0].get('folded_exact')}: the body compiles, so the wall is a "
                f"statement about an earlier toolchain - measure before believing it")}
           if (info.get("wall") in ("no-compiling-body", "no-compiling-body: prologue_move")
               and materialised and materialised[0].get("seq_exact") is not None
               and (materialised[0].get("folded_exact") or 0) > 50) else {}),
        "recipe": recipe,
        **({"recipe_warning": _recipe_flag_warning(recipe.get("flags") or [])}
           if _recipe_flag_warning(recipe.get("flags") or []) else {}),
        # The .comment header identifies the compiler FAMILY that built retail (tools/
        # comment_version.py). Every main retail object is the gc-1.x family, yet most stored
        # recipes use 2.6/1.3 substitutes - so a unit stuck behind an inlining/LICM wall should
        # be tried on GC/1.2.5n before an `-opt noloop` workaround is invented (defect #354).
        "retail_compiler_family": _compiler_family(full.partition(":")[0],
                                                  full.partition(":")[2]),
        "stored_post": stored_post,
        "stored_post_means": ("the chain the best stored measurement used; differs from "
                              "recipe.post when the unit has no registered recipe"),
        "best_measured": (None if info.get("stale") else (best or None)),
        "stale_best_measured": (info.get("best_measured_recipe")
                                if info.get("stale") else None),
        "next_action": nxt,
        "next_steps": steps[:5],
        "bodies": materialised,
        **({"asm_transcription_bodies": asm_rejected,
            "asm_transcription_note": ("these measured 100/100 but contain an inline-asm "
                                       "block with NO provenance (the retail object is "
                                       "compiler output and the block only has compiled "
                                       "instructions); unit_sections refuses them and "
                                       "land_manifest drops them - do NOT use one as a target")}
           if asm_rejected else {}),
        # One unambiguous instruction, not a ranked list to interpret: the factory exists to
        # lift code so a lane does not re-derive it, so name the file to OPEN FIRST and what
        # it already measures.
        **({"start_from_floor": _floor} if _floor else {}),
        **({"start_from": {
            "src": materialised[0].get("src"),
            "factory_wave": materialised[0].get("factory_wave"),
            # The LIVE measurement when we could take one, with the factory's record beside it:
            # a lane that "regressed" a body it only re-measured loses a wave to a stale number
            # (lane237 #713).
            "folded_exact": ((_reverified or {}).get("folded_exact")
                             if _reverified else materialised[0].get("folded_exact")),
            "recorded_folded_exact": materialised[0].get("folded_exact"),
            "seq_exact": ((_reverified or {}).get("seq_exact")
                          if _reverified else materialised[0].get("seq_exact")),
            "recorded_seq_exact": materialised[0].get("seq_exact"),
            **({"reverified": True,
                "reverified_note": ("measured HERE under the tuple below before the brief was "
                                    "handed to you; `recorded_*` is the factory's older number "
                                    "and can differ by several folded points")}
               if _reverified else
               {"reverified": False,
                "reverified_note": ("the factory's recorded tuple could NOT be re-measured "
                                    "here: re-measure this body before treating a lower score "
                                    "as your regression")}),
            # `start_from.size_equal` came from the candidate row and was null whenever that
            # row never recorded it, while `best_measured.size_equal` beside it was a boolean -
            # a lane could not tell "same size" from "unknown" (lane230 #695).
            "size_equal": ((_reverified or {}).get("size_equal")
                           if _reverified and (_reverified or {}).get("size_equal") is not None
                           else (materialised[0].get("size_equal")
                                 if materialised[0].get("size_equal") is not None else
                                 (best or {}).get("size_equal"))),
            "size_equal_means": ("true/false from the recorded tuple (candidate words == "
                                 "retail words); null only when neither record has it"),
            # The tuple the body was measured under. Without it a lane "measures with the
            # registered recipe" and silently regresses the unit (lane178's fn_801D919C:
            # 91.26 -> 74.51 when the registered flags were used instead of the body's own).
            # The recipe that PRODUCED the recorded score is `tuple_*`; `compiler`/`flags` are
            # the candidate row's own recipe and can be a DIFFERENT build. Reporting the row's
            # recipe beside the tuple's score made a lane measure with the wrong one and see a
            # 9-point drop (lane237 #713).
            "compiler": ((_reverified or {}).get("compiler")
                         or materialised[0].get("tuple_compiler")
                         or materialised[0].get("compiler")),
            "flags": _flags_list(
                ((_reverified or {}).get("flags")
                 or materialised[0].get("tuple_flags")
                 or materialised[0].get("flags"))),
            "flags_text": ((_reverified or {}).get("flags")
                           or materialised[0].get("tuple_flags")
                           or materialised[0].get("flags")),
            "post": materialised[0].get("post"),
            "post_means": ("the fixer chain the recorded score was measured WITH; compile "
                           "this body with this chain (prepare_candidate/post_chain) before "
                           "editing, or you start from the un-chained source and a lower "
                           "score"),
            **({"post_source": materialised[0]["post_source"]}
               if materialised[0].get("post_source") else {}),
            **({"post_dropped": materialised[0]["post_dropped"]}
               if materialised[0].get("post_dropped") else {}),
            "flags_has_opt_level": any(
                str(f).startswith("-O") for f in
                ((materialised[0].get("tuple_flags") or materialised[0].get("flags") or [])
                 if not isinstance(materialised[0].get("tuple_flags")
                                    or materialised[0].get("flags"), str)
                 else str(materialised[0].get("tuple_flags")
                          or materialised[0].get("flags")).split())),
            "row_recipe": {"compiler": materialised[0].get("compiler"),
                           "flags": materialised[0].get("flags"),
                           "means": "the candidate row's own recipe; NOT the one that produced "
                                    "the recorded score unless it equals the tuple above"},
            "recipe_note": ("these are the compiler/flags/post that produced the scores above; "
                            "the registered `recipe` can differ - measure with the body's own "
                            "tuple before concluding it regressed"),
            **({"flags_warning": _recipe_flag_warning(materialised[0].get("flags") or [], f"{module}:{name}")}
               if _recipe_flag_warning(materialised[0].get("flags") or [], f"{module}:{name}") else {}),
            "rule": ("edit THIS body. Author new source only if the factory's best is "
                     "genuinely insufficient, and then say why in your finding "
                     "(rederived_reason)"),
            "residual_class": (materialised[0].get("residual_class")
                               or _residual_class_for(materialised[0].get("sha1") or "")),
            **({"semantic_warning": (
                "this body's residual class includes 'semantic': a folded score cannot see a "
                "wrong immediate or opcode (an `s16 *` stepped by 2 instead of 1 scores ~97). "
                "Check the differing words against retail before editing, and prefer a body "
                "whose residual is register/schedule only")}
               if "semantic" in ((materialised[0].get("residual_class")
                                  or _residual_class_for(materialised[0].get("sha1") or ""))
                                 or "") else {}),
        }} if materialised and materialised[0].get("src") else {}),
        **({"on_disk_bodies": _ondisk,
            "on_disk_bodies_note": ("bodies for this unit found in old wave work dirs that "
                                    "the candidate index does not hold; a previous lane may "
                                    "already have verified one - measure before re-deriving")}
           if _ondisk else {}),
        **({"factory_lifted_since": factory_new,
            "factory_lifted_since_note": (
                f"{len(factory_new)} body/bodies were lifted by the factory at or after "
                f"ts={since_ts}; take the best of these before writing new source")}
           if since_ts is not None else {}),
        "factory_pull_note": ("the candidate factory sweeps this unit too: before each new "
                              "body edit, re-pull with lane_brief(unit, since_ts=<last pull>) "
                              "and start from the best newly lifted body"),
        "bodies_rank": bodies_note_rank,
        "bodies_note": ("each body's `pct` is its stored score under the recipe in that row; "
                        "`best_measured` is the best body_measure row and can be a different "
                        "recipe - measure the body you use with the registered recipe"),
        "best_measured_matches_body": bool(
            materialised and materialised[0].get("sha1")
            and (info.get("best_measured_recipe") or {}).get("sha1")
            == materialised[0]["sha1"]),
        "evidence": info.get("evidence"),
        "dead_end": {k: dead.get(k) for k in
                     ("measurements", "compilers_tried", "compilers_untried",
                      "flag_sets_tried", "post_chains_tried", "fixers_tried")},
        # A recorded finding is a previous lane's CLAIM, not a measurement of this body, and
        # one was inverted: main:fn_80198260's finding said retail saves 7 GPRs while the split
        # object is `stwu r1,-0x50` + `stmw r23,44(r1)` = 9 (lane160 #448). A lane that followed
        # it added a register and moved further away, so every claim is labelled and the
        # instruction to re-derive it travels with it.
        "findings": [_label_claim(f) for f in _latest_claims(info.get("findings") or [])],
        "findings_note": ("`findings` are previous lanes' CLAIMS. Measure the prologue, the "
                          "constant or the argument in obj/<unit>.o before acting - a replayed "
                          "finding has already been inverted once (retail saves 9 GPRs, not 7)."),
        "twins": info.get("twins", []),
        "transplant": info.get("transplant"),
        "stale": info.get("stale"),
        "best_measured_stale": bool(info.get("stale")),
        "stale_reason": info.get("stale_reason"),
    }
    # Cache the finished brief against its inputs. A brief takes ~21 s, and a wave of ten
    # parallel calls timed the MCP server out (lane179 #540, lane180 #544); with the cache the
    # second read of the same unit - a lane re-pulling, or a batch retry - is a file read.
    try:
        cpath.write_text(json.dumps({"key": ckey, "brief": result, "ts": time.time()}))
    except OSError:
        pass
    # DEFECT #1133: with --out-dir only the candidate bodies were written there and the brief
    # itself (recipe, start_from, best_measured, next steps) existed only on stdout, so a lane
    # that came back to the directory had the files but not the instructions that go with them.
    if out_dir:
        try:
            d = Path(out_dir)
            if not d.is_absolute():
                d = ROOT / d
            d.mkdir(parents=True, exist_ok=True)
            # DEFECT #1260: a wave call (units=[...]) passes ONE out_dir, so every unit wrote
            # the same brief.json and only the last survived. Keep a per-unit copy as well.
            (d / "brief.json").write_text(json.dumps(result, indent=1))
            per = d / "briefs"
            per.mkdir(parents=True, exist_ok=True)
            (per / f"{name}.json").write_text(json.dumps(result, indent=1))
        except OSError:
            pass
    return result


def _latest_claims(findings, limit: int = 3) -> list:
    """Keep the NEWEST claim per class; a later finding supersedes an earlier one.

    lane_brief replayed lane155's "retail saves 7 GPRs" beside lane160's later correction to 9,
    and replayed a defect (#446) that had already been fixed, so a lane that trusted the brief
    started from a wrong fact (lane166 #470). There is no supersedes link in the table, but a
    correction is always the LATER row for the same class, so one row per class is the honest
    summary - and the dropped count is reported rather than hidden.
    """

    def key(f):
        if isinstance(f, dict):
            return (f.get("klass") or "", f.get("ts") or 0)
        return ("", 0)
    newest: dict[str, dict] = {}
    plain: list = []
    for f in findings:
        if isinstance(f, dict):
            klass = f.get("klass") or "_"
            cur = newest.get(klass)
            if cur is None or (f.get("ts") or 0) >= (cur.get("ts") or 0):
                newest[klass] = f
        else:
            plain.append(f)
    ordered = sorted(newest.values(), key=lambda f: -(f.get("ts") or 0))
    return [*ordered, *plain][:limit]


_SDA21_TYPES = ("SDA21", "EMB_SDA21")


def _recipe_flag_warning(flags: list, unit: str | None = None) -> str:
    """Flags that are known to produce code retail cannot contain.

    DEFECT #1161: the nocommonsubs/nopeephole warning is a GC/1.1-1.3 observation; on GC/1.3.2
    the prologue is retail's, so the blanket warning steered a lane away from a recipe that
    works. It is now scoped to the compilers where it was measured.
    DEFECT #1162: `-sdata 0` forces lis+lfs where retail loads its .sdata2 constants through
    sda21, so every constant load mismatches; say so when the RETAIL object proves the mismatch.
    """
    f = flags.split() if isinstance(flags, str) else [str(x) for x in flags]
    bad = []
    if any(x == "-opt" and i + 1 < len(f) and f[i + 1] in ("nopeephole", "nocommonsubs")
           for i, x in enumerate(f)):
        bad.append("-opt nopeephole/-opt nocommonsubs (measured on GC/1.1-1.3: saves LR before "
                   "allocating the frame, which no retail prologue does). NOTE (defect #1161): "
                   "on GC/1.3.2 this is NOT true - the prologue matches retail there, so a "
                   "measurement under it is a body result, not an artefact")
    if unit and any(str(tok) == "-sdata" and i + 1 < len(f) and f[i + 1] == "0"
                    for i, tok in enumerate(f)):
        try:
            import match as _M  # noqa: PLC0415
            module, _, name = unit.rpartition(":")
            retail = _M.unit_paths(module or "main", name or unit)["retail"]
            rel = _M.relocations(retail).get("text") or []
            sda = [line for line in rel if any(t in line for t in _SDA21_TYPES)]
            if sda:
                bad.append(f"-sdata 0 while retail's own .text carries {len(sda)} sda21 "
                           f"constant load(s): with small data off MWCC emits lis+lfs and every "
                           f"one of those words mismatches. Drop -sdata 0 for this unit")
        except Exception:  # noqa: BLE001 - the check is advice
            pass
    return ("these flags contain " + "; ".join(bad) +
            " - treat a measurement under them as a compiler artefact, not a body result") if bad else ""


def _is_asm_transcription(text: str, module: str, name: str) -> bool:
    """Does this body contain an inline-asm block that is NOT the developers' assembly?

    The question is provenance, not the allow-list: a block is a transcription when the
    retail object is compiler output and the block contains only instructions a C compiler
    emits. A block the evidence says was hand-written (a shipped SDK/MSL routine, an
    assembler-only opcode, an assembled retail object) is the original code and installs.
    """
    if not text:
        return False
    import re as _re  # noqa: PLC0415
    looks_asm = ("__asm" in text or "asm volatile" in text or "asm(" in text
                 or "nofralloc" in text
                 or _re.search(r"(?m)^\s*asm\s", text) is not None)
    if not looks_asm:
        return False
    try:
        from asm_provenance import gate_text  # noqa: PLC0415 - one rule, every path
        gate = gate_text(f"{module}:{name}", text)
        return bool(gate["has_asm"] and not gate["valid"])
    except Exception:  # noqa: BLE001 - a failed check must not call real asm a transcription
        return False


def _label_claim(f):
    """Label a recorded finding as a CLAIM, keeping its own shape.

    Findings are dicts (`{klass, claim, ts}`) or plain strings depending on the writer, so the
    label is added where each one can carry it instead of stringifying the dict (lane160 #448).
    """
    tag = "[claim, re-derive from the split object] "
    if isinstance(f, dict):
        return {**f, "claim": tag + str(f.get("claim") or "")}
    return tag + str(f)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    # `--units a,b,c` is the CLI twin of the MCP batch: a lane whose MCP server predates the
    # compact/batch form can run this directly and get the same compact rows (lane201 #613 saw
    # full nested briefs from a server that had not reloaded).
    ap.add_argument("--units", default=None, help="comma-separated wave for one compact batch")
    ap.add_argument("--budget", type=float, default=600.0)
    ap.add_argument("--out-dir")
    ap.add_argument("--bodies", type=int, default=2)
    ap.add_argument("--since_ts", "--since-ts", dest="since_ts", type=float, default=None,
                    help="only report factory bodies lifted at/after this epoch time")
    a = ap.parse_args(argv)
    if a.units:
        units = [u.strip() for u in a.units.split(",") if u.strip()]
        print(json.dumps(brief_many(units, a.out_dir, a.bodies, None, a.budget),
                         indent=1, default=str))
        return 0
    if not a.unit:
        ap.error("pass a unit, or --units a,b,c")
    print(json.dumps(brief(a.unit, a.out_dir, a.bodies, since_ts=a.since_ts),
                     indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
