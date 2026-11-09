#!/usr/bin/env python3
"""Mine reusable spelling rules from bodies that already improved.

WHY THIS EXISTS
---------------
`permute_add_strategy` made the search library a database, and `_auto_promote`
already turns one lane's winning edit into a row - but the row is the LITERAL
line, scoped to that module, and it dies with the identifiers it named.  A lane
could win the same construct in six units and the library would hold six
untouchable literals and learn nothing.

This tool reads the corpus backwards: for every unit that has a measured body
pair (a worse body and a better one, both stored), it diffs the two, replaces the
UNIT-SPECIFIC tokens (identifiers, temps, constants) with named groups, and keeps
only the rules that reproduce the winning body exactly.  The result is a regex
spelling rule - the kind `permute_spell` already generates sites for - so the
spelling that closed one unit becomes a hypothesis the next unit tries first.

It also reports the rules that are already compounding and the ones that only ever
broke, so the library is pruned by evidence rather than grown blindly.

USAGE
    python3 tools/rule_mine.py --mine --register            # mine from body pairs
    python3 tools/rule_mine.py --report                     # what transfers, what broke
    python3 tools/rule_mine.py --mine --limit 400 --min-gain 8 --top 25

Nothing here writes `src/`; registration goes through `permute_add_strategy`, the
same validated path an agent uses.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

import os  # noqa: E402

os.environ.setdefault("SFA_NO_RECORD", "1")

SCHEMA = """
CREATE TABLE IF NOT EXISTS rule_mine (
    pattern     TEXT NOT NULL,
    replacement TEXT NOT NULL,
    rule        TEXT NOT NULL DEFAULT '',
    units       TEXT NOT NULL DEFAULT '[]',
    n_units     INTEGER NOT NULL DEFAULT 0,
    total_gain  REAL NOT NULL DEFAULT 0,
    registered  INTEGER NOT NULL DEFAULT 0,
    ts          REAL NOT NULL,
    PRIMARY KEY (pattern, replacement)
);
"""

# Token classes worth parameterising.  The ORDER matters: `temp_rNN` and
# `var_rNN` must win over the generic identifier class, because a rule that
# matches any identifier where a temp stood is broader than the evidence.
TOKEN_RE = re.compile(
    r"(?P<temp>(?:temp|var|uvar|t)_r\d+)"
    r"|(?P<hex>0x[0-9A-Fa-f]+)"
    r"|(?P<num>\b\d+(?:\.\d+)?\b)"
    r"|(?P<ident>[A-Za-z_]\w*)")
CLASSES = {"temp": r"(?:temp|var|uvar|t)_r\d+", "hex": r"0x[0-9A-Fa-f]+",
           "num": r"-?\d+(?:\.\d+)?", "ident": r"[A-Za-z_]\w*"}
# A generic identifier group is the difference between a rule and a wildcard.  Type
# names, keywords and the project's spellings are NOT unit-specific, so matching any
# identifier where `s32` stood would let a rule fire on unrelated code.
NOT_SPECIFIC = frozenset("""
    void int char short long float double unsigned signed const volatile struct union
    enum static extern inline register auto return if else for while do switch case
    break continue goto sizeof typedef NULL TRUE FALSE
    u8 u16 u32 u64 s8 s16 s32 s64 f32 f64 unk M2C_FIELD M2C_BITWISE
