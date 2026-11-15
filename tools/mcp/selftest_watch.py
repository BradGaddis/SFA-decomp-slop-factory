#!/usr/bin/env python3
"""Battle tests for the read-only factory dashboard.

The dashboard must never become a second writer.  These checks prove the
snapshot/render contract, the two independent selections, the tuple formatter,
and the body slicer that keeps a pane on the function rather than its prelude.
"""
from __future__ import annotations

import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

ROOT = paths.ROOT


def snapshot_shape() -> None:
    import factory_watch as W  # noqa: PLC0415
    snap = W.read_snapshot(event_limit=5, pending_limit=3)
    for key in ("factory", "monkey", "active", "selected", "acceptance",
                "events", "queue", "claims", "db", "completed", "near_misses"):
        if key not in snap:
            raise RuntimeError(f"snapshot missing {key}")
    if not isinstance(snap["active"]["factory"], list):
        raise RuntimeError("factory active is not a list")
    if not isinstance(snap["completed"], list):
        raise RuntimeError("completed is not a list")
    if not isinstance(snap["near_misses"], list):
        raise RuntimeError("near_misses is not a list")
    if not isinstance(snap["acceptance"]["pending"], int):
        raise RuntimeError("pending is not an integer")
    score = snap["scoreboard"]
    for key in ("remaining_units", "remaining_bytes", "remaining_score",
                "hypothetical_pct"):
        if key not in score:
            raise RuntimeError(f"scoreboard missing {key}")
    if not 0.0 <= float(score["remaining_score"]) <= 100.0:
        raise RuntimeError(f"remaining score out of range: {score['remaining_score']}")
    if not float(score["code_pct"]) <= float(score["hypothetical_pct"]) <= 100.0:
        raise RuntimeError(f"hypothetical completion out of range: {score['hypothetical_pct']}")


def render_shape() -> None:
    import factory_watch as W  # noqa: PLC0415
    snap = W.read_snapshot(event_limit=3, pending_limit=2)
    lines = W.render(snap, 170, 40, no_color=True)
    if len(lines) != 40:
        raise RuntimeError(f"render returned {len(lines)} lines, want 40")
    if not any("FACTORIES" in text for text, _ in lines):
        raise RuntimeError("no FACTORIES header")
    joined = "\n".join(text for text, _ in lines)
    if "FACTORY SELECTED" in joined or "MONKEY SELECTED" in joined:
        raise RuntimeError("the retired selected tables are still rendered")
    if "potential" not in joined or "left @" not in joined:
        raise RuntimeError("the hypothetical completion row is missing")
    if "CORRECT" not in joined:
        raise RuntimeError("the work tables have no correctness column")
    if "BYTES" not in joined:
        raise RuntimeError("the work tables have no byte-size column")
    if "FACTORY WORK" not in joined or "MONKEY WORK" not in joined:
        raise RuntimeError("the two active-work tables are missing")
    if "100% BODIES" not in joined:
        raise RuntimeError("the uninstalled exact-body table is missing")
    if any("FACTORY WORK" in text and "MONKEY WORK" in text for text, _ in lines):
        raise RuntimeError("the active-work tables are sharing one row")


def enter_expands_the_selected_row() -> None:
    import factory_watch as W  # noqa: PLC0415
    if W._toggle_expanded(None, "factory") != "factory":
        raise RuntimeError("Enter did not open the focused table")
    if W._toggle_expanded("factory", "factory") is not None:
        raise RuntimeError("Enter did not close an open row")
    if W._toggle_expanded("factory", "monkey") != "monkey":
        raise RuntimeError("Enter on the other table did not move the expansion")
    snap = W.read_snapshot(event_limit=3, pending_limit=2)
    detail = (snap.get("selected") or {}).get("factory") or {}
    body = detail.get("body_path")
    if not body:
        return
    lines = W.render(snap, 170, 60, no_color=True, expanded="factory")
    text = "\n".join(t for t, _ in lines)
    if body not in text:
        raise RuntimeError("the expanded row did not show the selected body")
    folded = W.render(snap, 170, 60, no_color=True)
    if body in "\n".join(t for t, _ in folded):
        raise RuntimeError("the body leaked into the collapsed view")


