#!/usr/bin/env python3
"""The permuter: a shared trial lab for function bodies, edits and generated permutation
spaces, with a per-word causal ledger so every try pays for the next.

Three input modes (all measured through the install chain, all cached):
  * bodies  - full replacement bodies for one unit (fast idea testing)
  * edits   - find/replace patches on a base body, singly or pairwise (combinations)
  * run     - named strategies from the DB: decl_order, decl_insert, array_size, edit,
              plus any agent-contributed kind

The ledger is the point: every trial records which instruction offsets it FIXED, which it
BROKE, and which are still bad - relative to the base body - so later plans can rank the
axes that historically fixed the words still standing, and so co-fixed word pairs are
known. Rows land in permute_try / permute_word / permute_pair; a passing trial also writes
finding_unit rows so the diff tools surface it on the exact word.

Nothing here installs. A trial that passes returns the winning source path under
scratch/permute/ plus a ready manifest row; the caller gates and submits.
"""
from __future__ import annotations

import concurrent.futures
import hashlib
import itertools
import json
import os
import re
import sqlite3
import time
from pathlib import Path

import match as M
import paths
from permute_kinds import RECIPE_KINDS, RECALL_KINDS, strategy_kind_reason

# DEFECT #1604: skip the compile when body_measure already holds this exact cell and the
# recorded body cannot install.  `measure()` downstream serves the same memo row from the
# source path, so the trial, its tuple and its ledger row are unchanged - only the duplicate
# compiler/diff invocation disappears.  Set SFA_PERMUTE_BODY_MEMO=0 to restore the old path.
BODY_MEMO_SKIP = os.environ.get("SFA_PERMUTE_BODY_MEMO", "1") != "0"


# ---------------------------------------------------------------- storage

def _connect():
    con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=60)
    con.execute("PRAGMA busy_timeout=120000")
    con.row_factory = sqlite3.Row
    try:
        con.execute("PRAGMA journal_mode=WAL")
        con.execute("PRAGMA journal_size_limit=268435456")  # cap a post-VACUUM WAL
    except Exception:  # noqa: BLE001 - already WAL, or a lock holder; busy_timeout covers it
        pass
    con.execute("CREATE TABLE IF NOT EXISTS permute_strategy ("
                "name TEXT PRIMARY KEY, kind TEXT, params TEXT, notes TEXT, "
                "author TEXT, ts REAL, scope TEXT DEFAULT '', evidence TEXT DEFAULT '')")
    con.execute("CREATE TABLE IF NOT EXISTS permute_try ("
                "try_hash TEXT PRIMARY KEY, unit TEXT, module TEXT, kind TEXT, "
                "base_hash TEXT, payload TEXT, compiler TEXT, flags TEXT, pct REAL, "
                "diff_count INTEGER, ok INTEGER, verdict TEXT, fixed_json TEXT, "
                "broke_json TEXT, still_json TEXT, author TEXT, ts REAL, "
                "strategy TEXT DEFAULT '', scope TEXT DEFAULT '')")
    con.execute("CREATE TABLE IF NOT EXISTS permute_word ("
                "try_hash TEXT, unit TEXT, off INTEGER, retail TEXT, cand TEXT, "
                "klass TEXT, state TEXT, axes TEXT, ts REAL, strategy TEXT DEFAULT '')")
    con.execute("CREATE TABLE IF NOT EXISTS permute_effect ("
                "strategy TEXT, scope TEXT, tries INTEGER DEFAULT 0, "
                "fixed INTEGER DEFAULT 0, broke INTEGER DEFAULT 0, "
                "best_pass REAL DEFAULT 0, last_ts REAL, PRIMARY KEY (strategy, scope))")
    con.execute("CREATE TABLE IF NOT EXISTS permute_pair ("
                "unit TEXT, off_a INTEGER, off_b INTEGER, kind TEXT, n INTEGER, "
                "last_ts REAL, PRIMARY KEY (unit, off_a, off_b, kind))")
    con.execute("CREATE TABLE IF NOT EXISTS shape_store ("
                "shape_hash TEXT PRIMARY KEY, kind TEXT, skeleton TEXT, n_units INTEGER, "
                "normalizer_version INTEGER, ts REAL)")
    con.execute("CREATE TABLE IF NOT EXISTS unit_shape ("
                "unit TEXT, source_hash TEXT, shape_hash TEXT, kind TEXT, pct REAL, "
                "recipe TEXT, ts REAL, PRIMARY KEY (unit, source_hash, shape_hash))")
    con.execute("CREATE TABLE IF NOT EXISTS shape_fix ("
                "shape_hash TEXT, transform TEXT, evidence_unit TEXT, fixed_json TEXT, "
                "recipe TEXT, confidence TEXT, ts REAL, PRIMARY KEY (shape_hash, transform))")
    con.execute("CREATE INDEX IF NOT EXISTS idx_pw_unit ON permute_word(unit, off)")
    con.execute("CREATE INDEX IF NOT EXISTS idx_pe_scope ON permute_effect(scope)")
    # additive migration for databases created before the strategy/scope columns existed
    for table, cols in (("permute_strategy", ("scope", "evidence")),
                        ("permute_try", ("strategy", "scope", "seq_exact",
                                          "folded_exact")),
                        ("permute_word", ("strategy",))):
        have = {r[1] for r in con.execute(f"PRAGMA table_info({table})")}
        for c in cols:
            if c not in have:
                con.execute(f"ALTER TABLE {table} ADD COLUMN {c} TEXT DEFAULT ''")
    return con


def _hash(*parts) -> str:
    h = hashlib.sha1()
    for p in parts:
        h.update(str(p).encode())
        h.update(b"\x1f")
    return h.hexdigest()[:20]


SEED_STRATEGIES = [
    ("decl_order", "decl_order", {}, "enumerate the declaration order of the function's "
                                     "locals (first-declared gets the lowest r1 offset)"),
    ("decl_insert_u32_last", "decl_insert", {"decl": "u32 b0;", "pos": "last"},
     "append an unused u32 local declared last (moves a consuming temp's home upward)"),
    ("array_grow4", "array_size", {"delta": 4}, "grow every local array by 4 bytes"),
    ("array_shrink4", "array_size", {"delta": -4}, "shrink every local array by 4 bytes"),
    ("spellings", "spellings", {},
     "semantics-preserving spelling rewrites at each expression site (!x vs x==0, masks vs "
     "~k, &a[0] vs a, *p vs p[0], casts, -> vs (*)., comparison operand swap, addition "
     "order), singly and in pairs"),
    ("vtable_order", "vtable_order", {},
     "permute the order of a class's `virtual` declarations (slot order = declaration order)"),
    ("member_order", "member_order", {},
     "permute the order of a class's data members (offsets = declaration order)"),
    ("ctor_init_order", "ctor_init", {},
     "permute a constructor's member-initializer list order"),
    ("class_rename", "class_name", {"old": "CBase", "new": "CBase2"},
     "rename a class token (changes every mangled symbol; prove with cpp_mangling)"),
]


def _run_tx(con, fn):
    """Run a write batch, retrying on SQLITE_BUSY with a FRESH connection.

    Under three lanes writing ledgers + installs, `busy_timeout` alone can still surface
    SQLITE_BUSY immediately (a same-process open transaction is a common cause). A retry loop
    that rolls back, reconnects and replays the batch is the only version that never loses a
    measured result.
    """
    try:
        fn(con)
        con.commit()
        return
    except sqlite3.OperationalError as exc:
        if "locked" not in str(exc):
            raise
        try:
            con.rollback()
        except Exception:  # noqa: BLE001
            pass
    last = None
    for attempt in range(12):
        time.sleep(2 + attempt)
        con2 = _connect()
        try:
            fn(con2)
            con2.commit()
            return
        except sqlite3.OperationalError as exc:
            last = exc
            try:
                con2.rollback()
            except Exception:  # noqa: BLE001
                pass
            if "locked" not in str(exc):
                raise
        finally:
            con2.close()
    raise last


def _seed(con):
    # seeding is a WRITE; a read tool must not contend with lane writers just to check it.
    # INSERT OR IGNORE per row: a pool that predates a new transform must still receive it.
    n = con.execute("SELECT COUNT(*) FROM permute_strategy").fetchone()[0]
    if n:
        def add_missing(c):
            for name in TRANSFORMS:
                c.execute("INSERT OR IGNORE INTO permute_strategy"
                          "(name, kind, params, notes, author, ts, scope, evidence) "
                          "VALUES (?,?,?,?,?,?,?,?)",
                          (f"transform:{name}", "transform", json.dumps({"name": name}),
                           f"semantic transform '{name}' (transfers across units)", "seed",
                           time.time(), "", ""))
        _run_tx(con, add_missing)
        return

    def ins(c):
        for name, kind, params, notes in SEED_STRATEGIES:
            c.execute("INSERT OR IGNORE INTO permute_strategy"
                      "(name, kind, params, notes, author, ts, scope, evidence) "
                      "VALUES (?,?,?,?,?,?,?,?)",
                      (name, kind, json.dumps(params), notes, "seed", time.time(), "", ""))
        for name in TRANSFORMS:
            c.execute("INSERT OR IGNORE INTO permute_strategy"
                      "(name, kind, params, notes, author, ts, scope, evidence) "
                      "VALUES (?,?,?,?,?,?,?,?)",
                      (f"transform:{name}", "transform", json.dumps({"name": name}),
                       f"semantic transform '{name}' (transfers across units)", "seed",
                       time.time(), "", ""))
    _run_tx(con, ins)


# ---------------------------------------------------------------- classification helpers

def _word_map(rows) -> dict[int, tuple[str, str, str]]:
    from handlers.prototyping import _classify_pair  # noqa: PLC0415
    out = {}
    for r in rows:
        try:
            off = int(r["offset"], 16)
        except (KeyError, ValueError):
            continue
        out[off] = (r.get("retail", ""), r.get("candidate", ""),
                    _classify_pair(r.get("candidate", ""), r.get("retail", "")) or "semantic")
    return out


def _measure(unit: str, src: str, compiler: str | None, flags: list[str] | None,
             post: str = ""):
    """Score one body. `post` is the fixer chain the ranking should use.

    DEFECT #1059: every trial was measured with post="" - the RAW body - so a unit whose
    exactness lives in its chain (E450: seq 76.84 raw vs 86.16 with the chain) was ranked on a
    number that could never close it. Callers that know the unit's chain now pass it.
    """
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import insn_diff as ID  # noqa: PLC0415
    out = prepare_candidate(unit, src, compiler, flags, post or "")
    if not out.get("built"):
        return {"built": False, "error": (out.get("error") or "")[-800:],
                "cpp_mode": out.get("cpp_mode") or {}}
    d = ID.diff(Path(out["obj"]), Path(out["retail"]), limit=100000)
    try:
        import body_report as _BR  # noqa: PLC0415
        _m = _BR.metrics(Path(out["obj"]), Path(out["retail"]))
        seq_exact, folded_exact = _m["seq_exact"], _m["folded_exact"]
        size_equal, size = _m["size_equal"], _m["size"]
    except Exception:  # noqa: BLE001
        seq_exact = folded_exact = size_equal = size = None
    words = _word_map(d.get("first_differences") or [])
    cpp = out.get("cpp_mode") or {}
    missing = cpp.get("missing_exports") or []
    return {"built": True, "obj": out["obj"], "retail": out["retail"],
            "score": out["score"], "compiler": out["compiler"], "flags": out["flags"],
            "pct": d["text_pct"], "seq_exact": seq_exact, "folded_exact": folded_exact,
            "size_equal": size_equal, "size": size,
            "pct_means": "positional; seq_exact/folded_exact are the aligned measures",
            "diff_count": d["difference_count"],
            "words": words, "cpp_mode": cpp,
            "ok": bool(out["score"].get("ok")) and bool(out.get("post_ok", True))
                  and not missing,
            "verdict": ((f"does not define retail symbol(s) {missing[:3]} (needs extern \"C\")"
                         if missing else "")
                        or ("press" if not words else
                            f"{len(words)} bad word(s): " +
                            ", ".join(", ".join(w[:2]) for _, w in list(enumerate(
                                words.values()))[:3])))}


def record_trial(unit: str, module: str, kind: str, base_hash: str, label: str,
                 comp: str | None, flags: list[str] | None, res: dict,
                 base_words: dict, strategy: str = "", scope: str = "",
                 author: str = "mcp", base_text: str | None = None,
                 winner_text: str | None = None) -> dict:
    """Public ledger writer, shared by every tool that measures a variant.

    try_body and the permute_* modes all call this, so an idea tested anywhere lands in
    permute_try / permute_word / permute_effect and teaches the next unit. A passing
    single-line edit is auto-promoted into the strategy pool.
    """
    con = _connect()
    try:
        delta = _ledger(con, unit, module, kind, base_hash, label, comp, flags, res,
                        base_words, author, strategy=strategy, scope=scope)
        promo = None
        if res.get("ok") and base_text is not None and winner_text is not None:
            promo = _auto_promote(con, unit, module, label, base_text, winner_text)
        return {**delta, "promoted": promo}
    finally:
        con.close()


def _ledger(con, unit, module, kind, base_hash, payload, comp, flags, res, base_words,
            author, strategy="", scope=""):
    """Write one trial and its per-word rows; return the delta sets.

    The write batch goes through _run_tx: a lost ledger row is a measurement nobody can reuse.
    """
    fixed = sorted(set(base_words) - set(res["words"]))
    broke = sorted(set(res["words"]) - set(base_words))
    still = sorted(set(res["words"]))
    try_hash = _hash(unit, base_hash, payload, comp, flags)
    now = time.time()

    def write(c):
        c.execute(
            "INSERT OR REPLACE INTO permute_try (try_hash, unit, module, kind, base_hash, "
            "payload, compiler, flags, pct, diff_count, ok, verdict, fixed_json, broke_json, "
            "still_json, author, ts, strategy, scope, seq_exact, folded_exact) "
            "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (try_hash, unit, module, kind, base_hash, payload, comp or "",
             " ".join(flags or []), res.get("pct"), res.get("diff_count"),
             1 if res.get("ok") else 0, res.get("verdict", ""), json.dumps(fixed),
             json.dumps(broke), json.dumps(still), author, now, strategy, scope,
             res.get("seq_exact"), res.get("folded_exact")))
        for off in still:
            retail, cand, klass = res["words"][off]
            state = "broke" if off not in base_words else "bad"
            c.execute("INSERT INTO permute_word VALUES (?,?,?,?,?,?,?,?,?,?)",
                      (try_hash, unit, off, retail, cand, klass, state, payload, now,
                       strategy))
        for off in fixed:
            retail, _cand, klass = base_words[off]
            c.execute("INSERT INTO permute_word VALUES (?,?,?,?,?,?,?,?,?,?)",
                      (try_hash, unit, off, retail, "", klass, "fixed", payload, now,
                       strategy))
        # cross-unit yield: the strategy's running record per scope. This is what lets the
        # next unit start from what worked elsewhere instead of a fresh enumeration.
        if strategy:
            c.execute(
                "INSERT INTO permute_effect(strategy, scope, tries, fixed, broke, best_pass, "
                "last_ts) VALUES (?,?,1,?,?,?,?) ON CONFLICT(strategy, scope) DO UPDATE SET "
                "tries=tries+1, fixed=fixed+excluded.fixed, broke=broke+excluded.broke, "
                "best_pass=MAX(best_pass, excluded.best_pass), last_ts=excluded.last_ts",
                (strategy, scope, len(fixed), len(broke),
                 100.0 if res.get("ok") else (res.get("pct") or 0.0), now))
        for a, b in itertools.combinations(fixed, 2):
            c.execute("INSERT INTO permute_pair VALUES (?,?,?,?,1,?) "
                      "ON CONFLICT(unit,off_a,off_b,kind) DO UPDATE SET n=n+1, last_ts=?",
                      (unit, a, b, "cofix", now, now))
        for a in fixed:
            for b in broke:
                lo, hi = sorted((a, b))
                c.execute("INSERT INTO permute_pair VALUES (?,?,?,?,1,?) "
                          "ON CONFLICT(unit,off_a,off_b,kind) DO UPDATE SET n=n+1, "
                          "last_ts=?", (unit, lo, hi, "conflict", now, now))
        if res.get("ok"):
            for off in fixed:
                retail, _cand, klass = base_words[off]
                c.execute(
                    "INSERT INTO finding_unit(ts, module, unit, klass, off, topic, claim, "
                    "evidence, confidence, recipe, source, wave, author) "
                    "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (now, module, unit, klass or "general", off, "wave:permuter",
                     f"permuter fixed word {off:#x} (retail: {retail})",
                     f"kind={kind} payload={payload}", "high",
                     f"{comp} {' '.join(flags or [])}", source_hint(payload), "permuter",
                     author))

    _run_tx(con, write)
    return {"try_hash": try_hash, "fixed": fixed, "broke": broke, "still": still}


def source_hint(payload: str) -> str:
    return payload[:120]


# ---------------------------------------------------------------- variant generation

_DECL = re.compile(r"^\s+(?:(?:const|volatile|static)\s+)*"
                   r"(?:unsigned\s+|signed\s+)?(?:char|short|int|long|float|double|"
                   r"u8|s8|u16|s16|u32|s32|f32|f64|void|struct\s+\w+|[A-Z]\w*)"
                   # An INITIALISED declaration (`u32 newsize = req + 0x20;`) used to break
                   # the block: the tail class excluded `=`, so the first line failed and the
                   # whole decl_order strategy generated nothing (lane43 hand-built 24 orders
                   # because of it).
                   r"[\w\s\*\[\]]+(?:=[^;]*)?;\s*$")


def _decl_block(text: str, name: str | None = None) -> tuple[int, int, list[str]] | None:
    """(start, end, decl lines) for the named function's leading declaration block.

    The first `{` in a file is usually a struct or a helper function, so the target is
    located by the unit's own name: find `<name>(`, then the next `{`, then the run of
    declaration lines after it.
    """
    pos = 0
    if name:
        m = re.search(r"\b" + re.escape(name) + r"\s*\(", text)
        if m:
            pos = m.end()
    brace = text.find("{", pos)
    if brace < 0:
        return None
    start = text.find("\n", brace)
    if start < 0:
        return None
    start += 1
    lines = []
    end = start
    for line in text[start:].splitlines(keepends=True):
        if _DECL.match(line):
            lines.append(line)
            end += len(line)
        else:
            break
    return (start, end, lines) if lines else None


def _normalise_flags_sets(flags_sets):
    """Accept BOTH spellings of `flags_sets`.

    The documented form is a list of flag lists, but a nested array can fail in a client layer
    before it reaches the server ("The called value is not a function", lane242 #730), so a flat
    list of "flag set" STRINGS is accepted too - each element split on whitespace.
    """
    if not flags_sets:
        return None
    out = []
    for item in flags_sets:
        if isinstance(item, str):
            out.append(item.split())
        elif isinstance(item, (list, tuple)):
            out.append([str(x) for x in item])
        else:
            out.append([str(item)])
    return out


