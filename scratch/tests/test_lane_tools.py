#!/usr/bin/env python3
"""The lane-efficiency tools answer on the evidence they were built for.

Each check pins one tool that was added because the data existed but no handler read it:
the TU plan (464 clusters, ~1.74 MB open), the lift context (every open unit has a
relift_sig row), saved-register advice, variant ranking by distance, the wall-to-lever map,
the compile cache, batch measurement, the one-call brief, near-twin families, and the
orchestrator's landing pipeline.
"""
from __future__ import annotations

import hashlib
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def check_tu_plan_ranks_joinable_clusters():
    import tu_plan

    out = tu_plan.plan(limit=10)
    assert out["total_clusters"] >= 400, out["total_clusters"]
    assert out["total_open_bytes"] > 1_000_000, out["total_open_bytes"]
    assert out["plan"], out
    for row in out["plan"]:
        assert row["open_members"] >= 1
        assert row["next"]


def check_tu_cluster_lists_members_and_residual():
    import tu_plan

    out = tu_plan.cluster("main:fn_801BE2FC")
    assert out["members"] == 3, out
    assert out["open_bytes"] == 51408, out["open_bytes"]
    assert out["text"]["bytes"] == 51408
    assert out["residual"]["residual"] == "pool_tiles", out.get("residual")
    assert out["next"]


def check_tu_verify_accepts_an_empty_manifest():
    import tu_plan

    path = ROOT / "scratch" / "tmp" / "tests" / "tu_empty.json"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("[]")
    out = tu_plan.verify(str(path))
    assert out["entries"] == 0 and out["ok"] is True, out


def check_tu_join_refuses_mixed_modules():
    import tu_plan

    out = tu_plan.join(["main:fn_80169B54", "m2:fn_6_190"], write=False)
    assert out["ok"] is False and out["rc"] != 0, out


def check_lift_context_and_callers():
    import lift_context

    out = lift_context.context("m9:fn_12_156AC")
    assert out["signature"], out
    assert out["calls"], out
    first = out["calls"][0]
    assert first["callee"] and "target" in first and "callers" in first
    rev = lift_context.callers("fn_12_1B894")
    assert rev["count"] >= 1, rev
    assert rev["arity_histogram"], rev


def check_savereg_advise_reports_the_delta():
    import lane_advise

    out = lane_advise.savereg("mbg0:fn_19_3890")
    assert out.get("delta") is not None, out
    assert out["advice"], out


def check_variant_rank_orders_by_distance():
    import lane_advise

    out = lane_advise.variants("m4:fn_8_42A3C", limit=5)
    assert out["variants"], out
    keys = [(0 if v["reloc_ok"] else 1,
             abs((v["bytes"] or 0) - (v["retail_bytes"] or 0)),
             v["diff_words"] if v["diff_words"] is not None else 10 ** 6)
            for v in out["variants"]]
    assert keys == sorted(keys), keys


def check_wall_advisor_names_measured_levers():
    """The advisor must name the levers MEASURED for the unit's wall.

    The subject is chosen from the live database on purpose: this test was pinned to
    main:fn_801DAABC, which then got INSTALLED, and the reproducer failed with `wall: None`
    - not because the advisor broke but because its fixture had closed. Pick any open unit
    that the index still gives a wall, and require at least one of them to answer with
    levers; a closed unit is not evidence about the mechanism.
    """
    import lane_advise

    con = lane_advise.connect()
    try:
        rows = con.execute(
            "SELECT r.unit FROM reuse_index r JOIN unit u "
            "  ON u.module || ':' || u.name = r.unit "
            " WHERE r.wall IS NOT NULL AND u.status <> 'matched' "
            " ORDER BY r.seq_exact DESC LIMIT 40").fetchall()
    except Exception:  # noqa: BLE001 - a missing index is not this check's subject
        rows = []
    seen = []
    for row in rows:
        unit = row[0]
        out = lane_advise.wall(unit)
        seen.append((unit, out.get("wall"), len(out.get("levers") or [])))
        if out.get("wall") and out.get("levers") and out.get("advice"):
            return
    raise AssertionError(f"no open unit answered with a wall and its levers: {seen[:8]}")


def check_object_cache_returns_the_same_object():
    import handlers.lanes as L
    import object_cache as OC

    src = "src/GF7E01/fn_80169B54.c"
    first = L.prepare_candidate("main:fn_80169B54", src, None, None, "")
    second = L.prepare_candidate("main:fn_80169B54", src, None, None, "")
    assert first.get("built") and second.get("built")
    assert second.get("cached") is True, second.get("cached")
    a = hashlib.sha1(Path(first["obj"]).read_bytes()).hexdigest()
    b = hashlib.sha1(Path(second["obj"]).read_bytes()).hexdigest()
    assert a == b, "a cache hit returned a different object"
    assert second["score"].get("pct") == first["score"].get("pct")
    stats = OC.stats()
    assert stats["objects"] >= 1 and stats["hits"] >= 1, stats


def check_measure_batch_hits_the_cache_and_reports_the_verdict():
    import measure_batch

    out = measure_batch.measure("main:fn_80169B54", ["src/GF7E01/fn_80169B54.c"],
                                compilers=["GC/2.6"], flagsets=[["-O4,p"]])
    assert out["cell_count"] == 1 and out["built_count"] == 1, out
    assert isinstance(out["cells"], list) and isinstance(out["rows"], list), out
    assert out["ranked"][0]["installable"] is True, out["ranked"][0]
    again = measure_batch.measure("main:fn_80169B54", ["src/GF7E01/fn_80169B54.c"],
                                  compilers=["GC/2.6"], flagsets=[["-O4,p"]])
    assert again["cache_hits"] == 1, again


def check_tu_plan_cli_accepts_commas_and_score():
    import contextlib
    import io

    import tu_plan

    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rc = tu_plan.main(["--join", "main:fn_80169B54,m2:fn_6_190"])
    assert rc == 0
    out = json.loads(buf.getvalue())
    assert out["units"] == ["main:fn_80169B54", "m2:fn_6_190"], out
    # The two units are in different modules, so the join itself must refuse.
    assert out["ok"] is False and out["rc"] != 0, out


def check_lane_brief_returns_the_starting_position():
    import lane_brief

    out = lane_brief.brief("m5:fn_9_28E0", bodies=1)
    assert out["recipe"]["compiler"], out["recipe"]
    assert out["best_measured"], out
    assert out["bodies"] and out["bodies"][0].get("src")
    assert out["next_steps"], out
    assert out["dead_end"]["measurements"] >= 1


def check_near_twin_finds_the_1dec_family():
    import near_twin

    out = near_twin.families(limit=40)
    families = out["families"]
    assert families, out
    big = [f for f in families if "mbg0:fn_19_1DEC" in f["members"]]
    assert big, [f["members"] for f in families[:5]]
    assert big[0]["open_units"] == 3, big[0]
    assert big[0]["open_bytes"] >= 17_000, big[0]


def check_land_manifest_refuses_an_unbuildable_row():
    import land_manifest

    path = ROOT / "scratch" / "tmp" / "tests" / "land_bad.json"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps([{
        "unit": "main:fn_80169B54", "src": "scratch/tmp/tests/does_not_exist.c",
        "compiler": "GC/2.6", "flags": ["-O4,p"], "post": ""}]))
    out = land_manifest.land(str(path), wave="test_land", confirm=False)
    assert out["rows"] == 1
    assert not out["verified"], out
    assert out["refused"] and out["refused"][0]["unit"] == "main:fn_80169B54"
    assert "nothing submitted" in (out.get("note") or ""), out
