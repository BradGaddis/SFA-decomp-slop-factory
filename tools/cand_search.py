#!/usr/bin/env python3
"""Automatic per-unit candidate search for the candidate factory.

WHY THIS EXISTS
---------------
The project already knows how to lift, repair, permute, package and score a body,
but every one of those steps lived behind a separate tool.  A lane therefore
started each unit by hand: find a body, pick a recipe, try a shape, run the
fixers, read the residual.  This module runs that ladder automatically and
returns the best body it reached, ranked by the progress tuple -- not by the
positional pct (which FALLS when a correct fix relocates a block).

The ladder, in cost order:
    acquire   stored bodies, lift-best, the installed source, a lift file;
    repair    lift_scaffold's rule engine on a body that does not compile;
    lift      m2c reconstruction matrix (switch detection, frame, mode matrix);
    cpp       C++ generation for units that dispatch through a real vtable;
    recipe    the module's compiler grid;
    shape     registered permute strategies, repeated on their own winner;
    post      the gated fixer chain (it refuses unless it reproduces retail);
    classify  residual classes and the next lever for the hand-off.

It is deliberately non-destructive: the search writes only under
`scratch/cand/<wave>/` and returns data.  The caller persists it and, only when
the full install predicate passes, may submit it through the existing drain.

Library use:
    from cand_search import run_unit
    result = run_unit("m4:fn_8_44A5C", wave="pilot", budget_s=300)

CLI (one unit, prints the result):
    python3 tools/cand_search.py m4:fn_8_44A5C --wave probe
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sqlite3
import sys
import time
import traceback
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

# One attempt row per compile costs ~1 s and a factory makes thousands of them.
# The body is still stored by cand_store, which is independent of this switch.
os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "cand" / "tmp"))

import body_sweep as BS  # noqa: E402
import cand_store  # noqa: E402
import db  # noqa: E402
import match as M  # noqa: E402
from paths import resolve_unit  # noqa: E402

CAND = ROOT / "scratch" / "cand"

# The order is the project's measured priority: an equal-size body first, then an
# identical instruction bag, then sequence alignment.  Positional pct never ranks.
OBJECTIVE_FIELDS = ("size_equal", "multiset_equal", "seq_exact", "folded_exact")

RESIDUAL_LEVER = {
    "register": "decl_order / reg_split",
    "encoding": "mr_addi / cmp_zero / branch_canon",
    "missing-word": "ins_word / base_mat / addr_form_pre",
    "extra-word": "del_dup_const / addr_fold_pre / insdel_word",
    "branch": "branch_split / branch_canon",
    "fold": "addr_form_pre / base_mat",
    "operand": "slot_perm",
    "schedule": "sched_swap / slot_perm",
    "extab": "extab_len",
    "body": "source rewrite (see residual_class verdict)",
}


# The project's canonical flag ladder (tools/lift_batch.py FLAGSETS). It is copied as
# strings rather than imported so reading the ladder does not execute that module.
CANONICAL_FLAGSETS = [
    "-O4,p", "-O3,p", "-O2,p", "-O1,p", "-O4,s", "-O3,s",
    "-O4,p -opt nocse", "-O3,p -opt nocse",
    "-O4,p -sdata 0", "-O3,p -sdata 0",
    "-O4,p -sdata 0 -sdata2 0 -func_align 8",
    "-O4,s -sdata 0 -sdata2 0 -func_align 8",
    "-O4,s -sdata 0 -sdata2 0 -use_lmw_stmw off -func_align 8",
    "-O4,p -sdata 0 -sdata2 0 -use_lmw_stmw off -func_align 8",
    "-O4,p -sdata 0 -sdata2 0 -opt nocse",
    "-O4,p -sdata 0 -sdata2 0 -opt nocse,nopropagation",
    "-O4,s -sdata 0 -sdata2 0 -opt nocse -use_lmw_stmw off -func_align 8",
    # Some C++ units own no .extab/.extabindex at all; the default retry adds them and the
    # object can then never install (measured on m4, lane53). This is a legitimate project
    # recipe, so the ladder may choose it.
    "-O4,p -Cpp_exceptions off",
    "-O4,p -Cpp_exceptions on",
]

_COMPILER_RATES: dict[str, tuple[int, int]] | None = None
#: Flag sets already attempted by THIS factory process.  A pass runs hundreds of units in
#: one process, so a set that is measured on unit 1 must not keep taking the exploratory
#: slot on unit 2 just because `_FLAG_RATES` was cached before the memo flush.
_FLAG_TRIED: set[str] = set()


_STAMP_FAMILY: dict[str, str] | None = None


def stamp_compilers(unit: str) -> list[str]:
    """The compiler family the RETAIL OBJECT itself was built with, from its `.comment` stamp.

    This is evidence about the original build, not a heuristic: `tools/compiler_stamp.py` compiles
    an empty TU with every compiler and records the 5-byte stamp each one leaves, and the census
    says 4,783 of 4,784 retail objects are `gc-1.x`. The recipe stage nevertheless swept
    GC/2.6/2.7 first (the module default), so a unit whose wall is a 1.x codegen shape could not
    close however long it ran - lane298 measured +14 folded and 13 words from the 1.x family on
    the same bodies (defect #880). Returned ahead of the measured ladder, still inside the
    caller's budget.
    """
    global _STAMP_FAMILY
    if _STAMP_FAMILY is None:
        fam: dict[str, str] = {}
        try:
            con = db.connect()
            try:
                for module, name, family in con.execute(
                        "SELECT module, name, family FROM compiler_stamp"):
                    fam[f"{module}:{name}"] = family
            finally:
                con.close()
        except Exception:  # noqa: BLE001 - a missing census must not break a search
            fam = {}
        _STAMP_FAMILY = fam
    family = _STAMP_FAMILY.get(unit, "")
    if not family or family == "unknown":
        return []
    try:
        import compiler_stamp as CS  # noqa: PLC0415
        for _stamp, (fam_name, comps) in CS.FAMILIES.items():
            if fam_name == family:
                # Within the family, lead with the compiler that MEASURES best in this project's
                # ledger rather than the oldest: the family is a stamp shape, not a version.
                # GC/1.0 first cost a compile round on every unit before 1.2.5n was reached.
                compiler_ladder("", 0)  # populate the rate cache
                rates = _COMPILER_RATES or {}

                def _rank(c: str) -> float:
                    tries, exact = rates.get(c, (0, 0))
                    return -((exact + 1) / (tries + 40))

                return sorted(comps, key=_rank)
    except Exception:  # noqa: BLE001
        return []
    return []


def compiler_ladder(default: str = "", limit: int = 4) -> list[str]:
    """Compilers to sweep, ordered by MEASURED exact rate, default excluded.

    The recipe stage swept `M.MW_VERSIONS[:4]` - 2.6, 1.3.2, 1.2.5n, 2.0 - which EXCLUDES
    GC/1.3, the compiler of 2289 of the 4503 configured units and the source of 143 exact
    bodies in the ledger (more than 1.3.2's 112). A unit whose wall is a 1.3 codegen shape
    could therefore never close in the factory, however long it ran.

    The candidate set is the project's own: every value in config/<ver>/unit_mw.json plus
    M.MW_VERSIONS. Unmeasured compilers keep `M.MW_VERSIONS` order.
    """
    global _COMPILER_RATES
    if _COMPILER_RATES is None:
        rates: dict[str, tuple[int, int]] = {}
        try:
            con = db.connect()
            try:
                for comp, tries, exact in con.execute(
                        "SELECT compiler, COUNT(*), "
                        "SUM(CASE WHEN size_equal=1 AND seq_exact>=100 AND folded_exact>=100 "
                        "THEN 1 ELSE 0 END) FROM body_measure "
                        "WHERE compiler<>'' GROUP BY compiler"):
                    rates[(comp or "").strip()] = (int(tries or 0), int(exact or 0))
            finally:
                con.close()
        except Exception:  # noqa: BLE001 - a missing ledger must not break a search
            rates = {}
        _COMPILER_RATES = rates
    order: dict[str, int] = {}
    seq = list(M.MW_VERSIONS)
    try:
        conf = json.loads((ROOT / "config" / "GF7E01" / "unit_mw.json").read_text())
        for value in conf.values():
            if isinstance(value, str) and value not in seq:
                seq.append(value)
    except (OSError, ValueError):
        pass
    for i, comp in enumerate(seq):
        order.setdefault(comp, i)
    candidates = [c for c in order if c != default and _COMPILER_RATES.get(c, (0, 0))[0] >= 0]
    candidates.sort(key=lambda c: (-((_COMPILER_RATES.get(c, (0, 0))[1] + 1) /
                                    (_COMPILER_RATES.get(c, (0, 0))[0] + 40)), order[c]))
    return candidates[:max(0, limit)]


_FLAG_RATES: dict[str, tuple[int, int]] | None = None


def _flag_rates(con) -> dict[str, tuple[int, int]]:
    rates: dict[str, tuple[int, int]] = {}
    for flags, tries, exact in con.execute(
            "SELECT flags, COUNT(*), "
            "SUM(CASE WHEN size_equal=1 AND seq_exact>=100 AND folded_exact>=100 "
            "THEN 1 ELSE 0 END) FROM body_measure WHERE flags<>'' GROUP BY flags"):
        rates[(flags or "").strip()] = (int(tries or 0), int(exact or 0))
    return rates


def _has_opt_level(line: str) -> bool:
    return any(tok.startswith("-O") and len(tok) > 2 and tok[2].isdigit()
               for tok in line.split())


def _flag_lines_from_params(params, default: str = "") -> list[str]:
    """The normalized flag lines a strategy row's params contribute.

    Agent-contributed rows use several spellings: `flags` (list or string), `flag` (string),
    `ladder` (list of complete sets) and the seeded `example_flags` list.  A fragment without
    an optimisation level (e.g. `-opt nocommonsubs`) is an ADDITION to the unit's default
    flags, not a replacement: the notes on those rows read "add -opt nocommonsubs when ...".
    One parser here so a new row shape cannot silently fail to reach the ladder.
    """
    if not isinstance(params, dict):
        return []
    raw: list[str] = []
    for key in ("flags", "flag"):
        value = params.get(key)
        if isinstance(value, str):
            raw.append(value)
        elif isinstance(value, list):
            raw.append(" ".join(str(x) for x in value))
    ladder = params.get("ladder")
    if isinstance(ladder, list):
        raw.extend(str(x) for x in ladder)
    example = params.get("example_flags")
    if isinstance(example, list):
        raw.append(" ".join(str(x) for x in example))
    out: list[str] = []
    for line in raw:
        norm = " ".join(_flags(line) or [])
        if norm and default and not _has_opt_level(norm):
            norm = " ".join(_flags(f"{default} {norm}") or [])
        if norm and norm not in out:
            out.append(norm)
    return out


def _registered_flag_lines(con, default: str = "") -> list[str]:
    """Flag sets contributed as `permute_strategy` rows (kind flags/flag/recipe).

    Newest rows first, so the two exploratory slots in `flag_ladder` go to the most recent
    contribution rather than to whichever name sorts first.
    """
    out: list[str] = []
    try:
        rows = con.execute(
            "SELECT name, params, ts FROM permute_strategy "
            "WHERE kind IN ('flags','flag','recipe') "
            "ORDER BY COALESCE(ts,0) DESC, name").fetchall()
    except sqlite3.Error:
        return out
    for row in rows:
        try:
            params = json.loads(row["params"] or "{}")
        except (TypeError, ValueError):
            continue
        for line in _flag_lines_from_params(params, default):
            if line not in out:
                out.append(line)
    return out


def flag_ladder(default: str = "", limit: int = 5,
                con: sqlite3.Connection | None = None) -> list[str]:
    """The canonical flag ladder plus agent-registered sets, ordered by measured exact rate.

    The recipe stage varied only the compiler and always kept the module's default flags,
    so an optimisation level was never a search dimension. Lane18 closed
    main:auto_fn_800D3814_text purely at -O1,p (MWCC does not CSE a constant across basic
    blocks there) and lane23 needed -sdata 0 -sdata2 0; neither is the default, so the
    factory could never have found either.

    Only project-canonical sets and REGISTERED rows are candidates, so this cannot invent a
    recipe no tool justified. Each is ranked by a smoothed exact rate from `body_measure`
    (`(exact+1)/(tries+40)`) so a 3-of-5 fluke cannot outrank 209-of-18413; an unmeasured
    registered set gets one exploratory first look, otherwise a new row would sort behind
    every measured canonical set and never be tried.
    """
    global _FLAG_RATES
    default = " ".join(_flags(default) or [])
    own = con is None
    rates: dict[str, tuple[int, int]] = _FLAG_RATES or {}
    registered: list[str] = []
    try:
        if own:
            con = db.connect()
        if own and _FLAG_RATES is not None:
            rates = _FLAG_RATES
        else:
            rates = _flag_rates(con)
            if own:
                _FLAG_RATES = rates
        registered = _registered_flag_lines(con, default)
    except Exception:  # noqa: BLE001 - a missing ledger must not break a search
        registered = []
    finally:
        if own and con is not None:
            con.close()
    canonical = [f for f in CANONICAL_FLAGSETS if f != default]
    known = set(canonical)
    extra = [f for f in registered if f != default and f not in known]
    order = {f: i for i, f in enumerate(CANONICAL_FLAGSETS)}
    extra_pos = {f: i for i, f in enumerate(extra)}
    # At most two first looks per ladder.  Boosting every unmeasured contribution would
    # crowd out the measured canonical sets; boosting none would never measure a new row.
    boost = [f for f in extra
             if rates.get(f, (0, 0))[0] == 0 and f not in _FLAG_TRIED][:2]

    def _key(flags: str) -> tuple:
        tries, exact = rates.get(flags, (0, 0))
        rate = 1.0 if flags in boost else (exact + 1) / (tries + 40)
        return (-rate, order.get(flags, len(order) + extra_pos.get(flags, 0)))

    return sorted(canonical + extra, key=_key)[:max(0, int(limit))]


def _sha(text: str) -> str:
    return hashlib.sha1(text.encode()).hexdigest()


def _float(value, default: float | None = 0.0):
    try:
        return float(value)
    except (TypeError, ValueError):
        return default


def _flags(value):
    """One normalizer, shared with cpp_gen (tools/buildflags.py).

    The old version split a string on spaces and passed a list straight through, so a
    stored JSON string or the character list an earlier writer produced reached mwcc as
    `-p` / `["-O4,p"]`.  That is a usage error, not a score, and it hid four C++
    installables for a while.
    """
    import buildflags  # noqa: PLC0415
    out = buildflags.normalize(value)
    return out or None


def objective(row: dict) -> tuple:
    """The progress tuple.  Never substitute positional pct for this."""
    return (
        1 if row.get("size_equal") else 0,
        1 if row.get("multiset_equal") else 0,
        round(_float(row.get("seq_exact"), -1.0), 4),
        round(_float(row.get("folded_exact"), -1.0), 4),
    )


def _admissible(row: dict) -> int:
    """1 for a real C body, 0 for an asm transcription.

    A transcript reproduces retail by transcribing its assembly, so it scores 100 %
    on the tuple and is refused by the install predicate whatever the sections say.
    Ranking it above a repairable 60 % body is how a lane ends up "finishing" a unit
    by shipping an asm block; the tuple still ranks real bodies against each other.
    """
    return 0 if row.get("asm_block") else 1


def _better(new: dict, old: dict | None) -> bool:
    return old is None or (_admissible(new), objective(new)) > (_admissible(old),
                                                                objective(old))


# The post stage runs a ~55-step gated chain (~3.5 s per trial). On a body 50+ blocks from
# retail no post fixer can close, so the budget belongs to lift/acquire. Measured blocks are
# the only distance the factory carries; the threshold is deliberately conservative and
# overridable while it is calibrated.
POST_MAX_RESIDUAL_BLOCKS = int(os.environ.get("SFA_POST_MAX_BLOCKS") or 12)


def _structurally_near(best) -> bool:
    """Is this body close enough that a recipe or a spelling can plausibly close it?

    Measured over 7 days: flags bought 22 installables in 167k trials and spell1 bought 2
    in 211k, while the same budget spent on a far body's lift/shape rarely changes size.
    A far body still gets the matrix, acquire and shape; it no longer gets the full
    recipe/flag ladder or the spelling search.
    """
    if not best:
        return False
    return bool(best.get("size_equal") or best.get("multiset_equal")
                or (best.get("folded_exact") or 0) >= 80.0)


def post_allowed(best) -> bool:
    """True when a post trial is worth spending on this body.

    A high order-alignment score means nearly every instruction is present but moved - the
    sched/word_move/reg_split end of the chain can still close that even when the block count
    is high. A body that is far in BOTH dimensions is lift/acquire work.
    """
    blocks = (best or {}).get("residual_blocks")
    if blocks is None:
        return True
    if int(blocks) <= POST_MAX_RESIDUAL_BLOCKS:
        return True
    return (best.get("seq_exact") or 0.0) >= 85.0


def _is_exact(row: dict) -> bool:
    """The search is finished only for a REAL body that passes the install predicate.

    An asm transcription reproduces retail by transcribing its assembly; the submit
    guard refuses it, so treating it as exact ends the ladder on a body that can never
    be installed.  One such row (main:TRKSwapAndGo) sat in `candidate` as installable.
    """
    return bool(row.get("installable")) and not row.get("asm_block")


def measure(unit: str, src: str | Path, compiler: str | None = None,
            flags=None, post: str = "") -> dict:
    """One install-identical measurement (body_sweep.one does the proof)."""
    row = BS.one((unit, str(src), compiler, _flags(flags), post or ""))
    row["src"] = str(src)
    try:
        row["src_sha1"] = _sha(Path(src).read_text(errors="replace"))
    except OSError:
        row["src_sha1"] = ""
    if post:
        row["post"] = post
    return row


def _memo_flag_failure(unit: str, src, compiler, flags, post: str = "") -> None:
    """Record a flag cell that did not build, so the ladder learns from it.

    `body_sweep.one` writes `body_measure` only for a built object, so an invalid flag set
    had no row and stayed at tries=0 forever.  The ladder's exploratory slot would then keep
    choosing it for every unit.  A zero-score row is the honest record of "this set did not
    produce an object for this unit" and makes `_flag_rates` see the attempt.
    """
    try:
        import handlers.memo as MEMO  # noqa: PLC0415
        text = Path(src).read_text(errors="replace")
        MEMO.record(unit, _sha(text), compiler, flags, post,
                    {"size_equal": 0, "multiset_equal": 0, "seq_exact": 0.0,
                     "folded_exact": 0.0, "positional_pct": 0.0},
                    tool="factory:flags")
    except Exception:  # noqa: BLE001 - the memo is a cache, never a reason to fail
        pass


def _write(wave: str, module: str, name: str, text: str, suffix: str) -> Path:
    d = CAND / wave / module
    d.mkdir(parents=True, exist_ok=True)
    suffix = suffix if suffix in (".c", ".cp", ".cpp", ".cc") else ".c"
    p = d / f"{_sha(text)[:12]}{suffix}"
    if not p.is_file() or p.read_text(errors="replace") != text:
        p.write_text(text)
    return p


def _char_list_flags(flags) -> bool:
    if not isinstance(flags, str):
        return False
    tokens = flags.split()
    return len(tokens) >= 8 and sum(1 for t in tokens if len(t) == 1) >= len(tokens) * 0.8


def _registered_flags(unit: str) -> list[str] | None:
    """The unit's configured flags, used when a stored row's flags are corrupt."""
    try:
        import json  # noqa: PLC0415
        module, _, name = unit.partition(":")
        data = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text())
        raw = data.get(f"{module}:{name}") or data.get(name)
        return _flags(raw) if raw else None
    except Exception:  # noqa: BLE001 - no registry is not a failure
        return None


def _stored_sources(unit: str) -> list[dict]:
    """Every body the tree already holds for this unit, best-positional first.

    `seen` was missing here while the atlas/prior-wave block already used it: the
    NameError was swallowed by the surrounding `except`, so the factory NEVER acquired
    the best body from its own previous waves or from the atlas - the exact memory the
    comment above that block promises.
    """
    out: list[dict] = []
    seen: set[str] = set()
    try:
        for row in cand_store.get(unit, min_pct=0):
            text = row.get("src") or ""
            digest = _sha(text)
            if not text or digest in seen:
                continue
            seen.add(digest)
            flags = row.get("flags") or None
            if _char_list_flags(flags):
                # 115 stored rows carry this artefact.  Their bodies are fine; the flags
                # are not.  Use the unit's registered recipe instead of compiling garbage,
                # which produced 260 "Unexpected additional argument 'p'" failures/week.
                flags = _registered_flags(unit)
            out.append({"text": text,
                        "suffix": row.get("suffix") or ".c",
                        "kind": "stored",
                        "compiler": row.get("compiler") or None,
                        "flags": flags,
                        "score": row.get("pct") or 0.0})
            if len(out) >= 6:
                break
    except Exception:  # noqa: BLE001 - acquisition continues with the other sources
        pass
    # The body store is an INDEX, not the only copy: every candidate row still names a file
    # under scratch/cand (or scratch/permute/monkey).  A retention pass can remove a body
    # from `w_cand_src` (it removed 241k rows and 501 units' best-tuple bodies) without
    # touching the file.  Read the best candidate paths FIRST, even when the store still has
    # six rows: the store is ordered by positional pct, which is not the progress tuple, so
    # the best size/seq body can be the one the store lost.
    front: list[dict] = []
    try:
        con = db.connect()
        try:
            rows = con.execute(
                "SELECT path, compiler, flags, suffix, positional_pct, sha1 "
                "FROM candidate WHERE unit=? AND path IS NOT NULL AND path<>'' "
                "AND built=1 AND COALESCE(asm_block,0)=0 "
                "ORDER BY size_equal DESC, multiset_equal DESC, "
                "COALESCE(seq_exact,-1) DESC, COALESCE(folded_exact,-1) DESC, ts DESC "
                "LIMIT 4", (unit,)).fetchall()
        finally:
            con.close()
        for row in rows:
            p = Path(row["path"])
            if not p.is_absolute():
                p = ROOT / p
            try:
                text = p.read_text(errors="replace")
            except OSError:
                continue
            if not text.strip():
                continue
            digest = _sha(text)
            if digest in seen:
                continue
            seen.add(digest)
            front.append({"text": text,
                          "suffix": row["suffix"] or p.suffix or ".c",
                          "kind": "candidate-file",
                          "compiler": row["compiler"] or None,
                          "flags": row["flags"] or None,
                          "score": row["positional_pct"] or 0.0})
    except Exception:  # noqa: BLE001 - a missing file index must not stop acquisition
        pass
    if front:
        out = (front + out)[:6]
    module, name = unit.split(":", 1)

    def _query(sql, args):
        try:
            con = db.connect()
            try:
                return con.execute(sql, args).fetchone()
            finally:
                con.close()
        except Exception:  # noqa: BLE001
            return None

    row = _query("SELECT best_src, best_pct FROM lift_score_best "
                 "WHERE unit=? OR unit=?", (unit, name))
    if row and row[0] and Path(row[0]).is_file():
        try:
            out.append({"text": Path(row[0]).read_text(errors="replace"),
                        "suffix": Path(row[0]).suffix or ".c",
                        "kind": "lift-best", "compiler": None, "flags": None,
                        "score": row[1] or 0.0})
        except OSError:
            pass
    # The atlas and the factory's own previous waves are the project's memory: a body that
    # already measured well on this unit must be a starting point for the next run, not
    # something the search re-derives. Without this, each wave began from the same stored
    # bodies and learned nothing from the last one.
    for sql, kind in (
            ("SELECT best_src, best_pct FROM wall_atlas_unit "
             "WHERE module=? AND unit=?", "atlas"),
            ("SELECT path, seq_exact FROM candidate WHERE unit=? "
             "AND path IS NOT NULL ORDER BY size_equal DESC, folded_exact DESC, ts DESC "
             "LIMIT 2", "prior-wave")):
        try:
            con = db.connect()
            try:
                args = (module, name) if kind == "atlas" else (unit,)
                for r in con.execute(sql, args):
                    pth = Path(r[0] or "")
                    if not pth.is_file():
                        continue
                    txt = pth.read_text(errors="replace")
                    digest = _sha(txt)
                    if digest in seen:
                        continue
                    seen.add(digest)
                    out.append({"text": txt, "suffix": pth.suffix or ".c", "kind": kind,
                                "compiler": None, "flags": None, "score": r[1] or 0.0})
            finally:
                con.close()
        except Exception:  # noqa: BLE001 - acquisition continues with the other sources
            pass
    # The generators' own ledgers: a C++ or m2c body that lost by one tuple dimension
    # is still a better starting point than the lift, and `cpp_try`/`lift_try` keep it.
    for table in ("cpp_try", "lift_try"):
        try:
            con = db.connect()
            try:
                for r in con.execute(
                        f"SELECT path, seq_exact, compiler, flags FROM {table} "
                        f"WHERE unit=? AND built=1 ORDER BY size_equal DESC, seq_exact DESC "
                        f"LIMIT 2", (unit,)):
                    pth = Path(r[0] or "")
                    if not pth.is_file():
                        continue
                    txt = pth.read_text(errors="replace")
                    digest = _sha(txt)
                    if digest in seen:
                        continue
                    seen.add(digest)
                    out.append({"text": txt, "suffix": pth.suffix or ".c", "kind": table,
                                "compiler": r[2] or None, "flags": r[3] or None,
                                "score": r[1] or 0.0})
            finally:
                con.close()
        except Exception:  # noqa: BLE001 - acquisition continues with the other sources
            pass
    installed = M.unit_paths(module, name)["src"]
    if installed.is_file():
        try:
            out.append({"text": installed.read_text(errors="replace"),
                        "suffix": ".c", "kind": "installed",
                        "compiler": None, "flags": None, "score": 100.0})
        except OSError:
            pass
    lift_file = ROOT / "build" / "scratch" / "lift" / f"{module}__{name}.c"
    if lift_file.is_file():
        try:
            out.append({"text": lift_file.read_text(errors="replace"),
                        "suffix": ".c", "kind": "lift-file",
                        "compiler": None, "flags": None, "score": 0.0})
        except OSError:
            pass
    return out


def _twin_source(unit: str, wave: str, module: str) -> dict | None:
    """An exact-twin reconstruction for this unit, if a matched twin exists.

    `twin_cluster` is the cheap gate: only units in a twin cluster are scanned.  The rewrite
    is strictly paired (identical .text + exact relocation pairing), so it is a known-good
    source for a different unit - a better seed than a near-miss body when one exists.
    """
    try:
        import db as _db  # noqa: PLC0415
        con = _db.connect()
        try:
            row = con.execute("SELECT 1 FROM twin_cluster WHERE unit=? LIMIT 1",
                              (unit,)).fetchone()
        finally:
            con.close()
        if not row:
            return None
        import reuse as _reuse  # noqa: PLC0415
        tw = _reuse.transplant(unit, measure=False, write=True,
                               out_dir=f"scratch/cand/{wave}/{module}")
        if not (tw.get("ok") and tw.get("candidate")):
            return None
        text = (ROOT / tw["candidate"]).read_text(errors="replace")
        return {"text": text, "suffix": Path(tw["candidate"]).suffix or ".c",
                "kind": "twin", "compiler": None, "flags": None, "score": 0.0,
                "sha1": _sha(text), "path": tw["candidate"]}
    except Exception:  # noqa: BLE001 - no viable twin is not a failure
        return None


def acquire(unit: str, wave: str) -> list[dict]:
    """Materialise the best existing bodies, then generate one if there are none."""
    module, name = unit.split(":", 1)
    seen: set[str] = set()
    out: list[dict] = []
    twin = _twin_source(unit, wave, module)
    if twin:
        seen.add(twin["sha1"])
        out.append(twin)
    for row in _stored_sources(unit):
        text = (row.get("text") or "").rstrip()
        if not text:
            continue
        text += "\n"
        sha = _sha(text)
        if sha in seen:
            continue
        seen.add(sha)
        row = dict(row)
        row.update({"text": text, "sha1": sha,
                    "path": str(_write(wave, module, name, text, row["suffix"]))})
        out.append(row)
    if out:
        return out
    # Nothing stored: lift it now.  A failed lift is a finding, not an exception.
    target = CAND / wave / module / f"{name}.lift.c"
    target.parent.mkdir(parents=True, exist_ok=True)
    try:
        M.lift(module, name, target)
    except (SystemExit, Exception):  # noqa: BLE001 - m2c failure is data
        return []
    if not target.is_file():
        return []
    text = target.read_text(errors="replace").rstrip() + "\n"
    return [{"text": text, "suffix": ".c", "kind": "lift", "compiler": None,
             "flags": None, "score": 0.0, "sha1": _sha(text), "path": str(target)}]


def _variant_paths(result: dict | None, limit: int, seen: set[str] | None = None
                   ) -> list[str]:
    """Built variant paths, in GENERATION order, without repeats.

    Deliberately not sorted by positional pct: that number falls when a correction
    relocates a block, so using it as a prefilter would discard exactly the variants
    the tuple ranks highest (see body_report's docstring).  The budget already bounds
    how many variants exist, and measurement decides with the tuple.
    """
    rows = [r for r in ((result or {}).get("results") or [])
            if r.get("built") and r.get("src")]
    out, local = [], set(seen or ())
    for r in rows:
        src = str(r["src"])
        if src in local:
            continue
        local.add(src)
        out.append(src)
        if len(out) >= limit:
            break
    return out


def _search_stage(unit: str, paths: list[str], best: dict | None,
                  ledger: list[dict], stage: str, started: float,
                  deadline: float, tried: set[str] | None = None,
                  compiles: list[int] | None = None,
                  compiler: str | None = None, flags=None) -> dict | None:
    """Measure variant paths and keep the best; appends one ledger row per variant.

    `tried` holds the source digests already measured for this unit, so a second
    round of the same strategy does not pay for a third compile of a body it has
    already seen.  Returns the best row reached.
    """
    tried = tried if tried is not None else set()
    for src in paths:
        if time.time() >= deadline:
            break
        path = Path(src)
        try:
            text = path.read_text(errors="replace")
        except OSError:
            continue
        digest = _sha(text)
        if digest in tried:
            continue
        tried.add(digest)
        if compiles is not None:
            compiles[0] += 1
        stage_t0 = time.time()
        try:
            # Measure under the recipe that produced the base body: a variant of a
            # GC/1.2.5n body scored with the default GC/2.6 is a different cell.
            row = measure(unit, src, compiler, flags)
        except Exception as exc:  # noqa: BLE001 - a bad variant is data
            ledger.append({"stage": stage, "strategy": path.name, "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300],
                           "cost_s": round(time.time() - stage_t0, 2),
                           "src_sha1": digest})
            continue
        improved = _better(row, best)
        if improved:
            best = row
        ledger.append({"stage": stage, "strategy": path.stem, "built": bool(row.get("built")),
                       "objective": list(objective(row)), "improved": improved,
                       "installable": _is_exact(row),
                       "verdict": ("installable" if _is_exact(row)
                                   else "; ".join((row.get("not_installable") or [])[:2])),
                       "cost_s": round(time.time() - stage_t0, 2), "src_sha1": digest})
        if _is_exact(best):
            break
    return best


def _tu_cluster(unit: str) -> str | None:
    """The SMALLEST translation unit that owns this member.

    `w_tujoin_tu_member` records several TU groupings for one unit (adjacency
    clusters overlap), and the giant ones - main:ARAlloc has 4804 members - are the
    whole module, not a translation unit.  Taking the first row at random assigned
    every unit to the biggest cluster, so ordering by member count is the fix.
    """
    try:
        con = db.connect()
        try:
            row = con.execute(
                "SELECT m.tu FROM w_tujoin_tu_member m "
                "LEFT JOIN w_tujoin_tu t ON t.tu=m.tu "
                "WHERE m.member=? AND m.tu<>? "
                "ORDER BY COALESCE(t.members, 0) ASC, m.tu LIMIT 1",
                (unit, unit)).fetchone()
            if row and row[0]:
                return row[0]
            return None
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        return None


def tu_readiness(cluster: str | None, wave: str) -> dict:
    """How close a needs-tu cluster is to a joinable TU source.

    A needs-tu unit cannot be installed on its own: the whole translation unit is one
    source.  So the useful measure is not this member's install verdict but whether
    EVERY member now has a candidate body that is size-equal and text-exact (or is
    already matched).  When that holds, `w_tujoin_asm` can assemble the source and
    `tu_plan.verify` can gate it.
    """
    if not cluster:
        return {"tu": None}
    try:
        con = db.connect()
        try:
            members = [r[0] for r in con.execute(
                "SELECT member FROM w_tujoin_tu_member WHERE tu=? ORDER BY member",
                (cluster,))]
            if not members:
                return {"tu": cluster, "members": 0}
            marks = ",".join("?" * len(members))
            status = {r[0]: r[1] for r in con.execute(
                f"SELECT module||':'||name, status FROM unit WHERE module||':'||name IN ({marks})",
                members)}
            bodies = {r[0]: (r[1], r[2]) for r in con.execute(
                f"SELECT unit, size_equal, seq_exact FROM candidate "
                f"WHERE wave=? AND unit IN ({marks})", (wave, *members))}
            ready, open_members = [], []
            for member in members:
                if status.get(member) == "matched":
                    ready.append(member)
                    continue
                size_equal, seq = bodies.get(member, (0, None))
                if size_equal and (seq or 0) >= 99.99:
                    ready.append(member)
                else:
                    open_members.append(member)
            return {"tu": cluster, "members": len(members), "ready": len(ready),
                    "open": len(open_members), "open_members": open_members[:20]}
        finally:
            con.close()
    except Exception as exc:  # noqa: BLE001 - readiness is advisory
        return {"tu": cluster, "error": f"{type(exc).__name__}: {exc}"[:200]}


def _blocker(row: dict, unit_status: str) -> str:
    """One taxonomy for the frontier: the reason a body is not installable.

    `sections` is reserved for a body whose TEXT is exact (size-equal and
    sequence-exact) but whose packaging differs.  A body that merely happens to
    have the right size is `bag`, not `sections`; calling it `sections` sent the
    first pilot's eight such rows to the packaging levers instead of to the word
    residual they actually have.
    """
    reasons = " ".join(row.get("not_installable") or [])
    if "breaks the build" in reasons:
        return "build-config"
    if "verdict unavailable" in reasons or "FileNotFoundError" in reasons:
        return "retail-missing"
    if unit_status == "needs-tu":
        return "tu"
    if not row.get("built"):
        return "compile"
    if row.get("asm_block"):
        return "asm-block"
    if not row.get("size_equal"):
        return "text"
    if (row.get("seq_exact") or 0) < 99.99:
        return "bag"
    for key in ("extab", "pool", "jumptable"):
        if key in reasons:
            return key
    return "sections"


def _next_lever_from_reasons(row: dict) -> str:
    reasons = " ".join(row.get("not_installable") or [])
    if "breaks the build" in reasons:
        return "build-config blocker (known build-breaking unit; not a body repair)"
    if "verdict unavailable" in reasons:
        return "fix retail object resolution (unit_sections verdict unavailable)"
    if reasons:
        return reasons[:220]
    return ""


def _residual(unit: str, src: str, compiler, flags, post: str) -> dict:
    try:
        from handlers.prototyping import residual_class  # noqa: PLC0415
        return residual_class(unit, src, compiler=compiler, flags=_flags(flags),
                              post=post or "", limit=12, diagnose=0)
    except Exception as exc:  # noqa: BLE001 - classification is advisory
        return {"error": f"{type(exc).__name__}: {exc}"[:300], "classes": {}}


def peer_compilers(unit: str, module: str, text_size: int, limit: int = 3) -> list[str]:
    """Compilers that produced installed bodies for matched peers (same module and band).

    The recipe ladder starts from the unit's own best body; peers' winning compiler is the
    evidence of what this module actually installs with.  No expression join: resolve the
    matched peer names first, then count their candidate rows.
    """
    if not text_size:
        return []
    try:
        con = db.connect()
        try:
            peers = {f"{r[0]}:{r[1]}" for r in con.execute(
                "SELECT module, name FROM unit WHERE status='matched' AND module=? "
                "AND text_size BETWEEN ? AND ?",
                (module, max(0, text_size - 64), text_size + 64))}
            counts: dict[str, int] = {}
            for unit_name, comp in con.execute(
                    "SELECT unit, compiler FROM candidate WHERE compiler IS NOT NULL "
                    "AND compiler<>''"):
                if unit_name in peers:
                    counts[comp] = counts.get(comp, 0) + 1
            return sorted(counts, key=lambda c: -counts[c])[:max(1, limit)]
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - advisory
        return []


def claimed_by_lane(unit: str, own_lane: str = "") -> str:
    """The lane holding a LIVE lease on this unit, or "".

    `own_lane` is the caller's own lane: a lane searching ITS OWN claimed unit must not be
    refused (the orchestrator's lane_claim makes every wave unit claimed, so without this a
    lane could not search any unit it was given - lane233 #699).

    Selection already skips live leases, but a lane can claim a unit after the pass started;
    the search would then spend its budget on work the lane is doing at the same time (and its
    candidate row could later be submitted over the lane's). Re-check at the unit.
    """
    try:
        con = db.connect()
        try:
            row = con.execute(
                "SELECT lane FROM lane_claim WHERE unit=? AND expires_at > ?",
                (unit, time.time())).fetchone()
            holder = (row[0] or "") if row else ""
            if holder and own_lane and holder == own_lane:
                return ""
            return holder
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - the guard must never stop a search
        return ""


class _ClaimGuard:
    """TTL-cached lane-claim probe for the duration of one unit search.

    Opening a connection for every variant is too expensive; a claim taken mid-search must
    still be seen within ~1.5 s.  One check per TTL is enough: the factory abandons the unit
    at the next stage boundary, and the caller re-checks before persisting.
    """

    def __init__(self, unit: str, enabled: bool = True, ttl: float = 1.5,
                 own_lane: str = ""):
        self.unit = unit
        self.enabled = enabled
        self.ttl = ttl
        self.own_lane = own_lane
        self._last = -1e9
        self._holder = ""

    def check(self) -> str:
        if not self.enabled:
            return ""
        now = time.time()
        if now - self._last < self.ttl:
            return self._holder
        self._holder = claimed_by_lane(self.unit, self.own_lane)
        self._last = now
        return self._holder


def _claimed_result(module: str, name: str, unit: str, holder: str,
                    unit_status: str, tu_cluster=None, tu_ready=None,
                    mid: bool = False) -> dict:
    return {"unit": unit, "module": module, "name": name, "unit_status": unit_status,
            "built": False, "best": None, "ledger": [],
            "cost_s": 0.0, "compiles": 0,
            "error": f"claimed by lane {holder}" + (" (mid-search)" if mid else ""),
            "source_kind": "", "residual": {}, "blocker": "claimed-by-lane",
            "next_lever": f"lane {holder} holds it; do not search",
            "tu_cluster": tu_cluster, "tu_ready": tu_ready,
            "needs_new_fixer": False, "skipped_claimed": True,
            "abandoned_mid_search": mid}


def _recombine_round(unit: str, module: str, name: str, wave: str, best: dict | None,
                     result_rows: list[dict], ledger: list[dict], tried: set[str],
                     compiles: list[int], comp, fl, deadline: float, guard,
                     note_fn=None):
    """Merge disjoint line edits from the round's best variants.

    If variant A improved seq and B improved size, A+B is a body no single generator emits.
    Hunks are the line diff against the CURRENT best; a merge is attempted only when every
    hunk still occurs exactly once, so overlapping edits are skipped rather than guessed.
    Returns (best, claim_holder); a holder means the unit was claimed mid-merge.
    """
    if not best or len(result_rows) < 2:
        return best, ""
    rows = [r for r in result_rows if r.get("built") and r.get("src")
            and str(r.get("src")) != str(best.get("src"))]
    if len(rows) < 2:
        return best, ""
    rows.sort(key=lambda r: objective(r), reverse=True)
    picks = rows[:3]
    try:
        import handlers.permute as P  # noqa: PLC0415
        base_text = Path(best["src"]).read_text(errors="replace")
    except (OSError, ImportError):
        return best, ""
    suffix = Path(best["src"]).suffix or ".c"
    for i in range(len(picks)):
        for j in range(i + 1, len(picks)):
            if time.time() >= deadline:
                return best, ""
            holder = guard.check()
            if holder:
                return best, holder
            merged = base_text
            ok = True
            for p in (picks[i]["src"], picks[j]["src"]):
                try:
                    other = Path(p).read_text(errors="replace")
                except OSError:
                    ok = False
                    break
                hunks = [h for h in P._line_hunks(base_text, other) if h.get("find")]
                if not hunks:
                    ok = False
                    break
                for h in hunks:
                    if merged.count(h["find"]) != 1:
                        ok = False
                        break
                    merged = merged.replace(h["find"], h["replace"], 1)
                if not ok:
                    break
            if not ok or merged == base_text:
                continue
            digest = _sha(merged)
            if digest in tried:
                continue
            tried.add(digest)
            path = _write(wave, module, name, merged, suffix)
            compiles[0] += 1
            try:
                # `_timed_measure` is a closure inside run_unit and is not visible at module
                # scope; use the module-level `measure` (compiles was already counted).
                row = measure(unit, str(path), comp, fl)
            except Exception:  # noqa: BLE001 - a bad merge is data
                continue
            improved = _better(row, best)
            if note_fn:
                note_fn("recombine",
                        f"{Path(picks[i]['src']).stem}+{Path(picks[j]['src']).stem}",
                        row, improved, digest)
            if improved:
                best = row
                if _is_exact(best):
                    return best, ""
    return best, ""


def run_unit(unit: str, wave: str = "cand", budget_s: float = 600.0,
             shape_budget: int = 48, spell_budget: int = 24,
             deep: bool = True, jobs: int = 2,
             compiled: list[str] | None = None, rounds: int = 2, flag_budget: int = 5,
             compiler_budget: int = 4,
             priors: dict | None = None, tu_ready: dict | None = None,
             allow_claimed: bool = False, own_lane: str = "") -> dict:
    """Search one unit.  Returns the candidate row the caller should persist.

    `rounds` is how many times the shape ladder may re-run on its own winner;
    `priors` is the caller's precomputed evidence (measured fixer yield and the
    reuse wall per unit), passed in rather than read here so a worker does not
    re-scan the ledger for every unit.  `tu_ready` is the caller's TU profile;
    when omitted it is skipped, because a per-unit lookup of a 4804-member TU is
    the one cost the factory must pay once, not once per unit.
    """
    started = time.time()
    deadline = started + max(30.0, float(budget_s))
    resolved = resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    # A lane-scoped factory pass WANTS the units a lane is holding: the whole point is to lift
    # a body for the unit that lane is working on next (--include-claimed). Searching writes
    unit_status = (resolved.get("row") or {}).get("status") or ""
    guard = _ClaimGuard(unit, enabled=not allow_claimed, own_lane=own_lane)
    holder = guard.check()
    if holder:
        return _claimed_result(module, name, unit, holder, unit_status)
    ledger: list[dict] = []
    best: dict | None = None
    source_kind = ""
    compiles = [0]

    def _timed_measure(src, compiler=None, flags=None, post=""):
        compiles[0] += 1
        return measure(unit, src, compiler, flags, post)

    last_note = [started]

    def _activity(stage: str, strategy: str, row: dict, improved: bool) -> None:
        """One upsert per stage for factory_watch; never allowed to break a search."""
        try:
            import db  # noqa: PLC0415
            con = db.connect()
            try:
                path = str(row.get("src") or row.get("path") or "")
                sha = str(row.get("src_sha1") or row.get("sha1") or "")
                err = (row.get("error") or "").strip()
                detail = (err[-300:] if err else
                          "; ".join((row.get("not_installable") or [])[:2]) or
                          ("installable" if _is_exact(row) else ""))
                con.execute(
                    "INSERT INTO factory_activity(ts, pid, wave, module, unit, stage, "
                    "strategy, body_path, body_sha, size_equal, multiset_equal, seq_exact, "
                    "folded_exact, detail) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?) "
                    "ON CONFLICT(wave, unit) DO UPDATE SET ts=excluded.ts, "
                    "pid=excluded.pid, stage=excluded.stage, strategy=excluded.strategy, "
                    "body_path=excluded.body_path, body_sha=excluded.body_sha, "
                    "size_equal=excluded.size_equal, multiset_equal=excluded.multiset_equal, "
                    "seq_exact=excluded.seq_exact, folded_exact=excluded.folded_exact, "
                    "detail=excluded.detail",
                    (time.time(), os.getpid(), wave, module, unit, stage, strategy,
                     path, sha, 1 if row.get("size_equal") else 0,
                     1 if row.get("multiset_equal") else 0,
                     row.get("seq_exact"), row.get("folded_exact"), detail[:500]))
                con.commit()
            finally:
                con.close()
        except Exception:  # noqa: BLE001 - monitoring must never break the search
            pass

    def _note(stage: str, strategy: str, row: dict, improved: bool, digest: str,
              cost: float | None = None) -> None:
        # The report's stage yield had no cost at all (82,941 rows at 0.0), so a budget
        # decision could not be made from it.  The gap since the previous note is the
        # time this stage just spent; attributing it here costs nothing and needs no
        # per-stage plumbing.
        now = time.time()
        elapsed = round(now - last_note[0], 2)
        last_note[0] = now
        _activity(stage, strategy, row, improved)
        # A stage that measured its own cells (the lift matrix does) reports the real
        # per-cell cost; otherwise the gap since the previous note is this stage's time.
        cost = elapsed if cost is None else round(float(cost), 2)
        # A failed compile has its reason in `error`, not `not_installable`; dropping it
        # left fifteen pilot rows saying only "compile" with no diagnostic at all.
        err = (row.get("error") or "").strip()
        ledger.append({"stage": stage, "strategy": strategy, "built": bool(row.get("built")),
                       "objective": list(objective(row)), "improved": improved,
                       "installable": _is_exact(row),
                       "verdict": ("installable" if _is_exact(row) else
                                   (err[-300:] if err else
                                    "; ".join((row.get("not_installable") or [])[:2]))),
                       "cost_s": cost, "src_sha1": digest})

    # Only a needs-tu member closes through a join; a standalone unit's TU row is noise.
    _activity("select", "", {}, False)
    cluster = _tu_cluster(unit) if unit_status == "needs-tu" else None
    acquired = acquire(unit, wave)
    if not acquired:
        _activity("no-body", "acquire", {}, False)
        # Do NOT return yet.  A unit whose only stored bodies fail to compile is the
        # largest frontier bucket (wall_atlas: no-compiling-body).  The matrix below can
        # ask m2c a different question; returning here skipped the only lever that can
        # produce a compiling body.

    tried: set[str] = set()
    for cand in acquired[:6]:
        if time.time() >= deadline:
            break
        holder = guard.check()
        if holder:
            return _claimed_result(module, name, unit, holder, unit_status,
                                   cluster, tu_ready, mid=True)
        digest = cand.get("sha1") or ""
        if digest in tried:
            continue
        tried.add(digest)
        try:
            row = _timed_measure(cand["path"], cand.get("compiler"), cand.get("flags"))
        except Exception as exc:  # noqa: BLE001
            ledger.append({"stage": "acquire", "strategy": cand["kind"], "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300], "cost_s": 0.0,
                           "src_sha1": digest})
            continue
        improved = _better(row, best)
        if improved:
            best = row
            source_kind = cand["kind"]
        _note("acquire", cand["kind"], row, improved, digest)
        if _is_exact(best):
            break

    # 0. m2c RECONSTRUCTION MATRIX.  The wrong reconstruction family cannot be edited
    #    into the right one, and m2c's default guess is only one of several.  This is
    #    the single implementation of "ask m2c a different question" - the same matrix
    #    `lift_matrix` exposes to an agent - so the ladder and the tool cannot drift.
    #    Bounded to the most likely five modes; each is measured through the install
    #    path inside the matrix, and the rows are already the cand row shape.
    if deep and time.time() < deadline and (
            best is None or (not _is_exact(best)
                             and (best.get("seq_exact") or 0) < 90)):
        holder = guard.check()
        if holder:
            return _claimed_result(module, name, unit, holder, unit_status,
                                   cluster, tu_ready, mid=True)
        try:
            import lift_matrix as LM  # noqa: PLC0415
            matrix = LM.run(unit, modes=["gotos", "passes1", "void", "no-andor",
                                        "no-frame"],
                            wave=wave, repair=True, record=True,
                            compiler=(best or {}).get("compiler"),
                            flags=_flags((best or {}).get("flags")))
        except Exception as exc:  # noqa: BLE001 - a failed matrix is data
            ledger.append({"stage": "lift", "strategy": "error", "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300],
                           "cost_s": 0.0, "src_sha1": ""})
            matrix = {}
        for row in (matrix.get("rows") or []):
            if not row.get("built"):
                continue
            digest = row.get("sha1") or ""
            if digest in tried:
                continue
            tried.add(digest)
            improved = _better(row, best)
            if improved:
                best = row
                source_kind = f"lift:{row.get('mode')}"
            _note("lift", f"m2c:{row.get('mode')}", row, improved, digest,
                  cost=row.get("cost_s"))
            if _is_exact(best):
                break

    if best is None:
        # Neither the stored bodies nor any matrix mode produced a compiling body.
        return {"unit": unit, "module": module, "name": name, "unit_status": unit_status,
                "built": False, "best": None, "ledger": ledger,
                "cost_s": round(time.time() - started, 2), "compiles": compiles[0],
                "error": "no acquired body or m2c matrix mode compiled",
                "source_kind": "", "residual": {}, "blocker": "lift",
                "next_lever": "write/lift a body; the matrix modes were exhausted",
                "tu_cluster": cluster,
                "tu_ready": tu_ready or tu_readiness(cluster, wave),
                "needs_new_fixer": False}

    # 0.7 C++ generation.  Two different cases need it, and they need different modes:
    #     * a real vtable dispatch (two loads) cannot be expressed in C at all, so the
    #       `virtual`/`virtual_layout` forms are the lever;
    #     * an extab unit whose best body is still `.c`, or a unit with mangled
    #       references, needs the `extern_c` language mode.
    #     `needs_cpp` is deliberately NOT "any r3-relative field access": that matched
    #     most functions and spent the C++ matrix on 447 units when only 66 have a
    #     recovered vtable (2,853 cells, 6 installable).
    if deep and best and not _is_exact(best) and time.time() < deadline:
        holder = guard.check()
        if holder:
            return _claimed_result(module, name, unit, holder, unit_status,
                                   cluster, tu_ready, mid=True)
        try:
            import cpp_gen as CG  # noqa: PLC0415
            prof = CG.profile(unit)
        except Exception:  # noqa: BLE001 - no profile is not a failure
            prof = {}
        two_load = bool(prof.get("two_load") and prof.get("vtable_calls"))
        mangled = bool(prof.get("mangled"))
        extab = bool((prof.get("extab") or {}).get("present"))
        best_suffix = Path(best.get("src") or "").suffix.lower()
        wants_cpp = two_load or mangled or (extab and best_suffix != ".cp")
        if wants_cpp:
            modes = []
            if two_load:
                modes += ["virtual", "virtual_layout"]
            if mangled or (extab and best_suffix != ".cp"):
                modes += ["extern_c"]
            if not modes:
                modes = ["extern_c"]
            try:
                out = CG.matrix(unit, modes=modes, wave=wave,
                                compiler=best.get("compiler"),
                                flags=_flags(best.get("flags")), record=True,
                                # The ladder has a per-unit deadline; the batch does not.
                                repair_rounds=8)
            except Exception as exc:  # noqa: BLE001 - a failed matrix is data
                ledger.append({"stage": "cpp", "strategy": "error", "built": False,
                               "objective": [], "improved": False, "installable": False,
                               "verdict": f"{type(exc).__name__}: {exc}"[:300],
                               "cost_s": 0.0, "src_sha1": ""})
                out = {}
            for row in (out.get("rows") or []):
                if not row.get("built"):
                    continue
                digest = row.get("sha1") or ""
                if digest in tried:
                    continue
                tried.add(digest)
                improved = _better(row, best)
                if improved:
                    best = row
                    source_kind = f"cpp:{row.get('mode')}"
                _note("cpp", f"cpp:{row.get('mode')}", row, improved, digest,
                      cost=row.get("cost_s"))
                if _is_exact(best):
                    break

    # 1. Recipe discovery.  A wrong compiler is cheap to rule out; a wrong body is not.
    holder = guard.check()
    if holder:
        return _claimed_result(module, name, unit, holder, unit_status,
                               cluster, tu_ready, mid=True)
    recipe_candidates: list[str] = []
    if best and not _is_exact(best) and _structurally_near(best):
        row = resolved.get("row") or {}
        peers = peer_compilers(unit, module, int(row.get("text_size") or 0))
        ladder = compiler_ladder(best.get("effective_compiler") or best.get("compiler"),
                                 limit=compiler_budget)
        # Explicit caller list wins; then the peer units' installed compiler; then the family the
        # RETAIL OBJECT's own .comment stamp names; then the measured ladder. The stamp is the
        # only one of those that is evidence about the original build (defect #880).
        recipe_candidates = list(dict.fromkeys(
            (compiled or []) + peers + stamp_compilers(unit) + list(ladder)))
    for comp in recipe_candidates:
        if time.time() >= deadline:
            break
        if comp in (best.get("compiler"), best.get("effective_compiler")):
            continue
        try:
            row = _timed_measure(best["src"], comp, None)
        except Exception:  # noqa: BLE001
            continue
        improved = _better(row, best)
        if improved:
            best = row
        _note("recipe", comp, row, improved, best.get("src_sha1") or "")
        if _is_exact(best):
            break

    # 1b. Flags.  A wall that is an optimisation level (constant CSE across blocks) or an
    #     addressing mode (default SDA21 where retail is absolute) cannot be reached by any
    #     body edit; only the flag set moves it. Try the measured-best non-default sets on
    #     the winning compiler before spending anything on shape.
    if deep and best and not _is_exact(best) and _structurally_near(best):
        default_flags = " ".join(_flags(best.get("effective_flags") or best.get("flags")))
        for flagline in flag_ladder(default_flags, limit=flag_budget):
            if time.time() >= deadline or _is_exact(best):
                break
            flags_list = flagline.split()
            _FLAG_TRIED.add(flagline)
            try:
                row = _timed_measure(best["src"], best.get("effective_compiler")
                                     or best.get("compiler"), flags_list)
            except Exception:  # noqa: BLE001 - a flag the compiler rejects is data
                _memo_flag_failure(unit, best["src"],
                                   best.get("effective_compiler") or best.get("compiler"),
                                   flags_list)
                continue
            if not row.get("built"):
                _memo_flag_failure(unit, best["src"],
                                   best.get("effective_compiler") or best.get("compiler"),
                                   flags_list)
            improved = _better(row, best)
            if improved:
                best = row
            _note("flags", flagline, row, improved, best.get("src_sha1") or "")

    # 2. Source shape.  Registered levers only; no free-form rewriting.  Repeated in
    #    rounds: a winning edit is a new base, and the next round applies a different
    #    lever to it.  One pass stops as soon as the first edit lands, which is what
    #    made the pilot's shape stage improve only 11 of 728 trials.
    if deep and best and not _is_exact(best):
        round_no = 0
        while round_no < max(1, int(rounds)) and time.time() < deadline \
                and not _is_exact(best):
            round_no += 1
            holder = guard.check()
            if holder:
                return _claimed_result(module, name, unit, holder, unit_status,
                                       cluster, tu_ready, mid=True)
            before = objective(best)
            round_rows: list[dict] = []
            try:
                from handlers.permute import permute_spell, permute_run  # noqa: PLC0415
                comp = best.get("compiler") or best.get("effective_compiler")
                fl = _flags(best.get("flags") or best.get("effective_flags"))
                if round_no == 1 and _structurally_near(best):
                    spell = permute_spell(unit, best["src"], budget=spell_budget,
                                          jobs=jobs,
                                          compilers=[comp] if comp else None,
                                          flags_sets=[fl] if fl else None)
                    round_rows += spell.get("results") or []
                    compiles[0] += len(spell.get("results") or [])
                    best = _search_stage(unit, _variant_paths(spell, spell_budget),
                                         best, ledger, f"spell{round_no}", started,
                                         deadline, tried, compiles, comp, fl)
                if not _is_exact(best) and time.time() < deadline:
                    shape = permute_run(unit, best["src"], budget=shape_budget,
                                        jobs=jobs,
                                        compilers=[comp] if comp else None,
                                        flags_sets=[fl] if fl else None)
                    round_rows += shape.get("results") or []
                    compiles[0] += len(shape.get("results") or [])
                    best = _search_stage(unit, _variant_paths(shape, shape_budget),
                                         best, ledger, f"shape{round_no}", started,
                                         deadline, tried, compiles, comp, fl)
                # A+B: two winners with disjoint edits can be better than either.
                # Only for bodies a recombination can plausibly close: 3,361 trials
                # produced 20 improvements and no exact in 7 days, at 21k CPU-s.
                if (not _is_exact(best) and _structurally_near(best)
                        and time.time() < deadline):
                    best, holder = _recombine_round(
                        unit, module, name, wave, best, round_rows, ledger, tried,
                        compiles, comp, fl, deadline, guard, note_fn=_note)
                    if holder:
                        return _claimed_result(module, name, unit, holder, unit_status,
                                               cluster, tu_ready, mid=True)
            except Exception as exc:  # noqa: BLE001 - a search failure is data
                ledger.append({"stage": f"shape{round_no}", "strategy": "error",
                               "built": False, "objective": [], "improved": False,
                               "installable": False,
                               "verdict": f"{type(exc).__name__}: {exc}"[:300],
                               "cost_s": 0.0, "src_sha1": ""})
                break
            if objective(best) <= before:
                break  # the round paid for nothing; another will not either

    # 3. Packaging: the fixer chain is gated and refuses unless it reproduces retail.
    holder = guard.check()
    if holder:
        return _claimed_result(module, name, unit, holder, unit_status,
                               cluster, tu_ready, mid=True)
    post = ""
    if best and not _is_exact(best) and not post_allowed(best):
        ledger.append({"stage": "post", "strategy": "skipped-far", "built": True,
                       "objective": list(objective(best)), "improved": False,
                       "installable": False, "cost_s": 0.0,
                       "verdict": (f"{best.get('residual_blocks')} residual blocks > "
                                   f"{POST_MAX_RESIDUAL_BLOCKS}; a post fixer cannot close "
                                   f"this and the budget belongs to lift/acquire")[:300],
                       "src_sha1": _sha(Path(best["src"]).read_text(errors="replace"))})
    elif best and not _is_exact(best) and time.time() < deadline:
        # The fixer chain does real work (plan + run + re-measure) but every `post` row
        # used to be written with cost_s=0.0, so post-stage yield had no cost and the
        # ladder could not see how expensive a repair is.  Time the whole block and
        # attribute it to the one post row, so `stage-cost` is honest.
        post_t0 = time.time()
        try:
            from handlers.protofast import FIXERS, post_chain, post_plan  # noqa: PLC0415
            plan = post_plan(unit, src=best["src"], compiler=best.get("compiler"),
                             flags=_flags(best.get("flags")))
            # Spend the FIRST chain on what has actually closed units of this wall, then on
            # the residual's own plan. The measured priors were only used as advice text
            # before, so every wave re-tried the plan's order and none of the ledger's
            # evidence reached the fixer run.
            prior_fixers = [f for f in ((priors or {}).get("by_unit", {}).get(unit) or {})
                            .get("fixers", []) if f in FIXERS]
            plan_fixers = [f for f in (plan.get("planned_fixers") or []) if f in FIXERS]
            fixers = prior_fixers + [f for f in plan_fixers if f not in prior_fixers]
            if fixers:
                chain = post_chain(unit, best["src"], fixes=fixers,
                                   compiler=best.get("compiler"),
                                   flags=_flags(best.get("flags")))
                if chain.get("after_ok"):
                    post = chain.get("command") or ""
                    # Re-measure the PACKAGED object: the chain's verdict is the
                    # install proof, but the tuple (and the body we hand over) must
                    # describe the object that will be installed, not the raw body.
                    packaged = _timed_measure(best["src"], best.get("compiler"),
                                              best.get("flags"), post)
                    # The packaged row is what an install would produce, so only ITS verdict
                    # may be called installable. This used to force installable=True whenever
                    # the chain reported after_ok, even when the re-measure disagreed: a false
                    # green that `--land` would then submit.
                    best = packaged
                    best["post"] = post
                    packaged_exact = _is_exact(packaged)
                    ledger.append({"stage": "post", "strategy": "+".join(fixers),
                                   "built": True, "objective": list(objective(best)),
                                   "improved": True, "installable": packaged_exact,
                                   "verdict": ("install verdict after chain" if packaged_exact
                                               else "; ".join(
                                                   (packaged.get("not_installable") or
                                                    ["packaged object is not exact"])[:2])),
                                   "cost_s": round(time.time() - post_t0, 2),
                                   "src_sha1": _sha(Path(best["src"]).read_text(errors="replace"))})
                else:
                    ledger.append({"stage": "post", "strategy": "+".join(fixers),
                                   "built": True,
                                   "objective": [chain.get("after_size_equal"),
                                                 None, chain.get("after_seq_exact"),
                                                 chain.get("after_folded_exact")],
                                   "improved": False, "installable": False,
                                   "verdict": (chain.get("first_blocking_reason") or {}).get(
                                       "reason", "chain did not reach the install verdict")[:300],
                                   "cost_s": round(time.time() - post_t0, 2),
                                   "src_sha1": _sha(Path(best["src"]).read_text(errors="replace"))})
        except Exception as exc:  # noqa: BLE001
            ledger.append({"stage": "post", "strategy": "error", "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300], "cost_s": 0.0,
                           "src_sha1": ""})

    # 4. Classify the remaining residual so the hand-off names the next lever.
    holder = guard.check()
    if holder:
        return _claimed_result(module, name, unit, holder, unit_status,
                               cluster, tu_ready, mid=True)
    residual = {}
    if best and not _is_exact(best):
        residual = _residual(unit, best["src"], best.get("compiler"),
                             best.get("flags"), best.get("post") or post)
    classes = residual.get("classes") or {}
    residual_class = ", ".join(sorted(classes, key=lambda k: -int(classes.get(k) or 0))) \
        if isinstance(classes, dict) else str(classes)
    needs_new = "new-class" in json.dumps(residual)
    # The TU profile is the factory's job (one GROUP BY per wave): a per-unit query of
    # a 4804-member cluster would dominate the ladder.  `apply_tu_profile` rewrites the
    # needs-tu rows once the wave is complete.
    ready = tu_ready if tu_ready is not None else (
        {} if unit_status == "needs-tu" or not cluster else tu_readiness(cluster, wave))

    if _is_exact(best):
        next_lever = "none (installable)"
    elif unit_status == "needs-tu":
        # A per-member body cannot be installed; the unit closes when the whole TU does.
        if ready.get("members"):
            open_n = ready.get("open", ready["members"] - ready.get("ready", 0))
            next_lever = (f"TU complete ({ready.get('ready')}/{ready['members']}): assemble "
                          f"with w_tujoin_asm --cluster {cluster}" if open_n == 0 else
                          f"TU {cluster}: {ready.get('ready')}/{ready['members']} members "
                          f"exact, {open_n} to go")
        else:
            next_lever = (f"TU join: read cluster readiness from the wave report "
                          f"({cluster})" if cluster
                          else "no TU cluster row: run w_tujoin_plan")
    elif classes:
        first = max(classes, key=lambda k: int(classes.get(k) or 0))
        next_lever = RESIDUAL_LEVER.get(first, f"inspect {first}")
        # The measured priors beat the static map: name the wall and the fixers that
        # actually closed units of that class, skipping any that regressed.
        prior = (priors or {}).get("by_unit", {}).get(unit) or {}
        if prior.get("fixers"):
            next_lever = (f"{next_lever} | wall {prior.get('wall')}: "
                          f"{', '.join(prior['fixers'][:3])}")
    elif best and not best.get("built"):
        next_lever = "repair compile diagnostics"
    elif best and best.get("asm_block"):
        next_lever = ("asm transcription is not installable: write the real C body "
                      "(the transcription only proves the section layout)")
    elif best and best.get("size_equal") and (best.get("seq_exact") or 0) >= 99.99:
        next_lever = "packaging: run unit_sections; try data_split / local_sym_alias"
    else:
        next_lever = (_next_lever_from_reasons(best or {})
                      or "inspect residual with word_repair_propose")

    blocker = _blocker(best or {}, unit_status) if best else "lift"
    if _is_exact(best):
        blocker = ""

    return {
        "unit": unit, "module": module, "name": name, "unit_status": unit_status,
        "built": bool(best and best.get("built")),
        "best": best, "ledger": ledger,
        "cost_s": round(time.time() - started, 2), "compiles": compiles[0],
        "source_kind": source_kind, "residual": residual,
        "residual_class": residual_class, "blocker": blocker,
        "next_lever": next_lever, "tu_cluster": cluster, "tu_ready": ready,
        "needs_new_fixer": bool(needs_new),
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("--wave", default="probe")
    ap.add_argument("--budget-seconds", type=float, default=300)
    ap.add_argument("--shape-budget", type=int, default=32)
    ap.add_argument("--spell-budget", type=int, default=16)
    ap.add_argument("--shallow", action="store_true")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--lane", default="",
                    help="your own lane name: your OWN live claims are searchable")
    ap.add_argument("--allow-claimed", action="store_true",
                    help="ignore every lane's claim (the factory's lane-scoped pass)")
    a = ap.parse_args(argv)
    if a.self_test:
        # The objective is the one thing every consumer depends on: a body that is
        # size-equal and bag-equal must outrank a higher positional-pct body, and a
        # sequence improvement must outrank a positional regression.
        a_row = {"size_equal": 1, "multiset_equal": 1, "seq_exact": 60.0}
        b_row = {"size_equal": 0, "multiset_equal": 0, "seq_exact": 99.0,
                 "positional_pct": 99.0}
        assert _better(a_row, b_row) and not _better(b_row, a_row)
        c_row = {"size_equal": 1, "multiset_equal": 0, "seq_exact": 70.0}
        d_row = {"size_equal": 1, "multiset_equal": 1, "seq_exact": 60.0}
        assert _better(d_row, c_row)
        e_row = {"size_equal": 1, "multiset_equal": 1, "seq_exact": 71.0}
        assert _better(e_row, d_row)
        # A 100 % asm transcription must never displace a real body.
        trans = {"size_equal": 1, "multiset_equal": 1, "seq_exact": 100.0,
                 "asm_block": True}
        real = {"size_equal": 1, "multiset_equal": 1, "seq_exact": 60.0}
        assert _better(real, trans) and not _better(trans, real)
        assert not _is_exact(trans) and not _is_exact({"installable": 1, "asm_block": True})
        assert _is_exact({"installable": 1, "asm_block": False})
        assert objective({"seq_exact": None})[2] == -1.0
        # The mid-search claim guard: a live lease must be seen, a released one must clear.
        # A matched unit is used so this cannot steal work from a running sweep.
        con = db.connect()
        try:
            row = con.execute("SELECT module, name FROM unit WHERE status='matched' "
                              "LIMIT 1").fetchone()
            if row:
                u = f"{row[0]}:{row[1]}"
                now = time.time()
                try:
                    con.execute(
                        "INSERT OR REPLACE INTO lane_claim(unit, lane, ts, ttl, expires_at, "
                        "beat, token, fence) VALUES (?,?,?,?,?,?,?,?)",
                        (u, "__selftest__", now, 30, now + 30, now, "selftest", 0))
                    con.commit()
                    g = _ClaimGuard(u, ttl=0)
                    assert g.check() == "__selftest__", "claim guard missed a live lease"
                    con.execute("DELETE FROM lane_claim WHERE unit=? AND lane='__selftest__'",
                                (u,))
                    con.commit()
                    assert g.check() == "", "claim guard kept a released lease"
                    assert _ClaimGuard(u, enabled=False, ttl=0).check() == ""
                finally:
                    con.execute("DELETE FROM lane_claim WHERE unit=? AND lane='__selftest__'",
                                (u,))
                    con.commit()
        finally:
            con.close()
        print(json.dumps({"self_test": "ok", "objective_fields": list(OBJECTIVE_FIELDS)}))
        return 0
    if not a.unit:
        ap.error("unit is required (or pass --self-test)")
    try:
        out = run_unit(a.unit, wave=a.wave, budget_s=a.budget_seconds,
                       shape_budget=a.shape_budget, spell_budget=a.spell_budget,
                       deep=not a.shallow, jobs=a.jobs,
                       allow_claimed=a.allow_claimed, own_lane=a.lane)
    except Exception:  # noqa: BLE001 - a crash is a result, not a stack trace to the user
        out = {"unit": a.unit, "error": traceback.format_exc()[-2000:]}
    print(json.dumps(out, indent=1, default=str))
    return 0 if out.get("built") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