""".split())
WS_RE = re.compile(r"\s+")


def connect():
    import db  # noqa: PLC0415
    con = db.connect()
    con.executescript(SCHEMA)
    return con


def _tokens(text: str) -> list[dict]:
    out = []
    for m in TOKEN_RE.finditer(text):
        cls = m.lastgroup
        text = m.group(0)
        specific = cls in CLASSES and not (cls == "ident" and (text in NOT_SPECIFIC
                                                               or len(text) < 2))
        out.append({"text": text, "cls": cls, "start": m.start(), "end": m.end(),
                    "specific": specific})
    return out


def _escape_literal(text: str) -> str:
    """Escape literal C text for a regex, keeping whitespace flexible."""
    parts, i = [], 0
    for m in WS_RE.finditer(text):
        if m.start() > i:
            parts.append(re.escape(text[i:m.start()]))
        parts.append(r"\s+")
        i = m.end()
    if i < len(text):
        parts.append(re.escape(text[i:]))
    return "".join(parts)


def _escape_template(text: str) -> str:
    """Literal text for m.expand(): backslashes must survive, braces must not look like refs."""
    return text.replace("\\", "\\\\")


def generalize(find: str, replace: str) -> dict | None:
    """Turn one literal line edit into a named-group spelling rule, or refuse.

    The only tokens parameterised are the ones that survive UNCHANGED across the
    edit and are unit-specific.  Everything the edit actually rewrites stays
    literal, so the rule can never invent a transformation that was not measured.
    """
    # Trim the hunk's outer whitespace: the pattern must not consume the newline and
    # indentation around it, or the replacement deletes them and the rule cannot
    # reproduce the winning body (which it is required to do before it is kept).
    find, replace = find.strip(), replace.strip()
    if not find or not replace or len(find) > 1200 or len(replace) > 1200:
        return None
    ftoks, rtoks = _tokens(find), _tokens(replace)
    replace_values = {(t["text"], t["cls"]) for t in rtoks}
    # A group is only for a token that SURVIVES the edit.  `== 0` -> `!` deletes the
    # `0`, so the constant has to stay literal in the pattern: capturing it would
    # produce a group the replacement never uses, and a rule whose captured input is
    # thrown away transfers the unit it was mined from and corrupts the next one.
    specific = [t for t in ftoks
                if t["specific"] and (t["text"], t["cls"]) in replace_values]
    if not specific or len(specific) > 6:
        return None
    # One group per OCCURRENCE (a repeated name is a regex error), then map the
    # replacement token back to the FIRST group with its exact value.
    groups: dict[tuple[str, str], str] = {}
    names = []
    for i, tok in enumerate(specific):
        name = f"g{i}"
        names.append((tok, name))
        groups.setdefault((tok["text"], tok["cls"]), name)
    # Build the pattern over the raw find string so punctuation and spacing survive.
    pat, i = [], 0
    for tok, name in sorted(names, key=lambda p: p[0]["start"]):
        if tok["start"] < i:
            return None
        pat.append(_escape_literal(find[i:tok["start"]]))
        pat.append(f"(?P<{name}>{CLASSES[tok['cls']]})")
        i = tok["end"]
    pat.append(_escape_literal(find[i:]))
    pattern = "".join(pat)
    if not pattern or len(pattern) < 12:
        return None

    rep, i = [], 0
    for tok in rtoks:
        if tok["start"] < i:
            continue
        rep.append(_escape_template(replace[i:tok["start"]]))
        key = (tok["text"], tok["cls"])
        if key in groups:
            rep.append("{" + groups[key] + "}")
        else:
            rep.append(_escape_template(tok["text"]))
        i = tok["end"]
    rep.append(_escape_template(replace[i:]))
    replacement = "".join(rep)
    # `_spelling_template` reads `{word}` as a group reference, so a literal chunk
    # with that exact shape cannot be expressed.  A lone brace (a C block) is fine.
    for brace in re.findall(r"\{([A-Za-z_]\w*)\}", replacement):
        if not re.fullmatch(r"g\d+", brace):
            return None
    try:
        rx = re.compile(pattern)
    except re.error:
        return None
    used = len(rx.groupindex)
    if used == 0:
        return None
    # EVERY captured group must be used.  A rule that captures an offset and then
    # writes a literal `unk1404` reproduces the unit it was mined from and corrupts
    # the next one - and it would pass the reproduction guard, because that guard
    # runs on the same body.  An unused group is the signature of that bug.
    used_names = set(re.findall(r"\{g(\d+)\}", replacement))
    if len(used_names) != used:
        return None
    literal = len(re.sub(r"\(\?P<g\d+>[^)]*\)", "", pattern))
    if literal < 10:
        return None  # too little evidence: the rule is mostly wildcards
    return {"pattern": pattern, "replacement": replacement, "groups": used,
            "literal_chars": literal}


def verify(rule: dict, base: str, winner: str) -> bool:
    """The rule must reproduce the winning body exactly, from the base body."""
    try:
        rx = re.compile(rule["pattern"])
        tmpl = re.sub(r"\{(\w+)\}", r"\\g<\1>", rule["replacement"])
        if len(rx.findall(base)) != 1:
            return False
        return rx.sub(tmpl, base) == winner
    except (re.error, KeyError, IndexError):
        return False


def _hunks(base: str, winner: str) -> list[tuple[str, str]]:
    from handlers.permute import _line_hunks  # noqa: PLC0415 - one diff implementation
    out = []
    for h in _line_hunks(base, winner):
        if not h["find"]:
            continue  # an insertion has no anchor to find; permute_edit covers it
        out.append((h["find"], h["replace"]))
    return out


def pairs(limit: int = 300, min_gain: float = 5.0, size_equal_only: bool = True,
          max_hunks: int = 2) -> list[dict]:
    """Body pairs that differ by ONE isolated edit and measurably improved.

    Best-vs-worst is the wrong pair: those two bodies are usually different
    reconstruction families, so every hunk in the diff is a guess about which edit
    caused the gain.  A pair one or two hunks apart is a CONTROLLED comparison - the
    edit is the only variable - which is what makes a mined rule evidence rather than
    coincidence.
    """
    con = connect()
    try:
        rows = [dict(r) for r in con.execute(
            """SELECT bm.unit, bm.sha1, bm.seq_exact, bm.folded_exact, bm.size_equal,
                      w.src
               FROM body_measure bm
               JOIN w_cand_src w ON w.unit=bm.unit AND w.sha1=bm.sha1
               WHERE bm.seq_exact IS NOT NULL""")]
    finally:
        con.close()
    by_unit: dict[str, list[dict]] = {}
    for row in rows:
        by_unit.setdefault(row["unit"], []).append(row)
    out = []
    for unit, group in by_unit.items():
        # One row per body; the newest measurement of the best recipe wins.
        unique: dict[str, dict] = {}
        for row in group:
            prev = unique.get(row["sha1"])
            if prev is None or (row["seq_exact"] or 0) > (prev["seq_exact"] or 0):
                unique[row["sha1"]] = row
        bodies = sorted(unique.values(),
                        key=lambda r: ((r["size_equal"] or 0), (r["folded_exact"] or 0),
                                       (r["seq_exact"] or 0)), reverse=True)[:8]
        for i, good in enumerate(bodies):
            for bad in bodies[i + 1:]:
                if size_equal_only and not (good["size_equal"] and bad["size_equal"]):
                    continue
                gain = ((good["seq_exact"] or 0) - (bad["seq_exact"] or 0))
                if gain < min_gain:
                    continue
                hunks = _hunks(bad["src"], good["src"])
                if not hunks or len(hunks) > max_hunks:
                    continue
                out.append({"unit": unit, "gain": gain, "hunks": len(hunks),
                            "best": good, "worst": bad})
    out.sort(key=lambda r: (-r["gain"], r["hunks"]))
    return out[:limit]


def mine(limit: int = 300, min_gain: float = 5.0, top: int = 25,
         register: bool = False, scope: str = "", size_equal_only: bool = True) -> dict:
    """Derive verified rules from stored body pairs, dedupe, rank, optionally register."""
    found: dict[tuple[str, str], dict] = {}
    considered = accepted = 0
    pair_rows = pairs(limit=limit, min_gain=min_gain, size_equal_only=size_equal_only)
    for pair in pair_rows:
        base_text = pair["worst"]["src"]
        win_text = pair["best"]["src"]
        for find, replace in _hunks(base_text, win_text):
            considered += 1
            rule = generalize(find, replace)
            if not rule:
                continue
            if not verify(rule, base_text, win_text):
                continue
            accepted += 1
            key = (rule["pattern"], rule["replacement"])
            row = found.setdefault(key, {**rule, "units": [], "gain": 0.0})
            if pair["unit"] not in row["units"]:
                row["units"].append(pair["unit"])
                row["gain"] += pair["gain"]
    rules = sorted(found.values(), key=lambda r: (-len(r["units"]), -r["gain"], r["groups"]))
    registered, skipped = [], 0
    con = connect()
    try:
        now = time.time()
        for row in rules[:top]:
            # Stable across processes: Python's `hash` is salted per run, so a
            # re-mine would invent a new name for the same rule and the library
            # would accumulate duplicates instead of updating one row.
            import hashlib  # noqa: PLC0415
            digest = hashlib.sha1((row["pattern"] + "\0" + row["replacement"])
                                  .encode()).hexdigest()[:12]
            name = "mined:" + re.sub(r"\W+", "", row["pattern"])[:16] + ":" + digest
            already = con.execute("SELECT 1 FROM permute_strategy WHERE name=?",
                                  (name,)).fetchone()
            if register and not already:
                try:
                    from handlers.permute import permute_add_strategy  # noqa: PLC0415
                    permute_add_strategy(
                        name, "spelling",
                        {"pattern": row["pattern"], "replacement": row["replacement"]},
                        notes=f"mined from {len(row['units'])} unit(s), verified to reproduce "
                              f"the winning body",
                        scope=scope, evidence=", ".join(row["units"][:4]))
                    registered.append(name)
                except Exception as exc:  # noqa: BLE001 - a refused rule is data
                    skipped += 1
                    row["refused"] = f"{type(exc).__name__}: {exc}"[:200]
            con.execute(
                "INSERT OR REPLACE INTO rule_mine(pattern, replacement, rule, units, "
                "n_units, total_gain, registered, ts) VALUES (?,?,?,?,?,?,?,?)",
                (row["pattern"], row["replacement"], name,
                 json.dumps(row["units"][:20]), len(row["units"]), row["gain"],
                 1 if name in registered else 0, now))
        con.commit()
    finally:
        con.close()
    return {"pairs": len(pair_rows),
            "hunks": considered, "rules_verified": accepted,
            "distinct_rules": len(rules), "registered": registered,
            "refused": skipped,
            "top": [{"pattern": r["pattern"][:220], "replacement": r["replacement"][:220],
                     "units": r["units"][:4], "n_units": len(r["units"]),
                     "gain": round(r["gain"], 1), "groups": r["groups"]}
                    for r in rules[:top]],
            "note": "a rule is kept only when it reproduces the winning body exactly"}


def report(limit: int = 20) -> dict:
    """Which registered rules compound, which only ever broke, and what was mined."""
    con = connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT s.name, s.kind, s.scope, s.evidence, COALESCE(SUM(e.tries),0) tries, "
            "       COALESCE(SUM(e.fixed),0) fixed, COALESCE(SUM(e.broke),0) broke, "
            "       COALESCE(MAX(e.best_pass),0) best_pass, s.author "
            "FROM permute_strategy s LEFT JOIN permute_effect e ON e.strategy=s.name "
            "WHERE s.kind IN ('edit','spelling','transform') "
            "GROUP BY s.name, s.kind, s.scope, s.evidence, s.author "
            "ORDER BY (fixed-broke) DESC LIMIT ?",
            (max(1, min(int(limit), 200)),))]
        mined = [dict(r) for r in con.execute(
            "SELECT rule, n_units, total_gain, registered, units FROM rule_mine "
            "ORDER BY n_units DESC, total_gain DESC LIMIT ?",
            (max(1, min(int(limit), 200)),))]
    finally:
        con.close()
    winners = [r for r in rows if r["fixed"] > r["broke"] and r["tries"]]
    losers = [r for r in rows if r["broke"] > r["fixed"] and r["tries"] >= 10]
    return {"compounding": winners[:limit], "only_broke": losers[:limit],
            "mined": mined, "counts": {"strategies": len(rows),
                                       "compounding": len(winners),
                                       "only_broke": len(losers)}}


def self_test() -> int:
    """The miner must accept a transferable rule and reject the two traps."""
    failures = []
    base = '    x = M2C_FIELD(arg0, u8 *, 0x0);\n'
    win = '    x = *(u8 *) arg0;\n'
    rule = None
    for find, replace in _hunks(base, win):
        rule = generalize(find, replace)
    if not rule:
        failures.append("a transferable M2C_FIELD rewrite was refused")
    elif not verify(rule, base, win):
        failures.append("accepted rule does not reproduce the winning body")
    elif "arg0" in rule["pattern"]:
        failures.append("rule did not parameterise the unit-specific identifier")
    # Trap 1: a deleted constant.  Capturing `0` and not using it would make the rule
    # rewrite an arbitrary comparison into `!x`.
    b1, w1 = ('void f(void) {\n    if (arg0 == 0) {\n        temp_r3 = 1;\n    }\n}\n',
              'void f(void) {\n    if (!arg0) {\n        temp_r3 = 1;\n    }\n}\n')
    for find, replace in _hunks(b1, w1):
        r = generalize(find, replace)
        if r and re.search(r"\{g\d+\}", r["replacement"]) and "0" in r["pattern"]:
            ok = re.search(r"\(\?P<g\d+>-?\\d", r["pattern"])
            if ok:
                failures.append("rule captured the deleted constant")
    # Trap 2: an offset rewritten to a literal (`unk1404`) must keep that offset
    # LITERAL in the pattern.  Capturing it and writing the literal anyway would make
    # the rule rewrite any offset into `unk1404`; keeping it literal makes the rule
    # narrow but correct, because it can only fire on the offset it was mined from.
    b2 = '    temp_r31 = M2C_FIELD(arg1, s32 *, 0x1404) + var_r28;\n'
    w2 = '    temp_r31 = (s32) (arg1->unk1404 + var_r28);\n'
    for find, replace in _hunks(b2, w2):
        r = generalize(find, replace)
        if r and "0x1404" not in r["pattern"]:
            failures.append("rule captured an offset it then rewrote to a literal")
    if not isinstance(pairs(limit=1), list):
        failures.append("pairs() did not return a list")
    print(json.dumps({"self_test": "fail" if failures else "ok", "failures": failures},
                     indent=1))
    return 1 if failures else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--mine", action="store_true")
    ap.add_argument("--register", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--limit", type=int, default=300)
    ap.add_argument("--min-gain", type=float, default=5.0)
    ap.add_argument("--top", type=int, default=25)
    ap.add_argument("--scope", default="")
    ap.add_argument("--allow-size-change", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        return self_test()
    if a.report:
        out = report()
    else:
        out = mine(limit=a.limit, min_gain=a.min_gain, top=a.top,
                   register=a.register, scope=a.scope,
                   size_equal_only=not a.allow_size_change)
    print(json.dumps(out, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
