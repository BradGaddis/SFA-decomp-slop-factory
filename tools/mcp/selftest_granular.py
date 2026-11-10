#!/usr/bin/env python3
"""Battle tests for the granular diff tools in handlers/granular.py.

Wired into tools/mcp/selftest.py so every selftest run re-proves the claims the tools
make.  Adversarial by construction: a tool's answer is checked against an INDEPENDENT
oracle (raw .text words, readelf, body_report.metrics, the database) rather than against
another tool that shares the same code path.

Budget: one fixture compile, three session steps, one extab compile.  Every other check
runs on an object that already exists, which is also the claim being tested (`object=`
must mean zero compiles).

Each check raises RuntimeError with the numbers that disagreed; check() in selftest turns
that into a FAIL line and the suite keeps going.
"""
from __future__ import annotations

import contextlib
import re
import shutil
import sqlite3
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

ROOT = paths.ROOT
ENVELOPE = {"tool", "unit", "summary", "diagnostics", "feedback", "next", "diff"}
FORBIDDEN_BUILD = re.compile(r"build_tree|configure\.py|install_units|integrate\.py|"
                             r"image_proof|(?:^|[/\\\s])ninja(?:$|[/\\\s])")
FIELD_CLASSES = {"opcode", "rd", "ra", "rb", "imm", "branch", "other"}

_fixture: dict | None = None


