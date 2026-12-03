#!/usr/bin/env python3
"""MCP handlers for the candidate factory: the repair hand-off in one call."""
from __future__ import annotations

import json
import sqlite3
from pathlib import Path

import paths


def _connect():
    import db  # noqa: PLC0415
    con = db.connect()
    db.init(con)
    # One-time, idempotent DDL so a read before the first wave still answers
    # "no candidate yet" instead of "no such table".
    db.ensure_schema(con)
    return con


def _prior_best_row(con, unit: str, wave: str):
    """The best PUBLISHED row before this experiment, not its in-call baseline.

    DEFECT #2145.  A stored-cell seed prices a donor body under that cell's own recipe, so
    `experiment` also measures the incumbent under the SAME recipe.  auto192_002952 measured
    m4:fn_8_1AEA0 at 100/100 while its in-call baseline was also 100/100, but the ledger's
    published best was still 89.86 under GC/1.3.  `improved` is false in that case and the
    body was thrown away, leaving a starved tail with no lever and selected=0.  Return the
    row, not just its objective: the publish finding must name the tuple it superseded.
    """
    try:
        row = con.execute(
            "SELECT * FROM ("
            "  SELECT c.*, ROW_NUMBER() OVER ("
            "      PARTITION BY c.unit ORDER BY COALESCE(c.asm_block,0) ASC,"
            "      c.size_equal DESC, c.multiset_equal DESC,"
            "      COALESCE(c.seq_exact,-1) DESC, COALESCE(c.folded_exact,-1) DESC,"
            "      c.ts DESC) AS rn"
            "  FROM candidate c WHERE c.unit=? AND c.wave<>?"
            ") WHERE rn=1", (unit, wave)).fetchone()
    except sqlite3.Error:
        return None
    return dict(row) if row is not None else None


def trial_sha1(row: dict) -> str:
    """The source-text sha1 of a measured body, never a stand-in for one.

    DEFECT #2264 (auto249_234343): `experiment` fell back to the objective JSON when a
    sweep row carried no sha, so every piece trial stored its score ("[0, 0, 54.17, ...]")
    in `candidate_try.src_sha1`.  A hash column that can hold a score is worse than an
    empty one: no downstream join can tell a replay from a new body.  Derive it the same
    way `cand_store`/`body_sweep` do, from the body's bytes.
    """
    sha = str(row.get("sha1") or "")
    if sha:
        return sha
    path = row.get("path")
    if not path:
        return ""
    try:
        import hashlib  # noqa: PLC0415
        return hashlib.sha1((paths.ROOT / str(path)).read_bytes()).hexdigest()
    except OSError:
        return ""


def trial_improved(row: dict, base_obj, prior_obj) -> bool:
    """A trial is improved only when it beats the baseline the publish rule uses.

    DEFECT #2264: the old test was `any(d > 0 for d in delta)` against the in-call base.
    `objective` leads with size/bag, then seq, then `-blocks`, so a body that drops
    54.65 -> 53.76 but loses one residual block gained on the last column and was recorded
    improved=1.  `factory_pass_read._seeders` then listed six unchanged replay bodies as
    "published" in pass 7.  When the ledger owns a row it is the baseline (#2261): a body
    that merely ties it is not progress and must not keep `--while-progress` alive.
    """
    if not row.get("built"):
        return False
    if row.get("installable"):
        return True
    import cand_search as CS  # noqa: PLC0415
    obj = CS.objective(row)
    if prior_obj is not None:
        return obj > prior_obj
    if base_obj is not None:
        return obj > base_obj
    return False


def publish_worthy(best: dict | None, base_obj, prior_obj) -> bool:
    """Publish a built row only when it moves the ledger, a local baseline, or installs.

    An equal tuple measured under a new recipe is NOT progress: both seeders would spend a
    compile and the factory would re-derive the same body next wave.  The ledger comparison
    is what makes a new recipe with a higher published tuple a real lever (#2145).

    DEFECT #2261 (auto249_161932): when the ledger already owns a row, the LEDGER is the
    baseline.  The base-body branch was still accepted alongside it, so the piece seeder
    "published" m3:fn_7_3CF8 five times in 24 h: BTP.analyse chose a base body worse than the
    published one, a donor edit rebuilt the already-published body, that body beat the bad
    local base, and every pass wrote sha1 1264e15 unchanged.  A success also skips the
    winning donor's memo entry, so the same donor was re-priced forever.  A body that only
    ties the ledger is now a failure, which memoises the donor and advances the seed.
    """
    if not best or not best.get("built"):
        return False
    if best.get("installable"):
        return True
    import cand_search as CS  # noqa: PLC0415
    obj = CS.objective(best)
    if prior_obj is not None:
        return obj > prior_obj
    return base_obj is not None and obj > base_obj