def _gen_decl_order(text: str, budget: int, name: str | None = None):
    blk = _decl_block(text, name)
    if not blk:
        return []
    start, end, lines = blk
    out = []
    for i, perm in enumerate(itertools.permutations(lines)):
        if i >= budget:
            break
        out.append((f"decl{i}", text[:start] + "".join(perm) + text[end:]))
    return out


def _gen_decl_insert(text: str, params: dict, budget: int, name: str | None = None):
    blk = _decl_block(text, name)
    if not blk:
        return []
    start, end, lines = blk
    decl = params.get("decl", "u32 b0;")
    if not decl.strip().endswith(";"):
        decl = decl.rstrip() + ";"
    pos = params.get("pos", "last")
    body = "".join(lines)
    if pos == "last":
        new = body + ("" if body.endswith("\n") else "\n") + "    " + decl + "\n"
    else:
        k = max(0, min(int(pos), len(lines)))
        new = "".join(lines[:k]) + "    " + decl + "\n" + "".join(lines[k:])
    return [("insert", text[:start] + new + text[end:])]


def _gen_array(text: str, params: dict, budget: int):
    delta = int(params.get("delta", 4))
    out = []
    for i, m in enumerate(re.finditer(r"\b(\w+)\s*\[\s*(\d+)\s*\]", text)):
        if i >= budget:
            break
        n = int(m.group(2)) + delta
        if n < 1 or n > 0x4000:
            continue
        rep = f"{m.group(1)}[{n}]"
        out.append((f"arr{i}_{delta:+d}", text[:m.start()] + rep + text[m.end():]))
    return out


# ---------------------------------------------------------------- semantic transforms
#
# Transforms are named source rewrites that TRANSFER between units, unlike a textual
# find/replace (which only works where the exact text exists). Each is measured knowledge
# from a closed unit: const pointer params, u32 counters, chained assignment, branch
# polarity, volatile index locals. They are applied structurally and compile-verified.

_T_PTR_PARAM = re.compile(r"(\b(?:const\s+)?(?:u8|s8|u16|s16|u32|s32|f32|f64|void|char|int)\s*)\*(\s*)(\w+)")


def _t_const_param(text: str, budget: int):
    out = []
    sig = re.search(r"^[^\n]*\(([^)]*)\)\s*\{", text, re.MULTILINE)
    if not sig:
        return out
    args = sig.group(1)
    for m in _T_PTR_PARAM.finditer(args):
        if "const" in m.group(1):
            continue
        new_args = args[:m.start()] + m.group(1) + "const *" + m.group(2) + m.group(3) + args[m.end():]
        if new_args == args:
            continue
        out.append((f"const:{m.group(3)}", text[:sig.start(1)] + new_args + text[sig.end(1):]))
        if len(out) >= budget:
            break
    return out


def _t_u32_counter(text: str, budget: int):
    loops = re.findall(r"for\s*\(\s*(\w+)\s*=", text)
    out = []
    for var in dict.fromkeys(loops):
        pat = re.compile(r"\b(?:s32|int|s16)\s+(" + re.escape(var) + r")\b")
        m = pat.search(text)
        if not m:
            continue
        new = text[:m.start()] + "u32 " + m.group(1) + text[m.end():]
        out.append((f"u32:{var}", new))
        if len(out) >= budget:
            break
    return out


def _t_chained_assign(text: str, budget: int):
    out = []
    rx = re.compile(r"(\b\w+)\s*=\s*(0|-1|1);\s*\n(\s*)(\w+(?:\[[^\]]*\])?(?:->\w+)?)\s*=\s*\1\s*;")
    for m in rx.finditer(text):
        rep = f"{m.group(4)} = {m.group(1)} = {m.group(2)};"
        new = text[:m.start()] + rep + text[m.end():]
        out.append((f"chain:{m.group(1)}", new))
        if len(out) >= budget:
            break
    return out


def _t_branch_polarity(text: str, budget: int):
    out = []
    rx = re.compile(r"if\s*\(([^()]+)\)\s*\{\n(.*?)\n(\s*)\}\s*\n\s*return\s+(\w+);", re.S)
    for m in rx.finditer(text):
        cond, body, ret = m.group(1).strip(), m.group(2), m.group(4)
        ind = m.group(3) + "    "
        new_body = "\n".join(ind + ln.strip() for ln in body.splitlines() if ln.strip())
        rep = f"if (!({cond})) {{\n{ind}return {ret};\n{m.group(3)}}}\n{new_body}"
        new = text[:m.start()] + rep + text[m.end():]
        out.append(("polarity", new))
        if len(out) >= budget:
            break
    return out


def _t_volatile_index(text: str, budget: int):
    out = []
    idx_vars = set(re.findall(r"\[(\w+)\]", text))
    for var in sorted(idx_vars):
        m = re.search(r"\bu8\s+(" + re.escape(var) + r")\b", text)
        if not m:
            continue
        new = text[:m.start()] + "volatile u8 " + m.group(1) + text[m.end():]
        out.append((f"volatile:{var}", new))
        if len(out) >= budget:
            break
    return out


def _t_restrict_alias(text: str, budget: int):
    """Add __restrict to every pointer param and alias param0 into a local.

    Measured lever (m8 fn_11_2B1DC/1E9B0/1FC00, one fix for all three): retail homes
    r31=param0, r30=param2, r29=param1 and plain sources emit the reverse. Neither half
    works alone (alias-only 62.71%, restrict-only 71.19%, both 100%). The alias is
    load-bearing for the home assignment, so both edits are one transform.
    """
    sig = re.search(r"^([A-Za-z_][\w\s]*?)\s+(\w+)\s*\(([^)]*)\)\s*\{", text, re.MULTILINE)
    if not sig:
        return []
    params = [p.strip() for p in sig.group(3).split(",")]
    ptr = [(i, p) for i, p in enumerate(params) if "*" in p]
    if not ptr or budget < 1:
        return []
    new_params = []
    for i, p in enumerate(params):
        if "*" in p and "__restrict" not in p:
            p = p.replace("*", "* __restrict ", 1).replace("* __restrict  ", "* __restrict ")
        new_params.append(p)
    first_i, first = ptr[0]
    m = re.search(r"([A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*)\s*\*+\s*([A-Za-z_]\w*)\s*$", first)
    if not m:
        return []
    base_type, p0 = m.group(1), m.group(2)
    body = text[sig.end():]
    alias = "self"
    while re.search(r"\b" + alias + r"\b", body) or alias in new_params[0]:
        alias += "_"
    body = re.sub(r"\b" + re.escape(p0) + r"\b", alias, body)
    head = (text[:sig.start()] + sig.group(1) + " " + sig.group(2) + "("
            + ", ".join(new_params) + ") {")
    out = [(f"restrict_alias:{p0}",
            head + "\n    " + base_type + " *" + alias + " = " + p0 + ";" + body)]
    return out[:budget]


#: A local declaration m2c/lift emits, without the aligned(16) the retail frame may need.
_DECL = re.compile(
    r"^(?P<ind>[ \t]+)(?P<ty>(?:const[ \t]+)?[A-Za-z_]\w*(?:[ \t]+[A-Za-z_]\w*)*)"
    r"(?P<ptr>[ \t]*\*+)?"                                # pointers are not stack objects
    r"(?P<sp>[ \t]+)(?P<name>[A-Za-z_]\w*)(?P<arr>\s*\[[^\]]*\])?[ \t]*;[ \t]*$",
    re.MULTILINE)


def _t_aligned16_local(text: str, budget: int):
    """Declare stack locals __attribute__((aligned(16))) - the clrlwi/subfic/stwux frame.

    Measured across two extab waves: retail's `clrlwi rX,r1,0 / mr r12,r1 / subfic /
    stwux r1,r1,rX` prologue is a 16-byte-aligned LOCAL, not a big frame, and a body
    without it sits exactly 4 words short with every stack displacement 0x10 low. 252
    units in the tree carry the shape. One variant per declaration plus one that aligns
    them all, because which local needs the alignment is the unknown.
    """
    out = []
    sites = [m for m in _DECL.finditer(text) if not m.group("ptr")
             and "aligned" not in m.group(0)]
    for m in sites:
        rep = (f"{m.group('ind')}{m.group('ty')} __attribute__((aligned(16)))"
               f"{m.group('sp')}{m.group('name')}{m.group('arr') or ''};")
        out.append((f"aligned16:{m.group('name')}",
                    text[:m.start()] + rep + text[m.end():]))
        if len(out) >= budget:
            return out
    if len(sites) > 1 and len(out) < budget:
        # All of them at once: an 8-byte temp quartet is declared reverse-order and the
        # frame only reproduces when every member of the block is aligned.
        new = text
        for m in reversed(sites):
            rep = (f"{m.group('ind')}{m.group('ty')} __attribute__((aligned(16)))"
                   f"{m.group('sp')}{m.group('name')}{m.group('arr') or ''};")
            new = new[:m.start()] + rep + new[m.end():]
        out.append(("aligned16:all", new))
    return out[:budget]


_GLOBAL_PTR_LOCAL = re.compile(
    r"^[ \t]+u8[ \t]*\*(?P<v>[A-Za-z_]\w*)[ \t]*=[ \t]*\([ \t]*u8[ \t]*\*[ \t]*\)"
    r"[ \t]*(?P<g>lbl_\w+)[ \t]*;[ \t]*\n", re.MULTILINE)


def _t_global_direct(text: str, budget: int):
    """Drop a `u8 *p = (u8 *)lbl_X;` indirection so the TYPED GLOBAL is the base.

    Retail re-materialises `lis+addi` per use and keeps 4 GPRs; a byte-pointer local
    makes MWCC hold the base live instead, which costs a callee-saved register (one unit
    lost its whole `stmw` this way). Substituting the global back into every use is the
    transferable half of that lever - the other half is the struct type, which the body
    already carries through M2C_FIELD.
    """
    out = []
    for m in _GLOBAL_PTR_LOCAL.finditer(text):
        v, g = m.group("v"), m.group("g")
        rest = text[m.end():]
        if not re.search(r"\b" + re.escape(v) + r"\b", rest):
            continue
        # Only the base position: `M2C_FIELD(p, T *, ...)`, `*(T *)(p + k)`.
        new = re.sub(r"(M2C_FIELD\(\s*)" + re.escape(v) + r"(\s*,)", r"\1" + g + r"\2", rest)
        new = re.sub(r"(\(\s*(?:s8|u8|s16|u16|s32|u32|f32|f64|void)\s*\*\s*\)\s*\(\s*)"
                     + re.escape(v) + r"\b", r"\1" + g, new)
        if v in new:
            continue  # still used as a value, not just a base: not this transform
        out.append((f"global_direct:{v}", text[:m.start()] + new))
        if len(out) >= budget:
            break
    return out


_STORE = re.compile(r"^(?P<ind>[ \t]+)(?P<lhs>[^;\n]+?)[ \t]*=[ \t]*(?P<val>[^;\n]+);[ \t]*$",
                    re.MULTILINE)


def _store_base(lhs: str) -> str:
    lhs = lhs.strip()
    if lhs.startswith("M2C_FIELD("):
        inner = lhs[len("M2C_FIELD("):]
        depth, cut = 0, len(inner)
        for i, ch in enumerate(inner):
            if ch in "([":
                depth += 1
            elif ch in ")]":
                depth -= 1
            elif ch == "," and depth == 0:
                cut = i
                break
        return inner[:cut].strip()
    for sep in ("->", "."):
        if sep in lhs:
            return lhs.split(sep, 1)[0].strip()
    return ""


def _t_dead_store_guard(text: str, budget: int):
    """`X->a = 0;` followed by `X->b = 0;` on the same base -> guard the second store.

    Retail keeps a `b +8` over a dead store (a store whose guard is the zero it just
    wrote, which MWCC does not constant-fold through the load). The source that produces
    it is `X->a = 0; if (X->a) X->b = 0;`. The `do { store; break; } while (0)` +
    `dead_branch_insert` route produces the store without the branch and then refuses
    the body, so this shape had to be hand-authored (laneExtabH). Generating it from the
    body the factory already lifted is the mechanical form.
    """
    out = []
    rows = list(_STORE.finditer(text))
    for a, b in zip(rows, rows[1:]):
        if text[a.end():b.start()].strip():
            continue  # not consecutive statements
        base = _store_base(a.group("lhs"))
        if not base or base != _store_base(b.group("lhs")):
            continue
        rep = (f"{b.group('ind')}if ({a.group('lhs')}) "
               f"{b.group('lhs')} = {b.group('val')};")
        out.append(("dead_store_guard",
                    text[:b.start()] + rep + text[b.end():]))
        if len(out) >= budget:
            break
    return out


def _t_fp_assoc(text: str, budget: int):
    """Reassociate a three-factor product so MWCC cannot fuse it into fmsubs.

    Measured in the extab class: retail keeps a separate `fmuls` + `fmadds`/`fsubs` where
    the body's `a * b * c` fuses into one `fmsubs`. The association is the only source
    freedom there (the operands are the same), so both groupings are generated.
    """
    out = []
    # Simple operands only: identifiers, field/deref chains and one-level calls.
    atom = r"[A-Za-z_]\w*(?:->\w+|\.\w+|\[[^\]]*\]|\([^()]*(?:\([^()]*\))?[^()]*\))*"
    rx = re.compile(rf"(?P<a>{atom})\s*\*\s*(?P<b>{atom})\s*\*\s*(?P<c>{atom})")
    for m in rx.finditer(text):
        a, b, c = m.group("a"), m.group("b"), m.group("c")
        if a == b == c:
            continue
        out.append((f"fp_right:{m.start()}",
                    text[:m.start()] + f"{a} * ({b} * {c})" + text[m.end():]))
        if len(out) >= budget:
            break
    for m in rx.finditer(text):
        a, b, c = m.group("a"), m.group("b"), m.group("c")
        if a == b == c:
            continue
        out.append((f"fp_left:{m.start()}",
                    text[:m.start()] + f"({a} * {b}) * {c}" + text[m.end():]))
        if len(out) >= budget:
            break
    return out[:budget]


_LABEL_RX = re.compile(r"[ \t]*(?:case\s+[^:\n]+|default)\s*:")
_BLOCK_END = re.compile(r"(break|return|goto|continue)\b[^;]*;\s*$")


def _t_default_case_first(text: str, budget: int):
    """Emit the switch's `default:` block FIRST, which is the layout retail's switch has.

    Measured on m9:fn_12_330: retail emits the default arm's block before `case 5:`'s, so
    the original source wrote `default:` first; moving it lifted 93.97 -> 95.29 folded at
    unchanged size. MWCC keeps the requested block order, so the source order is the lever.
    Only applied when every top-level arm is terminated (break/return/goto/continue), which
    is what makes the reorder semantics-preserving.
    """
    out = []
    for sw in re.finditer(r"switch\s*\([^)]*\)\s*\{", text):
        depth, i = 1, sw.end()
        while i < len(text) and depth:
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
            i += 1
        if depth:
            continue
        body_start, body_end = sw.end(), i - 1
        body = text[body_start:body_end]
        # Top-level arms: a label at brace depth 0 inside the switch body.
        arms, depth, cur = [], 0, None
        for m in _LABEL_RX.finditer(body):
            depth = body.count("{", 0, m.start()) - body.count("}", 0, m.start())
            if depth:
                continue
            if cur is not None:
                arms.append((cur, m.start()))
            cur = m.start()
        if cur is None:
            continue
        arms.append((cur, len(body)))
        if len(arms) < 3:
            continue  # default + one arm cannot be reordered without changing an if
        chunks = []
        for start, end in arms:
            chunk = body[start:end]
            label = _LABEL_RX.match(chunk)
            stmts = chunk[label.end():] if label else chunk
            if stmts.strip() and not _BLOCK_END.search(stmts.rstrip()):
                chunks = []
                break
            chunks.append((label.group(0).strip() if label else "", chunk))
        if not chunks:
            continue
        dflt = [c for c in chunks if c[0].startswith("default")]
        if not dflt or chunks[0][0].startswith("default"):
            continue
        order = dflt + [c for c in chunks if not c[0].startswith("default")]
        # Keep the switch body's own opening whitespace: the moved arm comes from the
        # middle of the body and would otherwise glue itself to the `{`.
        lead = re.match(r"\s*", body)
        new_body = "".join((lead.group(0) if lead else "") + c[1].lstrip() for c in order)
        out.append(("default_first",
                    text[:body_start] + new_body + text[body_end:]))
        if len(out) >= budget:
            break
    return out[:budget]


_GLOBAL_ASSIGN = re.compile(
    r"^[ \t]+(?P<lhs>[A-Za-z_]\w*)[ \t]*=[ \t]*(?:\([^;]*\)[ \t]*)?"
    r"(?P<rhs>&?[ \t]*lbl_\w+)[ \t]*;[ \t]*\n", re.MULTILINE)


def _t_global_base_first(text: str, budget: int):
    """Hoist a global-base assignment to the FIRST STATEMENT of the function body.

    Measured on a jumptable close: `data = lbl_6_data_0;` as the first statement made the
    `lis/addi` land in the prologue, which snapped the whole 11-register colouring onto
    retail's (data r30, count r31, p r28, i r29). As a later statement MWCC scheduled it
    after the first use and every surviving register was wrong.

    The hoist target is the end of the declaration block, not the top of the body: C89
    declares before it uses, so moving the store above `u32 *data;` would not compile.
    """
    sig = re.search(r"^[^\n]*\([^)]*\)\s*\{[ \t]*\n", text, re.MULTILINE)
    if not sig:
        return []
    start = sig.end()
    body = text[start:]
    decl_line = re.compile(
        r"^[ \t]+(?:const[ \t]+)?[A-Za-z_]\w*(?:[ \t]+[A-Za-z_]\w*)*[ \t]*\**"
        r"[ \t]*[A-Za-z_]\w*(?:[ \t]*\[[^\]]*\])?[ \t]*(?:=.*)?;[ \t]*$")
    lines = body.splitlines(keepends=True)
    last_decl = -1
    for i, line in enumerate(lines):
        if not line.strip():
            continue
        if decl_line.match(line):
            last_decl = i
            continue
        break
    insert_at = sum(len(ln) for ln in lines[:last_decl + 1])
    out = []
    for m in _GLOBAL_ASSIGN.finditer(body):
        if m.start() < insert_at:
            continue  # already inside the declaration block's span
        stmt = m.group(0)
        new_body = (body[:insert_at] + stmt + body[insert_at:m.start()] + body[m.end():])
        out.append((f"base_first:{m.group('lhs')}", text[:start] + new_body))
        if len(out) >= budget:
            break
    return out



# ---------------------------------------------------------------- transferable rewrites, 2
#
# Every strategy row in `permute_strategy` of kind `transform` names one of these. A row
# whose name has no generator here is a lever that LOOKS registered and produces nothing -
# eight of them accumulated before this block existed, so `_gen_transform` now raises
# instead of returning an empty list and `tools/transform_selftest.py` proves each one
# generates on a sample body.

