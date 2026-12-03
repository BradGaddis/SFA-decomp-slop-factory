#!/usr/bin/env python3
"""body_try_piece.py -- replace the SOURCE LINE that owns a wrong word, for every word.

THE IDEA
--------
A residual is a handful of instructions. `body_piece_map` already answers "which source
line owns this word" for one body; `piece_edit` already answers "what happens if I replace
that line". What was missing is the middle: WHERE DOES A BETTER LINE COME FROM?

The project has measured ~266,000 bodies for the 1,206 open units, and for most units
several of them are close. Two near bodies of one unit frequently differ from retail in
DIFFERENT words: body A gets the addressing right and the register wrong, body B the
opposite. So the line that produces retail's word is often sitting in another measured
body of the same unit.

This tool globs out exactly that:

  1. compile the BASE body with -g and map every source line to the word range it owns;
  2. align the base's words to retail's and keep only the retail words no base word covers -
     a positional compare calls every word after an inserted instruction wrong, which is
     how a 99 %-sequence body was reported as 167 residual words;
  3. for each of those words look at each DONOR body (an already-measured body of the same
     unit, nearest first), aligned to retail, so a donor that is right at a different offset
     still counts;
  4. a donor word that equals retail's word names a donor LINE that reproduces it;
  5. offer those lines as replacements for the base line that owns the word, and let
     `piece_edit`'s variant mode compile and rank them.

`-g` is measurement-neutral (CodeWarrior emits the same .text with and without it), and the
ranking is done on the normal measurement, not on the -g object, so an "improvement" here
is the same improvement the factory's tuple reports.

    python3 tools/body_try_piece.py main:fn_8015D660 --dry-run     # what it would try
    python3 tools/body_try_piece.py main:fn_8015D660 --try 8       # compile the variants
    python3 tools/body_try_piece.py main:fn_8015D660 --index       # add to the word corpus

`--index` writes (word, line text, source) rows into `body_piece`, the project's word ->
source-line corpus, so later units can glob a word they have never seen in their own
history.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(TOOLS / "mcp"))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))
ROOT = paths.ROOT

SCHEMA = """
CREATE TABLE IF NOT EXISTS body_piece (
    word    TEXT NOT NULL,          -- the 8-hex-digit instruction word this line produces
    unit    TEXT NOT NULL,
    line_no INTEGER NOT NULL,
    text    TEXT NOT NULL,          -- the source line, stripped
    kind    TEXT NOT NULL DEFAULT '',   -- prologue / body / epilogue
    class   TEXT NOT NULL DEFAULT '',
    ts      REAL NOT NULL,
    PRIMARY KEY (word, unit, line_no)
);
CREATE INDEX IF NOT EXISTS body_piece_word ON body_piece(word);
CREATE TABLE IF NOT EXISTS piece_plan_memo (
    key       TEXT PRIMARY KEY,
    unit      TEXT NOT NULL,
    ts        REAL NOT NULL,
    base_sha  TEXT NOT NULL DEFAULT '',
    donors    TEXT NOT NULL DEFAULT '',
    plan_json TEXT NOT NULL
);
CREATE INDEX IF NOT EXISTS piece_plan_memo_unit_ts ON piece_plan_memo(unit, ts DESC);
"""


def _db():
    """A plain connection: no DDL, no schema script.

    `_connect()` runs the schema script, which takes a write lock.  `analyse()` is called
    once per seeded unit inside a live pass, so it must not take that lock just to read the
    incumbent row and its plan memo.
    """
    con = sqlite3.connect(str(ROOT / "scratch" / "data" / "project.db"), timeout=120)
    con.row_factory = sqlite3.Row
    return con


def _connect():
    con = _db()
    con.executescript(SCHEMA)
    return con


def _pmap(text: str, unit: str, compiler: str | None, flags: list[str] | None,
          suffix: str, tag: str, post: str = ""):
    """Compile with -g and return (line -> (start, end), words, retail words, pieces).

    `post` is not optional decoration: a gated wall's stored tuple belongs to the
    POST-CHAINED object.  Mapping the raw compile asks "which line owns this wrong word"
    about a word the post chain already fixed, so the plan spends the seed budget on lines
    that are not the defect (`main:auto_fn_8003F224_text`: raw 77.34 %, stored 99.15 %).
    """
    from handlers import piece as P  # noqa: PLC0415
    import match as M  # noqa: PLC0415

    module, name = unit.split(":", 1)
    out, _stage = P._build(unit, module, name, text, compiler, flags, post or "", tag, suffix)
    if not out.get("built"):
        return None, (out.get("error") or "compile failed")[:300]
    obj = Path(out["obj"])
    retail = M.retail_obj(name, module)
    records, _diag = P.line_table(obj)
    pieces, _pdiag = P._pieces(obj, retail, records, text.splitlines(), 400)
    spans: dict[int, tuple[int, int]] = {}
    for p in pieces:
        if p.get("line"):
            spans[int(p["line"])] = (p["start"], p["end"])
    return {"spans": spans, "words": P._words(obj), "retail": P._words(retail),
            "pieces": pieces, "obj": obj}, ""


def _donors(unit: str, base_sha: str, limit: int) -> list[dict]:
    """Nearest already-measured bodies of this unit, from the DB's own source store."""
    con = _connect()
    try:
        return _donors_on(con, unit, base_sha, limit)
    finally:
        con.close()