def candidate_brief(unit: str, wave: str | None = None, trails: int = 20) -> dict:
    """Everything a repair agent needs about one factory candidate, in one call.

    Returns the best body on disk, its recipe, the progress tuple, the residual
    classes, the trail of search stages (what was tried and what moved the
    tuple), the named next lever, the blocker, the TU cluster if the unit needs a
    join, and the unit's own ledger row.  This replaces opening a lane with
    "read the asm and start typing": the body is already compiled and measured.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    full = f"{module}:{name}"
    con = _connect()
    try:
        where, args = "unit=?", [full]
        if wave:
            where += " AND wave=?"
            args.append(wave)
        row = con.execute(
            f"SELECT * FROM candidate WHERE {where} ORDER BY ts DESC LIMIT 1",
            args).fetchone()
        if row is None:
            # Fall back to the newest wave for this unit before saying "none".
            row = con.execute(
                "SELECT * FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 1",
                (full,)).fetchone()
        out: dict = {"unit": full, "module": module, "name": name,
                     "unit_row": resolved.get("row")}
        if row is None:
            out["candidate"] = None
            out["next"] = ("no factory candidate yet: run candidate_factory for this unit, "
                           "or use close_kit/unit_triage for the manual path")
            return out
        cand = dict(row)
        for key in ("not_installable", "residual_json"):
            try:
                cand[key] = json.loads(cand.get(key) or "[]")
            except (ValueError, TypeError):
                pass
        try:
            cand["flags"] = json.loads(cand.get("flags") or "[]")
        except (ValueError, TypeError):
            pass
        out["candidate"] = cand
        trail = [dict(r) for r in con.execute(
            "SELECT stage, strategy, built, objective, improved, installable, verdict, ts "
            "FROM candidate_try WHERE wave=? AND unit=? ORDER BY ts, rowid LIMIT ?",
            (cand["wave"], full, max(1, min(int(trails), 100))))]
        for t in trail:
            try:
                t["objective"] = json.loads(t.get("objective") or "[]")
            except (ValueError, TypeError):
                pass
        out["trail"] = trail
        frontier = con.execute(
            "SELECT * FROM candidate_frontier WHERE wave=? AND unit=?",
            (cand["wave"], full)).fetchone()
        out["frontier"] = dict(frontier) if frontier else None
        claim = con.execute(
            "SELECT lane, expires_at FROM lane_claim WHERE unit=? AND expires_at>?",
            (full, __import__("time").time())).fetchone()
        out["claim"] = dict(claim) if claim else None
        if cand.get("installable"):
            out["next"] = ("installable: hand it to the orchestrator, which calls "
                           "land_manifest; the factory never lands")
        elif cand.get("asm_block"):
            out["next"] = ("asm transcription: not installable whatever the sections say - "
                           "write the real C body before repairing packaging")
        elif cand.get("next_lever"):
            out["next"] = f"repair lever: {cand['next_lever']} (blocker: {cand['blocker']})"
            if (out.get("cpp") or {}).get("needed") and cand["blocker"] in (
                    "text", "bag", "compile", "sections"):
                out["next"] += (" | this unit dispatches through a vtable "
                                f"(slots {out['cpp']['slots']}): run cpp_matrix before "
                                "spending edits on the C body")
        else:
            out["next"] = "inspect the residual with word_repair_propose"
        out["body_path"] = cand.get("path")
        out["body_exists"] = bool(cand.get("path")
                                  and (paths.ROOT / cand["path"]).is_file())
        # The hand-off must not need a second query for the two numbers that decide
        # whether to repair this body or join its translation unit.
        out["rank"] = [cand.get("size_equal") or 0, cand.get("multiset_equal") or 0,
                       cand.get("seq_exact"), cand.get("folded_exact")]
        out["rank_means"] = ("(size_equal, multiset_equal, seq_exact, folded_exact); "
                             "positional_pct is NOT the rank - it falls when a fix "
                             "relocates a block")
        # C++ is a different search space, and the brief is where an agent decides.
        # Profiling is one asm read; a two-load dispatch means the C body cannot match
        # no matter how it is edited.
        try:
            import cpp_gen as CG  # noqa: PLC0415
            prof = CG.profile(full)
            out["cpp"] = {"needed": bool(prof.get("two_load") and prof.get("vtable_calls")),
                          "two_load": prof.get("two_load"),
                          "slots": prof.get("vtable_calls"),
                          "extab": (prof.get("extab") or {}).get("present"),
                          "call": "cpp_matrix" if prof.get("two_load") else None}
        except Exception:  # noqa: BLE001 - the profile is advisory
            out["cpp"] = {"needed": False}
        # Recovered identity: the map's unique name for this unit, and the classes its
        # object references.  Stored in symbol_name/class_evidence, not re-derived here.
        try:
            import recover_names as RN  # noqa: PLC0415
            ev = RN.unit_evidence(full)
            if ev["names"] or ev["classes"] or ev.get("strings"):
                out["names"] = {
                    "symbols": [n["name"] for n in ev["names"]],
                    "classes": [c["class"] for c in ev["classes"]],
                    "methods": [m for c in ev["classes"] for m in c["methods"][:4]],
                    "strings": [s["text"] for s in (ev.get("strings") or [])][:8],
                    # Canonical symbol and the map's hand-written annotation for this
                    # unit, from the complete store (symbol table).
                    "unit_symbols": [r["name"] for r in (ev.get("symbols") or [])
                                     if r["kind"] in ("function", "annotation")][:8],
                }
        except Exception:  # noqa: BLE001 - names are advisory
            pass
        out["tu"] = {"cluster": cand.get("tu_cluster"),
                     "members": cand.get("tu_members") or 0,
                     "ready": cand.get("tu_ready") or 0,
                     "note": (cand.get("next_lever")
                              if cand.get("unit_status") == "needs-tu" else None)}
        # The ranked next actions, so the brief is the one call an agent needs before
        # spending a compile.  Pure SQL; advisory if it fails.
        try:
            from handlers.prior import search_plan  # noqa: PLC0415
            out["plan"] = search_plan(full, limit=6)
        except Exception:  # noqa: BLE001
            out["plan"] = None
        # A body with residual is usually ONE statement away from moving a register or a
        # displacement. Name the piece tools with this unit's real source, so an agent edits
        # a line instead of re-reading the function. Read-only: no compile happens here.
        if cand.get("path") and (cand.get("residual_blocks") or
                                 cand.get("not_installable")):
            out["piece_tools"] = {
                "map": {"tool": "body_piece_map",
                        "arguments": {"unit": full, "source": cand.get("path"),
                                      "focus": "register"}},
                "edit": {"tool": "piece_edit",
                         "arguments": {"unit": full, "source": cand.get("path"),
                                       "line": "<hot line>", "replacement": "...",
                                       "expand": True}},
                "why": ("body_piece_map maps each source line to the instructions it owns "
                        "and the residual class; piece_edit splices one statement, compiles "
                        "one unit, and returns the tuple delta"),
            }
        # A residual is often a shape question: "which other units have this prologue?" The
        # glob seeds itself from this unit, so the brief names the one call that answers it.
        out["glob"] = {
            "find_siblings": {"tool": "insn_glob",
                              "arguments": {"from_unit": full, "mode": "block"}},
            "why": ("insn_glob seeds a pattern from this unit's first residual block and "
                    "finds the units shaped like it; indexed retail corpus, zero compiles"),
        }
        return out
    finally:
        con.close()


def candidate_frontier(wave: str | None = None, blocker: str | None = None,
                       limit: int = 25, tu_complete: bool = False,
                       tu_near: int = 0) -> dict:
    """The factory's work list, ranked by the progress tuple, not by positional pct.

    A repair agent needs the units that are CLOSEST first: size-equal before size
    mismatch, bag-equal before a different instruction bag, then sequence.  Filtering
    by blocker turns the same call into "give me the packaging cases", "the compile
    failures", or "the TU joins that are one member short".
    """
    con = _connect()
    try:
        if not wave:
            row = con.execute(
                "SELECT wave FROM candidate_wave WHERE finished IS NOT NULL "
                "ORDER BY finished DESC LIMIT 1").fetchone()
            wave = row["wave"] if row else None
        if not wave:
            return {"wave": None, "rows": [], "note": "no completed wave yet"}
        where, args = "f.wave=?", [wave]
        if blocker:
            where += " AND f.blocker=?"
            args.append(blocker)
        if tu_complete:
            where += (" AND c.unit_status='needs-tu' AND f.tu_members>0 "
                      "AND f.tu_ready>=f.tu_members")
        rows = [dict(r) for r in con.execute(
            "SELECT f.unit, c.unit_status, c.sha1, c.compiler, c.flags, c.post, "
            "       c.size_equal, c.multiset_equal, c.seq_exact, c.folded_exact, "
            "       c.positional_pct, c.installable, f.blocker, f.residual_class, "
            "       f.next_lever, f.tu_cluster, f.tu_members, f.tu_ready, "
            "       f.best_path AS path, c.source_kind, sym.name AS recovered_name, "
            "       ce.class AS recovered_class "
            "FROM candidate_frontier f LEFT JOIN candidate c "
            "  ON c.wave=f.wave AND c.unit=f.unit "
            "JOIN unit u ON u.module||':'||u.name=f.unit AND u.status<>'matched' "
            "LEFT JOIN (SELECT unit, name, ROW_NUMBER() OVER (PARTITION BY unit "
            "  ORDER BY CASE WHEN name GLOB 'fn_*' OR name GLOB 'lbl_*' "
            "                OR name GLOB 'gap_*' THEN 2 WHEN kind='annotation' THEN 0 "
            "                ELSE 1 END, "
            "           CASE confidence WHEN 'high' THEN 0 WHEN 'medium' THEN 1 ELSE 2 END, "
            "           name) rn FROM symbol WHERE unit<>'') sym "
            "  ON sym.unit=f.unit AND sym.rn=1 "
            "LEFT JOIN (SELECT unit, class, ROW_NUMBER() OVER (PARTITION BY unit "
            "  ORDER BY n_refs DESC, class) rn FROM class_evidence) ce "
            "  ON ce.unit=f.unit AND ce.rn=1 "
            f"WHERE {where} "
            "ORDER BY c.size_equal DESC, c.multiset_equal DESC, c.seq_exact DESC LIMIT ?",
            (*args, max(1, min(int(limit), 500))))]
        near = []
        if tu_near:
            # Closing ONE member closes its whole translation unit: a cluster with
            # 1-3 open members is worth more than any single function repair.
            # The SQL join `unit` on `module||':'||name = m.member` is an EXPRESSION, so it
            # was re-evaluated for every (tu member x unit) pair and this call measured
            # 5.8 s.  Build the two name sets once and count in Python: O(n).
            matched = {f"{m}:{n}" for m, n in con.execute(
                "SELECT module, name FROM unit WHERE status='matched'")}
            exact = {r[0] for r in con.execute(
                "SELECT unit FROM candidate WHERE wave=? AND size_equal=1 "
                "  AND seq_exact>=99.99", (wave,))}
            tu_members: dict[str, set] = {}
            for tu, member in con.execute("SELECT tu, member FROM w_tujoin_tu_member"):
                tu_members.setdefault(tu, set()).add(member)
            near = []
            for tu, members in tu_members.items():
                ready = sum(1 for m in members if m in matched or m in exact)
                left = len(members) - ready
                if 1 <= left <= max(1, int(tu_near)):
                    near.append({"tu": tu, "members": len(members), "ready": ready})
            near.sort(key=lambda r: (r["members"] - r["ready"], -r["members"]))
            near = near[:max(1, min(int(limit), 500))]
        counts = [dict(r) for r in con.execute(
            "SELECT blocker, COUNT(*) n FROM candidate_frontier WHERE wave=? "
            "GROUP BY blocker ORDER BY n DESC", (wave,))]
        return {"wave": wave, "counts_by_blocker": counts, "rows": rows,
                "tu_near": near,
                "rank_means": "(size_equal, multiset_equal, seq_exact, folded_exact); "
                              "positional_pct is reported but is not the order"}
    finally:
        con.close()


# ---------------------------------------------------------------------------
# Run controls: the tools that spend the budget, not the ones that describe it.
# ---------------------------------------------------------------------------

def factory_run(wave: str, limit: int = 0, class_: str | None = None,
                status: str = "all", order: str = "sample", workers: int = 0,
                rounds: int = 2, budget_seconds: float = 300.0,
                minutes: float = 0.0, shallow: bool = False,
                units: list[str] | None = None, force: bool = False,
                resume: bool = False,
                name: str | None = None) -> dict:
    """Run a candidate-factory wave in-process and return its structured summary.

    This is the same ladder and the same bookkeeping as `tools/candidate_factory.py`;
    the point is that an agent does not have to know the flags, quote JSON in a shell,
    or pick a class/status pair (which disagreed for 30 of 40 sampled units).  Give it
    a wave name and a size, then read the result with candidate_frontier.
    """
    import candidate_factory as CF  # noqa: PLC0415

    if units is None:
        units = []
    if minutes and not limit:
        # Measured: ~20 CPU-s per unit, ~2.3 s of wall per unit at 8 workers.  The
        # translation is deliberately conservative so `minutes` is a ceiling.
        eff_workers = workers or max(2, min(8, (__import__("os").cpu_count() or 4)))
        limit = max(1, int(minutes * 60 * eff_workers / 24))
    argv = ["--wave", wave, "--status", status, "--order", order,
            "--rounds", str(int(rounds)), "--budget-seconds", str(float(budget_seconds))]
    if limit:
        argv += ["--limit", str(int(limit))]
    if workers:
        argv += ["--workers", str(int(workers))]
    if class_:
        argv += ["--class", class_]
    if shallow:
        argv += ["--shallow"]
    if resume:
        argv += ["--resume"]
    if force:
        argv += ["--force"]
    if units:
        argv += ["--units", ",".join(units)]
    if name:
        argv += ["--name", name]
    rc = CF.main(argv)
    summary = dict(CF.LAST_SUMMARY or {})
    summary.setdefault("wave", wave)
    summary["rc"] = rc
    summary["argv"] = argv
    summary["read_with"] = {"work_list": "candidate_frontier",
                            "one_unit": "candidate_brief",
                            "report": "factory_report"}
    return summary


def factory_report(wave: str) -> dict:
    """The wave report: tuple buckets, stage yield, blockers, TU progress."""
    import candidate_factory as CF  # noqa: PLC0415
    return CF.report(wave)


def lift_matrix(unit: str, modes: list[str] | None = None, wave: str = "lift",
                repair: bool = True, force: bool = False) -> dict:
    """Enumerate m2c reconstruction modes for one unit and rank the bodies.

    The answer to the `text` blocker: when m2c recovered the wrong control flow no
    find/replace edit can fix it, but a different reconstruction flag can.  10-13
    compiles, one call, ranked by the progress tuple.
    """
    import lift_matrix as LM  # noqa: PLC0415
    return LM.run(unit, modes=list(modes or []) or None, wave=wave,
                  repair=bool(repair), force=bool(force))


def lift_matrix_batch(wave: str, blocker: str = "text", limit: int = 50,
                      modes: list[str] | None = None, repair: bool = True) -> dict:
    """Run the reconstruction matrix over a wave's frontier and report what moved."""
    import lift_matrix as LM  # noqa: PLC0415
    return LM.batch(wave, blocker=blocker, limit=int(limit),
                    modes=list(modes or []) or None, repair=bool(repair))


