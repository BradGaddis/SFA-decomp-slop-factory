#!/usr/bin/env python3
"""Battle tests for the piece-wise tools (handlers/piece.py) and measurement attribution.

Wired into tools/mcp/selftest.py.  Each check compares a tool's answer with an independent
oracle (raw .text words, the compiled object's own `.line` bytes, body_report.metrics) or
with a behaviour that must hold (identity edit is a no-op, a bad edit does not raise, a
compile-free path never calls prepare_candidate).

Budget: four compiles (fixture map, identity edit, failing edit, one real edit).
"""
from __future__ import annotations

import contextlib
import json
import re
import sqlite3
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

ROOT = paths.ROOT
FORBIDDEN_BUILD = re.compile(r"build_tree|configure\.py|install_units|integrate\.py|"
                             r"image_proof|(?:^|[/\\\s])ninja(?:$|[/\\\s])")
_fixture: dict | None = None


def _db():
    con = sqlite3.connect(f"file:{paths.SCRATCH / 'project.db'}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    return con


def _piece():
    import handlers.piece as P  # noqa: PLC0415
    return P


def _match():
    import match as M  # noqa: PLC0415
    return M


def _split(unit: str) -> tuple[str, str]:
    module, _, name = unit.rpartition(":")
    return (module or "main"), name


def _resolved(unit: str) -> str:
    from paths import resolve_unit  # noqa: PLC0415
    r = resolve_unit(unit)
    return f"{r['module']}:{r['unit']}"


@contextlib.contextmanager
def _bomb_prepare():
    import handlers.lanes as L  # noqa: PLC0415
    real = L.prepare_candidate

    def refuse(*_a, **_k):
        raise RuntimeError("the object= path compiled a unit")

    L.prepare_candidate = refuse
    try:
        yield
    finally:
        L.prepare_candidate = real


@contextlib.contextmanager
def _spawn_guard():
    real = subprocess.Popen

    def guard(*args, **kwargs):
        cmd = args[0] if args else kwargs.get("args")
        text = " ".join(str(x) for x in cmd) if isinstance(cmd, (list, tuple)) else str(cmd)
        if FORBIDDEN_BUILD.search(text):
            raise RuntimeError(f"piece tool spawned a build: {text[:200]}")
        return real(*args, **kwargs)

    subprocess.Popen = guard
    try:
        yield
    finally:
        subprocess.Popen = real


def fixture() -> dict:
    """A body that compiles with -g and HAS residual, so the map and the edits are real."""
    global _fixture  # noqa: PLW0603
    if _fixture is not None:
        return _fixture
    P = _piece()
    con = _db()
    try:
        rows = con.execute(
            "SELECT c.unit, c.path FROM candidate c "
            "JOIN unit u ON (u.module || ':' || u.name) = c.unit "
            "WHERE u.status != 'matched' AND c.path IS NOT NULL "
            "  AND u.text_size BETWEEN 40 AND 400 "
            "ORDER BY c.ts DESC LIMIT 40").fetchall()
    finally:
        con.close()
    last = ""
    for row in rows:
        try:
            text = (ROOT / row["path"]).read_text(errors="replace")
        except OSError:
            continue
        if not text.strip():
            continue
        full = _resolved(row["unit"])
        result = P.body_piece_map(full, text=text, feedback="none")
        if result.get("error"):
            last = f"{full}: {result['error'][:160]}"
            continue
        diag = result["diagnostics"]
        if not diag["line_table"].get("records"):
            last = f"{full}: no .line records"
            continue
        if not result["summary"]["hot"]:
            last = f"{full}: no residual to map"
            continue
        _fixture = {"unit": full, "text": text, "obj": diag["object"],
                    "retail": str(_match().retail_obj(*reversed(_split(full)))),
                    "map": result}
        return _fixture
    raise RuntimeError(f"no piece fixture compiled with residual; last: {last}")


def _words(obj) -> bytes:
    return (_match().section_bytes(Path(obj)) or {}).get(".text", b"")


def line_table_is_the_section() -> None:
    fx = fixture()
    raw = _piece().elf_sections(fx["obj"]).get(".line") or b""
    if not raw:
        raise RuntimeError("the fixture object has no .line section")
    declared = int.from_bytes(raw[:4], "big")
    if declared != len(raw):
        raise RuntimeError(f".line declares {declared} B, section is {len(raw)} B")
    records, diag = _piece().line_table(fx["obj"])
    if not records or diag.get("note"):
        raise RuntimeError(f"line table refused: {diag}")
    addrs = [r["addr"] for r in records]
    if addrs != sorted(addrs):
        raise RuntimeError("line records are not sorted by address")
    if len({r["line"] for r in records}) < 2:
        raise RuntimeError("the line table has fewer than two distinct lines")
    expected = (len(raw) - 8) // 10
    if diag["records"] > expected:
        raise RuntimeError(f"{diag['records']} records from a {len(raw)} B section")


def map_covers_every_instruction() -> None:
    fx = fixture()
    result = fx["map"]
    pieces = result["diff"]["pieces"]
    words = len(_words(fx["obj"])) // 4
    if sum(p["words"] for p in pieces) != words:
        raise RuntimeError(f"pieces cover {sum(p['words'] for p in pieces)} of {words} words")
    spans = [(p["start"], p["end"]) for p in pieces]
    for (start, end), nxt in zip(spans, spans[1:]):
        if end != nxt[0]:
            raise RuntimeError(f"piece range {start:#x}-{end:#x} does not meet {nxt[0]:#x}")
        if start % 4 or end % 4:
            raise RuntimeError("a piece boundary is not word-aligned")
    hot = [p for p in pieces if p["residual"]]
    if not hot:
        raise RuntimeError("no hot piece on a body with residual")
    for piece in hot:
        if piece["line"] is None or piece["line"] < 1:
            raise RuntimeError("a hot piece has no source line")
        if not piece["classes"]:
            raise RuntimeError("a hot piece reports no field class")
    # Independent oracle: the same differing words insn_fields counts, from raw .text.
    a, b = _words(fx["obj"]), _words(fx["retail"])
    oracle = sum(1 for i in range(min(len(a), len(b)) // 4)
                 if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4])
    if result["summary"]["residual_words"] != oracle:
        raise RuntimeError(f"map counts {result['summary']['residual_words']} residual words, "
                           f"raw .text has {oracle}")
    if result["summary"]["tuple"] is None:
        raise RuntimeError("the map did not report a tuple")


def object_path_compiles_nothing() -> None:
    fx = fixture()
    with _bomb_prepare():
        again = _piece().body_piece_map(fx["unit"], object=fx["obj"])
    if again.get("error"):
        raise RuntimeError(f"object= map failed: {again['error']}")
    diag = again["diagnostics"]
    if diag.get("compiled") or diag.get("cached"):
        raise RuntimeError("object= reported a compile")
    if again["summary"]["residual_words"] != fx["map"]["summary"]["residual_words"]:
        raise RuntimeError("object= and compile paths disagree on the residual")


def identity_edit_is_a_no_op() -> None:
    fx = fixture()
    lines = fx["text"].splitlines()
    piece = next(p for p in fx["map"]["diff"]["pieces"]
                 if p["residual"] and p["line"] and p["line"] <= len(lines))
    exact = lines[piece["line"] - 1]
    with _spawn_guard():
        result = _piece().piece_edit(fx["unit"], text=fx["text"], line=piece["line"],
                                     replacement=exact)
    if result.get("error"):
        raise RuntimeError(f"identity edit failed: {result['error']}")
    best = result["summary"]["best"]
    if not best or best["delta"] != [0, 0, 0, 0] or best["improved"]:
        raise RuntimeError(f"an identical line moved the tuple: {best}")
    if best["words_changed"]:
        raise RuntimeError(f"an identical line changed {best['words_changed']} words")
    if result["diagnostics"]["base_tuple"] != best["tuple"]:
        raise RuntimeError("identity edit tuple differs from the base tuple")


def a_bad_edit_is_a_clean_refusal() -> None:
    fx = fixture()
    result = _piece().piece_edit(fx["unit"], text=fx["text"], line=1,
                                 replacement="this is not c;")
    if result.get("error"):
        raise RuntimeError(f"a bad edit raised instead of reporting: {result['error']}")
    if result["diagnostics"]["built"] != 0:
        raise RuntimeError("a bad edit reported a built object")
    errors = [r.get("error") for r in result["diff"]["results"]]
    if not errors or not errors[0]:
        raise RuntimeError("a bad edit reported no compiler error")
    spans = _piece().piece_edit(fx["unit"], text=fx["text"], line=10 ** 6,
                                replacement="")
    if "outside the body" not in (spans.get("error") or ""):
        raise RuntimeError("an out-of-range span was not refused")


def a_real_edit_reports_its_delta() -> None:
    fx = fixture()
    lines = fx["text"].splitlines()
    piece = next((p for p in fx["map"]["diff"]["pieces"]
                  if p["residual"] and set(p["classes"]) == {"imm"} and p["line"]
                  and re.search(r"\b(0x[0-9A-Fa-f]+|\d+)\b", lines[p["line"] - 1])), None)
    if piece is None:
        return  # no immediate-only line in this body; the identity check still proved the path
    line = lines[piece["line"] - 1]
    number = re.search(r"\b(0x[0-9A-Fa-f]+|\d+)\b", line)
    token = number.group(0)
    bumped = (f"0x{int(token, 16) + 4:X}" if token.lower().startswith("0x")
              else str(int(token) + 1))
    replacement = line[:number.start()] + bumped + line[number.end():]
    result = _piece().piece_edit(fx["unit"], text=fx["text"], line=piece["line"],
                                 variants=[replacement])
    row = result["diff"]["results"][0]
    if not row.get("built"):
        raise RuntimeError(f"a constant bump did not compile: {row.get('error')}")
    base = result["diagnostics"]["base_tuple"]
    want = [round(a - b, 4) for a, b in zip(row["tuple"], base)]
    if [round(x, 4) for x in row["delta"]] != want:
        raise RuntimeError(f"delta {row['delta']} != componentwise {want}")
    if bool(row["improved"]) != (next((d > 0 for d in want if d), False)):
        raise RuntimeError("improved does not follow the first non-zero delta")


def attribution_reaches_the_memo() -> None:
    import attrib  # noqa: PLC0415
    import handlers.memo as MEMO  # noqa: PLC0415
    fx = fixture()
    tag = "selftest_piece_attr"
    with attrib.tool(tag):
        shaped = _piece().body_piece_map(fx["unit"], text=fx["text"], feedback="none")
    if shaped.get("error"):
        raise RuntimeError(f"attributed map failed: {shaped['error']}")
    MEMO.flush()
    con = sqlite3.connect(str(paths.SCRATCH / "project.db"))
    try:
        row = con.execute(
            "SELECT tool FROM body_measure WHERE unit=? ORDER BY ts DESC LIMIT 1",
            (fx["unit"],)).fetchone()
    finally:
        con.close()
    if row is None:
        raise RuntimeError("the map wrote no body_measure row")
    if row[0] != tag:
        raise RuntimeError(f"body_measure.tool is {row[0]!r}, want {tag!r}")


def attribution_crosses_the_handler_thread() -> None:
    """The dispatcher tags a call in its thread; capture.call runs the handler in another."""
    import attrib  # noqa: PLC0415
    import capture  # noqa: PLC0415

    def probe():
        return attrib.tool_name()

    with attrib.tool("selftest_capture"):
        got = capture.call(probe, {}, 30)[0]
    if got != "selftest_capture":
        raise RuntimeError(f"the tool tag was lost across capture.call: {got!r}")


def effect_is_extracted_from_a_reply() -> None:
    import metrics  # noqa: PLC0415
    reply = {"result": {"structuredContent": {
        "unit": "main:selftest", "obj_sha": "abc123",
        "summary": {"tuple": [1, 0, 80.5, 90.0], "ok": True}}}}
    got = metrics.effect(reply)
    if got.get("unit") != "main:selftest" or got.get("body_sha") != "abc123":
        raise RuntimeError(f"effect lost the unit/hash: {got}")
    if json.loads(got.get("objective") or "[]") != [1, 0, 80.5, 90.0]:
        raise RuntimeError(f"effect lost the tuple: {got}")
    if got.get("verdict") != 1:
        raise RuntimeError(f"effect lost the verdict: {got}")
    if metrics.effect({"result": {"structuredContent": {"units": []}}}):
        raise RuntimeError("effect invented fields for a reply with no body")


def minus_g_is_measurement_neutral() -> None:
    """The map compiles with -g; that must not change the thing being measured."""
    fx = fixture()
    P, M = _piece(), _match()
    module, name = _split(fx["unit"])
    comp, flags = P._recipe(module, name, None, None)
    out = ROOT / "scratch" / "tmp" / "piece_selftest" / f"{name}.nog.o"
    out.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(ROOT / ("scratch/granular/" + module + "/" +
                              Path(fx["map"]["diagnostics"]["source"]).name),
                      out, comp, flags)
    if not ok:
        raise RuntimeError(f"the fixture body did not compile without -g: {log[-200:]}")
    if _words(out) != _words(fx["obj"]):
        raise RuntimeError("-g changed .text; the piece map would measure a different body")
    if M.relocations(out).get(".text") != M.relocations(fx["obj"]).get(".text"):
        raise RuntimeError("-g changed .text relocations")


def cpp_body_stages_as_cp() -> None:
    con = _db()
    try:
        row = con.execute(
            "SELECT module, name, c_path FROM unit WHERE status='matched' AND kind='code' "
            "AND c_path LIKE '%.cp' ORDER BY text_size ASC LIMIT 1").fetchone()
    finally:
        con.close()
    if row is None:
        return  # no C++ unit in this tree; nothing to stage
    unit = f"{row['module']}:{row['name']}"
    text = (ROOT / row["c_path"]).read_text(errors="replace")
    result = _piece().body_piece_map(unit, text=text, feedback="none")
    if result.get("error"):
        raise RuntimeError(f"extab body did not map: {result['error']}")
    staged = result["diagnostics"].get("source") or ""
    if not staged.endswith(".cp"):
        raise RuntimeError(f"an extab unit was staged as {staged!r}, want .cp")


def a_span_edit_is_a_splice() -> None:
    fx = fixture()
    lines = fx["text"].splitlines(keepends=True)
    piece = next(p for p in fx["map"]["diff"]["pieces"]
                 if p["residual"] and p["line"] and 2 <= p["line"] < len(lines))
    start = piece["line"]
    identity = "".join(lines[start - 1:start + 1])
    result = _piece().piece_edit(fx["unit"], text=fx["text"], line=start,
                                 end_line=start + 1, replacement=identity)
    if result.get("error"):
        raise RuntimeError(f"span edit failed: {result['error']}")
    best = result["summary"]["best"]
    if best["delta"] != [0, 0, 0, 0] or best["words_changed"]:
        raise RuntimeError(f"a two-line identity splice moved the body: {best}")
    capped = _piece().piece_edit(fx["unit"], text=fx["text"], line=start,
                                 variants=["", "", ""], limit=1)
    if capped["diagnostics"]["attempts"] != 1:
        raise RuntimeError(f"limit=1 tried {capped['diagnostics']['attempts']} variants")


def statement_extent_is_the_whole_statement() -> None:
    lines = """void f(int a) {
    if (a > 0) {
        g = 1;
    } else {
        g = 3;
    }
    for (i = 0; i < 4; i++)
        g += i;
    while (a)
        a--;
    x = 1;
}
""".splitlines()
    span = _piece().statement_span
    cases = {1: (1, 1), 2: (2, 6), 4: (4, 6), 7: (7, 8), 9: (9, 10),
             11: (11, 11), 12: (12, 12)}
    for line, want in cases.items():
        got = span(lines, line)
        if got != want:
            raise RuntimeError(f"statement_span(line={line}) = {got}, want {want}")
    if span(lines, 10 ** 6) != (10 ** 6, 10 ** 6):
        raise RuntimeError("an out-of-range line was not returned unchanged")


def map_spans_contain_their_line() -> None:
    fx = fixture()
    lines = fx["text"].splitlines()
    for piece in fx["map"]["diff"]["pieces"]:
        if piece["line"] is None:
            continue
        start, end = piece["span"]
        if start != piece["line"]:
            raise RuntimeError(f"piece span starts at {start}, line is {piece['line']}")
        if not (1 <= end <= len(lines)) or end < start:
            raise RuntimeError(f"piece span {piece['span']} is outside {len(lines)} lines")


def expand_edit_is_a_statement_splice() -> None:
    fx = fixture()
    lines = fx["text"].splitlines(keepends=True)
    scoped = [p for p in fx["map"]["diff"]["pieces"]
              if p["line"] and p["span"] and p["span"][1] > p["line"]]
    if not scoped:
        return  # a one-line body still exercises the single-line path
    piece = scoped[0]
    start, end = piece["span"]
    exact = "".join(lines[start - 1:end])
    result = _piece().piece_edit(fx["unit"], text=fx["text"], line=start,
                                 replacement=exact, expand=True)
    if result.get("error"):
        raise RuntimeError(f"expand edit failed: {result['error']}")
    if result["diagnostics"]["span"]["end"] != end:
        raise RuntimeError("expand did not use the statement extent")
    best = result["summary"]["best"]
    if best["delta"] != [0, 0, 0, 0] or best["words_changed"]:
        raise RuntimeError(f"an expanded identity splice moved the body: {best}")


def focus_ranks_only_the_focused_class() -> None:
    fx = fixture()
    result = _piece().body_piece_map(fx["unit"], object=fx["obj"], focus="register",
                                     feedback="none")
    if result.get("error"):
        raise RuntimeError(f"focused map failed: {result['error']}")
    if result["summary"]["focus"] != "register":
        raise RuntimeError("the map did not report its focus")
    pieces = result["diff"]["pieces"]
    for piece in pieces:
        if "levers" not in piece or not isinstance(piece["levers"], list):
            raise RuntimeError("a piece carries no lever list")
    hot = {p["line"] for p in pieces if p["line"] in result["summary"]["hot_lines"]}
    for piece in pieces:
        if piece["line"] not in hot:
            continue
        if piece["focus_residual"] <= 0:
            raise RuntimeError(f"hot line {piece['line']} has no register residual")
        if not set(piece["classes"]) & {"rd", "ra", "rb"}:
            raise RuntimeError(f"hot line {piece['line']} has no register class")


def strategies_stay_inside_the_span() -> None:
    fx = fixture()
    lines = fx["text"].splitlines()
    result = _piece().piece_strategies(fx["unit"], text=fx["text"], budget=4)
    if result.get("error"):
        raise RuntimeError(f"strategy search failed: {result['error']}")
    diag = result["diagnostics"]
    if not diag["span"]:
        raise RuntimeError("the search reported no span")
    if diag["in_span"] and not diag["tried"]:
        raise RuntimeError(f"{diag['in_span']} variants kept but none tried")
    if not diag["in_span"] and not diag.get("note"):
        raise RuntimeError("an empty in-span search did not explain itself")
    for row in result["diff"]["results"]:
        if not row.get("built"):
            continue
        if row["changed_lines"] and (row["changed_lines"][0] < 1
                                     or row["changed_lines"][-1] > len(lines) + 1):
            raise RuntimeError(f"a kept variant edits outside the body: {row['changed_lines']}")
        if "transform" not in row or "label" not in row:
            raise RuntimeError("a result does not name the transform that produced it")
    if "tuple" not in result["summary"]:
        raise RuntimeError("the search summary has no tuple")


def tool_value_reports_lift_and_cost() -> None:
    import handlers.efficacy as E  # noqa: PLC0415
    result = E.tool_value(window_days=36500, limit=5)
    for cell in result["tools"]:
        for key in ("tool", "measurements", "units", "lift_units", "lift_rate",
                    "lift_per_100", "mean_seq", "calls"):
            if key not in cell:
                raise RuntimeError(f"tool_value cell is missing {key}: {cell}")
        want = round(100.0 * cell["lift_units"] / max(cell["units"], 1), 2)
        if abs(cell["lift_rate"] - want) > 0.02:
            raise RuntimeError(f"lift_rate {cell['lift_rate']} != per-unit {want}")
        if cell["lift_per_100"] < 0:
            raise RuntimeError("a negative lift_per_100 is not a measure")


def handlers_name_no_build_entry_point() -> None:
    import factory_ops as O  # noqa: PLC0415
    if "mcp/handlers/piece.py" not in O._FACTORY_MODULES:
        raise RuntimeError("the no-build audit does not scan handlers/piece.py")
    offenders = O.factory_build_offenders()
    if offenders:
        raise RuntimeError(f"build offenders in factory modules: {offenders}")


def checks():
    return [
        ("piece: the .line section decodes to sorted records", line_table_is_the_section),
        ("piece: every instruction belongs to one line range", map_covers_every_instruction),
        ("piece: object= compiles nothing", object_path_compiles_nothing),
        ("piece: an identical edit is a no-op", identity_edit_is_a_no_op),
        ("piece: a bad edit is a clean refusal", a_bad_edit_is_a_clean_refusal),
        ("piece: a real edit reports its delta", a_real_edit_reports_its_delta),
        ("efficacy: the tool tag crosses the handler thread",
         attribution_crosses_the_handler_thread),
        ("efficacy: a measurement carries the tool that made it",
         attribution_reaches_the_memo),
        ("efficacy: a call ledger row carries the call's effect",
         effect_is_extracted_from_a_reply),
        ("piece: -g does not change the measured object", minus_g_is_measurement_neutral),
        ("piece: an extab body still stages .cp", cpp_body_stages_as_cp),
        ("piece: a span edit is a splice", a_span_edit_is_a_splice),
        ("piece: focus ranks only the focused class", focus_ranks_only_the_focused_class),
        ("piece: a statement extent is the whole statement",
         statement_extent_is_the_whole_statement),
        ("piece: every mapped line has a span inside the body",
         map_spans_contain_their_line),
        ("piece: expand edits the whole statement", expand_edit_is_a_statement_splice),
        ("piece: strategy search stays inside the span", strategies_stay_inside_the_span),
        ("efficacy: tool_value reports lift and cost", tool_value_reports_lift_and_cost),
        ("piece: handlers name no build entry point",
         handlers_name_no_build_entry_point),
    ]
