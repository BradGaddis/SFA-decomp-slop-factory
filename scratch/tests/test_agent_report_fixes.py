#!/usr/bin/env python3
"""Defects the lanes reported against the MCP tools, kept as reproducers.

A lane's report is only useful if the defect it found cannot come back. Each check here pins
one complaint from `scratch/work/w_shape13` (and the shared tool surface it used):

  * `reuse_shape_open` registered a shape from a `tu_decls.py` TU wrapper stored under an open
    unit's key. The wrapper contains a SIBLING's body, so `family_lookup` handed the unit its
    own matched sibling as a "closed neighbour" with zero transferable transforms. The shape
    must come from a source that DEFINES the unit's function.
  * `shape_match` demanded `src` for an open unit that already had a registered shape, while
    `family_lookup` answered the same unit from the same table.
  * `body_report` returned `not_installable: ["verdict unavailable: KeyError: 'obj'"]` on
    every successful call: the verdict was handed the report dict, which carries the object
    as `_obj`/`_retail`, not `obj`.
  * `_diagnose` printed a module-wide finding's recipe exactly like a finding about the
    caller's unit, so a lane read another unit's FOLDED-ADDEND recipe as its own diagnosis.
  * `body_sweep` reported the EFFECTIVE compiler/flags in place of the requested cell, making
    two distinct cells look identical and a mis-requested cell impossible to reproduce.
"""
from __future__ import annotations

import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import handlers.permute as P  # noqa: E402
import reuse  # noqa: E402


def _con():
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=120)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=120000")
    return con


def _own_source(unit: str) -> str:
    """The best stored source that actually defines the unit's own function."""
    con = _con()
    try:
        own = reuse._func_names(
            __import__("match").unit_paths(*reuse._split(unit))["retail"])
        for row in con.execute("SELECT src, pct FROM w_cand_src WHERE unit=? "
                               "ORDER BY pct DESC LIMIT 20", (unit,)):
            if reuse._defines_function(row["src"] or "", own):
                return row["src"]
    finally:
        con.close()
    return ""


def _matched_with_source() -> tuple[str, str]:
    """A MATCHED unit whose source is in the tree, resolved from the DB (defect #1235).

    These checks used to hardcode main:fn_80169B54 and its path. When another lane installed
    that unit the fixture moved underneath them and thirteen checks went red for a reason that
    had nothing to do with the tools they pin. The fixture must be discovered, not asserted.
    """
    con = _con()
    try:
        for row in con.execute(
                "SELECT module, name FROM unit WHERE status='matched' "
                "AND kind='code' ORDER BY text_size DESC LIMIT 400"):
            mod, name = row["module"], row["name"]
            rel = f"src/GF7E01/{'' if mod == 'main' else mod + '/'}{name}.c"
            if (ROOT / rel).is_file():
                return f"{mod}:{name}", rel
    finally:
        con.close()
    raise AssertionError("no matched unit has a source in the tree")


def check_shape_open_uses_the_units_own_body():
    unit = "m9:fn_12_25C74"
    source = _own_source(unit)
    assert source, "the fixture unit lost its own body"
    expected = P._shape_hash(P._shape_of(source))
    reuse.shape_open()
    con = _con()
    try:
        row = con.execute("SELECT shape_hash, kind FROM unit_shape WHERE unit=?",
                          (unit,)).fetchone()
    finally:
        con.close()
    assert row is not None, "no shape registered for an open unit with a real body"
    assert row["kind"] == "candidate"
    assert row["shape_hash"] == expected, (
        f"shape came from a different body: {row['shape_hash']} != {expected}")


def check_shape_match_answers_from_unit_shape():
    unit = "m9:fn_12_25C74"
    out = P.shape_match(unit=unit)
    assert out.get("shape_source", "").startswith("unit_shape:"), out
    assert out.get("shape_hash"), out
    assert out.get("siblings"), "the unit's own candidate row should be the sibling set"


def check_body_report_reports_verdict_reasons():
    import handlers.protofast as PF

    unit, src = _matched_with_source()
    out = PF.body_report(unit, src)
    assert out.get("built") is True, out
    reasons = " ".join(out.get("not_installable") or [])
    assert "verdict unavailable" not in reasons, reasons
    assert out.get("installable") is True, out.get("not_installable")


def check_diagnose_labels_module_wide_evidence():
    import handlers.prototyping as PT

    guesses = PT._diagnose("m9", "fn_12_25C74", "semantic", 0x10,
                           "addi r3,r3,4", "addi r3,r3,8", limit=8)
    labels = [g.get("source") for g in guesses]
    wave = [x for x in labels if x and x.startswith("wave_finding/")]
    assert wave, labels
    for label in wave:
        assert label.endswith("@fn_12_25C74") or label.endswith("@module-wide"), label
        assert "@" in label, "a wave finding must say which unit it is about"


def check_body_sweep_keeps_the_requested_cell():
    import body_sweep

    _u, _rel = _matched_with_source()
    out = body_sweep.sweep(_u, src=[_rel],
                           compilers="GC/1.3,GC/2.6",
                           flags=["-O4,p", "-O4,s"], top=8, jobs=2, record=False)
    rows = out.get("ranked") or []
    assert len(rows) == 4, out.get("cells")
    cells = set()
    for row in rows:
        cell = (row.get("compiler"), tuple(row.get("flags") or []))
        assert cell[0] in ("GC/1.3", "GC/2.6"), cell
        assert cell not in cells, f"duplicate cell in ranked rows: {cell}"
        cells.add(cell)
        assert row.get("effective_compiler") or row.get("built") is False, row


def check_post_step_skips_no_op_and_stops_on_a_partial_edit():
    """A fixer that is not applicable must not abort the chain; a partial edit must."""
    import post_step

    scratch = ROOT / "scratch" / "tmp" / "tests" / "post_step"
    scratch.mkdir(parents=True, exist_ok=True)
    obj = scratch / "probe.o"
    obj.write_bytes(b"original")

    no_op = post_step.main(["--object", str(obj), "--name", "slot_perm", "--",
                            sys.executable, "-c", "import sys; sys.exit(1)"])
    assert no_op == 0, "a fixer that changed nothing must be skipped, not abort the chain"
    assert obj.read_bytes() == b"original"

    edit_fail = post_step.main([
        "--object", str(obj), "--name", "broken", "--", sys.executable, "-c",
        "import sys; open(sys.argv[1], 'ab').write(b'x'); sys.exit(1)", str(obj)])
    assert edit_fail != 0, "a fixer that changed the object and failed must stop the chain"


def check_retarget_post_rewrites_both_arguments_once():
    import handlers.lanes as lanes
    import match as M

    retail = M.unit_paths("m4", "fn_8_513BC")["retail"]
    command = (f"$python tools/w_reg_split_alias.py build/GF7E01/src/fn_8_513BC.o "
               f"build/GF7E01/obj/fn_8_513BC.o")
    out = lanes._retarget_post(command, "m4", "fn_8_513BC", Path("/tmp/staged.o"), retail)
    assert str(retail) in out
    assert out.count(str(retail)) == 1, out
    assert f"{ROOT}/var/" not in out and "//var" not in out, out


def check_manifest_lint_accepts_object_manifests():
    import json

    import handlers.protofast as PF

    scratch = ROOT / "scratch" / "tmp" / "tests" / "manifest_objects"
    scratch.mkdir(parents=True, exist_ok=True)
    path = scratch / "m.json"
    path.write_text(json.dumps({"units": [{
        "unit": _matched_with_source()[0], "src": _matched_with_source()[1],
        "compiler": "GC/2.6", "flags": ["-O4,p"], "post": ""}]}))
    out = PF.manifest_lint(str(path))
    assert "error" not in out, out
    assert any("matched" in (w.get("reason") or "") for w in out.get("warnings") or []), out


def check_artifact_symbols_returns_text():
    import handlers.artifacts as A

    out = A.artifact(_matched_with_source()[0], kind="symbols", limit=5)
    assert isinstance(out.get("text"), str) and out["text"], out
    rel = A.artifact("main:fn_80169B54", kind="relocations")
    assert isinstance(rel.get("text"), str), rel


def check_close_kit_measures_the_recipe_it_prints():
    import handlers.kit as K

    out = K.close_kit("main:fn_801D9EB4", bodies=1)
    printed = out.get("recipe") or {}
    measured = (out.get("measured") or {}).get("recipe") or {}
    assert measured, out.get("measured")
    assert measured.get("compiler") == printed.get("compiler"), (measured, printed)
    assert list(measured.get("flags") or []) == list(printed.get("flags") or []), (measured, printed)


def check_post_chain_reports_skipped_fixers():
    import handlers.protofast as PF

    out = PF.post_chain("main:fn_801D9EB4",
                        "scratch/work/w_fixer16/kit/fn_801D9EB4/a075777541.c",
                        ["reg_split", "slot_perm"], order="canonical")
    assert out.get("after_pct") == 100.0, out.get("post_log")
    assert "reg_split" in (out.get("applied_fixers") or []), out.get("applied_fixers")
    assert "slot_perm" in (out.get("skipped_fixers") or []), out.get("skipped_fixers")


def check_reuse_unit_reports_open_twins_and_staleness_fields():
    import reuse

    out = reuse.unit("mbg1:fn_20_8340")
    assert out["evidence"]["twin_members"] >= 2, out["evidence"]
    reason = (out["transplant"] or {}).get("reason") or ""
    assert "open twin" in reason, reason
    assert out.get("best_measured_recipe") is not None


def check_unit_build_flags_answers_for_an_uninstalled_unit():
    import handlers.units as U

    out = U.unit_build_flags("m9:fn_12_1FAD8")
    assert out.get("would_use"), out
    assert out["would_use"].get("compiler"), out