def rule_mine(limit: int = 300, min_gain: float = 5.0, top: int = 25,
              register: bool = False, scope: str = "", report: bool = False) -> dict:
    """Mine reusable spelling rules from stored body pairs, or report what transfers.

    Body pairs one edit apart are a controlled experiment; the edit is then
    parameterised into a named-group regex and kept only if it reproduces the winning
    body exactly.  `report=true` answers which registered rules compound and which
    only ever broke.
    """
    import rule_mine as RM  # noqa: PLC0415
    if report:
        return RM.report()
    return RM.mine(limit=int(limit), min_gain=float(min_gain), top=int(top),
                   register=bool(register), scope=scope or "")


MAX_LIST = 60


def untried(unit: str, limit: int = MAX_LIST) -> dict:
    """Every registered lever NEVER tried on this unit, ordered by measured yield.

    The question an agent spends a turn reconstructing from memory.  A lever that
    fixed words elsewhere and has never been pointed at this unit is a cheap
    experiment by definition; one that only ever broke is not.
    """
    import paths  # noqa: PLC0415
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    full = f"{module}:{name}"
    limit = max(1, min(int(limit), 200))
    con = _connect()
    try:
        tried_strategies = {r[0] for r in con.execute(
            "SELECT DISTINCT strategy FROM permute_try WHERE unit=? AND strategy<>''",
            (full,))}
        # permute_effect is keyed by (strategy, scope), so a strategy measured in two
        # modules appears twice; the caller wants one row per lever with its totals.
        strategies = [dict(r) for r in con.execute(
            "SELECT s.name, s.kind, s.scope, "
            "       COALESCE(SUM(e.fixed),0) fixed, COALESCE(SUM(e.broke),0) broke, "
            "       COALESCE(SUM(e.tries),0) tries "
            "FROM permute_strategy s LEFT JOIN permute_effect e ON e.strategy=s.name "
            "GROUP BY s.name, s.kind, s.scope "
            "ORDER BY (fixed-broke) DESC, s.name")]
        untried_strategies = [s for s in strategies if s["name"] not in tried_strategies]

        tried_recipes = {(r[0], r[1]) for r in con.execute(
            "SELECT compiler, flags FROM body_measure WHERE unit=?", (full,))}
        tried_lift = {r[0] for r in con.execute(
            "SELECT DISTINCT mode FROM lift_try WHERE unit=?", (full,))}
        try:
            tried_cpp = {r[0] for r in con.execute(
                "SELECT DISTINCT mode FROM cpp_try WHERE unit=?", (full,))}
        except sqlite3.Error:
            tried_cpp = set()
        tried_fixers = {r[0] for r in con.execute(
            "SELECT DISTINCT strategy FROM candidate_try WHERE unit=? AND stage='post' "
            "AND strategy<>''", (full,))}
        cand = con.execute(
            "SELECT * FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 1",
            (full,)).fetchone()
    finally:
        con.close()

    try:
        import match as M  # noqa: PLC0415
        versions = list(M.MW_VERSIONS)
    except Exception:  # noqa: BLE001
        versions = []
    # Versions that compile a body to the SAME object are one experiment, not several.
    # Measured by lanes: 3.0a3.2/.3/.4/p1 share 3.0a3's code, 3.0a5.2 shares 3.0a5's,
    # 2.0p1 == 2.0, 1.3.2 == 1.3, 1.2.5n == 1.2.5. Recommending every one of them wasted a
    # lane's whole sweep budget on identical cells (lane125 #307).
    same_codegen = {
        "GC/3.0a3.2": "GC/3.0a3", "GC/3.0a3.3": "GC/3.0a3", "GC/3.0a3.4": "GC/3.0a3",
        "GC/3.0a3p1": "GC/3.0a3", "GC/3.0a5.2": "GC/3.0a5",
        "GC/2.0p1": "GC/2.0", "GC/1.3.2": "GC/1.3", "GC/1.2.5n": "GC/1.2.5",
    }
    tried_comps = {c for c, _ in tried_recipes}
    recipes, _seen_family = [], set()
    for v in versions:
        rep = same_codegen.get(v, v)
        if v in tried_comps or rep in tried_comps or rep in _seen_family:
            continue
        _seen_family.add(rep)
        recipes.append(v)
    try:
        from handlers.protofast import list_fixers  # noqa: PLC0415
        fixers = [f.get("name") if isinstance(f, dict) else str(f)
                  for f in (list_fixers().get("fixers") or [])]
    except Exception:  # noqa: BLE001
        fixers = []
    fixers = [f for f in fixers if f and f not in tried_fixers]
    try:
        import lift_matrix as LM  # noqa: PLC0415
        lift_modes = [m["name"] for m in LM.MODES if m["name"] not in tried_lift]
    except Exception:  # noqa: BLE001
        lift_modes = []
    # C++ modes are a separate search space, and only apply where the unit dispatches
    # through a real vtable (cpp_profile decides that in one call).
    try:
        import cpp_gen as CG  # noqa: PLC0415
        cpp_modes = [m["name"] for m in CG.MODES if m["name"] not in tried_cpp]
    except Exception:  # noqa: BLE001
        cpp_modes = []

    return {"unit": full, "status": (dict(cand)["unit_status"] if cand else ""),
            "tried": {"strategies": len(tried_strategies),
                      "recipes": len(tried_recipes),
                      "lift_modes": len(tried_lift),
                      "cpp_modes": len(tried_cpp),
                      "fixers": len(tried_fixers)},
            "same_codegen_as": same_codegen,
            "untried": {
                "strategies": untried_strategies[:limit],
                "recipes": recipes[:limit],
                "lift_modes": lift_modes[:limit],
                "cpp_modes": cpp_modes[:limit],
                "fixers": fixers[:limit]},
            "next_lever": (dict(cand)["next_lever"] if cand else ""),
            "blocker": (dict(cand)["blocker"] if cand else ""),
            "hint": ("take the highest (fixed - broke) untried strategy first; a lift "
                     "mode is only worth a compile when the next lever says the body is "
                     "the wrong family")}