_IDENT_RX = r"[A-Za-z_]\w*"
_ATOM_RX = r"(?:\(?\s*[A-Za-z_]\w*(?:->\w+|\.\w+|\[[^\]]*\])*\s*\)?)"
_TYPE_SIZE = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2, "short": 2,
              "u32": 4, "s32": 4, "int": 4, "f32": 4, "float": 4,
              "f64": 8, "double": 8, "void": 4}
_KEYWORDS = frozenset(("if", "for", "while", "switch", "return", "sizeof", "do", "else",
                       "case", "M2C_FIELD"))


def _split_call_args(text: str, open_idx: int):
    """(args, close_idx) for the call whose '(' is at `open_idx`; depth-aware."""
    depth, i, args, cur = 0, open_idx + 1, [], []
    while i < len(text):
        ch = text[i]
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            if depth == 0:
                last = "".join(cur).strip()
                if last:
                    args.append(last)
                return args, i
            depth -= 1
        elif ch == "," and depth == 0:
            last = "".join(cur).strip()
            cur = []
            if last:
                args.append(last)
            i += 1
            continue
        cur.append(ch)
        i += 1
    return [], -1


def _t_call_arity(text: str, budget: int):
    """Drop trailing literal-zero arguments from calls.

    A lifted call padded with zeros makes MWCC materialise `li r5..r8`, adding words and
    shifting every branch: main:auto_fn_800D8DF0_text's fn_800E184C needed a TWO-argument
    prototype and the six-argument spelling cost four `li` words. Retail leaves r5+ as
    garbage, so the extra arguments must not exist in the source at all.
    """
    out = []
    for m in re.finditer(r"\b(?P<fn>[A-Za-z_]\w*)\s*\(", text):
        if m.group("fn") in _KEYWORDS:
            continue
        args, close = _split_call_args(text, m.end() - 1)
        if close < 0 or not args:
            continue
        trimmed = list(args)
        for _ in range(2):
            if trimmed[-1].strip() not in ("0", "0U", "0u", "(u32) 0", "(u32)0", "NULL"):
                break
            trimmed = trimmed[:-1]
            rep = ", ".join(trimmed)
            out.append((f"arity:{m.group('fn')}:{len(trimmed)}",
                        text[:m.end()] + rep + text[close:]))
            if len(out) >= budget:
                return out[:budget]
            if not trimmed:
                break
    return out[:budget]


def _t_assign_in_null_test(text: str, budget: int):
    """`p = expr; if (p == NULL) p = other;` -> one `if ((p = expr) == NULL) ...`.

    The two-statement form emits `mr` + `cmplwi`; the assignment-in-condition form emits ONE
    `mr.` (copy+CR0), saving a word and a scheduling slot. Closed m4:fn_8_50F84 at 109/109
    where the two-statement body sat at 110.
    """
    out = []
    rx = re.compile(r"^(?P<ind>[ \t]+)(?P<v>[A-Za-z_]\w*) = (?P<e>[^;\n]+);[ \t]*\n"
                    r"(?P=ind)if \((?P=v) == (?:NULL|0)\)[ \t]*(?P=v) = (?P<o>[^;\n]+);",
                    re.MULTILINE)
    for m in rx.finditer(text):
        rep = (f"{m.group('ind')}if (({m.group('v')} = {m.group('e')}) == NULL) "
               f"{m.group('v')} = {m.group('o')};")
        out.append(("assign_in_null", text[:m.start()] + rep + text[m.end():]))
        if len(out) >= budget:
            break
    return out


def _t_min_max_gt_operand_order(text: str, budget: int):
    """`X > Y ? Y : X` -> `Y < X ? Y : X` (and the MAX twin).

    MIN/MAX differ by one operand order and the swap changes the emitted compare:
    mb01a:fn_14_3670 is 256/256 exact only in the second spelling.
    """
    out = []
    rx = re.compile(rf"(?P<a>{_ATOM_RX})\s*>\s*(?P<b>{_ATOM_RX})\s*\?\s*(?P=b)\s*:\s*(?P=a)")
    for m in rx.finditer(text):
        a, b = m.group("a"), m.group("b")
        out.append(("min_gt_swap", text[:m.start()] + f"{b} < {a} ? {b} : {a}"
                    + text[m.end():]))
        if len(out) >= budget:
            break
    rx2 = re.compile(rf"(?P<a>{_ATOM_RX})\s*<\s*(?P<b>{_ATOM_RX})\s*\?\s*(?P=b)\s*:\s*(?P=a)")
    for m in rx2.finditer(text):
        a, b = m.group("a"), m.group("b")
        out.append(("max_lt_swap", text[:m.start()] + f"{b} > {a} ? {b} : {a}"
                    + text[m.end():]))
        if len(out) >= budget:
            break
    return out[:budget]


_CAST_DEREF = re.compile(
    r"\*\s*\(\s*(?P<t>[A-Za-z_]\w*)\s*\*\s*\)\s*\(\s*(?P<expr>[^();]+?)\s*\)")


def _t_byte_ptr(text: str, budget: int):
    """Force a byte pointer for a raw-offset add.

    Retail's `add rD,rB,rO` (unscaled) means the base is a byte pointer; a body that keeps
    the base as `int *` emits `slwi ...,2; add` and one extra word. Spelling the address
    `(u8 *)base + off` makes MWCC choose the unscaled add (main:auto_fn_800D8DF0_text).
    """
    out = []
    for m in _CAST_DEREF.finditer(text):
        expr = m.group("expr")
        add = re.match(rf"(?P<base>{_IDENT_RX})\s*\+\s*(?P<rest>.+)$", expr)
        if not add:
            continue
        rep = (f"*({m.group('t')} *)((u8 *){add.group('base')} + {add.group('rest')})")
        out.append((f"byte_ptr:{m.group('t')}", text[:m.start()] + rep + text[m.end():]))
        if len(out) >= budget:
            break
    return out


def _t_index_loop(text: str, budget: int):
    """Reverse of `byte_ptr`: an unscaled byte-offset deref whose stride equals the element
    size IS an array index, and retail's `sthx r3,r29,r27 + addi r27,r27,2` requires the
    indexed form (mbg0:fn_19_8D00: `out[i]` reproduces it, the byte-offset version produced
    `sth 0(r28)+addi r28,2`).
    """
    out = []
    rx = re.compile(r"\*\s*\(\s*(?P<t>[A-Za-z_]\w*)\s*\*\s*\)\s*\(\s*\(\s*u8\s*\*\s*\)\s*"
                    r"(?P<base>[A-Za-z_]\w*)\s*\+\s*(?P<i>[A-Za-z_]\w*)\s*\*\s*"
                    r"(?P<k>0x[0-9A-Fa-f]+|\d+)\s*\)")
    for m in rx.finditer(text):
        size = _TYPE_SIZE.get(m.group("t"))
        k = int(m.group("k"), 0)
        if not size or size != k:
            continue
        rep = f"{m.group('base')}[{m.group('i')}]"
        out.append((f"index_loop:{m.group('base')}", text[:m.start()] + rep + text[m.end():]))
        if len(out) >= budget:
            break
    return out


_DECL_ONE = re.compile(r"^(?P<ind>[ \t]+)(?P<ty>[A-Za-z_]\w*(?:[ \t]+[A-Za-z_]\w*)*)[ \t]+"
                       r"(?P<name>[A-Za-z_]\w*)[ \t]*;[ \t]*$", re.MULTILINE)


def _t_escaping_array(text: str, budget: int):
    """Consecutive same-type scalars whose address is taken become ONE array.

    main:auto_fn_800328A8_text is 121/121 exact as arrays; six separate scalars scored 115
    words / 83.47 folded. Address-taken scalars are the signature: the original code passed
    `buf` or `&buf[0]`, and MWCC lays a contiguous object out with the base materialised
    once.
    """
    out = []
    decls = list(_DECL_ONE.finditer(text))
    i = 0
    while i < len(decls) and len(out) < budget:
        run = [decls[i]]
        j = i + 1
        while (j < len(decls) and decls[j].group("ty") == decls[i].group("ty")
               and text[decls[j - 1].end():decls[j].start()].strip() == ""):
            run.append(decls[j])
            j += 1
        names = [m.group("name") for m in run]
        if len(run) >= 2 and all(re.search(r"&\s*" + re.escape(n) + r"\b", text)
                                 for n in names):
            arr = names[0] + "Arr"
            while re.search(r"\b" + arr + r"\b", text):
                arr += "_"
            new = text
            # rewrite the USE SITES first, then the declarations (so a bare name cannot be
            # mistaken for a declaration once it becomes an index expression)
            for idx, n in enumerate(names):
                new = re.sub(r"&\s*" + re.escape(n) + r"\b", f"&{arr}[{idx}]", new)
                new = re.sub(r"\b" + re.escape(n) + r"\b", f"{arr}[{idx}]", new)
            first = run[0]
            decl_block = (f"{first.group('ind')}{first.group('ty')} {arr}[{len(run)}];")
            new = new[:first.start()] + decl_block + new[run[-1].end():]
            out.append((f"escaping_array:{arr}", new))
            i = j
            continue
        i += 1
    return out[:budget]


def _t_early_return_guard_ordered_float(text: str, budget: int):
    """`if (f > C) { BODY }` -> `if (f <= C) return; BODY`.

    The braced form emits a folded `ble`; the early-return form emits MWCC's NaN-correct
    `fcmpo; cror eq,lt,eq; beq` pair - one extra word, and the difference between 154 and
    155 words on m8:fn_11_CE14. Only generated for a `void` function whose braced guard is
    its last statement, so the inserted `return;` cannot change a value.
    """
    sig = re.search(r"^[\w \t\*]*\bvoid\b[\w \t\*]*\([^)]*\)\s*\{", text, re.MULTILINE)
    if not sig:
        return []
    out = []
    for m in re.finditer(r"(?P<ind>[ \t]+)if \((?P<c>[^()]+)\)\s*\{", text[sig.end():]):
        base = sig.end() + m.start()
        depth, i = 1, base + len(m.group(0))
        while i < len(text) and depth:
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
            i += 1
        if depth:
            continue
        block_start = base + len(m.group(0))
        inner = text[block_start:i - 1]
        rest = text[i:]
        if rest.strip() not in ("}", "}\n"):
            continue
        rep = (f"{m.group('ind')}if (!({m.group('c')})) return;\n" + inner)
        out.append(("early_return_guard",
                    text[:base] + rep + text[i - 1:]))
        if len(out) >= budget:
            break
    return out[:budget]


def _t_flat_loop(text: str, budget: int):
    """A nested counted loop whose body indexes with the outer count is ONE flat loop.

    Retail's `mtctr N; k identical stores; addi base,stride*k; bdnz` is a single loop
    unrolled k times: one flat `for (i < A*B) sum += src[i*4]` produced the whole block
    (laneExtabH, auto_fn_800EFAA0_text). The transform is only applied when every use of
    the two counters is the compound index, so the flat form is semantically identical.
    """
    out = []
    rx = re.compile(r"for \((?P<i>[A-Za-z_]\w*) = 0; (?P=i) < (?P<A>[\w]+); (?P=i)\+\+\)\s*"
                    r"\{\s*for \((?P<j>[A-Za-z_]\w*) = 0; (?P=j) < (?P<B>[\w]+); "
                    r"(?P=j)\+\+\)\s*\{")
    for m in rx.finditer(text):
        i, j, A, B = m.group("i"), m.group("j"), m.group("A"), m.group("B")
        body_start = m.end()
        depth, k = 1, body_start
        while k < len(text) and depth:
            if text[k] == "{":
                depth += 1
            elif text[k] == "}":
                depth -= 1
            k += 1
        if depth:
            continue
        inner = text[body_start:k - 1]
        # every use of the counters must be the compound index (or absent)
        pat_nested = re.compile(rf"\[\s*{re.escape(i)}\s*\]\s*\[\s*{re.escape(j)}\s*\]")
        pat_linear = re.compile(rf"\[\s*{re.escape(i)}\s*\*\s*{re.escape(B)}\s*\+\s*"
                                rf"{re.escape(j)}\s*\]")
        uses = len(pat_nested.findall(inner)) + len(pat_linear.findall(inner))
        if not uses:
            continue
        stripped = pat_nested.sub("[@IDX@]", pat_linear.sub("[@IDX@]", inner))
        if re.search(rf"\b{re.escape(i)}\b|\b{re.escape(j)}\b", stripped):
            continue
        flat = stripped.replace("[@IDX@]", f"[{i}]")
        rep = (f"for ({i} = 0; {i} < {A} * {B}; {i}++) {{\n{flat}    ")
        out.append((f"flat_loop:{i}",
                    text[:m.start()] + rep + text[k - 1:]))
        if len(out) >= budget:
            break
    return out[:budget]


def _t_dual_index(text: str, budget: int):
    """Swap a byte-offset accumulator for an element index (and back).

    MWCC 1.x/2.6 lowers a byte walk and an element walk to different address shapes:
    the accumulator form emits `mr rOff,0` + `lwzx` with the byte offset, the element form
    emits `slwi`/`add` or the D-form displacement.  Retail bodies in the GC/2.6 band mix
    the two (a byte cursor for the store, an element index for the load), so neither
    spelling alone ever reproduces them.  Two rewrites, both exact:

      off = 0; for (i = 0; i < n; i++) { ... ((u8 *)base + off) ...; off += K; }
        ->                                    { ... base[i] ... }

      base[i]  ->  *(u32 *)((u8 *)base + i * 4)        (K = 1, 2, 4, 8)

    The first only fires when the cursor is used nowhere except the address and its own
    increment, so dropping the increment cannot change another live value.
    """
    out = []
    # (a) byte cursor -> element index
    rx = re.compile(
        r"(?P<pre>(?:\b(?P<off>[A-Za-z_]\w*)\s*=\s*0;\s*)?)"
        r"for\s*\(\s*(?P<i>[A-Za-z_]\w*)\s*=\s*0\s*;\s*(?P=i)\s*<\s*(?P<n>[^;]+?)\s*;\s*"
        r"(?P=i)\s*\+\+\s*\)\s*\{", re.S)
    for m in rx.finditer(text):
        off, i = m.group("off"), m.group("i")
        if not off:
            continue
        depth, k = 1, m.end()
        while k < len(text) and depth:
            if text[k] == "{":
                depth += 1
            elif text[k] == "}":
                depth -= 1
            k += 1
        if depth:
            continue
        body = text[m.end():k - 1]
        addr = re.compile(rf"\*\s*\(\s*(?P<t>[A-Za-z_]\w*)\s*\*\s*\)\s*\(\s*\(\s*u8\s*\*\s*\)\s*"
                          rf"(?P<base>[A-Za-z_]\w*)\s*\+\s*{re.escape(off)}\s*\)")
        inc = re.compile(rf"^[ \t]*{re.escape(off)}\s*\+=\s*(?P<k>0x[0-9A-Fa-f]+|\d+)\s*;[ \t]*$",
                         re.MULTILINE)
        incs = inc.findall(body)
        if len(incs) != 1:
            continue
        stripped = inc.sub("", body)
        stripped = addr.sub(lambda a: f"{a.group('base')}[{i}]", stripped)
        if re.search(rf"\b{re.escape(off)}\b", stripped):
            continue
        out.append((f"dual_index:{off}->{i}",
                    text[:m.start("pre")]
                    + f"for ({i} = 0; {i} < {m.group('n')}; {i}++) {{"
                    + stripped + text[k - 1:]))
        if len(out) >= budget:
            return out[:budget]
    # (b) element index -> byte-offset expression
    use = re.compile(r"(?P<base>[A-Za-z_]\w*)\s*\[\s*(?P<i>[A-Za-z_]\w*)\s*\]")
    for m in use.finditer(text):
        for size, ty in ((4, "u32"), (2, "u16"), (1, "u8"), (8, "f64")):
            out.append((f"dual_index:{m.group('base')}[{m.group('i')}]->{ty}",
                        text[:m.start()]
                        + f"*(%s *)((u8 *){m.group('base')} + {m.group('i')} * {size})" % ty
                        + text[m.end():]))
            if len(out) >= budget:
                return out[:budget]
    return out[:budget]


def _t_counted_removal(text: str, budget: int):
    """Re-spell a descending scan as the counted `mtctr`/`bdnz` loop retail emits.

    Retail's removal scan keeps the ORIGINAL count live in the counter register and indexes
    `(n - i - 1)`, so the C form that reproduces it is `for (i = n; i != 0; i--)` over
    `[i - 1]`, not `for (i = n - 1; i >= 0; i--)`.  The rewrite is exact: the body of the
    second loop is the first loop's body with every `i` replaced by `(i - 1)`, and `n` is
    the same expression in both.  Measured motivation: lane's loop-shape finding - retail
    `mtctr/bdnz` with preserved count vs a candidate `subic./bge` decrement.
    """
    out = []
    rx = re.compile(
        r"for\s*\(\s*(?P<i>[A-Za-z_]\w*)\s*=\s*(?P<n>[^;]+?)\s*-\s*1\s*;\s*"
        r"(?P=i)\s*>=\s*0\s*;\s*(?P=i)\s*--\s*\)\s*\{")
    for m in rx.finditer(text):
        i, n = m.group("i"), m.group("n").strip()
        depth, k = 1, m.end()
        while k < len(text) and depth:
            if text[k] == "{":
                depth += 1
            elif text[k] == "}":
                depth -= 1
            k += 1
        if depth:
            continue
        body = text[m.end():k - 1]
        body_new = re.sub(rf"\b{re.escape(i)}\b", f"({i} - 1)", body)
        head = f"for ({i} = {n}; {i} != 0; {i}--) {{"
        out.append((f"counted_removal:{i}", text[:m.start()] + head + body_new + text[k - 1:]))
        if len(out) >= budget:
            break
    return out[:budget]


_STRUCT = re.compile(r"(?:typedef\s+)?struct(?:\s+[A-Za-z_]\w*)?\s*\{(?P<body>[^{}]*)\}"
                     r"\s*(?P<name>[A-Za-z_]\w*)?\s*;", re.MULTILINE)


def _t_struct_pad(text: str, budget: int):
    """Change a struct's SIZE, which is the loop stride over an array of them.

    The element struct size IS the stride: laneExtabH's auto_fn_800FCD50_text needs exactly
    0x28 (`type`@0x18, `word`@0x24) or the whole loop stride becomes 0x2C. Padding is not
    cosmetic - it is the only source-level control over sizeof.
    """
    out = []
    for m in _STRUCT.finditer(text):
        body = m.group("body")
        have_pad = bool(re.search(r"^\s*u8\s+_pad\w*\[\d+\];", body, re.MULTILINE))
        if have_pad:
            stripped = re.sub(r"^\s*u8\s+_pad\w*\[\d+\];\s*\n", "", body,
                              count=1, flags=re.MULTILINE)
            out.append((f"struct_pad:{m.group('name') or 'anon'}:drop",
                        text[:m.start("body")] + stripped + text[m.end("body"):]))
            if len(out) >= budget:
                break
            continue
        for pad in (4, 8, 0xC, 0x10):
            new_body = body.rstrip() + f"\n    u8 _pad{pad:x}[{pad:#x}];\n"
            out.append((f"struct_pad:{m.group('name') or 'anon'}:{pad:#x}",
                        text[:m.start("body")] + new_body + text[m.end("body"):]))
            if len(out) >= budget:
                break
        if len(out) >= budget:
            break
    return out[:budget]