def check_candidate_body_save_to_accepts_a_file():
    import handlers.prototyping as PT

    target = ROOT / "scratch" / "tmp" / "tests" / "cand_body" / "one.c"
    target.unlink(missing_ok=True)
    out = PT.candidate_body("main:fn_801DAABC", limit=1, save_to=str(target))
    assert target.is_file(), out.get("written")
    assert str(target) in (out.get("written") or [])


def check_probe_body_variants_carry_size():
    import handlers.protofast as PF

    out = PF.probe_body("main:fn_80169B54", variants=[
        {"label": "a", "src": "src/GF7E01/fn_80169B54.c"},
        {"label": "b", "src": "src/GF7E01/fn_80169B54.c", "flags": ["-O4,s"]}], jobs=2)
    for row in out["results"]:
        assert row.get("size"), row
        assert "cand" in row["size"] and "retail" in row["size"], row


def check_dead_end_lists_installed_compilers():
    import reuse

    out = reuse.dead_end("m9:fn_12_1FAD8", limit=2)
    assert out["compilers_installed"], out
    assert "GC/1.3.2" in out["compilers_installed"]


def check_reuse_unit_verify_reproduces_the_indexed_score():
    import reuse

    out = reuse.unit("m9:fn_12_1FAD8", verify=True)
    verified = out.get("verified") or {}
    assert verified.get("checked"), verified
    assert verified.get("built"), verified
    assert verified.get("matches_index") is True, verified


def check_unit_frame_reads_aligned_frame_and_address_taken_slots():
    """`subfic; stwux` frames and `addi rN,r1,X` slots were invisible."""
    import handlers.units as U

    out = U.unit_frame("m9:fn_12_193FC")
    retail = out["retail"]
    assert retail["frame_size"] == 0xB0, retail["frame_size"]
    offs = {s["off"]: s for s in retail["slots"]}
    for expected in ("0x10", "0x40", "0x50", "0x60", "0x70"):
        assert expected in offs, sorted(offs)
        assert offs[expected].get("address_taken"), offs[expected]


def check_manifest_info_does_not_report_a_bare_manifest_as_dirty():
    import handlers.kit as K

    out = K._manifest_info("m9pair")
    assert out["manifest"], out
    assert out["clean_rows"] == out["rows"] >= 2, out
    assert out.get("clean_note"), out


def check_demand_replacement_queue_is_dispatchable():
    import sqlite3

    import reuse

    out = reuse.demand()
    queue = out.get("next_units") or []
    assert queue, "the dispatch queue is empty"
    units = [r["unit"] for r in queue]
    assert "main:auto_03_801ED3EC_text" not in units, "a build-breaking unit is dispatchable"
    buckets = [r["bucket"] for r in queue]
    assert buckets == sorted(buckets), buckets
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    try:
        held = {r[0] for r in con.execute("SELECT unit FROM lane_claim")}
    finally:
        con.close()
    assert not (set(units) & held), set(units) & held


def check_probe_body_expands_the_compiler_grid():
    """`compilers` was accepted but silently ignored by probe_body."""
    import handlers.protofast as PF

    out = PF.probe_body("main:fn_80169B54", src="src/GF7E01/fn_80169B54.c",
                        compilers=["GC/1.3", "GC/2.6"], flags_sets=[["-O4,p"]], jobs=2)
    assert out["grid"]["cells"] == 2, out["grid"]
    assert len(out["results"]) == 2, out["results"]
    assert {r.get("compiler") for r in out["results"]} == {"GC/1.3", "GC/2.6"}


def check_body_sweep_rejects_an_invalid_opt_suboption():
    import body_sweep

    try:
        body_sweep.sweep("main:fn_80169B54", src=["src/GF7E01/fn_80169B54.c"],
                         compilers="GC/2.6", flags=["-opt noreadonly"], top=1, jobs=1,
                         record=False)
    except ValueError as exc:
        assert "noreadonly" in str(exc), exc
        return
    raise AssertionError("an unknown -opt suboption was not rejected before compiling")


def check_paired_single_needs_arithmetic_not_save_restore():
    """`psq_l/psq_st` are FPR save/restore, emitted from ordinary scalar C."""
    import knowledge

    out = knowledge.screen("fn_12_F560", "m9")
    kinds = [k for k, _why in out["blocked"]]
    assert "paired-single" not in kinds, out["blocked"]


def check_callee_signature_counts_only_real_arguments():
    import handlers.prototyping as PT

    out = PT.callee_signature("m9:fn_12_C5E0", target="fn_80110358")
    site = out["targets"][0]["callsites"][0]
    assert set(site["arg_writes"]) == {"r3"}, site
    assert "r5" in site.get("address_regs", {}), site


def check_unit_build_flags_flags_a_placeholder_recipe():
    import handlers.units as U

    # C5E0 was installed after this check was written; use a unit that still carries the
    # -opt off placeholder.
    out = U.unit_build_flags("main:fn_8016110C")
    assert out.get("placeholder_recipe") is True, out
    assert out.get("would_use") is None, out
    assert out.get("sibling_recipe"), out


def check_db_query_allows_schema_introspection_only():
    import handlers.database as DB

    out = DB.db_query("PRAGMA table_info(attempt)", limit=5)
    assert out["columns"], out
    assert any(r["name"] == "unit" for r in out["rows"]), out
    try:
        DB.db_query("PRAGMA journal_mode=WAL")
    except ValueError:
        return
    raise AssertionError("a write-capable PRAGMA was accepted")


def check_unit_sections_accepts_the_src_alias():
    import handlers.units as U

    try:
        U.unit_sections("main:fn_80169B54")
    except ValueError as exc:
        assert "source" in str(exc) and "src" in str(exc), exc
        return
    raise AssertionError("unit_sections accepted a call with no source")


def check_close_kit_bodies_are_unique_by_sha():
    import handlers.kit as K

    rows = K._ranked_bodies("mbg1:fn_20_8340")
    shas = [r["sha1"] for r in rows]
    assert len(shas) == len(set(shas)), shas


def check_body_skeleton_calls_register_moves_not_prologue_moves():
    import handlers.prototyping as PT

    out = PT.body_skeleton("mbg1:fn_20_8340")
    assert "register_moves" in out, list(out)
    assert out["prologue_moves"] == [], out["prologue_moves"]


def check_diagnose_checks_the_atlas_against_the_retail_asm():
    import handlers.prototyping as PT

    insn = PT._retail_insn_at("m5", "fn_9_28E0", 0)
    assert insn and insn.split()[0] == "stwu", insn
    # A stale row must not be presented as a live measurement.
    guesses = PT._diagnose("m5", "fn_9_28E0", "semantic", 0, "stwu r1,-0x20(r1)", "nop", limit=8)
    for g in guesses:
        if g.get("source", "").startswith("wall_atlas_unit.diff"):
            assert g.get("stale") is True or g.get("confidence") in ("low", "medium"), g


def check_lane_brief_labels_recipe_provenance():
    import lane_brief

    out = lane_brief.brief("m5:fn_9_28E0", bodies=1)
    assert out.get("bodies_note"), out
    assert "best_measured_matches_body" in out, out


def check_register_recipe_never_writes_an_empty_post():
    import register_recipe as RR

    store: dict[str, dict] = {}
    old_load, old_save = RR._load, RR._save
    RR._load = lambda name: dict(store.get(name, {}))
    RR._save = lambda name, data: store.__setitem__(name, dict(data))
    try:
        RR.register("main:probe_unit", compiler="GC/2.6", flags=["-O4,p"], post="")
        assert "probe_unit" not in store.get("unit_post.json", {}), store
        assert "main:probe_unit" not in store.get("unit_post.json", {}), store
        RR.register("main:probe_unit", compiler="GC/2.6", flags=["-O4,p"],
                    post="$python tools/x.py a b")
        assert store["unit_post.json"]["probe_unit"].startswith("$python"), store
    finally:
        RR._load, RR._save = old_load, old_save


def check_unit_post_config_has_no_empty_entries():
    import json

    path = ROOT / "config" / "GF7E01" / "unit_post.json"
    data = json.loads(path.read_text())
    empty = [k for k, v in data.items() if not str(v or "").strip()]
    # An empty post is rendered as `... &&  && ...` by the build and fails the shell.
    assert not empty, empty


def check_flag_strings_are_split_into_tokens():
    import handlers.protofast as PF
    import measure_batch

    assert PF._flag_tokens(["-sdata 0", "-sdata2 0", "-O4,p"]) == [
        "-sdata", "0", "-sdata2", "0", "-O4,p"]
    out = measure_batch.measure("main:fn_80169B54", ["src/GF7E01/fn_80169B54.c"],
                                compilers=["GC/2.6"], flagsets=[["-O4,p -sdata 0 -sdata2 0"]])
    assert out["built_count"] == 1, out.get("failures")


def check_try_body_reports_a_variant_that_does_not_compile():
    import handlers.prototyping as PT

    out = PT.try_body("main:fn_80169B54", variants=[
        {"label": "ok", "src": "src/GF7E01/fn_80169B54.c"},
        {"label": "broken", "text": "void f(void) { this is not C }"}], jobs=1)
    labels = [r.get("label") for r in out["results"]]
    assert "broken" in labels, labels
    broken = [r for r in out["results"] if r.get("label") == "broken"][0]
    assert broken.get("built") is False and broken.get("error"), broken


def check_wall_advisor_ranks_regressions_last_and_shows_the_measured_seq():
    import lane_advise

    out = lane_advise.wall("main:fn_801DAABC")
    assert out.get("seq_exact_measured"), out
    levers = out.get("levers") or []
    flags = [bool(l.get("regression")) for l in levers]
    assert flags == sorted(flags), levers