def _donors_on(con: sqlite3.Connection, unit: str, base_sha: str, limit: int) -> list[dict]:
    rows = con.execute(
        """SELECT w.sha1, w.src, MAX(m.seq_exact) seq, MAX(m.compiler) compiler,
                  MAX(m.flags) flags, MAX(m.post) post
             FROM w_cand_src w
             JOIN body_measure m ON m.unit=w.unit AND m.sha1=w.sha1
            WHERE w.unit=? AND w.sha1<>?
              AND COALESCE(m.seq_exact,0)>=60
            GROUP BY w.sha1
            ORDER BY seq DESC LIMIT ?""", (unit, base_sha, limit)).fetchall()
    return [dict(r) for r in rows]


# DEFECT #2262 (auto249_161932): the selection phase cost 15,330 CPU-s that no stage row
# recorded - 31 piece-seeded units x (base + 4 donors) builds, each through the full post
# chain - and the plan it rebuilt was byte-identical to the previous pass's (the same body was
# re-published five times).  The plan is a pure function of the base text, the donor set, the
# recipe/post chain and retail: compile the base once with -g per unit, map each donor once,
# and remember the answer.  A new body, a new donor, a recipe or retail change changes the
# key; nothing else does.  Without this every pass re-derives the same plan forever.
PLAN_MEMO_MAX_UNITS = 4000
_RETAIL_DIGEST: dict[str, str] = {}


def _retail_digest(unit: str) -> str:
    """A stable digest of this unit's retail object, so a retail change reopens the plan."""
    if unit in _RETAIL_DIGEST:
        return _RETAIL_DIGEST[unit]
    digest = ""
    try:
        import hashlib  # noqa: PLC0415
        import match as M  # noqa: PLC0415
        module, name = unit.split(":", 1)
        digest = hashlib.sha1(Path(M.retail_obj(name, module)).read_bytes()).hexdigest()
    except Exception:  # noqa: BLE001 - a missing digest only disables the memo
        digest = ""
    if digest:
        _RETAIL_DIGEST[unit] = digest
    return digest


def _plan_key(unit: str, base_text_digest: str, compiler, flags, post: str,
              donor_shas: list[str], retail_digest: str) -> str:
    import hashlib  # noqa: PLC0415
    payload = json.dumps([unit, base_text_digest, compiler or "", list(flags or []),
                          post or "", list(donor_shas), retail_digest], sort_keys=True)
    return hashlib.sha1(payload.encode()).hexdigest()


_PLAN_MEMO_READY: set[str] = set()


def _ensure_plan_memo(con: sqlite3.Connection) -> None:
    """Create the memo table once per process, without taking a lock on the hot path.

    `analyse()` uses the lean `_db()` connection, so nothing else guarantees this table
    exists.  A DB that refuses the DDL (read-only, locked) simply disables the memo; the
    plan is still correct, it is just re-derived.
    """
    path = str(con.execute("PRAGMA database_list").fetchone()[2] or "")
    if path in _PLAN_MEMO_READY:
        return
    try:
        con.executescript(SCHEMA)
    except sqlite3.Error:
        return
    _PLAN_MEMO_READY.add(path)