def _db():
    con = sqlite3.connect(f"file:{paths.SCRATCH / 'project.db'}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    return con


def _granular():
    import handlers.granular as G  # noqa: PLC0415
    return G


def _match():
    import match as M  # noqa: PLC0415
    return M


def _metrics(obj, retail):
    import body_report as BR  # noqa: PLC0415
    return BR.metrics(Path(obj), Path(retail))


def _words(obj) -> bytes:
    import match as M  # noqa: PLC0415
    return (M.section_bytes(Path(obj)) or {}).get(".text", b"")


def _split(unit: str) -> tuple[str, str]:
    module, _, name = unit.rpartition(":")
    return (module or "main"), name


def _resolved(unit: str) -> str:
    from paths import resolve_unit  # noqa: PLC0415
    r = resolve_unit(unit)
    return f"{r['module']}:{r['unit']}"


@contextlib.contextmanager
def _bomb_prepare():
    """Make any compile attempt explode, to prove a path never compiles."""
    import handlers.lanes as L  # noqa: PLC0415
    real = L.prepare_candidate

    def refuse(*_a, **_k):
        raise RuntimeError("granular compiled a unit on the object= path")

    L.prepare_candidate = refuse
    try:
        yield
    finally:
        L.prepare_candidate = real


@contextlib.contextmanager
def _spawn_guard():
    """Refuse any process that is a project build or install entry point."""
    real = subprocess.Popen

    def guard(*args, **kwargs):
        cmd = args[0] if args else kwargs.get("args")
        text = " ".join(str(x) for x in cmd) if isinstance(cmd, (list, tuple)) else str(cmd)
        if FORBIDDEN_BUILD.search(text):
            raise RuntimeError(f"granular spawned a build: {text[:200]}")
        return real(*args, **kwargs)

    subprocess.Popen = guard
    try:
        yield
    finally:
        subprocess.Popen = real


FIXTURE_PROBE = "\nint _selftest_fixture_probe(void) { return 7; }\n"
SESSION_PROBE = "\nint _selftest_session_probe(void) { return 11; }\n"


def _probe_candidates():
    con = _db()
    try:
        rows = con.execute(
            "SELECT c.unit, c.path, u.text_size FROM candidate c "
            "JOIN unit u ON (u.module || ':' || u.name) = c.unit "
            "WHERE u.status != 'matched' AND c.path IS NOT NULL "
            "  AND u.text_size BETWEEN 40 AND 512 "
            "ORDER BY c.ts DESC LIMIT 40").fetchall()
    finally:
        con.close()
    for row in rows:
        p = ROOT / row["path"]
        try:
            text = p.read_text(errors="replace")
        except OSError:
            continue
        if text.strip():
            yield row["unit"], row["path"], text


def fixture() -> dict:
    """One body that COMPILES FRESH, reused by every object-path check.

    The probe is what makes it fresh: prepare_candidate is content-addressed, so a stored
    body would be served from the cache and the compile path would never run.  The probe
    also guarantees the pair differs from retail, which the diff checks need.
    """
    global _fixture  # noqa: PLW0603
    if _fixture is not None:
        return _fixture
    G = _granular()
    last = ""
    for unit, rel, text in _probe_candidates():
        full = _resolved(unit)
        body = text + FIXTURE_PROBE
        r = G.insn_fields(full, text=body, feedback="none", max_items=3)
        diag = r["diagnostics"]
        if r.get("error") or not diag.get("compiled"):
            last = f"{full}: {(r.get('error') or 'served from cache')[:200]}"
            continue
        obj = diag.get("object")
        if not obj or not Path(obj).is_file():
            last = f"{full}: object missing"
            continue
        _fixture = {"unit": full, "rel": rel, "text": body, "obj": obj,
                    "retail": str(_match().retail_obj(*reversed(_split(full)))),
                    "tuple": list(r["summary"]["tuple"])}
        return _fixture
    raise RuntimeError(f"no candidate body compiled for the battle fixture; last: {last}")


def _extab_fixture() -> dict:
    con = _db()
    try:
        row = con.execute(
            "SELECT module, name, c_path FROM unit WHERE status='matched' AND kind='code' "
            "AND c_path LIKE '%.cp' ORDER BY text_size ASC LIMIT 1").fetchone()
    finally:
        con.close()
    if row is None:
        raise RuntimeError("no matched .cp unit to test extab staging")
    unit = f"{row['module']}:{row['name']}"
    src = ROOT / row["c_path"]
    return {"unit": unit, "module": row["module"], "name": row["name"],
            "text": src.read_text(errors="replace")}


# --------------------------------------------------------------------------- checks

def object_path_compiles_nothing() -> None:
    fx = fixture()
    G = _granular()
    calls = [
        ("insn_fields", lambda: G.insn_fields(fx["unit"], object=fx["obj"])),
        ("block_diff", lambda: G.block_diff(fx["unit"], object=fx["obj"])),
        ("cfg_diff", lambda: G.cfg_diff(fx["unit"], object=fx["obj"])),
        ("symbol_diff", lambda: G.symbol_diff(fx["unit"], object=fx["obj"])),
        ("section_layout_diff", lambda: G.section_layout_diff(fx["unit"], object=fx["obj"])),
        ("reloc_expr_diff", lambda: G.reloc_expr_diff(fx["unit"], object=fx["obj"])),
    ]
    with _bomb_prepare():
        for name, fn in calls:
            r = fn()
            if r.get("error"):
                raise RuntimeError(f"{name} refused an existing object: {r['error']}")
            if r["diagnostics"].get("compiled") or r["diagnostics"].get("cached"):
                raise RuntimeError(f"{name} reported a compile on the object= path")
            missing = ENVELOPE - set(r)
            if missing:
                raise RuntimeError(f"{name} envelope missing {sorted(missing)}")
            tup = r["summary"].get("tuple")
            if not (isinstance(tup, list) and len(tup) == 4):
                raise RuntimeError(f"{name} tuple is {tup!r}, want four components")


def retail_object_is_the_fixed_point() -> None:
    fx = fixture()
    G = _granular()
    retail = fx["retail"]
    f = G.insn_fields(fx["unit"], object=retail, feedback="none")
    if f["summary"]["differences"] != 0 or f["summary"]["by_class"]:
        raise RuntimeError(f"insn_fields on retail: {f['summary']}")
    b = G.block_diff(fx["unit"], object=retail, feedback="none")
    if b["summary"]["by_class"].get("different") or b["summary"]["by_class"].get("moved/extra"):
        raise RuntimeError(f"block_diff on retail: {b['summary']['by_class']}")
    c = G.cfg_diff(fx["unit"], object=retail, feedback="none")
    bad = {k: c["summary"]["by_class"].get(k, 0) for k in ("missing-edge", "extra-edge")}
    if any(bad.values()):
        raise RuntimeError(f"cfg_diff on retail: {bad}")
    s = G.symbol_diff(fx["unit"], object=retail, feedback="none")
    if any(s["summary"]["by_class"].values()):
        raise RuntimeError(f"symbol_diff on retail: {s['summary']['by_class']}")
    lay = G.section_layout_diff(fx["unit"], object=retail, feedback="none")
    if lay["summary"]["by_class"]:
        raise RuntimeError(f"section_layout_diff on retail: {lay['summary']['by_class']}")
    rel = G.reloc_expr_diff(fx["unit"], object=retail, feedback="none")
    if any(rel["summary"]["by_class"].values()):
        raise RuntimeError(f"reloc_expr_diff on retail: {rel['summary']['by_class']}")
    tup = f["summary"]["tuple"]
    if tup[0] != 1 or tup[1] != 1 or tup[2] < 99.9 or tup[3] < 99.9:
        raise RuntimeError(f"an object diffed against itself is not a match: {tup}")


def class_counts_are_the_real_differing_words() -> None:
    fx = fixture()
    G = _granular()
    a, b = _words(fx["obj"]), _words(fx["retail"])
    n = min(len(a), len(b)) // 4
    oracle = {i for i in range(n) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4]}
    r = G.insn_fields(fx["unit"], object=fx["obj"], feedback="none", max_items=2000)
    differing = r["diagnostics"]["differing"]
    if differing != len(oracle):
        raise RuntimeError(f"insn_fields counted {differing} differing words, raw .text has "
                           f"{len(oracle)}")
    if sum(r["summary"]["by_class"].values()) != differing:
        raise RuntimeError(f"by_class sums to {sum(r['summary']['by_class'].values())}, "
                           f"differing is {differing}")
    rows = r["diff"]["rows"]
    seen = [int(row["off"], 16) for row in rows]
    if seen != sorted(set(seen)):
        raise RuntimeError("instruction rows are not a sorted unique offset list")
    for off, row in zip(seen, rows):
        if off % 4 or off // 4 not in oracle:
            raise RuntimeError(f"row {row['off']} is not a differing word")
        if row["class"] not in FIELD_CLASSES:
            raise RuntimeError(f"unknown field class {row['class']!r}")
    if r["diagnostics"]["words"] != n:
        raise RuntimeError(f"decoded {r['diagnostics']['words']} words, raw .text has {n}")