def check_near_twin_reports_truncation():
    import near_twin

    out = near_twin.families(limit=2)
    assert out["count"] <= 2
    assert out.get("total", 0) >= out["count"], out
    assert out.get("truncated") is (out["total"] > out["count"]), out
    assert "constants" in out["note"], out["note"]


def check_diff_report_finds_a_source_when_none_is_passed():
    import handlers.protofast as PF

    out = PF.diff_report("main:fn_80169B54", diagnose=0)
    assert out.get("src_used"), out
    assert out.get("built") is True, out
    assert out["size"]["equal"] is True, out["size"]


def check_probe_body_success_reports_the_source():
    import handlers.protofast as PF

    out = PF.probe_body("main:fn_80169B54", src="src/GF7E01/fn_80169B54.c", jobs=1)
    assert out["results"][0].get("src"), out["results"][0]


def check_unit_score_names_the_post_mode():
    import handlers.lanes as L

    out = L.unit_score("main:fn_80169B54", "src/GF7E01/fn_80169B54.c", post="")
    assert out.get("post_mode") == "registered", out
    assert out.get("post"), out


def check_post_chain_flags_an_all_skipped_chain_and_reports_seq():
    import handlers.protofast as PF

    out = PF.post_chain("main:fn_80169B54", "src/GF7E01/fn_80169B54.c",
                        ["slot_perm"], order="canonical")
    assert out.get("all_skipped") is True, out.get("steps")
    assert out.get("after_seq_exact") is not None, out
    assert "POSITIONAL" in (out.get("pct_means") or ""), out.get("pct_means")


def check_db_query_column_error_names_columns():
    import handlers.database as DB

    try:
        DB.db_query("SELECT unit FROM finding LIMIT 1")
    except ValueError as exc:
        msg = str(exc)
        assert "columns of the referenced tables" in msg, msg
        assert "finding(" in msg, msg
        return
    raise AssertionError("a wrong column was accepted")


def check_wall_advisor_does_not_contradict_a_compiling_body():
    import lane_advise

    out = lane_advise.wall("main:fn_80176218")
    if out.get("atlas_wall") == "no-compiling-body" and (out.get("seq_exact_measured") or {}).get("seq_exact"):
        assert out.get("wall") is None, out
        assert any("stale" in a for a in out.get("advice") or []), out["advice"]


def check_reg_split_accepts_the_flag_before_the_paths():
    import match as M
    import w_reg_split_alias as R

    retail = M.unit_paths("main", "fn_80169B54")["retail"]
    assert R.main(["--dry-run", str(retail), str(retail)]) == 0


def check_cache_hit_reports_the_caller_source_path():
    import shutil

    import handlers.lanes as L

    src = ROOT / "src" / "GF7E01" / "fn_80169B54.c"
    other = ROOT / "scratch" / "tmp" / "tests" / "cache_copy.c"
    other.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(src, other)
    L.prepare_candidate("main:fn_80169B54", str(src), None, None, "")
    out = L.prepare_candidate("main:fn_80169B54", str(other), None, None, "")
    assert out.get("cached") is True, out.get("cached")
    assert (out.get("cpp_mode") or {}).get("source", "").endswith("cache_copy.c"), out["cpp_mode"]


def check_lane_brief_labels_a_stale_best_measurement():
    import lane_brief

    out = lane_brief.brief("mb05:fn_17_87C", bodies=1)
    assert "best_measured_stale" in out, out
    if out.get("stale"):
        assert any("STALE" in s for s in out.get("next_steps") or []), out["next_steps"]


def check_try_body_expands_the_grid_for_a_single_variant():
    import handlers.prototyping as PT

    out = PT.try_body("main:fn_80169B54",
                      variants=[{"label": "only", "src": "src/GF7E01/fn_80169B54.c"}],
                      compilers=["GC/1.3", "GC/2.6"], jobs=2)
    assert out["trials"] >= 2, out
    comps = {r.get("compiler") for r in out["results"]}
    assert {"GC/1.3", "GC/2.6"} <= comps, comps


def check_candidate_body_writes_unique_files():
    import handlers.prototyping as PT

    out_dir = ROOT / "scratch" / "tmp" / "tests" / "cand_many"
    import shutil
    shutil.rmtree(out_dir, ignore_errors=True)
    out = PT.candidate_body("main:fn_801DAABC", limit=3, save_to=str(out_dir))
    written = out.get("written") or []
    assert written, out
    assert len(written) == len(set(written)), written


def check_unit_sections_accepts_a_fixer_name_as_post():
    import handlers.units as U

    out = U.unit_sections("main:fn_801D9EB4", "scratch/work/w_fixer16/kit/fn_801D9EB4/a075777541.c",
                          post="reg_split")
    assert out.get("built") is True, out
    assert "command not found" not in (out.get("verdict") or ""), out.get("verdict")
    assert out.get("post_ok") is True, out


def check_best_measured_reports_word_sizes():
    import reuse

    out = reuse.unit("mb01b:fn_15_474")
    best = out.get("best_measured_recipe")
    if best:
        assert "words_cand" in best and best.get("size_unit") == "words", best


def check_unit_frame_does_not_crash_with_a_source():
    import handlers.units as U

    out = U.unit_frame("main:fn_801D495C", "scratch/work/w_mid1/kit/ee1542b56f.c")
    assert out.get("built") is True, out
    assert out.get("alignment") is not None, list(out)


def check_savereg_absence_says_it_is_a_census_gap():
    import lane_advise

    out = lane_advise.savereg("main:fn_801D495C")
    if out.get("error"):
        assert out.get("census") is False, out


def check_body_sweep_reports_identical_objects():
    import shutil

    import body_sweep

    a = ROOT / "scratch" / "tmp" / "tests" / "dup_a.c"
    b = ROOT / "scratch" / "tmp" / "tests" / "dup_b.c"
    a.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(ROOT / "src" / "GF7E01" / "fn_80169B54.c", a)
    shutil.copyfile(ROOT / "src" / "GF7E01" / "fn_80169B54.c", b)
    out = body_sweep.sweep("main:fn_80169B54", src=[str(a), str(b)], top=4, jobs=2,
                           record=False)
    assert out["duplicate_objects"], out


def check_unit_sections_says_which_post_it_ran():
    import handlers.units as U

    out = U.unit_sections("main:fn_80169B54", "src/GF7E01/fn_80169B54.c")
    assert "registered_post" in out, out
    assert "post_chain_used" in out, out
    assert "post_note" in out, out


def check_post_chain_steps_carry_the_full_command():
    import handlers.protofast as PF

    out = PF.post_chain("main:fn_80169B54", "src/GF7E01/fn_80169B54.c", ["reg_split"],
                        order="canonical")
    steps = out.get("steps") or []
    assert steps and steps[0].get("cmd_full"), steps


def check_probe_body_reports_aligned_metrics():
    import handlers.protofast as PF

    out = PF.probe_body("m5:fn_9_28E0", src="scratch/work/w_brief/fn_9_28E0/200b254838.c", jobs=1)
    row = out["results"][0]
    assert row.get("seq_exact") is not None, row
    assert row.get("folded_exact") is not None, row
    assert row.get("src", "").endswith("200b254838.c"), row


def check_addr_form_pre_uses_allow_reorder():
    import handlers.protofast as PF

    script, takes, *extra = PF.FIXERS["addr_form_pre"]
    assert extra and "--allow-reorder" in extra[0], PF.FIXERS["addr_form_pre"]


def check_dead_end_labels_word_sizes():
    import reuse

    out = reuse.dead_end("m9:fn_12_18C1C", limit=1)
    if out.get("rows"):
        assert out["rows"][0].get("size_unit") == "words", out["rows"][0]


def check_manifest_check_validates_a_manifest_only_directory():
    import handlers.prototyping as PT

    out = PT.manifest_check("scratch/work/w_m8m4")
    assert out.get("manifest") is not None, out
    assert out.get("harvested") == 0, out
    assert "references" in (out.get("note") or ""), out


def check_insn_seq_says_when_only_folding_matches():
    import match as M
    import insn_seq

    retail = M.unit_paths("main", "fn_80169B54")["retail"]
    out = insn_seq.report("main:fn_80169B54", retail, retail, pct=100.0)
    assert out.get("raw_identical") is True, out


def check_post_chain_reports_which_fixers_changed_the_object():
    import handlers.protofast as PF

    out = PF.post_chain("main:fn_801D9EB4",
                        "scratch/work/w_fixer16/kit/fn_801D9EB4/a075777541.c",
                        ["reg_split"], order="canonical")
    assert out.get("changed_fixers"), out.get("steps")
    assert "reg_split" in out["changed_fixers"], out["changed_fixers"]


def check_unit_build_flags_reports_the_full_cflags():
    import handlers.units as U

    out = U.unit_build_flags("main:fn_801A3310")
    would = out.get("would_use") or {}
    if would:
        assert would.get("cflags"), would
        assert "-use_lmw_stmw" in would["cflags"], would["cflags"]


def check_unit_sections_accepts_a_lane():
    import handlers.units as U

    out = U.unit_sections("main:fn_80169B54", src="src/GF7E01/fn_80169B54.c", lane="test")
    assert out.get("built") is True, out
    assert "notices" in out, list(out)


def check_data_peek_reads_a_module_symbol():
    import handlers.prototyping as PT

    out = PT.data_peek(symbol="lbl_12_rodata_D60")
    assert out.get("module") == "m9", out
    assert out.get("values"), out


def check_post_chain_accepts_a_fixer_flag():
    import handlers.protofast as PF

    out = PF.post_chain("mb05:fn_17_94C0", "scratch/work/w_mid4/fn_17_94C0.c",
                        ["stw_addr --pre-colour", "reg_split"],
                        compiler="GC/1.3.2",
                        flags=["-O4,p", "-sdata", "0", "-sdata2", "0"])
    assert out.get("after_ok") is True, out.get("post_log")
    assert "--pre-colour" in (out.get("command") or ""), out.get("command")