_INDEX_USE = re.compile(r"\b(?P<arr>[A-Za-z_]\w*)\s*\[\s*(?P<i>[A-Za-z_]\w*)\s*\]")


def _t_index_scale(text: str, budget: int):
    """Scale an index: `tbl[sub]` -> `tbl[sub*K]` for the strides retail uses.

    An s16 sub-table index is indexed in BYTES (`sub*6`) in retail, while the lifted body
    indexes it as an element (laneExtabH auto_fn_8006F028_text: 2.6 stalls at 80.77 seq
    until the byte scaling is written). The stride is not recoverable from the body, so the
    small set retail actually uses is enumerated and measured.
    """
    out = []
    for m in _INDEX_USE.finditer(text):
        for k in (2, 3, 4, 6, 8, 0xC):
            out.append((f"index_scale:{m.group('arr')}:{k}",
                        text[:m.start()] + f"{m.group('arr')}[{m.group('i')}*{k}]"
                        + text[m.end():]))
            if len(out) >= budget:
                return out[:budget]
    return out[:budget]



_EXTERN_PTR = re.compile(r"extern\s+(?P<t>[A-Za-z_]\w*)\s*\*\s*(?P<n>lbl_\w+)\s*;")
_EXTERN_ARR = re.compile(r"extern\s+(?P<t>[A-Za-z_]\w*)\s+(?P<n>lbl_\w+)\s*\[\s*\]\s*;")


def _t_extern_array_form(text: str, budget: int):
    """`extern u8 *lbl;` and `extern u8 lbl[];` compile to DIFFERENT address code.

    The pointer form makes MWCC load the pointer (`lwz r0,lbl(0)`); the array form makes it
    materialise the address (`lis`/`addi`), which is what retail has in that class - a word
    and eight wrong statements apart on laneExtabH's auto_fn_8001DF1C_text. Both directions
    are generated because the body may declare either.
    """
    out = []
    for m in _EXTERN_PTR.finditer(text):
        out.append((f"extern_array:{m.group('n')}",
                    text[:m.start()] + f"extern {m.group('t')} {m.group('n')}[];"
                    + text[m.end():]))
        if len(out) >= budget:
            return out[:budget]
    for m in _EXTERN_ARR.finditer(text):
        out.append((f"extern_ptr:{m.group('n')}",
                    text[:m.start()] + f"extern {m.group('t')} *{m.group('n')};"
                    + text[m.end():]))
        if len(out) >= budget:
            return out[:budget]
    return out[:budget]



def _t_negated_sum(text: str, budget: int):
    """Parenthesise a negated sum left-associated: `-(a + b + c)` -> `-((a + b) + c)`.

    Measured on auto_fn_800138A0_text: retail's last row term is `fnmadds` while every
    in-tree compiler emits `fnmsubs` for `t - e*f`; spelling the row as a negated,
    left-associated sum makes MWCC fold the negation into the FUSED op at zero word cost.
    The inner parens are load-bearing - a flat `-(a+b+c)` still picks fnmsubs for two of the
    three rows.
    """
    out = []
    rx = re.compile(r"-\s*\(\s*(?P<a>[\w\.\[\]\->]+)\s*\+\s*(?P<b>[\w\.\[\]\->]+)\s*\+\s*"
                    r"(?P<c>[\w\.\[\]\->]+)\s*\)")
    for m in rx.finditer(text):
        rep = f"-(({m.group('a')} + {m.group('b')}) + {m.group('c')})"
        out.append(("negated_sum", text[:m.start()] + rep + text[m.end():]))
        if len(out) >= budget:
            break
    return out[:budget]


_M2C_ERROR_ARG = "M2C_ERROR("


def _t_strip_m2c_error_args(text: str, budget: int):
    """Drop m2c's invented arguments (`M2C_ERROR(/* Read from unset register $rN */)`).

    The macro is `(0)`, so an invented argument is NOT inert: it materialises `li rN,0` that
    retail never executes (3,567 censused call sites in `phantom_arg`). The repair is a
    call-arity correction, and it was only ever applied by hand
    (tools/phantom_args.py --fix); one such argument was the entire one-word deficit on
    auto_fn_80026CA0_text, where the dropped argument was the callee's 5th, a float.
    """
    out = []
    for m in re.finditer(r"\b(?P<fn>[A-Za-z_]\w*)\s*\(", text):
        if m.group("fn") in _KEYWORDS:
            continue
        args, close = _split_call_args(text, m.end() - 1)
        if close < 0 or not any(a.startswith(_M2C_ERROR_ARG) for a in args):
            continue
        kept = [a for a in args if not a.startswith(_M2C_ERROR_ARG)]
        out.append((f"strip_m2c_error:{m.group('fn')}",
                    text[:m.end()] + ", ".join(kept) + text[close:]))
        if len(out) >= budget:
            break
    return out[:budget]



def _t_split_base_pointer(text: str, budget: int):
    """Re-declare a function-scope base pointer inside the block that re-uses it.

    Measured in the extab class: retail keeps TWO address trees for one array - a walking
    pointer for the test and a block-scoped `Ent *e2 = (Ent *)(base + 0x260)` for the stores -
    while binding both to one function-scope pointer costs a callee-saved GPR. The same value
    is declared per block, so the rewrite is semantically identical; MWCC then re-materialises
    the address per block instead of keeping it live across the whole function.
    """
    sig = re.search(r"^(?P<head>[A-Za-z_][\w \t\*]*\([^)]*\)\s*\{[ \t]*\n)", text, re.MULTILINE)
    if not sig:
        return []
    start = sig.end()
    body = text[start:]
    # Function-scope pointer with an initialiser.
    decl = re.compile(r"^(?P<ind>[ \t]+)(?P<ty>[A-Za-z_]\w*(?:[ \t]+[A-Za-z_]\w*)*\s*\*\s*)"
                      r"(?P<v>[A-Za-z_]\w*)[ \t]*=[ \t]*(?P<e>[^;\n]+);", re.MULTILINE)
    out = []
    for m in decl.finditer(body):
        depth = body.count("{", 0, m.start()) - body.count("}", 0, m.start())
        if depth != 0:
            continue
        v, ty, init = m.group("v"), m.group("ty").strip(), m.group("e").strip()
        # Blocks at depth 1 that use the pointer after its declaration.
        blocks = []       # (open_brace_idx, close_brace_idx)
        depth = 0
        stack = []
        for i, ch in enumerate(body):
            if ch == "{":
                depth += 1
                if depth == 1:
                    stack.append(i)
            elif ch == "}":
                if depth == 1 and stack:
                    blocks.append((stack.pop(), i))
                depth -= 1
        uses_by_block = []
        for (lo, hi) in blocks:
            if hi <= m.end():
                continue
            seg = body[lo:hi]
            n = len(re.findall(r"\b" + re.escape(v) + r"\b", seg))
            if n:
                uses_by_block.append((lo, hi, n))
        if len(uses_by_block) < 2:
            continue
        # Re-declare in the SECOND and later blocks: the first keeps the original spelling so
        # the variant differs in exactly one place.
        new_body = body
        for lo, hi, _n in reversed(uses_by_block[1:]):
            name = v + "_b"
            while re.search(r"\b" + re.escape(name) + r"\b", new_body):
                name += "_"
            seg = new_body[lo + 1:hi]
            seg = re.sub(r"\b" + re.escape(v) + r"\b", name, seg)
            line_start = new_body.rfind("\n", 0, lo) + 1
            indent = re.match(r"[ \t]*", new_body[line_start:lo + 1]).group(0) + "    "
            ins = f"\n{indent}{ty} {name} = {init};"
            new_body = (new_body[:lo + 1] + ins + seg + new_body[hi:])
        out.append((f"split_base:{v}", sig.group("head") + new_body))
        if len(out) >= budget:
            break
    return out[:budget]


_CvtPair = re.compile(
    r"(?P<ind>[ \t]*)(?P<cvt>[A-Za-z_]\w*)\.u[ \t]*=[ \t]*0x4330000000000000ULL[ \t]*\|[ \t]*"
    r"\(u64\)[ \t]*\([ \t]*\([ \t]*u32[ \t]*\)[ \t]*(?P<v>[A-Za-z_]\w*)[ \t]*\^[ \t]*0x80000000U[ \t]*\)[ \t]*;\s*\n"
    r"[ \t]*(?P<dst>[A-Za-z_]\w*)[ \t]*=[ \t]*\([ \t]*f32[ \t]*\)[ \t]*\([ \t]*(?P=cvt)\.d[ \t]*-[ \t]*"
    r"(?P<magic>[A-Za-z_]\w*|[0-9.]+)[ \t]*\)[ \t]*;")


def _t_plain_f32_cast(text: str, budget: int):
    """The u32->f32 magic-double idiom, spelled as the plain cast it is.

    m2c lifts a signed-int-to-float conversion into an explicit union plus the
    0x4330000000000000 magic, and MWCC compiles THAT as `fsub` followed by `frsp` where retail
    has a single `fsubs`. Writing `x = (f32) i;` makes MWCC emit the idiom itself - lis
    0x43300000, xoris, stw, stw, lfd, fsubs - which is retail's exact shape (measured on
    main:auto_fn_800ECC2C_text: the cast turned `fsub; frsp` into `fsubs` and 93.31 folded
    into 94.14 at the right size). The magic constant must already live in rodata for the
    address to line up, so this is a spelling variant, not a rewrite of the semantics.
    """
    out = []
    for m in _CvtPair.finditer(text):
        ind, v, dst = m.group("ind"), m.group("v"), m.group("dst")
        rep = f"{ind}{dst} = (f32) {v};"
        out.append((f"plain_f32_cast:{dst}", text[:m.start()] + rep + text[m.end():]))
        if len(out) >= budget:
            break
    return out[:budget]


def _t_m2c_bitwise_f32_identity(text: str, budget: int):
    """`M2C_BITWISE(f32, X)` when the value IS already float: it is a no-op, not a reinterpret.

    m2c emits M2C_BITWISE(f32, call(...)) when its own model says the call returns u32; the
    macro is `(*(f32 *)&X)`, so a float result is re-read through a u32 lvalue and MWCC then
    materialises a u32->f64 block (store, load, convert) that retail never executes. Measured
    on m4:fn_8_F240: nine dead `var_f1 = M2C_BITWISE(f32, fn_801F75F0(...))` sites, each
    costing a conversion block where retail is `bl` then `b`. Only the f32 form is generated:
    a u32/s32 reinterpret is a real conversion and must not be touched.
    """
    out = []
    rx = re.compile(r"M2C_BITWISE\(\s*f32\s*,\s*(?P<e>[^;]+?)\s*\)")
    for m in rx.finditer(text):
        expr = m.group("e").strip()
        if not expr or "M2C_ERROR" in expr:
            continue
        out.append((f"bitwise_f32:{expr[:24]}",
                    text[:m.start()] + f"({expr})" + text[m.end():]))
        if len(out) >= budget:
            break
    return out[:budget]


_LOCAL_DECL = re.compile(
    r"^[ \t]{4}(?P<ty>(?:unsigned |signed )?(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|char|short|int|long|void|M2C_UNK|signed|unsigned)(?:[ \t]+\w+)*)[ \t]*\*?[ \t]*(?P<name>[A-Za-z_]\w*)\s*;",
    re.MULTILINE)


def _t_decl_permute(text: str, budget: int):
    """Permute the DECLARATION ORDER of a function's locals.

    MWCC hands callee-saved registers and stack slots out in declaration order, so the order
    of the declarations is a colouring AND a frame-offset lever that no other spelling
    reaches. Measured on mbg0:fn_19_D3C: 24 permutations of its four long-lived locals moved
    seq_exact 69.78 -> 97.25 with no other change (the unit closed at 728/728 on GC/1.3).
    Only function-scope scalar/pointer declarations are permuted; arrays, structs and
    initialised declarations stay where they are.
    """
    import itertools  # noqa: PLC0415

    matches = [m for m in _LOCAL_DECL.finditer(text)
               if m.group("ty").strip() not in ("return",)]
    if len(matches) < 2:
        return []
    # The first N declarations, capped so the variant count stays inside the budget.
    take = min(len(matches), 5)
    block_matches = matches[:take]
    order = list(range(take))
    variants = []
    seen = set()
    for perm in itertools.permutations(order):
        if list(perm) == order:
            continue
        pieces = [block_matches[i].group(0) for i in perm]
        # Rebuild the smallest contiguous span that covers the permuted declarations.
        lo = block_matches[0].start()
        hi = block_matches[-1].end()
        span = text[lo:hi]
        # Replace each declaration's text in place, in the new order, keeping line count.
        original = [block_matches[i].group(0) for i in order]
        new_span = span
        for old, new_piece in zip(original, pieces):
            new_span = new_span.replace(old, new_piece, 1)
        if new_span in seen or new_span == span:
            continue
        seen.add(new_span)
        variants.append((f"decl_permute:{','.join(str(i) for i in perm)}",
                         text[:lo] + new_span + text[hi:]))
        if len(variants) >= budget:
            break
    return variants


_CMP_SWAP = {">": "!(%s <= %s)", "<": "!(%s >= %s)", ">=": "!(%s < %s)", "<=": "!(%s > %s)"}
_IF_COND = re.compile(r"if\s*\((?P<cond>[^()]+?(?:[<>]=?)[^()]*?)\)")


def _t_negated_le_compare(text: str, budget: int):
    """Rewrite a comparison as its NEGATED INVERSE: `a > b` -> `!(a <= b)`.

    MWCC folds a negated comparison into `cror cr0eq,cr0lt,cr0eq; beq`, while the direct
    operator often collapses to a one-word `ble`/`bge`. Measured twice: on
    main:auto_fn_800110F0_text (`if (!(temp_f1 <= lbl)) return;` is the only form producing the
    two-word cror+bne) and again on m8:fn_11_24EC4, where `a > b` collapsed to `ble` and five
    sites had to be flipped. Only the operator and the sense change - the branch the source
    takes is identical - so a variant can be measured safely.
    """
    out = []
    for m in _IF_COND.finditer(text):
        cond = m.group("cond")
        cm = re.search(r"(?P<l>[^<>=\s][^<>]*?)\s*(?P<op>>=|<=|>|<)\s*(?P<r>[^<>]+?)$", cond.strip())
        if not cm:
            continue
        op = cm.group("op")
        rep_cond = _CMP_SWAP[op] % (cm.group("l").strip(), cm.group("r").strip())
        out.append((f"negated_cmp:{op}",
                    text[:m.start()] + f"if ({rep_cond})" + text[m.end():]))
        if len(out) >= budget:
            break
    return out[:budget]


_OR_SITE = re.compile(r"(?P<l>[A-Za-z_][\w\.\[\]\->]*|\([^()]*\)|0x[0-9A-Fa-f]+|\d+)"
                      r"\s*\|\s*(?P<r>[A-Za-z_][\w\.\[\]\->]*|\([^()]*\)|0x[0-9A-Fa-f]+|\d+)")


def _t_bitor_swap(text: str, budget: int):
    """Swap the operands of one bitwise OR: `X | Y` -> `Y | X`.

    The operand order of a bit merge decides which register gets the `rlwinm` and which the
    `rlwimi`. Measured on mbg0:fn_19_36B4: the obvious `((v>>6)&3) | ((f0>>2)&4)` makes MWCC
    emit the INVERSE roles, and swapping the two operands reproduces retail's exactly (the
    masked-multiset delta fell 8 -> 4 and the chain finished the unit). One site per variant so
    the measurement says which merge was wrong.
    """
    BOUND = set(" ,;=(?:<>!+-*/&|\n")
    BOUND |= {"*"}

    def _match_left(t: str, close: int) -> int:
        depth = 0
        j = close
        while j >= 0:
            if t[j] == ")":
                depth += 1
            elif t[j] == "(":
                depth -= 1
                if depth == 0:
                    return j
            j -= 1
        return close

    def _match_right(t: str, open_: int) -> int:
        depth = 0
        j = open_
        while j < len(t):
            if t[j] == "(":
                depth += 1
            elif t[j] == ")":
                depth -= 1
                if depth == 0:
                    return j
            j += 1
        return open_

    def _left(t: str, i: int) -> int:
        j = i - 1
        while j >= 0 and t[j] in " \t":
            j -= 1
        if j >= 0 and t[j] == ")":
            return _match_left(t, j)
        while j >= 0 and t[j] not in BOUND:
            j -= 1
        return j + 1

    def _right(t: str, i: int) -> int:
        j = i
        while j < len(t) and t[j] in " \t":
            j += 1
        if j < len(t) and t[j] == "(":
            return _match_right(t, j) + 1
        while j < len(t) and t[j] not in BOUND:
            j += 1
        return j

    out = []
    for pos, ch in enumerate(text):
        if ch != "|":
            continue
        lo, hi = _left(text, pos), _right(text, pos + 1)
        left, right = text[lo:pos].strip(), text[pos + 1:hi].strip()
        if not left or not right or left == right:
            continue
        out.append((f"bitor_swap:{left[:14]}",
                    text[:lo] + right + " | " + left + text[hi:]))
        if len(out) >= budget:
            break
    return out[:budget]


_PROTO = re.compile(r"^(?P<ind>[ \t]*)(?P<pre>extern\s+)?(?P<ty>(?:unsigned\s+|signed\s+)?"
                    r"[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*\s*\**)[ \t]*"
                    r"(?P<name>fn_[0-9A-Fa-f]+|lbl_[0-9A-Fa-f]+)[ \t]*\(",
                    re.MULTILINE)


def _t_extern_c_proto(text: str, budget: int):
    """Put `extern "C"` on callee prototypes in a C++ body.

    A `.cp` body whose prototypes lack C linkage names its call relocations with C++ mangling
    (`fn_80162610__FUi`) instead of retail's symbol, and `reg_split` then refuses at the
    RELOCATION gate - the body can be 100% text-exact and still not install. One edit took
    main:auto_fn_8006A510_text from 94.05 to 100.00, and the class is every .cp unit in the tree.
    """
    out = []
    for m in _PROTO.finditer(text):
        # `extern M2C_UNK fn_...` is NOT C linkage - only the literal `extern "C"` is. The
        # first version skipped every line that had any `extern`, which skipped exactly the
        # lines it was written to fix.
        head = text[max(0, m.start() - 12):m.end()]
        if 'extern "C"' in head:
            continue
        rep = f'{m.group("ind")}extern "C" {m.group("ty").strip()} {m.group("name")}('
        out.append((f"extern_c:{m.group('name')}",
                    text[:m.start()] + rep + text[m.end():]))
        if len(out) >= budget:
            break
    return out[:budget]