def truncation_is_honest() -> None:
    fx = fixture()
    G = _granular()
    full = G.insn_fields(fx["unit"], object=fx["obj"], feedback="none", max_items=2000)
    total = full["diagnostics"]["differing"]
    one = G.insn_fields(fx["unit"], object=fx["obj"], feedback="none", max_items=1)
    if len(one["diff"]["rows"]) != min(1, total):
        raise RuntimeError(f"max_items=1 returned {len(one['diff']['rows'])} rows")
    if total > 1:
        if not one["diagnostics"]["truncated"]:
            raise RuntimeError("a truncated answer did not say so")
        if one["diagnostics"]["remaining"] != total - 1:
            raise RuntimeError(f"remaining {one['diagnostics']['remaining']} != {total - 1}")
    zero = G.insn_fields(fx["unit"], object=fx["retail"], feedback="none", max_items=1)
    if zero["diff"]["rows"] or zero["diagnostics"]["truncated"]:
        raise RuntimeError("an equal pair reported rows or truncation")


def bad_inputs_are_clean_errors() -> None:
    fx = fixture()
    G = _granular()
    r = G.insn_fields(fx["unit"], object="/nonexistent/selftest.o")
    if not r.get("error") or "unreadable" not in r["diagnostics"].get("error", ""):
        raise RuntimeError(f"bad object path did not produce a readable error: {r}")
    r = G.block_diff(fx["unit"], source="/nonexistent/selftest.c")
    if not r.get("error") or "no body" not in r["diagnostics"].get("error", ""):
        raise RuntimeError(f"missing body did not produce a readable error: {r}")
    for call, label in ((lambda: G.diff_session_status(987654321), "status"),
                        (lambda: G.diff_session_step(987654321, text="int f(void){return 0;}"),
                         "step")):
        got = call()
        if not got.get("error"):
            raise RuntimeError(f"diff_session_{label} accepted an unknown session")