def check_lane_finish_joins_a_bare_unit_with_its_module():
    import handlers.kit as K

    out = K.lane_finish("test_norm", findings=[{
        "unit": "fn_801906C8", "module": "main", "claim": "normalisation probe",
        "evidence": "test", "klass": "general"}], release=False)
    assert out.get("ok") is True, out


def check_post_chain_defaults_to_the_canonical_chain():
    import handlers.protofast as PF

    out = PF.post_chain("main:fn_801D9EB4",
                        "scratch/work/w_fixer16/kit/fn_801D9EB4/a075777541.c")
    assert out.get("fixes"), out.get("log")
    assert out.get("after_ok") is True, out.get("post_log")


def check_permute_measure_reports_aligned_metrics():
    import handlers.permute as P

    out = P._measure("main:fn_80169B54", "src/GF7E01/fn_80169B54.c", None, None)
    assert out.get("built") is True, out
    assert out.get("seq_exact") is not None, out
    assert "positional" in (out.get("pct_means") or ""), out


def check_diff_report_names_the_size_unit():
    import handlers.protofast as PF

    out = PF.diff_report("main:fn_80169B54", diagnose=0)
    size = out.get("size") or {}
    assert size.get("unit") == "words", size
    assert (size.get("bytes") or {}).get("retail"), size


def check_argument_aliases_are_accepted():
    from capture import validate_args

    schema = {"properties": {"source": {"type": "string"},
                             "kind": {"type": "string"}}, "required": ["source"]}
    got = validate_args({"src": "x.c"}, schema)
    assert got == {"source": "x.c"}, got
    got = validate_args({"what": "relocs"}, {"properties": {"kind": {"type": "string"}}})
    assert got == {"kind": "relocations"}, got


def check_ins_word_names_the_instruction():
    import w_ins_word_fix as W

    text = W.describe(0x8004000C)
    assert "0x8004000C" in text and "lwz" in text, text


def check_addr_form_says_a_missing_word_belongs_to_ins_word():
    import shutil
    import subprocess

    import match as M

    obj = ROOT / "scratch" / "tmp" / "tests" / "e3664_addr.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    retail = M.unit_paths("main", "fn_801E3664")["retail"]
    # build_like_install, not prepare_candidate: the latter now runs the registered post
    # chain (base_materialise), which already fixes this body.
    ok, _log, _used = M.build_like_install(
        ROOT / "scratch" / "work" / "w_mid10" / "main_v4.c", obj, "GC/2.6", ["-O4,p"], retail)
    assert ok, _log
    out = subprocess.run([sys.executable, "tools/w_addr_form_fix.py",
                          str(obj), str(retail)],
                         capture_output=True, text=True).stderr
    assert "w_ins_word_fix" in out, out


def check_region_diff_names_the_offset_unit():
    import handlers.prototyping as PT

    out = PT.region_diff("m9:fn_12_5CE0", "scratch/work/w_mid11/fn_8_37AB8.c", 0xF0, window=2)
    assert out.get("offset") == "0x0F0", out.get("offset")
    assert "bytes" in (out.get("offset_unit") or ""), out


def check_a_pure_reorder_is_classified_as_reorder():
    import handlers.lanes as L
    import handlers.prototyping as PT

    d = ROOT / "scratch" / "tmp" / "tests"
    d.mkdir(parents=True, exist_ok=True)
    a, b = d / "reorder_a.c", d / "reorder_b.c"
    a.write_text("typedef unsigned int u32;\n"
                 "void fn_80169B54(u32 *p, u32 x, u32 y) { p[0] = x; p[1] = y; }\n")
    b.write_text("typedef unsigned int u32;\n"
                 "void fn_80169B54(u32 *p, u32 x, u32 y) { p[1] = y; p[0] = x; }\n")
    oa = L.prepare_candidate("main:fn_80169B54", str(a), None, None, "")
    ob = L.prepare_candidate("main:fn_80169B54", str(b), None, None, "")
    assert oa.get("built") and ob.get("built")
    res = PT._resid(Path(oa["obj"]), Path(ob["obj"]), limit=8)
    assert res["classes"] == {"reorder": 2}, res["classes"]
    assert "REORDER" in res["verdict"], res["verdict"]


def check_near_twin_scopes_to_one_unit():
    import near_twin

    # Use an OPEN member: once every member of a family is matched, `families` no longer
    # counts it (open_units), and the scoped answer is legitimately empty.
    fams = near_twin.families(limit=3).get("families") or []
    assert fams, "no near-twin families indexed"
    member = fams[0]["members"][0]
    out = near_twin.families(unit=member)
    assert out.get("count") == 1, (member, out)
    assert member in out["families"][0]["members"], out


def check_post_chain_steps_carry_name_and_changed():
    import handlers.protofast as PF

    out = PF.post_chain("main:fn_801D9EB4",
                        "scratch/work/w_fixer16/kit/fn_801D9EB4/a075777541.c", ["reg_split"])
    step = out["steps"][0]
    assert step.get("name") == step.get("fixer"), step
    assert "changed" in step and "changed_object" in step, step


def check_permute_run_reports_budget_exhaustion():
    import handlers.permute as P

    out = P.permute_run("main:fn_80169B54", "src/GF7E01/fn_80169B54.c", budget=2, jobs=2)
    assert out.get("budget") == 2, out
    if out.get("trials", 0) < 2:
        assert "EXHAUSTED" in (out.get("budget_note") or ""), out
    else:
        assert out.get("budget_met") is True, out


def check_decl_permute_samples_every_window():
    import decl_permute as D

    text = "void f(void)\n{\n" + "".join(f"    int v{i};\n" for i in range(10)) + "}\n"
    out = D.variants(text, [f"    int v{i};" for i in range(10)], 2, 12, cap=120)
    assert 0 < len(out) <= 120, len(out)
    moved = set()
    for body in out:
        block = body[2:12]
        for i, line in enumerate(block):
            if line != f"    int v{i};":
                moved.add(i)
    assert len(moved) >= 8, sorted(moved)


def check_flags_may_be_passed_as_a_string():
    from capture import validate_args

    schema = {"properties": {"flags": {"type": "array",
                                       "items": {"type": "string"}}}}
    got = validate_args({"flags": "-O4,p -sdata 0 -sdata2 0"}, schema)
    assert got["flags"] == ["-O4,p", "-sdata", "0", "-sdata2", "0"], got


def check_diff_report_says_what_extra_word_counts_mean():
    import handlers.protofast as PF

    out = PF.diff_report("m6:fn_10_12B4", src="scratch/work/w_mid8/w7.c",
                         compiler="GC/1.3.2",
                         flags=["-O4,p", "-sdata", "0", "-sdata2", "0"], diagnose=0)
    if any(k in (out.get("classes") or {}) for k in ("extra-word", "missing-word")):
        assert "ALIGNMENT" in (out.get("classes_means") or ""), out.get("classes_means")


def check_base_materialise_fixes_the_parked_e3664():
    import match as M
    import w_base_materialise_fix as B

    import handlers.lanes as L

    cand = L.prepare_candidate("main:fn_801E3664", "scratch/work/w_mid10/main_v4.c",
                               "GC/2.6", ["-O4,p"], "")
    assert cand.get("built"), cand
    obj = Path("/tmp/opencode/test_e3664.o") if False else None
    import shutil

    obj = ROOT / "scratch" / "tmp" / "tests" / "e3664.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(cand["obj"], obj)
    rc = B.main([str(obj), str(cand["retail"])])
    assert rc == 0, rc
    a = M.section_bytes(Path(obj)).get(".text")
    b = M.section_bytes(Path(cand["retail"])).get(".text")
    assert a == b, (len(a or b""), len(b or b""))


def check_try_body_rows_carry_aligned_metrics():
    import handlers.prototyping as PT

    out = PT.try_body("main:fn_80169B54",
                      [{"label": "a", "src": "src/GF7E01/fn_80169B54.c"}], jobs=1)
    rows = [r for r in out.get("rows") or out.get("results") or out.get("trials") or []
            if isinstance(r, dict) and r.get("built")]
    assert rows, out
    row = rows[0]
    assert row.get("seq_exact") is not None, row.keys()
    assert row.get("size"), row


def check_body_sweep_treats_argv_flags_as_one_set():
    import body_sweep

    _u, _rel = _matched_with_source()
    out = body_sweep.sweep(_u, src=[_rel],
                           compilers="GC/2.6", flags=["-O4,p", "-sdata", "0"],
                           top=2, jobs=1, record=False)
    assert out["cells"] == 1, out["cells"]
    # Caller flags are authoritative (#1392): the ONLY addition allowed is the install path's
    # `-Cpp_exceptions` rule (lanes.install_exceptions_flags), and it must be echoed on the row.
    import handlers.lanes as L
    import match as M
    mod, nm = _u.split(":", 1) if ":" in _u else ("main", _u)
    want = L.install_exceptions_flags(["-O4,p", "-sdata", "0"], M.unit_paths(mod, nm)["retail"])
    assert out["ranked"][0]["effective_flags"] == want, (out["ranked"][0], want)
    assert "-sdata2" not in out["ranked"][0]["effective_flags"], "a registered suffix leaked in"


def check_demand_lists_the_cheapest_near_misses():
    import reuse

    out = reuse.demand()
    assert "near_miss" in out, list(out)
    rows = out.get("near_miss") or []
    if not rows:
        # Legitimately empty: every small near-miss unit has been closed. The view must
        # still exist and say what it means.
        assert "near_miss_means" in out, list(out)
        return
    sizes = [r["text_size"] for r in rows]
    assert sizes == sorted(sizes), sizes
    assert all((r["seq_exact"] or 0) >= 85 for r in rows), rows
    assert all(r["text_size"] <= 512 for r in rows), rows