def two_selections_are_independent() -> None:
    import factory_watch as W  # noqa: PLC0415
    snap = W.read_snapshot(event_limit=3, pending_limit=2)
    fa = snap["active"]["factory"]
    ma = snap["active"]["monkey"]
    if not fa or not ma:
        return
    funit = fa[0]["unit"]
    munit = ma[0]["unit"]
    pinned = W.read_snapshot(funit, munit, event_limit=3, pending_limit=2)
    fs = (pinned["selected"]["factory"] or {}).get("unit")
    ms = (pinned["selected"]["monkey"] or {}).get("unit")
    if fs != funit:
        raise RuntimeError(f"factory selection {fs!r} != pinned {funit!r}")
    if ms != munit:
        raise RuntimeError(f"monkey selection {ms!r} != pinned {munit!r}")


def tuple_formatting() -> None:
    import factory_watch as W  # noqa: PLC0415
    text = W._fmt_tuple([1, 0, 72.37, 99.34])
    if "s1" not in text or "m0" not in text or "72.4" not in text or "99.3" not in text:
        raise RuntimeError(f"bad tuple format: {text}")
    delta = W._tuple_delta([1, 0, 74.0, 100.0], [1, 0, 72.0, 99.0])
    if "seq +2.0" not in delta or "fold +1.0" not in delta:
        raise RuntimeError(f"bad delta: {delta}")


def body_slice_skips_prelude() -> None:
    import factory_watch as W  # noqa: PLC0415
    text = ('#include "types.h"\n'
            'extern u32 lbl_1;\n'
            'extern u32 lbl_2;\n'
            'u32 fn(u32 a) {\n'
            '    return a + 1;\n'
            '}\n')
    body, truncated = W._body_slice(text, 20)
    if "extern u32" in body or "return a + 1" not in body:
        raise RuntimeError(f"body slice kept the prelude: {body!r}")
    if truncated:
        raise RuntimeError("short body was marked truncated")


def dead_pid_is_dead() -> None:
    import factory_watch as W  # noqa: PLC0415
    if W._pid_alive(99999999):
        raise RuntimeError("a nonexistent pid was reported alive")
    if W._pid_alive(None):
        raise RuntimeError("None was reported alive")


def arrow_selection_moves_and_clamps() -> None:
    import factory_watch as W  # noqa: PLC0415
    active = [{"unit": "a"}, {"unit": "b"}, {"unit": "c"}]
    if W._move_selection(active, "a", 1) != "b":
        raise RuntimeError("down from a did not select b")
    if W._move_selection(active, "b", 1) != "c":
        raise RuntimeError("down from b did not select c")
    if W._move_selection(active, "c", 1) != "c":
        raise RuntimeError("down at the end did not clamp")
    if W._move_selection(active, "a", -1) != "a":
        raise RuntimeError("up at the start did not clamp")
    if W._move_selection([], "a", 1) != "a":
        raise RuntimeError("an empty list changed the selection")
    if W._move_selection(active, None, 1) != "b":
        raise RuntimeError("down from the default first row did not select the second")
    many = [{"unit": chr(ord("a") + i)} for i in range(20)]
    if W._move_selection(many, "a", 8) != "i":
        raise RuntimeError("page-down did not move eight rows")
    if W._move_selection(many, "i", -8) != "a":
        raise RuntimeError("page-up did not move back eight rows")


