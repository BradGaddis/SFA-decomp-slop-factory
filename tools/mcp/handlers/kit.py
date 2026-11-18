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
    asm_scan(...)        is this body an asm transcription (or the developers' asm)?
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
    # `cand_store` can hold the same body under two sha1 values with identical recipe/pct
    # (re-saved). Dedupe by sha1 and keep the newest so a lane is not shown duplicates and
    # asked to choose between identical rows.
    newest: dict[str, dict] = {}
    for row in rows:
        prev = newest.get(row["sha1"])
        if prev is None or (row.get("ts") or 0) > (prev.get("ts") or 0):
            newest[row["sha1"]] = row
    rows = list(newest.values())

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
    """Asm blocks with line numbers and whether provenance says the developers wrote them."""
    try:
        from asm_provenance import gate_text  # noqa: PLC0415 - one gate, every path
    except Exception:  # noqa: BLE001
        return {"asm_block": False, "blocks": [], "note": "asm_provenance unavailable"}
    try:
        gate = gate_text(unit, text)
    except Exception:  # noqa: BLE001
        return {"asm_block": False, "blocks": [], "note": "provenance check failed"}
    blocks = [{"name": b["name"], "line": b["line"], "proven": b["proven"],
               "reasons": b["reasons"]} for b in gate["blocks"]]
    return {"asm_block": bool(blocks), "blocks": blocks,
            # None (not True) when there is no block: "proven" read as "asm is fine here" on
            # units whose original was plainly C would be the same mistake in a new spelling.
            "proven": (all(b["proven"] for b in blocks) if blocks else None),
            "proven_means": ("these blocks are the original authors' assembly by at least one "
                             "independent evidence category (assembled object, assembler-only "
                             "instruction, shipped SDK/MSL source, or a vendor-asm tail); the "
                             "allow-list is a record, not the test")}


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
        kits.append({"src": path, "sha1": row["sha1"],
                     # Label the measure: `pct` here is POSITIONAL (fixed-offset) and a lane
                     # read 86.76 as "the stored body is worse than the brief's 89.71 seq".
                     "pct": row.get("pct"), "positional_pct": row.get("pct"),
                     "pct_kind": "positional (not seq_exact)",
                     "seq_exact": row.get("seq_exact"),
                     "folded_exact": row.get("folded_exact"),
                     "compiler": row.get("compiler"), "flags": row.get("flags"),
                     "ts": row.get("ts")})
    # cand_store rows carry no aligned measurement at all (pct 1.9 positional on the bodies
    # above), while lane_brief ranks by (size_equal, folded_exact, seq_exact) from the reuse
    # index - so the two tools named different baselines (lane241 #728). Take the SAME recorded
    # best the brief uses and make it bodies[0], materialised so its path exists.
    try:
        import hashlib as _hl  # noqa: PLC0415
        import reuse as _reuse  # noqa: PLC0415
        _info = _reuse.unit(full)
        _b = _info.get("best_measured_recipe") or {}
        _text = _b.get("src")
        _folded = _b.get("folded_exact")
        if _text and _folded is not None:
            _sha = _b.get("sha1") or _hl.sha1(_text.encode("utf-8", "replace")).hexdigest()
            _dir = M.WORK / "kit" / "kit" / name
            _dir.mkdir(parents=True, exist_ok=True)
            _p = _dir / f"{_sha[:10]}.c"
            if not _p.is_file() or _p.read_text(errors="replace") != _text:
                _p.write_text(_text)
            _rel = str(_p.relative_to(paths.ROOT))
            kits = [k for k in kits if k.get("src") != _rel]
            kits.insert(0, {"src": _rel, "sha1": _sha, "pct": _b.get("pct"),
                            "positional_pct": _b.get("pct"),
                            "pct_kind": "recorded best (lane_brief's start_from)",
                            "seq_exact": _b.get("seq_exact"), "folded_exact": _folded,
                            "size_equal": _b.get("size_equal"),
                            "compiler": _b.get("compiler"), "flags": _b.get("flags"),
                            "ts": _b.get("ts"), "source": "reuse_index"})
    except Exception:  # noqa: BLE001 - the recorded best is advisory
        pass
    # A lane is handed `lane_brief.start_from` as its non-regression baseline, so close_kit must
    # name the SAME body. The brief caches its answer; read that (cheap, no compile) and make its
    # start_from bodies[0] when the file exists. Different stores ranked these differently and a
    # lane could not tell which body it must not regress (lane241 #728).
    try:
        import json as _json  # noqa: PLC0415
        _cache = paths.ROOT / "scratch" / "cache" / "lane_brief" / (full.replace(":", "_") + ".json")
        if not _cache.is_file():
            _cache = (paths.ROOT / "scratch" / "cache" / "lane_brief"
                      / (full.replace(":", "__") + ".json"))
        if _cache.is_file():
            _sf = ((_json.loads(_cache.read_text()).get("brief") or {}).get("start_from") or {})
            _src = _sf.get("src")
            if _src and (paths.ROOT / _src).is_file():
                kits = [k for k in kits if k.get("src") != _src]
                kits.insert(0, {"src": _src, "sha1": _sf.get("factory_wave") or "",
                                "pct": None, "positional_pct": None,
                                "pct_kind": "lane_brief start_from (live baseline)",
                                "seq_exact": _sf.get("seq_exact"),
                                "folded_exact": _sf.get("folded_exact"),
                                "size_equal": _sf.get("size_equal"),
                                "compiler": _sf.get("compiler"), "flags": _sf.get("flags"),
                                "ts": None, "source": "lane_brief"})
    except Exception:  # noqa: BLE001 - agreement with the brief is best-effort
        pass
    # The factory may already hold a better body than cand_store does; surface it rather than
    # telling a lane to start from the pct-worst stored file (lane14 chased a "better stored
    # body" that did not exist while the frontier body sat in `candidate`).
    frontier = None
    try:
        import sqlite3 as _sq  # noqa: PLC0415
        con = _sq.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=60)
        row = con.execute(
            "SELECT wave, path, seq_exact, folded_exact, residual_class, next_lever FROM "
            "candidate WHERE unit=? ORDER BY size_equal DESC, folded_exact DESC, ts DESC "
            "LIMIT 1", (full,)).fetchone()
        con.close()
        if row and row[1]:
            # A factory row records the measurement that produced it, not that the file still
            # compiles: a stale/goto body was handed to a lane as the thing to start from and
            # did not build at all (defect #121). Say which it is - `measured` means a row
            # exists, `verified_here` means the file was path-checked only.
            _p = paths.ROOT / row[1]
            frontier = {"wave": row[0], "src": row[1], "seq_exact": row[2],
                        "folded_exact": row[3], "residual_class": row[4],
                        "next_lever": row[5],
                        "file_present": _p.is_file(),
                        **({"note": "this row records a past measurement; compile it before "
                                    "trusting the score"} if not _p.is_file()
                           else {"note": "stored factory body: re-measure with the registered "
                                         "recipe before editing"})}
            for k in kits:
                if k["src"] == row[1]:
                    frontier = None      # already the first stored body
                    break
            if frontier is not None and not frontier["file_present"]:
                # A factory frontier row records a past measurement; its file can be gone
                # (scratch/cand waves are pruned). Advertising that path made body_report /
                # post_chain fail with "source does not exist" on the FIRST call a lane makes
                # (lane225 #679). Keep the row for its numbers, but say which path to use.
                frontier["usable_src"] = kits[0]["src"] if kits else None
                frontier["note"] = ("this row records a past measurement and its file is GONE; "
                                    "start from `usable_src` (the best stored body)")
    except Exception:  # noqa: BLE001 - the frontier is advisory
        frontier = None
    if frontier and frontier.get("file_present", True):
        # The frontier is only the STARTING body when it actually beats the stored bodies on
        # the shared objective; otherwise it is information, and inserting it made close_kit
        # and lane_brief name different baselines (lane241 #728).
        _best_stored = max((k.get("folded_exact") if k.get("folded_exact") is not None
                            else (k.get("seq_exact") if k.get("seq_exact") is not None else -1))
                           for k in kits) if kits else -1
        _f_folded = (frontier.get("folded_exact") if frontier.get("folded_exact") is not None
                     else (frontier.get("seq_exact") if frontier.get("seq_exact") is not None
                           else -1))
        if _f_folded < _best_stored:
            frontier["below_best_stored"] = True
            frontier["note"] = ("a stored body measures better (folded " + str(_best_stored)
                                + " vs " + str(_f_folded) + "): start from bodies[0], not "
                                "from this row - lane_brief's start_from names the same body")
            frontier = None
    if frontier and frontier.get("file_present", True):
        kits.insert(0, {"src": frontier["src"], "sha1": "",
                        "pct": None, "positional_pct": None,
                        "pct_kind": "factory frontier row (see seq_exact)",
                        "seq_exact": frontier.get("seq_exact"),
                        "folded_exact": frontier.get("folded_exact"),
                        "compiler": None, "flags": None, "ts": None,
                        "source": "candidate", "wave": frontier.get("wave")})
    # PRINT what is MEASURED: prepare_candidate applies the install path's exceptions rule, so
    # the printed flags go through the same rule (2026-11-18: main:fn_801D9EB4 printed `-O4,p`
    # and measured `-O4,p -Cpp_exceptions off`).
    if flags:
        try:
            import match as _M  # noqa: PLC0415
            _mod, _nm = full.split(":", 1)
            flags = L.install_exceptions_flags(flags, _M.unit_paths(_mod, _nm)["retail"])
        except Exception:  # noqa: BLE001 - the printed recipe falls back to the raw one
            pass
    kit = {"unit": full, "status": (resolved["row"] or {}).get("status"),
           "text_size": (resolved["row"] or {}).get("text_size"),
           "recipe": {"compiler": compiler, "flags": flags, "post": post},
           "bodies": kits, "frontier": frontier,
           "measured": None, "arm": None, "installable": False,
           "not_installable": []}
    if kits and measure:
        # kits[0] is the FRONTIER row when one exists, but the lane's own best stored body can
        # be better (lane44: measured 51 words / 6.25% from the frontier while its stored body
        # was 49 words / 95.92%). Rank by the tuple the kits actually carry, then fall back to
        # the stored order (cand_store returns pct-descending).
        def _kit_rank(k):
            # ONE objective, shared with lane_brief: a body with an ALIGNED measurement first,
            # then size_equal, then folded_exact, then seq_exact, then positional pct. Ranking
            # on seq/pct alone put a factory row measured at folded 56 ahead of a stored body
            # at 63.52 and the two tools named DIFFERENT baselines for the same unit, so a lane
            # could not know what it must not regress (lane241 #728).
            measured = 1 if k.get("folded_exact") is not None else 0
            size_eq = 1 if (k.get("size_equal") or k.get("size", {}) or {}) in (True, 1) else 0
            return (measured, size_eq,
                    k.get("folded_exact") if k.get("folded_exact") is not None else -1,
                    k.get("seq_exact") if k.get("seq_exact") is not None else -1,
                    k.get("pct") or -1)
        best = max(kits, key=_kit_rank)["src"]
        import body_report as BR  # noqa: PLC0415
        import unit_sections as US  # noqa: PLC0415
        try:
            # Pass the recipe this kit PRINTS. `None, None` re-resolved it, and a lane that
            # compared `measured` with a body_sweep under the printed recipe got two answers
            # (the body's stored recipe differed from the unit's registered one). The
            # effective compiler/flags are reported with the tuple so the pair is provable.
            out = L.prepare_candidate(full, best, compiler or None, flags or None, post)
        except Exception as exc:  # noqa: BLE001 - a body that cannot be measured is data
            out = {"built": False, "error": f"{type(exc).__name__}: {exc}"}
        if out.get("built"):
            from pathlib import Path as _P  # noqa: PLC0415
            m = BR.metrics(_P(out["obj"]), _P(out["retail"]))
            # The verdict is the INSTALL predicate, not "size and sequence agree". Testing
            # only those two told 14 of 16 open units with a stored exact body that they were
            # "installable as-is" while relocations, the symbol table, an extra extab or an
            # asm transcription all disagreed with retail.
            ok, reasons = US.verdict(full, best, out, post)
            kit["measured"] = {
                "size": m["size"], "size_equal": m["size_equal"],
                "seq_exact": m["seq_exact"], "folded_exact": m["folded_exact"],
                "multiset_equal": m["multiset_equal"],
                "first_structural": m["first_structural"],
                "positional_pct": (out.get("score") or {}).get("pct"),
                "reloc_equal": (out.get("score") or {}).get("reloc_equal"),
                "opcode_bag": dict(list((m.get("opcode_bag") or {}).items())[:8]),
                "opcode_bag_retail_only": dict(
                    list((m.get("opcode_bag_retail_only") or {}).items())[:8]),
                "recipe": {"compiler": out.get("compiler"), "flags": out.get("flags"),
                           "post": post},
                "source": str(best),
            }
            kit["installable"] = bool(ok)
            kit["not_installable"] = reasons[:6]
            text = ""
            try:
                text = (paths.ROOT / best).read_text(errors="replace")
            except OSError:
                pass
            if text:
                kit["arm"] = _asm_info(text, full)
        else:
            kit["measured"] = {"error": (out.get("error") or "")[-400:]}
            kit["not_installable"] = ["the best stored body does not compile"]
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
    if kit.get("installable"):
        step = "installable as-is: hand it to the orchestrator (a lane never installs)"
    elif m.get("error"):
        step = "the best stored body does not compile; read the error, then the findings"
    elif not kits:
        step = "no stored body: this is a cold lift; family_lookup for a sibling shape"
    else:
        first = (m.get("first_structural") or {})
        step = (f"start from {kits[0]['src']}; not installable "
                f"({'; '.join(kit.get('not_installable') or [])[:140]})"
                f"; first structural word "
                f"{first.get('off')} R {first.get('retail')} C {first.get('cand')}; "
                f"classes via diff_report, fixers via post_chain")
    claim = (kit.get("claim") or {})
    if claim.get("lane") and claim.get("lane") != lane:
        kit["claim_warning"] = (f"this unit is claimed by lane {claim.get('lane')!r}, not "
                                f"{lane!r}: do not edit it for {lane} until that claim is "
                                f"released or expired")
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
    if not held and not findings:
        # `lane_finish {"lane":"x"}` used to return ok with a manifest descriptor for a lane
        # that never existed, minting phantom state. Refuse an unknown lane.
        return {"ok": False, "error": (f"lane {lane!r} holds no units and this call has no "
                                       f"findings: not a claimed lane")}

    def _fkey(f: dict) -> str | None:
        # A finding may name `unit` bare with `module` beside it; the held units are keyed
        # module:name. Joining is documented, so join instead of demanding the prefix.
        u = (f.get("unit") or "").strip()
        if not u:
            return None
        if ":" not in u and f.get("module"):
            return f"{f['module']}:{u}"
        return u

    noted = {_fkey(f) for f in findings if f.get("claim")}
    unnoted = [u for u in held if u not in noted]
    # Persist the supplied rows BEFORE the gate. Refusing the batch used to DISCARD every finding
    # in it, so an incremental caller lost the rows it had already written and had to resend them
    # (lane243 #734). The gate still refuses and still names the units that are missing.
    saved_before_refusal = 0
    if held and unnoted and not force:
        for _f in findings:
            _claim = (_f.get("claim") or "").strip()
            if not _claim:
                continue
            try:
                DBH.finding_add(claim=_claim, topic=_f.get("topic") or (wave or lane),
                                evidence=_f.get("evidence") or "",
                                confidence=_f.get("confidence") or "medium",
                                unit=_f.get("unit"), module=_f.get("module"),
                                klass=_f.get("klass") or "general",
                                offset=_f.get("offset"), recipe=_f.get("recipe"),
                                wave=wave or lane, author=lane)
                saved_before_refusal += 1
            except Exception:  # noqa: BLE001 - a broken row must not hide the gate
                pass
    if held and unnoted and not force:
        # One row must not clear the gate for five units: that is how a parked unit gets
        # released with no blocker, which is the state that made four units be re-diagnosed
        # by three or four lanes each.
        return {"ok": False, "held": held, "without_finding": unnoted,
                "findings_saved": saved_before_refusal,
                "findings_saved_means": ("the rows you sent WERE recorded (they are not lost); "
                                        "only the units listed in without_finding still need "
                                        "one"),
                "error": ("refusing to finish: these held units have no finding: "
                          + ", ".join(unnoted) + ". Pass findings=[{unit, klass, claim, "
                          "evidence, confidence}] with one row per held unit (klass is the "
                          "blocker class, claim the one-sentence result, evidence the measured "
                          "tuple/command), then call again. force=true only if a unit genuinely "
                          "needs no note."),
                "manifest": _manifest_info(lane)}
    # A lane's manifest row that did NOT verify still carries the best body it produced. The
    # next lane used to reconstruct from a stale brief body because nothing stored it
    # (big6/big7 handoffs lived only in scratch/work). Persist every manifest row's source.
    try:
        import cand_store  # noqa: PLC0415
        import json as _json  # noqa: PLC0415
        from pathlib import Path as _P  # noqa: PLC0415
        man = paths.ROOT / "scratch" / "work" / f"w_{lane}" / "manifest.json"
        if man.is_file():
            for row in _json.loads(man.read_text()):
                if not isinstance(row, dict) or not row.get("src"):
                    continue
                src = _P(row["src"])
                if not src.is_absolute():
                    src = paths.ROOT / src
                if not src.is_file():
                    continue
                # A TU-join row names its TU with `cluster` (or `units`+`name`) and has no
                # `unit` key: `row["unit"]` raised KeyError, and the handler's own except
                # referenced an unimported `sys`, so the whole finish call died with
                # `NameError: sys` and silently discarded that lane's findings and release
                # (defects #979/#986/#989 - three join lanes lost a finish call each).
                unit = (row.get("unit") or row.get("cluster")
                        or (row.get("units") or [None])[0])
                if not unit:
                    continue
                cand_store.save(unit, src, row.get("compiler") or "",
                                row.get("flags"), float(row.get("pct") or 0.0),
                                module=(row.get("module") or None))
    except Exception as exc:  # noqa: BLE001 - persistence must not block the finish
        import sys as _sys  # noqa: PLC0415 - local: kit.py has no module-level sys
        print(f"lane_finish: manifest bodies not stored ({exc})", file=_sys.stderr)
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
    # Did the factory lift a better body for a held unit AFTER the lane claimed it? A lane
    # pulls its starting body once, and the factory keeps sweeping the same units; without
    # this number nobody can tell whether the re-pull rule is being followed or whether it
    # would even have helped. Measured, not asserted.
    factory_since_claim = _factory_since_claim(lane, held)
    rederived = _rederived_bodies(lane, held, findings)
    released = PF.lane_release(lane=lane) if release else {"released": 0}
    after = PF.lane_status(lane)
    return {"ok": True, "lane": lane, "findings_recorded": recorded,
            "released": released.get("released", 0),
            "still_held": [u.get("unit") for u in after.get("units", [])],
            "manifest": _manifest_info(lane),
            "factory_since_claim": factory_since_claim,
            "rederived_without_note": rederived,
            **({"rederived_note": (
                "these units carry a body that is NOT the factory's best stored body and no "
                "finding says why it was re-derived: the factory exists to lift code so a lane "
                "does not rewrite it - edit its body, or record rederived_reason=<why>")}
               if rederived else {}),
            **({"factory_since_claim_note": (
                f"{len(factory_since_claim)} held unit(s) had a BETTER body lifted by the "
                f"factory after this lane claimed them - check the lane used the newest body "
                f"(lane_brief since_ts) before releasing")} if factory_since_claim else {}),
            "pending_notices": _pending_notices(lane)}