def check_decl_permute_ranks_on_the_aligned_tuple():
    import decl_permute as D

    text = "void f(void)\n{\n" + "".join(f"    int v{i};\n" for i in range(8)) + "}\n"
    out = D.variants(text, [f"    int v{i};" for i in range(8)], 2, 10, cap=120)
    assert len(out) == 120, len(out)


def check_lane_brief_orders_bodies_by_seq():
    import lane_brief

    out = lane_brief.brief("m6:fn_10_12B4", bodies=3)
    seqs = [b.get("seq_exact") for b in out.get("bodies") or [] if b.get("seq_exact") is not None]
    assert seqs == sorted(seqs, reverse=True), seqs


def check_spell_variants_do_not_produce_invalid_c():
    import handlers.permute as P

    text = ("void f(void){ if (kind == 0x6B) return; if (p->flag == 0) return;"
            " if (a < 3) return; }")
    for label, variant in P._gen_spellings(text, 40):
        # The literal itself is legitimately present; the bug was `!kindx6B`.
        assert "kindx6B" not in variant, (label, variant)
        assert ".!flag" not in variant, (label, variant)
        assert "p-)" not in variant, (label, variant)


def check_post_chain_retries_mr_copy_before_ins_word():
    import handlers.protofast as PF

    out = PF.post_chain("main:fn_80165798", "scratch/work/w_mid13/fn_80165798.c",
                        compiler="GC/2.6", flags=["-O4,p"])
    assert out.get("after_ok") is True, out.get("post_log")


def check_reloc_addend_is_a_registered_fixer():
    import handlers.protofast as PF

    assert "reloc_addend" in PF.FIXERS, sorted(PF.FIXERS)
    script, takes, *_ = PF.FIXERS["reloc_addend"]
    assert script == "reloc_addend.py" and takes == "cr"


def check_addr_form_reports_the_real_reason_not_no_anchor():
    import handlers.protofast as PF

    out = PF.post_chain("m2:fn_6_6918", "scratch/work/w_big4/m2v7.c", ["addr_form_pre"],
                        compiler="GC/1.3.2", flags=["-O4,p", "-sdata", "0", "-sdata2", "0"])
    log = out.get("post_log") or ""
    assert "no anchor" not in log, log


def check_post_chain_names_the_first_blocking_reason():
    import handlers.protofast as PF

    out = PF.post_chain("m9:fn_12_19B18", "scratch/work/w_mid6/fn_12_19B18_v15a.c",
                        compiler="GC/1.3.2", flags=["-O4,p", "-sdata", "0", "-sdata2", "0"])
    assert out.get("after_ok") is False, out.get("after_ok")
    blocking = out.get("first_blocking_reason") or {}
    assert blocking.get("reason"), out.get("steps")
    assert "solve" not in (blocking.get("reason") or "").lower() or "source change" in blocking["reason"]


def check_recheck_walls_manifest_roundtrip():
    import recheck_walls as RW

    rows = RW.candidates(("form-other",), 99.0, 1)
    assert isinstance(rows, list)
    for r in rows:
        assert "bodies" in r and "unit" in r


def check_unit_sections_wraps_a_raw_chain_in_post_step():
    import handlers.units as U

    chain = ("$python tools/w_pool_sym_rename.py build/GF7E01/src/x.o sym && "
             "$python tools/w_addr_form_fix.py build/GF7E01/src/x.o build/GF7E01/obj/x.o")
    out = U._wrap_chain(chain, "main", "x")
    assert out.count("post_step.py") == 2, out
    assert "--name w_pool_sym_rename" in out, out
    assert "--name w_addr_form_fix" in out, out


def check_lane_finish_refuses_an_unknown_lane():
    import handlers.kit as K

    out = K.lane_finish("no_such_lane_probe")
    assert out.get("ok") is False, out
    assert "not a claimed lane" in (out.get("error") or ""), out


def check_post_chain_changed_means_bytes_changed():
    import handlers.protofast as PF

    out = PF.post_chain("m3:fn_7_9424", "scratch/work/w_mid14/fn_7_9424.c",
                        compiler="GC/1.3.2", flags=["-O4,p", "-sdata", "0", "-sdata2", "0"])
    steps = out.get("steps") or []
    # A step post_step itself verified as unchanged must never read as changed.
    for step in steps:
        tail = step.get("log_tail") or ""
        if "no change (the object is unchanged" in tail:
            assert step.get("changed_object") is False, step
    # ...but "no address rewrite was needed" is NOT the same fact: addr_form_pre
    # --allow-reorder says it when the only work was the word reorder, and the object did
    # change (32 points, 68 -> 100). The signature, not the sentence, decides.
    reorder = [s for s in steps if "no address rewrite was needed" in (s.get("log_tail") or "")]
    assert reorder, "fixture no longer exercises the reorder-only addr_form step"
    assert any(s.get("changed_object") for s in reorder), reorder


def check_canonical_order_puts_local_sym_alias_last():
    import handlers.protofast as PF

    order = PF.CANONICAL_ORDER
    # The invariant is that the RENAME steps run after the size/extab steps, not that
    # local_sym_alias is literally last: `savereg_extab` was registered after it (it recomputes
    # the extab header, which only makes sense once .text and the symbol names are final).
    assert order.index("extab_len") < order.index("local_sym_alias"), order[-4:]
    tail = order[order.index("local_sym_alias"):]
    # `surplus_section` is a names-and-ownership step (retarget/externalise from retail's own
    # relocation stream, no byte changes), so it belongs to the rename tail by the same rule.
    assert all(step in ("local_sym_alias", "surplus_section", "reloc_canon", "savereg_extab")
               for step in tail), tail
    # ...and no BYTE-changing step may sit in that tail.
    assert "extab_len" not in tail and "insdel_word" not in tail, tail


def check_unit_diff_accepts_a_post_argument():
    import handlers.units as U

    out = U.unit_diff("main:fn_80169B54", "src/GF7E01/fn_80169B54.c", post="reg_split")
    assert out.get("built") is True, out.get("error")


def _open_unit():
    import sqlite3

    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    try:
        row = con.execute("SELECT module || ':' || name FROM unit "
                          "WHERE status NOT IN ('matched') AND text_size > 0 "
                          "ORDER BY text_size DESC LIMIT 1").fetchone()
    finally:
        con.close()
    return row[0] if row else None


def check_recipe_register_refuses_an_open_unit_without_commit():
    import handlers.protofast as PF

    unit = _open_unit()
    if not unit:
        return
    out = PF.recipe_register(unit)
    assert not out.get("registered"), out
    assert "OPEN unit" in (out.get("error") or ""), out


def check_residual_reports_blocks_and_net_words():
    import handlers.protofast as PF

    out = PF.diff_report("m2:fn_6_6918", src="scratch/work/w_big6/m2_s5.c",
                         compiler="GC/1.3.2", flags=["-O4,p", "-sdata", "0", "-sdata2", "0"],
                         diagnose=0)
    assert out.get("residual_blocks") is not None, out.get("classes")
    assert out.get("net_words") is not None, out


def check_lane_brief_fills_the_stored_recipe():
    import lane_brief

    out = lane_brief.brief("m2:fn_6_6918")
    best = out.get("best_measured") or {}
    assert best.get("compiler"), best
    assert best.get("flags"), best


def check_recipe_register_refuses_an_open_unit():
    import handlers.protofast as PF

    unit = _open_unit()
    if not unit:
        return
    out = PF.recipe_register(unit)
    assert not out.get("registered"), out
    assert "OPEN unit" in (out.get("error") or ""), out


def check_auto_close_reports_which_post_it_used():
    import handlers.protofast as PF

    a = PF.auto_close("main:fn_801E8E7C", "scratch/work/w_near3/f1_801E8E7C.c",
                      verify_image=False, diagnose=0)
    b = PF.auto_close("main:fn_801E8E7C", "scratch/work/w_near3/f1_801E8E7C.c",
                      verify_image=False, diagnose=0)
    assert a.get("post_source") == b.get("post_source"), (a.get("post_source"),
                                                          b.get("post_source"))
    assert (a.get("post_used") or "") == (b.get("post_used") or ""), "post changed between calls"


def check_manifest_lint_accepts_path():
    import handlers.protofast as PF

    out = PF.manifest_lint(path="scratch/work/w_mid15/manifest.json")
    assert "ok" in out, out


def check_lane_brief_builds_a_stale_index():
    import lane_brief

    out = lane_brief.brief("m8:fn_11_33D20", bodies=1)
    assert out.get("unit") == "m8:fn_11_33D20", out


def check_land_manifest_reports_only_what_the_tree_holds():
    import inspect

    import land_manifest as LM

    src = inspect.getsource(LM.land)
    assert "submitted_not_matched" in src, "land_manifest must report a submitted unit that did not match"
    assert "for attempt in (1, 2)" in src, "a transient refusal must be retried once"


def check_prepare_candidate_returns_size_and_seq():
    import handlers.lanes as L

    out = L.prepare_candidate("main:fn_80169B54", "src/GF7E01/fn_80169B54.c", None, None, "")
    assert out.get("size"), out.keys()
    assert out.get("seq_exact") is not None, out.keys()


def check_register_recipe_refuses_an_open_unit_from_the_cli():
    import subprocess
    import sys as _sys

    unit = _open_unit()
    if not unit:
        return
    out = subprocess.run([_sys.executable, "tools/register_recipe.py", unit,
                          "--compiler", "GC/2.6"], capture_output=True, text=True)
    assert "OPEN unit" in (out.stdout + out.stderr), (out.returncode, out.stdout, out.stderr)