def one_compile_and_cpp_staging() -> None:
    ex = _extab_fixture()
    G = _granular()
    with _spawn_guard():
        r = G.insn_fields(ex["unit"], text=ex["text"], feedback="none", max_items=5)
    if r.get("error"):
        raise RuntimeError(f"extab body did not compile: {r['error']}")
    diag = r["diagnostics"]
    if not (diag.get("compiled") or diag.get("cached")):
        raise RuntimeError("a text= call neither compiled nor hit the object cache")
    if diag.get("compiled") and diag.get("cached"):
        raise RuntimeError("diagnostics claim a compile AND a cache hit")
    staged = diag.get("source") or ""
    if not staged.endswith(".cp"):
        raise RuntimeError(f"an extab unit was staged as {staged!r}, want .cp")
    body = ROOT / staged
    if not body.is_file() or body.read_text(errors="replace") != ex["text"]:
        raise RuntimeError("the staged body is not the text that was measured")
    retail = _match().retail_obj(ex["name"], ex["module"])
    m = _metrics(diag["object"], retail)
    want = [1 if m["size_equal"] else 0, 1 if m["multiset_equal"] else 0,
            m["seq_exact"], m["folded_exact"]]
    if list(r["summary"]["tuple"]) != want:
        raise RuntimeError(f"insn_fields tuple {r['summary']['tuple']} != body_report {want}")


def session_delta_is_lexicographic() -> None:
    fx = fixture()
    G = _granular()
    probe = fx["text"] + SESSION_PROBE
    sid = None
    try:
        start = G.diff_session_start(fx["unit"], text=fx["text"], level="fields",
                                     feedback="none")
        sid = start.get("session_id")
        if not sid:
            raise RuntimeError(f"session did not start: {start.get('error')}")
        base_o = ROOT / "scratch" / "granular" / "sessions" / str(sid) / "base.o"
        if not base_o.is_file():
            raise RuntimeError("the base object was not copied into the session directory")
        same = G.diff_session_step(sid, text=fx["text"], feedback="none")
        if same.get("delta") != [0, 0, 0, 0] or same.get("improved"):
            raise RuntimeError(f"an identical body moved the tuple: {same.get('delta')}")
        moved = G.diff_session_step(sid, text=probe, feedback="none")
        prev = [float(x) for x in same["tuple"]]
        cur = [float(x) for x in moved["tuple"]]
        want = [round(a - b, 4) for a, b in zip(cur, prev)]
        got = [round(float(x), 4) for x in moved["delta"]]
        if got != want:
            raise RuntimeError(f"delta {got} != componentwise {want}")
        lexicographic = next((d > 0 for d in got if d), False)
        if bool(moved["improved"]) != lexicographic:
            raise RuntimeError(f"improved={moved['improved']} but the first non-zero delta "
                               f"is {next((d for d in got if d), 0)}")
        for step in (1, 2):
            if not (base_o.parent / f"step{step}.o").is_file():
                raise RuntimeError(f"session step {step} object was not kept")
        st = G.diff_session_status(sid)
        tuples = [tuple(float(x) for x in s["tuple"]) for s in st["trail"]]
        if st["steps"] != 3 or len(tuples) != 3:
            raise RuntimeError(f"session has {st['steps']} steps, want 3")
        if tuple(st["best"]["tuple"]) != max(tuples):
            raise RuntimeError("the session best is not the max tuple")
        end = G.diff_session_end(sid)
        if not end.get("ended"):
            raise RuntimeError("diff_session_end did not close the session")
        again = G.diff_session_step(sid, text=fx["text"], feedback="none")
        if "already ended" not in (again.get("error") or ""):
            raise RuntimeError(f"a closed session accepted a step: {again}")
    finally:
        _cleanup_session(sid)