_PLACEHOLDER_GUARD = re.compile(
    r"[ \t]*if\s*\(\s*\(\(\s*u32\s*\)\s*\(\(\s*s32\s*\)\s*0\s*\)[^)]*\)\s*!=\s*0\s*\)\s*\{\s*\n"
    r"[ \t]*goto\s+(?P<label>\w+);\s*\n[ \t]*\}\s*\n")


def _t_m2c_placeholder_unwrap(text: str, budget: int):
    """Remove m2c's constant-false placeholder guard so the statements it hides are emitted.

    m2c writes `if (((u32)((s32)0) >> 0x1FU) != 0) { goto L; }` where it could not model a
    condition. The guard is always false, so the statements after it are emitted but the branch
    structure is wrong - and on m8:fn_11_27304 the placeholder hid a whole 21-word
    rng -> float -> fdivs -> fcmpo -> mfcr -> rlwinm. -> bne block that retail HAS, which read
    as a mysterious -5-word coincidence until it was decoded. Removing the guard is not the fix
    (the real condition must be authored) but it is a measurable variant and it makes the
    dropped region obvious in the diff instead of invisible under a dead branch.
    """
    out = []
    for m in _PLACEHOLDER_GUARD.finditer(text):
        out.append((f"placeholder_unwrap:{m.group('label')}",
                    text[:m.start()] + text[m.end():]))
        if len(out) >= budget:
            break
    return out[:budget]


_COMPOUND_MASK = re.compile(
    r"^(?P<ind>[ \t]+)(?P<lhs>[A-Za-z_]\w*)\s*=\s*(?P<a>[^;]+?)\s*(?P<op>[&|^])\s*"
    r"(?P<b>[^;]+?)\s*;\s*$", re.MULTILINE)


def _t_stmt_split_compound_mask(text: str, budget: int):
    """Split `x = A & B;` into `x = A; x = x & B;` - two statements, not one expression.

    Measured on m2:fn_6_E450 (2,280 B): retail computes the mask's `andc` BEFORE the call it
    precedes and parks it in a callee-saved register, and every single-expression spelling made
    MWCC schedule it AFTER the call - the same result for do/while, for, ternary and six operand
    permutations. Writing it as two statements was one of the three edits that closed the unit at
    571/570 + one chain word.
    """
    out = []
    for m in _COMPOUND_MASK.finditer(text):
        lhs = m.group("lhs")
        rep = (f"{m.group('ind')}{lhs} = {m.group('a').strip()};\n"
               f"{m.group('ind')}{lhs} = {lhs} {m.group('op')} {m.group('b').strip()};")
        out.append((f"split_mask:{lhs}",
                    text[:m.start()] + rep + text[m.end():]))
        if len(out) >= budget:
            break
    return out[:budget]


_S32_FLOAT_CONST = re.compile(r"\(\s*s32\s*\)\s*(?P<sym>lbl_[0-9A-Za-z_]+)")


def _t_hoist_repeated_s32_float_const(text: str, budget: int):
    """Hoist a repeated `(s32) lbl_X` conversion into one local.

    An inline `(s32) lbl_X` costs a three-word `fctiwz/stfd/lwz` every time it is written; retail
    converts once and reuses the register. Measured on m2:fn_6_E450, where hoisting the cast of
    lbl_6_rodata_7C4 for its two call arguments removed a whole 3-word conversion.
    """
    out = []
    seen = set()
    for sym in _S32_FLOAT_CONST.findall(text):
        if sym in seen:
            continue
        if len(re.findall(r"\(\s*s32\s*\)\s*" + re.escape(sym), text)) < 2:
            continue
        seen.add(sym)
        var = f"s32c_{sym[-6:].lower()}"
        # declare after the last function-scope declaration block opener we can find
        decl_at = text.find("{")
        if decl_at < 0:
            continue
        body = text[decl_at + 1:]
        new_body = re.sub(r"\(\s*s32\s*\)\s*" + re.escape(sym), var, body)
        rep = text[:decl_at + 1] + f"\n    s32 {var} = (s32) {sym};" + new_body
        out.append((f"hoist_s32:{sym[-8:]}", rep))
        if len(out) >= budget:
            break
    return out[:budget]


_BYTE_MASK = re.compile(
    r"\*\s*\(\s*u8\s*\*\s*\)\s*(?P<p>[A-Za-z_][\w\.\[\]\->]*)\s*(?P<op>&=|\|=|\^=)\s*"
    r"(?P<mask>[^;]+);")


def _t_signed_byte_lvalue(text: str, budget: int):
    """Make the mask target a SIGNED byte lvalue: `*(u8 *)p &= M` -> `*(s8 *)p &= M`.

    The type of the lvalue decides the mask instruction. Measured on main:auto_fn_800979F8_text:
    `*(u8 *)p &= ~0x7F` makes MWCC emit `rlwinm r0,r0,24,24` (a left/right rotate pair), while
    `*(s8 *)p &= 0xFFFFFF80` emits retail's single `clrrwi r0,r0,7` - and that one change also
    dissolved a prologue `addi r0,r3,@l; mr r24,r0` staging sequence and all 27 register-colour
    differences, taking the unit from 97 words / 84.69 folded to exact.
    """
    out = []
    for m in _BYTE_MASK.finditer(text):
        rep = f"*(s8 *){m.group('p')} {m.group('op')} {m.group('mask').strip()};"
        out.append((f"signed_byte:{m.group('p')[:10]}",
                    text[:m.start()] + rep + text[m.end():]))
        if len(out) >= budget:
            break
    return out[:budget]


TRANSFORMS = {
    "const_param": _t_const_param,
    "u32_counter": _t_u32_counter,
    "chained_assign": _t_chained_assign,
    "branch_polarity": _t_branch_polarity,
    "volatile_index": _t_volatile_index,
    "restrict_alias": _t_restrict_alias,
    # extab wave levers, added so the factory generates them instead of a lane
    # hand-authoring them: the dynamic-frame prologue, the typed-global base, and
    # retail's dead store behind a branch.
    "aligned16_local": _t_aligned16_local,
    "global_direct": _t_global_direct,
    "dead_store_guard": _t_dead_store_guard,
    # two more measured levers, same reason: they are structural, so they transfer.
    "fp_assoc": _t_fp_assoc,
    "default_case_first": _t_default_case_first,
    "global_base_first": _t_global_base_first,
    # levers whose strategy rows existed while the generator did not: each produced an
    # empty variant list, which every caller read as "this lever does not apply".
    "call_arity": _t_call_arity,
    "assign_in_null_test": _t_assign_in_null_test,
    "min_max_gt_operand_order": _t_min_max_gt_operand_order,
    "byte_ptr": _t_byte_ptr,
    "index_loop": _t_index_loop,
    "escaping_array": _t_escaping_array,
    "early_return_guard_ordered_float": _t_early_return_guard_ordered_float,
    "flat_loop": _t_flat_loop,
    "dual_index": _t_dual_index,
    "counted_removal": _t_counted_removal,
    "struct_pad": _t_struct_pad,
    "index_scale": _t_index_scale,
    "extern_array_form": _t_extern_array_form,
    "negated_sum": _t_negated_sum,
    "strip_m2c_error_args": _t_strip_m2c_error_args,
    "split_base_pointer": _t_split_base_pointer,
    "plain_f32_cast": _t_plain_f32_cast,
    "m2c_bitwise_f32_identity": _t_m2c_bitwise_f32_identity,
    "negated_le_compare": _t_negated_le_compare,
    "bitor_swap": _t_bitor_swap,
    "extern_c_proto": _t_extern_c_proto,
    "m2c_placeholder_unwrap": _t_m2c_placeholder_unwrap,
    "stmt_split_compound_mask": _t_stmt_split_compound_mask,
    "hoist_repeated_s32_float_const": _t_hoist_repeated_s32_float_const,
    "signed_byte_lvalue": _t_signed_byte_lvalue,
    "decl_permute": _t_decl_permute,
}


def _gen_transform(name: str, text: str, budget: int):
    """Generate variants for a named transform, or RAISE.

    Silently returning [] for an unknown name is how eight registered `transform` rows sat
    in `permute_strategy` doing nothing: every caller read the empty list as "this lever
    does not apply to this body", so the lever looked priced and tested. permute_run records
    the exception per strategy in `strategy_errors`, so the gap is named in the run.
    """
    fn = TRANSFORMS.get(name)
    if fn is None:
        raise ValueError(f"no such transform {name!r}; known: {', '.join(sorted(TRANSFORMS))}")
    return fn(text, budget)


def _classify_transform(base: str, winner: str):
    """Which named transform reproduces the winner from the base? (transfer, not text)"""
    for name in TRANSFORMS:
        for _label, t in _gen_transform(name, base, 16):
            if t == winner:
                return name
    return None


# ---------------------------------------------------------------- shapes

def _shape_of(text: str) -> dict:
    """Normalized structural fingerprint: params, ordered decl types, call sequence, ctrl mix."""
    sig = re.search(r"\w+\s*\(([^)]*)\)\s*\{", text)
    params = []
    if sig:
        for a in sig.group(1).split(","):
            a = a.strip()
            if a:
                params.append("ptr" if "*" in a else ("f" if re.search(r"\b(?:f32|f64|float|double)\b", a) else "int"))
    decls = []
    blk = _decl_block(text, None)
    for line in (blk[2] if blk else []):
        t = re.match(r"\s*((?:const\s+|volatile\s+)*(?:u8|s8|u16|s16|u32|s32|f32|f64|void|char|int|signed|unsigned|\w+))",
                     line)
        if t:
            arr = "arr" if "[" in line else "scalar"
            decls.append(t.group(1).replace(" ", "") + ":" + arr)
    calls = re.findall(r"\b([A-Za-z_]\w*)\s*\(", text)
    calls = [c for c in calls if c not in ("if", "for", "while", "switch", "return", "sizeof")][:24]
    ctrl = {k: len(re.findall(r"\b" + k + r"\b", text))
            for k in ("if", "for", "while", "switch", "return")}
    return {"params": params, "decls": decls, "calls": calls, "ctrl": ctrl}


def _shape_hash(shape: dict) -> str:
    return _hash("shape", json.dumps(shape, sort_keys=True))[:16]


def _register_shape(con, unit, module, text, pct, recipe, source_hash, kind="body"):
    shape = _shape_of(text)
    h = _shape_hash(shape)
    now = time.time()

    def ins(c):
        c.execute("INSERT OR IGNORE INTO shape_store(shape_hash, kind, skeleton, n_units, "
                  "normalizer_version, ts) VALUES (?,?,?,0,1,?)",
                  (h, kind, json.dumps(shape), now))
        c.execute("INSERT OR REPLACE INTO unit_shape(unit, source_hash, shape_hash, kind, pct, "
                  "recipe, ts) VALUES (?,?,?,?,?,?,?)",
                  (unit, source_hash, h, kind, pct, recipe or "", now))
        # counts are recomputed, never incremented: re-registration must be idempotent.
        c.execute("UPDATE shape_store SET n_units=(SELECT COUNT(*) FROM unit_shape "
                  "WHERE shape_hash=?) WHERE shape_hash=?", (h, h))
    _run_tx(con, ins)
    return h, shape


def _record_fix(con, shape_hash, transform, unit, base_words, winner_words, recipe, conf="high"):
    fixed = sorted(set(base_words) - set(winner_words))

    def ins(c):
        c.execute("INSERT INTO shape_fix(shape_hash, transform, evidence_unit, fixed_json, "
                  "recipe, confidence, ts) VALUES (?,?,?,?,?,?,?) "
                  "ON CONFLICT(shape_hash, transform) DO UPDATE SET "
                  "fixed_json=excluded.fixed_json, evidence_unit=excluded.evidence_unit, "
                  "recipe=excluded.recipe, ts=excluded.ts",
                  (shape_hash, transform, unit, json.dumps(fixed), recipe or "", conf,
                   time.time()))
    _run_tx(con, ins)


def _source_text(unit: str | None, src: str | None) -> str | None:
    if src:
        return paths.input_path(src).read_text(errors="replace")
    if not unit:
        return None
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    con = _connect()
    try:
        row = con.execute("SELECT c_path FROM unit WHERE module=? AND name=?",
                          (module, name)).fetchone()
    finally:
        con.close()
    if row and row["c_path"]:
        p = paths.ROOT / row["c_path"]
        if p.is_file():
            return p.read_text(errors="replace")
    p = M.unit_paths(module, name)["src"]
    return p.read_text(errors="replace") if p.is_file() else None


def shape_extract(unit: str | None = None, src: str | None = None) -> dict:
    """The normalized shape of a body: hash + skeleton (params, decls, call sequence, ctrl mix)."""
    text = _source_text(unit, src)
    if text is None:
        return {"error": "need src (or an installed unit with a source)"}
    shape = _shape_of(text)
    con = _connect()
    try:
        row = con.execute("SELECT n_units FROM shape_store WHERE shape_hash=?",
                          (_shape_hash(shape),)).fetchone()
        fixes = [dict(r) for r in con.execute(
            "SELECT transform, evidence_unit, fixed_json, confidence FROM shape_fix "
            "WHERE shape_hash=?", (_shape_hash(shape),))]
    finally:
        con.close()
    return {"shape_hash": _shape_hash(shape), "skeleton": shape,
            "known_units": row["n_units"] if row else 0, "fixes": fixes}


def shape_match(unit: str | None = None, src: str | None = None) -> dict:
    """Sibling units with the same shape and the transforms that closed them.

    A unit with no installed source but a registered shape (an open unit whose candidate body
    was shaped) is answered from `unit_shape`: asking for `src` there made the tool unusable
    for exactly the units the shape layer was backfilled for, while `family_lookup` answered
    the same unit from the same table.
    """
    text = _source_text(unit, src)
    shape_source = "body"
    if text is not None:
        h = _shape_hash(_shape_of(text))
    else:
        if not unit:
            return {"error": "need src (or a unit with a source or a registered shape)"}
        resolved = paths.resolve_unit(unit)
        full = f"{resolved['module']}:{resolved['unit']}"
        probe = _connect()
        try:
            row = probe.execute("SELECT shape_hash, kind FROM unit_shape WHERE unit=?",
                                (full,)).fetchone()
        finally:
            probe.close()
        if not row:
            return {"error": "need src (or a unit with a source or a registered shape)"}
        h = row["shape_hash"]
        shape_source = f"unit_shape:{row['kind']}"
    con = _connect()
    try:
        fixes = [dict(r) for r in con.execute(
            "SELECT transform, evidence_unit, fixed_json, confidence FROM shape_fix "
            "WHERE shape_hash=? ORDER BY confidence DESC", (h,))]
        units = [dict(r) for r in con.execute(
            "SELECT us.unit, us.pct, us.recipe, us.kind, u.c_path, u.status "
            "FROM unit_shape us LEFT JOIN unit u "
            "ON (u.module || ':' || u.name) = us.unit "
            "WHERE us.shape_hash=? ORDER BY (u.status='matched') DESC, us.pct DESC LIMIT 20",
            (h,))]
    finally:
        con.close()
    out = {"shape_hash": h, "shape_source": shape_source, "siblings": units, "fixes": fixes}
    if unit and len(units) <= 1:
        # Only the unit itself: the exact-shape table is built from candidate bodies, so a
        # matched sibling (whose source is installed, not shaped) is missing from it and the
        # answer looked empty for a unit with four known structural siblings.
        try:
            import near_twin  # noqa: PLC0415
            fam = near_twin.families(unit=unit)
            peers = []
            for family in fam.get("families") or []:
                for member in family.get("members") or []:
                    if member and member != unit:
                        peers.append({"unit": member, "family": family.get("signature")})
            if peers:
                out["near_siblings"] = peers[:12]
                out["near_siblings_note"] = ("opcode-shape family members from near_twin; the "
                                             "exact-body shape index has no other member")
        except Exception as exc:  # noqa: BLE001
            out["near_siblings_error"] = f"{type(exc).__name__}: {exc}"
    return out



_CLASS_OPEN = re.compile(r"^\s*(?:class|struct)\s+(\w+)\s*(?::[^;{]*)?\{", re.MULTILINE)
_MEMBER_LINE = re.compile(r"^\s+[\w\s\*&]+?\b\w+(?:\[[^\]]*\])?\s*;\s*$")
_VIRT_LINE = re.compile(r"^\s*virtual\b[^;]*;\s*$")


def _class_block(text: str, cls: str | None = None):
    for m in _CLASS_OPEN.finditer(text):
        if cls and m.group(1) != cls:
            continue
        start = m.end()
        end = text.find("};", start)
        if end < 0:
            continue
        return m.group(1), start, end
    return None


def _gen_member_order(text: str, budget: int, name: str | None = None,
                      cls: str | None = None):
    blk = _class_block(text, cls)
    if not blk:
        return []
    _cname, start, end = blk
    body = text[start:end]
    lines = body.splitlines(keepends=True)
    idx = [i for i, ln in enumerate(lines)
           if _MEMBER_LINE.match(ln) and "virtual" not in ln and "static" not in ln
           and "typedef" not in ln and "using" not in ln]
    if len(idx) < 2:
        return []
    out = []
    for n, perm in enumerate(itertools.permutations(idx)):
        if n >= budget:
            break
        new = list(lines)
        for slot, src_i in zip(idx, perm):
            new[slot] = lines[src_i]
        out.append((f"member{n}", text[:start] + "".join(new) + text[end:]))
    return out


def _gen_vtable_order(text: str, budget: int, name: str | None = None,
                      cls: str | None = None):
    blk = _class_block(text, cls)
    if not blk:
        return []
    _cname, start, end = blk
    lines = text[start:end].splitlines(keepends=True)
    idx = [i for i, ln in enumerate(lines) if _VIRT_LINE.match(ln)]
    if len(idx) < 2:
        return []
    out = []
    for n, perm in enumerate(itertools.permutations(idx)):
        if n >= budget:
            break
        new = list(lines)
        for slot, src_i in zip(idx, perm):
            new[slot] = lines[src_i]
        out.append((f"vtbl{n}", text[:start] + "".join(new) + text[end:]))
    return out


def _gen_class_name(text: str, params: dict, budget: int, *a, **k):
    old, new = params.get("old"), params.get("new")
    if not old or not new or old not in text:
        return []
    return [(f"rename_{new}", re.sub(r"\b" + re.escape(old) + r"\b", new, text))]


def _gen_ctor_init(text: str, budget: int, *a, **k):
    out = []
    for i, m in enumerate(re.finditer(r"\b(\w+)::\1\s*\([^)]*\)\s*:\s*([^{]+)\{", text)):
        items = [it.strip() for it in m.group(2).split(",") if it.strip()]
        if len(items) < 2:
            continue
        head = text[m.start():m.start(2)]
        tail = text[m.end(2):]
        for n, perm in enumerate(itertools.permutations(items)):
            if n >= budget:
                break
            out.append((f"ctor{i}_{n}", text[:m.start()] + head +
                        ", ".join(perm) + tail))
        break
    return out[:budget]