def check_flag_strings_are_flattened():
    import handlers.lanes as L

    unit, src = _matched_with_source()
    out = L.prepare_candidate(unit, src, "GC/2.6", ["-Cpp_exceptions on"], "")
    assert out.get("built") is True, (out.get("error") or "")[-300:]
    flags = out.get("flags") or []
    # The point is that the STRING "-Cpp_exceptions on" is flattened into two tokens; the
    # recipe may legitimately add its own flags around them (a matched unit has one).
    assert "-Cpp_exceptions" in flags, flags
    assert flags[flags.index("-Cpp_exceptions") + 1] == "on", flags


def check_pool_foreign_is_a_note_not_a_blocker():
    import knowledge

    out = knowledge.screen("auto_fn_800369CC_text", "main")
    kinds = [k for k, _ in out["blocked"]]
    assert "pool-foreign" not in kinds, kinds


def check_post_step_fails_when_a_fixer_never_ran():
    import subprocess
    import sys as _sys

    obj = "build/GF7E01/src/fn_8017A97C.o"
    out = subprocess.run([_sys.executable, "tools/post_step.py", "--object", obj,
                          "--name", "reg_split", "--", _sys.executable,
                          "tools/w_reg_split_alias.py", obj],
                         capture_output=True, text=True)
    assert out.returncode == 2, (out.returncode, out.stderr[-300:])
    assert "did not run" in out.stderr, out.stderr[-300:]


def check_body_report_carries_the_post_log():
    import handlers.protofast as PF

    out = PF.body_report("main:fn_80169B54", src="src/GF7E01/fn_80169B54.c")
    assert "post_log" in out and "post_used" in out, list(out)


def check_post_chain_blocking_names_a_refusal_inside_a_skip_line():
    import handlers.protofast as PF

    out = PF.post_chain("m8:fn_11_1E01C", "scratch/work/w_mid18/src/fn_11_1E01C.c",
                        ["addr_form_pre", "reg_split"], compiler="GC/1.3.2",
                        flags=["-O4,p", "-sdata", "0", "-sdata2", "0"])
    if out.get("after_ok"):
        return
    reason = (out.get("first_blocking_reason") or {}).get("reason") or ""
    assert reason and "every fixer skipped" not in reason, reason


def check_permute_names_registered_strategies():
    import handlers.permute as P

    con = P._connect()
    try:
        try:
            P._gen_strategy(con, "int x;", "decl_insert", 4, "f")
        except ValueError as exc:
            # A KIND gets the more specific message (#1072/#1073) naming its registered rows;
            # an unknown name gets the generic one.  Both must point at registered names.
            msg = str(exc)
            assert ("REGISTERED strategy NAME" in msg
                    or ("is a KIND" in msg and "registered" in msg)), exc
        else:
            raise AssertionError("a bare KIND was accepted as a strategy name")
        try:
            P._gen_strategy(con, "int x;", "no_such_strategy_xyz", 4, "f")
        except ValueError as exc:
            assert "REGISTERED strategy NAME" in str(exc), exc
        else:
            raise AssertionError("an unknown strategy name was accepted")
    finally:
        con.close()


def check_unit_triage_flags_a_stale_atlas():
    import handlers.protofast as PF

    out = PF.unit_triage("m9:fn_12_2153C")
    if out.get("atlas") and (out.get("bodies") or []):
        # Either the atlas agrees or it is marked stale; it must never silently contradict.
        if (out["atlas"].get("wall") or "").startswith("no-compiling"):
            assert out.get("atlas_stale") is True, out.get("atlas")
    assert "findings_total" in out and "findings_returned" in out, list(out)


def check_post_chain_says_when_no_fixer_changed_anything():
    import handlers.protofast as PF

    out = PF.post_chain("main:fn_80169B54", "src/GF7E01/fn_80169B54.c",
                        ["slot_perm", "cmp_zero"])
    assert out.get("after_ok") is True
    assert out.get("chain_did_nothing") is True, out.get("changed_fixers")
    assert out.get("chain_changed_object") is False
    # #786: when the object DID change, the change is attributed to the install tail by name.
    if out.get("object_changed_by_chain"):
        assert out.get("install_tail_changed_object") is True, out.get("chain_changed_why")
        assert "unit_post" in (out.get("install_tail") or []), out.get("install_tail")


def check_a_compile_failure_keeps_the_result_shape():
    import handlers.protofast as PF

    out = PF.probe_body("main:fn_80169B54", text="void fn_80169B54(void) { syntax error }")
    row = out["results"][0]
    assert row.get("built") is False
    for key in ("size", "seq_exact", "folded_exact", "pct"):
        assert key in row, (key, list(row))


def check_unit_score_carries_the_aligned_metrics():
    import handlers.lanes as L

    out = L.unit_score("main:fn_80169B54", "src/GF7E01/fn_80169B54.c")
    assert out.get("size"), list(out)
    assert out.get("seq_exact") is not None, list(out)
    assert "positional" in (out.get("pct_means") or ""), out


def check_lane_claim_accepts_a_singular_unit():
    import handlers.protofast as PF

    # This checks the `unit=` (singular) ALIAS, not the five-lane cap: when five real lanes
    # are live the cap correctly refuses a sixth, and the probe failed for that reason rather
    # than because the alias was broken. A probe is a deliberate override.
    # The probe unit must be OPEN: a matched unit is correctly denied ('already-installed'),
    # and the original probe main:fn_80169B54 has since been matched.  Pick one live.
    import sqlite3
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=30)
    row = con.execute("SELECT module||':'||name FROM unit WHERE status='asm' "
                      "AND module||':'||name NOT IN (SELECT unit FROM lane_claim) "
                      "ORDER BY text_size LIMIT 1").fetchone()
    con.close()
    assert row, "no open unclaimed unit to probe with"
    probe = row[0]
    out = PF.lane_claim(lane="test_probe_singular", unit=probe,
                        ttl_minutes=0.01, force=True)
    got = out.get("granted") or []
    assert probe in got, out
    # release what the probe took
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=30)
    con.execute("DELETE FROM lane_claim WHERE lane='test_probe_singular'")
    con.commit()
    con.close()


def check_artifact_symbols_include_references():
    import handlers.artifacts as A

    out = A.artifact("main:fn_80173C4C", kind="symbols", limit=60)
    syms = out.get("symbols") or {}
    assert syms, out.get("note")
    assert all("+" not in k for k in syms), [k for k in syms if "+" in k][:3]
    assert any(not v.get("defined_in_unit") for v in syms.values()), "no referenced symbols"


def check_region_diff_centres_and_echoes_the_offset():
    import handlers.prototyping as PT

    out = PT.region_diff("main:fn_801DE034", "scratch/work/w_mid22/de034_v12.c",
                         "0x70", window=6)
    assert out.get("requested_offset") == "0x70", out.get("requested_offset")
    assert out.get("offset") == "0x070", out.get("offset")
    assert out.get("first_row_off") == "0x058", out.get("first_row_off")


def check_a_bare_fixer_name_is_expanded_for_the_build():
    import register_recipe as RR

    full = RR.expand_fixer("addr_form_pre", "mb01a:fn_14_1434")
    assert full and "w_addr_form_fix.py" in full, full
    cmd = "$python tools/w_reg_split_alias.py a.o b.o"
    assert RR.expand_fixer(cmd, "main:fn_1") == cmd


def check_local_sym_alias_counts_as_a_change():
    import handlers.protofast as PF

    out = PF.post_chain("main:fn_80165798", "scratch/work/w_mid13/fn_80165798.c",
                        compiler="GC/2.6", flags=["-O4,p"])
    # local_sym_alias renames symbols without touching .text; it must be visible in
    # changed_fixers when it is the step that produces the match.
    if "local_sym_alias" in (out.get("applied_fixers") or []):
        assert ("local_sym_alias" in (out.get("changed_fixers") or [])
                or out.get("after_ok")), out.get("changed_fixers")


def check_lane_brief_marks_a_default_recipe_and_names_a_sibling():
    import lane_brief

    out = lane_brief.brief("m8:fn_11_3B74C", bodies=1)
    recipe = out.get("recipe") or {}
    assert "source" in recipe, recipe
    steps = out.get("next_steps") or []
    assert any("matched sibling" in s for s in steps), steps


def check_try_body_accepts_a_single_flag_set():
    import handlers.prototyping as PT

    out = PT.try_body("m8:fn_11_33854", [{"label": "a", "src": "scratch/work/w_mid25/fn_11_33854.c"}],
                      flags=["-O4,s", "-sdata", "0", "-sdata2", "0"], jobs=1)
    rows = [r for r in (out.get("results") or out.get("rows") or []) if r.get("built")]
    assert rows, out
    assert rows[0].get("effective_flags") == ["-O4,s", "-sdata", "0", "-sdata2", "0"] or \
        rows[0].get("flags") == ["-O4,s", "-sdata", "0", "-sdata2", "0"], rows[0]


def check_lane_brief_flags_a_placeholder_recipe():
    import lane_brief

    import json
    # The probe must still CARRY a placeholder recipe (`-opt off` / no flags).  The original
    # probe main:auto_fn_8005AE7C_text has since been given a real recipe; pick one live.
    flags = json.loads((ROOT / "config/GF7E01/unit_flags.json").read_text())
    probe = next((u for u, f in sorted(flags.items())
                  if ":" in u and "-opt off" in " ".join(f if isinstance(f, list) else [str(f)])),
                 None)
    assert probe, "no unit is registered with a placeholder recipe to probe"
    out = lane_brief.brief(probe, bodies=1)
    recipe = out.get("recipe") or {}
    assert recipe.get("placeholder") is True, recipe
    assert "PLACEHOLDER" in (recipe.get("source") or ""), recipe