def experiment(unit: str, trials: list[dict] | None = None, base: str | None = None,
               compiler: str | None = None, flags: list[str] | None = None,
               wave: str | None = None, post: str = "",
               src: str | None = None, text: str | None = None,
               name: str | None = None, suffix: str | None = None) -> dict:
    """Score a list of hand-written bodies/edits in one call and return the delta.

    Each trial is `{label, text}`, `{label, find, replace}`, or
    `{label, edits: [{find, replace}]}` applied to the base body.  Every cell is
    measured through the install path, recorded in candidate_try, and reported with
    its change against the base tuple - so an agent can fire thirty blind guesses and
    read three lines.
    """
    import paths  # noqa: PLC0415
    import body_sweep  # noqa: PLC0415
    import cand_search as CS  # noqa: PLC0415
    import match as M  # noqa: PLC0415

    # ONE-TRIAL form: `{unit, src|text, name}` answered "trials: Missing key" and a lane had to
    # drive score_unit.py by hand (lane52). `name` is the trial's label here, not the unit.
    if not trials:
        label = name or "base"
        if text is not None:
            trials = [{"label": label, "text": text}]
        elif src:
            trials = [{"label": label, "src": src}]
        elif base:
            # `base` alone means "measure this body" - it used to answer "pass trials or a
            # single src/text" even though the caller had named a body (lane93, lane75).
            trials = [{"label": label, "src": base}]
        else:
            raise ValueError("experiment: pass trials=[...], a single src/text, or base=")
    resolved = paths.resolve_unit(unit)
    module, unit_name = resolved["module"], resolved["unit"]
    full = f"{module}:{unit_name}"
    name = unit_name
    if not compiler:
        try:
            from handlers.lanes import resolve_recipe  # noqa: PLC0415
            compiler, rflags = resolve_recipe(module, name)
            flags = flags or rflags
        except Exception:  # noqa: BLE001
            compiler, flags = "GC/2.6", ["-O4,p"]
    flags = list(flags or [])

    base_path = []
    if base:
        base_path.append(base)
    elif src:
        # `src` names the body to EDIT. The base came from the newest candidate row instead, so
        # six find/replace trials that matched the caller's own file failed with "find text does
        # not occur exactly once" and the baseline tuple described a different body (lane120
        # #289). The passed source IS the base.
        base_path.append(str(src))
    elif text is not None:
        pass  # handled below: the passed text is the base body
    else:
        con = _connect()
        try:
            row = con.execute(
                "SELECT path FROM candidate WHERE unit=? AND path IS NOT NULL "
                "ORDER BY ts DESC LIMIT 1", (full,)).fetchone()
        finally:
            con.close()
        if row and row["path"]:
            base_path.append(row["path"])
    base_text = text if (text is not None and not base) else ""
    if not base_text and base_path:
        try:
            base_text = paths.input_path(base_path[0]).read_text(errors="replace")
        except Exception:  # noqa: BLE001 - an unreadable base is reported, not fatal
            base_text = ""

    # One directory per CALL: the trial file names are fixed (`<unit>.<i>.c`), so two
    # concurrent experiments on the same unit overwrote each other's bodies and a result row's
    # `path` could hold the other call's text (lane164 #394).
    import time as _time  # noqa: PLC0415
    import uuid as _uuid  # noqa: PLC0415
    wave_eff = wave or f"experiment_{int(_time.time())}"
    out_dir = (paths.ROOT / "scratch" / "cand" / wave_eff / module /
               f"{name}-{int(_time.time())}-{_uuid.uuid4().hex[:6]}")
    out_dir.mkdir(parents=True, exist_ok=True)
    results, errors = [], []
    for i, trial in enumerate(trials or []):
        label = str(trial.get("label") or f"trial{i}")
        text = trial.get("text")
        if text is None and trial.get("src"):
            # A trial with {"label","src"} was silently IGNORED: `text` stayed None, the edit
            # branch used the BASE body, and the row was labelled with the trial's name while
            # measuring something else (lane67 measured the stored candidate at seq 68.33 and
            # believed it was its own file). Read the file instead.
            try:
                text = paths.input_path(str(trial["src"])).read_text(errors="replace")
            except Exception as exc:  # noqa: BLE001 - one bad trial is data
                errors.append({"label": label,
                               "error": f"src unreadable: {type(exc).__name__}: {exc}"[:300]})
                continue
        if text is None:
            if not base_text:
                errors.append({"label": label, "error": "no base body to edit"})
                continue
            text = base_text
            edits = trial.get("edits") or ([{"find": trial.get("find"),
                                            "replace": trial.get("replace")}]
                                           if trial.get("find") is not None else [])
            for edit in edits:
                # An edit can be written as a {"find","replace"} object (the documented shape)
                # or as the obvious ["find","replace"] pair, which used to crash the whole call
                # with `AttributeError: 'list' object has no attribute 'get'` (lane164 #436).
                if isinstance(edit, (list, tuple)):
                    if len(edit) != 2:
                        errors.append({"label": label,
                                       "error": "a pair edit must be exactly [find, replace]"})
                        text = None
                        break
                    find, rep = edit
                elif isinstance(edit, dict):
                    find, rep = edit.get("find"), edit.get("replace")
                else:
                    errors.append({"label": label,
                                   "error": f"edit must be {{'find','replace'}} or a [find, "
                                            f"replace] pair, not {type(edit).__name__}"})
                    text = None
                    break
                if not find or text.count(find) != 1:
                    text = None
                    errors.append({"label": label,
                                   "error": "find text does not occur exactly once"})
                    break
                text = text.replace(find, rep, 1)
            if text is None:
                continue
        # The extension selects -lang=c vs c++ (and the -Cpp_exceptions inference for an
        # extab unit); a hardcoded `.c` mis-measured a C++ unit whose body looks like C.
        _sfx = M.stage_suffix(module, unit_name, text,
                              trial.get("suffix") or suffix)
        path = out_dir / f"{name}.{i}{_sfx}"
        path.write_text(text)
        try:
            _t0 = __import__("time").perf_counter()
            row = body_sweep.one((full, str(path), compiler, flags, post or "", True))
            # DEFECT #2245: `cost_s` was hardcoded to 0.0 for every `experiment` row, so the
            # piece lever was the only factory lever with no measured price: 754 lifetime
            # trials recorded zero CPU and no ranker could tell an 8 s trial from a 90 s
            # one.  Price each trial where it is measured.
            row["cost_s"] = max(0.0, __import__("time").perf_counter() - _t0)
        except Exception as exc:  # noqa: BLE001 - one bad trial is data
            errors.append({"label": label, "error": f"{type(exc).__name__}: {exc}"[:300]})
            continue
        row["label"] = label
        row["path"] = str(path.relative_to(paths.ROOT))
        results.append(row)

    base_row = None
    if base_text:
        _bsfx = M.stage_suffix(module, unit_name, base_text, suffix)
        bpath = out_dir / f"{name}.base{_bsfx}"
        bpath.write_text(base_text)
        try:
            base_row = body_sweep.one((full, str(bpath), compiler, flags, post or "", True))
            base_row["path"] = str(bpath.relative_to(paths.ROOT))
        except Exception:  # noqa: BLE001
            base_row = None
    base_obj = CS.objective(base_row) if base_row else None
    for row in results:
        obj = CS.objective(row)
        row["objective"] = list(obj)
        # A body that does not compile has no tuple; a delta for it is arithmetic on
        # sentinels and reads as a huge regression.
        row["delta"] = (list(_sub(obj, base_obj))
                        if (base_obj is not None and row.get("built")) else None)
        row["rank"] = list(obj)
    results.sort(key=lambda r: CS.objective(r), reverse=True)

    prior_row = None
    prior_obj = None
    if results:
        con = _connect()
        try:
            # Read the ledger BEFORE inserting this call's rows.  A stored-cell seed can
            # reproduce its in-call baseline under the donor recipe while still beating the
            # published best (#2145); that gain is invisible if we only compare to base_obj.
            prior_row = _prior_best_row(con, full, wave_eff)
            prior_obj = CS.objective(prior_row) if prior_row is not None else None
            now = __import__("time").time()
            exact = sum(1 for row in results if row.get("installable"))
            # A local tie can still be a real ledger lift (#2145).  Record that in the
            # trial's `improved` bit so _wave_authored_gain can credit the seeder sub-wave
            # instead of treating the published body as a self re-measurement.  The test
            # is the publish rule's own lexicographic ordering, not a columnwise OR (#2264).
            trial_improved_flags = [trial_improved(row, base_obj, prior_obj)
                                    for row in results]
            for row, improved_flag in zip(results, trial_improved_flags):
                con.execute(
                    "INSERT OR REPLACE INTO candidate_try(wave, unit, stage, strategy, "
                    "src_sha1, built, objective, improved, installable, cost_s, verdict, ts) "
                    "VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    (wave_eff, full, "experiment", row.get("label") or "",
                     trial_sha1(row),
                     1 if row.get("built") else 0, json.dumps(row.get("objective")),
                     1 if improved_flag else 0,
                     1 if row.get("installable") else 0,
                     float(row.get("cost_s") or 0.0),
                     "; ".join((row.get("not_installable") or [])[:2])[:400], now))
            # A wave row keeps factory_ops/audit and db_prune from seeing an orphan wave.
            con.execute(
                "INSERT OR REPLACE INTO candidate_wave(wave, started, finished, units, exact, "
                "installable, params_json) VALUES (?,?,?,?,?,?,?)",
                (wave_eff, now, now, 1, exact, exact,
                 json.dumps({"stage": "experiment", "trials": len(results)})))
            con.commit()
        finally:
            con.close()

    best = results[0] if results else None
    improved = bool(best and base_obj is not None and CS.objective(best) > base_obj)
    ledger_gain = bool(best and prior_obj is not None and CS.objective(best) > prior_obj)
    publishable = publish_worthy(best, base_obj, prior_obj)
    # A ledger gain supersedes the published row; naming the local tie as `previous` would
    # write a misleading "100 -> 100" finding for a real 89.86 -> 100 lift (#2145).
    publish_previous = prior_row if ledger_gain else base_row
    published = None
    if publishable:
        # The experiment found a better body; the factory acquires from w_cand_src, so a
        # returned path alone is invisible to it.  Persist it before returning.
        try:
            from handlers.publish import publish_measured_body  # noqa: PLC0415
            body_path = paths.ROOT / str(best.get("path") or "")
            text = body_path.read_text(errors="replace")
            published = publish_measured_body(
                full, text, row=best,
                compiler=best.get("compiler") or compiler,
                flags=best.get("flags") or flags,
                post=best.get("post") or post or "",
                suffix=body_path.suffix, path=str(best.get("path") or ""),
                wave=wave_eff, label=best.get("label") or "experiment",
                author="mcp:experiment", previous=publish_previous)
        except Exception as exc:  # noqa: BLE001 - a publish failure must not lose the result
            published = {"published": False,
                         "error": f"{type(exc).__name__}: {exc}"[:300]}
    if published and not published.get("published") and publishable:
        # Say it in the result: the score is real but the next wave will not acquire it.
        errors.append({"label": "publish", "error": published.get("error") or "not published"})
    return {"unit": full, "compiler": compiler, "flags": flags,
            "wave": wave_eff, "published": published,
            "publishable": publishable, "ledger_gain": ledger_gain,
            "prior": {"objective": list(prior_obj) if prior_obj is not None else None},
            "path_means": ("each row's `path` is the authoritative body; file names follow "
                           "TRIAL order, not the ranked order, so never reuse a name from the "
                           "ranked list as a src"),
            "base": {"path": (base_row or {}).get("path"),
                     "objective": list(base_obj) if base_obj is not None else None},
            "trials": len(trials or []), "measured": len(results), "errors": errors,
            "rows": results, "best": best, "improved": improved,
            "next": (("installable: submit through land_manifest" if best.get("installable")
                      else "keep the best row; its delta names which dimension moved")
                     if best else "no trial compiled")}