def page_scroll_moves_the_viewport() -> None:
    import factory_watch as W  # noqa: PLC0415
    snap = W.read_snapshot(event_limit=3, pending_limit=2)
    top = W.render(snap, 160, 40, no_color=True, scroll=0)
    lower = W.render(snap, 160, 40, no_color=True, scroll=20)
    if not any("FACTORY WATCH" in text for text, _ in top):
        raise RuntimeError("the top view lost its header")
    if any("FACTORY WATCH" in text for text, _ in lower):
        raise RuntimeError("page scroll did not move the whole viewport")
    if [t for t, _ in top] == [t for t, _ in lower]:
        raise RuntimeError("page scroll returned the same lines")


def tables_collapse() -> None:
    import factory_watch as W  # noqa: PLC0415
    snap = W.read_snapshot(event_limit=3, pending_limit=2)
    lines = W.render(snap, 160, 60, no_color=True, show={
        "score": False, "active": False, "accept": False, "events": False,
        "complete": False})
    text = "\n".join(t for t, _ in lines)
    # The three work tables collapse INDIVIDUALLY now (factory / monkey / smart), so the old
    # single "ACTIVE WORK [collapsed]" marker no longer exists; check the labels the renderer
    # actually emits.
    for marker in ("SCOREBOARD [collapsed]", "100% BODIES [collapsed]",
                   "FACTORY WORK [collapsed]", "MONKEY WORK [collapsed]",
                   "SMART WORK [collapsed]",
                   "ACCEPTANCE [collapsed]", "EVENT FEED [collapsed]"):
        if marker not in text:
            raise RuntimeError(f"collapsed marker missing: {marker}")
    if "SELECTED" in text:
        raise RuntimeError("the retired selected section is still rendered")
    if "│ WHO " not in text:
        raise RuntimeError("the factories table disappeared too")


def completed_excludes_matched() -> None:
    import factory_watch as W  # noqa: PLC0415
    snap = W.read_snapshot(event_limit=3, pending_limit=2)
    done = snap.get("completed") or []
    con = W._connect()
    try:
        for row in done:
            unit = row.get("unit") or ""
            mod, _, name = unit.partition(":")
            st = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                             (mod, name)).fetchone()
            if st and st["status"] == "matched":
                raise RuntimeError(f"installed unit in the 100% table: {unit}")
    finally:
        con.close()


def near_misses_table() -> None:
    import factory_watch as W  # noqa: PLC0415
    snap = W.read_snapshot(event_limit=3, pending_limit=2)
    near = snap.get("near_misses") or []
    for row in near:
        if float((row.get("tuple") or [0, 0, 0, 0])[3] or 0) <= 90:
            raise RuntimeError(f"a near miss is not above 90: {row.get('unit')}")
    lines = W.render_all(snap, 170, 300)
    text = "\n".join(t for t, _ in lines)
    if "NEAR MISSES" not in text:
        raise RuntimeError("the near-miss table is missing")
    if near and "folded > 90" not in text:
        raise RuntimeError("the near-miss table lost its title")
    folded = W.render_all(snap, 170, 300, show={"near": False})
    collapsed = "\n".join(t for t, _ in folded)
    if "NEAR MISSES [collapsed]" not in collapsed:
        raise RuntimeError("the near-miss table did not collapse")


def checks():
    return [
        ("watch: snapshot shape", snapshot_shape),
        ("watch: render has no selected tables", render_shape),
        ("watch: no selected tables; Enter expands the row",
         enter_expands_the_selected_row),
        ("watch: the 100% table excludes installed units", completed_excludes_matched),
        ("watch: near misses are above 90 and collapsible", near_misses_table),
        ("watch: the two selections are independent", two_selections_are_independent),
        ("watch: tuple and delta formatting", tuple_formatting),
        ("watch: body pane skips the prelude", body_slice_skips_prelude),
        ("watch: a dead pid is dead", dead_pid_is_dead),
        ("watch: arrow selection moves and clamps", arrow_selection_moves_and_clamps),
        ("watch: tables collapse and re-expand", tables_collapse),
        ("watch: PgUp/PgDn scroll the whole viewport", page_scroll_moves_the_viewport),
    ]