def _plan_memo_get(con: sqlite3.Connection, key: str) -> dict | None:
    try:
        row = con.execute("SELECT plan_json FROM piece_plan_memo WHERE key=?",
                          (key,)).fetchone()
    except sqlite3.Error:
        return None
    if row is None:
        return None
    try:
        plan = json.loads(str(row[0]))
    except (TypeError, ValueError):
        return None
    return plan if isinstance(plan, dict) else None


def _plan_memo_put(con: sqlite3.Connection, key: str, unit: str, base_sha: str,
                   donor_shas: list[str], plan: dict) -> None:
    try:
        con.execute(
            "INSERT OR REPLACE INTO piece_plan_memo(key, unit, ts, base_sha, donors, "
            "plan_json) VALUES (?,?,?,?,?,?)",
            (key, unit, time.time(), base_sha, ",".join(donor_shas), json.dumps(plan)))
        # A memo table with no lid is the next 60 GB surprise.  One plan per unit is enough:
        # a unit whose body changed re-derives one, and the oldest rows are re-creatable.
        con.execute(
            "DELETE FROM piece_plan_memo WHERE unit=? AND key<>? AND ts < ("
            "  SELECT ts FROM piece_plan_memo WHERE key=?)", (unit, key, key))
        con.execute(
            "DELETE FROM piece_plan_memo WHERE key IN ("
            "  SELECT key FROM piece_plan_memo ORDER BY ts DESC LIMIT -1 OFFSET ?)",
            (PLAN_MEMO_MAX_UNITS,))
        con.commit()
    except sqlite3.Error:
        try:
            con.rollback()
        except sqlite3.Error:
            pass



def _suffix(text: str) -> str:
    return ".cp" if ('extern "C"' in text or "\nclass " in text) else ".c"


def _line_at(spans: dict[int, tuple[int, int]], offset: int) -> int | None:
    """The source line that owns `offset`, tolerating a gap before the first record."""
    best = None
    for line, (start, end) in spans.items():
        if start <= offset < end:
            return line
        if start <= offset and (best is None or start > spans[best][0]):
            best = line
    return best


def _alignment_gaps(bw: bytes, rw: bytes, spans: dict[int, tuple[int, int]]
                    ) -> list[tuple[int, int | None]]:
    """[(retail index, base line)] for every retail word the base body does not match.

    The old plan walked offsets in lockstep (`bw[off:off+4] != rw[off:off+4]`) and so, on a
    body that is 99 % sequence-exact but has one word inserted, named 167 wrong words where
    retail is missing 8: every later word is compared against the wrong neighbour.  The plan
    then spent its donor budget replacing lines that already matched retail.  Align first,
    and ask only about retail words no candidate word covers -- the words the tuple itself
    still counts as wrong.
    """
    from handlers import piece as P  # noqa: PLC0415

    ca, cb, blocks, _ma, mb = P._aligned_words(bw, rw)
    if not cb:
        return []
    same_size = len(ca) == len(cb)
    gaps: list[tuple[int, int | None]] = []
    for j in range(len(cb)):
        if j in mb:
            continue
        if j < len(ca) and ca[j] == cb[j]:
            continue  # the body already emits retail's word here; the LCS matched it elsewhere
        if same_size:
            index = min(j, len(ca) - 1)
        else:
            # Where retail's word belongs in the body: the next matching block's candidate
            # start is the first instruction AFTER the hole, so its line has to emit it.
            index = len(ca) - 1
            for i2, j2, _n in blocks:
                if j2 > j:
                    index = i2 if i2 < len(ca) else len(ca) - 1
                    break
        gaps.append((j, _line_at(spans, max(0, index) * 4)))
    return gaps


def _retail_to_donor(dw: bytes, rw: bytes) -> dict[int, int]:
    """retail word index -> donor word index, from the donor's own alignment to retail.

    A donor that is right at a different offset is still a donor.  The old code required the
    donor word at the SAME offset, which is why a near body that merely shifted by one
    instruction contributed nothing.
    """
    from handlers import piece as P  # noqa: PLC0415

    _dca, _dcb, blocks, _dma, _dmb = P._aligned_words(dw, rw)
    r2d: dict[int, int] = {}
    for i2, j2, n2 in blocks:
        for k in range(n2):
            r2d[j2 + k] = i2 + k
    return r2d