def _sub(a, b) -> tuple:
    if b is None:
        return a
    return tuple((x or 0) - (y or 0) for x, y in zip(a, b))


def tournament(unit: str, base: str | None = None, rounds: int = 2, beam: int = 3,
               strategies: list[str] | None = None, budget: int = 12,
               wave: str | None = None, compiler: str | None = None,
               flags: list[str] | None = None) -> dict:
    """Beam search over the registered shape library, with no agent in the loop.

    `cand_search` re-runs rounds on its single winner, which is how a search settles
    into a local minimum.  Keeping the top `beam` bodies alive and mutating each one
    preserves the diversity that escapes it, and the survivors can be recombined when
    their edits touch disjoint regions.  Bounded by `budget` variants per member per
    round; every cell goes through the same compile cache as the rest of the project.
    """
    import paths  # noqa: PLC0415
    import body_sweep  # noqa: PLC0415
    import cand_search as CS  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    from handlers.permute import permute_run, _line_hunks  # noqa: PLC0415

    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit_name = name
    full = f"{module}:{name}"
    # A unit can close only under a NON-registered recipe (lane33's auto_fn_80019C7C_text
    # needs GC/3.0a3), so the search has to accept one. Before this the tournament always
    # measured the registered recipe and its objectives looked contradictory beside
    # unit_score under another compiler.
    try:
        from handlers.lanes import resolve_recipe  # noqa: PLC0415
        compiler, flags = resolve_recipe(module, name, compiler, flags)
    except Exception:  # noqa: BLE001
        compiler, flags = compiler or "GC/2.6", flags or ["-O4,p"]

    out_dir = paths.ROOT / "scratch" / "cand" / (wave or "tournament") / module
    out_dir.mkdir(parents=True, exist_ok=True)
    base_path = base
    if not base_path:
        con = _connect()
        try:
            row = con.execute(
                "SELECT path FROM candidate WHERE unit=? AND path IS NOT NULL "
                "ORDER BY ts DESC LIMIT 1", (full,)).fetchone()
        finally:
            con.close()
        base_path = row["path"] if row and row["path"] else None
    if not base_path:
        try:
            import cand_store  # noqa: PLC0415
            stored = cand_store.get(full, min_pct=0, limit=1)
            base_path = stored[0]["src"] if stored else None
        except Exception:  # noqa: BLE001
            base_path = None
    if not base_path:
        return {"unit": full, "error": "no base body: lift one first (lift_matrix)"}

    def measure(path: str) -> dict:
        try:
            row = body_sweep.one((full, path, compiler, flags, "", True))
        except Exception as exc:  # noqa: BLE001
            return {"built": False, "src": path, "error": f"{type(exc).__name__}: {exc}"}
        row["src"] = path
        return row

    base_row = measure(base_path)
    if not base_row.get("built"):
        return {"unit": full, "error": f"base body does not compile: "
                                       f"{base_row.get('error', '')[:200]}",
                "base": base_path}
    base_text = (paths.ROOT / base_path).read_text(errors="replace")
    suffix = Path(base_path).suffix
    seen = {base_path}
    members = [base_row]
    trail = []
    beam = max(1, min(int(beam), 8))
    rounds = max(1, min(int(rounds), 6))

    for round_no in range(1, rounds + 1):
        start = CS.objective(members[0])
        found = []
        for member in members[:beam]:
            try:
                res = permute_run(full, member["src"], strategies=list(strategies or []) or None,
                                  jobs=2, budget=max(4, int(budget)))
            except Exception as exc:  # noqa: BLE001 - a failed round is data
                trail.append({"round": round_no, "error": f"{type(exc).__name__}: {exc}"[:200]})
                continue
            for path in CS._variant_paths(res, max(4, int(budget))):
                if path in seen:
                    continue
                seen.add(path)
                row = measure(path)
                trail.append({"round": round_no, "from": member["src"], "src": path,
                              "built": bool(row.get("built")),
                              "objective": list(CS.objective(row)) if row.get("built") else None})
                if row.get("built"):
                    found.append(row)
        pool = sorted(members + found, key=CS.objective, reverse=True)
        members = pool[:beam]
        # Recombination: two winners whose edits against the base touch disjoint
        # lines are independent; applying both to the base is a new body, not a guess.
        if len(members) >= 2:
            cross = _recombine(paths.ROOT / base_path, base_text,
                               [paths.ROOT / m["src"] for m in members[:2]],
                               out_dir / f"{name}.cross"
                               f"{M.stage_suffix(module, unit_name, base_text, suffix)}",
                               _line_hunks)
            if cross and str(cross) not in seen:
                seen.add(str(cross))
                row = measure(str(cross))
                if row.get("built"):
                    members = sorted(members + [row], key=CS.objective, reverse=True)[:beam]
        if CS.objective(members[0]) <= start:
            trail.append({"round": round_no, "note": "no further improvement"})
            break

    best = members[0] if members else base_row
    return {"unit": full, "compiler": compiler, "flags": flags,
            "base": {"path": base_path, "objective": list(CS.objective(base_row))},
            "rounds": rounds, "beam": beam, "trail": trail,
            "survivors": [{"path": m.get("src"), "objective": list(CS.objective(m)),
                           "size_equal": m.get("size_equal"),
                           "seq_exact": m.get("seq_exact"),
                           "installable": m.get("installable")} for m in members],
            "best": {"path": best.get("src"), "objective": list(CS.objective(best)),
                     "installable": best.get("installable")},
            "improved": CS.objective(best) > CS.objective(base_row)}