def _source_fn_name(text: str, name: str | None) -> str | None:
    """The function name a strategy generator should target for THIS source.

    The unit name is a dtk split name (`auto_fn_800D6B68_text`), not necessarily the symbol the
    source defines (`fn_800D6B68`). Passing the split name to `_decl_block` made it find no
    signature, fall back to the first `{` (the `extern "C"` header block) and generate zero
    variants - `permute_run` reported trials=0 for every wave-local source even for decl_order.
    """
    if not name:
        return None
    cands = [name]
    stripped = name
    for pref in ("auto_fn_", "auto_"):
        if stripped.startswith(pref):
            stripped = stripped[len(pref):]
            break
    cands.append(stripped)
    for suffix in ("_text", "_data", "_bss", "_sbss", "_sdata", "_sdata2"):
        if stripped.endswith(suffix):
            cands.append(stripped[:-len(suffix)])
    m = re.search(r"\b(?:fn|func)_[0-9A-Fa-f]+", name)
    if m:
        cands.append(m.group(0))
    for c in cands:
        if c and re.search(r"\b" + re.escape(c) + r"\s*\(", text):
            return c
    m = re.search(r"^[A-Za-z_][\w\s\*]*?\b([A-Za-z_]\w*)\s*\([^;{]*\)\s*\{", text, re.MULTILINE)
    return m.group(1) if m else None


#: Kinds that describe a RECIPE (flags/compiler/post chain), not a source rewrite:
#: see permute_kinds.  The factory's flag ladder applies these, a source permuter cannot.
#: RECIPE_KINDS and RECALL_KINDS are imported at the top so the monkey shares one definition.


def _gen_strategy(con, text: str, strategy: str, budget: int, name: str | None = None):
    """Generate variants for one strategy, and NEVER return an empty list silently.

    A registered row that produces nothing for this body is indistinguishable from a lever that
    "does not apply" - and that is how three waves of callers concluded `decl_order` was a lever
    that never fires when in fact its row had empty params (defects #1072/#1073). The caller
    (permute_run) records the raise in `strategy_errors`, so the no-op is visible.
    """
    got = _gen_strategy_impl(con, text, strategy, budget, name)
    if got:
        return got
    row = con.execute("SELECT kind FROM permute_strategy WHERE name=?", (strategy,)).fetchone()
    kind = row["kind"] if row else "unknown"
    raise ValueError(f"strategy {strategy!r} (kind {kind}) produced NO variant for this body: "
                     f"either it has no site here or its row carries no usable params - read "
                     f"`strategy_errors` as 'this lever did not fire', not as 'it does not apply'")


def _gen_strategy_impl(con, text: str, strategy: str, budget: int, name: str | None = None):
    row = con.execute("SELECT kind, params FROM permute_strategy WHERE name=?",
                      (strategy,)).fetchone()
    if not row:
        # DEFECT #1072/#1073: `decl_order` is a KIND, not a row name, and callers write it
        # because that is its documented name. Raising was not enough either - the callers
        # swallowed it and returned results=[] for a body with nine distinct declarations, i.e.
        # a silent no-op. Resolve the kinds that HAVE an equivalent generator, and for the rest
        # name the registered rows of that kind instead of the whole library.
        _kind_alias = {"decl_order": "decl_permute"}
        if strategy in _kind_alias:
            return _gen_transform(_kind_alias[strategy], text, budget)
        _same_kind = [r["name"] for r in con.execute(
            "SELECT name FROM permute_strategy WHERE kind=? ORDER BY name", (strategy,))][:12]
        if _same_kind:
            raise ValueError(
                f"{strategy!r} is a KIND, not a strategy name - pass one of its registered "
                f"rows: " + ", ".join(_same_kind))
        names = [r["name"] for r in con.execute("SELECT name FROM permute_strategy "
                                                "WHERE kind IN ('transform','spelling') "
                                                "ORDER BY name")][:20]
        raise ValueError(f"unknown strategy {strategy!r}: pass a REGISTERED strategy NAME. "
                         f"Runnable: " + ", ".join(names))
    kind, params = row["kind"], json.loads(row["params"] or "{}")
    if kind == "decl_order":
        got = _gen_decl_order(text, budget, name)
        if got:
            return got
        # DEFECT #1072: the `decl_order` row exists with EMPTY params, so _gen_decl_order had
        # nothing to key on and returned [] - a silent no-op for a body with nine declarations.
        # The declaration-order generator that does work is the transform `decl_permute`.
        return _gen_transform("decl_permute", text, budget)
    if kind == "decl_insert":
        return _gen_decl_insert(text, params, budget, name)
    if kind == "array_size":
        return _gen_array(text, params, budget)
    if kind == "edit":
        return _gen_edit(text, [params], budget)
    if kind == "spellings":
        return _gen_spellings(text, budget, params)
    if kind == "member_order":
        return _gen_member_order(text, budget, name, params.get("class"))
    if kind == "vtable_order":
        return _gen_vtable_order(text, budget, name, params.get("class"))
    if kind == "class_name":
        return _gen_class_name(text, params, budget)
    if kind == "ctor_init":
        return _gen_ctor_init(text, budget)
    if kind == "transform":
        return _gen_transform(params.get("name", strategy), text, budget)
    if kind == "spelling":
        return _gen_registered_spelling(text, params, budget)
    if strategy_kind_reason(kind):
        # ~90 seeded rows carry these kinds, and raising for each one filled a caller's run
        # with errors it could not act on (lane235 #708). Say what the row IS and yield nothing.
        return iter(())
    raise ValueError(f"strategy {strategy!r} has unsupported kind {kind!r}: expected a "
                     f"generator kind (decl_order/decl_insert/array_size/edit/spellings/"
                     f"member_order/vtable_order/class_name/ctor_init/transform)")


# ---------------------------------------------------------------- spelling variants
#
# Semantics-preserving rewrites of ONE site, the other half of the allocator's input: the
# spelling of an expression decides which operand lives in which register, whether mwcc
# folds a mask, and which of two equivalent branch shapes it emits. Each entry is a
# (name, regex, replacement) triple applied at a single match; the variant label names the
# site so the ledger learns which spelling fixed which word.

_SIMPLE = r"(?:[A-Za-z_]\w*(?:\[[^\[\]]*\])?(?:->\w+)?)"


def _mask_to_tilde(m):
    x, hexv = m.group("x"), int(m.group("v"), 16)
    inv = (~hexv) & 0xFFFFFFFF
    rep = f"~{inv}" if inv < 0x100 else f"~0x{inv:X}"
    return f"{x} & {rep}"


def _tilde_to_mask(m):
    x, k = m.group("x"), int(m.group("k"))
    return f"{x} & 0x{((~k) & 0xFFFFFFFF):X}"


_SWAP = {"<=": ">=", ">=": "<=", "<": ">", ">": "<"}

_SPELLINGS = [
    ("not_to_eq0", re.compile(r"!(?P<x>" + _SIMPLE + r")"),
     lambda m: f"({m.group('x')} == 0)"),
    # `== 0` must not match the head of a hex literal: `kind == 0x6B` became `!kindx6B`.
    # `(?<![.\w])`: a field after `.`/`->` must not be rewritten alone, or `(*p).flag == 0`
    # becomes `(*p).!flag`.
    ("eq0_to_not", re.compile(r"(?<![.\w])(?P<x>" + _SIMPLE + r") == 0(?![xX0-9A-Za-z_.])"),
     lambda m: f"!{m.group('x')}"),
    ("addr_of_arr0", re.compile(r"&(?P<x>[A-Za-z_]\w*)\[0\]"),
     lambda m: m.group("x")),
    ("mask_to_tilde", re.compile(r"(?P<x>" + _SIMPLE + r")\s*&\s*0x(?P<v>[0-9A-Fa-f]{1,8})\b"),
     _mask_to_tilde),
    ("tilde_to_mask", re.compile(r"(?P<x>" + _SIMPLE + r")\s*&\s*~(?P<k>\d+)\b"),
     _tilde_to_mask),
    ("deref_to_index", re.compile(r"\*(?P<x>[A-Za-z_]\w*)\b(?!\s*[=;)])"),
     lambda m: f"{m.group('x')}[0]"),
    ("index0_to_deref", re.compile(r"(?P<x>[A-Za-z_]\w*)\[0\]"),
     lambda m: f"*{m.group('x')}"),
    ("u8cast_to_mask", re.compile(r"\(u8\)\s*(?P<x>" + _SIMPLE + r")"),
     lambda m: f"({m.group('x')} & 0xFF)"),
    ("arrow_to_dot", re.compile(r"(?P<x>[A-Za-z_]\w*)->(?P<f>\w+)"),
     lambda m: f"(*{m.group('x')}).{m.group('f')}"),
    # Both sides must be a single token: `[^()]+?` split `p->flag` at the '>' and produced
    # `if (flag == 0 < p-)`, which is not C.
    ("cmp_swap", re.compile(
        r"if\s*\(\s*(?P<a>[A-Za-z_]\w*(?:->\w+)?|0x[0-9A-Fa-f]+|\d+)"
        r"\s*(?P<op><=|>=|<|>)\s*"
        r"(?P<b>[A-Za-z_]\w*(?:->\w+)?|0x[0-9A-Fa-f]+|\d+)\s*\)"),
     lambda m: f"if ({m.group('b')} {_SWAP[m.group('op')]} {m.group('a')})"),
    ("eq_null_to_not", re.compile(r"(?<![.\w])(?P<x>[A-Za-z_]\w*(?:->\w+)?)\s*==\s*"
                                  r"(?:NULL|0)\b"),
     lambda m: f"!{m.group('x')}"),
    ("not_null_to_eq", re.compile(r"!(?P<x>[A-Za-z_]\w*(?:->\w+)?)\b"),
     lambda m: f"{m.group('x')} == NULL"),
    ("neq_zero_plain", re.compile(r"(?<![.\w])(?P<x>[A-Za-z_]\w*(?:->\w+)?)\s*!=\s*0\b"),
     lambda m: m.group("x")),
    ("add_swap", re.compile(r"\b(?P<a>[A-Za-z_]\w*)\s*\+\s*(?P<b>[A-Za-z_]\w*)\b"),
     lambda m: f"{m.group('b')} + {m.group('a')}"),
]