def analyse(unit: str, best_path: str | None = None, donors: int = 4) -> dict:
    """The piece plan: per base line, the donor lines that would fix a differing word."""
    con = _db()
    try:
        _ensure_plan_memo(con)
        row = con.execute("SELECT * FROM best_candidate WHERE unit=?", (unit,)).fetchone()
        if not row and not best_path:
            return {"unit": unit, "error": "no best candidate and no --source"}
        base = dict(row) if row else {}
        src = best_path or base.get("path")
        if not src or not Path(ROOT / src).is_file():
            return {"unit": unit, "error": f"base body missing: {src}"}
        text = (ROOT / src).read_text(errors="replace")
        compiler, flags = base.get("compiler"), base.get("flags")
        try:
            flags = (json.loads(flags) if isinstance(flags, str) and flags.startswith("[")
                     else flags)
        except Exception:  # noqa: BLE001
            flags = None
        post = str(base.get("post") or "")
        # The donor set is a DB query, not a compile: read it BEFORE any build so the memo
        # key can be computed for the whole plan (see #2262 below).
        donor_rows = _donors_on(con, unit, base.get("sha1") or "", donors)
        text_sha = hashlib.sha1(text.encode()).hexdigest()
        key = _plan_key(unit, text_sha, compiler, flags, post,
                        [str(d.get("sha1") or "") for d in donor_rows],
                        _retail_digest(unit))
        cached = _plan_memo_get(con, key)
        if cached and cached.get("base") and Path(ROOT / cached["base"]).is_file():
            cached["memo"] = True
            return cached
        bmap, err = _pmap(text, unit, compiler, flags, _suffix(text), "basetry", post)
        if bmap is None:
            return {"unit": unit, "error": f"base does not compile: {err}"}
        bw, rw = bmap["words"], bmap["retail"]
        lines = text.splitlines()
        base_sha = base.get("sha1") or ""
        gaps = _alignment_gaps(bw, rw, bmap["spans"])
        plan: dict[int, dict] = {}
        used: list[str] = []
        for d in donor_rows:
            if not (d.get("src") or "").strip():
                continue
            dmap, _e = _pmap(d["src"], unit, d.get("compiler"), None,
                             _suffix(d["src"]), "donortry", str(d.get("post") or ""))
            if dmap is None:
                continue
            used.append(str(d.get("sha1") or ""))
            dtext = d["src"].splitlines()
            dw = dmap["words"]
            r2d = _retail_to_donor(dw, rw)
            for j, bln in gaps:
                di = r2d.get(j)
                if di is None or di * 4 + 4 > len(dw):
                    continue        # this donor does not have retail's word at all
                owner = _line_at(dmap["spans"], di * 4)
                if not owner or not (0 < owner <= len(dtext)):
                    continue
                dline = dtext[owner - 1].strip()
                if not dline:
                    continue
                if not bln or not (0 < bln <= len(lines)):
                    continue
                if lines[bln - 1].strip() == dline:
                    continue
                slot = plan.setdefault(bln, {"line": bln,
                                             "text": lines[bln - 1].strip(),
                                             "variants": [],
                                             "words": []})
                if dline not in slot["variants"]:
                    slot["variants"].append(dline)
                    slot["words"].append(f"{j * 4:#x}")
        result = {"unit": unit, "base": src, "words": len(rw) // 4,
                  "compiler": compiler, "flags": flags, "post": post,
                  "residual_words": len(gaps),
                  "plan": sorted(plan.values(), key=lambda p: -len(p["variants"]))}
        # Memoise ONLY the donors that actually mapped: a donor that failed to compile is not
        # part of this plan's provenance, so a transient build failure cannot pin a plan that
        # silently ignores it.  The key is the same one that was probed above, minus any
        # donor that dropped out; that keeps a hit honest.
        key = _plan_key(unit, text_sha, compiler, flags, post, used, _retail_digest(unit))
        _plan_memo_put(con, key, unit, base_sha, used, result)
        return result
    finally:
        con.close()