def suggesting_never_writes_its_own_outcome() -> None:
    fx = fixture()
    G = _granular()
    con = _db()
    try:
        before = {r[0] for r in con.execute("SELECT id FROM tool_suggestion")}
        outs_before = set(r[0] for r in con.execute("SELECT suggestion_id FROM tool_outcome"))
    finally:
        con.close()
    try:
        r = G.insn_fields(fx["unit"], object=fx["obj"], feedback="full", record=True)
        if r.get("error"):
            raise RuntimeError(f"insn_fields failed: {r['error']}")
        ids = {f["suggestion_id"] for f in r["feedback"] if f.get("suggestion_id")}
        if r["summary"]["differences"] and not ids:
            raise RuntimeError("feedback=full,record=true wrote no suggestion")
        con = _db()
        try:
            new = {row[0] for row in con.execute("SELECT id FROM tool_suggestion")} - before
            own = {row[0] for row in con.execute("SELECT suggestion_id FROM tool_outcome")}
        finally:
            con.close()
        if ids - new:
            raise RuntimeError(f"feedback named suggestion ids that are not new rows: {ids - new}")
        if (own - outs_before) & ids:
            raise RuntimeError("the suggesting tool wrote its own outcome")
        if own - outs_before:
            raise RuntimeError("a read-only diff created an outcome")
        quiet = G.insn_fields(fx["unit"], object=fx["obj"], feedback="none", record=True)
        if quiet["feedback"]:
            raise RuntimeError("feedback=none returned feedback")
    finally:
        _cleanup_suggestions(before)


def handlers_name_no_build_entry_point() -> None:
    import factory_ops as O  # noqa: PLC0415
    if "mcp/handlers/granular.py" not in O._FACTORY_MODULES:
        raise RuntimeError("the no-build audit does not scan handlers/granular.py")
    offenders = O.factory_build_offenders()
    if offenders:
        raise RuntimeError(f"build offenders in factory modules: {offenders}")


# --------------------------------------------------------------------------- cleanup

def _cleanup_session(sid) -> None:
    if not sid:
        return
    try:
        con = sqlite3.connect(str(paths.SCRATCH / "project.db"))
        con.execute("DELETE FROM diff_step WHERE session_id=?", (int(sid),))
        con.execute("DELETE FROM diff_session WHERE id=?", (int(sid),))
        con.commit()
        con.close()
    except sqlite3.Error:
        pass
    shutil.rmtree(ROOT / "scratch" / "granular" / "sessions" / str(sid), ignore_errors=True)


def _cleanup_suggestions(before: set) -> None:
    try:
        con = sqlite3.connect(str(paths.SCRATCH / "project.db"))
        now = {row[0] for row in con.execute("SELECT id FROM tool_suggestion")}
        for sid in now - before:
            con.execute("DELETE FROM tool_outcome WHERE suggestion_id=?", (sid,))
            con.execute("DELETE FROM tool_suggestion WHERE id=?", (sid,))
        con.commit()
        con.close()
    except sqlite3.Error:
        pass


def checks():
    """The battle battery, in the order that fails cheapest (one compile at the end)."""
    return [
        ("granular: object= compiles nothing and keeps the envelope",
         object_path_compiles_nothing),
        ("granular: retail diffed against itself is all-equal",
         retail_object_is_the_fixed_point),
        ("granular: field classes add up to the raw differing words",
         class_counts_are_the_real_differing_words),
        ("granular: truncation is reported, not silent", truncation_is_honest),
        ("granular: bad input is an error, not a traceback", bad_inputs_are_clean_errors),
        ("granular: one compile, staged .cp for an extab unit",
         one_compile_and_cpp_staging),
        ("granular: session delta is lexicographic and objects persist",
         session_delta_is_lexicographic),
        ("granular: a suggestion never writes its own outcome",
         suggesting_never_writes_its_own_outcome),
        ("granular: handlers name no build entry point", handlers_name_no_build_entry_point),
    ]