def _gen_spellings(text: str, budget: int, params: dict | None = None,
                   con=None, module: str = "") -> list:
    """One variant per spelling site, then pairwise combinations of two different sites.

    When `con` is supplied the registered spelling library (kind='spelling', already ordered
    by measured payoff) is appended after the hardcoded `_SPELLINGS`.  The factory's spell
    stage (`permute_spell`) used to see only the hardcoded list, so a spelling an agent
    contributed through `spelling_add` reached the shape stage but never the spell stage.
    A quarter of the budget is reserved for the library when it is available, otherwise a
    body with many hardcoded sites would crowd it out and the contribution would still not
    be tried.
    """
    only = (params or {}).get("only")
    # Reserve budget only for library variants that actually exist in this body: a fixed
    # quarter reserved unconditionally cost every body with no library match a quarter of
    # its hardcoded variants (the library is usually a miss on a given body).
    pre_lib = []
    if con is not None:
        try:
            pre_lib = _library_spellings(con, text, module, max(2, budget // 4))
        except Exception:  # noqa: BLE001 - a bad row must not lose the hardcoded variants
            pre_lib = []
    hard_budget = max(1, budget - len(pre_lib))
    variants = []
    sites = []  # (label, kind_name, regex, replacement, matched_text)
    for name, rx, rep in _SPELLINGS:
        if only and name not in only:
            continue
        for i, m in enumerate(rx.finditer(text)):
            try:
                new = text[:m.start()] + rep(m) + text[m.end():]
            except (KeyError, IndexError, ValueError):
                continue
            if new == text:
                continue
            label = f"spell:{name}#{i}"
            variants.append((label, new))
            sites.append((label, name, rx, rep))
            if len(variants) >= hard_budget:
                break
        if len(variants) >= hard_budget:
            break
    # pairwise: apply a second, different site's rewrite to the first variant's text
    for i in range(len(sites)):
        if len(variants) >= hard_budget:
            break
        t = variants[i][1]
        for j in range(i + 1, len(sites)):
            if sites[i][1] == sites[j][1]:
                continue  # same spelling kind: usually the same site twice
            rx_j, rep_j = sites[j][2], sites[j][3]
            m2 = rx_j.search(t)
            if not m2:
                continue
            try:
                t2 = t[:m2.start()] + rep_j(m2) + t[m2.end():]
            except (KeyError, IndexError, ValueError):
                continue
            variants.append((f"{sites[i][0]}+{sites[j][0]}", t2))
            if len(variants) >= hard_budget:
                break
    variants += pre_lib
    # Dedupe by body text: two spellings can produce the same body, and compiling it twice
    # is pure waste.
    seen = set()
    out = []
    for label, t in variants:
        h = _hash(t)
        if h in seen:
            continue
        seen.add(h)
        out.append((label, t))
        if len(out) >= budget:
            break
    return out


# ---------------------------------------------------------------- registered spellings
#
# A hardcoded spelling lives in _SPELLINGS and needs a code edit. A REGISTERED spelling is a
# row (kind='spelling', params={pattern, replacement, flags?}) so a lane that discovers a
# reusable rewrite can add it through spelling_add and every later body gets it. Global by
# default: ``scope`` is kept for provenance and for demotion, not for filtering.
#
# The replacement may use ``{name}`` or ``\\g<name>`` placeholders. Only named groups are
# expanded, so a malformed template loses that site instead of corrupting the body.

SPELLING_MAX_SITES = 32
SPELLING_NAME = re.compile(r"^[a-z0-9_]{3,48}$")


def _spelling_flags(flags: str) -> int:
    out = 0
    for f in flags or "":
        out |= {"i": re.IGNORECASE, "m": re.MULTILINE, "s": re.DOTALL}.get(f, 0)
    return out


def _spelling_template(rep: str) -> str:
    # `{name}` is this tool's documented spelling; `(?P=name)` is the PCRE backreference that
    # agents write naturally and that m.expand does NOT understand - it was emitted literally,
    # producing `f32 (?P=s);` (an uncompilable cell) instead of the intended rewrite
    # (lane112 #264).
    rep = re.sub(r"\(\?P=(\w+)\)", r"\\g<\1>", rep)
    # `$1` / `${name}` are the shell/perl spellings half the library was written with. Python
    # expands neither, so they leaked into the body as literal `$e` - invalid C in a cell that
    # then counted as a generator failure rather than a strategy bug (lane112 #264).
    rep = re.sub(r"\$\{(\w+)\}", r"\\g<\1>", rep)
    rep = re.sub(r"\$(\w+)", r"\\g<\1>", rep)
    return re.sub(r"\{(\w+)\}", r"\\g<\1>", rep)


def _spelling_compile(params: dict):
    pattern = (params or {}).get("pattern") or ""
    # Both spellings of the replacement key have been required at different times; a lane
    # that guessed `replace` was told "a spelling needs 'pattern' and 'replacement'" although
    # it had supplied a replacement (lane65). Accept either.
    replacement = (params or {}).get("replacement")
    if replacement is None:
        replacement = (params or {}).get("replace")
    if not pattern or replacement is None:
        raise ValueError("a spelling needs 'pattern' and 'replacement'")
    # The tool's description tells agents to use NAMED groups and shows `(?<v>...)`, but Python
    # spells that `(?P<v>...)` and re.compile raised "unknown extension ?<v at position 1"
    # (lane52). Accept the documented spelling by translating it.
    pattern = re.sub(r"\(\?<([A-Za-z_]\w*)>", r"(?P<\1>", pattern)
    return re.compile(pattern, _spelling_flags((params or {}).get("flags") or "")), replacement


def _gen_registered_spelling(text: str, params: dict, budget: int):
    rx, rep = _spelling_compile(params)
    tmpl = _spelling_template(rep)
    out = []
    for i, m in enumerate(rx.finditer(text)):
        if i >= SPELLING_MAX_SITES or len(out) >= budget:
            break
        try:
            expanded = m.expand(tmpl)
        except (re.error, IndexError, KeyError):
            continue
        # A template that still carries a backreference construct means the strategy is
        # malformed; emitting it writes a body that cannot parse. Skip the site, do not leak it.
        if "(?P=" in expanded or "(?P<" in expanded:
            continue
        new = text[:m.start()] + expanded + text[m.end():]
        if new != text:
            out.append((f"site{i}", new))
    return out


def _library_spellings(con, text: str, module: str, budget: int):
    """Registered spellings, best historical payoff first (global + this module)."""
    # Aggregate the payoff per strategy: permute_effect is keyed (strategy, scope), so a
    # spelling measured in several modules joined once per scope and the library yielded the
    # (identical) variant several times, spending the budget it was meant to save.  GROUP BY
    # makes one row per spelling with the summed payoff.
    # Contextual order: a spelling that paid off in THIS module comes first, then the
    # all-scope net.  The global order alone tried a main-only lever first on every module.
    rows = con.execute(
        "SELECT s.name, s.params, s.scope, COALESCE(e.fixed,0) AS fixed, "
        "COALESCE(e.broke,0) AS broke FROM permute_strategy s "
        "LEFT JOIN (SELECT strategy, "
        "                  SUM(CASE WHEN scope=? THEN fixed ELSE 0 END) AS mfx, "
        "                  SUM(CASE WHEN scope=? THEN broke ELSE 0 END) AS mbr, "
        "                  SUM(fixed) AS fixed, SUM(broke) AS broke "
        "           FROM permute_effect GROUP BY strategy) e ON e.strategy = s.name "
        "WHERE s.kind='spelling' AND s.scope IN ('', ?) "
        "ORDER BY (COALESCE(e.mfx,0) - COALESCE(e.mbr,0)) DESC, "
        "         (COALESCE(e.fixed,0) - COALESCE(e.broke,0)) DESC, s.ts DESC",
        (module, module, module)).fetchall()
    out = []
    for r in rows:
        if len(out) >= budget:
            break
        try:
            rx, rep = _spelling_compile(json.loads(r["params"] or "{}"))
        except (ValueError, re.error):
            continue
        tmpl = _spelling_template(rep)
        for i, m in enumerate(rx.finditer(text)):
            if i >= SPELLING_MAX_SITES or len(out) >= budget:
                break
            try:
                new = text[:m.start()] + m.expand(tmpl) + text[m.end():]
            except (re.error, IndexError, KeyError):
                continue
            if new != text:
                out.append((f"strategy:{r['name']}#{i}", new))
    return out


def spelling_add(name: str, pattern: str, replacement: str, flags: str = "",
                 notes: str = "", sample: str = "", evidence: str = "") -> dict:
    """Register a reusable spelling (regex + template) for every later body.

    ``sample`` is optional body text: when given, the pattern is measured against it and the
    hit count is returned, so a lever that matches nothing is caught at registration time
    instead of quietly wasting every sweep's budget.
    """
    if not SPELLING_NAME.match(name or ""):
        raise ValueError("name must be 3-48 chars of [a-z0-9_]")
    if "(?P=" in replacement and not re.search(r"\(\?P=\w+\)", replacement):
        raise ValueError("replacement has a malformed backreference; use {name} or (?P=name)")
    rx, _rep = _spelling_compile({"pattern": pattern, "replacement": replacement,
                                  "flags": flags})
    if not rx.groupindex:
        raise ValueError("pattern must define at least one NAMED group for the template")
    hits = None
    if sample:
        hits = sum(1 for _ in rx.finditer(sample))
        if hits == 0:
            raise ValueError("pattern matched nothing in the supplied sample")
        if hits > SPELLING_MAX_SITES:
            raise ValueError(f"pattern matched {hits} sites (cap {SPELLING_MAX_SITES})")
    con = _connect()
    try:
        _seed(con)
        con.execute(
            "INSERT OR REPLACE INTO permute_strategy"
            "(name, kind, params, notes, author, ts, scope, evidence) "
            "VALUES (?,?,?,?,?,?,?,?)",
            (name, "spelling",
             json.dumps({"pattern": pattern, "replacement": replacement, "flags": flags}),
             notes or f"registered spelling: {pattern} -> {replacement}",
             "mcp:agent", time.time(), "", evidence or ""))
        con.commit()
        total = con.execute(
            "SELECT COUNT(*) FROM permute_strategy WHERE kind='spelling'").fetchone()[0]
    finally:
        con.close()
    return {"recorded": True, "name": name, "hits": hits, "total_spellings": total}


def spelling_list(module: str = "") -> dict:
    """Every registered spelling with its measured payoff, best first."""
    con = _connect()
    try:
        # permute_effect is keyed (strategy, scope); join its per-strategy aggregate or a
        # spelling measured in several modules is listed once per module (extern_f32_to_const
        # appeared six times).
        rows = con.execute(
            "SELECT s.name, s.params, s.notes, s.scope, s.evidence, "
            "COALESCE(e.tries,0) AS tries, COALESCE(e.fixed,0) AS fixed, "
            "COALESCE(e.broke,0) AS broke, COALESCE(e.best_pass,0) AS best_pass "
            "FROM permute_strategy s "
            "LEFT JOIN (SELECT strategy, SUM(tries) AS tries, SUM(fixed) AS fixed, "
            "                  SUM(broke) AS broke, MAX(best_pass) AS best_pass "
            "           FROM permute_effect GROUP BY strategy) e ON e.strategy = s.name "
            "WHERE s.kind='spelling' "
            "ORDER BY (COALESCE(e.fixed,0) - COALESCE(e.broke,0)) DESC, s.name").fetchall()
    finally:
        con.close()
    out = []
    for r in rows:
        params = json.loads(r["params"] or "{}")
        out.append({"name": r["name"], "pattern": params.get("pattern"),
                    "replacement": params.get("replacement"),
                    "flags": params.get("flags") or "", "scope": r["scope"],
                    "evidence": r["evidence"], "notes": r["notes"],
                    "tries": r["tries"], "fixed": r["fixed"], "broke": r["broke"],
                    "best_pass": r["best_pass"]})
    return {"module": module, "count": len(out), "spellings": out}


def _gen_edit(text: str, edits: list[dict], budget: int):
    out = []
    labels = []
    for e in edits:
        find, rep = e.get("find"), e.get("replace")
        if not find or find not in text:
            continue
        out.append((e.get("label") or find[:12], text.replace(find, rep)))
        labels.append((e.get("label") or find[:12], find, rep))
    # pairwise combinations of independent edits (the "two ideas together" space)
    if len(labels) > 1:
        for i in range(len(labels)):
            for j in range(i + 1, len(labels)):
                la, fa, ra = labels[i]
                lb, fb, rb = labels[j]
                t = text.replace(fa, ra)
                if fb in t:
                    out.append((f"{la}+{lb}", t.replace(fb, rb)))
                if len(out) >= budget:
                    break
            if len(out) >= budget:
                break
    return out[:budget]


# ---------------------------------------------------------------- priors from the ledger

def _priors(con, unit: str, still: list[int]) -> list[str]:
    """Strategy names ordered by how often they fixed a word that is still bad here."""
    if not still:
        return []
    marks = ",".join("?" for _ in still)
    rows = con.execute(
        f"SELECT axes, COUNT(*) AS n FROM permute_word WHERE unit=? AND state='fixed' "
        f"AND off IN ({marks}) GROUP BY axes ORDER BY n DESC LIMIT 10",
        (unit, *still)).fetchall()
    return [r["axes"] for r in rows if r["axes"]]


# ---------------------------------------------------------------- public operations

def _materialise(unit: str, text: str, suffix: str, label: str) -> str:
    safe = re.sub(r"\W", "_", label)[:40]
    d = paths.ROOT / "scratch" / "permute" / unit.replace(":", "_")
    d.mkdir(parents=True, exist_ok=True)
    p = d / f"{safe}.{suffix}"
    p.write_text(text)
    return paths.relative(p)


def _line_hunks(base: str, winner: str) -> list[dict]:
    """Line-level diff hunks: source edits are whole lines, not single characters."""
    import difflib  # noqa: PLC0415
    a = base.splitlines(keepends=True)
    b = winner.splitlines(keepends=True)
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    hunks = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        find = "".join(a[i1:i2])
        rep = "".join(b[j1:j2])
        if not find:
            continue
        hunks.append({"find": find, "replace": rep, "tag": tag})
    return hunks


def _promote_single(base: str, winner: str):
    """If two sources differ by exactly one unique LINE edit, return it as find/replace."""
    hunks = _line_hunks(base, winner)
    if len(hunks) != 1:
        return None
    find, rep = hunks[0]["find"], hunks[0]["replace"]
    if not find or len(find) > 800 or base.count(find) != 1:
        return None
    return {"find": find, "replace": rep}


def _auto_promote(con, unit: str, module: str, label: str, base: str, winner: str):
    """A passing single edit becomes a reusable strategy row - the pool grows on every win.

    The winning base/winner pair also feeds the SHAPE layer: the base's normalized shape is
    registered, and the delta is classified into a named transform so the fix transfers to
    other units with the same shape (textual edits do not).
    """
    # shape + transform classification always runs on a pass, even when the diff is not a
    # single unique edit (multi-hunk winners still teach the shape).
    try:
        shape_hash, _shape = _register_shape(con, unit, module, base, 100.0, "", _hash(base))
    except Exception:  # noqa: BLE001
        shape_hash = None
    transform = _classify_transform(base, winner)
    if shape_hash and transform:
        try:
            _record_fix(con, shape_hash, transform, unit, {}, {}, "")
        except Exception:  # noqa: BLE001
            pass
    if transform:
        name = f"transform:{transform}"
        def ins_t(c):
            c.execute(
                "INSERT OR IGNORE INTO permute_strategy"
                "(name, kind, params, notes, author, ts, scope, evidence) "
                "VALUES (?,?,?,?,?,?,?,?)",
                (name, "transform", json.dumps({"name": transform}),
                 "auto-classified from a passing trial", "mcp:permute_run",
                 time.time(), module, f"{unit}:{label}"))
        _run_tx(con, ins_t)
    edit = _promote_single(base, winner)
    if not edit:
        return None
    name = "edit:" + _hash(edit["find"], edit["replace"])[:10]

    def ins(c):
        c.execute(
            "INSERT OR IGNORE INTO permute_strategy"
            "(name, kind, params, notes, author, ts, scope, evidence) VALUES (?,?,?,?,?,?,?,?)",
            (name, "edit", json.dumps(edit),
             f"auto-distilled from a passing trial ({label})", "mcp:permute_run",
             time.time(), module, f"{unit}:{label}"))

    _run_tx(con, ins)
    return name


def _trial_grid(unit, module, base_text, base_hash, base_words, variants, compilers,
                flags_sets, jobs, con, author, suffix, budget, default_strategy="",
                post=""):
    from handlers.prototyping import _asm_report  # noqa: PLC0415
    trials = []
    combos = [(c, f) for c in (compilers or [None]) for f in (flags_sets or [None])]
    work = []
    for label, text in variants[:budget]:
        src = _materialise(unit, text, suffix, label)
        asm = _asm_report(paths.ROOT / src, unit.rpartition(":")[2])
        if asm["asm_blocks"] and not asm["asm_allowed"]:
            trials.append({"label": label, "src": src, "built": False,
                           "error": "inline asm block(s) - not admissible"})
            continue
        for comp, flags in combos:
            work.append((label, src, comp, flags))

    # sqlite connections are thread-bound: preload the cache here and do every ledger write
    # in this thread after the pool returns. Workers only compile and measure.
    cached: dict[tuple, dict] = {}
    for row in con.execute("SELECT * FROM permute_try WHERE unit=? AND base_hash=?",
                           (unit, base_hash)):
        cached[(row["payload"], row["compiler"], row["flags"])] = dict(row)

    def run(item):
        label, src, comp, flags = item
        hit = cached.get((label, comp or "", " ".join(flags or [])))
        if hit:
            def _num(v):
                try:
                    return float(v) if v not in (None, "") else None
                except (TypeError, ValueError):
                    return None
            return {"label": label, "src": src, "compiler": comp, "flags": flags,
                    "built": True, "pct": hit["pct"], "diff_count": hit["diff_count"],
                    "ok": bool(hit["ok"]), "cached": True,
                    # The columns exist; the cache branch dropped them, so a matrix read had
                    # only the positional pct and no aligned tuple (lane68, lane75).
                    "seq_exact": _num(hit["seq_exact"]),
                    "folded_exact": _num(hit["folded_exact"]),
                    "fixed": json.loads(hit["fixed_json"] or "[]"),
                    "broke": json.loads(hit["broke_json"] or "[]")}
        # DEFECT #1604: a body already scored in body_measure does not need a second
        # compile+diff here.  `measure()` in the ladder serves that same memo row from `src`
        # later, so only the redundant compiler invocation is removed; an installable body,
        # an ambiguous recipe and an unproven asm block are never short-circuited.
        memo = None
        if BODY_MEMO_SKIP:
            try:
                from cand_search import memo_preview  # noqa: PLC0415 - cand_search imports us
                memo = memo_preview(unit, src, comp, flags, post)
            except Exception:  # noqa: BLE001 - the cache is an optimisation, never a verdict
                memo = None
        if memo is not None:
            if not memo.get("built"):
                return {"label": label, "src": src, "compiler": comp, "flags": flags,
                        "built": False, "memo_skipped": True,
                        "error": "memo: recorded build failure, compile skipped"}
            size = memo.get("size") or {}
            return {"label": label, "src": src, "compiler": comp, "flags": flags,
                    "built": True, "pct": memo.get("positional_pct") or 0.0,
                    "diff_count": 0, "ok": False, "memo_skipped": True,
                    "seq_exact": memo.get("seq_exact"),
                    "folded_exact": memo.get("folded_exact"),
                    "size_equal": memo.get("size_equal"),
                    "size": size.get("cand") if isinstance(size, dict) else None,
                    "verdict": "memo: body already measured non-exact; compile skipped",
                    "_words": {}}
        res = _measure(unit, src, comp, flags, post)
        if not res.get("built"):
            return {"label": label, "src": src, "compiler": comp, "flags": flags,
                    "built": False, "error": res.get("error", "")}
        return {"label": label, "src": src, "compiler": res["compiler"],
                "flags": res["flags"], "built": True, "pct": res["pct"],
                "diff_count": res["diff_count"], "ok": res["ok"],
                "seq_exact": res.get("seq_exact"),
                "folded_exact": res.get("folded_exact"),
                "size_equal": res.get("size_equal"), "size": res.get("size"),
                "verdict": res["verdict"], "_words": res["words"]}

    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, min(jobs, 12))) as pool:
        out = list(pool.map(run, work))

    texts = {label: text for label, text in variants}
    for r in out:
        words = r.pop("_words", None)
        if words is not None:
            strategy = (r["label"].split(":", 1)[0]
                        if ":" in r["label"] else default_strategy)
            # DEFECT #1612: a memo-skipped body carries `_words={}` because the memo has
            # no per-word diff.  Passing the real `base_words` would make `_ledger` compute
            # `fixed = set(base_words) - set({})` = every bad word, writing a "fixed"
            # permute_word row for each and O(n^2) fabricated cofix pairs for a body that
            # was never compiled.  Record the trial, but with zero word deltas on both
            # sides, exactly like a permute_try cache hit (which skips _ledger altogether).
            ledger_base = {} if r.get("memo_skipped") else base_words
            delta = _ledger(con, unit, module, "permuter", base_hash, r["label"],
                            r["compiler"], r["flags"],
                            {"pct": r["pct"], "diff_count": r["diff_count"],
                             "ok": r["ok"], "verdict": r.get("verdict", ""),
                             "seq_exact": r.get("seq_exact"),
                             "folded_exact": r.get("folded_exact"),
                             "words": words},
                            ledger_base, author, strategy=strategy, scope=module)
            r.update(delta)
            if r.get("ok") and r["label"] in texts:
                r["promoted"] = _auto_promote(con, unit, module, r["label"],
                                              base_text, texts[r["label"]])
    out.extend(trials)
    # Rank by the progress tuple, never positional pct: a correction that relocates a block
    # lowers fixed-offset pct while being the better body.
    out.sort(key=lambda r: (not r.get("ok"),
                            0 if r.get("size_equal") else 1,
                            -(r.get("seq_exact") or -1),
                            -(r.get("folded_exact") or -1),
                            -(r.get("pct") or 0)))
    return out


def _base(unit, src, compiler, flags):
    res = _measure(unit, src, compiler, flags)
    if not res.get("built"):
        raise ValueError(f"base source does not compile: {res.get('error','')[-500:]}")
    text = paths.input_path(src).read_text(errors="replace")
    return text, res


def permute_body(unit: str, ideas: list, compilers: list[str] | None = None,
                 flags_sets: list[list[str]] | None = None, jobs: int = 8,
                 budget: int = 64) -> dict:
    """Measure alternative FULL BODIES for one unit, with the shared cache + word ledger."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    variants = []
    for i, idea in enumerate(ideas or []):
        label = (idea.get("label") if isinstance(idea, dict) else None) or f"body{i}"
        text = idea.get("text") if isinstance(idea, dict) else None
        if not text:
            raise ValueError(f"ideas[{i}] needs a 'text' body")
        variants.append((label, text))
    # the first idea is the base whose bad words every other trial is compared against
    base_src = _materialise(unit, variants[0][1], "c", f"{name}_base")
    base_res = _measure(unit, base_src, (compilers or [None])[0], (flags_sets or [None])[0])
    if not base_res.get("built"):
        raise ValueError(f"base body does not compile: {base_res.get('error','')[-500:]}")
    con = _connect()
    try:
        _seed(con)
        rows = _trial_grid(unit, module, variants[0][1], _hash(unit, variants[0][1]),
                           base_res["words"], variants, compilers, flags_sets, jobs, con,
                           "mcp:permute_body", "c", budget, default_strategy="body")
    finally:
        con.close()
    return {"unit": unit, "trials": len(rows), "base_pct": base_res["pct"],
            "published": _publish_pass(unit, rows, base_res, "mcp:permute", "permute"),
            "results": rows[:40], "passed": any(r.get("ok") for r in rows)}


def permute_edit(unit: str, src: str, edits: list, combine: bool = True,
                 compilers: list[str] | None = None,
                 flags_sets: list[list[str]] | None = None, jobs: int = 8,
                 budget: int = 64) -> dict:
    """Try find/replace ideas on an existing body (single and pairwise combinations)."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    text, base_res = _base(unit, src, (compilers or [None])[0], (flags_sets or [None])[0])
    variants = _gen_edit(text, edits, budget) if combine else []
    if not combine:
        variants = [(e.get("label") or e["find"][:12], text.replace(e["find"], e["replace"]))
                    for e in edits if e.get("find") in text]
    if not variants:
        return {"unit": unit, "trials": 0, "error": "no edit matched the base source",
                "results": []}
    con = _connect()
    try:
        _seed(con)
        rows = _trial_grid(unit, module, text, _hash(unit, text), base_res["words"],
                           variants, compilers, flags_sets, jobs, con,
                           "mcp:permute_edit", paths.input_path(src).suffix.lstrip(".") or "c",
                           budget, default_strategy="edit")
    finally:
        con.close()
    return {"unit": unit, "trials": len(rows), "base_pct": base_res["pct"],
            "published": _publish_pass(unit, rows, base_res, "mcp:permute", "permute"),
            "results": rows[:40], "passed": any(r.get("ok") for r in rows)}


def _publish_pass(unit: str, rows: list[dict], base: dict | None, author: str,
                  wave_prefix: str):
    """Store the first passing body so the factory can acquire it.

    permute_* recorded the trial and the finding, but the winning body stayed in
    scratch/permute and `cand_store` never saw it: a lane had to publish by hand.
    """
    hit = next((r for r in rows if r.get("ok") and r.get("src")), None)
    if not hit:
        return None
    try:
        from handlers.publish import publish_measured_body  # noqa: PLC0415
        p = paths.input_path(hit["src"])
        return publish_measured_body(
            unit, p.read_text(errors="replace"), row=hit,
            compiler=hit.get("compiler"), flags=hit.get("flags") or [],
            post="", suffix=p.suffix or ".c", path=str(hit["src"]),
            wave=f"{wave_prefix}_{int(time.time())}",
            label=str(hit.get("label") or "pass"), author=author,
            previous=base, installable=True, source_kind=wave_prefix,
            record_finding=False)
    except Exception as exc:  # noqa: BLE001 - persistence must not fail the search
        return {"published": False, "error": f"{type(exc).__name__}: {exc}"[:300]}


def _fold_recipe(compilers, flags_sets, compiler, flags):
    """Accept BOTH recipe spellings: `compilers`/`flags_sets` and `compiler`/`flags`.

    The tool was documented with the singular names and implemented with the plural ones, so a
    caller who passed `compiler='GC/1.2.5n', flags=['-O4,p','-fp_contract','off']` had them
    silently ignored and every row measured at the GC/2.6 default: a gc-1.x unit then reported a
    false regression for every strategy, which reads as "the lever made it worse" when nothing
    about the source varied (defect #890).
    """
    comps = list(compilers or [])
    if compiler and compiler not in comps:
        comps = [compiler, *comps]
    sets = [list(f) for f in (flags_sets or [])]
    if flags:
        single = list(flags)
        if single not in sets:
            sets = [single, *sets]
    return comps, sets