def index(unit: str, best_path: str | None = None) -> dict:
    """Add this body's (word -> source line) rows to the corpus."""
    con = _connect()
    try:
        row = con.execute("SELECT * FROM best_candidate WHERE unit=?", (unit,)).fetchone()
    finally:
        con.close()
    src = best_path or (row["path"] if row else None)
    if not src or not Path(ROOT / src).is_file():
        return {"unit": unit, "error": f"body missing: {src}"}
    text = (ROOT / src).read_text(errors="replace")
    m, err = _pmap(text, unit, (row["compiler"] if row else None),
                   None, _suffix(text), "indextry",
                   str((row["post"] if row else "") or ""))
    if m is None:
        return {"unit": unit, "error": err}
    lines = text.splitlines()
    rows = []
    now = time.time()
    for p in m["pieces"]:
        ln = p.get("line")
        if not ln or not (0 < ln <= len(lines)):
            continue
        words = [m["words"][o:o + 4].hex() for o in range(p["start"], p["end"], 4)]
        body = " ".join(p.get("instructions") or []).lower()
        kind = ("prologue" if p["start"] == 0 and "stwu" in body else
                "epilogue" if "blr" in body else "body")
        for w in words:
            rows.append((w, unit, int(ln), lines[ln - 1].strip(), kind,
                         ",".join(sorted(p.get("classes") or {})), now))
    _ensure_lang()
    con = _connect()
    try:
        con.executemany(
            "INSERT OR REPLACE INTO body_piece (word, unit, line_no, text, kind, class, ts, "
            "lang) VALUES (?,?,?,?,?,?,?,?)",
            [r + (_suffix(text),) for r in rows])
        con.commit()
    finally:
        con.close()
    return {"unit": unit, "indexed": len(rows)}


def _ensure_lang() -> None:
    """`body_piece` gets a LANGUAGE column; this project is a mix of C and C++.

    Measured 2026-11-17: of the 6,234 matched units, 5,616 are C and 607 (9.8 %) are C++.
    A donor line is spliced into the TARGET's body, so a `class` member access or an
    `extern "C"`-style line lifted from a C++ unit does not compile in a C unit, and a C
    donor can be a poor fit in a C++ unit whose members are typed. Without the tag the
    repair proposes dialect-mismatched lines and spends compiles finding out, which is the
    most expensive way to learn something the index already knew at build time.
    """
    con = _connect()
    try:
        cols = {r[1] for r in con.execute("PRAGMA table_info(body_piece)")}
        if "lang" not in cols:
            con.execute("ALTER TABLE body_piece ADD COLUMN lang TEXT NOT NULL DEFAULT ''")
            con.commit()
    except Exception:  # noqa: BLE001 - a read-only corpus must not break the caller
        pass
    finally:
        con.close()


def glob_word(word: str, limit: int = 8, lang: str = "") -> list[dict]:
    """Every source line the corpus knows that produces this exact instruction word.

    `lang` ('.c' / '.cp' / '') prefers donors in the target's own dialect. Rows indexed
    before the language column existed carry '' and are still eligible as a fallback, so an
    un-refreshed corpus degrades to the old behaviour instead of returning nothing.
    """
    _ensure_lang()
    con = _connect()
    try:
        if lang:
            rows = con.execute(
                "SELECT word, unit, line_no, text, kind, lang FROM body_piece "
                "WHERE word=? AND kind='body' AND (lang=? OR lang='') "
                "ORDER BY (lang=?) DESC, ts DESC LIMIT ?",
                (word, lang, lang, limit)).fetchall()
        else:
            rows = con.execute(
                "SELECT word, unit, line_no, text, kind, lang FROM body_piece "
                "WHERE word=? AND kind='body' ORDER BY ts DESC LIMIT ?",
                (word, limit)).fetchall()
    finally:
        con.close()
    return [dict(r) for r in rows]