def _recombine(base: Path, base_text: str, winners: list[Path], out: Path, hunks_fn):
    """Apply two winners' disjoint edits to the base body.  None if they overlap."""
    edits = []
    for winner in winners:
        try:
            text = winner.read_text(errors="replace")
        except OSError:
            return None
        edits.append([h for h in hunks_fn(base_text, text) if h["find"]])
    if len(edits) < 2 or not all(edits):
        return None
    merged = base_text
    for group in edits:
        for hunk in group:
            if merged.count(hunk["find"]) != 1:
                return None  # the first group already moved this text: not disjoint
            merged = merged.replace(hunk["find"], hunk["replace"], 1)
    if merged == base_text:
        return None
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(merged)
    return out


def spend(wave: str | None = None, limit: int = 10) -> dict:
    """What one more compile is most likely to buy, then optionally spend it.

    Units are ranked by expected marginal gain - how close the body already is, how
    many members its translation unit is from closing, and whether the unit's wall has
    a fixer that measurably worked - divided by the cost of its blocker.  This is the
    triage an agent otherwise does from memory, in one call.
    """
    con = _connect()
    try:
        if not wave:
            row = con.execute(
                "SELECT wave FROM candidate_wave WHERE finished IS NOT NULL "
                "ORDER BY finished DESC LIMIT 1").fetchone()
            wave = row["wave"] if row else None
        if not wave:
            return {"wave": None, "plan": [], "note": "no completed wave yet"}
        rows = [dict(r) for r in con.execute(
            "SELECT f.unit, c.unit_status, c.size_equal, c.multiset_equal, c.seq_exact, "
            "       f.blocker, COALESCE(NULLIF(f.next_lever,''), c.next_lever) next_lever, "
            "       f.tu_cluster, f.tu_members, f.tu_ready "
            "FROM candidate_frontier f LEFT JOIN candidate c "
            "  ON c.wave=f.wave AND c.unit=f.unit "
            "WHERE f.wave=? AND COALESCE(c.installable,0)=0", (wave,))]
    finally:
        con.close()

    cost = {"text": 1.0, "bag": 1.3, "sections": 2.0, "compile": 2.0, "lift": 3.0,
            "extab": 1.6, "pool": 1.6, "jumptable": 1.8, "asm-block": 2.5,
            "build-config": 99.0}
    plan = []
    for row in rows:
        if row.get("blocker") == "build-config":
            continue
        seq = row.get("seq_exact") or 0.0
        proximity = 1.0 + 2.0 * (1 if row.get("size_equal") else 0) + seq / 100.0 \
            + (0.5 if row.get("multiset_equal") else 0)
        tu = 1.0
        if row.get("unit_status") == "needs-tu" and row.get("tu_members"):
            gap = max(0, (row["tu_members"] or 0) - (row.get("tu_ready") or 0))
            # A 4804-member catch-all never closes from one member; a 2-14 member TU can.
            tu = 1.0 + (3.0 / (1.0 + gap)) if (row["tu_members"] or 0) <= 128 else 0.8
        ev = proximity * tu / cost.get(row.get("blocker") or "text", 1.5)
        plan.append({"unit": row["unit"], "ev": round(ev, 3),
                     "blocker": row.get("blocker"), "seq_exact": seq,
                     "size_equal": bool(row.get("size_equal")),
                     "next_lever": row.get("next_lever"),
                     "tu": (f"{row.get('tu_ready')}/{row.get('tu_members')}"
                            if row.get("tu_members") else None)})
    plan.sort(key=lambda r: -r["ev"])
    chosen = plan[:max(1, min(int(limit), 200))]
    try:
        from handlers.diffkit import residual_census  # noqa: PLC0415
        residual_cells = residual_census(wave=wave, scan=6000, limit=6)["cells"]
    except Exception:  # noqa: BLE001 - triage must not fail on an optional view
        residual_cells = []
    out = {"wave": wave, "units_considered": len(plan), "plan": chosen,
           "residual_cells": residual_cells,
           "why": ("ev = proximity x TU-closure bonus / blocker cost; it ranks what the "
                   "next compile buys, not how small the unit is")}
    return out


def spend_run(wave: str | None = None, limit: int = 10, minutes: float = 5.0,
              workers: int = 0, rounds: int = 2) -> dict:
    """Rank the frontier by expected value and spend the time on the top rows.

    The 'I have five minutes' call: triage and execution in one job, so no turn is
    spent deciding which unit to open.
    """
    plan = spend(wave=wave, limit=limit)
    chosen = plan.get("plan") or []
    if not chosen:
        return {**plan, "run": {"selected": 0, "note": "nothing to spend on"}}
    wname = f"spend-{__import__('time').strftime('%H%M%S')}"
    spent = factory_run(wname, units=[r["unit"] for r in chosen], workers=workers,
                        rounds=rounds,
                        budget_seconds=max(120.0, minutes * 60 / len(chosen)))
    return {**plan, "run": spent}