def permute_run(unit: str, src: str, strategies: list[str] | None = None,
                compilers: list[str] | None = None,
                flags_sets: list[list[str]] | None = None, jobs: int = 8,
                budget: int = 64, compiler: str | None = None,
                flags: list[str] | None = None, post: str = "") -> dict:
    """Run named strategies (and their pairwise combinations) against one base body.

    `post` is the fixer chain the trials are scored with. Omitting it ranks the RAW body,
    which understates a unit whose exactness lives in its chain (defect #1059); pass the
    unit's chain (`"all"` or a named list) to rank what an install would measure.
    """
    compilers, flags_sets = _fold_recipe(compilers, flags_sets, compiler, flags)
    flags_sets = _normalise_flags_sets(flags_sets)
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    text, base_res = _base(unit, src, (compilers or [None])[0], (flags_sets or [None])[0])
    fn_name = _source_fn_name(text, name)
    con = _connect()
    try:
        _seed(con)
        if strategies:
            names = strategies
        else:
            # ORDER BY MEASURED YIELD, not by name. permute_effect records, per strategy and
            # scope, how many units it fixed vs broke; a budget-limited run should spend its
            # variants on the strategies that have actually closed units before. Alphabetical
            # order spent them on whichever name sorted first.
            try:
                # Contextual: this module's net payoff first, then the all-scope net.
                # permute_effect is keyed (strategy, scope), so a lever that only ever
                # fixed small main units should not lead on an m89 dispatcher.
                names = [r["name"] for r in con.execute(
                    "SELECT s.name, "
                    "       COALESCE(SUM(CASE WHEN e.scope=? THEN e.fixed ELSE 0 END),0) mfx, "
                    "       COALESCE(SUM(CASE WHEN e.scope=? THEN e.broke ELSE 0 END),0) mbr, "
                    "       COALESCE(SUM(e.fixed),0) fx, COALESCE(SUM(e.broke),0) br, "
                    "       COALESCE(MAX(e.best_pass),0) bp, COALESCE(SUM(e.tries),0) tr "
                    "FROM permute_strategy s LEFT JOIN permute_effect e "
                    "ON e.strategy = s.name "
                    "WHERE COALESCE(s.scope,'') <> '__retired__' "
                    "GROUP BY s.name "
                    "ORDER BY (mfx - mbr) DESC, (fx - br) DESC, bp DESC, tr DESC, s.name",
                    (module, module))]
            except Exception:  # noqa: BLE001 - ordering is an optimisation
                names = [r["name"] for r in con.execute(
                    "SELECT name FROM permute_strategy "
                    "WHERE COALESCE(scope,'') <> '__retired__' ORDER BY name")]
        variants = []
        per = max(2, budget // max(1, len(names) or 1))
        # A named strategy that generates NOTHING is invisible otherwise: lane43 asked for
        # decl_order among seven names, got 8 trials, none of them decl_order, and had to
        # generate the 24 declaration orders by hand. Count per-strategy yield and report the
        # empty and unknown names.
        known = {r[0] for r in con.execute("SELECT name FROM permute_strategy")}
        strategy_yield: dict[str, int] = {}
        strategy_errors: dict[str, str] = {}
        strategy_skipped: dict[str, str] = {}
        for s in names:
            made = 0
            try:
                gen = list(_gen_strategy(con, text, s, per, fn_name))
            except Exception as exc:  # noqa: BLE001 - one bad name must not lose the run
                # `_gen_strategy` raises for an unregistered name; that used to abort the
                # whole call, so one typo cost every other strategy's trials (lane43 class).
                strategy_errors[s] = f"{type(exc).__name__}: {exc}"[:200]
                strategy_yield[s] = 0
                continue
            for label, t in gen:
                variants.append((f"{s}:{label}", t))
                made += 1
            strategy_yield[s] = made
            if made == 0:
                row_kind = con.execute("SELECT kind FROM permute_strategy WHERE name=?",
                                       (s,)).fetchone()
                reason = strategy_kind_reason((row_kind[0] if row_kind else "") or "")
                if reason:
                    strategy_skipped[s] = reason
        # pairwise combinations of single-edit strategies
        edits = []
        for s in names:
            row = con.execute("SELECT kind, params FROM permute_strategy WHERE name=?",
                              (s,)).fetchone()
            if row and row["kind"] == "edit":
                p = json.loads(row["params"] or "{}")
                edits.append({"label": s, **p})
        if len(edits) > 1:
            for label, t in _gen_edit(text, edits, budget):
                variants.append((f"combo:{label}", t))
        rows = _trial_grid(unit, module, text, _hash(unit, text), base_res["words"],
                           variants, compilers, flags_sets, jobs, con,
                           "mcp:permute_run", paths.input_path(src).suffix.lstrip(".") or "c",
                           budget, post=post)
        priors = _priors(con, unit, sorted(base_res["words"]))
    finally:
        con.close()
    exhausted = len(rows) < budget
    rows.sort(key=lambda r: ((r.get("seq_exact") if r.get("seq_exact") is not None else -1),
                             r.get("ok") or False, r.get("pct") or -1), reverse=True)
    empty_strategies = [k for k, v in strategy_yield.items() if v == 0]
    unknown_strategies = [k for k in names if k not in known]
    return {"unit": unit, "strategies": names, "trials": len(rows),
            "strategy_yield": strategy_yield,
            "empty_strategies": empty_strategies,
            "unknown_strategies": unknown_strategies,
            **({"strategy_errors": strategy_errors} if strategy_errors else {}),
            **({"strategy_skipped": strategy_skipped,
                "strategy_skipped_means": ("these rows are a RECIPE or a RECALL, not a source "
                                          "generator; the factory's recipe search applies a "
                                          "recipe row and a recall row is documentation")}
               if strategy_skipped else {}),
            **({"strategy_note": (
                "these names produced no variant for THIS body: the generator found no "
                "matching pattern (an unknown name is listed separately) - not evidence the "
                "strategy was tried")} if empty_strategies else {}),
            "ranked_by": "seq_exact when present (positional pct only breaks ties)",
            "budget": budget, "budget_met": not exhausted,
            "budget_note": (f"strategies were EXHAUSTED after {len(rows)} variant(s); the "
                            f"requested budget of {budget} cannot be filled by the seeded "
                            f"strategies for this body" if exhausted else
                            "the requested budget of trials was run"),
            "base_pct": base_res["pct"], "priors": priors,
            "published": _publish_pass(unit, rows, base_res, "mcp:permute_run",
                                       "permute_run"),
            "results": rows[:40], "passed": any(r.get("ok") for r in rows)}


def permute_spell(unit: str, src: str, only: list[str] | None = None,
                  compilers: list[str] | None = None,
                  flags_sets: list[list[str]] | None = None, jobs: int = 8,
                  budget: int = 64) -> dict:
    """Try spelling rewrites of the function body (single sites and pairs)."""
    flags_sets = _normalise_flags_sets(flags_sets)
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    text, base_res = _base(unit, src, (compilers or [None])[0], (flags_sets or [None])[0])
    con = _connect()
    try:
        _seed(con)
        variants = _gen_spellings(text, budget, {"only": only} if only else None,
                                  con=con, module=module)
        if not variants:
            return {"unit": unit, "trials": 0, "results": [],
                    "error": "no spelling site matched this body"}
        rows = _trial_grid(unit, module, text, _hash(unit, text), base_res["words"],
                           variants, compilers, flags_sets, jobs, con,
                           "mcp:permute_spell", paths.input_path(src).suffix.lstrip(".") or "c",
                           budget, default_strategy="spellings")
    finally:
        con.close()
    return {"unit": unit, "trials": len(rows), "base_pct": base_res["pct"],
            "published": _publish_pass(unit, rows, base_res, "mcp:permute", "permute"),
            "results": rows[:40], "passed": any(r.get("ok") for r in rows)}


def permute_plan(unit: str, src: str, strategies: list[str] | None = None,
                 edits: list | None = None, budget: int = 64) -> dict:
    """Dry run: variant count, cache hits, and the ledger-derived order to try things in."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    text = paths.input_path(src).read_text(errors="replace")
    fn_name = _source_fn_name(text, name)
    con = _connect()
    try:
        _seed(con)
        names = strategies or [r["name"] for r in
                               con.execute("SELECT name FROM permute_strategy "
                                           "WHERE COALESCE(scope,'') <> '__retired__' "
                                           "ORDER BY name")]
        variants = []
        # ONE unsupported strategy row used to abort the whole plan:
        # "strategy 'allocator_ctor_inline_base' has unsupported kind 'source'" for EVERY unit
        # while any pool row carried kind='source' (lane100 #188). permute_run already skips a
        # per-strategy error; the plan must agree, or the dry run is unusable exactly when the
        # library holds an extra kind.
        skipped: dict[str, str] = {}
        for s in names:
            try:
                variants += [(s, lab) for lab, _t in _gen_strategy(con, text, s, budget, fn_name)]
            except Exception as exc:  # noqa: BLE001 - one bad strategy must not lose the plan
                skipped[s] = f"{type(exc).__name__}: {exc}"[:200]
        if edits:
            variants += [("edit", lab) for lab, _t in _gen_edit(text, edits, budget)]
        base_words = _measure(unit, src, None, None).get("words", {})
        priors = _priors(con, unit, sorted(base_words))
        cached = con.execute("SELECT COUNT(*) FROM permute_try WHERE unit=?",
                             (unit,)).fetchone()[0]
        best = con.execute("SELECT MAX(pct) FROM permute_try WHERE unit=? AND ok=1",
                           (unit,)).fetchone()[0]
        # transfer policy: strategies that paid off elsewhere in this module (or globally)
        # and have never been applied to THIS unit are the first things to try.
        tried = {r[0] for r in con.execute(
            "SELECT DISTINCT strategy FROM permute_try WHERE unit=? AND strategy!=''",
            (unit,))}
        must = [dict(r) for r in con.execute(
            "SELECT strategy, scope, tries, fixed, broke, best_pass FROM permute_effect "
            "WHERE strategy!='' ORDER BY (scope=?) DESC, fixed DESC, best_pass DESC LIMIT 20",
            (module,))]
        must_try = [m for m in must if m["strategy"] not in tried][:6]
        shape_h = _shape_hash(_shape_of(text))
        mts = [dict(r) for r in con.execute(
            "SELECT transform, evidence_unit, confidence FROM shape_fix "
            "WHERE shape_hash=? ORDER BY confidence DESC LIMIT 6", (shape_h,))]
        must_try_shapes = [{"transform": m["transform"], "evidence": m["evidence_unit"],
                            "confidence": m["confidence"]} for m in mts]
        _runnable = sorted({s for s, _l in variants})
        _recall = [n for n in names if n not in _runnable and n not in skipped]
        return {"unit": unit, "variants": len(variants), "budget": budget,
                "strategies": names, "runnable": _runnable,
                "recall_only": _recall,
                "recall_means": ("registered rows that name no generator (prose/recall or a "
                                 "recipe): permute_run will skip them - read them as levers, "
                                 "not as runs"),
                "scored_with_post": "raw body unless permute_run(post=...) names a chain",
                "prior_order": priors,
                "shape_hash": shape_h, "must_try_shapes": must_try_shapes,
                "must_try": [{"strategy": m["strategy"], "scope": m["scope"],
                              "fixed_elsewhere": m["fixed"], "broke_elsewhere": m["broke"],
                              "best_pass": m["best_pass"]} for m in must_try],
                "cached_tries": cached, "best_pass_pct": best,
                "still_bad": [f"{o:#x}" for o in sorted(base_words)],
                **({"skipped_strategies": skipped} if skipped else {})}
    finally:
        con.close()


def permute_status(unit: str | None = None) -> dict:
    """What the ledger learned: per-axis fixes, word coupling, cached tries, passes."""
    con = _connect()
    try:
        _seed(con)
        where, args = "", ()
        if unit:
            r = paths.resolve_unit(unit)
            unit = f"{r['module']}:{r['unit']}"
            where, args = "WHERE p.unit=?", (unit,)
        axes = [dict(r) for r in con.execute(
            f"SELECT p.axes AS axes, COUNT(*) AS rows_n, "
            f"SUM(CASE WHEN p.state='fixed' THEN 1 ELSE 0 END) AS fixed, "
            f"SUM(CASE WHEN p.state='broke' THEN 1 ELSE 0 END) AS broke "
            f"FROM permute_word p {where} GROUP BY p.axes ORDER BY fixed DESC LIMIT 12", args)]
        pairs = [dict(r) for r in con.execute(
            f"SELECT unit, off_a, off_b, kind, n FROM permute_pair {where.replace('p.','')} "
            f"ORDER BY n DESC LIMIT 12", args)]
        tries = [dict(r) for r in con.execute(
            f"SELECT unit, kind, payload, pct, ok, verdict FROM permute_try {where.replace('p.','')} "
            f"ORDER BY ok DESC, pct DESC LIMIT 15", args)]
        strategies = [dict(r) for r in con.execute(
            "SELECT name, kind, params, notes, scope, evidence, author FROM permute_strategy "
            "ORDER BY name")]
        effect = [dict(r) for r in con.execute(
            "SELECT strategy, scope, tries, fixed, broke, best_pass FROM permute_effect "
            "ORDER BY fixed DESC, best_pass DESC LIMIT 20")]
        return {"unit": unit, "strategies": strategies, "axes": axes,
                "top_pairs": pairs, "recent_best": tries, "effect": effect}
    finally:
        con.close()


def permute_add_strategy(name: str, kind: str, params: dict | None = None,
                         notes: str = "", scope: str = "", evidence: str = "") -> dict:
    """Contribute a search strategy as a ROW (no code edit, no restart).

    `scope` ties it to where it was learned (module like 'm4', or '' for global) so
    permute_plan can prefer strategies that paid off in the same module; `evidence` names
    the unit/word that produced it.

    A `flags`/`flag`/`recipe` row is a RECIPE contribution, not a source generator:
    `cand_search.flag_ladder` merges its params (`flags`/`flag`/`ladder`/`example_flags`)
    into every unit's flag ladder.  A fragment without an optimisation level, such as
    `-opt nocommonsubs`, is appended to the unit's default flags; up to two unmeasured
    contributions are given an exploratory first look, then they rank by measured yield.
    """
    params = dict(params or {})
    if kind == "edit":
        # `edit` is a LITERAL find/replace, not a regex: it must not be routed through the
        # spelling compiler (lane51 was told "a spelling needs 'pattern' and 'replacement'"
        # for kind=edit).
        if not params.get("find") or "replace" not in params:
            raise ValueError("kind 'edit' needs params {find, replace[, label]}: a literal "
                             "substring and its replacement")
    elif kind == "spelling":
        # A registered spelling is compiled and shape-checked here, not at generation time:
        # a bad row would otherwise silently cost every later sweep part of its budget.
        if not params.get("pattern") and (params.get("find") or params.get("replace")):
            # accept the edit spelling as a LITERAL pattern
            import re as _re  # noqa: PLC0415
            params = {"pattern": _re.escape(str(params.get("find") or "")),
                      "replacement": str(params.get("replace") or ""),
                      "flags": params.get("flags") or ""}
        rx, _rep = _spelling_compile(params)
        if not rx.groupindex:
            raise ValueError("kind 'spelling' needs a REGEX in params.pattern with at least one "
                             "NAMED group, e.g. (?P<v>\\w+) \\* 0\\.5f (also accepted: "
                             "(?<v>...)); use kind 'edit' for a literal find/replace")
    con = _connect()
    try:
        _seed(con)
        con.execute("INSERT OR REPLACE INTO permute_strategy VALUES (?,?,?,?,?,?,?,?)",
                    (name, kind, json.dumps(params or {}), notes, "mcp:agent",
                     time.time(), scope or "", evidence or ""))
        con.commit()
        return {"recorded": True, "name": name, "kind": kind, "scope": scope,
                "total_strategies": con.execute(
                    "SELECT COUNT(*) FROM permute_strategy").fetchone()[0]}
    finally:
        con.close()


def permute_promote(unit: str, base_src: str, winning_src: str,
                    register: bool = False) -> dict:
    """Distil a passing experiment into reusable strategies: diff base vs winning source and
    emit the minimal edits as strategy proposals (optionally register them immediately).

    The compounding step: the spelling that closed a unit becomes a row the next unit tries
    first, instead of a fact stranded in one lane's notes.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    base = paths.input_path(base_src).read_text(errors="replace")
    win = paths.input_path(winning_src).read_text(errors="replace")
    proposals = []
    skipped_moves = []
    for h in _line_hunks(base, win):
        find, rep = h["find"], h["replace"]
        if not find or base.count(find) != 1:
            continue
        # A pure delete is never a transferable strategy.  Two different poison rows were
        # registered before this guard:
        #   * lane85: a declaration MOVE diffed into `edit:bba3b24db4 = {find:"    s32 i;\n",
        #     replace:""}` - the text survives elsewhere in the winner (a move, not a delete).
        #   * lane60: `edit:ed6682dea7` = DELETE two local declarations whose usages were
        #     removed elsewhere in the winner, so applying the delete alone leaves the base
        #     with dangling references and a non-compiling body.
        # A find/replace pair with an empty replacement cannot carry its context, so it can
        # only ever break the next unit it is applied to.  Skip every pure delete: report a
        # move as a decl_order hint and a genuine delete as not transferable.
        if not rep.strip() and find.strip():
            why = ("text survives elsewhere in the winner: a move, not a delete "
                   "(use decl_order)" if find.strip() in win
                   else "pure delete: not a transferable strategy (its context cannot be "
                        "carried in one find/replace pair)")
            skipped_moves.append({"find": find.strip()[:60], "why": why})
            continue
        proposals.append({"name": "edit:" + _hash(find, rep)[:10], "kind": "edit",
                          "params": {"find": find, "replace": rep},
                          "notes": f"promoted from {unit} ({h['tag']})",
                          "scope": module, "evidence": f"{unit}: {find[:40]!r}"})
    if register and proposals:
        con = _connect()
        try:
            _seed(con)

            def ins(c):
                for pr in proposals:
                    c.execute(
                        "INSERT OR IGNORE INTO permute_strategy VALUES (?,?,?,?,?,?,?,?)",
                        (pr["name"], pr["kind"], json.dumps(pr["params"]), pr["notes"],
                         "mcp:promote", time.time(), pr["scope"], pr["evidence"]))

            _run_tx(con, ins)
        finally:
            con.close()
    # Shape learning runs on EVERY promote call, not only register=true: the base/winner pair
    # is evidence about the shape regardless of whether the textual edit is stored.
    try:
        con = _connect()
        try:
            _seed(con)
            h, _shape = _register_shape(con, f"{module}:{name}", module, base, 0.0,
                                        "", _hash(base))
            tr = _classify_transform(base, win)
            if tr:
                _record_fix(con, h, tr, f"{module}:{name}", {}, {}, "", "high")
                def ins_t(c):
                    c.execute(
                        "INSERT OR IGNORE INTO permute_strategy"
                        "(name, kind, params, notes, author, ts, scope, evidence) "
                        "VALUES (?,?,?,?,?,?,?,?)",
                        (f"transform:{tr}", "transform", json.dumps({"name": tr}),
                         "classified from a promoted winning body", "mcp:promote",
                         time.time(), module, f"{module}:{name}"))
                _run_tx(con, ins_t)
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - shape learning must not fail a promotion
        pass
    return {"unit": f"{module}:{name}", "proposals": proposals,
            **({"skipped_moves": skipped_moves} if skipped_moves else {}),
            "registered": bool(register) and len(proposals),
            "note": ("single-site edits promote cleanly; multi-hunk diffs are skipped because "
                     "an edit strategy is one find/replace pair")}


def permute_list_strategies() -> dict:
    con = _connect()
    try:
        _seed(con)
        return {"strategies": [dict(r) for r in con.execute(
            "SELECT name, kind, params, notes, author FROM permute_strategy ORDER BY name")]}
    finally:
        con.close()