def glob_plan(unit: str, base: dict, limit: int = 6) -> list[dict]:
    """For every differing word, glob the CORPUS for a source line that produces retail's.

    The donor scan can only reuse a line that already sits at the same offset in another
    body of this unit.  The corpus does not care about offsets: it maps an instruction
    word to every source line the project has ever produced it from, so a word retail
    keeps - `rlwinm` where the candidate emits `andi.`, `lwz` where it emits `addi` - can
    be answered by a line from a completely different function.
    """
    text = (ROOT / base["base"]).read_text(errors="replace")
    lines = text.splitlines()
    m, err = _pmap(text, unit, base.get("compiler"), base.get("flags"),
                   _suffix(text), "globtry", str(base.get("post") or ""))
    if m is None:
        return []
    bw, rw = m["words"], m["retail"]
    plan: dict[int, dict] = {}
    for j, bln in _alignment_gaps(bw, rw, m["spans"]):
        if j * 4 + 4 > len(rw):
            continue
        word = rw[j * 4:j * 4 + 4].hex()
        hits = glob_word(word, limit, _suffix(text))
        if not hits or not bln or not (0 < bln <= len(lines)):
            continue
        slot = plan.setdefault(bln, {"line": bln, "text": lines[bln - 1].strip(),
                                     "variants": [], "words": []})
        for h in hits:
            t = (h.get("text") or "").strip()
            if not t or t == lines[bln - 1].strip() or t in slot["variants"]:
                continue
            # Only a STATEMENT can replace a statement: a declaration or control
            # keyword borrowed from another unit would not compile here.
            if t.endswith((";", "}", "{")) or "(" in t:
                slot["variants"].append(t)
                slot["words"].append(f"{j * 4:#x}")
    return sorted(plan.values(), key=lambda p: -len(p["variants"]))


def try_plan(unit: str, plan: list[dict], limit: int = 8,
             compiler: str | None = None, flags: list[str] | None = None,
             post: str = "") -> dict:
    """Compile the planned replacements with piece_edit and keep what improves.

    The recipe is the INCUMBENT's, not the unit default: a wall's tuple belongs to its
    compiler/flags/post chain, so measuring a donor edit raw answers a question nobody
    asked (DEFECT #1944, measured again here: a post-chained 99.15 % body re-measures at
    77 % raw, which makes every donor look like a regression).
    """
    from handlers import piece as P  # noqa: PLC0415
    out = []
    for slot in plan[:limit]:
        variants = slot["variants"][:4]
        if not variants:
            continue
        try:
            res = P.piece_edit(unit, line=slot["line"], variants=variants,
                               compiler=compiler, flags=flags, post=post,
                               limit=len(variants))
        except Exception as exc:  # noqa: BLE001
            out.append({"line": slot["line"], "error": f"{type(exc).__name__}: {exc}"})
            continue
        summary = res.get("summary") or {}
        # The factory needs a FILE and a tuple, not a verdict: hand back the best variant's
        # source path so the caller can re-measure it without -g (which is what installs).
        best_src = None
        for v in ((res.get("diff") or {}).get("results") or []):
            if v.get("built") and v.get("improved"):
                best_src = v.get("source")
                break
        out.append({"line": slot["line"], "tried": len(variants),
                    "base_tuple": summary.get("base_tuple"),
                    "source": best_src, "best": summary.get("best")})
    return {"unit": unit, "results": out}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--source", default=None, help="base body (default: best candidate)")
    ap.add_argument("--donors", type=int, default=4)
    ap.add_argument("--try", dest="tries", type=int, default=0, metavar="N",
                    help="compile up to N planned line replacements")
    ap.add_argument("--index", action="store_true", help="add this body to the word corpus")
    ap.add_argument("--glob", default=None, metavar="WORD",
                    help="look a word up in the corpus and exit")
    ap.add_argument("--glob-plan", action="store_true",
                    help="for each differing word, glob the corpus for a line that produces "
                         "retail's word (see --index)")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    if a.glob:
        print(json.dumps(glob_word(a.glob), indent=1))
        return 0
    if a.index:
        print(json.dumps(index(a.unit, a.source), indent=1))
        return 0
    plan = analyse(a.unit, a.source, a.donors)
    if plan.get("error"):
        print(json.dumps(plan, indent=1))
        return 1
    if a.glob_plan:
        plan["glob"] = glob_plan(a.unit, plan)
        if a.tries and not a.dry_run:
            plan["attempt"] = try_plan(a.unit, plan["glob"], a.tries,
                                       plan.get("compiler"), plan.get("flags"),
                                       str(plan.get("post") or ""))
    elif a.tries and not a.dry_run:
        plan["attempt"] = try_plan(a.unit, plan["plan"], a.tries,
                                   plan.get("compiler"), plan.get("flags"),
                                   str(plan.get("post") or ""))
    print(json.dumps(plan, indent=1)[:20000])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