def _rederived_bodies(lane: str, held: list[str], findings: list[dict]) -> list[dict]:
    """Held units whose manifest body is not the factory's best stored body, with no note.

    Advisory, not a gate: a lane may legitimately write its own body (the factory's best is a
    dead end for that unit), but then the finding should say so. This is the measurement that
    tells us whether lanes are building on the factory's lifts at all.
    """
    import hashlib  # noqa: PLC0415
    import json as _json  # noqa: PLC0415
    from pathlib import Path as _P  # noqa: PLC0415

    man = paths.ROOT / "scratch" / "work" / f"w_{lane}" / "manifest.json"
    try:
        rows = _json.loads(man.read_text())
    except (OSError, ValueError):
        return []
    if isinstance(rows, dict):
        rows = rows.get("units") or rows.get("closed") or []
    noted = {(f.get("unit") or "").strip() for f in findings
             if (f.get("rederived_reason") or "").strip()
             or "rederive" in (f.get("claim") or "").lower()}
    out = []
    con = sqlite3.connect(DB, timeout=120)
    con.execute("PRAGMA busy_timeout=60000")
    try:
        for row in rows:
            if not isinstance(row, dict) or not row.get("src"):
                continue
            unit = (row.get("unit") or "").strip()
            if ":" not in unit:
                unit = f"{row.get('module') or 'main'}:{unit}"
            if unit not in held or unit in noted:
                continue
            path = _P(row["src"])
            if not path.is_absolute():
                path = paths.ROOT / path
            try:
                lane_sha = hashlib.sha1(path.read_bytes()).hexdigest()
            except OSError:
                continue
            best = con.execute("SELECT sha1 FROM w_cand_src WHERE unit=? ORDER BY ts DESC "
                               "LIMIT 1", (unit,)).fetchone()
            if best and best[0] and best[0] != lane_sha:
                out.append({"unit": unit, "lane_src": str(row["src"]),
                            "factory_best_sha1": best[0]})
    except sqlite3.Error:
        return []
    finally:
        con.close()
    return out