def check_data_packaging_fixers_are_registered():
    import handlers.protofast as PF

    assert "data_extern" in PF.FIXERS and "drop_data" in PF.FIXERS, sorted(PF.FIXERS)
    cmd = PF._post_command("m2", "fn_6_6918",
                           ["data_extern --sym @845=jumptable_6_data_A34", "drop_data .data"])
    assert "data_extern.py" in cmd and "w_repair2_drop_sections.py" in cmd, cmd


def check_region_diff_accepts_a_lane():
    import handlers.prototyping as PT

    out = PT.region_diff("m2:fn_6_6918", "scratch/work/w_big12/m2_vS.c", 3464,
                         compiler="GC/1.3.2", window=4, diagnose=0, lane="test")
    assert out.get("built") is True, out


def check_lane_brief_accepts_a_lane():
    import lane_brief

    out = lane_brief.brief("m9:fn_12_2153C", bodies=1, lane="test")
    assert out.get("unit") == "m9:fn_12_2153C", out


def check_body_report_says_a_registered_chain_ran():
    import handlers.protofast as PF

    out = PF.body_report("main:fn_801DE034", src="src/GF7E01/fn_801DE034.c")
    used = out.get("post_used") or ""
    assert used, list(out)
    assert used != "", used


def check_savereg_measures_a_supplied_body():
    import lane_advise

    out = lane_advise.savereg("main:fn_801DE194", src="scratch/work/w_mid30/j1.c",
                              compiler="GC/2.6", flags=["-O4,p"])
    assert out.get("measured") is True, out
    assert out.get("candidate_saved") is not None, out


def check_diff_report_offset_frame_says_bytes():
    import handlers.protofast as PF

    out = PF.diff_report("main:fn_80169B54", src="src/GF7E01/fn_80169B54.c")
    assert "byte offset" in (out.get("offset_frame") or ""), out.get("offset_frame")


def check_lane_brief_best_measured_comes_from_body_measure():
    import sqlite3

    import lane_brief

    out = lane_brief.brief("m9:fn_12_2153C", bodies=1)
    best = out.get("best_measured") or {}
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    try:
        rows = {r[0]: r[1] for r in con.execute(
            "SELECT sha1, seq_exact FROM body_measure WHERE unit=? AND seq_exact IS NOT NULL",
            ("m9:fn_12_2153C",))}
    finally:
        con.close()
    # best_measured prefers the most-complete body, so it is a stored row, not necessarily
    # the max-ratio one, and it names the ordering it used.
    assert best.get("sha1") in rows, best
    assert best.get("seq_exact") == rows[best["sha1"]], best
    assert best.get("ranked_by"), best


def check_demand_explains_withheld_units():
    import reuse

    out = reuse.demand()
    withheld = out.get("withheld")
    assert withheld is not None, list(out)
    for row in withheld[:3]:
        assert row.get("unit") and row.get("why"), row


def check_demand_largest_free_excludes_installed_units():
    import sqlite3

    import reuse

    matched = set()
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    try:
        matched = {f"{m}:{n}" for m, n in con.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
    finally:
        con.close()
    out = reuse.demand()
    offered = {r["unit"] for r in out.get("largest_free") or []}
    assert not (offered & matched), sorted(offered & matched)[:5]


def check_lane_brief_prefers_a_size_equal_body():
    import lane_brief

    best = (lane_brief.brief("mb05:fn_17_87C", bodies=1).get("best_measured") or {})
    assert best.get("size_equal") is True, best
    assert best.get("ranked_by"), best


def check_body_sweep_distinguishes_same_object_from_same_command():
    import body_sweep

    out = body_sweep.sweep("m8:fn_11_1E01C", src=["scratch/work/w_mid18/src/fn_11_1E01C.c"],
                           compilers="GC/1.3,GC/1.3.2", flags=["-O4,p -sdata 0 -sdata2 0"],
                           top=4, jobs=2, record=False)
    rows = out.get("ranked") or []
    assert rows and all("same_object_as_other_cells" in r for r in rows), rows[:1]


def check_use_def_models_paired_single_and_double_stores():
    import w_ins_word_fix as W

    assert W.use_def(0xEC1F0072) is not None, "psq_lx/psq_stx not modelled"
    assert W.use_def(0xD8010040) is not None, "stfd not modelled"
    assert W.use_def(0xF3EC0FF8) is not None, "psq_st not modelled"


def check_demand_offers_smallest_first():
    import reuse

    rows = reuse.demand().get("smallest_free") or []
    assert rows, "no smallest_free rows"
    sizes = [r["text_size"] for r in rows]
    assert sizes == sorted(sizes), sizes
    assert all(s > 0 for s in sizes), sizes[:3]


def check_candidate_body_measures_at_the_recipe_it_prints():
    """A lane must get the number it is promised when it re-measures the body.

    `candidate_body` ranked with `memo.best_for` (best at ANY recipe) but printed the row's
    own compiler/flags beside it. For main:auto_fn_800FEFBC_text the top body's best row was
    58.45 under GC/1.3 while the row advertised GC/2.6; re-measuring with the printed recipe
    gave 52.57 and the lane reported the stored measure as untrustworthy.
    """
    import handlers.memo as M
    import handlers.prototyping as PR

    out = PR.candidate_body("main:auto_fn_800FEFBC_text", limit=4, include_source=False)
    rows = out.get("candidates") or []
    assert rows, out
    for r in rows:
        m = r.get("measured")
        if not m:
            continue
        rec = r.get("measured_recipe")
        assert rec, r["src_sha1"]
        assert rec["compiler"] == r["compiler"], (rec, r["compiler"])
        assert rec["flags"] == " ".join(r["flags"]), (rec, r["flags"])
        if r.get("measured_at_row_recipe"):
            assert rec["post"] == "", rec
        # best_any_recipe may differ, but it must be labelled, not silently substituted.
        best = r.get("best_any_recipe")
        if best is not None:
            assert set(best) == {"size_equal", "seq_exact", "folded_exact"}, best

    # The exact-recipe lookup itself must honour the filter.
    con = _con()
    try:
        row = con.execute(
            "SELECT sha1, compiler, flags, seq_exact FROM body_measure "
            "WHERE unit='main:auto_fn_800FEFBC_text' AND post='' "
            "GROUP BY sha1, compiler, flags HAVING COUNT(*)=1 LIMIT 1").fetchone()
    finally:
        con.close()
    assert row, "fixture lost its single-measurement rows"
    hit = M.best_for("main:auto_fn_800FEFBC_text", row["sha1"], row["compiler"],
                     row["flags"])
    assert hit and hit["measured_with"]["compiler"] == row["compiler"], hit


def check_induction_defuse_is_registered_and_matches_the_mb05_fixture():
    """The mb05 close needed a fixer no register bijection could express.

    `addi r4,r5,1` / `addi r4,r5,2` + `subf` and `addi r5,r5,3` where retail keeps three in
    place `addi r8,r8,1`: the immediates are not registers, so reg_split can never align them.
    The lane wrote tools/w_induction_defuse.py; the fixer registry and the canonical order must
    know it, or the next lane re-derives the tool.
    """
    import subprocess

    import match
    from handlers import protofast as PF

    assert "induction_defuse" in PF.FIXERS, sorted(PF.FIXERS)
    assert "induction_defuse" in PF.CANONICAL_ORDER, PF.CANONICAL_ORDER
    assert PF.CANONICAL_ORDER.index("induction_defuse") < PF.CANONICAL_ORDER.index(
        "branch_split"), "the de-fuse must run before branch_split budgets the split sites"

    src = ROOT / "scratch/work/w_mid36/mb05_fn_17_87C/68cff03655.c"
    assert src.is_file(), "mb05 fixture source is gone"
    retail = match.unit_paths("mb05", "fn_17_87C")["retail"]
    obj = ROOT / "scratch/tmp/tests/induction_mb05.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    match.build_like_install(src, obj, "GC/1.3.2",
                             ["-O4,p", "-sdata", "0", "-sdata2", "0"], retail)
    before = obj.read_bytes()
    proc = subprocess.run(
        [sys.executable, str(ROOT / "tools/w_induction_defuse.py"), str(obj), str(retail),
         "--delete-li", "0x3F8", "--dry-run"], capture_output=True, text=True)
    assert proc.returncode == 0, proc.stderr
    assert "de-fuse" in proc.stdout, proc.stdout
    assert obj.read_bytes() == before, "--dry-run wrote the object"


def check_post_command_keeps_the_unit_stem_in_every_segment():
    """`post_chain`'s builder rebound the UNIT name to each fixer name.

    A two-fixer call produced a second segment targeting build/GF7E01/src/reg_split.o, so a
    lane that copied the printed chain measured a nonexistent object.
    """
    from handlers import protofast as PF

    cmd = PF._post_command("main", "auto_fn_800EB480_text",
                           ["dead_branch_insert", "reg_split"])
    assert "src/reg_split.o" not in cmd and "obj/reg_split.o" not in cmd, cmd
    # three per segment: the --object path, the fixer's candidate, and its retail object.
    assert cmd.count("auto_fn_800EB480_text.o") == 6, cmd
    assert cmd.count("--name dead_branch_insert") == 1, cmd
    assert cmd.count("--name reg_split") == 1, cmd