def _factory_since_claim(lane: str, held: list[str]) -> list[dict]:
    """Per held unit: factory's best folded_exact before vs after the lane's claim."""
    if not held:
        return []
    con = sqlite3.connect(DB, timeout=120)
    con.execute("PRAGMA busy_timeout=60000")
    try:
        out = []
        for unit in held:
            row = con.execute("SELECT MIN(ts) FROM lane_claim WHERE lane=? AND unit=?",
                              (lane, unit)).fetchone()
            claimed = row[0] if row and row[0] else None
            if not claimed:
                continue
            before = con.execute("SELECT MAX(folded_exact) FROM candidate "
                                 "WHERE unit=? AND ts < ?", (unit, claimed)).fetchone()[0]
            after_row = con.execute("SELECT MAX(folded_exact), COUNT(*) FROM candidate "
                                    "WHERE unit=? AND ts >= ?", (unit, claimed)).fetchone()
            after = after_row[0] if after_row else None
            if after is None:
                continue
            if (before is None and after is not None) or (
                    before is not None and after is not None and after > before + 0.01):
                out.append({"unit": unit, "best_before_claim": before,
                            "best_after_claim": after,
                            "candidate_rows_after": after_row[1]})
        return out
    except sqlite3.Error:
        return []
    finally:
        con.close()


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

        def _count(d) -> int:
            """Rows in a lane manifest: a list, or a dict with rows/units/closed.

            The old expression only looked at `units`, so a manifest carrying `rows: [...5...]`
            reported `rows: 1` next to `manifest_lint rows: 5` - which would have read as "only
            one installable row" and silently dropped four (lane199 #605).
            """
            if isinstance(d, list):
                return len(d)
            for k in ("rows", "units", "closed"):
                v = d.get(k)
                if isinstance(v, list):
                    return len(v)
                if isinstance(v, dict):
                    return len(v)
            return 1

        out["rows" if key == "manifest" else "clean_rows"] = _count(data)
    if out["clean"] is None and out["manifest"]:
        # Most lanes write only manifest.json (and several write an object with a `closed`
        # array). Reporting `clean: null, clean_rows: 0` after a successful finish read as
        # "the manifest is dirty" when manifest_lint on the same file said ok:true. Say which
        # file the count came from instead of leaving a zero.
        out["clean"] = out["manifest"]
        out["clean_rows"] = out["rows"]
        out["clean_note"] = ("manifest.clean.json absent; counts are from manifest.json "
                             "(call manifest_lint to check it)")
    return out


def _pending_notices(lane: str) -> int:
    con = sqlite3.connect(DB, timeout=120)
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
    con = sqlite3.connect(DB, timeout=120)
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
                        if info.get("asm_block") and not info.get("proven")
                        else ("asm block with provenance - installable when byte-exact"
                              if info.get("asm_block") else "no asm block"))}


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