def check_asm_allow_list_is_read_by_one_rule():
    """Three readers, three spellings: submit refused a brace block the allow-list allowed.

    `faithful.find_asm` reports a brace block as `<asm{} block>` (that is the key format in
    config/GF7E01/asm_allowed.json and what install_units matches). integrate.py matched the
    raw text `asm {` instead, so a curated unit was refused at submit after unit_sections
    accepted it.
    """
    import json

    from faithful import find_asm

    # Since a723246822 a brace block is named by its ENCLOSING function (so the allow-list can
    # name it) and `<asm{} block>` is only the fallback when no definition encloses it.
    assert find_asm("void f(void){ asm { dcbi p, i } }") == ["f"]
    assert find_asm("asm { dcbi p, i }") == ["<asm{} block>"]
    assert find_asm("asm void f(void){ nofralloc nop }") == ["f"]
    allowed = json.loads((ROOT / "config/GF7E01/asm_allowed.json").read_text())
    for unit, names in (("fn_801B7980", ["fn_801B7980"]),
                        ("fn_801DF7C8", ["fn_801DF7C8"]),
                        ("fn_8016EDD4", ["fn_8016EDD4"])):
        assert allowed.get(unit) == names, (unit, allowed.get(unit))
    src = (ROOT / "tools/integrate.py").read_text()
    assert "from faithful import" in src and "find_asm(" not in src.replace(
        "faithful", ""), "submit grew its own asm reader again"
    assert "asm {" not in src.split("from faithful import", 1)[1][:2000], \
        "submit matches raw asm text instead of asking faithful"


def check_unit_sections_ignores_local_asm_labels():
    """`lbl_loop:` inside a hand-written asm body is a local label, not a missing symbol."""
    src = (ROOT / "tools/unit_sections.py").read_text()
    assert "local_labels" in src and "n not in local_labels" in src, \
        "the source-symbol scan lost its local-label exclusion"
    body = (ROOT / "scratch/work/w_tiny2/fn_8016EDD4.c").read_text()
    import re
    named = set(re.findall(r"\b(?:lbl_|fn_|sub_|gap_|@)\w+\b", body))
    labels = set(re.findall(r"(?m)^\s*([A-Za-z_]\w*)\s*:", body))
    assert "lbl_loop" in named and "lbl_loop" in labels, (named, labels)


def check_build_lock_is_not_stolen_from_a_server_hosted_screen():
    """Two screens built main.dol at once: a good unit was reported LINK-BAD.

    The lock is a pid file. A screen hosted by the long-lived MCP server records the server's
    pid, whose cmdline has neither integrate.py nor link_screen, so `_take_build_lock`
    reclaimed it - the exact race that made main:fn_8016EDD4 fail with "Could not read file
    magic". A young live holder must be honored whatever its cmdline.
    """
    import os
    import time
    from pathlib import Path

    import link_screen as LS

    path = ROOT / "scratch" / "tmp" / "tests" / "lock_probe" / "drain.lock"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(str(os.getpid()))
    try:
        assert LS._honor_lock_holder(os.getpid(), path) is True, "young live holder ignored"
        old = time.time() - (LS._SERVER_LOCK_STALE_S + 60)
        os.utime(path, (old, old))
        assert LS._honor_lock_holder(os.getpid(), path) is False, "stale lock must be reclaimed"
        assert LS._honor_lock_holder(2 ** 22 + 12345, path) is False, "dead pid honored"
    finally:
        path.unlink(missing_ok=True)


def check_stale_source_sweep_fails_closed():
    """A failed `git ls-files` made the sweep treat every source as an untracked leftover.

    Five installed units lost their committed sources that way in one drain. If the tracked
    set cannot be established, the sweep must delete nothing.
    """
    import subprocess as _sp

    import install_units as IU

    class _BrokenSubprocess:
        SubprocessError = _sp.SubprocessError
        TimeoutExpired = _sp.TimeoutExpired

        @staticmethod
        def run(*a, **k):
            raise _sp.TimeoutExpired("git", 1)

    real = IU.subprocess
    try:
        IU.subprocess = _BrokenSubprocess
        assert IU.sweep_stale_sources([]) == 0
    finally:
        IU.subprocess = real


def check_post_chain_accepts_a_script_name_as_a_fixer():
    """Manifests name the script (w_reg_split_alias); post_chain knew only the step name.

    mid2 passed the fixer exactly as its stored recipe spelled it and got
    "unknown fixer(s): ['w_reg_split_alias']".
    """
    from handlers import protofast as PF

    assert PF.canonical_fixer_names(["w_reg_split_alias"]) == ["reg_split"]
    assert PF.canonical_fixer_names(["w_reg_split_alias.py"]) == ["reg_split"]
    assert PF.canonical_fixer_names(
        ["w_dup_const_split_fix --dry-run", "reg_split"]) == [
            "dup_const_split --dry-run", "reg_split"]
    assert PF.canonical_fixer_names(["not_a_fixer"]) == ["not_a_fixer"]


def check_land_expands_a_bare_fixer_before_the_queue():
    """A queue entry kept `post: "reg_split"`; install_units ran it as a shell command.

    "reg_split: not found" was ignored, verify scored the raw body (65.38% for a unit the lane
    measured at 100%), and three exact units were dropped by one drain.
    """
    import register_recipe as RR

    post = RR.expand_fixer("reg_split", "main:fn_801E95B0")
    assert post and "post_step.py" in post and "w_reg_split_alias.py" in post, post
    # A full command is passed through untouched.
    cmd = "$python tools/w_reg_split_alias.py a.o b.o"
    assert RR.expand_fixer(cmd, "main:fn_801E95B0") == cmd


def check_submit_supersedes_a_stale_entry_for_the_same_unit():
    """A resubmission with a FIXED post was dropped as "already queued" because the bytes matched.

    The stale entry (`post: "reg_split"`, a shell command that does not exist) therefore kept
    failing every drain while the corrected manifest never reached the queue: mid1's three
    exact units were rejected three times.
    """
    import json
    import shutil

    import integrate as IG

    tmp = ROOT / "scratch" / "tmp" / "tests" / "submit_supersede"
    shutil.rmtree(tmp, ignore_errors=True)
    (tmp / "src").mkdir(parents=True)
    src = tmp / "body.c"
    src.write_text("int fn_X(void){return 0;}\n")
    pending = tmp / "pending"
    pending.mkdir(parents=True, exist_ok=True)
    stale = pending / "stale.json"
    stale.write_text(json.dumps([{"unit": "main:__test_submit_supersede", "src": str(src),
                                  "compiler": "GC/2.6", "flags": ["-O4,p"],
                                  "post": "reg_split"}]))
    fresh = tmp / "fresh.json"
    fresh.write_text(json.dumps([{"unit": "main:__test_submit_supersede", "src": str(src),
                                  "compiler": "GC/2.6", "flags": ["-O4,p"],
                                  "post": "$python tools/w_reg_split_alias.py a.o b.o"}]))
    real = IG.PENDING
    IG.PENDING = pending
    try:
        out = IG.submit(fresh, "test_supersede")
        assert out.get("replaced") == 1, out
        queued = [json.loads(p.read_text())[0] for p in IG.PENDING.glob("*.json")]
        assert len(queued) == 1, queued
        assert "w_reg_split_alias" in queued[0]["post"], queued[0]
    finally:
        IG.PENDING = real


def check_a_chain_of_bare_fixers_is_expanded_segment_by_segment():
    """A manifest naming "dead_branch_insert && reg_split" ran it as one shell command.

    `expand_fixer` only handled a single name, so the whole chain became
    `dead_branch_insert: not found`, post_ok false, and the unit was measured without its
    chain (lane6 lost two units to it before writing the full command by hand).
    """
    import register_recipe as RR

    cmd = RR.expand_chain("dead_branch_insert && reg_split", "main:fn_801DE680")
    assert "post_step.py" in cmd and cmd.count("&&") == 1, cmd
    assert "w_dead_branch_insert.py" in cmd and "w_reg_split_alias.py" in cmd, cmd
    # A full chain is left alone.
    full = ("$python tools/w_dead_branch_insert.py a.o b.o && "
            "$python tools/w_reg_split_alias.py a.o b.o")
    assert RR.expand_chain(full, "main:x") == full


def check_unstage_never_deletes_a_committed_source():
    """Four matched units lost their sources through unstage() of a stale queue entry.

    The drain's SOURCES-RESTORED guard put them back; the deletion itself must not happen.
    """
    import install_units as IU

    assert IU.source_is_tracked(IU.ROOT / "src/GF7E01/fn_801A894C.c") is True
    assert IU.source_is_tracked(IU.ROOT / "src/GF7E01/__not_a_source__.c") is False
    # Fail closed: when git cannot answer, assume committed and keep the file.
    real_cache, real_sub = IU._TRACKED_CACHE, IU.subprocess
    class _Boom:
        SubprocessError = real_sub.SubprocessError
        TimeoutExpired = real_sub.TimeoutExpired
        @staticmethod
        def run(*a, **k):
            raise real_sub.TimeoutExpired("git", 1)
    try:
        IU._TRACKED_CACHE = None
        IU.subprocess = _Boom
        assert IU.source_is_tracked(IU.ROOT / "src/GF7E01/__not_a_source__.c") is True
    finally:
        IU._TRACKED_CACHE, IU.subprocess = real_cache, real_sub


def check_a_fixer_with_a_flag_expands_as_a_fixer():
    """"addr_form_pre --allow-reorder" was left bare and step0 died: not found.

    A segment with a space is only a shell command when its head is not a registered fixer.
    """
    import register_recipe as RR

    cmd = RR.expand_chain("autopost && addr_form_pre --allow-reorder", "main:fn_8017AB90")
    assert cmd.count("post_step.py") == 2, cmd
    assert "--allow-reorder" in cmd, cmd
    assert "&&" in cmd, cmd
    # A real shell command is untouched.
    full = "$python tools/w_addr_form_fix.py a.o b.o --allow-reorder"
    assert RR.expand_fixer(full, "main:x") == full
