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
import re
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
import word_fix_index as WORD_INDEX  # noqa: E402
from paths import resolve_unit  # noqa: E402

CAND = ROOT / "scratch" / "cand"

# The order is the project's measured priority: an equal-size body first, then an
# identical instruction bag, then sequence alignment.  Positional pct never ranks.
# The fifth term, `residual_blocks`, is the only one NEGATED in the tuple (fewer blocks
# is better) and is the tiebreak for bodies that score identically on the first four.
OBJECTIVE_FIELDS = ("size_equal", "multiset_equal", "seq_exact", "folded_exact",
                    "-residual_blocks", "-section_gap")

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
    # `displacement` and `semantic` are the TWO most common residuals of a whole-corpus
    # sweep (104 of 133 units in full_sweep4 were `text`; every near-exact one read
    # `displacement`), and neither had an entry - so the next_lever for the dominant blocker
    # was the dead end "inspect displacement" no matter what the ledger had measured. These
    # are the rungs that actually move a displacement or a same-shape operand.
    "displacement": "indexed_disp / slot_perm / frame_shift / addr_form_pre / base_mat / "
                    "reloc_placement",
    "semantic": "insdel_word / addr_form_pre / base_mat / reg_copy / branch_flip",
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
    # `-use_lmw_stmw off` WITHOUT `-func_align 8`: this is the recipe that closed
    # mbg0:fn_19_4148 (a retail prologue that calls `bl _savegpr_23` instead of `stmw`) and the
    # two open _savegpr triples (26,268 B) have NO other candidate. Both alignments are
    # canonical sets; the unaligned pair was missing for the whole project.
    "-O4,p -sdata 0 -sdata2 0 -use_lmw_stmw off",
    "-O4,s -sdata 0 -sdata2 0 -use_lmw_stmw off",
    "-O4,p -sdata 0 -sdata2 0 -use_lmw_stmw off -func_align 8",
    "-O4,p -sdata 0 -sdata2 0 -opt nocse",
    "-O4,p -sdata 0 -sdata2 0 -opt nocse,nopropagation",
    "-O4,s -sdata 0 -sdata2 0 -opt nocse -use_lmw_stmw off -func_align 8",
    # Some C++ units own no .extab/.extabindex at all; the default retry adds them and the
    # object can then never install (measured on m4, lane53). This is a legitimate project
    # recipe, so the ladder may choose it.
    "-O4,p -Cpp_exceptions off",
    "-O4,p -Cpp_exceptions on",
    # `-opt noschedule` removes MWCC's double return-value staging at a call
    # (`bl; mr r0,r3; ...; mr rD,r0` -> `bl; mr rD,r3`), a 1-2 word surplus that no fixer
    # owns and that leaves a body multiset-unequal so reg_split cannot run. Measured:
    # main:fn_801D8404 closed 152/152 with it after every source spelling failed.
    "-O4,p -opt noschedule",
    # `-opt noloopinvariants` stops MWCC hoisting a global's ADDRESS out of a loop, which is
    # what retail does when it re-materialises `lis/addi` per iteration. Measured on
    # main:auto_fn_800EA548: with it, neither &lbl_8025AFE0 nor &lbl_80215100 is hoisted and the
    # unit moved 60.92/82.76 -> 67.44/89.53 folded with the multiset equal at 86/86.
    "-O4,p -opt noloopinvariants",
    "-O4,p -sdata 0 -sdata2 0 -opt noloopinvariants",
    # `-opt nopropagation` on its own (not bundled with nocse) restores retail's
    # MATERIALISED `lis rX,sym@ha; addi rY,rX,sym@l` where MWCC folds the ADDR16_LO into the
    # load. It is exactly one word per site, so a body short by the number of rodata-address
    # sites closes with no source edit: 104 of 105 units in one slice carried the shape, and
    # it removed the extra callee-saved register on m2:fn_6_6918 (12,348 B).
    "-O4,p -opt nopropagation",
    "-O4,p -sdata 0 -sdata2 0 -opt nopropagation",
]

_COMPILER_RATES: dict[str, tuple[int, int]] | None = None
#: DEFECT #1609: a full-table GROUP BY over body_measure (1.2M rows, no compiler index)
#: costs 25-58 s per forkserver worker.  Cache the result in a small table, refreshed at
#: most once per TTL; the ranking is an aggregate over a million measurements and does not
#: change materially inside six hours.  SFA_COMPILER_RATE_TTL=0 restores the old behaviour.
_COMPILER_RATE_TTL = float(os.environ.get("SFA_COMPILER_RATE_TTL", "21600"))
_COMPILER_RATE_TABLE = "compiler_rate_cache"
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


def dictated_compilers(unit: str) -> list[str]:
    """Compilers a residual CLASS is measured to close with, ahead of the stamp family.

    The stamp census says gc-1.x for ~every retail object, so `stamp_compilers()` leads the
    ladder with 1.x on every unit. That is right for the codegen *family* but wrong as a
    per-class prior: an extab body closes at GC/3.0a3 as often as anywhere else, and three of
    six closes in one extab wave were 3.0a3-ONLY (dynamic `stwux` frames, small sub-table
    index code where 2.6 stalls near 80 % seq). Without this the factory never tries the
    compiler that lands the class, however long it runs.
    """
    try:
        if _owns_extab(None, unit):
            return ["GC/2.6", "GC/3.0a3"]
    except Exception:  # noqa: BLE001 - a dictation is a hint, never a blocker
        return []
    return []


#: Source transforms measured to close a residual CLASS. The class comes from the unit's
#: open-queue blocker and its dominant finding class, not from a guess: each entry below
#: names the wave that closed units of that class with that rewrite.
_CLASS_TRANSFORMS: dict[str, list[str]] = {
    # extab wave G/H: the clrlwi/subfic/stwux frame is a 16-byte local, retail's `b +8` sits
    # over a dead store, a u8* base costs a callee-saved GPR, and retail keeps fmuls+fmadds
    # where the body fuses one fmsubs.
    # `text` is the LARGEST class (708 units / 861 KB) and it had no entry, so a text unit got
    # zero class levers: only the generic sweep, which sorts a never-priced lever behind every
    # historic one. These are the shape-agnostic rewrites - each is a no-op when it does not
    # apply, and each closed a unit in the last three waves.
    "text": ["transform:extern_c_proto", "transform:bitor_swap",
             "transform:negated_le_compare", "transform:m2c_placeholder_unwrap",
             "transform:decl_permute",
             "transform:plain_f32_cast",
             "transform:m2c_bitwise_f32_identity", "transform:negated_sum",
             "transform:split_base_pointer", "transform:aligned16_local",
             "transform:fp_assoc", "transform:global_direct",
             "transform:dual_index", "transform:counted_removal"],
    "extab": ["transform:aligned16_local", "transform:dead_store_guard",
              "transform:global_direct", "transform:fp_assoc",
              "transform:negated_sum", "transform:plain_f32_cast",
              "transform:decl_permute"],
    # jumptable wave 5/6: the table base in the prologue, the indexed (X-form) store, the
    # unscaled byte add, a padded element struct (the stride), and a flat counted loop.
    "jumptable": ["transform:global_base_first", "transform:index_loop",
                  "transform:byte_ptr", "transform:call_arity", "transform:flat_loop",
                  "transform:struct_pad", "transform:dual_index",
                  "transform:counted_removal"],
    # an address-taken scalar block is one array in the original source.
    "register": ["transform:escaping_array", "transform:aligned16_local"],
    "prologue": ["transform:aligned16_local", "transform:struct_pad"],
    # the two comparison/branch spellings that pay one word.
    "branch": ["transform:assign_in_null_test",
               "transform:early_return_guard_ordered_float",
               "transform:negated_le_compare"],
    # save-set / LICM-hoisted stack bases: the live ranges are over-extended, not the code.
    # split_base_pointer re-declares a base pointer inside the block that re-uses it (two
    # address trees for one array), which is what gives the callee-saved home back.
    "operand": ["transform:index_scale", "transform:global_direct",
                "transform:split_base_pointer"],
    # declaration order is a colouring AND a frame-offset lever (24 permutations moved a
    # closed unit from seq 69.78 to 97.25), so it belongs to every class that has one.
    "save-set": ["transform:split_base_pointer", "transform:restrict_alias",
                 "transform:decl_permute"],
    "fold": ["transform:fp_assoc", "transform:index_scale", "transform:negated_sum",
             "transform:plain_f32_cast", "transform:m2c_bitwise_f32_identity",
             "transform:bitor_swap"],
    "missing-word": ["transform:assign_in_null_test",
                     "transform:early_return_guard_ordered_float",
                     "transform:negated_le_compare"],
    "extra-word": ["transform:call_arity", "transform:global_direct"],
}


_CLASS_KEYS_ERROR: str = ""


def class_transforms(unit: str) -> list[str]:
    """Transforms the unit's own residual CLASS has been measured to close with.

    Two evidence sources, both already in the database: `queue.blocker` (what the unit is
    parked on) and `finding_unit.klass` (what its residual actually is). Extab ownership from
    `cpp_unit` also selects the extab set, because that class is defined by the retail
    sections rather than by a label.
    """
    out: list[str] = []
    keys: list[str] = []
    module, _, name = unit.partition(":")
    try:
        con = db.connect()
        try:
            # `queue` has no `status` and no `ts` column: the old query was
            # "SELECT blocker FROM queue ... AND status<>'matched' ORDER BY ts DESC", which
            # raised OperationalError EVERY time, and the blanket except below swallowed it -
            # so `class_transforms` never returned a single queue-derived key and only the
            # extab ownership test ever contributed. Every text/jumptable/pool unit has been
            # searched with ZERO class levers since this function was written.
            row = con.execute("SELECT blocker FROM queue WHERE module=? AND unit=? LIMIT 1",
                              (module, name)).fetchone()
            if row and row[0]:
                keys.append(str(row[0]).strip().lower())
            for kls, n in con.execute(
                    "SELECT klass, COUNT(*) n FROM finding_unit WHERE module=? AND unit=? "
                    "AND klass<>'' GROUP BY klass ORDER BY n DESC LIMIT 2", (module, name)):
                keys.append(str(kls).strip().lower())
        finally:
            con.close()
    except Exception as exc:  # noqa: BLE001 - no evidence is not a failure, but say so
        global _CLASS_KEYS_ERROR
        _CLASS_KEYS_ERROR = f"{type(exc).__name__}: {exc}"
    if _owns_extab(None, unit):
        keys.append("extab")
    for key in keys:
        for lever in _CLASS_TRANSFORMS.get(key, []):
            if lever not in out:
                out.append(lever)
    return out


def _load_compiler_rates() -> dict[str, tuple[int, int]]:
    """Read compiler exact-rates from the small persisted cache, refreshing once per TTL.

    DEFECT #1609: the original code ran a full-table GROUP BY over body_measure (1.2M rows,
    no index on compiler) in every forkserver worker - 24.9 s standalone, 58.4 s under live
    factory contention - for a table that changes a few rows an hour.  The cache is a small
    table in the same DB; a failed write is harmless, the freshly computed rates are still
    returned.  Set SFA_COMPILER_RATE_TTL=0 to force the old scan every call.
    """
    now = time.time()
    if _COMPILER_RATE_TTL > 0:
        try:
            con = advisory_connect()
            try:
                con.execute(
                    f"CREATE TABLE IF NOT EXISTS {_COMPILER_RATE_TABLE} "
                    "(compiler TEXT PRIMARY KEY, tries INTEGER, exact INTEGER, ts REAL)")
                row = con.execute(
                    f"SELECT MAX(ts) FROM {_COMPILER_RATE_TABLE}").fetchone()
                if row and row[0] and now - float(row[0]) < _COMPILER_RATE_TTL:
                    rates = {(r[0] or ""): (int(r[1] or 0), int(r[2] or 0))
                             for r in con.execute(
                                 f"SELECT compiler, tries, exact FROM {_COMPILER_RATE_TABLE}")}
                    if rates:
                        return rates
            finally:
                con.close()
        except Exception:  # noqa: BLE001 - cache is an optimisation, never a verdict
            pass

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
        return {}

    if _COMPILER_RATE_TTL > 0:
        try:
            con = advisory_connect()
            try:
                con.execute(f"DELETE FROM {_COMPILER_RATE_TABLE}")
                con.executemany(
                    f"INSERT INTO {_COMPILER_RATE_TABLE}(compiler,tries,exact,ts) "
                    "VALUES (?,?,?,?)",
                    [(c, t, e, now) for c, (t, e) in rates.items()])
                con.commit()
            finally:
                con.close()
        except Exception:  # noqa: BLE001 - a cache write must never fail a search
            pass
    return rates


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
        _COMPILER_RATES = _load_compiler_rates()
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


def _owns_extab(con: sqlite3.Connection | None, unit: str | None) -> bool:
    """Does this unit's retail split object own `.extab`/`.extabindex`?

    Evidence, not a guess: `tools/extab_scan.py` already decided it per unit and stored the
    answer in `cpp_unit`. A candidate compiled without `-Cpp_exceptions on` cannot emit those
    two sections, so such a unit can never be ok however good the body is - and 374 already
    installed units prove the class closes with the flag on (they were ALL installed with it
    in `unit_flags`). Missing evidence returns False so the ladder is unchanged.
    """
    if not unit or ":" not in unit:
        return False
    module, name = unit.split(":", 1)
    own = con is None
    try:
        if own:
            con = db.connect()
        row = con.execute("SELECT extab FROM cpp_unit WHERE module=? AND unit=?",
                          (module, name)).fetchone()
        return bool(row and row[0])
    except Exception:  # noqa: BLE001 - a missing census must not break the ladder
        return False
    finally:
        if own and con is not None:
            con.close()


_SAVEGPR_CACHE: dict[str, bool] = {}


def _uses_savegpr(unit: str | None) -> bool:
    """True when the unit's retail object calls `bl _savegpr_N` (a helper-saved prologue).

    Read from the retail object's relocations rather than guessed: the six open units that
    match are exactly the ones whose ladder needs `-use_lmw_stmw off`, and the flag set that
    closes them is not the highest-rate one on any other unit.
    """
    if not unit or ":" not in unit:
        return False
    if unit in _SAVEGPR_CACHE:
        return _SAVEGPR_CACHE[unit]
    answer = False
    try:
        import subprocess  # noqa: PLC0415
        import match as _M  # noqa: PLC0415
        module, _, name = unit.partition(":")
        obj = _M.unit_paths(module, name)["retail"]
        if obj.is_file():
            out = subprocess.run([str(Path(__file__).resolve().parents[1] /
                                      "build/tools/binutils/powerpc-eabi-objdump"),
                                  "-r", str(obj)], capture_output=True, text=True,
                                 timeout=30).stdout
            answer = "_savegpr" in out
    except Exception:  # noqa: BLE001 - a missing object is not a savegpr unit
        answer = False
    _SAVEGPR_CACHE[unit] = answer
    return answer


def normalise_flags(line: str) -> str:
    """Drop repeated identical flag groups from a ladder line.

    MEASURED on wave factory40b (2026-11-17): main:fn_801D919C closed at
    `-O4,s -Cpp_exceptions off -opt nopropagation -sdata 0 -sdata2 0 ... -fp_contract off`
    with `-sdata 0 -sdata2 0` repeated ELEVEN times.  The repetition is harmless to mwcc but
    it is not harmless to the ledger: every `measure` cell is keyed on the exact flags string,
    so N copies of the same set are N cells, N compiles and N rate rows for one recipe.  The
    ladder appends a fragment to the current winner each rung, so the duplicates accumulate.
    Only EXACT repeats are removed (`-opt` still keeps two different values), so the recipe
    semantics are unchanged.
    """
    toks = str(line or "").split()
    out: list[str] = []
    seen: set[tuple] = set()
    i = 0
    while i < len(toks):
        if i + 1 < len(toks) and toks[i].startswith("-") and not toks[i + 1].startswith("-"):
            key = (toks[i].lower(), toks[i + 1].lower())
            i += 2
            if key in seen:
                continue
            seen.add(key)
            out.extend(toks[i - 2:i])
            continue
        key = (toks[i].lower(),)
        if key in seen:
            i += 1
            continue
        seen.add(key)
        out.append(toks[i])
        i += 1
    return " ".join(out)


def flag_ladder(default: str = "", limit: int = 5,
                con: sqlite3.Connection | None = None,
                unit: str | None = None) -> list[str]:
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
    default = normalise_flags(" ".join(_flags(default) or []))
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
    canonical = [f for f in (normalise_flags(x) for x in CANONICAL_FLAGSETS) if f != default]
    known = set(canonical)
    extra = [f for f in (normalise_flags(x) for x in registered) if f != default and f not in known]
    order = {f: i for i, f in enumerate(CANONICAL_FLAGSETS)}
    extra_pos = {f: i for i, f in enumerate(extra)}
    # At most two first looks per ladder.  Boosting every unmeasured contribution would
    # crowd out the measured canonical sets; boosting none would never measure a new row.
    boost = [f for f in extra
             if rates.get(f, (0, 0))[0] == 0 and f not in _FLAG_TRIED][:2]

    # An extab unit is not a rate question: without `-Cpp_exceptions on` its object is
    # missing two whole sections, so every lower rung is a guaranteed miss. The ladder is
    # ordered by cross-unit exact rate, which buries this rung (few units need it), so the
    # flag budget could expire before the only rung that can work was ever tried. Promote
    # every exception-enabled set to the front for these units; ordering only, nothing is
    # invented.
    # A retail prologue that calls `bl _savegpr_N` is a FLAG question, not a rate question:
    # `-use_lmw_stmw off` is what makes MWCC emit the helper calls. The ladder is ordered by
    # cross-unit exact rate, where those sets sit mid-pack, so for these units they are
    # promoted exactly like the exception sets below - ordering only, nothing invented.
    savegpr_first: set[str] = set()
    if _uses_savegpr(unit):
        savegpr_first = {f for f in canonical + extra if "use_lmw_stmw off" in f}
    extab_first: set[str] = set()
    if _owns_extab(None, unit):
        extab_first = {f for f in canonical + extra if "Cpp_exceptions on" in f}

    def _key(flags: str) -> tuple:
        tries, exact = rates.get(flags, (0, 0))
        rate = 1.0 if flags in boost else (exact + 1) / (tries + 40)
        if flags in savegpr_first:
            # rank above everything except an extab-first set on an extab unit
            return (2 if extab_first else 0, -1.0 - rate,
                    order.get(flags, len(order) + extra_pos.get(flags, 0)))
        if flags in extab_first:
            # Preserve the measured order WITHIN the exception-enabled sets.
            return (0, -rate, order.get(flags, len(order) + extra_pos.get(flags, 0)))
        return (1 if extab_first else 0, -rate,
                order.get(flags, len(order) + extra_pos.get(flags, 0)))

    return sorted(canonical + extra, key=_key)[:max(0, int(limit))]


_CXX_MARKERS = ("class ", "template<", "virtual ", "namespace ", "::")


def body_text_suffix(text: str) -> tuple[str, str]:
    """(text, suffix) for a stored body, choosing the C spelling when only a linkage wrapper
    makes it look like C++.

    A multi-function unit body lifted by m2c often carries ONE `extern "C"` on one function.
    Materialising the file as `.cp` to satisfy that wrapper makes the compiler MANGLl every
    other function's symbol, so `unit_sections` reports "replaces its split object but does
    not define fn_X, fn_Y, ..." while the .text is byte-exact.  Measured on
    main:auto_03_801147AC_text (8 functions, 620 B): the `.cp` compile defined none of the
    four global symbols; stripping the wrapper and compiling as C defined all eight with no
    extra/missing symbols.  Bodies that use real C++ (class, template, virtual, namespace)
    keep the `.cp` spelling.
    """
    if text and 'extern "C"' in text:
        if 'extern "C" {' in text:
            # A linkage BLOCK cannot be stripped: `{ ... }` at file scope is not C.
            return text, ".cp"
        stripped = text.replace('extern "C"', "")
        if not any(m in stripped for m in _CXX_MARKERS):
            return stripped, ".c"
    if text and any(m in text for m in ('extern "C"', "class ", "template<")):
        return text, ".cp"
    return text, ".c"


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


def _safe_text(path) -> str:
    """The body's text, or "" - a variant source that vanished is not an error."""
    try:
        return Path(str(path or "")).read_text(errors="replace") if path else ""
    except OSError:
        return ""


def objective(row: dict) -> tuple:
    """The progress tuple.  Never substitute positional pct for this.

    `residual_blocks` is the last term, and it is the only distance measure in the
    tuple that is not a percentage: two bodies can tie on size/bag/seq/folded and
    differ by 3 vs 40 blocks, and the body with FEWER blocks is the one a fixer can
    still close.  Before this the tie was broken by measurement order, so the post
    stage could be handed the worse of two equal-scoring bodies.  `body_sweep._rank`
    has always ranked on blocks; this is the same key, in dot-product form (higher
    is better, so blocks are negated).  A body with no block count ranks last
    rather than winning by omission - the same `10**6` sentinel body_sweep uses.
    """
    blocks = row.get("residual_blocks")
    section_gap = row.get("section_gap")
    return (
        1 if row.get("size_equal") else 0,
        1 if row.get("multiset_equal") else 0,
        round(_float(row.get("seq_exact"), -1.0), 4),
        round(_float(row.get("folded_exact"), -1.0), 4),
        -(blocks if blocks is not None else 10 ** 6),
        -(section_gap if section_gap is not None else 0),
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


def _dominant_key(row: dict | None) -> tuple:
    """Objective fields that rank BEFORE seq_exact: admissibility, size, bag.

    DEFECT #1848 (auto156_065157): a 15-point seq gap used to promote a non-size-equal
    body over a size-equal one.  Sequence is a tiebreaker, not a reason to discard
    byte-count equality.  Anchor decisions must compare these dominant fields first.
    """
    row = row or {}
    return (_admissible(row),
            1 if row.get("size_equal") else 0,
            1 if row.get("multiset_equal") else 0)


def _objective_dominates(row: dict | None, other: dict | None) -> bool:
    """True when `row` wins on every field that outranks seq_exact."""
    return _dominant_key(row) > _dominant_key(other)


def _should_promote_seq_anchor(obj_row: dict | None, seq_row: dict | None) -> bool:
    """Promote a high-seq body only if it is ALSO better by the real objective.

    A raw sequence gap cannot justify replacing a size-equal body with a
    non-size-equal one: auto156_065157 did exactly that on 16 cells and every one
    was a net loss in pass_progress.  The 15-point gap is retained so a rounding-level
    seq lift still does not move the search base.
    """
    if not obj_row or not seq_row or _is_exact(obj_row):
        return False
    try:
        gap = (float(seq_row.get("seq_exact") or -1.0)
               - float(obj_row.get("seq_exact") or -1.0))
    except (TypeError, ValueError):
        return False
    return gap >= 15.0 and _better(seq_row, obj_row)


def close_memo_required(improved: bool, objective_gain: bool, is_exact: bool) -> bool:
    """A close cell goes into the failure memo when it cannot move the objective.

    `_better` also ranks admissibility, so a reverify can be `improved` while the
    progress tuple is unchanged.  auto133 repeated exactly such a cell in four
    consecutive waves because the old rule only memoized `not improved`.
    """
    return (not improved or not objective_gain) and not is_exact


def source_wall_reason(row: dict) -> str:
    """The reason a text-exact body still needs a SOURCE edit, tagged or not.

    DEFECT #1786 (auto149_151754): unit_sections.py:540-550 adds the SOURCE/DOWNSTREAM tags
    ONLY when `.text` is not byte-exact, so a body whose `.text` IS byte-exact returns its
    section reasons UNTAGGED.  Both forms name work no fixer chain can do.
    """
    reasons = [str(x) for x in (row.get("not_installable") or [])]
    tagged = next((x for x in reasons if "SOURCE: needs a source change" in x), "")
    if tagged:
        return tagged
    return next((x for x in reasons
                 if "not in retail" in x or "extra section(s)" in x), "")


def terminal_section_wall(row: dict) -> bool:
    """True when a text-exact body still emits a section retail does not have.

    MEASURED 2026-11-24, auto149_151754: main:auto_fn_80039250_text (100/100,
    '.sbss: candidate 64 B, not in retail; extra section(s) [.sbss]') burned 29 tries /
    65.4 CPU-s and main:auto_fn_8004227C_text ('.sbss2: candidate 8 B, not in retail')
    29 tries / 27.8 CPU-s, with zero installs.  A fixer chain cannot delete an emitted
    section from a body whose text already matches retail; only a source edit can.  A
    DOWNSTREAM-tagged reason is excluded: it is explicitly resolvable by finishing .text
    and must keep the packaging lever.
    """
    if not (row.get("size_equal") and float(row.get("seq_exact") or 0) >= 99.99):
        return False
    return any(("not in retail" in str(x) or "extra section(s)" in str(x))
               and "DOWNSTREAM:" not in str(x)
               for x in (row.get("not_installable") or []))


def source_only_packaging_block(row: dict) -> bool:
    """True when unit_sections says a text-exact body needs a SOURCE change.

    MEASURED 2026-11-24, wave auto147_105329: 12 close trials / 356.7 CPU-s / 0 installs
    went to two text-exact units.  main:__init_data's verdict was
    '.init: candidate 168 B, retail 192 B  [SOURCE: needs a source change whatever .text
    does]'.  A post chain cannot change a section's byte count or add source, so no amount
    of fixer registration reopens that cell.  DEFECT #1786: the same verdict is emitted
    UNTAGGED when .text is byte-exact, so an extra/missing section on a 100/100 body now
    qualifies structurally too; a DOWNSTREAM-tagged reason keeps the packaging lever.
    """
    if not (row.get("size_equal") and float(row.get("seq_exact") or 0) >= 99.99):
        return False
    if any("SOURCE: needs a source change" in str(x)
           for x in (row.get("not_installable") or [])):
        return True
    # DEFECT #1786: unit_sections.py:540-550 tags reasons ONLY when .text is not
    # byte-exact, so a 100/100 body's section reasons come back untagged.  An extra or
    # missing section on a text-exact body is just as terminal as a tagged one.
    return terminal_section_wall(row)


def source_section_ladder_block(row: dict) -> bool:
    """True when a MEASURED body already carries a non-.text SOURCE section verdict.

    DEFECT #1902 (auto164_185127): 111 candidate_try rows / 1250.9 CPU-s / 32 units -
    55% of the pass - re-compiled bodies the install predicate had already declared
    terminal with '[SOURCE: needs a source change whatever .text does]'.  lift spent
    737.4 CPU-s and recipe 444.7 CPU-s there, all with improved=0 and installable=0.
    main:fn_80170198 body faa70100b8fb was measured under GC/1.3.2r (55.3s), GC/1.3
    (52.7s) and GC/2.6 (35.6s) against the identical .sdata2 wall; m2:fn_6_BBDC burned
    415.2 CPU-s on one m2c:gotos lift for a .rodata wall.  The two existing section
    guards require a TEXT-exact body, so a non-exact body with the same terminal
    verdict fell straight into the compiler ladder.  A compiler version cannot delete
    a section the C source emits - the verdict says so explicitly - so the ladder
    cannot move this body's install verdict.

    A DOWNSTREAM reason stays eligible (finishing .text resolves it), and a .text
    reason is not a section wall: alignment work can still change that body.
    """
    for raw in (row.get("not_installable") or []):
        reason = str(raw).strip()
        if "DOWNSTREAM:" in reason:
            continue
        tagged = "SOURCE: needs a source change" in reason
        structural = "not in retail" in reason or "extra section(s)" in reason
        if not (tagged or structural):
            continue
        head = reason.split(":", 1)[0].strip()
        if head.startswith(".") and head != ".text":
            return True
        if reason.startswith("extra section(s)"):
            return True
    return False


# DEFECT #1797 (auto150_160620): the opcode BAG is a source property.  A post fixer rewrites
# or reorders the words that are already in the body; it cannot add an opcode the source never
# emitted or remove one the source emitted twice.  Measured on 6 units in that dry pass -
# main:auto_fn_8003F224_text 97.10/21 blocks, main:auto_fn_80121FD8_text 96.44/13,
# m9:fn_12_156AC 95.95/33, main:fn_801FE13C 93.24/56, main:auto_fn_800D4BA4_text 90.50/41,
# main:fn_8015F4EC 90.48/33 - all size_equal=1, multiset_equal=0, blocker=bag, with 5903
# CPU-s / 5302 compiles and ZERO gains.  Every next_lever named only post fixers, so a lane
# following the advice could never reach the one lever that applies.  90 is the band the
# runbook calls source-level word work; below it a relift can still change the bag.
BAG_SOURCE_WALL_MIN_SEQ = float(os.environ.get("SFA_BAG_SOURCE_WALL_MIN_SEQ") or 90.0)

# DEFECT #1839 (auto155_035048): seq is only a PROXY for the thing that actually decides a
# bag wall.  All 39 size-equal bag cells in that dry wave were below the 90% proxy
# (16.51..87.84), and every one of them had never reached multiset_equal or installable in
# 53..212 candidate rows over 53..194 distinct waves.  An opcode bag that history proves
# invariant is a source property at ANY seq: no fixer chain invents or deletes an opcode.
# The unit-level test needs >=20 rows so a freshly lifted body still gets its relift chance.
BAG_SOURCE_WALL_MIN_ATTEMPTS = int(os.environ.get(
    "SFA_BAG_SOURCE_WALL_MIN_ATTEMPTS") or "20")


def bag_source_wall(row: dict | None) -> bool:
    """A size-equal body whose remaining gap is a wrong, source-determined opcode multiset.

    Two independent proofs, either one sufficient: the near-exact seq proxy above, or a
    long history in which the bag has NEVER become equal.  The second needs the unit-level
    fields `bag_attempts` / `bag_ever_equal` that record_source_walls() annotates; a caller
    that has only a single row falls back to the seq proxy exactly as before.
    """
    if not row or not row.get("size_equal") or row.get("multiset_equal"):
        return False
    seq = float(row.get("seq_exact") or 0)
    if (seq >= BAG_SOURCE_WALL_MIN_SEQ
            and int(row.get("residual_blocks") or 0) > 0):
        return True
    return (int(row.get("bag_attempts") or 0) >= BAG_SOURCE_WALL_MIN_ATTEMPTS
            and not row.get("bag_ever_equal"))


def bag_source_wall_lever(row: dict) -> str:
    """The honest advice for a bag wall: an opcode census and a SOURCE edit."""
    attempts = int(row.get("bag_attempts") or 0)
    history = (f" across {attempts} candidate rows with no equal bag"
               if attempts >= BAG_SOURCE_WALL_MIN_ATTEMPTS else "")
    return (f"BAG SOURCE REWRITE (no fixer chain changes an opcode bag): "
            f"{int(row.get('residual_blocks') or 0)} residual block(s) at "
            f"{float(row.get('seq_exact') or 0):.2f}% sequence{history} with a wrong multiset. "
            "Run residual_class / w_hand_op_census for the exact extra and missing "
            "opcodes, then edit the source; post fixers only permute or rewrite the "
            "words already in the body.")


# DEFECT #2201 (auto203_202651): 41/50 selected units had next_lever
# `wall no-compiling-body` (wall-atlas: no candidate reproduces retail
# .text length) and the pass burned 580 lever trials for 0 material gains,
# 0 installs, 48 unchanged.  31 of those units had no source_wall_handoff
# row, so gated_source_walls() could not defer them.  Record as a terminal
# handoff wall when the body is still size-unequal: evidence newer than the
# wall ts (body_measure/finding/wall_atlas) reopens it through the normal
# frontier gate.
_NO_COMPILING_BODY_RE = re.compile(r"\bwall no-compiling-body\b", re.I)


def no_compiling_body_wall(row: dict | None) -> bool:
    """True when a size-unequal body is classified as wall-atlas no-compiling-body.

    The next_lever is written by cand_search from wall-atlas/prior
    classification (`| wall no-compiling-body: ...`).  Wall-atlas defines
    this as "no candidate ever reproduces retail's .text length"; while the
    body is size-unequal, word-level fixers are unlikely to pay and the
    factory should not keep re-spending the same lever budget.  Size-equal
    bodies are excluded because the wall label can be stale/inconsistent.
    """
    if not row or row.get("installable") or row.get("asm_block"):
        return False
    if row.get("size_equal"):
        return False
    return bool(_NO_COMPILING_BODY_RE.search(str(row.get("next_lever") or "")))


def no_compiling_body_wall_lever(row: dict) -> str:
    """Honest advice for a no-compiling-body wall: reach size equality first."""
    return (
        "NO-COMPILING-BODY WALL (no candidate reproduces retail .text length): "
        f"{int(row.get('residual_blocks') or 0)} residual block(s) at "
        f"{float(row.get('seq_exact') or 0):.2f}% sequence, size_equal=0. "
        "Produce a size-matching/compiling body or a source-shape repair "
        "before spending word-level fixer budget.")


def source_block_sig(unit: str, row: dict) -> str:
    """Stable cell identity: the body and the source-level reason, NOT the fixer registry."""
    reason = source_wall_reason(row)
    return "|".join([str(unit), str(row.get("src_sha1") or row.get("sha1") or ""),
                     str(row.get("compiler") or ""), reason[:200]])


def source_block_key(unit: str, row: dict) -> str:
    import json as _json  # noqa: PLC0415
    return hashlib.sha1(_json.dumps(
        {"lever": "close_source", "sig": source_block_sig(unit, row)},
        sort_keys=True).encode()).hexdigest()


def source_blocked_close(unit: str, row: dict) -> bool:
    return _lever_failure_get(source_block_key(unit, row))


def record_source_block(unit: str, row: dict, detail: str = "") -> None:
    sig = source_block_sig(unit, row)
    _lever_failure_put(source_block_key(unit, row), unit, "close_source", sig, detail)


def auto_jobs(workers: int = 1, ncpu: int | None = None) -> int:
    """Threads inside ONE unit search, sized so `workers * jobs` fills the box once.

    `--workers` is processes (the factory's unit pool) and `--jobs` is the compile
    ThreadPool inside each one, so the machine sees workers*jobs concurrent compiles.
    A hard-coded `--jobs 2` coupled the two knobs invisibly: 8 workers * 2 = 16 on this
    16-core box, but lowering --workers to 4 left half the cores idle (4*2=8), and
    raising --jobs by hand to compensate oversubscribed every compile instead.  Derive
    it from the product.

    The product never EXCEEDS the core count: compiles are CPU-bound subprocesses, so
    oversubscription buys no throughput and pays for itself in per-unit latency (16
    workers * 2 = 32 compiles on 16 cores is the failure mode this avoids).  Under-
    filling by less than one thread per worker is the cheaper error.  The floor is
    therefore 2 only when the box has room for it, else 1.  The ceiling is 12 because
    `permute_run` caps its own executor at 12 threads, so asking for more buys nothing.
    """
    n = int(ncpu if ncpu is not None else (os.cpu_count() or 4))
    w = max(1, int(workers or 1))
    jobs = max(1, n // w)
    if jobs < 2 and w * 2 <= n:
        jobs = 2  # integer division rounded away an overlap the box can afford
    return max(1, min(12, jobs))


# The post stage runs a ~55-step gated chain (~3.5 s per trial). MEASURED 2026-11-18 over
# every post row that records its input body's tuple: the 131 installs all entered at
# residual_blocks == 0; 5-12 blocks cost 5,946 CPU-s / 785 chains, 13-30 cost 14,762 / 166 and
# 30+ cost 23,331 / 179, with zero installs between them.  The chain edits words in place, so
# a body whose ALIGNMENT still differs has nothing for it to hold on to: zero blocks is the
# band it owns.  Still overridable for a lane that wants to test a wider one.
POST_MAX_RESIDUAL_BLOCKS = int(os.environ.get("SFA_POST_MAX_BLOCKS") or 0)
# How far the .text SIZE may be from retail before a fixer chain is refused outright. The
# fixers that change size (ins_word/insdel_word/del_word) move one or two words; on a 1 KB
# function (250 words) that is 0.8 %, so anything past a few percent is a different program
# and the chain cannot bridge it. Used only when the block count is unknown.
POST_MAX_SIZE_GAP = float(os.environ.get("SFA_POST_MAX_SIZE_GAP") or 0.04)
# A few extra words on a SMALL function is a percentage the gate above rejects and a job the
# fixpoint driver can actually do.  Measured on wave factory10d (2026-11-17): the gate's
# ratio alone refuses every body under 800 B whose .text is 4 words long, which is exactly
# the population `insdel_to_fixpoint` (one delete/insert pair per pass) was written for.
# Eight words is the budget of ONE fixpoint run's cheapest pairs and is deliberately small:
# a body 17 words long (main:fn_4_3B60, 452 vs 384 B) is a different reconstruction and the
# chain measurably does nothing on it.
POST_SMALL_GAP_BYTES = int(os.environ.get("SFA_POST_SMALL_GAP_BYTES") or 32)
# The sequence band a FLAG set can still be what refuses a body (see flags_allowed).
# Measured: every flag-set install on record came from a body at seq >= 90.
FLAG_MIN_SEQ = float(os.environ.get("SFA_FLAG_MIN_SEQ") or 90.0)
# DISABLED (2026-11-20).  All-time flags bought 8,300 improvements / 24 installs, but the
# last install was auto_020952 and the last improvement auto63_061828.  Since auto110:
# 5,108 tries / 6,260.5 CPU-s / ZERO improvements and ZERO installs (auto120_120355 alone:
# 229.5 s / 25 tries / 0).  Every body in the current population has already been flag-swept.
# Set SFA_FLAGS_ENABLED=1 to restore when a new materialiser changes the population.
FLAGS_ENABLED = os.environ.get("SFA_FLAGS_ENABLED") == "1"


def size_gap(best) -> tuple[int, int, float] | None:
    """(candidate_bytes, retail_bytes, size_gap_bytes) for a measured body, else None."""
    size = (best or {}).get("size") or {}
    cand, retail = size.get("cand"), size.get("retail")
    try:
        cand, retail = int(cand), int(retail)
    except (TypeError, ValueError):
        return None
    if cand <= 0 or retail <= 0:
        return None
    return cand, retail, abs(cand - retail)


def _small_size_gap(best) -> bool:
    """A nonzero size difference the fixpoint chain can plausibly bridge (<= 8 words)."""
    gap = size_gap(best)
    return bool(gap and 0 < gap[2] <= POST_SMALL_GAP_BYTES)


def _structurally_near(best) -> bool:
    """Is this body close enough that a recipe or a spelling can plausibly close it?

    Measured over the whole ledger: flags bought 22 installables in ~182k trials and
    spell1 bought 3 in ~238k, while the same budget spent on a far body's lift/shape
    rarely changes size.
    A far body still gets the matrix, acquire and shape; it no longer gets the full
    recipe/flag ladder or the spelling search.
    """
    if not best:
        return False
    return bool(best.get("size_equal") or best.get("multiset_equal")
                or (best.get("folded_exact") or 0) >= 80.0)


def ensure_block_count(unit: str, row: dict) -> dict:
    """Fill `residual_blocks` on a body before the post gate judges it.

    WHY THIS IS NEEDED.  `residual_blocks` is the ranking tuple's fifth term and the post
    gate's main input.  It was measured only by `body_sweep.one`; every other writer of the
    tuple memo (protofast's `_memo_record`, lanes' `_memo_measure`) stored a row with
    blocks=NULL, and `measure()` serves such a row back verbatim.  cf07 reached the gate
    with no block count on 256 of its 257 bodies and fell back to a size-gap heuristic,
    which is how 55,378 chains / 844,566 CPU-s were spent on bodies with zero installs.

    The count is a pure function of the two objects, so measuring it once and recording it
    (body_report.metrics now does this for every new row; body_sweep.one writes it too)
    makes every later wave free.  This function only pays for a body whose memo row predates
    that, and only when the body is about to be chained.
    """
    if not row or row.get("residual_blocks") is not None:
        return row
    src = row.get("src")
    if not src:
        return row
    try:
        fresh = BS.one((unit, str(src),
                        row.get("effective_compiler") or row.get("compiler"),
                        _flags(row.get("effective_flags") or row.get("flags")), ""))
    except Exception:  # noqa: BLE001 - a missing count is a refusal, never a crash
        return row
    if fresh.get("residual_blocks") is not None:
        row["residual_blocks"] = fresh["residual_blocks"]
        if row.get("section_gap") is None:
            row["section_gap"] = fresh.get("section_gap")
    return row


def flags_allowed(best) -> bool:
    """True when this body is close enough that the FLAG SET can be what refuses it.

    A flag wall is an optimisation level (constant CSE across blocks) or an addressing mode
    (default SDA21 where retail is absolute); neither is reachable by a body edit.  But the
    ladder is not free, and it only ever pays on a body that is already at retail's sequence.

    MEASURED all-time (2026-11-18), flags trials banded by the input body's seq_exact:

        seq band     trials    CPU-s   improvements   installs
        90+          11,989   10,582            565         24
        80-90        21,818   17,943          1,018          0
        60-80        61,349   44,229          1,957          0
        <60         146,895   99,234          4,749          0

    Every install came from the 90+ band, and 21 of the 24 were bodies at 0 residual blocks
    (the exceptions-flag family: `-Cpp_exceptions on` is what makes an object own retail's
    extab/extabindex).  The three others were 1-12 blocks.  Below 90 the ladder bought 7,724
    improvements and ZERO installs for 161,000 CPU-s, which is shape/lift work.
    """
    if not best:
        return False
    blocks = best.get("residual_blocks")
    if blocks is not None and int(blocks) == 0:
        return True   # packaging-level body: the exceptions flag is the remaining lever
    return float(best.get("seq_exact") or 0.0) >= FLAG_MIN_SEQ


def post_allowed(best) -> bool:
    """True when a post trial is worth spending on this body.

    A high order-alignment score means nearly every instruction is present but moved - the
    sched/word_move/reg_split end of the chain can still close that even when the block count
    is high. A body that is far in BOTH dimensions is lift/acquire work.
    """
    blocks = (best or {}).get("residual_blocks")
    if blocks is None:
        # DEFECT (measured on wave factory10b, 2026-11-17): an UNKNOWN block count used to
        # mean "allowed", and 8 of that wave's 10 bodies had no block count. The post stage
        # then spent 651 s of a 1,294 s CPU budget running 79-fixer chains on bodies whose
        # .text was 6-32 % larger than retail, and the chain's first fixer said so every
        # time ("w_mr_addi_fix: size differs (1716 vs 1436)"). No fixer in the catalogue
        # removes 280 bytes; the budget belonged to lift/acquire. Fall back to the one
        # measurement the row does carry: the .text SIZE GAP.
        gap = size_gap(best)
        if gap:
            cand, retail, gap_bytes = gap
            if (gap_bytes / max(1, retail) > POST_MAX_SIZE_GAP
                    and gap_bytes > POST_SMALL_GAP_BYTES):
                return False
        # A SMALL SIZE GAP IS NOT ENOUGH WHEN NOTHING IS KNOWN ABOUT THE WORDS.
        # Measured all-time over the post rows that record their input body's tuple
        # (2026-11-18): unknown blocks AND not size-equal AND not multiset-equal cost
        # 55,378 chains / 844,566 CPU-s and produced ZERO installs - the size gap was
        # under 4 % for most of them, so the gap test alone let the whole population
        # through.  The same stage closed 63 bodies whose blocks were unknown but whose
        # SIZE was equal (63 installs / 918,876 CPU-s), so size equality is the fact to
        # require here, not a small byte gap.  Without it the chain is asked to close a
        # body whose word bag already proves the body is wrong.
        if not (best.get("size_equal") or best.get("multiset_equal")):
            return False
        return True
    if int(blocks) <= POST_MAX_RESIDUAL_BLOCKS:
        return True
    # A SIZE-EQUAL BODY IS NOT ENOUGH TO PAY FOR A CHAIN.  This used to return True for any
    # size-equal body whatever its block count, on a six-body sample where `all,close`
    # improved five.  The ledger now covers 941 such chains (2026-11-18): size-equal bodies
    # entering with 5-12 blocks cost 5,946 CPU-s / 785 chains, 13-30 cost 14,762 / 166,
    # 30+ cost 23,331 / 179 - and produced ZERO installs between them, 4 improvements total.
    # EVERY close-tier install on record entered at blocks == 0 (the 17 `all,close` and
    # `alt+all+close` rows all carry objective [1,1,100.0,100.0,0,0]): those bodies are
    # already word-aligned and only packaging is left.  The fixers cannot close what they
    # cannot find, so the budget belongs to word_climb/lift, which move words.
    # `seq_exact >= 85` at 13+ blocks was the old fallback and it never installed either
    # (13-30 and 30+ buckets: 0 installs).  There is no block-count-unknown escape here any
    # more: post_allowed's caller fills the count first (ensure_block_count).
    return False


# THE CLOSE TIER LEADS on a size-equal, multiset-unequal body below seq 80.
# Measured 2026-11-17 over every `auto*` post row: whenever `all,close` actually RAN it
# improved the tuple - 18 chains, 18 improved, 1 installable, 4,059 CPU-s - against 2,284
# improvements in 55,516 rows (4.1 %) for every other post chain.  On this band specifically
# it is 14 chains / 14 improved.  It is the highest-precision lever in the stage and it was
# reachable only as the LAST fallback, after the plan's 35-41 fixer chain had spent the
# budget: the band it owns (size-equal, multiset-unequal, seq<80) is the stage's largest
# cost bucket - 11,301 chains, 495 improvements, 107,507 CPU-s, 217 CPU per improvement,
# ~236 s a body under load.  Pass auto59_195014 ran seven of them for 1,656 s, reached the
# tier on none and improved none.  A/B on those seven (2026-11-17, rounds 3, 7 workers):
# tier-first 816 s vs tier-last 870 s, same tuples - so leading with it does not cost a
# tuple, and the ledger says it is the chain most likely to move one.
CLOSE_TIER_FIRST_MAX_SEQ = float(os.environ.get("SFA_CLOSE_TIER_FIRST_MAX_SEQ") or 80.0)


def close_tier_first(best) -> bool:
    """True when `all,close` should run BEFORE the plan's chain on this body.

    Exactly the population the tier's fixers can act on: size equal (no length change
    needed), multiset unequal (words to trade) and below the sequence band where the word
    climb owns the work.  A body at >= 80 is a word-level residual the climb closes; a
    multiset-equal body has nothing to trade and its own path.
    """
    if not best:
        return False
    return bool(best.get("size_equal") and not best.get("multiset_equal")
                and float(best.get("seq_exact") or 0) < CLOSE_TIER_FIRST_MAX_SEQ)


def post_refusal_reason(best) -> str:
    """Why post_allowed() said no, in the terms the gate actually used.

    The old ledger row said "None residual blocks > 12" for every refusal, including the
    ones refused by the SIZE GAP.  That is the text the next operator reads when asking
    why a wave did not chain a body, so it has to name the measurement that refused it.
    """
    blocks = (best or {}).get("residual_blocks")
    if blocks is None:
        gap = size_gap(best)
        if gap:
            cand, retail, gap_bytes = gap
            pct = 100.0 * gap_bytes / max(1, retail)
            if (pct > POST_MAX_SIZE_GAP and gap_bytes > POST_SMALL_GAP_BYTES):
                return (f".text {cand} B vs retail {retail} B ({gap_bytes} B, {pct:.1f} %); "
                        f"no fixer in the catalogue removes that many words, so the budget "
                        f"belongs to lift/acquire")
        if not (best.get("size_equal") or best.get("multiset_equal")):
            return ("no residual block count and neither the byte size nor the instruction "
                    "multiset matches retail; a local word fixer cannot close a body whose "
                    "word bag is already wrong (measured all-time: 55,378 such chains, "
                    "844,566 CPU-s, 0 installs), so the budget belongs to lift/acquire")
        return ("residual blocks and .text size are both unknown, so the chain cannot be "
                "priced; the budget belongs to lift/acquire")
    return (f"{blocks} residual block(s) > {POST_MAX_RESIDUAL_BLOCKS}: the words are still "
            f"mis-aligned, and every install on record (131) entered a chain at 0 blocks. "
            f"The budget belongs to word_climb/lift, which move words, not to the fixers")


# How many bodies BEYOND the best one get a fixer chain.
#
# MEASURED, and the default is now ZERO: across the eight waves this operator ran
# (auto50_155947, auto50_151114, factory40a/b, factory20b/c, factory10e/h) the alternate
# body cost 20,502 CPU-s in 135 chains for TWO tuple improvements and ZERO installs, while
# the best body's chains produced every improvement and all three closures in the same
# waves.  All-time the lever is 38 installs / 27,630 chains / 809,932 s - 21,300 s per
# install against 4,300 for the best body, i.e. the worst-yield lever in the report.  The
# post stage is 88 % of a pass's CPU (20,418 of 23,275 s on auto50_155947), so halving it
# is what lets one pass cover twice as many units.
# `SFA_POST_EXTRA_BODIES=1` restores the old behaviour without a code change.
POST_EXTRA_BODIES = int(os.environ.get("SFA_POST_EXTRA_BODIES") or 0)


# How many HISTORICAL size-equal bodies the post stage chains beyond the current best.
# The post stage used to see only the body acquire just built, so 7,794 measured
# size-equal bodies across 320 open units had never had a chain run on them at all
# (`candidate` rows with size_equal=1, post=''): the body was compiled, scored, written
# to the corpus and then abandoned.  A chain is the cheapest thing the factory owns
# (~25 s, no compile) and it is the ONLY thing that can turn such a body into an install.
# `_corpus_bodies` (the acquire ranker's own corpus window) is reused, with a small cap:
# acquire wants DIVERSITY to score, post wants ONE body it can close.
# Set SFA_POST_CORPUS_BODIES=0 to disable.
# The corpus window is the ledger's own measured bodies: 101,392 size-equal bodies over 2,030
# units have NEVER had a chain run on them, against 12,731 that have (measured 2026-11-18).
# Of every stage in the report this one has the best record: 25 runs, 23 improved (92 %), for
# ~25 s a chain and no compile.  The inventory is lopsided - median 4 unchained bodies per unit
# but p90 164 and max 997 - so a narrow window spends the pass on the thin tail.  Eight gives a
# saturated unit eight untried bodies per pass; each chained body leaves the window because the
# query returns `post=''` cells only, so the next pass takes the next eight.
# Set SFA_POST_CORPUS_BODIES=2 to restore the older, narrower window.
POST_CORPUS_BODIES = int(os.environ.get("SFA_POST_CORPUS_BODIES") or 8)
# DEFECT #2236: a window that takes a micro gain mid-run resets both stop predicates and
# keeps paying ~17-25 s per donor.  Replaying all 13,920 corpus-chain rows by (wave, unit):
# five chains per window saves 70,266 CPU-s and loses ZERO installable bodies; four loses one.
# Set SFA_CORPUS_WINDOW_CHAINS=0 for the old unbounded window.
CORPUS_WINDOW_MAX_CHAINS = int(os.environ.get("SFA_CORPUS_WINDOW_CHAINS") or 5)
# The word-driven climb (stage 3.45) is the only stage that edits the SOURCE from the word
# diff.  It is gated to bodies whose text is already the right size and whose word sequence is
# nearly right: below that the residual is a shape error, and a one-token edit cannot move it.
#
# THE FLOOR IS 95, NOT 80, AND THAT IS THE WHOLE MEASUREMENT (2026-11-17, all 589 climb trials
# in the ledger, banded by the entry tuple's seq_exact):
#     seq>=95   98 trials   9 improved   5 installs    36,410 CPU-s   4,046 CPU/improvement
#     seq 85-95 352 trials 10 improved   0 installs  187,461 CPU-s  18,746 CPU/improvement
#     seq 75-85 122 trials  4 improved   0 installs   11,452 CPU-s   2,863 CPU/improvement
#     seq<75     17 trials  0 improved   0 installs    1,170 CPU-s
# EVERY install the climb has ever produced came from a >=95 body, and the 85-95 band - the
# one that gets the LONG 150 s budget - has never installed a unit while costing 187 k CPU-s,
# 115x the post stage's 162 CPU-s per improvement.  The old 80 floor was set when the stage
# had 334 trials / 19 improvements and was priced against the alternate post body, which is
# now off.  Raising it gives the 80-95 population its post budget back (post reserves
# `word_climb_budget(best) + 25` s whenever the climb is pending).
# `SFA_WORD_CLIMB_MIN_SEQ=80` restores the old floor without a code change.
WORD_CLIMB_MIN_SEQ = float(os.environ.get("SFA_WORD_CLIMB_MIN_SEQ") or 95.0)
# SUPERSEDED by the band table above: the 80-95 floor was set on the supervisor's first
# 50-unit pass (auto50_151114) when the stage had 334 trials, and priced against the
# alternate post body, which is now off (`POST_EXTRA_BODIES=0`).  The 187 k CPU-s / 0 installs
# record of the 85-95 band is what replaces it.
WORD_CLIMB_BUDGET = float(os.environ.get("SFA_WORD_CLIMB_BUDGET") or 60.0)
# A near-close body earns a longer climb.  The climb stops after ~5 tries at 60 s (measured:
# 5 tries / 56.6 s on mb10a:fn_18_1D88, 43/329 -> 44/329 words), and it is the only stage
# that edits the SOURCE from the diff - the population at 85-93 % is precisely the one it can
# close.  With the alternate post body now off (~7.6 k CPU-s saved per 50-unit pass), the
# extra ~90 s per near-close unit is paid for.
WORD_CLIMB_BUDGET_NEAR = float(os.environ.get("SFA_WORD_CLIMB_BUDGET_NEAR") or 150.0)


def word_climb_budget(best) -> float:
    """Seconds of source climb this body is worth (one number for reserve and spend).

    The long budget belongs to the NEAR-CLOSE, SIZE-EQUAL body only.  Measured on pass
    auto52_172820 (2026-11-17): the 150 s budget was spent on 39 units - nearly all small-gap
    size-unequal bodies at seq 80-87 - for 6,178 CPU-s and ONE tuple improvement, while their
    climb verdicts report big POSITIONAL gains (+70 of 137 words on main:fn_801FFD60) that do
    not survive alignment.  Size-unequal bodies keep the 60 s budget; only `size_equal` at
    >= WORD_CLIMB_MIN_SEQ earns the long climb.
    """
    seq = float((best or {}).get("seq_exact") or 0.0)
    if bool((best or {}).get("size_equal")) and seq >= WORD_CLIMB_MIN_SEQ:
        return WORD_CLIMB_BUDGET_NEAR
    return WORD_CLIMB_BUDGET
WORD_CLIMB_TRIES = int(os.environ.get("SFA_WORD_CLIMB_TRIES") or 300)
# ENABLED BY THE TOOL CLOCK (2026-12-01).  The stage was switched off on 2026-11-20 with
# "zero gains in the 138 tries since auto56": all-time 705 tries / 23 gains / 250,346 CPU-s,
# and auto118 spent 3,025.9 s / 20 tries / 0.  That measurement priced the OLD 80 floor - the
# band table above says the 85-95 band is 352 trials / 0 installs, and the disable note now
# sits on a stage that has produced EVERY one of its 5 installs from a >=95 body.  The
# population the disable was measured on is no longer eligible (floor 95), while the >=95
# population has not been climbed once since the fixers landed: 744 open units, 0 of them
# climbed under the 2026-11-28 fixer set, and 7 size-equal bodies at >=95 (the op10_1 probe
# re-derived 5 of them under the post chain for 1,463 CPU-s and zero tuple movement - the
# chain cannot move a semantic word, and with the climb off nothing else can).
#
# It stays self-limiting: `word_climb_exhausted` is keyed on (body sha, recipe, toolchain
# signature) and is now written for a zero-gain climb too, so each body is priced at most
# once per tool generation.  SFA_WORD_CLIMB_ENABLED=0 is the hard off switch.
def word_climb_enabled(raw: str | None = None) -> bool:
    """Is the word climb on?  Only an explicit `SFA_WORD_CLIMB_ENABLED=0/off` turns it off.

    Single predicate so the default (clock-gated ON, see the measurement above) and the
    operator override cannot drift apart between the reserve (`wc_pending`) and the spend.
    """
    if raw is None:
        raw = os.environ.get("SFA_WORD_CLIMB_ENABLED")
    return str(raw if raw is not None else "1").strip().lower() not in (
        "0", "false", "off", "no")


WORD_CLIMB_ENABLED = word_climb_enabled()

# DISABLED (2026-11-20, defect 1530).  The stage-3.41 last-mile `-Cpp_exceptions on`
# recompile on a size-equal >=99.99 % non-exact body is a full compile (avg 155.5 s) whose
# result has never once been adopted: 25 tries / 0 improvements / 0 installs / 3,887.7 CPU-s
# across auto123, which is 79 % of all slow close CPU (3,887.7 / 4,923.8 s) while all 17
# close installs came from the cheap tail/rung ladder.  Measured on auto123_142624:
# main:fn_80174A94 spent 170.14 s to go from a 100/100 body (relocations-only residue) to
# [1,0,77.48,85.59]; main:__init_data spent 145.08 s on a 24-byte .init section mismatch
# (168 vs 192 B) that is a SOURCE residue no flag can fix.  The packaging tail still runs;
# set SFA_CLOSE_EXC_ON_ENABLED=1 to restore the recompile if a new materialiser changes this.
CLOSE_EXC_ON_ENABLED = os.environ.get("SFA_CLOSE_EXC_ON_ENABLED") == "1"


def exc_on_flags(flags) -> list[str] | None:
    """The same flag list with `-Cpp_exceptions on`, or None when it is already on.

    The switch is a two-token pair, so the first version of the last-mile block tested for the
    TOKEN and skipped the lever on the one unit it was written for (factory1k: the stored
    recipe carries `-Cpp_exceptions off`).  An object compiled without the switch cannot own
    the `.extab`/`.extabindex` retail has, which is what `tools/extab_hand_lift.py` exists for.
    """
    fl = [str(x) for x in (flags or [])]
    for _i, _tok in enumerate(fl):
        if _tok == "-Cpp_exceptions" and _i + 1 < len(fl) \
                and str(fl[_i + 1]).lower() == "on":
            return None
    out: list[str] = []
    _i = 0
    while _i < len(fl):
        if fl[_i] == "-Cpp_exceptions":
            _i += 2 if _i + 1 < len(fl) else 1
            continue
        out.append(fl[_i])
        _i += 1
    return out + ["-Cpp_exceptions", "on"]


def word_climb_eligible(best, stage_on: bool = True) -> bool:
    """Is this the body the word-driven climb can close, and is the stage enabled?

    Measured on wave factory10e (2026-11-17): eight size-equal bodies at 86-97 % sequence
    entered the post stage, which spent 250-350 s per body on two full 79-fixer chains, and
    the 420 s unit budget was gone before stage 3.45 (the source climb) was reached.  The
    climb ran on ZERO of them, although it is the one stage whose gate this population
    exactly satisfies.  Asking the question here lets the post stage reserve the climb's
    budget and skip its low-yield alternate body instead of consuming both.

    A body that is size-unequal by a few words is admitted too (`_small_size_gap`): the
    climb's moves are length-preserving and seq is alignment-based, and factory20a showed
    that class (17/20 units at seq 77-83, gap 2-25 B) getting no climb at all.
    """
    if not (stage_on and best and not _is_exact(best)):
        return False
    seq = float(best.get("seq_exact") or 0.0)
    # SIZE-EQUAL ONLY.  The climb's moves are length-preserving, so on a size-unequal body
    # it cannot make the unit installable; measured over two passes (auto52_172820 and
    # auto55, 2026-11-17) the small-gap size-unequal class cost 98 climbs / 10,708 CPU-s for
    # TWO tuple improvements and ZERO installs, while the same CPU on post bought 6-7
    # improvements.  Those bodies keep the size levers (fixpoint, recipe/flags, lift); the
    # climb is reserved for the population it can actually close.
    return bool(best.get("size_equal")) and seq >= WORD_CLIMB_MIN_SEQ


def lift_modes_for(best) -> list[str]:
    """Which m2c reconstruction modes are worth asking for on this body.

    A BODY THAT IS WRONG IN SHAPE NEEDS A DIFFERENT SHAPE, NOT ANOTHER EDIT.  Below seq 40
    the control flow itself is wrong and m2c's own knobs are the only lever: `--passes 3`
    restructures, `--no-stack-spill` changes the frame model, `--no-unk-inference` types the
    temporaries differently.  The six modes cost ~1-2 s each against a 25 s fixer chain.

    Two more cases were measured on this corpus:
      * a sequence-near body whose .text is far from retail's LENGTH still has the wrong
        program (main:fn_4_3B60, folded 75 %, 452 vs 384 B), and no fixer removes 17 words;
      * the 60-80 % band is the UNTOUCHED population: on pass auto50_155947, 8 of 50 units
        improved and 0 closed, and the other 42 sat there with "semantic + missing/extra
        word" residuals where the chain cannot move a shape and the source climb is not
        allowed in.  `passes3` + `no-frame` are the two structural knobs (~2 s each; lift's
        all-time rate is 3.1 % improvements at 0.93 s/trial).

    Measured auto117_084527 (2026-11-20, 46u, 0-net, avg seq 62.51, 14 size-equal): lift
    spent 46.9 s / 62 tries / 0 improvements and the 40-60 % bodies (e.g. 41-55 % seq,
    structurally wrong control flow) received only the 60-80 % pair.  Control-flow
    restructuring (`gotos`, `passes1`) and spill modelling (`no-spill`) are the levers for
    that band - closer to <40 than to 80 - so give 40<=seq<60 a richer middle set while
    keeping 60-80 narrow.

    A body at seq >= 80 that is not size-far gets none: it is a word-level problem and the
    climb owns it.
    """
    if not best or not best.get("built"):
        return ["gotos", "passes1", "void", "no-andor", "no-frame"]
    seq = float(best.get("seq_exact") or 0.0)
    if seq < 40:
        return ["gotos", "passes1", "passes3", "no-spill", "no-unk", "no-frame"]
    gap = size_gap(best)
    if gap and gap[2] > POST_SMALL_GAP_BYTES \
            and gap[2] / max(1, gap[1]) > POST_MAX_SIZE_GAP:
        return ["passes3", "no-unk", "no-frame"]
    if seq < 60:
        return ["gotos", "passes1", "passes3", "no-spill", "no-frame"]
    if seq < 80:
        return ["passes3", "no-frame"]
    return []


def _post_alternates(best, rows: list, limit: int) -> list:
    """The other already-built bodies worth a fixer chain, best-scoring first.

    `objective` ranks size first, so when acquire measured ANY size-equal body the
    winner is size-equal too - the alternates are therefore the runner-up size-equal
    bodies, not size-unequal ones.  They are still worth a chain: the tuple's
    seq/folded/blocks terms only APPROXIMATE the residual the fixers work on, and two
    size-equal bodies at seq 96 and 94 can differ in whether `sched` or `word_move`
    closes them.  That is not hypothetical - 401 open units own more than one size-equal
    body (averaging 95.68 distinct cells each across recipes), and in 253 of them those
    bodies span 5 or more seq points, so the runner-up is a materially different
    residual rather than a duplicate.  At 2.91 s a chain and no compile, trying the
    runner-up is the cheapest remaining move in the ladder.

    Alternates pass through the SAME gate the primary body gets (`post_allowed`) and are
    deduplicated by source hash and path, so a far body never buys a chain and one body
    is never chained twice under two recipes.
    """
    if limit <= 0 or not rows:
        return []
    out: list = []
    seen: set = set()
    if best:
        seen |= {k for k in (best.get("src_sha1") or "", best.get("src") or "") if k}
    ranked = sorted((r for r in rows if r.get("built") and not _is_exact(r)),
                    key=objective, reverse=True)
    for row in ranked:
        keys = {k for k in (row.get("src_sha1") or "", row.get("src") or "") if k}
        if keys & seen:
            continue
        if not post_allowed(row):
            continue
        seen |= keys
        out.append(row)
        if len(out) >= limit:
            break
    return out


# The mnemonics worth matching a strategy against.  A first diff of `stwu` is a frame
# shape, `andi.`/`rlwinm` is a mask spelling, `beq`/`bctr` is control flow.  Restricting
# the vocabulary keeps a match meaningful: `r1` or a hex offset in the operand would
# match half the strategy library and turn the wall lever back into a blind sweep.
LEVER_MNEMONICS = frozenset((
    "stwu", "stmw", "mflr", "mtlr", "stwux", "lwz", "stw", "lbz", "stb", "lhax",
    "lis", "addi", "addis", "subfic", "addic", "andi", "ori", "rlwinm", "rlwimi",
    "slwi", "srwi", "srawi", "mr", "cmpwi", "cmplwi", "cmpw", "cmplw", "beq", "bne",
    "blt", "bge", "bgt", "ble", "bdnz", "bctr", "bl", "mtctr", "lfs", "lfd", "stfs",
    "stfd", "fmuls", "fmadds", "fsubs", "fadds", "fcmpo", "fcmpu", "cror", "mullw",
    "divw", "extsb", "extsh", "clrlwi", "srw", "slw", "and", "or", "xor", "neg",
    "lha", "lhz", "sth", "lwzx", "stwx", "lwzu", "psq_l", "psq_st", "ps_add",
    "ps_mul", "ps_sub", "ps_merge00", "ps_merge11", "lwarx", "stwcx", "dcbf",
    "sync", "isync",
))
# Kinds a permute run can actually apply.  `flags`/`recipe` rows are consumed by their
# own stages and would be refused as strategies, so they are not candidates here.
_LEVER_KINDS = frozenset((
    "edit", "spelling", "spellings", "source", "source-shape", "source-edit",
    "source_edit", "source-spelling", "source-type", "source-qualifier", "transform",
    "body", "body-shape", "body_transform", "rewrite", "shape", "slot", "array_size",
    "decl_order", "decl_insert", "member_order", "ctor_init", "class_name",
    "opcode-class", "vtable_order", "source+post",
))
_PROVEN = re.compile(r"(auto_fn_|fn_\d|\bmain:|\bm\d+:|\bm[0-9a-z]+:|scratch/)")


def _insn_token(insn: str | None) -> str:
    raw = (insn or "").strip().lower()
    if not raw or raw.startswith("-"):
        return ""
    tok = raw.split(" ", 1)[0].split(",", 1)[0]
    if tok.startswith("0x") or not tok:
        return ""
    return tok if tok in LEVER_MNEMONICS else ""


# Residual classes that say nothing about the source shape: `wall`/`recipe` are the
# hand-off's own vocabulary, `general`/`body` are catch-alls.  Learning a lever from
# them would be learning from a label that was never a diff.
_LEVER_KLASS_SKIP = frozenset(("wall", "recipe", "general", "body", "close", "cascade"))
_LEVER_CACHE: dict | None = None
_PRECISION_CACHE: dict | None = None

# How many class-evidenced levers one round tries.  Was 3.  The stage costs 0.091 s a
# trial against shape1's 0.522 s and lift's 0.975 s, and it produced an improvement on
# its first day of live data (loop_counter_declared_first) - so the budget belongs here
# rather than in the generic sweep.  6 levers is 24 variants, still half of shape's 48.
WALL_LEVER_LIMIT = int(os.environ.get("SFA_WALL_LEVERS") or 6)

# How many CLASS-evidenced transforms one round applies.  Measured on full_sweep8:
# `classlever` spent 6,567 trials across 880 units and returned 35 improvements (0.5%), the
# worst per-try yield of any stage, while `flags` returned 9.6% and `cpp` 19.3% on 5-40x
# fewer compiles.  The transforms are ordered by evidence, so the head of the list is where
# the gain is; the tail is what paid the bill.
CLASS_LEVER_LIMIT = int(os.environ.get("SFA_CLASS_LEVERS") or 2)

# Below this many observations a strategy's fixed/broke ratio is noise, not evidence.
_PRECISION_MIN_TRIES = 20


def _lever_precision() -> dict[str, float]:
    """strategy -> fixed/(fixed+broke), measured over every permute trial ever run.

    `permute_effect` is the aggregate the permute handlers already maintain, and it is
    the only place in the database that says how often a lever HELPS rather than how
    often it was tried.  Ordering by raw `fixed` counts favours levers that run a lot:
    `alias_store_breaks_global_cse` fixed 250,928 words and broke 326,730 (precision
    0.43 - it is net-negative), while `body`-scoped rows sit at 0.88-0.97.  Restricted to
    names in `permute_strategy`, because the effect table also holds rows whose strategy
    column was populated with junk ('body', 'strategy') by older writers.
    """
    global _PRECISION_CACHE
    if _PRECISION_CACHE is not None:
        return _PRECISION_CACHE
    out: dict[str, float] = {}
    try:
        con = advisory_connect(5000)
        try:
            registered = {r[0] for r in con.execute("SELECT name FROM permute_strategy")}
            for name, fixed, broke in con.execute(
                    "SELECT strategy, COALESCE(SUM(fixed),0), COALESCE(SUM(broke),0) "
                    "FROM permute_effect GROUP BY strategy"):
                if name not in registered:
                    continue
                total = int(fixed or 0) + int(broke or 0)
                if total < _PRECISION_MIN_TRIES:
                    continue
                out[name] = round(float(fixed or 0) / total, 4)
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - no precision data just means no reordering
        out = {}
    _PRECISION_CACHE = out
    return out


def _lever_table() -> dict:
    """klass -> {strategy: units}, learned from the units each strategy's evidence names.

    `permute_strategy.evidence` names the unit a lever closed ("main:auto_fn_8012427C_text
    exact 62/62"), and `finding_unit` records the residual class that unit was fighting.
    Joining the two answers "which registered edits actually closed a `prologue` /
    `missing-word` / `register-home` unit?" from measured history instead of from a
    guess about mnemonics.  Built once per process: 432 strategies and a few thousand
    findings, then every unit in the pass is a dict lookup.

    Deliberately confined to strategies a permute run can apply.  A `flags`/`recipe`
    row is consumed by its own stage and is not a source edit.
    """
    global _LEVER_CACHE
    if _LEVER_CACHE is not None:
        return _LEVER_CACHE
    table: dict[str, dict[str, int]] = {}
    try:
        con = db.connect()
        try:
            strategies = [dict(r) for r in con.execute(
                "SELECT name, kind, params, evidence FROM permute_strategy")]
            findings = [dict(r) for r in con.execute(
                "SELECT module, unit, klass, COUNT(*) n FROM finding_unit "
                "GROUP BY module, unit, klass")]
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - no table is "no targeted lever"
        _LEVER_CACHE = {}
        return _LEVER_CACHE
    # unit -> {klass: n}.  Also index the module-qualified spelling, because a bare
    # `fn_8_4F4D4` exists in m4 and m8 and must not lend its class across modules.
    klasses: dict[str, dict[str, int]] = {}
    for f in findings:
        klass = (f["klass"] or "").strip()
        if not klass or klass in _LEVER_KLASS_SKIP:
            continue
        n = int(f["n"] or 1)
        for key in {f["unit"], f"{f['module']}:{f['unit']}"}:
            if key:
                klasses.setdefault(key, {})[klass] = n
    for s in strategies:
        kind = (s["kind"] or "").strip().lower()
        if kind not in _LEVER_KINDS:
            continue
        evidence = s["evidence"] or ""
        if not evidence:
            continue
        tokens = set(re.findall(r"[A-Za-z0-9_]+", evidence))
        # Prefer the module-qualified spelling when the evidence carries one.
        named = [k for k in klasses if k in tokens
                 or (":" in k and k.split(":", 1)[1] in tokens)]
        for key in named:
            for klass, n in klasses[key].items():
                bucket = table.setdefault(klass, {})
                bucket[s["name"]] = bucket.get(s["name"], 0) + n
    _LEVER_CACHE = table
    return table


def _shape_levers(atlas: dict, limit_shapes: int = 8, per_shape: int = 3) -> list[dict]:
    """Strategies that fixed THIS unit's exact residual shapes in other units.

    The wall atlas records the current retail/candidate words of the unit's residual as
    text (`diff_words_json`), and `word_fix_index` aggregates 1.75M `permute_word` rows
    into "for this instruction form, which strategy fixed it and how often did it break
    something else".  Joining them answers the question the class table cannot: a unit
    may share a residual CLASS with a thousand others while its exact disagreement -
    `stwu rN, -#(rN)` with the wrong frame size, say - was closed by one specific lever.

    Returns one dict per strategy, aggregated across shapes: `hits` counts the shapes the
    strategy has fixed and `precision` is its fixed/(fixed+broke) ratio over them.  Only
    shapes with `fixed>0` are considered; a shape nobody has ever fixed has no route and
    belongs in the `--uncovered` report, not in the lever list.
    """
    raw = atlas.get("diff_words_json") or ""
    if not raw:
        return []
    try:
        items = json.loads(raw)
    except ValueError:
        return []
    shapes: list[tuple[str, str]] = []
    for it in items:
        if not isinstance(it, dict):
            continue
        retail = WORD_INDEX.normalize(it.get("retail"))
        cand = WORD_INDEX.normalize(it.get("cand"))
        if not retail and not cand:
            continue
        pair = (retail, cand)
        if pair not in shapes:
            shapes.append(pair)
        if len(shapes) >= limit_shapes:
            break
    if not shapes:
        return []
    agg: dict[str, dict] = {}
    try:
        con = advisory_connect(5000)
        try:
            # `permute_word.strategy` also holds junk spellings written by older callers
            # ('body', 'spell', 'combo') - the same artefact `permute_effect` has.  They
            # are not registered strategies, cannot be run, and routing a unit to one
            # would waste the whole walllever budget, so only registered names count.
            registered = {r[0] for r in con.execute("SELECT name FROM permute_strategy")}
            for retail, cand in shapes:
                rows = con.execute(
                    "SELECT strategy, SUM(fixed) f, SUM(broke) b FROM word_fix_index "
                    "WHERE retail=? AND cand=? GROUP BY strategy "
                    "HAVING SUM(fixed)>0 "
                    "ORDER BY 1.0*SUM(fixed)/(SUM(fixed)+SUM(broke)) DESC, "
                    "         SUM(fixed) DESC LIMIT ?",
                    (retail, cand, per_shape * 3)).fetchall()
                for strategy, f, b in rows:
                    if strategy not in registered:
                        continue
                    f, b = int(f or 0), int(b or 0)
                    slot = agg.setdefault(strategy, {"strategy": strategy, "hits": 0,
                                                     "fixed": 0, "broke": 0,
                                                     "shapes": []})
                    if slot["hits"] >= per_shape:
                        continue
                    slot["hits"] += 1
                    slot["fixed"] += f
                    slot["broke"] += b
                    slot["shapes"].append(f"{retail or '<missing>'} -> {cand or '<missing>'}")
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - no index is simply no shape evidence
        return []
    out = []
    for slot in agg.values():
        total = slot["fixed"] + slot["broke"]
        slot["precision"] = round(slot["fixed"] / total, 4) if total else 0.0
        out.append(slot)
    out.sort(key=lambda s: (-s["hits"], -s["precision"], -s["fixed"], s["strategy"]))
    return out


def wall_levers(unit: str, limit: int | None = None) -> dict:
    """The registered strategies that closed OTHER units of this unit's residual class.

    The factory used to ask the shape ladder a generic question ("which of 48
    registered levers helps?"), which is how ~159k shape trials bought one install.
    Two measured facts are sitting in the database and were not being joined:

      * `finding_unit` names the dominant residual class of every open unit
        (`missing-word` 523 findings, `prologue` 313, `register-home` 1548);
      * `permute_strategy.evidence` names the unit each lever closed.

    So "which edits closed a `prologue` wall?" is a query, not a search.  The wall
    atlas's first-diff mnemonics are used only to ORDER the class' strategies, so an
    edit that touches the instruction we disagree on runs first.

    Pure read: two indexed queries, no compile, no writes.  `{}` means "no evidence
    for this class" and the caller falls back to the ordinary ladder.
    """
    module, _, name = unit.partition(":")
    limit = WALL_LEVER_LIMIT if limit is None else max(1, int(limit))
    try:
        con = db.connect()
        try:
            rows = con.execute(
                "SELECT klass, COUNT(*) n FROM finding_unit WHERE module=? AND unit=? "
                "AND klass<>'' GROUP BY klass ORDER BY n DESC", (module, name)).fetchall()
            atlas_row = con.execute(
                "SELECT wall, blocker, words_off, size_delta, best_pct, first_diff_off, "
                "       retail_insn, cand_insn, note, diff_words_json FROM wall_atlas_unit "
                "WHERE module=? AND unit=?", (module, name)).fetchone()
        finally:
            con.close()
    except Exception as exc:  # noqa: BLE001 - a missing table is not a failure
        return {"error": f"{type(exc).__name__}: {exc}"[:200]}
    klasses = {r["klass"]: int(r["n"] or 0) for r in rows
               if r["klass"] not in _LEVER_KLASS_SKIP}
    atlas = dict(atlas_row) if atlas_row else {}
    tokens = {t for t in (_insn_token(atlas.get("retail_insn")),
                          _insn_token(atlas.get("cand_insn"))) if t}
    table = _lever_table()
    precision = _lever_precision()
    params = {}
    try:
        con = db.connect()
        try:
            params = {r[0]: (r[1] or "") for r in con.execute(
                "SELECT name, COALESCE(name,'')||' '||COALESCE(params,'')||' '||"
                "COALESCE(evidence,'') FROM permute_strategy")}
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - ordering degrades, matching does not
        params = {}
    # Three evidence TIERS, strongest first.  They used to be flattened into one sort
    # key, which meant the tier boundary was an accident of how the numbers compared.
    # Now it is explicit:
    #   0  a lever that closed units of a class THIS unit's findings name;
    #   1  a lever that fixed the SAME residual instruction form elsewhere
    #      (`word_fix_index`, 1.75M measured words);
    #   2  a lever whose params merely mention the mnemonic we disagree on.
    scored: list[dict] = []
    for klass, weight in klasses.items():
        for strategy, n in (table.get(klass) or {}).items():
            scored.append({"klass": klass, "strategy": strategy, "n": n,
                           "weight": weight, "tier": 0, "hits": 0, "shape_prec": 0.0,
                           "pair": False})
    for slot in _shape_levers(atlas):
        scored.append({"klass": "", "strategy": slot["strategy"], "n": slot["fixed"],
                       "weight": 0, "tier": 1, "hits": slot["hits"],
                       "shape_prec": slot["precision"], "pair": False})
    # Pair tier: two residual words that moved together.  Single-word levers cannot
    # fire on a reorder, so this is the only route for that class.  Same tier as
    # shape (cross-unit evidence), ordered by measured n.
    if os.environ.get("SFA_PAIR_FIX", "1") != "0":
        try:
            import json as _json  # noqa: PLC0415
            import pair_fix_index as _PFI  # noqa: PLC0415
            words = _json.loads(atlas.get("diff_words_json") or "[]")
            _con = db.connect()
            try:
                for i in range(max(0, len(words) - 1)):
                    a = words[i] or {}
                    b = words[i + 1] or {}
                    for row in _PFI.pairs_for(
                            _con, a.get("retail", ""), b.get("retail", ""),
                            None, limit=2, min_n=1):
                        scored.append({"klass": "", "strategy": row["strategy"],
                                       "n": int(row.get("n") or 0), "weight": 0,
                                       "tier": 1, "hits": 0, "shape_prec": 0.0,
                                       "pair": True})
            finally:
                _con.close()
        except Exception:  # noqa: BLE001 - routing is advisory
            pass
    # `edit:<sha>` rows are auto-distilled one-off patches: they close the body they came
    # from and are refused elsewhere when their find text is not unique.  A NAMED strategy
    # is a generalised rule, so `_key` orders it ahead of them at every tier.
    for sname, hay in params.items():
        low = hay.lower()
        n_hits = sum(1 for t in tokens if re.search(rf"\b{re.escape(t)}\b", low))
        if n_hits:
            scored.append({"klass": "", "strategy": sname, "n": 0, "weight": 0,
                           "tier": 2, "hits": n_hits, "shape_prec": 0.0,
                           "pair": False})

    def _key(item):
        strategy = item["strategy"]
        auto = 1 if strategy.startswith("edit:") else 0
        # A lever with too few observations to judge sorts as neutral (0.5) rather than
        # last, so a newly registered strategy still gets its chance.
        prec = precision.get(strategy, 0.5)
        return (item["tier"], auto, -item["weight"], -item["hits"],
                -item["shape_prec"], -prec, -item["n"], strategy)

    scored.sort(key=_key)
    # Auto-retired levers (lever_stat) are skipped unless the operator opts back in.
    _retired = set()
    if os.environ.get("SFA_RETIRED", "0") != "1":
        try:
            import lever_stat as _LS  # noqa: PLC0415
            _retired = _LS.retired_set(advisory_connect())
        except Exception:  # noqa: BLE001
            _retired = set()
    seen, picked = set(), []
    for item in scored:
        strategy = item["strategy"]
        if strategy in seen or strategy in _retired:
            continue
        seen.add(strategy)
        basis = ("class" if item["tier"] == 0 else
                 "pair" if item.get("pair") else
                 "shape" if item["tier"] == 1 else "mnemonic")
        picked.append({"name": strategy, "class": item["klass"], "closed": item["n"],
                       "basis": basis, "precision": precision.get(strategy),
                       "shape_precision": item["shape_prec"] or None})
        if len(picked) >= limit:
            break
    if not picked:
        return {"atlas": atlas, "tokens": sorted(tokens), "strategies": [],
                "classes": sorted(klasses),
                "why": ("no strategy evidence for this unit's residual classes"
                        if klasses else "no residual class recorded for this unit")}
    return {"atlas": atlas, "tokens": sorted(tokens), "classes": sorted(klasses),
            "strategies": [p["name"] for p in picked], "matched": picked,
            "why": (f"classes {sorted(klasses)} -> {len(picked)} lever(s): "
                    + ", ".join(f"{p['name']}({p['basis']})" for p in picked))}


def _safe_error_class(unit: str) -> str | None:
    try:
        import error_rules as _ER  # noqa: PLC0415
        return _ER.error_class_for(advisory_connect(), unit)
    except Exception:  # noqa: BLE001
        return None


def _is_exact(row: dict) -> bool:
    """The search is finished only for a REAL body that passes the install predicate.

    An asm transcription reproduces retail by transcribing its assembly; the submit
    guard refuses it, so treating it as exact ends the ladder on a body that can never
    be installed.  One such row (main:TRKSwapAndGo) sat in `candidate` as installable.
    """
    return bool(row.get("installable")) and not row.get("asm_block")


def post_is_noop(post) -> bool:
    """Is this post chain a TRUE no-op?

    Only the literal `true` is.  An empty/absent post is NOT a no-op: every tool in this
    tree resolves `""` to the unit's registered chain, so a row carrying `post=''` was
    measured through that chain.  That is the whole of defect #2948/#2966: 140 of the 881
    installable open-unit rows recorded `post=''`, and not one recorded `true`.
    """
    return str(post or "").strip().lower() == "true"


_BARE_PROOF: dict[tuple, bool] = {}


def bare_exact(unit: str, row: dict) -> bool:
    """Does this body reproduce retail with a NO-OP post (the lanes' close contract)?

    The factory's own `installable` is `unit_sections.verdict` over whatever recipe the
    cell carried, and most cells carry a fixer chain that rewrites instruction words.  Such
    a row is an ADOPTION, not a close: the orchestrator's lander refuses it, then the unit
    comes back as open work and the next pass spends budget on it again.  Measure the body
    once with post='true' and only hand off what survives that.
    """
    if post_is_noop(row.get("post")):
        return True
    src = row.get("src") or row.get("path")
    if not src:
        return False
    key = (unit, str(row.get("src_sha1") or src), str(row.get("compiler") or ""),
           " ".join(_flags(row.get("flags")) or []))
    if key in _BARE_PROOF:
        return _BARE_PROOF[key]
    ok = False
    try:
        out = measure(unit, src, row.get("compiler") or row.get("effective_compiler"),
                      row.get("flags") or row.get("effective_flags"), post="true")
        ok = bool(out.get("built")) and bool(out.get("installable")) \
            and not out.get("asm_block")
    except Exception:  # noqa: BLE001 - an unprovable body is not a close
        ok = False
    _BARE_PROOF[key] = ok
    return ok


# A memo hit is served only for a body the tuple already says is NOT exact.  At or above
# this seq with size equality the body may be installable, and `installable` is the whole
# product: unit_sections.verdict compares relocations, the symbol table and the extra
# sections, none of which body_measure stores.  99.99 is the bar `_is_exact`'s callers and
# `tu_readiness` already use for "the sequence is retail's".
MEMO_EXACT_SEQ = 99.99
# Kill switch: SFA_MEMO_REUSE=0 restores compile-every-measurement behaviour.
MEMO_REUSE = (os.environ.get("SFA_MEMO_REUSE") or "1") != "0"


# Files whose CONTENT decides what a trial produces.  A repeat is only a repeat while
# every one of these is byte-identical: the same strategy applied to the same body by a
# different generator is a different experiment, and skipping it would freeze the
# factory's memory at whatever the ledger happened to hold when the row was written.
EPOCH_FILES = (
    "tools/cand_search.py", "tools/body_sweep.py", "tools/match.py",
    "tools/unit_sections.py", "tools/buildflags.py", "tools/lift_matrix.py",
    "tools/lift_scaffold.py", "tools/cpp_gen.py",
    "tools/mcp/handlers/permute.py", "tools/mcp/handlers/protofast.py",
    "tools/mcp/handlers/memo.py",
)

# DEFECT #1102: the ONE thing a maintainer must bump when a change alters what a trial
# PRODUCES (a new generator stage, a different scoring rule, a changed repair ladder). A
# cosmetic edit to any of these modules must NOT invalidate the memo.
GENERATOR_VERSION = "2026-11-17.2"

_EPOCH_CACHE: dict[str, str] = {}
# Kill switch: SFA_REPEAT_GUARD=0 re-runs every dispatch every wave.
REPEAT_GUARD = (os.environ.get("SFA_REPEAT_GUARD") or "1") != "0"


def inputs_epoch(budgets: tuple | None = None) -> str:
    """A fingerprint of everything that decides what a trial would produce.

    WHY THIS EXISTS: `candidate_try` held 1,233,113 rows but only 411,651 distinct
    (unit, stage, strategy, src_sha1) cells - two thirds of every trial the factory ever
    ran was an exact repeat of one it had already settled, and `lift` alone repeated 15x
    (139,854 rows over 9,205 cells) for zero installs.  Generation is deterministic: the
    same strategy set applied to the same body under the same tools produces the same
    variants, so re-running it buys nothing but the compile bill.

    The fingerprint covers the generator/scorer source, the fixer vocabulary, the
    registered strategy and shape libraries, and the search budgets (a bigger budget is a
    different experiment, so it must not be served from the smaller one's answer).  It
    deliberately EXCLUDES `permute_effect`, which every permute run updates: including it
    would move the epoch every wave and the guard would never fire.

    Computed once per process per budget tuple; hashing eleven source files is ~10 ms
    against the minutes of compile it saves.
    """
    key = ",".join(str(b) for b in (budgets or ()))
    cached = _EPOCH_CACHE.get(key)
    if cached:
        return cached
    h = hashlib.sha1()
    # DEFECT #1102: the fingerprint hashed the BYTES of eleven modules, so a purely additive
    # change (a new optional kwarg whose default path is byte-identical) invalidated every
    # memo cell in the project and re-ran 1.6 M compiles for nothing. Fingerprint the DECLARED
    # generator version instead - a maintainer bumps it when a change alters what a trial
    # PRODUCES - and keep every input that is genuinely data (fixer vocabulary, strategy and
    # shape libraries, budgets). SFA_EPOCH_STRICT=1 restores the file hashing when a consumer
    # wants a paranoid answer.
    h.update(f"generator:{GENERATOR_VERSION}".encode())
    # THE SCORER AND THE CHAIN ARE INPUTS TOO, and GENERATOR_VERSION alone never covered
    # them: the repeat guard served verdicts measured by an older scorer as if they were
    # current.  Measured auto257_183614: main:fn_801A7764's body a253b11b, compiler GC/2.6,
    # flags `-opt nopropagation,nocse` and the same post chain scored seq 58.28 on
    # 2026-12-03 and 59.48 on 2026-12-04 (blocks 107 -> 102).  The pass found it only
    # because `lever_failure_memo`/`post_chain_memo` key on `post_chain_sig()`, which
    # stamps the scorer modules and every `w_*.py` fixer; the dispatch guard did not, and
    # 38,912 `lift` dispatches (1,014 units) plus 86k other stage dispatches were being
    # skipped as "generation is deterministic" under a scorer that had changed.  Defect
    # #2268.  Keep the two caches agreeing on what "the inputs changed" means: this one
    # signature is the fingerprint the chain already trusts.  It costs one epoch move now
    # (the settled verdicts were measured by older tools, so re-deriving them is the
    # point) and reopens automatically on the next real fixer/scorer change.
    h.update(post_chain_sig().encode())
    if (os.environ.get("SFA_EPOCH_STRICT") or "0") != "0":
        for rel in EPOCH_FILES:
            h.update(rel.encode())
            try:
                h.update((ROOT / rel).read_bytes())
            except OSError:
                h.update(b"missing")  # a tool that vanished is itself a change of inputs
    try:
        from handlers.protofast import FIXERS  # noqa: PLC0415
        h.update("|".join(sorted(FIXERS)).encode())
    except Exception:  # noqa: BLE001 - the fixer list is part of the fingerprint, not a gate
        pass
    # THE ORDER AND THE CLASS MAPS ARE INPUTS TOO.  Bumping GENERATOR_VERSION covers a logic
    # change, but adding a rung to CLOSE_TIER or a class to the lever/plan maps changes what a
    # trial produces without touching any frozen constant - and the repeat guard then serves
    # the OLD answer, so a sweep after a factory change measures nothing.  That is exactly what
    # happened between full_sweep4 and full_sweep6 (194 of 235 units "unchanged", 15.6 trials
    # each).  Hashing these three declarations is cheap, curated, and cannot invalidate the
    # whole corpus the way file hashing did (defect #1102).
    try:
        from handlers import protofast as _PF  # noqa: PLC0415
        h.update(("close:" + ",".join(getattr(_PF, "CLOSE_TIER", []) or [])).encode())
        h.update(("canon:" + ",".join(getattr(_PF, "CANONICAL_ORDER", []) or [])).encode())
        h.update(json.dumps(getattr(_PF, "_CLASS_FIXERS", {}), sort_keys=True).encode())
    except Exception:  # noqa: BLE001 - the plan tables are part of the fingerprint, not a gate
        pass
    try:
        h.update(json.dumps(RESIDUAL_LEVER, sort_keys=True).encode())
    except Exception:  # noqa: BLE001
        pass
    try:
        con = db.connect()
        try:
            for sql in ("SELECT COUNT(*), COALESCE(MAX(ts),0) FROM permute_strategy",
                        "SELECT COUNT(*), COALESCE(MAX(ts),0) FROM shape_store"):
                h.update(repr(tuple(con.execute(sql).fetchone())).encode())
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - no library rows is a valid (empty) signature
        pass
    h.update(key.encode())
    out = h.hexdigest()[:16]
    _EPOCH_CACHE[key] = out
    _record_epoch(out)
    return out


def _record_epoch(epoch: str) -> None:
    """Publish the current epoch so freshness is answerable from SQL (defect #1101).

    `candidate.inputs_epoch` is a float timestamp while `candidate_try.epoch` is this
    fingerprint, so "was this unit searched under the current inputs?" could only be answered
    by importing this module. The `candidate_freshness` view joins candidate to
    candidate_try and to the newest row here.
    """
    try:
        con = advisory_connect(1500)
        try:
            con.execute("CREATE TABLE IF NOT EXISTS inputs_epoch ("
                        "epoch TEXT PRIMARY KEY, ts REAL NOT NULL)")
            con.execute("INSERT OR REPLACE INTO inputs_epoch(epoch, ts) VALUES(?,?)",
                        (epoch, time.time()))
            # The freshness view lives here, not in db.SCHEMA: ensure_schema's marker check
            # skips the full script on an existing database, and adding the view to
            # _EXTRA_SCHEMA would put another write-lock no-op on every connection.
            con.execute(
                "CREATE VIEW IF NOT EXISTS candidate_freshness AS "
                "SELECT c.wave, c.unit, c.name, c.sha1, c.path, c.built, c.installable, c.ts, "
                "c.inputs_epoch AS candidate_epoch_ts, "
                "(SELECT e.epoch FROM inputs_epoch e ORDER BY e.ts DESC LIMIT 1) "
                "AS current_epoch, "
                "(SELECT MAX(t.epoch) FROM candidate_try t WHERE t.unit = c.unit) "
                "AS newest_tried_epoch, "
                "((SELECT MAX(t.epoch) FROM candidate_try t WHERE t.unit = c.unit) "
                " = (SELECT e.epoch FROM inputs_epoch e ORDER BY e.ts DESC LIMIT 1)) "
                "AS fresh, "
                "CASE WHEN (SELECT MAX(t.epoch) FROM candidate_try t WHERE t.unit = c.unit) "
                " = (SELECT e.epoch FROM inputs_epoch e ORDER BY e.ts DESC LIMIT 1) "
                "THEN 'searched under the current generator' "
                "ELSE 'STALE: last searched under an older generator/inputs epoch' END "
                "AS freshness "
                "FROM candidate c")
            con.commit()
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - publishing the epoch must never break a search
        pass


def current_wave_epoch(con) -> str:
    """The inputs epoch the NEXT pass will run under.

    DEFECT #2271 (auto260, 2026-12-04): `inputs_epoch` keys a trial on the search budgets
    as well as the toolchain, but `loop_state.searched_epoch` asked for the fingerprint
    with no budgets at all, so the two could never be equal.  Measured: auto260_193845
    wrote 3,714 candidate_try rows over 96 units under 3c547679513a6568 (budgeted) while
    the loop published 2d16d63d7966005c (budgetless) and reported
    searched_current_epoch: 0 - so the snapshot's "searched under the current inputs;
    exhausted until the toolchain changes" rule never fired, and every unit looked
    unsearched.  The budget tuple is not lost: `candidate_wave.params_json` stores exactly
    the knobs `run_unit` hashes.  Read the newest wave's key, so a toolchain change still
    moves the epoch (the units reopen) while an unchanged toolchain parks the units it
    really did exhaust.

    Falls back to the budgetless fingerprint when no wave row carries a key (old DBs and
    fixtures) - the previous behaviour, never a wrong "searched" answer.
    """
    import json as _json  # noqa: PLC0415

    try:
        row = con.execute(
            "SELECT params_json FROM candidate_wave "
            "ORDER BY COALESCE(finished, started) DESC LIMIT 1").fetchone()
        if row is not None and row[0]:
            p = _json.loads(row[0])
            budgets = (int(p.get("shape_budget", 48)),
                       int(p.get("spell_budget", 24)),
                       int(p.get("flag_budget", 5)),
                       int(p.get("compiler_budget", 4)),
                       int(p.get("rounds", 2)),
                       POST_EXTRA_BODIES)
            return inputs_epoch(budgets)
    except Exception:  # noqa: BLE001 - the caller must still get a usable fingerprint
        pass
    return inputs_epoch()


def prior_cells(unit: str, epoch: str) -> set:
    """The (stage, strategy, src_sha1) cells this unit already settled under `epoch`.

    One indexed read per unit (candidate_try_unit_ts), loaded before the ladder starts so
    the guard costs a set membership test rather than a query per dispatch.  Rows written
    before the epoch column existed carry '' and never match, so the first pass after this
    change re-runs everything once and records the answer under the new epoch.
    """
    if not epoch or not REPEAT_GUARD:
        return set()
    try:
        # Bounded like the other pre-search reads: this is an optimisation, and a lock
        # wait here would come out of the unit's search budget.  An empty set is the
        # correct degradation - it means "nothing is known to be a repeat".
        con = advisory_connect(5000)
        try:
            return {(r[0], r[1], r[2]) for r in con.execute(
                "SELECT stage, strategy, src_sha1 FROM candidate_try "
                "WHERE unit=? AND epoch=?", (unit, epoch))}
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - no history is "nothing is a repeat"
        return set()


def advisory_connect(timeout_ms: int = 2000):
    """A connection for writes whose LOSS is harmless, with a short lock wait.

    `db.connect()` sets busy_timeout=120000, which is right for the ledger and wrong for
    monitoring: a worker that blocks on the write lock inside an advisory upsert spends
    its whole per-unit budget waiting and then returns an empty result.  That is not
    hypothetical - a run_unit call under live factory contention returned after 120.1 s
    (the busy timeout to the second) with an empty ledger, no body and zero compiles:
    the deadline had already passed before the acquire loop began, so the unit's entire
    search was consumed by bookkeeping.  Two seconds is plenty for a row that only feeds
    factory_watch, and losing it costs nothing.
    """
    con = sqlite3.connect(db.DB_PATH, timeout=timeout_ms / 1000.0)
    con.row_factory = sqlite3.Row
    con.execute(f"PRAGMA busy_timeout={int(timeout_ms)}")
    return con


def _memo_flags_key(flags) -> str:
    """The spelling `body_measure` stores flags under (handlers.memo._flags_key)."""
    if isinstance(flags, str):
        return flags
    return " ".join(str(f) for f in (flags or []))


def _memo_cell(unit: str, sha1: str, compiler, flags, post: str):
    """The recorded measurement of THIS cell, or None when unknown or ambiguous.

    The exact-recipe lookup comes first.  It misses whenever the caller asked with
    `compiler=None` (every acquired body does) because the writer stored the EFFECTIVE
    compiler, so the fallback resolves the recipe from the cell list and serves it only
    when exactly one recipe is on file - two or more means the answer depends on which
    cell the caller meant, and guessing is how a lane gets a number it cannot reproduce.
    """
    try:
        from handlers import memo as MEMO  # noqa: PLC0415
    except Exception:  # noqa: BLE001 - no memo is a miss, never a failure
        return None
    try:
        row = MEMO.lookup(unit, sha1, compiler, flags, post)
    except Exception:  # noqa: BLE001
        row = None
    if row:
        return row
    try:
        cells = MEMO.cells(unit, sha1, post)
    except Exception:  # noqa: BLE001
        return None
    if not cells:
        return None
    want = _memo_flags_key(flags) if flags is not None else None
    picks = []
    for cell in cells:
        mw = cell.get("measured_with") or {}
        if compiler is not None and (mw.get("compiler") or "") != (compiler or ""):
            continue
        if want is not None and (mw.get("flags") or "") != want:
            continue
        picks.append(cell)
    recipes = {((c.get("measured_with") or {}).get("compiler") or "",
                (c.get("measured_with") or {}).get("flags") or "") for c in picks}
    if len(recipes) != 1:
        return None
    return picks[0]


def _memo_row(unit: str, src, hit, compiler, flags, post: str, sha1: str,
              text: str = ""):
    """A measure() row built from a memo hit, or None when the hit must not be served."""
    if not hit:
        return None
    if hit.get("size_equal") and _float(hit.get("seq_exact"), 0.0) >= MEMO_EXACT_SEQ:
        return None  # possibly installable: the verdict needs a real object
    mw = hit.get("measured_with") or {}
    size = hit.get("size") or {}
    # A recorded flag failure is a row with no candidate size: `body_sweep.one` writes
    # body_measure only for a built object, and `_memo_flag_failure` writes the zero row
    # for a flag set that produced none.  Serving that as built=True would tell the
    # ladder a recipe compiles when the project already measured that it does not.
    built = size.get("cand") is not None
    # `asm_block` is NOT in the memo, and skipping it would be a real regression: an asm
    # transcript scores 100% on the tuple, so `_admissible` would rank it above a
    # repairable 60% body and persist() would write asm_block=0 for it.  The check is a
    # regex over text we already read, so it costs nothing next to the compile it saved.
    asm_block = False
    if text:
        try:
            from asm_provenance import gate_text  # noqa: PLC0415
            g = gate_text(unit, text)
            # asm_block now means "an asm body with NO provenance" - a transcription. A block
            # the evidence says the developers wrote (SDK/MSL source, assembler-only opcode,
            # assembled object) is a legitimate reconstruction and must compete as installable.
            asm_block = bool(g["has_asm"] and not g["valid"])
        except Exception:  # noqa: BLE001 - same policy as body_sweep.one
            asm_block = False
    recorded_flags = (mw.get("flags") or "").split()
    row = {"unit": unit, "src": str(src), "src_sha1": sha1, "built": built,
           "memo_hit": True, "asm_block": asm_block,
           # Name the recipe that actually produced the tuple, so a persisted candidate
           # row is reproducible even when the caller asked with None.
           "compiler": compiler or mw.get("compiler"),
           "effective_compiler": mw.get("compiler"),
           "flags": flags if flags is not None else (recorded_flags or None),
           "effective_flags": mw.get("flags"),
           "size_equal": bool(hit.get("size_equal")),
           "multiset_equal": bool(hit.get("multiset_equal")),
           "seq_exact": hit.get("seq_exact"),
           "folded_exact": hit.get("folded_exact"),
           "positional_pct": hit.get("positional_pct"),
           "residual_blocks": hit.get("residual_blocks"),
           "section_gap": hit.get("section_gap"),
           "size": size,
           "installable": False,
           "not_installable": (
               ["memo: this cell is a recorded build failure; not re-compiled"]
               if not built else
               ["memo: text is not exact, so the install predicate was not re-run"])}
    if post:
        row["post"] = post
    return row


def memo_preview(unit: str, src, compiler: str | None = None, flags=None,
                 post: str = "", text: str | None = None) -> dict | None:
    """The memo-only row `measure()` would return for `src`, or None if it must compile.

    DEFECT #1604: `permute_run` materialised and compiled every generated variant even when
    `body_measure` already held the same (unit, sha1, recipe) verdict.  In auto146 that was
    9,814 distinct bodies and 92.2 % of the wave's CPU.  This is the SAME test `measure()`
    uses - `_memo_cell` plus `_memo_row` - so an installable body, an ambiguous recipe and an
    unproven asm block still go to the compiler.  No object is produced here: callers keep the
    source path so the downstream `measure()` serves the identical memo row.
    """
    fl = _flags(flags)
    if text is None:
        try:
            text = Path(src).read_text(errors="replace")
        except OSError:
            text = ""
    sha1 = hashlib.sha1(text.encode()).hexdigest() if text else ""
    if not sha1:
        return None
    hit = _memo_cell(unit, sha1, compiler, fl, post or "")
    return _memo_row(unit, src, hit, compiler, fl, post or "", sha1, text)


def measure(unit: str, src: str | Path, compiler: str | None = None,
            flags=None, post: str = "", reuse: bool = True) -> dict:
    """One install-identical measurement (body_sweep.one does the proof).

    MEMO-FIRST.  247,881 of 270,753 acquire trials (92%) measured a (unit, body) pair
    `body_measure` already held, at 0.81 s a trial - the factory was paying to recompile
    and re-diff bodies whose tuple it had already recorded.  `handlers.memo` IS that
    table (body_sweep.one writes it on every built cell), so the tuple was sitting there
    with no reader on the hot path.

    Two things are deliberately NOT served from the memo:
      * a body that could be installable (size-equal with seq at or above the exact bar),
        because `installable` is `unit_sections.verdict` over relocations, the symbol
        table and the extra sections - none of which the memo stores.  Serving that
        verdict from a cache would hand the installer a body nobody proved;
      * an ambiguous recipe.  The ladder asks with compiler=None while the memo recorded
        the EFFECTIVE compiler `prepare_candidate` resolved, so when more than one recipe
        is on file for the body, serving one would answer with another cell's numbers
        (the 52.57-vs-58.01 mismatch `memo.best_for` documents).

    Everything else is an indexed lookup, and the row says so: `memo_hit=True`.
    """
    fl = _flags(flags)
    pst = post or ""
    try:
        text = Path(src).read_text(errors="replace")
    except OSError:
        text = ""
    sha1 = _sha(text) if text else ""
    if reuse and MEMO_REUSE and sha1:
        row = _memo_row(unit, src, _memo_cell(unit, sha1, compiler, fl, pst),
                        compiler, fl, pst, sha1, text)
        if row is not None:
            return row
    row = BS.one((unit, str(src), compiler, fl, pst))
    row["src"] = str(src)
    row["src_sha1"] = sha1
    if pst:
        row["post"] = pst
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



CLOSE_REVERIFY_LIMIT = int(os.environ.get("SFA_CLOSE_REVERIFY") or 4)
# A text-exact-but-uninstallable body can be "packaging-closeable", but the tail chains
# (3 fixed rungs + chain_variant_sweep variants) are expensive and may never fix a body
# whose fresh verdict is a stale-metric trap.  Measured cf08: 326 CPU-s on
# main:auto_fn_8001915C_text (post-tail) for 0 improvement while the recorded text looked
# exact.  Cap the per-body tail spend so one stubborn cell cannot consume the unit budget.
CLOSE_TAIL_BUDGET = float(os.environ.get("SFA_CLOSE_TAIL_BUDGET") or 60.0)
# The proven install-yielding predicate was >=99: 102 installs / 354 tries.  Measured
# 2026-11-20 that the 95-99 band was never re-verified: 11 open units own such cells with
# stored source.  A bounded A/B over all 11 (SFA_CLOSE_MIN_SEQ=95, --shape/spell 0) bought
# 4 objective gains (main:auto_fn_800B2C9C_text 89.09 -> 98.72, main:fn_80199E38 96.75 ->
# 97.4, main:fn_801FCEC0 95.17 -> 95.65, main:auto_fn_80094654_text gained its block count)
# for ~200 s / 0 installs.  That beats another 0-net wave, so 95 is the default now;
# SFA_CLOSE_MIN_SEQ=99 restores the old purely-install-led gate.  Install verdicts are never
# served from memo, so a reverify is always a fresh install attempt.
CLOSE_MIN_SEQ = float(os.environ.get("SFA_CLOSE_MIN_SEQ") or 95.0)
# MEASURED auto141 (2026-11-21): after the age-gate fix (defect 1592) close dispatched in all
# four passes (152/121/140/107 trials, 3/5/10/16 stage-local improvements) for aggregate
# 0-net / 0 installable over 12,626 CPU-s.  The remaining front was 54 units / 158 cells and
# ZERO of those cells could beat their unit's best non-asm candidate on objective(): 112 were
# exactly equal, 46 dominated, and none of the equal ones had a higher folded_exact.  The 3-16
# "improvements" all ended at the prior seq (e.g. main:auto_fn_80012534_text 87.70 -> 87.70).
# A cell is an owed INSTALL verdict only while its measured tuple can still move the objective;
# once dominated it is a repeat compile that the memo has to discover the expensive way.
# SFA_CLOSE_ONLY_IMPROVING=0 restores the old spend-all-cells behaviour for A/B.
CLOSE_ONLY_IMPROVING = os.environ.get("SFA_CLOSE_ONLY_IMPROVING", "1") != "0"


def _closeable_bodies(unit: str, limit: int = CLOSE_REVERIFY_LIMIT) -> list[dict]:
    """Bodies the ledger ALREADY measured at retail's sequence, in the order to re-verify.

    THE CLOSE RULE THE LEDGER ALREADY PROVED.  A lane closed 54 units / 50 724 bytes with one
    predicate - `body_measure` has a row with `seq_exact >= 99 AND size_equal = 1` - and asked
    for it to be the first pass of every wave; it was still yielding when that lane ended.  The
    factory never ran it: `best_candidate` is built from `candidate` rows, and a 100 % cell in
    `body_measure` is not one.  22 open units are in exactly that state right now, e.g.
    main:auto_03_8001C51C_text has a 100.00/100.00 measured body (172 B, byte-identical under
    its recorded chain) while its best candidate row sits at 21.5 %.

    Every row returned here is cheap: the body's text comes from `w_cand_src` (the DB copy), the
    compile is memo-first, and the chain is the one that produced the 100 % cell.  What was
    missing is the INSTALL VERDICT - relocations, symbol table, extra sections - which the memo
    deliberately does not serve.  Rows with an empty `post` come first because they need no chain
    at all.
    """
    if limit <= 0:
        return []
    best_obj: tuple | None = None
    has_installable = False
    try:
        con = advisory_connect()
        try:
            # WINDOW ORDER (defect 1599, auto142 2026-11-21).  The objective gate below runs
            # AFTER this LIMIT, so the window must hold the highest-objective cells first.
            # `(post<>'')` used to lead, putting every no-chain cell ahead of a chain cell
            # regardless of score: at SFA_CLOSE_MIN_SEQ=70 the 12-row window for
            # main:fn_80174A94 was 12x 77.48 and its 7 cells at 100.0 were invisible (0 close
            # cells), while at 95 the WHERE removed the 77.48 rows and 7 survived.  Equally
            # mb01b:fn_15_2570 showed 12x 86.x -> 0 cells versus 95.99/95.77 -> 4 improving
            # cells.  That is why walking the ladder 95->70 SHRANK the live close front from
            # 11 cells to 3, and why auto142 spent 8 waves / ~35,000 CPU-s for 1 objective
            # gain.  Rank by objective()'s own fields (all rows here are size_equal=1);
            # chain cost is only a tiebreak between equal-scoring cells.
            rows = con.execute(
                "SELECT bm.sha1, bm.compiler, bm.flags, bm.post, bm.seq_exact, bm.folded_exact,"
                "       bm.multiset_equal, bm.blocks, bm.section_gap,"
                "       MAX(c.path) path, MAX(w.src) src "
                "FROM body_measure bm "
                "LEFT JOIN candidate c ON c.unit=bm.unit AND c.sha1=bm.sha1 "
                "     AND COALESCE(c.built,0)=1 AND COALESCE(c.asm_block,0)=0 "
                "LEFT JOIN w_cand_src w ON w.unit=bm.unit AND w.sha1=bm.sha1 "
                "WHERE bm.unit=? AND bm.size_equal=1 AND COALESCE(bm.seq_exact,0)>=? "
                "GROUP BY bm.sha1, bm.compiler, bm.flags, bm.post "
                "ORDER BY COALESCE(bm.multiset_equal,0) DESC, COALESCE(bm.seq_exact,0) DESC, "
                "         COALESCE(bm.folded_exact,0) DESC, COALESCE(bm.blocks,1000000) ASC, "
                "         COALESCE(bm.section_gap,0) ASC, (COALESCE(bm.post,'')<>''), "
                "         bm.ts DESC LIMIT ?", (unit, CLOSE_MIN_SEQ, int(limit) * 3)).fetchall()
            if CLOSE_ONLY_IMPROVING:
                # Only NON-asm rows define the tuple to beat: a transcript scores 100 % by
                # copying assembly and is refused by the install predicate (_admissible).
                for pr in con.execute(
                        "SELECT size_equal, multiset_equal, seq_exact, folded_exact,"
                        "       residual_blocks, COALESCE(installable,0) installable "
                        "FROM candidate WHERE unit=? AND COALESCE(asm_block,0)=0",
                        (unit,)).fetchall():
                    if pr["installable"]:
                        has_installable = True
                    o = objective(dict(pr))
                    if best_obj is None or o > best_obj:
                        best_obj = o
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - an empty list is not a failure
        return []
    out: list[dict] = []
    for row in rows:
        text = (row["src"] or "").strip()
        path = row["path"]
        if not text and path:
            cand = Path(path)
            if not cand.is_absolute():
                cand = ROOT / cand
            try:
                text = cand.read_text(errors="replace")
            except OSError:
                text = ""
        if not text:
            continue
        if CLOSE_ONLY_IMPROVING and best_obj is not None:
            cell_obj = objective({
                "size_equal": 1, "multiset_equal": row["multiset_equal"],
                "seq_exact": row["seq_exact"], "folded_exact": row["folded_exact"],
                "residual_blocks": row["blocks"], "section_gap": row["section_gap"]})
            # The one equal-objective cell that is worth compiling is a TEXT-EXACT body whose
            # unit has no installable row yet: the close stage's tail ladder (savereg_extab,
            # extab_fpstate, local_sym_alias, ...) is the only path to a packaging verdict.
            # All 24 historical closes with improved=0 were exactly this class (objective
            # [1,1,100,100,0,0]); main:__init_data still owns four such cells.  Everything
            # else with cell_obj <= best_obj is a measured duplicate and is dropped here, so
            # the same single predicate also removes it from _live_close_cell_stats and the
            # close-front reopen rather than spending a compile to memoize it again.
            tail_rescue = (not has_installable
                           and float(row["seq_exact"] or 0) >= 99.99)
            if cell_obj <= best_obj and not tail_rescue:
                continue
        out.append({"sha1": row["sha1"], "compiler": row["compiler"],
                    "flags": row["flags"], "post": row["post"] or "",
                    "seq_exact": row["seq_exact"], "folded_exact": row["folded_exact"],
                    "text": text})
        if len(out) >= limit:
            break
    return out


def _prior_best_body(unit: str, mode: str = "objective") -> dict | None:
    """The best body the ledger already knows for this unit, with its own recipe and chain.

    WHY THIS EXISTS
    ---------------
    `acquire` materialises what the corpus/donor/twin paths hold, which is NOT always the
    unit's best measured body: a lane's body can sit in a scratch path that never reached
    cand_store.  On a random 100-unit sample the factory then could not reproduce the prior
    best for 7 of the 25 units it finished (main:fn_801AB8C8 77.01 -> 55.29) and came out
    exactly equal on 18 more - so a run that found a genuinely better body still looked like
    "no improvement", and a run that started from a worse body regressed the ledger.
    Measuring this first makes a wave monotone: it begins where the last one ended.

    `mode='seq'` prefers the highest-sequence historical body as an alternate base even when
    objective ordering would pick a different (e.g. lower-seq, size-equal) body.
    """
    if mode == "seq":
        order = ("coalesce(seq_exact,-1) DESC, coalesce(folded_exact,-1) DESC, "
                 "size_equal DESC, coalesce(multiset_equal,-1) DESC, "
                 "coalesce(residual_blocks, 1000000) ASC")
        bm_order = ("coalesce(seq_exact,-1) DESC, coalesce(folded_exact,-1) DESC, "
                    "size_equal DESC, coalesce(multiset_equal,-1) DESC, "
                    "coalesce(blocks, 1000000) ASC")
    else:
        # THE SAME ORDER AS `objective()`: size, bag, sequence, folded, blocks.  With
        # only the first three, two bodies that tie on size/bag/seq were picked by row
        # order, and the loser could be the one with FEWER residual blocks - the body a
        # fixer can still close, and the only term the post gate now reads.
        order = ("size_equal DESC, coalesce(multiset_equal,-1) DESC, "
                 "coalesce(seq_exact,-1) DESC, coalesce(folded_exact,-1) DESC, "
                 "coalesce(residual_blocks, 1000000) ASC")
        bm_order = ("size_equal DESC, coalesce(multiset_equal,-1) DESC, "
                    "coalesce(seq_exact,-1) DESC, coalesce(folded_exact,-1) DESC, "
                    "coalesce(blocks, 1000000) ASC")
    con = advisory_connect()
    try:
        # DEFECT #1850: a candidate row records the body's sha1 but stores it under a
        # MUTABLE scratch path.  auto157_081145 adopted a size-equal body whose path had
        # been rewritten (recorded a3192537a5b8, file 04437ac54c29), could not compile it,
        # and fell back to a lower-objective seq body.  Verify the digest before adoption
        # and keep walking the ordered rows instead of trusting the first stale path.
        rows = con.execute(
            "SELECT path, sha1, compiler, flags, post FROM candidate "
            "WHERE unit=? AND built=1 AND path IS NOT NULL "
            f"ORDER BY {order} LIMIT 256", (unit,)).fetchall()
        for row in rows:
            p = Path(row[0])
            if not p.is_file():
                continue
            text = p.read_text(errors="replace")
            digest = _sha(text)
            if row[1] and digest != row[1]:
                continue
            text, suffix = body_text_suffix(text)
            return {"text": text, "suffix": suffix, "compiler": row[2],
                    "flags": row[3], "post": row[4] or "", "sha1": digest}
        # The corpus copy is content-addressed, so it survives a wave's scratch cleanup.
        module = unit.split(":", 1)[0]
        row2 = con.execute(
            "SELECT sha1, compiler, flags FROM body_measure WHERE unit=? "
            f"ORDER BY {bm_order} LIMIT 1", (unit,)).fetchone()
        if row2 and row2[0]:
            for suf in (".c", ".cp"):
                p = ROOT / "scratch" / "cand" / "corpus" / module / f"{row2[0][:12]}{suf}"
                if p.is_file():
                    text = p.read_text(errors="replace")
                    if _sha(text) != row2[0]:
                        continue
                    text, suffix = body_text_suffix(text)
                    return {"text": text, "suffix": suffix, "compiler": row2[1],
                            "flags": row2[2], "post": "", "sha1": _sha(text)}
    finally:
        con.close()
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
    # bodies and learned nothing from the last one.  Keep both objective-best and
    # highest-seq prior-wave bodies available (auto94: size-equal but lower-seq rows
    # crowded out higher-seq bases that still existed on disk/body_measure).
    for sql, kind in (
            ("SELECT best_src, best_pct FROM wall_atlas_unit "
             "WHERE module=? AND unit=?", "atlas"),
            ("SELECT path, seq_exact FROM candidate WHERE unit=? "
             "AND path IS NOT NULL ORDER BY size_equal DESC, folded_exact DESC, ts DESC "
             "LIMIT 2", "prior-wave"),
            ("SELECT path, seq_exact FROM candidate WHERE unit=? "
             "AND path IS NOT NULL ORDER BY COALESCE(seq_exact,-1) DESC, "
             "COALESCE(folded_exact,-1) DESC, size_equal DESC, ts DESC "
             "LIMIT 3", "prior-wave-seq")):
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
                    out.append({"text": txt, "suffix": pth.suffix or ".c",
                                "kind": "prior-wave" if kind.startswith("prior-wave") else kind,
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


# How many size-equal on-disk bodies the corpus source adds beyond the four the candidate
# window already reads.  Measured 2026-11-13: 430 open units hold 40,201 size-equal cells
# and the acquire stage sees at most four of them.  But the tail is NOT uniform: of the
# 7,551 bodies ranked 5th or worse, only 24 are at seq>=60 and 166 at seq>=40 - the rest
# are far from retail and would only add chain cost.  So the corpus is gated on the same
# near-enough band the shape stage uses (seq>=40), and the cap then rarely binds.
# Set SFA_CORPUS_BODIES=0 to restore the 4-row window.
CORPUS_BODIES = int(os.environ.get("SFA_CORPUS_BODIES") or 12)
CORPUS_MIN_SEQ = float(os.environ.get("SFA_CORPUS_MIN_SEQ") or 40.0)


CLIMB_ROOTS = ("scratch", "build/scratch", "build", ".")


def _climb_glob(sha: str, hint: str | None = None) -> Path | None:
    """Find a body file by its sha, CLIMBING the directory tree from the recorded hint.

    A recorded path is a hint, not a fact: `scratch/cand/<wave>/...` trees are reaped, and
    when they are, the body is still on disk somewhere else - an earlier wave, a lane's
    work dir, a `build/scratch/steps-*` tree.  So instead of trusting the hint or scanning
    the whole 1.25M-file corpus once, climb: the hint's own directory, then each ancestor,
    then the corpus roots, with one `**/<sha>.*` glob each and the first hit wins.

    A full scan of `scratch` was measured at 6.4 s for 1.25M files, so a per-unit blanket
    glob is affordable ONLY at the top; climbing means the common case (the body is a
    sibling of its recorded path) costs a directory listing.
    """
    if not sha or len(sha) < 8:
        return None
    seen: set[Path] = set()
    dirs: list[Path] = []
    if hint:
        h = Path(hint)
        if not h.is_absolute():
            h = ROOT / h
        d = h.parent
        while True:
            dirs.append(d)
            if d == ROOT or d.parent == d:
                break
            d = d.parent
    dirs.extend(ROOT / r for r in CLIMB_ROOTS)
    for d in dirs:
        if d in seen or not d.is_dir():
            continue
        seen.add(d)
        try:
            hits = sorted(d.glob(f"**/{sha}.*"))
        except OSError:
            continue
        for hit in hits:
            if hit.is_file() and hit.suffix in (".c", ".cp", ".cpp", ".cc", ".cxx"):
                return hit
    return None


def same_cell(a: dict, b: dict) -> bool:
    """True when two body rows describe the SAME measured cell: text + recipe + chain.

    Size equality is a property of the RECIPE, not of the text.  Measured on m5:fn_9_F18
    (2026-11-17): the prior-best body and its stored size-equal cell share sha1 d8996a18,
    but only `GC/1.3 -O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off` plus that cell's chain
    measured 565 B == retail.  A skip based on sha1 alone discarded the closing recipe.
    """
    def _sha_of(row):
        return str(row.get("src_sha1") or row.get("sha1") or "")

    def _comp_of(row):
        return str(row.get("compiler") or row.get("effective_compiler") or "")

    def _flags_of(row):
        return _flags(row.get("flags") or row.get("effective_flags")) or []

    return (_sha_of(a) == _sha_of(b) and _comp_of(a) == _comp_of(b)
            and _flags_of(a) == _flags_of(b)
            and str(a.get("post") or "") == str(b.get("post") or ""))


def _stored_size_equal_bodies(unit: str, limit: int = 2) -> list[dict]:
    """Stored bodies already measured at retail's .text length, chain INCLUDED.

    `_corpus_bodies` filters `post=''` so a fixer is never chained onto a fixer, but that
    filter also hides the exact body this pass needs: measured 2026-11-17,
    main:fn_801FA020 owns a size-equal body at seq 89.94 while its current best is 78.07,
    and the only thing that kept the corpus helper away from it was that its cell carried a
    post chain.  Re-measuring it with the SAME chain is a memo hit, so this is cheap and
    exact; the adoption test is the install tuple, not a positional pct.
    """
    if limit <= 0:
        return []
    out: list[dict] = []
    try:
        con = advisory_connect()
        try:
            rows = con.execute(
                "SELECT sha1, compiler, flags, post, seq, path, src FROM ("
                "  SELECT b.sha1, b.compiler, b.flags, b.post, b.seq_exact seq, "
                "         c.path, w.src, "
                "         ROW_NUMBER() OVER (PARTITION BY b.sha1 "
                "                            ORDER BY b.seq_exact DESC, b.ts DESC) rn "
                "  FROM body_measure b "
                "  LEFT JOIN candidate c ON c.unit=b.unit AND c.sha1=b.sha1 "
                "       AND COALESCE(c.built,0)=1 AND COALESCE(c.asm_block,0)=0 "
                "  LEFT JOIN w_cand_src w ON w.unit=b.unit AND w.sha1=b.sha1 "
                "  WHERE b.unit=? AND b.size_cand>0 AND b.size_retail>0 "
                "    AND b.size_cand=b.size_retail "
                ") WHERE rn=1 ORDER BY seq DESC LIMIT ?",
                (unit, int(limit) * 3)).fetchall()
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - an empty corpus is not a failure
        return []
    module, name = unit.split(":", 1)
    seen: set[str] = set()
    for row in rows:
        text, p = "", None
        if row["src"] and row["src"].strip():
            text = row["src"]
        if not text and row["path"]:
            cand = Path(row["path"])
            if not cand.is_absolute():
                cand = ROOT / cand
            try:
                text = cand.read_text(errors="replace")
                p = cand
            except OSError:
                text = ""
        if not text and row["path"]:
            # The recorded tree is often stale; the climb store still has the text by sha1.
            # Without this fallback a unit whose size-equal cell is only reachable through
            # `_climb_glob` reports no corpus body at all - measured on m5:fn_9_F18, which
            # owns two size-equal cells and got no adoption row in pass auto58_190926.
            p = _climb_glob(row["sha1"], row["path"])
            if p is not None:
                try:
                    text = p.read_text(errors="replace")
                except OSError:
                    text = ""
        if not text or not text.strip():
            continue
        digest = _sha(text)
        if digest in seen:
            continue
        seen.add(digest)
        if p is None:
            text, suffix = body_text_suffix(text)
            digest = _sha(text)
            p = CAND / "corpus" / module / f"{digest[:12]}{suffix}"
            p.parent.mkdir(parents=True, exist_ok=True)
            if not p.is_file() or p.read_text(errors="replace") != text:
                p.write_text(text)
        out.append({"sha1": digest, "path": str(p), "compiler": row["compiler"] or None,
                    "flags": row["flags"] or None, "post": row["post"] or "",
                    "seq": row["seq"]})
        if len(out) >= limit:
            break
    return out


# THE POST-CHAIN MEMO.  Measured on pass cf04 (2026-11-18): 37 of 41 plan chains were exact
# re-runs of a chain an earlier wave had already run on the same body (same unit, src_sha1 and
# strategy) - 4,288 CPU-s, 81 % of the post stage and 57 % of the whole pass - and none of the
# pass's 3 post improvements came from a re-run.  A chain is deterministic in (body text,
# recipe, requested fixers + order, the code and config the fixers read), so its answer is
# stored and served.  The re-measure that follows a chain stays memo-first in body_measure, and
# an exact body is never served from either memo (packaging compiles it for the verdict).
# SFA_POST_CHAIN_MEMO=0 disables it.
POST_CHAIN_MEMO = (os.environ.get("SFA_POST_CHAIN_MEMO") or "1") != "0"
POST_CHAIN_MEMO_KEYS = ("after_ok", "after_pct", "before_pct", "before_ok", "command",
                        "first_blocking_reason", "before_seq_exact", "after_seq_exact",
                        "after_folded_exact", "chain_did_nothing", "changed_fixers",
                        "applied_fixers", "fixes", "error")
# Everything a fixer chain's OUTPUT depends on beyond its own scripts (memo.fixer_sig covers
# tools/w_*.py, post_step, local_sym_alias and reloc_canon): defect #1334 recorded `all`
# drifting 88.61 -> 82.37 on one body+recipe, so the chain logic and the config it reads are
# part of the key.
POST_CHAIN_SIG_FILES = ("tools/mcp/handlers/protofast.py", "tools/mcp/handlers/lanes.py",
                        "tools/match.py", "tools/unit_sections.py", "tools/post_step.py",
                        "tools/link_alias.py", "tools/reloc_offset_alias.py",
                        "tools/autopost.py", "config/GF7E01/unit_post.json",
                        "config/GF7E01/symbols.txt", "config/GF7E01/splits.txt")
_POST_CHAIN_SIG: list[str] = []


def post_chain_sig() -> str:
    """Fingerprint of every input a chain's result depends on besides body and request."""
    if _POST_CHAIN_SIG:
        return _POST_CHAIN_SIG[0]
    h = hashlib.sha1(f"generator:{GENERATOR_VERSION}".encode())
    try:
        import handlers.memo as _MEMO  # noqa: PLC0415
        h.update(_MEMO.fixer_sig().encode())
    except Exception:  # noqa: BLE001 - without the fixer fingerprint the key is unique
        h.update(str(time.time()).encode())
    for rel in POST_CHAIN_SIG_FILES:
        try:
            st = (ROOT / rel).stat()
            h.update(f"{rel}:{st.st_size}:{int(st.st_mtime)}".encode())
        except OSError:
            h.update(f"{rel}:missing".encode())
    _POST_CHAIN_SIG.append(h.hexdigest()[:20])
    return _POST_CHAIN_SIG[0]


def post_chain_memo_key(unit: str, text: str, fixes, order: str, compiler, flags) -> str:
    """The cell a chain result belongs to; any input change gives a new key."""
    import json as _json  # noqa: PLC0415
    req = _json.dumps({"unit": unit, "src": _sha(text), "fixes": list(fixes or []) if
                       not isinstance(fixes, str) else [fixes], "order": order or "canonical",
                       "compiler": compiler or "",
                       "flags": normalise_flags(" ".join(_flags(flags) or [])),
                       "sig": post_chain_sig()}, sort_keys=True)
    return hashlib.sha1(req.encode()).hexdigest()


def _post_chain_memo_get(key: str) -> dict | None:
    import json as _json  # noqa: PLC0415
    try:
        con = advisory_connect()
        try:
            row = con.execute("SELECT result FROM post_chain_memo WHERE key=?",
                              (key,)).fetchone()
        finally:
            con.close()
    except sqlite3.Error:
        return None
    if not row:
        return None
    try:
        out = _json.loads(row[0])
    except ValueError:
        return None
    out["memo_hit"] = True
    return out


def _post_chain_memo_put(key: str, unit: str, result: dict) -> None:
    import json as _json  # noqa: PLC0415
    slim = {k: result.get(k) for k in POST_CHAIN_MEMO_KEYS if k in result}
    try:
        con = sqlite3.connect(str(ROOT / "scratch" / "data" / "project.db"), timeout=5)
        try:
            con.execute("CREATE TABLE IF NOT EXISTS post_chain_memo (key TEXT PRIMARY KEY, "
                        "unit TEXT, ts REAL, sig TEXT, result TEXT)")
            con.execute("INSERT OR REPLACE INTO post_chain_memo VALUES (?,?,?,?,?)",
                        (key, unit, time.time(), post_chain_sig(),
                         _json.dumps(slim, default=str)))
            con.commit()
        finally:
            con.close()
    except sqlite3.Error:
        pass  # a cache write must never fail a search


# FAILED-LEVER MEMO.  Measured auto118 (2026-11-20, 12 waves, 0 installable): word_climb
# burned 3,025.9 s over 20 tries / 0 improved and `close` burned 1,550.0 s over 62 tries /
# 0 improved.  Both re-did the SAME failed work every wave - the identical bodies appear 3-4
# times with identical verdicts (m8:fn_11_35E6C "67/132 -> 67/132" three times; the climb
# maximises equal .text words, which the ledger has repeatedly shown does not move seq_exact;
# main:fn_80174A94 was re-packaged 35 times / 1,248 s for a split/ownership artefact).  A body
# that a lever cannot move today does not become movable by re-paying for it in the next wave.
# The key carries post_chain_sig(), the fingerprint of the registered fixer set, so adding a
# fixer reopens every lever without a manual DB wipe (new knowledge reopens old walls).
# A change to HOW a lever scores/accepts invalidates its recorded failures even when the
# fixer registry (post_chain_sig) did not change.  Bump the entry when that happens: the
# 1->2 bump on word_climb is the 2026-11-20 acceptance-chain fix (the climb scored variants
# with the body's chain but measured the winner without it, so every gain was rejected).
LEVER_MEMO_EPOCH = {"word_climb": 2, "close": 1, "close_tail": 1}


def lever_failure_key(unit: str, lever: str, sig: str) -> str:
    import json as _json  # noqa: PLC0415
    req = _json.dumps({"unit": unit, "lever": lever, "sig": sig,
                       "epoch": post_chain_sig(),
                       "lever_epoch": LEVER_MEMO_EPOCH.get(lever, 1)}, sort_keys=True)
    return hashlib.sha1(req.encode()).hexdigest()


def _lever_failure_get(key: str) -> bool:
    try:
        con = advisory_connect()
        try:
            return con.execute("SELECT 1 FROM lever_failure_memo WHERE key=?",
                               (key,)).fetchone() is not None
        finally:
            con.close()
    except sqlite3.Error:
        return False


def _lever_failure_put(key: str, unit: str, lever: str, sig: str, detail: str = "") -> None:
    try:
        con = sqlite3.connect(str(ROOT / "scratch" / "data" / "project.db"), timeout=5)
        try:
            con.execute("CREATE TABLE IF NOT EXISTS lever_failure_memo ("
                        "key TEXT PRIMARY KEY, unit TEXT, lever TEXT, sig TEXT, "
                        "ts REAL, detail TEXT)")
            con.execute("INSERT OR REPLACE INTO lever_failure_memo VALUES (?,?,?,?,?,?)",
                        (key, unit, lever, sig, time.time(), str(detail)[:240]))
            con.commit()
        finally:
            con.close()
    except sqlite3.Error:
        pass  # a cache write must never fail a search


def word_climb_sig(best) -> str:
    """The body+recipe cell the climb scores; a changed body or toolchain reopens it."""
    if not best:
        return ""
    _comp = best.get("effective_compiler") or best.get("compiler") or ""
    _flg = normalise_flags(" ".join(_flags(best.get("effective_flags")
                                          or best.get("flags")) or []))
    return "|".join([str(best.get("src_sha1") or ""), str(_comp), _flg])


def word_climb_exhausted(unit: str, best) -> bool:
    return _lever_failure_get(lever_failure_key(unit, "word_climb", word_climb_sig(best)))


def word_climb_record_failure(unit: str, best, detail: str = "") -> None:
    sig = word_climb_sig(best)
    _lever_failure_put(lever_failure_key(unit, "word_climb", sig),
                       unit, "word_climb", sig, detail)


def memoised_post_chain(fn, counter: list | None = None):
    """Wrap protofast.post_chain so a repeated (body, recipe, request, inputs) cell is served."""
    if not POST_CHAIN_MEMO:
        return fn

    def _wrapped(unit, src, fixes=None, order="canonical", compiler=None, flags=None, **kw):
        if kw:
            return fn(unit, src, fixes=fixes, order=order, compiler=compiler, flags=flags, **kw)
        try:
            text = Path(src).read_text(errors="replace")
        except OSError:
            return fn(unit, src, fixes=fixes, order=order, compiler=compiler, flags=flags)
        key = post_chain_memo_key(unit, text, fixes, order, compiler, flags)
        hit = _post_chain_memo_get(key)
        if hit is not None:
            if counter is not None:
                counter[0] += 1
            return hit
        out = fn(unit, src, fixes=fixes, order=order, compiler=compiler, flags=flags)
        if isinstance(out, dict):
            _post_chain_memo_put(key, unit, out)
        return out
    _wrapped.__wrapped__ = fn
    return _wrapped


def compiler_installed(compiler: str | None) -> bool:
    """True when this tree can drive `compiler` (match.build's own predicate)."""
    if not compiler or "/" not in str(compiler):
        return False
    return (M.COMPILERS / str(compiler) / "mwcceppc.exe").is_file()


def corpus_row_as_body(hb: dict) -> dict:
    """A `_corpus_bodies` row in the shape the post stage's `body` has (`src`, `src_sha1`)."""
    out = dict(hb)
    out.setdefault("src", hb.get("path"))
    out.setdefault("src_sha1", hb.get("sha1") or "")
    if not out.get("src"):
        raise ValueError("corpus row has neither src nor path")
    return out


def corpus_chained_prefixes(unit: str) -> set[str]:
    """sha1[:8] of every stored body the post stage has ALREADY chained for this unit.

    The corpus window was documented as advancing ("each chained body leaves the window
    because the query returns post='' cells only"), but a chain never deletes the body's
    post='' row, so the same bodies came back every pass.  Measured 2026-11-18: 269
    (unit, body) pairs were chained in two or more waves; m8:fn_11_39544 re-chained the same
    eight bodies in auto68_090115 and cf01.  The ledger row `corpus-chain:<sha8>` is the
    record of the attempt, so it is the exclusion key.
    """
    try:
        con = advisory_connect()
        try:
            rows = con.execute(
                "SELECT DISTINCT substr(strategy, 14) FROM candidate_try "
                "WHERE unit=? AND stage='post' AND strategy LIKE 'corpus-chain:%'",
                (unit,)).fetchall()
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - no ledger means nothing to exclude
        return set()
    return {str(r[0]) for r in rows if r[0]}


# Stop the stored-body window after this many consecutive chains land on one tuple with no
# gain.  Measured 2026-11-18: in 58 of 74 historical (unit, wave) corpus windows every chain
# landed on one identical tuple; after three identical results the remaining five chains
# (~30 s each) have never changed the answer.  `SFA_CORPUS_CONVERGED=0` disables the stop.
CORPUS_CONVERGED_STREAK = int(os.environ.get("SFA_CORPUS_CONVERGED") or 3)


def corpus_window_converged(results: list, streak: int | None = None) -> bool:
    """True when the last `streak` stored-body chains gave one identical tuple and none took."""
    n = CORPUS_CONVERGED_STREAK if streak is None else streak
    if n <= 0 or len(results) < n:
        return False
    tail = [(r[0], r[1]) for r in results[-n:]]
    return not any(t for _, t in tail) and len({o for o, _ in tail}) == 1


def corpus_window_regressed(results: list, streak: int | None = None,
                            margin: float = 0.0) -> bool:
    """True when `streak` chains in a row took nothing and regressed past the incumbent.

    DEFECT #2234 (auto241_085820): the identical-objective guard above cannot stop a
    window whose donors regress by DIFFERENT amounts, so eight chains at 90.43 -> 90.17 /
    90.3 / 90.43 each paid 15-35 s for no install.

    DEFECT #2235 (auto242_092626): the original one-point margin left shallow regressions
    alive, so two units still paid nine chains each (42.21 -> 41.68 / 41.51 / 42.03 and
    85.05 -> 84.56 / 84.83 / 84.43).  Replaying all 13,512 ledger rows: a three-result
    streak STRICTLY below the incumbent saves 2,719 trials / 62,833 CPU-s and loses zero
    installable bodies; the one-point margin saved only 37,189 CPU-s.  Equal or improving
    results still reset the streak: a genuine tie can take on another objective field.
    """
    n = CORPUS_CONVERGED_STREAK if streak is None else streak
    if n <= 0 or len(results) < n:
        return False
    for row in results[-n:]:
        if len(row) < 4 or row[1]:
            return False
        seq = _float(row[2], 0.0)
        incumbent = _float(row[3], 0.0)
        if seq >= incumbent - margin:
            return False
    return True


def diverse_by_raw_tuple(rows: list, limit: int) -> list:
    """One row per distinct raw (seq_exact, folded_exact) signature, best folded first.

    A post chain is (near-)deterministic in the OBJECT, not the text: measured 2026-11-18 on
    m8:fn_11_39544, 163 unchained size-equal bodies fall into only 15 raw tuples, and the
    top-8-by-seq window drew all eight from ONE 52-body class (raw 36.49/76.25), so every
    chain landed on the same 87.64 and the pass improved nothing.  Six bodies drawn one per
    class instead chained to 87.45 / 87.64 / 88.03 / 88.42 (folded 88.80) - two beat the
    best.  The post fixers repair registers and words, so the raw FOLDED score is the better
    predictor of the chained result (76.83 folded -> 88.80) and leads the order.
    Rows are mappings with `seq` and `folded` keys; rows beyond one per class are kept as a
    tail so a small inventory still fills the window.
    """
    if limit <= 0:
        return []
    def _get(r, k):
        try:
            return r[k]
        except (KeyError, IndexError):
            return None

    def _score(r):
        return (round(float(_get(r, "seq") if _get(r, "seq") is not None else -1), 2),
                round(float(_get(r, "folded") if _get(r, "folded") is not None else -1), 2))

    ordered = sorted(rows, key=lambda r: (-_score(r)[1], -_score(r)[0]))
    head, tail, taken = [], [], set()
    for r in ordered:
        k = object_key(r)
        (tail if k in taken else head).append(r)
        taken.add(k)
    return (head + tail)[: max(limit, 0)]


def object_key(r) -> tuple:
    """Which compiled object a stored body row stands for.

    `obj_sha` (body_sweep's sections+relocs+symbols hash, persisted since 2026-11-18) when the
    row has one; otherwise the strongest proxy the older rows carry: the raw scores plus the
    opcode bag (`classes`).  Measured 2026-11-18 over every unchained size-equal body: 101,550
    bodies, 10,166 distinct (seq, folded) pairs, 12,608 distinct (seq, folded, pct, opcode bag)
    signatures - text variants of one object are counted once.
    """
    def _get(k):
        try:
            return r[k]
        except (KeyError, IndexError):
            return None
    obj = _get("obj_sha")
    if obj:
        return ("obj", str(obj))
    def _r(v):
        return round(float(v), 2) if v is not None else None
    return ("proxy", _r(_get("seq")), _r(_get("folded")), _r(_get("pct")),
            str(_get("classes") or ""))


def _corpus_bodies(unit: str, limit: int, seen: set[str],
                   max_gap: int = 0, diverse: bool = False,
                   skip_prefixes: set[str] | None = None) -> list[dict]:
    """Bodies this unit has ALREADY been measured with, from any source.

    `max_gap` switches from "size-equal bodies" to "the CLOSEST bodies that are not
    size-equal": `ABS(size_cand - size_retail) BETWEEN 1 AND max_gap`, nearest first.

    That mode exists because the fixers a post chain owns move ONE OR TWO WORDS. Measured
    2026-11-17 on wave factory10b: the chain was handed a body 248 bytes (62 words) short
    of retail while a body 7 bytes (2 words) short sat in the same ledger, because
    `size_equal` is a boolean and a 7-byte gap and a 248-byte gap both score 0 on it, after
    which the ranking falls through to `seq_exact` - where the 248-byte body wins 60.04 to
    43.62. A body two words from retail is the single most closable thing the project owns,
    and the post stage could not see it at all: this query returned `size_equal=1` only.
    

    `_stored_sources` asks `candidate` for its best FOUR rows by the progress tuple and
    stops there.  That is the right choice for picking a winner and the wrong choice for
    the POST chains and recombine, which want body DIVERSITY: two size-equal bodies can
    have very different residual shapes, and a fixer that cannot apply to the winner's
    text often applies cleanly to a runner-up.  Every body returned here is already
    measured (that is how it is known to be size-equal), so memo-first serves it for a
    dict lookup instead of a compile.

    WHERE THE TEXT COMES FROM, in order (measured 2026-11-15):
      1. `w_cand_src.src` - the DB holds the SOURCE TEXT of 266,016 measured bodies over
         all 1,206 open units.  This is the reliable copy: 50,196 size-equal cells have no
         file on disk at all, and a path that does exist today can be reaped tomorrow.
      2. the recorded `candidate.path`.
      3. `_climb_glob(sha, path)` - the recorded tree is often stale, so climb.
    84,107 of those DB bodies join a size-equal measurement over 386 units, against 869
    bodies reachable through `candidate.path` alone.  The gap is the point of this change:
    the chained-from-history corpus was 1 % of what the ledger actually knows.

    Ordered by the same tuple terms the acquire ranker uses, minus the one that is
    constant by construction (size_equal).  `post=''` keeps chained variants out: those
    are the post stage's own output and re-feeding them would chain a fixer onto a fixer.
    """
    if limit <= 0:
        return []
    out: list[dict] = []
    try:
        con = advisory_connect()
        try:
            if max_gap:
                gap_sql = ("ABS(COALESCE(b.size_cand,0)-COALESCE(b.size_retail,0)) "
                           "BETWEEN 1 AND ?")
                order_sql = ("MIN(ABS(COALESCE(b.size_cand,0)-COALESCE(b.size_retail,0))) ASC, ")
                args: tuple = (unit, int(max_gap))
            else:
                # Keep the acquire ranker's own criterion for the size-equal mode: a NULL
                # size row must not sneak in through a COALESCE'd gap of 0.
                gap_sql = "b.size_equal=1"
                order_sql = ""
                args = (unit,)
            # The diverse window must see every class, not the first 4*limit rows of the
            # biggest one, so it reads a wider slice and thins it in Python.
            fetch = int(limit) * (400 if diverse else 4)
            rows = con.execute(
                "SELECT b.sha1, b.compiler, b.flags, "
                "       MAX(c.path) path, MAX(w.src) src, "
                "       MAX(b.seq_exact) seq, MAX(b.folded_exact) folded, "
                "       MAX(b.pct) pct, MAX(b.classes) classes, MAX(b.obj_sha) obj_sha "
                "FROM body_measure b "
                "LEFT JOIN candidate c ON c.unit=b.unit AND c.sha1=b.sha1 "
                "     AND COALESCE(c.built,0)=1 AND COALESCE(c.asm_block,0)=0 "
                "LEFT JOIN w_cand_src w ON w.unit=b.unit AND w.sha1=b.sha1 "
                "WHERE b.unit=? AND COALESCE(b.post,'')='' AND " + gap_sql + " "
                "GROUP BY b.sha1 "
                "ORDER BY " + order_sql +
                "         COALESCE(MAX(b.multiset_equal),0) DESC, "
                "         COALESCE(MAX(b.seq_exact),-1) DESC, "
                "         COALESCE(MAX(b.folded_exact),-1) DESC "
                "LIMIT ?",
                args + (fetch,)).fetchall()
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - an empty corpus is not a failure
        return []
    skip = set(skip_prefixes or ())
    if skip:
        rows = [r for r in rows if str(r["sha1"] or "")[:8] not in skip]
    if diverse:
        rows = diverse_by_raw_tuple(rows, int(limit) * 4)
    module, name = unit.split(":", 1)
    for row in rows:
        text, p = "", None
        if row["src"] and row["src"].strip():
            text = row["src"]
        if not text and row["path"]:
            cand = Path(row["path"])
            if not cand.is_absolute():
                cand = ROOT / cand
            try:
                text = cand.read_text(errors="replace")
                p = cand
            except OSError:
                text = ""
        if not text and row["path"]:
            p = _climb_glob(row["sha1"], row["path"])
            if p is not None:
                try:
                    text = p.read_text(errors="replace")
                except OSError:
                    text = ""
        if not text or not text.strip():
            continue
        digest = _sha(text)
        if digest in seen:
            continue
        if p is None:
            # Materialise the DB text so the chain, which needs a FILE, can run on it.
            text, suffix = body_text_suffix(text)
            digest = _sha(text)
            if digest in seen or digest[:8] in skip:
                continue
            p = CAND / "corpus" / module / f"{digest[:12]}{suffix}"
            p.parent.mkdir(parents=True, exist_ok=True)
            if not p.is_file() or p.read_text(errors="replace") != text:
                p.write_text(text)
        elif digest[:8] in skip:
            continue
        seen.add(digest)
        flags = row["flags"]
        if _char_list_flags(flags):
            flags = _registered_flags(unit)
        out.append({"text": text, "suffix": p.suffix or ".c",
                    "kind": "corpus", "compiler": row["compiler"] or None,
                    "flags": flags or None, "score": 0.0,
                    "sha1": digest, "path": str(p)})
        if len(out) >= limit:
            break
    return out


def _donor_source(con: sqlite3.Connection, donor: str) -> tuple[Path | None, str]:
    """Resolve a donor unit's source file and return its text.

    DEFECT #2273 (auto261_202740, 2026-12-04): the donor and twin materialisers looked for
    `src/GF7E01/<name>.c` and nothing else.  The census records a module source at
    `src/GF7E01/<module>/<name>.c` and a C++ unit at `.cp`, so 160 of the 205 `twin_proof`
    donors named a file that does not exist and the transplant stage published nothing for
    them.  `unit.c_path` is the authoritative location; the derived paths are fallbacks for
    bodies that are not in the census yet.
    """
    module, _, name = donor.partition(":")
    name = name or module
    paths: list[str] = []
    try:
        row = con.execute(
            "SELECT c_path FROM unit WHERE module=? AND name=?", (module, name)).fetchone()
        if row and str(row[0] or "").strip():
            paths.append(str(row[0]).strip())
    except sqlite3.Error:
        pass
    for stem in (f"{module}/{name}", name):
        for suf in (".c", ".cp", ".cpp"):
            paths.append(f"src/GF7E01/{stem}{suf}")
    for rel in paths:
        p = Path(rel)
        if not p.is_absolute():
            p = ROOT / p
        if p.is_file():
            return p, p.read_text(errors="replace")
    return None, ""


def _rename_body(text: str, old: str, new: str) -> str:
    """Rename a donor's defined symbol to the target unit's name.

    DEFECT #2273: the materialisers carried `r"\\b"`, which is a regex for a literal
    backslash followed by `b`, so the rename never matched and the object defined the
    donor's symbol - `unit_sections` then refused the body for not defining the target.
    """
    if not old or not new or old == new:
        return text
    import re as _re  # noqa: PLC0415
    return _re.sub(r"\b" + _re.escape(old) + r"\b", new, text)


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
    # C1: donor search.  A donor's C is renamed to the target's symbol and tried.
    if os.environ.get("SFA_DONOR", "1") != "0":
        try:
            import donor_index as _DI  # noqa: PLC0415
            _con = advisory_connect()
            try:
                for donor, ov in _DI.donors_for(_con, unit, limit=3):
                    _, dname = donor.split(":", 1) if ":" in donor else ("", donor)
                    sp, text = _donor_source(_con, donor)
                    if sp is None or not text.strip():
                        continue
                    # rename the donor's defined function to the target's name
                    text = _rename_body(text, dname, name)
                    text = text.rstrip() + "\n"
                    suffix = sp.suffix if sp.suffix in (".c", ".cp", ".cpp", ".cc") else ".c"
                    sha = _sha(text)
                    if sha in seen:
                        continue
                    seen.add(sha)
                    out.append({"text": text, "suffix": suffix, "kind": "donor",
                                "compiler": None, "flags": None, "score": 0.0,
                                "sha1": sha,
                                "path": str(_write(wave, module, name, text, suffix))})
            finally:
                _con.close()
        except Exception:  # noqa: BLE001
            pass
    # Twin proof: an open unit that shares a sib_body cluster with an installed unit
    # can try that unit's body first.  The bytes are identical, so the proof travels
    # with the cluster - but the twin still has to pass unit_sections on its own object.
    if os.environ.get("SFA_TWIN_PROOF", "1") != "0":
        try:
            import twin_proof as _TP  # noqa: PLC0415
            _con = advisory_connect()
            try:
                for donor in _TP.donors_for(_con, unit):
                    _, dname = donor.split(":", 1) if ":" in donor else ("", donor)
                    sp, text = _donor_source(_con, donor)
                    if sp is None or not text.strip():
                        continue
                    # The proof is that the BYTES match; the object still has to define the
                    # TARGET's symbol, so the donor's name is renamed exactly as in C1.
                    text = _rename_body(text, dname, name)
                    text = text.rstrip() + "\n"
                    suffix = sp.suffix if sp.suffix in (".c", ".cp", ".cpp", ".cc") else ".c"
                    sha = _sha(text)
                    if sha in seen:
                        continue
                    seen.add(sha)
                    out.append({"text": text, "suffix": suffix, "kind": "twin",
                                "compiler": None, "flags": None, "score": 0.0,
                                "sha1": sha,
                                "path": str(_write(wave, module, name, text, suffix))})
            finally:
                _con.close()
        except Exception:  # noqa: BLE001 - twin proof is advisory
            pass
    # B1: body_corpus first (materialised), then the live query as fallback.
    _bc_done = False
    if os.environ.get("SFA_BODY_CORPUS", "1") != "0":
        try:
            import body_corpus as _BC  # noqa: PLC0415
            _con = advisory_connect()
            try:
                for r in _BC.corpus_for(_con, unit, CORPUS_BODIES):
                    if (r.get("sha1") or "") in seen:
                        continue
                    p = Path(r.get("path") or "")
                    if not p.is_absolute():
                        p = ROOT / p
                    if not p.is_file():
                        continue
                    # DEFECT #2273: `+ "\\n"` appended a literal backslash and `n`; every
                    # materialised corpus body then failed with "Error: " at its last line
                    # (probe: main:auto_fn_800ED048_text corpus built=False, fixed=True
                    # [1,0,18.02,41.28]).  A real newline is what the compiler needs.
                    text = p.read_text(errors="replace").rstrip() + "\n"
                    suffix = p.suffix or ".c"
                    sha = _sha(text)
                    if sha in seen:
                        continue
                    seen.add(sha)
                    out.append({"text": text, "suffix": suffix,
                                "kind": "corpus", "compiler": r.get("compiler"),
                                "flags": (r.get("flags") or "").split() or None,
                                "score": 0.0, "sha1": sha,
                                "path": str(_write(wave, module, name, text, suffix))})
                    _bc_done = True
            finally:
                _con.close()
        except Exception:  # noqa: BLE001
            _bc_done = False
    if not _bc_done:
        for row in _corpus_bodies(unit, CORPUS_BODIES, seen):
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
    text = target.read_text(errors="replace")
    # B6: apply the scaffold repair loop before measuring, so the lifted body
    # compiles when the dominant error class is one the repair owns.
    if os.environ.get("SFA_ERROR_RULES", "1") != "0":
        try:
            import lift_scaffold as _LS  # noqa: PLC0415
            ok, repaired, _ctx, _log = _LS.repair(
                text, target, "GC/2.6", ["-Iinclude", "-Iinclude/libc"])
            if ok and repaired:
                text = repaired
                target.write_text(text)
        except Exception:  # noqa: BLE001 - repair is advisory
            pass
    # C2: inject synthesized prototypes for callees the body references.
    if os.environ.get("SFA_PROTO_SYNTH", "1") != "0":
        try:
            import proto_synth as _PS  # noqa: PLC0415
            import re as _re  # noqa: PLC0415
            _con = advisory_connect()
            try:
                callees = set(_re.findall(r"\\b([A-Za-z_][A-Za-z0-9_]*)\\s*\\(", text))
                lines = []
                for c in callees:
                    p = _PS.protos_for(_con, c)
                    if p:
                        lines.append(p["proto"])
                if lines:
                    text = "\\n".join(lines) + "\\n" + text
                    target.write_text(text)
            finally:
                _con.close()
        except Exception:  # noqa: BLE001
            pass
    text = text.rstrip() + "\n"
    body = {"text": text, "suffix": ".c", "kind": "lift", "compiler": None,
            "flags": None, "score": 0.0, "sha1": _sha(text), "path": str(target)}
    # C3: THE COMPILER MATRIX.  m2c produces ONE spelling, and a unit whose only body is
    # that spelling can never get past "compile": the pass selects it, measures nothing, and
    # records a compile blocker forever.  That made 22 open units reachable in name only.
    # lift_batch.one() lifts, repairs the dominant compile error, and measures every
    # compiler x flag set, keeping the best draft in cand_store - so this pass (and every
    # later one) has a body that at least COMPILES, which is what makes the shape/lift/post/
    # recipe ladder reachable for it.  It is the last rung on purpose: it is the expensive
    # one, and a unit with any stored/donor/twin/corpus body returned before this point.
    if os.environ.get("SFA_LIFT_MATRIX", "1") != "0":
        try:
            import lift_batch as _LB  # noqa: PLC0415
            draft = _LB.one((module, name))
            if draft and draft.get("src") and Path(draft["src"]).is_file():
                dtext = Path(draft["src"]).read_text(errors="replace").rstrip() + "\n"
                if _sha(dtext) != body["sha1"]:
                    body_mat = {"text": dtext,
                                "suffix": Path(draft["src"]).suffix or ".c",
                                "kind": "lift_matrix",
                                "compiler": draft.get("compiler"),
                                "flags": draft.get("flags"), "score": 0.0,
                                "sha1": _sha(dtext), "path": draft["src"]}
                    return [body, body_mat]
        except Exception:  # noqa: BLE001 - a failed matrix is data, like a failed lift
            pass
    return [body]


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
                  compiler: str | None = None, flags=None,
                  collect: list[dict] | None = None,
                  seq_anchor: float | None = None) -> dict | None:
    """Measure variant paths and keep the best; appends one ledger row per variant.

    `tried` holds the source digests already measured for this unit, so a second
    round of the same strategy does not pay for a third compile of a body it has
    already seen.  `collect`, when provided, receives built non-exact rows so later
    lever stages in the same run can use them as alternate bases.  Returns the best
    row reached.
    """
    tried = tried if tried is not None else set()
    collect_shas = {str(r.get("src_sha1") or "") for r in (collect or [])}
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
        if compiles is not None and not row.get("memo_hit"):
            # Counted AFTER the measure: a memo hit is a dict lookup, not a compile, and
            # counting it up front inflated every cost-per-compile figure by the repeat
            # rate (247,881 of 270,753 acquire trials were re-measurements).
            compiles[0] += 1
        improved = _better(row, best)
        if improved and seq_anchor is not None and not _is_exact(row):
            try:
                if float(row.get("seq_exact") or -1.0) < float(seq_anchor) - 10.0:
                    improved = False
            except Exception:
                pass
        if improved:
            best = row
        if collect is not None and row.get("built") and not _is_exact(row):
            sha = str(row.get("src_sha1") or digest or "")
            if sha and sha not in collect_shas:
                collect_shas.add(sha)
                collect.append(row)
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


def _prior_wall_note(prior: dict, best: dict | None) -> str:
    """Measured prior wall advice, minus labels the current body disproves.

    auto207_082249: three size_equal=1 / multiset_equal=1 bodies at 94-97% still
    carried `wall no-compiling-body` from the wall atlas, a contradiction - that
    wall means NO candidate reproduces retail's .text length.  They burned 351
    trials / 1,297 CPU-s for 0 gains.  Drop the stale label so the visible lever
    names the real residual work; size-unequal bodies keep the measured advice.
    """
    wall = str((prior or {}).get("wall") or "")
    fixers = (prior or {}).get("fixers") or []
    if not wall or not fixers:
        return ""
    if (wall.lower() == "no-compiling-body" and best
            and best.get("size_equal") and best.get("multiset_equal")):
        return ""
    return f" | wall {wall}: {', '.join(str(f) for f in fixers[:3])}"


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


def claim_stale_seconds() -> float:
    """The project's own idle-claim window, read not re-derived.

    `handlers.protofast.BEAT_STALE_MINUTES` (15) is what `lane_reap` and `lane_claims`
    already use to call a lease `idle`, so the factory and the lease machinery agree on
    when a claim is a reservation rather than work in progress.
    """
    try:
        from handlers.protofast import BEAT_STALE_MINUTES  # noqa: PLC0415
        return float(BEAT_STALE_MINUTES) * 60.0
    except Exception:  # noqa: BLE001 - fall back to the documented default
        return 900.0


def claimed_units(con, idle_too: bool = False) -> set[str]:
    """Units a lane is ACTIVELY holding (`idle_too` adds reserved-but-silent ones).

    One definition, shared by selection and the in-search guard: they must agree, or
    selection hands a worker a unit the guard then refuses and the pass burns its budget
    writing `skipped_claimed` rows.  `lane_beat(lane)` beats EVERY claim a lane holds, so
    a claim whose beat has gone stale is not a lane mid-unit - it is a bulk reservation
    with no holder working it.  Measured 2026-11-13: three lanes reserved 1,464 of the
    1,474 open units with a 24-hour TTL and never beat, which idled a default sweep
    entirely (and made candidate_factory --self-test report 11 empty selections).
    """
    now = time.time()
    if idle_too:
        sql, args = "SELECT unit FROM lane_claim WHERE expires_at>?", (now,)
    else:
        sql, args = ("SELECT unit FROM lane_claim WHERE expires_at>? "
                     "AND COALESCE(beat,0)>=?"), (now, now - claim_stale_seconds())
    try:
        return {r[0] for r in con.execute(sql, args)}
    except Exception:  # noqa: BLE001 - no claim table is "nothing is claimed"
        return set()


def claimed_by_lane(unit: str, own_lane: str = "", idle_too: bool = False) -> str:
    """The lane ACTIVELY holding a lease on this unit, or "".

    `own_lane` is the caller's own lane: a lane searching ITS OWN claimed unit must not be
    refused (the orchestrator's lane_claim makes every wave unit claimed, so without this a
    lane could not search any unit it was given - lane233 #699).

    Selection already skips live leases, but a lane can claim a unit after the pass started;
    the search would then spend its budget on work the lane is doing at the same time (and its
    candidate row could later be submitted over the lane's). Re-check at the unit.

    `idle_too` restores the old "any unexpired lease" rule for a caller that must respect a
    reservation it is not working (the lane-scoped pass passes --include-claimed instead).
    """
    try:
        con = db.connect()
        try:
            now = time.time()
            if idle_too:
                row = con.execute(
                    "SELECT lane FROM lane_claim WHERE unit=? AND expires_at > ?",
                    (unit, now)).fetchone()
            else:
                row = con.execute(
                    "SELECT lane FROM lane_claim WHERE unit=? AND expires_at > ? "
                    "AND COALESCE(beat,0) >= ?",
                    (unit, now, now - claim_stale_seconds())).fetchone()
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
            try:
                # `_timed_measure` is a closure inside run_unit and is not visible at module
                # scope; use the module-level `measure`, counting a real compile only.
                row = measure(unit, str(path), comp, fl)
            except Exception:  # noqa: BLE001 - a bad merge is data
                continue
            if not row.get("memo_hit"):
                compiles[0] += 1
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


def skip_still_holds(skip_sha: str, body: dict | None) -> bool:
    """Does a body-scoped stage skip still apply to the body in hand?

    DEFECT #2269 (auto258, 2026-12-04): the forced-pass wall skip was priced on the body
    the factory selected, then held for the whole pass - so the new body a wall's rungs
    exist to create was denied the last mile.  A skip with no sha is unconditional (the
    legacy #2256 behaviour); a skip WITH a sha holds only while `best` is that same body.
    An empty or unknown current sha keeps the skip, because there is nothing new to chain.
    """
    want = str(skip_sha or "").strip().lower()
    if not want:
        return True
    if not body:
        return True
    cur = str(body.get("src_sha1") or body.get("sha1") or "").strip().lower()
    return (not cur) or cur == want


def run_unit(unit: str, wave: str = "cand", budget_s: float = 600.0,
             shape_budget: int = 48, spell_budget: int = 16,
             deep: bool = True, jobs: int = 2,
             compiled: list[str] | None = None, rounds: int = 2, flag_budget: int = 12,
             compiler_budget: int = 8,
             priors: dict | None = None, tu_ready: dict | None = None,
             allow_claimed: bool = False, own_lane: str = "",
             stages: list[str] | None = None,
             skip_stages: list[str] | None = None,
             skip_stages_sha1: str = "") -> dict:
    """Search one unit.  Returns the candidate row the caller should persist.

    `stages` / `skip_stages` name the ladder blocks a caller wants (`acquire`, `lift`,
    `cpp`, `recipe`, `flags`, `shape`, `post`, `climb`, `word_climb`, `anneal`).  A
    companion loop that has
    already proved a block cannot pay for this unit skips it instead of paying for it
    again; the default (both None) runs every block exactly as before, so the factory is
    unaffected unless it asks.  `acquire` is never skippable: without a body the later
    blocks have nothing to work on.

    `rounds` is how many times the shape ladder may re-run on its own winner;
    `priors` is the caller's precomputed evidence (measured fixer yield and the
    reuse wall per unit), passed in rather than read here so a worker does not
    re-scan the ledger for every unit.  `tu_ready` is the caller's TU profile;
    when omitted it is skipped, because a per-unit lookup of a 4804-member TU is
    the one cost the factory must pay once, not once per unit.

    `skip_stages_sha1` scopes a skip to one body (DEFECT #2269).  The factory's wall
    skip was priced on the body it selected, then held for the whole pass, so a rung
    that produced a new body (the only body a wall can be reopened by) was denied the
    last mile.  When a sha is given the skip applies only while `best` is still that
    body; a new sha disarms it and the skipped stages run.
    """
    started = time.time()
    deadline = started + max(30.0, float(budget_s))
    _only = {str(x).strip().lower() for x in (stages or []) if str(x).strip()}
    _skip = {str(x).strip().lower() for x in (skip_stages or []) if str(x).strip()}
    _skip_sha = str(skip_stages_sha1 or "").strip().lower()

    def _skip_armed() -> bool:
        """A sha-scoped skip only holds while the ladder is still on the walled body."""
        return skip_still_holds(_skip_sha, best)

    def _stage_on(name: str) -> bool:
        """Should this ladder block run?  `stages` is an allow-list, `skip` wins."""
        if name in _skip and _skip_armed():
            return False
        return (not _only) or (name in _only)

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
    # Every body that compiled during acquire, winner or not.  The post stage chains
    # the best one and then the nearest alternates from here (see POST_EXTRA_BODIES).
    acquired_rows: list[dict] = []
    source_kind = ""
    compiles = [0]

    # THE REPEAT GUARD.  Two thirds of every trial this factory ever ran was an exact
    # repeat of one it had already settled (1,233,113 rows, 411,651 distinct cells), and
    # the expensive part of a repeat is not the measurement - memo-first handles that -
    # it is the GENERATION: permute_run and the m2c matrix each compile every variant
    # they produce before the ladder ever sees a path.  So the guard sits at the
    # dispatch, keyed on the generator's INPUTS (strategy set + base body), and the
    # marker row is written only after the call returns: a dispatch the budget cut short
    # leaves no marker and is retried next wave instead of being skipped forever.
    epoch = inputs_epoch((shape_budget, spell_budget, flag_budget, compiler_budget,
                          rounds, POST_EXTRA_BODIES))
    prior = prior_cells(unit, epoch)
    skipped = [0]
    memo_hits = [0]
    chain_memo_hits = [0]   # post_chain cells served from post_chain_memo
    cache_hits = [0]

    def _is_dispatched(stage: str, key: str, sha: str) -> bool:
        """True when this exact dispatch already completed under this epoch (no ledger side effect)."""
        return bool(prior and (stage, f"dispatch:{key}", sha) in prior)

    def _repeat(stage: str, key: str, sha: str) -> bool:
        """True when this exact dispatch already completed under this epoch."""
        if not _is_dispatched(stage, key, sha):
            return False
        skipped[0] += 1
        ledger.append({
            "stage": stage, "strategy": f"skipped-repeat:dispatch:{key}",
            "built": False, "objective": list(objective(best)) if best else [],
            "improved": False, "installable": False, "cost_s": 0.0,
            "verdict": (f"already run on this body under epoch {epoch}; generation is "
                        f"deterministic, so the variants and their scores are unchanged")
            [:300],
            "src_sha1": sha, "epoch": epoch})
        return True

    def _mark_dispatch(stage: str, key: str, sha: str, why: str = "") -> None:
        """Record that a dispatch COMPLETED, which is what makes it skippable later."""
        ledger.append({"stage": stage, "strategy": f"dispatch:{key}", "built": False,
                       "objective": list(objective(best)) if best else [],
                       "improved": False, "installable": False, "cost_s": 0.0,
                       "verdict": (why or "dispatch completed")[:300],
                       "src_sha1": sha, "epoch": epoch})

    # How many alternate acquired bodies to try when a lever's dispatch on the best
    # body is exhausted.  Measured auto73_174135 (2026-11-18): word levers repeated on
    # the same best-body sha and produced 0 improvement while other built bodies existed;
    # trying undispatched alternates creates genuinely new (stage,key,sha) work.
    # auto75/auto76 showed dispatches on alternates ran but yielded 0 net improvement
    # with default 3, so allow broader coverage (deadline/budget still bounds cost).
    # auto88_110919: 0 net improvement with active lever dispatches -> probed 8;
    # auto90 passes (114038/115634) still 0 net with higher cost, so settle on 6
    # viable alternates per key (deadline/budgets still bound cost).
    LEVER_ALT_BASES = int(os.environ.get("SFA_LEVER_ALT_BASES", "6"))

    def _lever_bases(limit: int | None = None) -> list[dict]:
        """Alternate bases for source levers when `best`'s dispatch is exhausted.

        `acquired_rows` holds other built, measured bodies for this unit; running a
        deterministic lever on a different base sha is new work because the repeat key
        is (stage,strategy,sha).  Prefer bodies that are both high-quality and
        structurally different from the current best (diverse seq/block profile) so a
        saturated best does not bias exploration toward near-duplicates.
        """
        if not best or not acquired_rows:
            return []
        if limit is None:
            limit = LEVER_ALT_BASES
        best_sha = best.get("src_sha1") or ""
        bseq = float(best.get("seq_exact") or 0.0)
        bblk = int(best.get("residual_blocks") or 0)
        # unique alternates, excluding the current best body.  Prefer bodies that are
        # diverse from best but still viable (too-far bases rarely produce levers that
        # beat a strong historical best).
        seen_sha = {best_sha}
        uniq = []
        seq_floor = bseq - 30.0
        for r in acquired_rows:
            sha = r.get("src_sha1") or ""
            src = r.get("src")
            if not sha or sha in seen_sha or not src:
                continue
            seen_sha.add(sha)
            seq = float(r.get("seq_exact") or 0.0)
            if seq < seq_floor and seq_floor > 0:
                continue
            uniq.append(r)
        # if the viability floor filtered everything out, fall back to any alternates
        if not uniq:
            seen_sha = {best_sha}
            for r in acquired_rows:
                sha = r.get("src_sha1") or ""
                src = r.get("src")
                if not sha or sha in seen_sha or not src:
                    continue
                seen_sha.add(sha)
                uniq.append(r)

        lim = max(0, int(limit))
        if not uniq or lim == 0:
            return []

        def _diversity(r: dict) -> float:
            seq = float(r.get("seq_exact") or 0.0)
            blk = int(r.get("residual_blocks") or 0)
            return abs(seq - bseq) + 0.01 * abs(blk - bblk)

        # Mix: try some high-quality bases and some diverse ones so lever dispatches
        # do not over-focus on near-duplicates of the current best.
        by_quality = sorted(uniq, key=lambda r: (objective(r), _diversity(r)), reverse=True)
        by_diverse = sorted(uniq, key=lambda r: (_diversity(r), objective(r)), reverse=True)
        n_q = (lim + 1) // 2
        picked: list[dict] = []
        seen_pick: set[str] = set()

        def _add(rs: list[dict], need: int) -> None:
            for r in rs:
                if len(picked) >= need:
                    break
                sha = r.get("src_sha1") or ""
                if not sha or sha in seen_pick:
                    continue
                seen_pick.add(sha)
                picked.append(r)

        _add(by_quality, n_q)
        _add(by_diverse, lim)
        if len(picked) < lim:
            _add(by_quality, lim)
        return picked[:lim]

    def _timed_measure(src, compiler=None, flags=None, post=""):
        row = measure(unit, src, compiler, flags, post)
        # A memo hit is a dict lookup, not a compile.  Counting it inflated `compiles`
        # (and every cost-per-compile figure derived from it) by the whole repeat rate.
        if row.get("memo_hit"):
            memo_hits[0] += 1
        else:
            compiles[0] += 1
            if row.get("cached"):
                cache_hits[0] += 1
        return row
    def _stored_body_chains(best, incumbent, body_sha1, chain, fixers,
                            improved_by_all, body, chain_fn, chain_spend,
                            post_t0_, limit_deadline):
        """Chain this unit's stored, never-chained bodies; independent of the primary gate.

        DEFECT #1906: this lever used to live inside the `post_allowed(body)` branch of
        `run_unit`'s body loop.  A best body with residual_blocks>0 emitted one `skipped-far`
        row and `continue`d past it, so the historically best stage (23/25 improved) was
        unreachable on exactly the units that own the most unchained bodies.  Measured on
        auto165_200700: 50/50 skipped-far, 0 corpus chains, 817.5 s, 0 gains.  The gate
        prices the PRIMARY body; this lever experiments on OTHER bodies and must run even
        when the primary one is refused.
        """
        if (chain.get("after_ok") or _is_exact(incumbent or best)
                or time.time() >= limit_deadline):
            return chain, fixers, improved_by_all, body, False
        _unit_chain = ""
        try:
            _q = advisory_connect().execute(
                "SELECT strategy FROM candidate_try WHERE unit=? AND stage='post' "
                "AND improved=1 AND strategy NOT LIKE 'rung:%' "
                "AND strategy NOT LIKE 'corpus-chain:%' AND strategy NOT LIKE 'alt%' "
                "AND strategy<>'' ORDER BY ts DESC LIMIT 1", (unit,)).fetchone()
            _unit_chain = (_q[0] if _q else "") or ""
        except sqlite3.Error:
            _unit_chain = ""
        _corpus_fixes = [_unit_chain] if _unit_chain else ["all", "close"]
        _corpus_seen: list[tuple] = []
        _took_any = False
        for hb in _corpus_bodies(unit, POST_CORPUS_BODIES,
                                 {body_sha1}, diverse=True,
                                 skip_prefixes=corpus_chained_prefixes(unit)):
            # #2236: a take resets both streak guards; cap the window itself so a donor
            # run that keeps taking micro gains cannot spend the whole unit budget.
            if (chain.get("after_ok") or time.time() >= limit_deadline
                    or 0 < CORPUS_WINDOW_MAX_CHAINS <= len(_corpus_seen)):
                break
            try:
                _ht = chain_fn(f"corpus:{str(hb.get('sha1') or '')[:8]}",
                               unit, hb["path"], fixes=_corpus_fixes,
                               order="explicit", compiler=hb.get("compiler"),
                               flags=_flags(hb.get("flags")))
            except Exception:  # noqa: BLE001 - a refused body is not a failure
                continue
            _ok = bool(_ht and _ht.get("after_ok"))
            _pct = float((_ht or {}).get("after_pct") or 0)
            _cand = _timed_measure(hb["path"], hb.get("compiler"),
                                   _flags(hb.get("flags")),
                                   (_ht or {}).get("command") or "")
            _cand["post"] = (_ht or {}).get("command") or ""
            _incumbent = improved_by_all or incumbent or best
            _took = bool(_ok and not best.get("installable")) or _better(_cand, _incumbent)
            # #2234: keep the incumbent seq alongside the objective so a window of
            # differently-regressed donor results can be stopped without paying the
            # remaining 15-35 s chains.
            _corpus_seen.append((tuple(objective(_cand)), _took,
                                 _cand.get("seq_exact"), best.get("seq_exact")))
            ledger.append({
                "stage": "post",
                "strategy": f"corpus-chain:{str(hb.get('sha1') or '')[:8]}",
                "built": True, "objective": list(objective(best)),
                "improved": _took,
                "installable": _ok,
                "verdict": (f"stored body chained: ok={_ok} "
                            f"seq {best.get('seq_exact')} -> "
                            f"{_cand.get('seq_exact')} "
                            f"(took={_took})")[:300],
                "cost_s": (chain_spend[-1][1] if chain_spend else
                           round(time.time() - post_t0_, 2)),
                "src_sha1": body_sha1})
            if not _took:
                if (corpus_window_converged(_corpus_seen)
                        or corpus_window_regressed(_corpus_seen)):
                    break
                continue
            _took_any = True
            chain = _ht
            fixers = _corpus_fixes
            improved_by_all = _cand if not _ok else None
            body = corpus_row_as_body(hb)
            if _ok:
                break
        return chain, fixers, improved_by_all, body, _took_any


    last_note = [started]

    def _activity(stage: str, strategy: str, row: dict, improved: bool) -> None:
        """One upsert per stage for factory_watch; never allowed to break a search.

        Uses `advisory_connect` (2 s lock wait) rather than `db.connect` (120 s): this row
        is pure monitoring, and blocking on it once cost a worker its entire unit budget.
        """
        try:
            con = advisory_connect()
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
    # 0-PRE. THE PRIOR-BEST PASS.  Start from the best body the ledger already knows, with
    # the recipe and chain that produced it (see _prior_best_body).  This is what makes a
    # wave monotone instead of restarting from whatever the corpus happens to hold.
    # Also seed the highest-seq historical body: objective can prefer a lower-seq
    # size-equal body and crowd out better-seq bases (auto94 regressions).  When the
    # seq-best body is much higher-seq than the objective-best body, prefer it as the
    # primary search base so follow-on stages can try to recover/keep sequence.
    _seq_anchor: float | None = None
    _seq_anchor_row: dict | None = None
    def _accept_candidate(row: dict, current: dict | None) -> bool:
        imp = _better(row, current)
        if imp and _seq_anchor is not None and not _is_exact(row):
            # DEFECT #1848: a size/bag-better body must not be rejected merely because
            # its sequence is below a high-seq anchor.  The anchor is only a base for
            # search, never a reason to discard the objective's dominant fields.
            if _objective_dominates(row, current):
                return True
            try:
                if float(row.get("seq_exact") or -1.0) < float(_seq_anchor) - 10.0:
                    return False
            except Exception:
                pass
        return imp
    def _enforce_seq_anchor(current: dict | None) -> dict | None:
        nonlocal _seq_anchor_row
        if _seq_anchor is None or current is None or _is_exact(current):
            return current
        if _objective_dominates(current, _seq_anchor_row):
            return current
        try:
            cur_seq = float(current.get("seq_exact") or -1.0)
            if cur_seq < float(_seq_anchor) - 10.0 and _seq_anchor_row is not None:
                return _seq_anchor_row
        except Exception:
            pass
        return current
    if time.time() < deadline - 10:
        _prior_seen: set[str] = set()
        _prior_candidates: dict[str, tuple[dict, dict, str, str, bool]] = {}
        for _pmode, _pstage in (("objective", "prior-best"), ("seq", "prior-seq-best")):
            try:
                _pb = _prior_best_body(unit, mode=_pmode)
            except Exception:  # noqa: BLE001 - an unreadable prior body is not a failure
                _pb = None
            if not _pb:
                continue
            _psha = _pb.get("sha1") or _sha(_pb.get("text") or "")
            if _psha in _prior_seen:
                continue
            _prior_seen.add(_psha)
            _pbsrc = _write(wave, module, name, _pb["text"], _pb["suffix"])
            _prow = _timed_measure(_pbsrc, _pb.get("compiler"), _flags(_pb.get("flags")),
                                   _pb.get("post") or "")
            _prow["post"] = _pb.get("post") or ""
            _pnote = _better(_prow, best)
            _prior_candidates[_pmode] = (_prow, _pb, _psha, _pbsrc, _pnote)
            if _pnote:
                best = _prow
        _obj_c = _prior_candidates.get("objective")
        _seq_c = _prior_candidates.get("seq")
        _primary_mode = "objective"
        if _obj_c and _seq_c and not _is_exact(_obj_c[0]):
            # DEFECT #1848: only promote the seq base when it is ALSO an objective gain.
            # auto156_065157 promoted 16 non-size-equal bodies over size-equal bests
            # on raw seq gaps of 11.22..61.31; pass_progress counted all 16 as losses.
            if _should_promote_seq_anchor(_obj_c[0], _seq_c[0]):
                best = _seq_c[0]
                _primary_mode = "seq"
                _seq_anchor = float(_seq_c[0].get("seq_exact") or -1.0)
                _seq_anchor_row = dict(_seq_c[0])
        for _pmode, _pstage in (("objective", "prior-best"), ("seq", "prior-seq-best")):
            _pc = _prior_candidates.get(_pmode)
            if not _pc:
                continue
            _prow, _pb, _psha, _pbsrc, _pnote = _pc
            _note("prior", _pstage, _prow, bool(_pnote or _pmode == _primary_mode), _psha)
            # Make proven historical-best bodies available as alternate bases for
            # levers/post exploration when dispatches on other bases saturate.
            if _pbsrc and (_prow.get("built") or Path(_pbsrc).exists()):
                _prow.setdefault("src", _pbsrc)
                _prow.setdefault("src_sha1", _psha)
                _prow.setdefault("compiler", _pb.get("compiler"))
                _prow.setdefault("flags", _flags(_pb.get("flags")))
                if _pb.get("post"):
                    _prow.setdefault("post", _pb.get("post") or "")
                acquired_rows.append(_prow)
    # 0. THE MEASURED-AT-RETAIL PASS.  Before any lift, shape or chain work: re-verify the
    # bodies the ledger already scored at retail's sequence.  These are not guesses - each row
    # is a (body, compiler, flags, chain) cell that measured 100 % - and the only thing they
    # lack is the install verdict, which no memo serves.  Ordered by the ledger: no-chain rows
    # first, then highest folded_exact.
    if _stage_on("close") and time.time() < deadline - 15:
        for hb in _closeable_bodies(unit):
            if time.time() >= deadline - 10:
                break
            holder = guard.check()
            if holder:
                return _claimed_result(module, name, unit, holder, unit_status,
                                       cluster, tu_ready, mid=True)
            # A re-verified cell that did not improve once will not improve on the next
            # wave either (auto118: main:fn_80174A94 re-packaged 35 times / 1,248 s, 0
            # installs - a split/ownership artefact).  Skip the measured-failure cell.
            _csig = "|".join([str(hb.get("sha1") or ""), str(hb.get("compiler") or ""),
                              normalise_flags(" ".join(_flags(hb.get("flags")) or [])),
                              str(hb.get("post") or "")])
            _ckey = lever_failure_key(unit, "close", _csig)
            if _lever_failure_get(_ckey):
                continue
            # The extension picks the language at compile time, and a C++ body saved as .c
            # dies on `extern "C" {` syntax (lane109 #78).  A cheap marker test is enough
            # here: these texts are stored m2c bodies, not arbitrary C++.
            _t = hb["text"]
            suffix = ".cp" if ('extern "C"' in _t or "template<" in _t
                               or "class " in _t) else ".c"
            src_path = _write(wave, module, name, hb["text"], suffix)
            row = _timed_measure(src_path, hb.get("compiler"), _flags(hb.get("flags")),
                                 hb.get("post") or "")
            # `_better` also ranks admissibility, so a cell that only improves the
            # asm/C label while leaving the progress tuple identical comes back
            # improved=1.  auto133 burned four waves re-measuring exactly that cell
            # (main:auto_fn_80012534_text facc251f) because the memo below only
            # recorded `not improved`.  Memoize on the objective delta instead,
            # keeping the old rule for cells `_accept_candidate` rejected.
            _obj_before = objective(best) if best is not None else None
            _obj_after = objective(row)
            _obj_gain = _obj_before is None or _obj_after > _obj_before
            improved = _accept_candidate(row, best)
            if improved:
                best = row
                if _seq_anchor is not None and not _is_exact(best):
                    try:
                        bseq = float(best.get("seq_exact") or -1.0)
                        if bseq >= float(_seq_anchor) - 0.5:
                            _seq_anchor = max(float(_seq_anchor), bseq)
                            _seq_anchor_row = dict(best)
                    except Exception:
                        pass
                source_kind = "close-reverify"
            _note("close", f"reverify:{str(hb.get('sha1') or '')[:8]}", row, improved,
                  digest=str(hb.get("sha1") or ""))
            if close_memo_required(improved, _obj_gain, _is_exact(row)):
                _lever_failure_put(_ckey, unit, "close", _csig,
                                   f"reverify {str(hb.get('sha1') or '')[:8]} did not improve "
                                   f"(objective gain={_obj_gain})")
            # SOURCE-LEVEL SECTION MISMATCH.  The stable memo below survives the post_chain_sig
            # bumps that reopen the ordinary close/close_tail memos every time a strategy is
            # registered (measured 1795532831 -> 1795535940 -> 1795536537 on the same cell).
            if source_only_packaging_block(row):
                record_source_block(unit, row, "source-level section mismatch; post chains "
                                              "cannot change section bytes")
            if source_blocked_close(unit, row):
                continue
            if _is_exact(best):
                break
            # TEXT ALREADY RETAIL'S, PACKAGING LEFT.  A re-verified cell at 99.99 % is not a
            # search problem: the words are retail's and what refuses is the symtab, the
            # relocations or an extra section.  The rest of the ladder (lift, cpp, recipe,
            # flags, shape) cannot move that, and it runs BEFORE the post stage, so on a
            # 420 s budget the one block that could close the unit was never reached.  The
            # ledger's own recipe for this shape - the FIVE chain, FIVE + sym_size_fix, the
            # symbol adopters, then the doubled pass - is therefore run here, while the body
            # that measured 100 % is still the one in hand.
            if (row is best and row.get("size_equal")
                    and float(row.get("seq_exact") or 0) >= 99.99
                    and time.time() < deadline - 20):
                _tail_deadline = min(deadline - 10, time.time() + CLOSE_TAIL_BUDGET)
                # THE TAIL REPAIR, AND IT RUNS FIRST.  `savereg_extab` may only fire once
                # `.text` is retail's, and `local_sym_alias` may only fire once every section
                # is byte-equal - which includes the `.extab` header that `savereg_extab` is
                # the one to repair.  In the canonical order they are adjacent with
                # `local_sym_alias` FIRST, so on a body whose extab header is stale the rename
                # refuses and nothing ever re-runs it.  Measured on
                # main:auto_fn_8003D47C_text: the recorded chain left `.text` byte-exact,
                # `.extab` 0x50080000 against retail's 0x48080000 and the only relocation
                # difference `@46` vs `@etb_80006218`; appending savereg_extab + local_sym_alias
                # to that same command turns the verdict True with no reasons.  Cheap (two
                # post steps), and it is a no-op whenever either gate is not met.
                # Measured on the 11 open units that own a seq>=99 body: the simple tail
                # closes 5; adding `extab_len` (the `.extabindex` function-length word, stale
                # for the same reason) closes 3 more - 80011798, 8009B9E8, 800A1E78 - so the
                # four-step tail is the one worth paying for.  Each step refuses when its own
                # gate is unmet, which is why the longer chain is safe for the shorter class.
                # The tail is a FIXPOINT of the four residues measured on the 11 open units
                # that own a seq>=99 body: the stale register-save header
                # (`savereg_extab`), the FP-state bit the compiler refuses to set
                # (`extab_fpstate` - 0x180a0000 vs retail 0x1808000000000000 on 8003B000), the
                # stale `.extabindex` length word (`extab_len`), a candidate-only section the
                # split gives another unit (`drop_data`, 8002478C's 8-byte `.sdata2`), then the
                # local names (`local_sym_alias`) and the relocations (`reloc_canon`).  Each
                # step refuses unless its own gate is met, so one chain serves every member.
                # `surplus_section` is the ownership/name residue: it derives the retail name
                # for a section retail does not own from retail's own relocation stream and
                # gives the section back (`main:__OSUnhandledException`'s 64-byte `.data`
                # jump table, which `auto_07_802624C0_data` owns as `@87_802631C4`), and it
                # renames a reference the shipped build spelled `@13_80262EE8`.  It runs
                # before `local_sym_alias` because that step refuses while a section differs.
                # DEFECT #2137: the packaging-only rung.  The eight fixers in "tail" never
                # named reloc_adopt_equal, extab_sym_name, sym_bind_fix or sym_value_adopt,
                # so a text-exact body blocked on "relocations differ" / "symbol .text in
                # .text metadata differs" was re-derived every wave and never closed.
                # Read the list from the one definition beside CLOSE_TIER.
                try:
                    from handlers.protofast import CLOSE_PACKAGE as _PKG  # noqa: PLC0415
                    from handlers.protofast import CLOSE_EXTAB_BREAK as _EXT  # noqa: PLC0415
                    from handlers.protofast import last_mile_post as _last_mile  # noqa: PLC0415
                except Exception:  # noqa: BLE001 - same policy as _post_command below
                    _PKG, _EXT, _last_mile = (), (), None
                for _rung, _tail in (
                        ("tail", ("savereg_extab", "extab_fpstate", "extab_len",
                                  # a body that never emitted the pair can only get retail's
                                  # own bytes (`autolink_extab`); it refuses unless .text is
                                  # byte-identical, so it is a no-op for every other member
                                  "autolink_extab",
                                  # A private jump table is a NAMES residue on a text-exact
                                  # body: retail's table has a symbol, the candidate's does
                                  # not, so the relocations differ while every word matches.
                                  # The adopter hard-gates on .text == retail, so it is a
                                  # no-op on every body that is not already text-exact.
                                  "jumptable_sym",
                                  "surplus_section", "local_sym_alias", "reloc_canon")),
                        # The class this rung exists for: a byte-exact body that still OWNS
                        # a section retail does not (main:__OSUnhandledException's 64-byte
                        # `.data` jump table). `surplus_section` derives the retail name of
                        # every symbol in it from retail's own relocation stream, so it needs
                        # no arguments a cell cannot supply.
                        ("tail_surplus", ("surplus_section", "drop_data")),
                        ("tail_short", ("savereg_extab", "surplus_section",
                                        "local_sym_alias")),
                        ("package", _PKG),
                        # DEFECT #2141: the extab/relocation/symbol gate cycle. Retail-derived
                        # rename first, THEN reloc offsets, THEN extab bytes and metadata;
                        # _post_command emits this tuple in the order written (no reordering).
                        ("extab_break", _EXT)):
                    if time.time() >= min(deadline - 10, _tail_deadline):
                        break
                    if _rung == "package" and not _PKG:
                        continue
                    if _rung == "extab_break" and not _EXT:
                        continue
                    try:
                        from handlers.protofast import _post_command  # noqa: PLC0415
                        # A cell measured with NO chain is not a cell that cannot use the
                        # tail: main:__OSUnhandledException is byte-exact .text with an empty
                        # recorded post, and concatenating flatly produced a command that
                        # begins with `&&`, which the shell rejects - the tail silently did
                        # nothing and the unit stayed open on a droppable `.data`.
                        _base = (hb.get("post") or "").strip()
                        if _rung == "extab_break":
                            # Use the SAME post close_exact_wave proves at the installer:
                            # stored text phase + CLOSE_PACKAGE + explicit CLOSE_EXTAB_BREAK.
                            # Stripping packaging and appending only the new tail left a
                            # `.sdata2` the installer rejects (measured skeptic r2).
                            if _last_mile is None:
                                continue
                            _cmd = _last_mile(unit, src_path, hb.get("compiler"),
                                              _flags(hb.get("flags")), _base)
                            if not _cmd:
                                continue  # the body already verifies; no chain to price
                        else:
                            _tail_cmd = _post_command(module, name, list(_tail))
                            _cmd = f"{_base} && {_tail_cmd}" if _base else _tail_cmd
                    except Exception:  # noqa: BLE001 - a refused rung is not a failure
                        continue
                    _pk = _timed_measure(src_path, hb.get("compiler"),
                                         _flags(hb.get("flags")), _cmd)
                    _pk["post"] = _cmd
                    _imp = _better(_pk, best)
                    if _imp:
                        best = _pk
                        source_kind = "close-packaging"
                    _note("close", f"rung:{_rung}", _pk, _imp,
                          digest=str(hb.get("sha1") or ""))
                    if source_only_packaging_block(_pk):
                        record_source_block(unit, _pk, "stage-0 close tail met a source-level "
                                                       "section mismatch")
                        break
                    if _is_exact(best):
                        break
                try:
                    import chain_variant_sweep as _CVS  # noqa: PLC0415
                    _all_chains = _CVS.chains(unit)
                except Exception:  # noqa: BLE001
                    _all_chains = {}
                # Same drift as the ladder below: this second site kept its own four-name
                # tuple while the tool grew fifteen chains.  One measured order, both sites.
                for _rung in ([r for r in getattr(_CVS, "MEASURED_RUNG_ORDER", ())
                               if r in _all_chains]
                              or ("fixpoint", "fixpoint_sym", "sym_adopt", "double_pass")):
                    if time.time() >= min(deadline - 10, _tail_deadline):
                        break
                    _spec = _all_chains.get(_rung)
                    if not _spec:
                        continue
                    try:
                        _cl = post_chain(unit, str(src_path), fixes=[_spec],
                                         order="explicit",
                                         compiler=hb.get("compiler"),
                                         flags=_flags(hb.get("flags")))
                    except Exception:  # noqa: BLE001 - a refused rung is not a failure
                        continue
                    if not (_cl and _cl.get("command")):
                        continue
                    _pk = _timed_measure(src_path, hb.get("compiler"),
                                         _flags(hb.get("flags")), _cl.get("command") or "")
                    _pk["post"] = _cl.get("command") or ""
                    _imp = _better(_pk, best)
                    if _imp:
                        best = _pk
                        source_kind = "close-packaging"
                    _note("close", f"rung:{_rung}", _pk, _imp,
                          digest=str(hb.get("sha1") or ""))
                    if _is_exact(best):
                        break
            if _is_exact(best):
                break
        if best and _is_exact(best):
            # THE UNIT IS CLOSED.  Every stage below loops on `time.time() < deadline`, so
            # spending the rest of the budget is pure waste: the close is proved, and the
            # tail of run_unit is cheap when `_is_exact(best)` (its residual block is
            # skipped).  A `return` here would have to rebuild the whole result dict, which
            # is exactly the duplication that made the earlier early-exit return a tuple and
            # crash the CLI (`'tuple' object has no attribute 'get'`).
            deadline = min(deadline, time.time())
    if not acquired:
        _activity("no-body", "acquire", {}, False)
        # Do NOT return yet.  A unit whose only stored bodies fail to compile is the
        # largest frontier bucket (wall_atlas: no-compiling-body).  The matrix below can
        # ask m2c a different question; returning here skipped the only lever that can
        # produce a compiling body.

    tried: set[str] = set()
    # Measure a few more acquired bodies so the lever-base pool has more diverse
    # alternates to explore when best-body dispatches are exhausted.
    for cand in acquired[:10]:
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
        src_path = cand["path"]
        # SALVAGE A FRAME-DESTROYED LIFT.  `cand_store` refuses to publish a body that
        # declares a stack slot as a file-scope extern (`extern M2C_UNK arg_sp0;`) - it is
        # right to refuse, the object would install a slot nobody owns - but the slot IS a
        # local of the function that uses it, so the body is repairable, not dead.  Six of
        # the 50 lowest-scoring open units had NO body for this reason and stayed at 0.
        try:
            _t = Path(src_path).read_text(errors="replace")
        except OSError:
            _t = ""
        if _t and cand_store.frame_destroyed(_t):
            _fixed, _moved = M.localise_frame_globals(_t)
            if _moved and not cand_store.frame_destroyed(_fixed):
                _p2 = Path(src_path)
                _p2 = (_p2 if _p2.is_absolute() else ROOT / _p2)
                _p2 = _p2.with_suffix(".local" + (_p2.suffix or ".c"))
                _p2.parent.mkdir(parents=True, exist_ok=True)
                _p2.write_text(_fixed)
                src_path = str(_p2)
                ledger.append({"stage": "acquire", "strategy": "salvage-frame",
                               "built": False, "objective": [], "improved": False,
                               "installable": False, "cost_s": 0.0,
                               "verdict": ("frame-slot externs moved into their function: "
                                           + ", ".join(_moved))[:200],
                               "src_sha1": digest})
        try:
            row = _timed_measure(src_path, cand.get("compiler"), cand.get("flags"))
        except Exception as exc:  # noqa: BLE001
            ledger.append({"stage": "acquire", "strategy": cand["kind"], "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300], "cost_s": 0.0,
                           "src_sha1": digest})
            continue
        improved = _accept_candidate(row, best)
        if improved:
            best = row
            if _seq_anchor is not None and not _is_exact(best):
                try:
                    bseq = float(best.get("seq_exact") or -1.0)
                    if bseq >= float(_seq_anchor) - 0.5:
                        _seq_anchor = max(float(_seq_anchor), bseq)
                        _seq_anchor_row = dict(best)
                except Exception:
                    pass
            source_kind = cand["kind"]
        # Keep every body that BUILT, not just the winner.  The post stage is the most
        # efficient heavy stage in the ledger (62 installs, 582.6 s of cost per install,
        # 2.91 s a real chain) and it used to be handed `best` alone, so bodies 2..6 of
        # the same unit - already compiled and measured, costing nothing but a chain run
        # - never saw a fixer.  401 open units own more than one size-equal body, and
        # 37,126 size-equal cells in body_measure carry post=''.
        if row.get("built") and not _is_exact(row):
            acquired_rows.append(row)
        _note("acquire", cand["kind"], row, improved, digest)
        if _is_exact(best):
            break

    # 0.5 A STORED SIZE-EQUAL BODY BEATS ANY EDIT TO A SIZE-UNEQUAL ONE.
    # Measured 2026-11-17: 22 of 787 open size-unequal units already OWN a body whose recorded
    # .text length equals retail's.  The post corpus loop could not adopt it: that loop chains
    # `all,close` first and skips the body when the chain's positional pct does not beat the
    # current body's - so a size-equal body (which the tuple ranks ABOVE sequence) was thrown
    # away before it was ever measured.  Re-measuring it here is a memo hit in the normal case,
    # and adoption is automatic because the tuple puts size_equal first: the unit becomes
    # size-equal before the ladder spends anything, which is the only state it can install from.
    if best and not best.get("size_equal") and time.time() < deadline - 20:
        for hb in _stored_size_equal_bodies(unit, 2):
            # The same TEXT is not the same measurement: size equality is a property of the
            # RECIPE.  Measured on m5:fn_9_F18 (2026-11-17): the prior-best body and its
            # stored size-equal cell share sha1 d8996a18, but only the cell compiled with
            # `GC/1.3 -O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off` plus its recorded chain
            # measured 565 B == retail.  Skipping on sha1 alone discarded the only recipe that
            # makes the body installable.
            _same_cell = same_cell(hb, best)
            if _same_cell:
                continue
            try:
                row = _timed_measure(hb["path"], hb.get("compiler"),
                                     _flags(hb.get("flags")), hb.get("post") or "")
            except Exception:  # noqa: BLE001 - a stored body that cannot be measured is data
                continue
            row["post"] = hb.get("post") or ""
            imp = _is_exact(row) or _accept_candidate(row, best)
            if imp:
                best = row
                source_kind = "corpus-size-equal"
            _note("corpus", "size-equal:" + str(hb.get("sha1") or "")[:8], row, imp,
                  str(hb.get("sha1") or ""))
            if _is_exact(best) or best.get("size_equal"):
                break

    # SOURCE-WALLED BODY.  DEFECT #1782, measured on auto148_142906 (2026-11-24): a
    # text-exact body whose only remaining blocker is an explicit SOURCE section mismatch
    # was re-sent through lift/cpp/recipe/flags/spell/shape every wave, even though the close
    # stage had already memoized that no chain can change a section byte count or add source.
    # main:__init_data alone owns 12,754 tries, 9,668 SOURCE verdicts and 11,022 CPU-s with
    # zero installs; the whole dry wave cost 3,726 CPU-s and ran only two close trials.  The
    # source memo used to be consulted ONLY inside the close loop, so propagate it to the
    # ladder with the same deadline short-circuit the closed unit uses.  This gate sits AFTER
    # every body-selection stage (prior/acquire/corpus) so it sees the same `best` the ladder
    # would use; before acquire, `best` is still None and the wall cannot be recognized.
    # The memo is keyed on body sha + compiler + reason, not on the fixer registry, so a new
    # registered fixer cannot silently reopen a wall it cannot affect.  Both the explicit
    # SOURCE tag (#1782) and an untagged extra/missing section on a 100/100 body (#1786)
    # qualify; a DOWNSTREAM-tagged reason is resolvable and keeps the full ladder.
    _source_walled = bool(best and source_only_packaging_block(best)
                          and source_blocked_close(unit, best))
    _source_wall_reason = ""
    if _source_walled:
        _source_wall_reason = source_wall_reason(best)
        ledger.append({"stage": "close", "strategy": "source-wall",
                       "built": False, "objective": list(objective(best)),
                       "improved": False, "installable": False, "cost_s": 0.0,
                       "verdict": _source_wall_reason[:300],
                       "src_sha1": str(best.get("src_sha1") or ""), "epoch": epoch})
        deadline = min(deadline, time.time())

    # 0. m2c RECONSTRUCTION MATRIX.  The wrong reconstruction family cannot be edited
    #    into the right one, and m2c's default guess is only one of several.  This is
    #    the single implementation of "ask m2c a different question" - the same matrix
    #    `lift_matrix` exposes to an agent - so the ladder and the tool cannot drift.
    #    Bounded to the most likely five modes; each is measured through the install
    #    path inside the matrix, and the rows are already the cand row shape.
    #
    #    GATED ON BODY SUPPLY, NOT ON SCORE.  Measured over the whole ledger, `lift` is
    #    the most expensive stage that has never paid: 139,628 trials and 136,160 s of
    #    stage cost for 4,115 improvements and ZERO installs, while every install the
    #    factory ever closed came from a body the project already had.  (Those figures
    #    drift as the ledger grows; `candidate_factory --report WAVE` now prints them
    #    live under stage_yield_alltime / budget_advice rather than leaving them to be
    #    re-derived by hand.)
    #    A unit with a compiling body therefore gets at most two modes, and only when
    #    that body is far from retail (a second opinion is still cheap insurance); a
    #    unit with NO compiling body keeps the full matrix, because the matrix is the
    #    only lever that can produce one.  That population is small and distinct: 70
    #    open units have never produced a built acquire row.  Do not confuse it with the
    #    wall atlas's 1,109 `no-compiling-body` units, which means no candidate
    #    reproduces retail's .text LENGTH - a different and much larger problem.
    has_body = bool(best and best.get("built"))
    # Shape modes are chosen by one tested predicate (lift_modes_for) so a new band cannot
    # be added on one branch and silently fall through to the six-mode default on another.
    lift_modes = lift_modes_for(best)
    if deep and time.time() < deadline and _stage_on("lift") and (
            best is None or (not _is_exact(best) and lift_modes)):
        holder = guard.check()
        if holder:
            return _claimed_result(module, name, unit, holder, unit_status,
                                   cluster, tu_ready, mid=True)
        # `lift` is the worst repeater in the ledger: 139,854 rows over 9,205 distinct
        # cells (15x) for zero installs.  Each row is an m2c run, so the repeat is the
        # single most expensive thing the factory does twice.
        lift_key = "modes:" + ("+".join(lift_modes) if lift_modes else "none")
        lift_sha = (best or {}).get("src_sha1") or ""
        matrix: dict = {}
        if not _repeat("lift", lift_key, lift_sha):
            try:
                import lift_matrix as LM  # noqa: PLC0415
                matrix = LM.run(unit, modes=lift_modes,
                                wave=wave, repair=True, record=True,
                                compiler=(best or {}).get("compiler"),
                                flags=_flags((best or {}).get("flags")))
            except Exception as exc:  # noqa: BLE001 - a failed matrix is data
                ledger.append({"stage": "lift", "strategy": "error", "built": False,
                               "objective": [], "improved": False, "installable": False,
                               "verdict": f"{type(exc).__name__}: {exc}"[:300],
                               "cost_s": 0.0, "src_sha1": "", "epoch": epoch})
                matrix = {}
            else:
                _mark_dispatch("lift", lift_key, lift_sha,
                               f"{len(matrix.get('rows') or [])} matrix row(s) from "
                               f"{len(lift_modes)} mode(s)")
        for row in (matrix.get("rows") or []):
            if not row.get("built"):
                continue
            digest = row.get("sha1") or row.get("src_sha1") or ""
            if digest in tried:
                continue
            tried.add(digest)
            improved = _accept_candidate(row, best)
            if improved:
                best = row
                source_kind = f"lift:{row.get('mode')}"
                if _seq_anchor is not None and not _is_exact(best):
                    try:
                        bseq = float(best.get("seq_exact") or -1.0)
                        if bseq >= float(_seq_anchor) - 0.5:
                            _seq_anchor = max(float(_seq_anchor), bseq)
                            _seq_anchor_row = dict(best)
                    except Exception:
                        pass
            # Keep built, non-exact lift bodies as alternate lever bases: they are
            # structurally different m2c reconstructions the word levers can permute.
            if not _is_exact(row):
                acquired_rows.append(row)
            _note("lift", f"m2c:{row.get('mode')}", row, improved, digest,
                  cost=row.get("cost_s"))
            if _is_exact(best):
                break

    if best is None:
        # Neither the stored bodies nor any matrix mode produced a compiling body.
        return {"unit": unit, "module": module, "name": name, "unit_status": unit_status,
                "built": False, "best": None, "ledger": ledger,
                "cost_s": round(time.time() - started, 2), "compiles": compiles[0],
                "epoch": epoch, "skipped_repeat": skipped[0],
                "memo_hits": memo_hits[0],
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
    if deep and best and not _is_exact(best) and time.time() < deadline \
            and _stage_on("cpp"):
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
                improved = _accept_candidate(row, best)
                if improved:
                    best = row
                    source_kind = f"cpp:{row.get('mode')}"
                    if _seq_anchor is not None and not _is_exact(best):
                        try:
                            bseq = float(best.get("seq_exact") or -1.0)
                            if bseq >= float(_seq_anchor) - 0.5:
                                _seq_anchor = max(float(_seq_anchor), bseq)
                                _seq_anchor_row = dict(best)
                        except Exception:
                            pass
                _note("cpp", f"cpp:{row.get('mode')}", row, improved, digest,
                      cost=row.get("cost_s"))
                if _is_exact(best):
                    break

    best = _enforce_seq_anchor(best)
    # 1. Recipe discovery.  A wrong compiler is cheap to rule out; a wrong body is not.
    holder = guard.check()
    if holder:
        return _claimed_result(module, name, unit, holder, unit_status,
                               cluster, tu_ready, mid=True)
    # DEFECT #1902: a body whose install verdict already names a non-.text SOURCE
    # section is terminal for every compiler in the ladder - the section is emitted
    # by the source, not by codegen.  auto164 spent 444.7 CPU-s / 33 recipe trials on
    # such bodies with 0 improvements; main:fn_80170198 re-measured one body under
    # three compilers (143.6 CPU-s) for the same .sdata2 verdict.  Record the skip so
    # the next pass can price it from candidate_try instead of inferring it from a
    # missing row.  Lifts still run: a different lift can produce a different body.
    _recipe_source_block = bool(best) and source_section_ladder_block(best)
    recipe_candidates: list[str] = []
    if best and not _is_exact(best) and not _recipe_source_block \
            and (_structurally_near(best)
                 or not best.get("size_equal")) \
            and _stage_on("recipe"):
        row = resolved.get("row") or {}
        peers = peer_compilers(unit, module, int(row.get("text_size") or 0))
        ladder = compiler_ladder(best.get("effective_compiler") or best.get("compiler"),
                                 limit=compiler_budget)
        # Explicit caller list wins; then the peer units' installed compiler; then the family the
        # RETAIL OBJECT's own .comment stamp names; then the measured ladder. The stamp is the
        # only one of those that is evidence about the original build (defect #880).
        recipe_candidates = list(dict.fromkeys(
            (compiled or []) + peers + dictated_compilers(unit) + stamp_compilers(unit)
            + list(ladder)))
        # B5: per-unit recipe prior from wide_score/attempt.  Advisory only - a wrong
        # recipe costs one compile, and the ladder re-measures every cell it tries.
        if os.environ.get("SFA_RECIPE_PRIOR", "1") != "0":
            try:
                import recipe_prior as _RP  # noqa: PLC0415
                _pr = _RP.prior_for(advisory_connect(), unit)
                if _pr and _pr.get("compiler"):
                    recipe_candidates = [_pr["compiler"]] + [
                        c for c in recipe_candidates if c != _pr["compiler"]]
            except Exception:  # noqa: BLE001 - a prior is a hint, never a blocker
                pass
    # ONLY INSTALLED TOOLCHAINS.  stamp_compilers() passes through retail's `.comment` stamp,
    # and for an assembled object that stamp is `as`, which is history, not a compiler this
    # tree can drive.  Measured 2026-11-18: 11,295 `as` recipe trials all-time, 6,961 CPU-s,
    # ZERO improvements (cf04: 43 trials / 293 s, up to 57 s each through the retry paths).
    _skipped_uninstalled = [c for c in recipe_candidates if not compiler_installed(c)]
    recipe_candidates = [c for c in recipe_candidates if compiler_installed(c)]
    if _skipped_uninstalled:
        _note("recipe", "skipped-uninstalled:" + ",".join(_skipped_uninstalled)[:80],
              {"built": False, "error": "not an installed MWCC toolchain: "
               + ", ".join(_skipped_uninstalled)}, False,
              (best.get("src_sha1") or "") if best else "", cost=0.0)
    if _recipe_source_block and _stage_on("recipe"):
        _note("recipe", "skipped-source-section-wall",
              {"built": False, "error": "compiler ladder skipped: SOURCE section "
               "verdict on body " + (best.get("src_sha1") or "")},
              False, best.get("src_sha1") or "", cost=0.0)
    for comp in recipe_candidates:
        if time.time() >= deadline:
            break
        if comp in (best.get("compiler"), best.get("effective_compiler")):
            continue
        try:
            row = _timed_measure(best["src"], comp, None)
        except Exception:  # noqa: BLE001
            continue
        improved = _accept_candidate(row, best)
        if improved:
            best = row
            if _seq_anchor is not None and not _is_exact(best):
                try:
                    bseq = float(best.get("seq_exact") or -1.0)
                    if bseq >= float(_seq_anchor) - 0.5:
                        _seq_anchor = max(float(_seq_anchor), bseq)
                        _seq_anchor_row = dict(best)
                except Exception:
                    pass
        _note("recipe", comp, row, improved, best.get("src_sha1") or "")
        # DEFECT #1902: the first compiler that reports a non-.text SOURCE section
        # wall has already priced this BODY for the rest of the ladder.  Every later
        # compiler measures the same source and emits the same section, so continuing
        # only buys more zero-yield compiles.  main:fn_80170198 paid 143.6 CPU-s to
        # learn the same .sdata2 wall three times; main:auto_fn_800AA8A4_text paid
        # ~8.3 CPU-s to learn it six times.  Lifts still run: a different lift can
        # produce a body that does not emit the section.
        if source_section_ladder_block(row) and not _is_exact(row):
            break
        if _is_exact(best):
            break

    # 1b. Flags.  A wall that is an optimisation level (constant CSE across blocks) or an
    #     addressing mode (default SDA21 where retail is absolute) cannot be reached by any
    #     body edit; only the flag set moves it. Try the measured-best non-default sets on
    #     the winning compiler before spending anything on shape.
    if deep and best and not _is_exact(best) and FLAGS_ENABLED and flags_allowed(best) \
            and _stage_on("flags"):
        # `_flags` answers None for a body with no recorded flags (a fresh lift), and
        # " ".join(None) raised TypeError inside the unit search - the factory recorded the
        # whole unit as a `crash` blocker (main:auto_fn_8002B6B4_text).
        default_flags = " ".join(_flags(best.get("effective_flags") or best.get("flags")) or [])
        for flagline in flag_ladder(default_flags, limit=flag_budget, unit=unit):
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
            improved = _accept_candidate(row, best)
            if improved:
                best = row
                if _seq_anchor is not None and not _is_exact(best):
                    try:
                        bseq = float(best.get("seq_exact") or -1.0)
                        if bseq >= float(_seq_anchor) - 0.5:
                            _seq_anchor = max(float(_seq_anchor), bseq)
                            _seq_anchor_row = dict(best)
                    except Exception:
                        pass
            _note("flags", flagline, row, improved, best.get("src_sha1") or "")

    best = _enforce_seq_anchor(best)
    # 2. Source shape.  Registered levers only; no free-form rewriting.  Repeated in
    #    rounds: a winning edit is a new base, and the next round applies a different
    #    lever to it.  One pass stops as soon as the first edit lands, which is what
    #    made the pilot's shape stage improve only 11 of 728 trials.
    #
    #    Order inside a round is by EVIDENCE, not by budget:
    #      2a  the levers that closed other units of this unit's residual class
    #          (`wall_levers`: two or three trials, from measured history);
    #      2b  spellings, only for a body the ladder can plausibly close;
    #      2c  the generic shape sweep, also gated: over the whole ledger the shape
    #          stage bought ONE install in ~159k trials, and 81% of those trials
    #          (129,338 of 159,485) ran on a body whose seq was below 60 - only 14%
    #          ever saw a size-equal body.  A source edit cannot reach a body that far
    #          from retail, so the sweep is now gated on the body being near enough.
    # 1c. SCALAR FRAME.  An m2c body models a stack frame it does not own as ONE byte array
    # plus an offset macro per slot (`u8 sp_frame[384]` + `#define arg_sp60 (*(f32*)...`).
    # That keeps the frame SIZE but changes the body: because every slot is a byte offset into
    # one object, MWCC hoists `addi rX,r1,K` once and keeps the base in a callee-saved register,
    # where the original source had separate variables and retail re-materialises the base at
    # every use - a prologue saving 7 GPRs where retail saves 2 (m9:fn_12_99DC, m9:fn_12_12708).
    # `tools/w_scalar_frame.py` rewrites that shape back into per-slot locals; it was written
    # for the lanes and never called by any producer.  Deterministic, text-level, and cheap:
    # ONE compile, only for a body that actually has the shape.
    if deep and best and not _is_exact(best) and _stage_on("shape") \
            and "sp_frame" in (best.get("src_text") or _safe_text(best.get("src"))):
        try:
            import w_scalar_frame as _SF  # noqa: PLC0415
            _txt = _safe_text(best.get("src"))
            _base_sha = best.get("src_sha1") or _sha(_txt)
            _base_comp = best.get("compiler") or best.get("effective_compiler")
            _base_flags = _flags(best.get("flags") or best.get("effective_flags"))
            _new, _rep = _SF.rewrite(_txt)
            # THE REPEAT GUARD, same rule as the shape ladder: the rewrite is a pure function
            # of the body, so a second wave on the same body would pay the same compile for
            # the same variant. Keyed on the INPUT digest, marked after the call.
            if _new and _repeat("scalarframe", _sha(_new)[:12], _base_sha):
                _new = None
            if _new and _new != _txt:
                _dir = ROOT / "build" / "scratch" / "scalar_frame"
                _dir.mkdir(parents=True, exist_ok=True)
                _stem = unit.replace(":", "_")
                _p = _dir / f"{_stem}_{_sha(_new)[:12]}{Path(best.get('src') or 'x.c').suffix}"
                _p.write_text(_new)
                best = _search_stage(
                    unit, [str(_p)], best, ledger, "scalarframe", started, deadline,
                    tried, compiles, _base_comp, _base_flags, seq_anchor=_seq_anchor) or best
                _mark_dispatch("scalarframe", _sha(_new)[:12], _base_sha,
                               f"{_rep.get('slots')} slot(s) -> {_rep.get('arrays')} "
                               f"array(s), frame {_rep.get('frame_len')}")
        except Exception as exc:  # noqa: BLE001 - a refused rewrite is data, not a crash
            ledger.append({"stage": "scalarframe", "strategy": "error", "built": False,
                           "objective": list(objective(best)), "improved": False,
                           "installable": False, "cost_s": 0.0,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300],
                           "src_sha1": best.get("src_sha1") or ""})

    if deep and best and not _is_exact(best) and _stage_on("shape"):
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
                if round_no == 1:
                    # 2a0. CLASS-DICTATED transforms. The lanes keep discovering rewrites
                    # that are STRUCTURAL rather than find/replace - a 16-byte-aligned local
                    # for the clrlwi/subfic/stwux frame (252 units carry the shape), the
                    # typed global substituted back for a `u8 *p = (u8 *)lbl;` indirection,
                    # retail's `b +8` over a dead store, the table base as the first
                    # statement, one array for a block of address-taken scalars. They are
                    # deterministic and cheap, and a lever that has never been PRICED (no
                    # permute_effect rows yet) sorts behind every historic one in the generic
                    # sweep, so each class' set is applied here directly, keyed by the class
                    # the database already names for this unit.
                    class_levers = (class_transforms(unit)
                                    or [])[:CLASS_LEVER_LIMIT]
                    if class_levers:
                        _cl_key = "+".join(class_levers)
                        _cl_bases = []
                        _bsha = best.get("src_sha1") or ""
                        if not _is_dispatched("classlever", _cl_key, _bsha):
                            _cl_bases = [best]
                        else:
                            _cl_bases = [b for b in _lever_bases()
                                         if not _is_dispatched("classlever", _cl_key,
                                                               b.get("src_sha1") or "")]
                            if not _cl_bases:
                                skipped[0] += 1
                                ledger.append({
                                    "stage": "classlever",
                                    "strategy": f"skipped-repeat:dispatch:{_cl_key}",
                                    "built": False,
                                    "objective": list(objective(best)) if best else [],
                                    "improved": False, "installable": False, "cost_s": 0.0,
                                    "verdict": (f"already run on this body and alternates "
                                                f"under epoch {epoch}")[:300],
                                    "src_sha1": _bsha, "epoch": epoch})
                        for _base in _cl_bases:
                            if time.time() >= deadline or _is_exact(best):
                                break
                            _bsrc = _base.get("src")
                            _bsha = _base.get("src_sha1") or ""
                            if not _bsrc or not _bsha:
                                continue
                            _bcomp = _base.get("compiler") or _base.get("effective_compiler") or comp
                            _bfl = _flags(_base.get("flags") or _base.get("effective_flags")) or fl
                            cl = permute_run(
                                unit, _bsrc, strategies=class_levers,
                                budget=max(4, 4 * len(class_levers)), jobs=jobs,
                                compilers=[_bcomp] if _bcomp else None,
                                flags_sets=[_bfl] if _bfl else None)
                            results = cl.get("results") or []
                            compiles[0] += sum(1 for r in results if not r.get("memo_skipped"))
                            best = _search_stage(
                                unit, _variant_paths(cl, 4 * len(class_levers)),
                                best, ledger, "classlever", started, deadline, tried,
                                compiles, _bcomp, _bfl, acquired_rows, seq_anchor=_seq_anchor) or best
                            _mark_dispatch("classlever", _cl_key, _bsha,
                                           f"{len(results)} variant(s) from {len(class_levers)} class lever(s) on {_bsha[:12]}")
                    lever = wall_levers(unit)
                    lever_names = lever.get("strategies") or []
                    # The levers carry their EVIDENCE TIER.  Recording the mix makes the
                    # next wave able to price shape-tier routing against class-tier
                    # routing instead of asking whether "walllever" as a whole paid.
                    mix = {}
                    for m in (lever.get("matched") or []):
                        mix[m["basis"]] = mix.get(m["basis"], 0) + 1
                    basis_note = "+".join(f"{k}{v}" for k, v in sorted(mix.items())) or "none"
                    # The key carries the lever NAMES, not just the body: the class
                    # evidence that picks them lives in the database, so a newly
                    # registered strategy changes the key and re-opens the dispatch
                    # without having to move the epoch.
                    if lever_names:
                        _wl_key = "+".join(lever_names)
                        _wl_bases = []
                        _bsha0 = best.get("src_sha1") or ""
                        if not _is_dispatched("walllever", _wl_key, _bsha0):
                            _wl_bases = [best]
                        else:
                            _wl_bases = [b for b in _lever_bases()
                                         if not _is_dispatched("walllever", _wl_key,
                                                               b.get("src_sha1") or "")]
                            if not _wl_bases:
                                skipped[0] += 1
                                ledger.append({
                                    "stage": "walllever",
                                    "strategy": f"skipped-repeat:dispatch:{_wl_key}",
                                    "built": False,
                                    "objective": list(objective(best)) if best else [],
                                    "improved": False, "installable": False, "cost_s": 0.0,
                                    "verdict": (f"already run on this body and alternates "
                                                f"under epoch {epoch}")[:300],
                                    "src_sha1": _bsha0, "epoch": epoch})
                        for _base in _wl_bases:
                            if time.time() >= deadline or _is_exact(best):
                                break
                            _bsrc = _base.get("src")
                            _bsha = _base.get("src_sha1") or ""
                            if not _bsrc or not _bsha:
                                continue
                            _bcomp = _base.get("compiler") or _base.get("effective_compiler") or comp
                            _bfl = _flags(_base.get("flags") or _base.get("effective_flags")) or fl
                            wl = permute_run(
                                unit, _bsrc, strategies=lever_names,
                                budget=max(4, min(shape_budget, 4 * len(lever_names))),
                                jobs=jobs,
                                compilers=[_bcomp] if _bcomp else None,
                                flags_sets=[_bfl] if _bfl else None)
                            results = wl.get("results") or []
                            round_rows += results
                            # permute_run compiles its own variants internally, EXCEPT the
                            # memo-skipped rows (defect #1604): those came from body_measure.
                            compiles[0] += sum(1 for r in results if not r.get("memo_skipped"))
                            best = _search_stage(
                                unit, _variant_paths(wl, 4 * len(lever_names)),
                                best, ledger, "walllever", started, deadline, tried,
                                compiles, _bcomp, _bfl, acquired_rows, seq_anchor=_seq_anchor) or best
                            _mark_dispatch("walllever", _wl_key, _bsha,
                                           f"{len(results)} variant(s) from "
                                           f"{len(lever_names)} lever(s) [{basis_note}] on {_bsha[:12]}")
                            if not results and _base is best:
                                # The lever was refused on this body (find text absent or
                                # ambiguous).  Record the DECISION - otherwise a class with
                                # no applicable edit looks like a class with no evidence.
                                # `built=False` and the `skipped-` strategy prefix are both
                                # load-bearing: this row compiled NOTHING, and factory_ops'
                                # stage-cost check excludes `skipped%` rows when it looks for
                                # work that was done but never timed.  Claiming a build here
                                # made `walllever` report as an untimed stage on its first
                                # day of live data (89 zero-cost "built" rows in wave
                                # auto_113846).
                                ledger.append({
                                    "stage": "walllever",
                                    "strategy": "skipped-lever:" + "+".join(lever_names),
                                    "built": False,
                                    "objective": list(objective(best)), "improved": False,
                                    "installable": False, "cost_s": 0.0,
                                    "verdict": (lever.get("why") or "")[:300],
                                    "src_sha1": best.get("src_sha1") or ""})
                if round_no <= 2 and best and _structurally_near(best):
                    _sp_stage = f"spell{round_no}"
                    _sp_key = "spell"
                    _bsha0 = best.get("src_sha1") or ""
                    _sp_bases = []
                    if not _is_dispatched(_sp_stage, _sp_key, _bsha0):
                        _sp_bases = [best]
                    else:
                        _sp_bases = [b for b in _lever_bases()
                                     if _structurally_near(b)
                                     and not _is_dispatched(_sp_stage, _sp_key,
                                                            b.get("src_sha1") or "")]
                        if not _sp_bases:
                            skipped[0] += 1
                            ledger.append({
                                "stage": _sp_stage,
                                "strategy": f"skipped-repeat:dispatch:{_sp_key}",
                                "built": False,
                                "objective": list(objective(best)) if best else [],
                                "improved": False, "installable": False, "cost_s": 0.0,
                                "verdict": (f"already run on this body and alternates "
                                            f"under epoch {epoch}")[:300],
                                "src_sha1": _bsha0, "epoch": epoch})
                    for _base in _sp_bases:
                        if time.time() >= deadline or _is_exact(best):
                            break
                        _bsrc = _base.get("src")
                        _bsha = _base.get("src_sha1") or ""
                        if not _bsrc or not _bsha:
                            continue
                        _bcomp = _base.get("compiler") or _base.get("effective_compiler") or comp
                        _bfl = _flags(_base.get("flags") or _base.get("effective_flags")) or fl
                        spell = permute_spell(unit, _bsrc, budget=spell_budget,
                                              jobs=jobs,
                                              compilers=[_bcomp] if _bcomp else None,
                                              flags_sets=[_bfl] if _bfl else None)
                        round_rows += spell.get("results") or []
                        compiles[0] += sum(1 for r in (spell.get("results") or [])
                                           if not r.get("memo_skipped"))
                        best = _search_stage(unit, _variant_paths(spell, spell_budget),
                                             best, ledger, _sp_stage, started,
                                             deadline, tried, compiles, _bcomp, _bfl,
                                             acquired_rows, seq_anchor=_seq_anchor) or best
                        _mark_dispatch(_sp_stage, _sp_key, _bsha,
                                       f"{len(spell.get('results') or [])} spelling "
                                       f"variant(s) on {_bsha[:12]}")
                near_enough = bool(best and (_structurally_near(best)
                                             or (best.get("seq_exact") or 0) >= 60))
                if not _is_exact(best) and time.time() < deadline and near_enough:
                    _sh_stage = f"shape{round_no}"
                    _sh_key = "shape"
                    _bsha0 = best.get("src_sha1") or ""
                    _sh_bases = []
                    if not _is_dispatched(_sh_stage, _sh_key, _bsha0):
                        _sh_bases = [best]
                    else:
                        _sh_bases = [b for b in _lever_bases()
                                     if (_structurally_near(b) or (b.get("seq_exact") or 0) >= 60)
                                     and not _is_dispatched(_sh_stage, _sh_key,
                                                            b.get("src_sha1") or "")]
                        if not _sh_bases:
                            skipped[0] += 1
                            ledger.append({
                                "stage": _sh_stage,
                                "strategy": f"skipped-repeat:dispatch:{_sh_key}",
                                "built": False,
                                "objective": list(objective(best)) if best else [],
                                "improved": False, "installable": False, "cost_s": 0.0,
                                "verdict": (f"already run on this body and alternates "
                                            f"under epoch {epoch}")[:300],
                                "src_sha1": _bsha0, "epoch": epoch})
                    for _base in _sh_bases:
                        if time.time() >= deadline or _is_exact(best):
                            break
                        _bsrc = _base.get("src")
                        _bsha = _base.get("src_sha1") or ""
                        if not _bsrc or not _bsha:
                            continue
                        _bcomp = _base.get("compiler") or _base.get("effective_compiler") or comp
                        _bfl = _flags(_base.get("flags") or _base.get("effective_flags")) or fl
                        shape = permute_run(unit, _bsrc, budget=shape_budget,
                                            jobs=jobs,
                                            compilers=[_bcomp] if _bcomp else None,
                                            flags_sets=[_bfl] if _bfl else None)
                        round_rows += shape.get("results") or []
                        compiles[0] += sum(1 for r in (shape.get("results") or [])
                                           if not r.get("memo_skipped"))
                        best = _search_stage(unit, _variant_paths(shape, shape_budget),
                                             best, ledger, _sh_stage, started,
                                             deadline, tried, compiles, _bcomp, _bfl,
                                             acquired_rows, seq_anchor=_seq_anchor) or best
                        _mark_dispatch(_sh_stage, _sh_key, _bsha,
                                       f"{len(shape.get('results') or [])} shape "
                                       f"variant(s) on {_bsha[:12]}")
                # A+B: two winners with disjoint edits can be better than either.
                # OFF BY DEFAULT: 5,632 trials bought 30 improvements and no exact, at
                # 11.5 s per trial - the worst yield of any stage in the ledger.  Kept
                # behind SFA_RECOMBINE for a lane that wants it deliberately.
                if (not _is_exact(best) and _structurally_near(best)
                        and time.time() < deadline
                        and os.environ.get("SFA_RECOMBINE", "0") == "1"):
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
    #
    #    THE CHAIN RUNS ON MORE THAN ONE BODY.  `post` is the most efficient heavy stage
    #    in the ledger - 2.91 s a real chain, 582.6 s of attributed cost per install and
    #    1.72 installs per 1000 s, against lift's 139,536 trials / 136,091 s for ZERO
    #    installs - and it used to be handed `best` alone.  The alternates are bodies
    #    acquire ALREADY compiled and measured, so the extra cost is the ~3 s chain and
    #    no compiles.  The pool is large and measured: 401 open units own more than one
    #    size-equal body (95.68 distinct cells each on average, across recipes), in 253
    #    of them spanning 5+ seq points, and 37,126 size-equal cells in body_measure
    #    carry post='' - measured, then never chained.
    #
    #    WHY THE RUNNER-UP IS WORTH 3 s: the tuple's seq/folded/blocks terms only
    #    APPROXIMATE the residual the fixers actually work on, so two size-equal bodies
    #    at seq 96 and 94 can differ in whether `sched` or `word_move` closes them.  The
    #    ledger cannot yet tell us how often it pays, because post rows recorded the
    #    chain's AFTER state in `objective` and that is null on failure - 12,349 of
    #    12,393 real chains, which also makes "filter objective[0]=1" a circular query
    #    that returns only the successes.  Fixed below, so the next wave can answer it;
    #    until then `candidate_factory.stage_yield -> post_bodies` reports this lever's
    #    own chains and installs separately from the best-body ones.
    holder = guard.check()
    if holder:
        return _claimed_result(module, name, unit, holder, unit_status,
                               cluster, tu_ready, mid=True)
    post = ""
    post_bodies: list[dict] = []
    # RESERVE THE SOURCE CLIMB.  On a size-equal body at >= WORD_CLIMB_MIN_SEQ the climb is
    # the stage with the best per-trial record (19 improvements / 334 trials all-time) and the
    # post chain is the stage that runs first and eats the budget (250-350 s for two 79-fixer
    # chains measured on factory10e).  The alternate body is the worst-measured lever in the
    # whole report (27,554 chains / 38 installs / 803,172 s), so it is the one to drop when
    # the climb still needs its turn.
    #
    # A TEXT-EXACT BODY HAS NO BODY LEFT TO REPAIR.  `best` at size+multiset equal and
    # seq >= 99.99 needs PACKAGING (the extab/extabindex/symtab tail), and a 20-79 fixer
    # chain can only move it away from retail: measured on factory1j (2026-11-17),
    # main:auto_fn_800C93A0_text entered at 100.0 and `post` spent 311 s of the 420 s budget
    # driving the packaged object to seq 58.15 (not adopted, but the budget was gone before
    # the last-mile packaging step could run).  Skip the chain for this class and let 3.41
    # own it.
    _text_exact = bool(best and best.get("size_equal")
                       and float(best.get("seq_exact") or 0) >= 99.99)
    # Measured auto116_072934 (2026-11-20, 45u, 0-net, 301 CPU-s): 44 size-equal bodies at
    # seq 70-100 (avg 90.7) produced exactly 1 word_climb try (0.1 s) because the dispatch
    # below required post_allowed(best).  post_allowed refuses blocks>12 (fixer-chain work,
    # by measurement) but that is the population the word climb owns: 16/45 units were
    # eligible by seq+size yet post_allowed=False (e.g. 20 residual blocks at seq 95.2), so
    # the climb never ran and budget went to flags/recipe/spell micro-attempts with 0 gain.
    # Reserve and dispatch the climb on its own gate; post_allowed still gates fixer chains.
    wc_pending = (WORD_CLIMB_ENABLED and word_climb_eligible(best, _stage_on("word_climb"))
                  and not _text_exact)
    post_deadline = (deadline - (word_climb_budget(best) + 25.0)) if wc_pending else deadline
    # FILL THE BLOCK COUNT BEFORE THE GATE READS IT.  Most `best` rows are served from the
    # tuple memo, and every row written before body_report.metrics measured the count has
    # blocks=NULL - that is how cf07 reached the gate without one on 256 of 257 bodies.
    if best and not _is_exact(best) and _stage_on("post") and not _text_exact \
            and not _source_walled:
        best = ensure_block_count(unit, best)
    if best and not _is_exact(best) and _stage_on("post") and not _text_exact \
            and not _source_walled:
        post_bodies.append(best)
        if POST_EXTRA_BODIES > 0 and time.time() < post_deadline and not wc_pending:
            post_bodies += _post_alternates(best, acquired_rows, POST_EXTRA_BODIES)
    for rank, body in enumerate(post_bodies):
        if rank and (time.time() >= post_deadline or _is_exact(best)):
            break  # the budget is spent, or an earlier body already closed the unit
        # Every post body must carry `src`.  Eight units (m4:fn_8_36E0, main:fn_801D5DC8,
        # main:auto_fn_8006BA14_text, ... measured 2026-11-18) lost their post stage to
        # `KeyError: 'src'` on a best row that only named its file as `path`.
        if not body.get("src") and body.get("path"):
            body = corpus_row_as_body(body)
        body_sha1 = body.get("src_sha1") or ""
        if not body_sha1:
            try:
                body_sha1 = _sha(Path(body["src"]).read_text(errors="replace"))
            except OSError:
                body_sha1 = ""
        primary_gated = not post_allowed(body)
        if primary_gated and not rank:
            # One "skipped-far" row per unit keeps the stage verdict readable; an
            # alternate that fails the same gate is not new information.
            ledger.append({
                "stage": "post", "strategy": "skipped-far", "built": True,
                "objective": list(objective(body)), "improved": False,
                "installable": False, "cost_s": 0.0,
                "verdict": (post_refusal_reason(body)
                            + (f"; {len(post_bodies) - 1} alternate body(ies) also "
                               f"gated" if len(post_bodies) > 1 else ""))[:300],
                "src_sha1": body_sha1})
        if primary_gated:
            # DEFECT #1906: the gate prices the PRIMARY body, not the stored bodies.
            # Run the corpus lever with a plain chain fn; the primary chain's memo and
            # accounting belong only to bodies the gate admitted.
            _gated_spend: list[tuple[str, float]] = []
            _gated_t0 = time.time()
            try:
                from handlers.protofast import post_chain as _gated_post_chain  # noqa: PLC0415

                # The gated lever still deserves the same cell memo as the admitted
                # chain: cf04 measured 37 of 41 plan chains as exact re-runs (4,288
                # CPU-s), and a gated unit can own eight stored bodies.
                _gated_post_chain = memoised_post_chain(_gated_post_chain,
                                                        chain_memo_hits)

                def _gchain(label, *a, **k):
                    _t = time.time()
                    try:
                        return _gated_post_chain(*a, **k)
                    finally:
                        _gated_spend.append((label, round(time.time() - _t, 2)))

                _gc, _gf, _gi, _gb, _took = _stored_body_chains(
                    best, best, body_sha1, {"after_ok": False}, [], None,
                    body, _gchain, _gated_spend, _gated_t0, deadline)
                if _gi is not None:
                    best = _gi
                elif _gc.get("after_ok") and _gb.get("src"):
                    _packed = _timed_measure(_gb["src"], _gb.get("compiler"),
                                             _flags(_gb.get("flags")),
                                             _gc.get("command") or "")
                    _packed["post"] = _gc.get("command") or ""
                    if _better(_packed, best):
                        best = _packed
            except Exception as exc:  # noqa: BLE001 - a gated unit still returns a body
                ledger.append({"stage": "post", "strategy": "error", "built": False,
                               "objective": list(objective(best)), "improved": False,
                               "installable": False,
                               "verdict": f"{type(exc).__name__}: {exc}"[:300],
                               "cost_s": round(time.time() - _gated_t0, 2),
                               "src_sha1": body_sha1})
            continue
        # The fixer chain does real work (plan + run + re-measure) but every `post` row
        # used to be written with cost_s=0.0, so post-stage yield had no cost and the
        # ladder could not see how expensive a repair is.  Time the whole block and
        # attribute it to the one post row, so `stage-cost` is honest.
        post_t0 = time.time()
        try:
            from handlers.protofast import (FIXERS, _CLASS_FIXERS, post_chain,  # noqa: PLC0415
                                                post_plan)
            # Repeated chain cells are served from post_chain_memo (cf04: 37 of 41 plan chains
            # were exact re-runs, 4,288 CPU-s).  Only this stage's calls are wrapped.
            post_chain = memoised_post_chain(post_chain, chain_memo_hits)
            # PER-CHAIN ACCOUNTING.  The whole post block was charged to the ONE row that
            # describes the plan chain (cf07: 98 rows, 7,251 CPU-s, 2 improved), so the
            # ledger could not answer "which of the seven chain attempts deserved its
            # cost" - plan, `all` fallback, close tier, fixpoint, class, each rung, each
            # stored corpus body.  Every call is timed here; a chain that already writes
            # its own row (rung/corpus) takes the measured time, the rest get a row of
            # their own, and the tag row keeps only the work that is not a chain.
            _chain_spend: list[tuple[str, float]] = []

            def _chain(label, *a, **k):
                # (role, seconds, closed?).  `closed` is the chain's own install verdict,
                # so a later wave can price each role without re-deriving it.
                _t = time.time()
                _closed = False
                try:
                    _r = post_chain(*a, **k)
                    _closed = bool(isinstance(_r, dict) and _r.get("after_ok"))
                    return _r
                finally:
                    _chain_spend.append((label, round(time.time() - _t, 2), _closed))

            def _chain_residual(total: float) -> float:
                return max(0.0, round(total - sum(c for _, c, _ in _chain_spend), 2))
            plan = post_plan(unit, src=body["src"], compiler=body.get("compiler"),
                             flags=_flags(body.get("flags")))
            # Spend the FIRST chain on what has actually closed units of this wall, then on
            # the residual's own plan. The measured priors were only used as advice text
            # before, so every wave re-tried the plan's order and none of the ledger's
            # evidence reached the fixer run.
            prior_fixers = [f for f in ((priors or {}).get("by_unit", {}).get(unit) or {})
                            .get("fixers", []) if f in FIXERS]
            plan_fixers = [f for f in (plan.get("planned_fixers") or []) if f in FIXERS]
            fixers = prior_fixers + [f for f in plan_fixers if f not in prior_fixers]
            # A candidate that materialises a PRIVATE `@N` pool entry can never be promoted
            # until that entry is retargeted at the retail module symbol, and the plan does not
            # always name the fixer that does it - two lanes parked units a whole tier for this
            # ("pool_externalize must run before a folded score is recorded"; main:fn_801FCC9C).
            # The fixer is a no-op when the object owns no private pool constant, so ask for it
            # on every chain rather than hoping the plan guesses.
            if "pool_externalize" not in fixers:
                fixers.append("pool_externalize")
            # SIZE IS THE INSTALL PREDICATE for a size-unequal body: no word-level fixer can
            # make it installable while the .text is the wrong LENGTH, and most of the 20-79
            # fixer chain refuses outright on such a body ("size differs (1716 vs 1436)").
            # `insdel_to_fixpoint` is the one registered step that trades deletes for inserts
            # until the register-folded multiset settles, so on a body within 32 B of retail's
            # length it runs FIRST and the rest of the chain works on a body that has a chance.
            # Measured 2026-11-17: 530 of 763 open size-unequal units are inside that bound.
            if (not body.get("size_equal") and _small_size_gap(body)
                    and "insdel_to_fixpoint" not in fixers):
                fixers.insert(0, "insdel_to_fixpoint")
            # SOLO-FIRST LADDER (from the matched corpus, 2026-11-17). Of the 2,197 matched
            # units that needed any real fixer, 511 closed with EXACTLY ONE, and 430 of those
            # 511 were one of four: reg_split 199, addr_form_pre 144, pool_sym 67, base_mat 20.
            # In the canonical order those four sit at steps ~50-73, behind seventy earlier
            # fixers that each get a chance to rewrite the text first.
            #
            # GATED ON multiset_equal, and that gate is the whole finding: measured on 9 open
            # units, all four solo fixers return the SAME residue on every one of them and that
            # residue equals the raw body's - they all refuse. Each of the four is a proof-
            # gated fixer whose precondition is a body of retail's SHAPE (same instruction
            # multiset); on a body whose shape is wrong they are not weak, they are inapplicable.
            # So the single-fixer closes in the matched corpus were bodies a lane had already
            # made shape-correct, and the factory should spend these four trials only on the
            # bodies where shape is already right - otherwise it is four compiles of nothing.
            solo_best = None
            if body.get("multiset_equal") and not _is_exact(best):
                for _solo in ("reg_split", "addr_form_pre", "pool_sym", "base_mat"):
                    if time.time() >= deadline - 10:
                        break
                    _row = _timed_measure(body["src"], body.get("compiler"),
                                          _flags(body.get("flags")), _solo)
                    if not _row:
                        continue
                    _row["post"] = _solo
                    if _better(_row, solo_best or best):
                        solo_best = _row
                    if _is_exact(_row):
                        solo_best = _row
                        break
            if solo_best:
                ledger.append({"stage": "post", "strategy": f"solo:{solo_best['post']}",
                               "built": True, "objective": list(objective(solo_best)),
                               "improved": _better(solo_best, best),
                               "installable": _is_exact(solo_best),
                               "verdict": "single-fixer close from the matched corpus shape",
                               "cost_s": round(time.time() - post_t0, 2),
                               "src_sha1": body_sha1})
                if _better(solo_best, best):
                    best = solo_best
                if _is_exact(best):
                    break
            # CHAIN-FIRST FALLBACK (institutionalised from laneChainFirst, which closed 10
            # units / 4,840 B with ZERO source edits): the plan's subset can fail while the
            # CANONICAL chain closes the same body, and a plan-A subset is chosen from priors,
            # not from what this body needs. When the plan's chain does not reach the install
            # verdict, give the body one canonical-chain attempt before it is parked - that is
            # the difference between "needs authoring" and "needs a registered post".
            # CLOSE TIER FIRST (see close_tier_first).  On the band it names, the plan's
            # 35-41 fixer chain is the wrong first experiment: it costs ~236 s a body and the
            # tier that owns the class was only reachable as a fallback.  It replaces the
            # primary chain; the plan chain becomes the untried one below.
            _tier_first = close_tier_first(body)
            if _tier_first:
                primary_fixes, primary_order = ["all", "close"], "explicit"
            else:
                primary_fixes, primary_order = (fixers or None), "canonical"
            chain = _chain("close_tier" if _tier_first else "plan",
                           unit, body["src"], fixes=primary_fixes,
                               order=primary_order,
                               compiler=body.get("compiler"),
                               flags=_flags(body.get("flags")))
            # A canonical chain that IMPROVES the tuple but does not reach the install
            # verdict was thrown away: the fallback only kept it when `after_ok`.  Measured
            # 2026-11-14: the canonical chain takes m8:fn_11_1EA9C from seq 86.91 to 89.88
            # in ~11 s, and the factory's own search of the same unit returned 86.91
            # because this branch discarded it.  A better body is worth keeping even when
            # the unit is not closed: it is what the next chain, the next wave and the
            # lander all start from.
            improved_by_all = None
            if not chain.get("after_ok") and fixers:
                # WHICH CHAIN IS THE UNTRIED ONE.  Normally the plan chain ran first and
                # `all` is the experiment; when the close tier led, the plan chain is the
                # experiment and re-running the tier would be the same work twice.
                _fb_fixes = (fixers or None) if _tier_first else None
                _fb_spec = (fixers or ["all"]) if _tier_first else ["all"]
                _all = _chain("all", unit, body["src"], fixes=_fb_fixes,
                                  compiler=body.get("compiler"),
                                  flags=_flags(body.get("flags")))
                if _all.get("after_ok"):
                    chain = _all
                    fixers = _fb_spec
                elif _all.get("command"):
                    _cand = _timed_measure(body["src"], body.get("compiler"),
                                           body.get("flags"), _all.get("command") or "")
                    _cand["post"] = _all.get("command") or ""
                    if _better(_cand, best):
                        chain = _all
                        fixers = _fb_spec
                        improved_by_all = _cand
            # THE CLOSE TIER.  `all` is the canonical 77-fixer order and it is what every
            # sweep cell pays for, so the last-mile adopt fixers (word_copy_adopt, bclr_fold,
            # sym_bind_fix, reloc_adopt_equal, main6_relign, ...) are deliberately not in it.
            # Nothing else named them either, so 12 registered fixers had never run once in
            # 68,779 candidate rows - measured 2026-11-15, and ~10 more fixer scripts on disk
            # were not even registered.  They are the difference between "text equal, refused
            # on relocations" and a closed unit, which is exactly what this stage is for.
            #
            # Gated on SIZE EQUALITY, and only that - measured 2026-11-15 on the 336 bodies
            # that are size-equal with a different multiset (the population an earlier
            # narrower gate excluded): `all,close` improved 5 of 6 sampled units and took
            # main:auto_03_80057218_text 18.2 % -> 100.0 %, main:auto_fn_800267A4_text
            # 28.8 % -> 71.9 %.  The work is done by insdel_word + reg_copy + the adopters,
            # none of which can act on a size-mismatched body, so size equality is the exact
            # predicate.  Cost when it fires: one chain (~25 s); cost otherwise: nothing.
            if not chain.get("after_ok") and not improved_by_all \
                    and body.get("size_equal") and not _tier_first:
                try:
                    _ct = _chain("close_tier", unit, body["src"], fixes=["all", "close"],
                                     order="explicit",
                                     compiler=body.get("compiler"),
                                     flags=_flags(body.get("flags")))
                except Exception:  # noqa: BLE001 - a refused tier is not a failure
                    _ct = None
                if _ct and _ct.get("after_ok"):
                    chain = _ct
                    fixers = ["all", "close"]
                elif _ct and _ct.get("command") \
                        and float(_ct.get("after_pct") or 0) > float(best.get("pct") or 0):
                    # The tier moved the packaged object but did not close it: keep it when a
                    # proper measurement says the tuple improved, on the same evidence rule as
                    # the `all` fallback above.
                    _cand = _timed_measure(body["src"], body.get("compiler"),
                                           body.get("flags"), _ct.get("command") or "")
                    _cand["post"] = _ct.get("command") or ""
                    if _better(_cand, best):
                        chain = _ct
                        fixers = ["all", "close"]
                        improved_by_all = _cand
            # SMALL SIZE GAP: THE FIXPOINT DRIVER IS THE ONE CHAIN ELEMENT THAT CHANGES
            # LENGTH.  `all` contains `insdel_word` ONCE, so a body that owes four or eight
            # words gets one pair and stops; `insdel_to_fixpoint` is the registered driver
            # that applies the same delete/insert trade until its own multiset-equality
            # proof settles.  It was reachable only from the seq>=99.99 close tier and the
            # size-equal rung ladder, so the exact population it was written for - a small
            # function a few words long - never ran it.  Gated on an ABSOLUTE gap, not the
            # ratio: 4 % of a 96-byte function is 4 bytes, which is why the ratio gate
            # refused bodies the driver could close.
            if (not chain.get("after_ok") and not body.get("size_equal")
                    and _small_size_gap(body) and time.time() < deadline - 25):
                _spec = ""
                try:
                    import chain_variant_sweep as _CVS  # noqa: PLC0415
                    _spec = (_CVS.chains(unit) or {}).get("fixpoint") or (
                        "insdel_to_fixpoint,reg_copy,order_adopt,reloc_adopt_equal")
                    _ft = _chain("fixpoint", unit, body["src"], fixes=[_spec],
                                 order="explicit",
                                     compiler=body.get("compiler"),
                                     flags=_flags(body.get("flags")))
                except Exception:  # noqa: BLE001 - a refused rung is not a failure
                    _ft = None
                if _ft and _ft.get("after_ok"):
                    chain = _ft
                    fixers = [_spec]
                elif _ft and _ft.get("command") \
                        and float(_ft.get("after_pct") or 0) > float(best.get("pct") or 0):
                    _cand = _timed_measure(body["src"], body.get("compiler"),
                                           body.get("flags"), _ft.get("command") or "")
                    _cand["post"] = _ft.get("command") or ""
                    if _better(_cand, best):
                        chain = _ft
                        fixers = [_spec]
                        improved_by_all = _cand
            # CLASS-ONLY CHAIN.  `fixers` merges the measured priors with the plan, which makes
            # one long chain: the prior half can leave the object in a state where the class
            # rung is a no-op (most adopters are gated on what the earlier steps changed).
            # A chain made ONLY of the residual class's fixers is a different experiment and
            # costs one chain on the last mile - this is the dispatcher gap that made the
            # `displacement` lever text appear while the rung never actually ran
            # (m8:fn_11_22D0: post ran `alt1+all,insdel_to_fixpoint,addr_form_pre,...` and
            # never tried indexed_disp/slot_perm).
            if (not chain.get("after_ok") and body.get("size_equal")
                    and time.time() < deadline - 25):
                _classes = (plan.get("classes") or {}) if isinstance(plan, dict) else {}
                _cls = ""
                if _classes:
                    _cls = max(_classes, key=lambda k: int(_classes.get(k) or 0))
                _cls_fixers = [f for f in (_CLASS_FIXERS.get(_cls) or []) if f in FIXERS]
                if _cls_fixers:
                    try:
                        _cc = _chain(f"class:{_cls}", unit, body["src"],
                                         fixes=_cls_fixers,
                                         compiler=body.get("compiler"),
                                         flags=_flags(body.get("flags")))
                    except Exception:  # noqa: BLE001 - a refused class chain is not a failure
                        _cc = None
                    if _cc and _cc.get("after_ok"):
                        chain = _cc
                        fixers = _cls_fixers
                    elif _cc and _cc.get("command"):
                        _cand = _timed_measure(body["src"], body.get("compiler"),
                                               body.get("flags"), _cc.get("command") or "")
                        _cand["post"] = _cc.get("command") or ""
                        if _better(_cand, best):
                            chain = _cc
                            fixers = _cls_fixers
                            improved_by_all = _cand
            # THE MEASURED CHAIN LADDER.  `tools/chain_variant_sweep.py` records the chains
            # that actually pass `unit_sections.verdict`, including the DOUBLE pass laneJ
            # closed 11,636 B with (every .text-gated fixer refuses while .text still
            # differs, so the canonical chain has to run AGAIN after the adopters) and the
            # trailing `reloc_adopt_equal` that repairs a word move which dropped its ADDR16
            # relocation.  Nothing called the tool, so those two shapes were unreachable from
            # the factory even though they are the cheapest closes the ledger knows about.
            # One rung each, only on the last mile, only after `all,close` has failed.
            #
            # DEFECT #1416: the gate was `not improved_by_all`, so ANY gain from the `all`
            # fallback - even one word of folded_exact - locked the rungs out.  A unit whose
            # canonical chain improves by a point and whose DOUBLE pass would close it was
            # therefore never offered the rungs.  The corpus tier below already uses the right
            # predicate (`not _is_exact(...)`), and this now matches it: the rungs are post
            # chains over a body that already exists (no compile) and stay gated on size
            # equality, which is the exact predicate for the adopters that do the work.
            # RESERVE THE CORPUS WINDOW.  The corpus block below is the best stage the ledger
            # has (25 chains / 23 improved = 92 %, ~25 s each, no compile) and it is scheduled
            # LAST, behind the plan chain and these rungs.  Measured 2026-11-18 on pass
            # auto66_083102: the rungs spent the unit budget first (24 rung rows, 0 improved)
            # and the corpus stage ran ZERO times on the three units that finished.  A rung
            # may not consume the slot that pays: stop the rung ladder early enough to leave
            # the corpus window POST_CORPUS_BODIES * 30 s.
            _corpus_reserve = POST_CORPUS_BODIES * 30.0 + 30.0
            # RUNGS ARE REFINEMENTS, NOT A FIRST MOVE.  Measured on pass auto68_090115: 436
            # rung attempts across 50 units, ZERO improved, ZERO installable, while the rung
            # ladder consumed the budget the corpus window needed.  A rung (double_pass,
            # fixpoint_sym, reloc_adopt, ...) is a second pass over a body a chain has ALREADY
            # moved; when nothing moved, there is nothing for it to refine.  The canonical
            # `all` still runs as the primary chain's fallback, so `all` is not lost here.
            if not chain.get("after_ok") and not _is_exact(improved_by_all or best) \
                    and bool(improved_by_all) \
                    and body.get("size_equal") \
                    and time.time() < deadline - _corpus_reserve:
                try:
                    import chain_variant_sweep as _CVS  # noqa: PLC0415
                    _ladder = _CVS.chains(unit)
                except Exception:  # noqa: BLE001
                    _ladder = {}
                # THE RUNG ORDER IS THE LEDGER'S, NOT THE LOOP'S.  `chain_variant_sweep`
                # already records the FIVE chain (fixpoint: insdel_to_fixpoint, reg_copy,
                # order_adopt, reloc_adopt_equal) as the cheapest close it has - a lane closed
                # 54 units with it and suggested it be the first pass of every wave - and the
                # doubled pass with a trailing `all` for units that are .text-exact and still
                # refused.  Neither was reachable here: the ladder only ever asked for
                # `double_pass` and `reloc_adopt`, so `fixpoint` and `double_pass_adopt` sat
                # in the same dict unused.  Cheapest first, and stop at the first rung that
                # closes, so the expensive double pass is only paid for when it is needed.
                # THE RUNG LIST LIVES IN THE TOOL, NOT HERE.  This tuple was hand-copied and
                # immediately drifted: it omitted `all` (the single highest-yield chain in the
                # corpus measurement, 31 units), `double_pass_1`, `all_extab_sym` and
                # `reg_copy_split` (which chain_variant_sweep's own docstring records as the
                # cheapest close for a high-folded body).  Read the measured order instead, so
                # adding a chain to the tool reaches the factory without a second edit.
                _rungs = [r for r in getattr(_CVS, "MEASURED_RUNG_ORDER", ()) if r in _ladder]
                for _rung in _rungs or ("fixpoint", "fixpoint_sym", "sym_adopt",
                                        "double_pass", "double_pass_adopt", "reloc_adopt"):
                    if time.time() >= deadline - _corpus_reserve:
                        break    # the corpus window owns the rest of the budget
                    _spec = _ladder.get(_rung)
                    if not _spec or chain.get("after_ok"):
                        continue
                    try:
                        _lt = _chain(f"rung:{_rung}", unit, body["src"], fixes=[_spec],
                                         order="explicit",
                                         compiler=body.get("compiler"),
                                         flags=_flags(body.get("flags")))
                    except Exception:  # noqa: BLE001 - a refused rung is not a failure
                        continue
                    # A RUNG MUST LEAVE A TRACE.  The rung's own result used to be invisible:
                    # the post row keeps the plan chain's name, so `candidate_try` could not
                    # answer "has this unit tried double_pass / fixpoint_sym / reg_copy_split?".
                    # Measured 2026-11-18: 1,027 of 1,027 units show 5-7 of the 12 named rungs
                    # absent from their strategy strings, and there was no way to tell an
                    # untried rung from a tried-and-refused one.  One row per attempt, zero cost
                    # (the block's time is attributed to the primary post row), so the next
                    # pass - and a lane - can read what has actually been tried.
                    ledger.append({
                        "stage": "post", "strategy": f"rung:{_rung}",
                        "built": True, "objective": list(objective(best)),
                        "improved": bool(_lt.get("after_ok")),
                        "installable": bool(_lt.get("after_ok")),
                        "verdict": (f"rung {_rung}: "
                                    f"{'closed' if _lt.get('after_ok') else 'no close'}; "
                                    f"after_pct={_lt.get('after_pct')}")[:300],
                        "cost_s": _chain_spend[-1][1], "src_sha1": body_sha1})
                    if _lt.get("after_ok"):
                        chain = _lt
                        fixers = [_spec]
                        improved_by_all = None
                        break
                    if _lt.get("command") and float(_lt.get("after_pct") or 0) \
                            > float(best.get("pct") or 0):
                        _cand = _timed_measure(body["src"], body.get("compiler"),
                                               body.get("flags"), _lt.get("command") or "")
                        _cand["post"] = _lt.get("command") or ""
                        if _better(_cand, best):
                            chain = _lt
                            fixers = [_spec]
                            improved_by_all = _cand
            # THE HISTORICAL CORPUS.  Everything above chains the body this search just
            # built.  A size-equal body measured by an earlier wave is the same
            # opportunity and it was never taken: the ledger holds 7,794 such bodies over
            # 320 open units with post='' (measured 2026-11-15).  Each is ~25 s of chain
            # and no compile, and the chain is the only stage that can install one.  Runs
            # only while the unit is still not exact, so a closed unit pays nothing.
            # DEFECT #1906: the stored-body lever is shared with the `skipped-far` branch
            # above, where the primary body's gate must not suppress it.  Each stored body
            # is priced by its own measured tuple, not by the primary body's block count.
            chain, fixers, improved_by_all, body, _corpus_taken = _stored_body_chains(
                best, improved_by_all or best, body_sha1,
                chain, fixers, improved_by_all, body,
                _chain, _chain_spend, post_t0, deadline)
            if True:
                # An alternate's strategy is tagged `altN+...` so the ledger can answer
                # "did chaining a second body ever pay?" with one LIKE, instead of the
                # question being unanswerable because both rows look identical.
                tag = ("+".join(fixers) if not rank
                       else f"alt{rank}+" + "+".join(fixers))
                for _lab, _c, _closed in _chain_spend:
                    if _lab.startswith(("rung:", "corpus:")):
                        continue   # that row already carries its own measured cost
                    ledger.append({"stage": "post", "strategy": f"chain:{_lab}",
                                   "built": True, "objective": list(objective(body)),
                                   "improved": _closed, "installable": _closed,
                                   "verdict": f"chain attempt: {_lab}"[:300],
                                   "cost_s": _c, "src_sha1": body_sha1})
                if chain.get("after_ok") or improved_by_all:
                    body_post = chain.get("command") or ""
                    # Re-measure the PACKAGED object: the chain's verdict is the
                    # install proof, but the tuple (and the body we hand over) must
                    # describe the object that will be installed, not the raw body.
                    packaged = improved_by_all or _timed_measure(
                        body["src"], body.get("compiler"), body.get("flags"), body_post)
                    # The packaged row is what an install would produce, so only ITS verdict
                    # may be called installable. This used to force installable=True whenever
                    # the chain reported after_ok, even when the re-measure disagreed: a false
                    # green that `--land` would then submit.
                    packaged["post"] = body_post
                    packaged_exact = _is_exact(packaged)
                    ledger.append({"stage": "post", "strategy": tag,
                                   "built": True, "objective": list(objective(packaged)),
                                   "improved": bool(_better(packaged, best)),
                                   "installable": packaged_exact,
                                   "verdict": ("install verdict after chain" if packaged_exact
                                               else ("improved tuple after chain (not installable)" if improved_by_all else "; ".join(
                                                   (packaged.get("not_installable") or
                                                    ["packaged object is not exact"])[:2]))),
                                   "cost_s": _chain_residual(time.time() - post_t0),
                                   "src_sha1": _sha(
                                       Path(packaged["src"]).read_text(errors="replace"))})
                    # Adopt it only when it actually wins.  The old unconditional
                    # `best = packaged` could hand back a WORSE body than the ladder had
                    # already reached when the chain said ok and the re-measure did not.
                    if _better(packaged, best):
                        best = packaged
                        post = body_post
                else:
                    # The tuple records the BODY THE CHAIN WAS GIVEN, not the chain's
                    # after-state.  It used to be [after_size_equal, None, after_seq,
                    # after_folded], and after_size_equal is null whenever the chain
                    # fails, so 12,349 of 12,393 real post rows carried objective[0]
                    # = NULL.  That made the stage unqueryable and produced a circular
                    # result when someone asked "which bodies does a chain close?":
                    # filtering objective[0]=1 selects only the 44 SUCCESSES, which then
                    # "prove" that chains only close size-equal bodies.  The after-state
                    # still matters, so it goes in the verdict where it can be read
                    # without being mistaken for a measurement of the input.
                    after_txt = (f"after: size_equal={chain.get('after_size_equal')} "
                                 f"seq={chain.get('after_seq_exact')} "
                                 f"folded={chain.get('after_folded_exact')}")
                    ledger.append({"stage": "post", "strategy": tag,
                                   "built": True,
                                   "objective": list(objective(body)),
                                   "improved": False, "installable": False,
                                   "verdict": ((chain.get("first_blocking_reason") or {}).get(
                                       "reason", "chain did not reach the install verdict")
                                       + " | " + after_txt)[:300],
                                   "cost_s": _chain_residual(time.time() - post_t0),
                                   "src_sha1": body_sha1})
        except Exception as exc:  # noqa: BLE001
            ledger.append({"stage": "post", "strategy": "error", "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300], "cost_s": 0.0,
                           "src_sha1": body_sha1})
            break  # the fixers themselves are broken; another body will fail the same way

    best = _enforce_seq_anchor(best)
    # 3.41 THE LAST MILE ON A BODY THIS WAVE JUST MADE EXACT.
    # Stage 0 (`close`) re-verifies the bodies the LEDGER already scored at retail's sequence.
    # A body that reaches size+multiset equal and seq 100 INSIDE the post stage never sees it:
    # measured on wave factory20c (2026-11-17), main:auto_fn_800C93A0_text went 61.23 -> 100.0
    # in `post: all+close` and was persisted with blocker `extab` - .text byte-exact and the
    # candidate .extab missing against retail's 8 B.  That object was compiled with
    # `-Cpp_exceptions off`, and an object compiled without `-Cpp_exceptions on` cannot own the
    # exception tables at all (the ledger's own extab slicer, tools/extab_hand_lift.py, exists
    # for exactly this).  Give the exact body both last-mile levers here, while it is in hand:
    # the exception flag, then the packaging tail.  The INSTALL VERDICT decides; a tuple tie is
    # not a loss and must not discard a closable object.
    if (best and not _is_exact(best) and best.get("size_equal")
            and float(best.get("seq_exact") or 0) >= 99.99
            and time.time() < deadline - 15):
        _lm_comp = best.get("compiler") or best.get("effective_compiler")
        _lm_flags = list(_flags(best.get("flags") or best.get("effective_flags")) or [])
        _on_flags = exc_on_flags(_lm_flags)
        if CLOSE_EXC_ON_ENABLED and _on_flags is not None and time.time() < deadline - 12:
            _row = _timed_measure(best["src"], _lm_comp, _on_flags)
            if _row:
                _imp = _is_exact(_row) or _better(_row, best)
                if _imp:
                    best = _row
                _note("close", "exc-on", _row, _imp, _row.get("src_sha1") or "")
        try:
            from handlers.protofast import _post_command  # noqa: PLC0415
        except Exception:  # noqa: BLE001
            _post_command = None
        try:
            from handlers.protofast import CLOSE_PACKAGE as _PKG  # noqa: PLC0415
            from handlers.protofast import CLOSE_EXTAB_BREAK as _EXT  # noqa: PLC0415
            from handlers.protofast import last_mile_post as _last_mile  # noqa: PLC0415
        except Exception:  # noqa: BLE001
            _PKG, _EXT, _last_mile = (), (), None
        if _post_command is not None and not _is_exact(best) \
                and time.time() < deadline - 10:
            _lm_base = str(best.get("post") or "").strip()
            for _rung, _tail in (
                    ("tail", ("savereg_extab", "extab_fpstate", "extab_len",
                              # a body that never emitted the pair at all (a C body with
                              # nothing to attach, an asm-block body that cannot name the
                              # section) can only get retail's own bytes; no-op otherwise
                              "autolink_extab",
                              # private jump table on a text-exact body: see the close-tail
                              # comment; refuses unless .text already equals retail's.
                              "jumptable_sym",
                              "surplus_section", "local_sym_alias", "reloc_canon")),
                    ("tail_surplus", ("surplus_section", "drop_data")),
                    # DEFECT #2137: every fixer in CLOSE_PACKAGE refuses unless .text is
                    # already retail's, so price it only on a text-exact body.  The stage-0
                    # ladder runs it whenever seq>=99.99; this post-tail ladder keeps its
                    # own (stricter) gate so a word-differing body never pays for ten no-ops.
                    ("package", _PKG),
                    # DEFECT #2141: the retail-derived rename + explicit-order tail that
                    # breaks the extab/relocation/symbol gate cycle. Same text-exact gate.
                    ("extab_break", _EXT)):
                # A source-level section mismatch was already proved on this body: the
                # ordinary close_tail memo reopens on every post_chain_sig bump, this one
                # does not.  MEASURED auto147_105329 (2026-11-24), 171.6 s + 116.9 s tails.
                if source_blocked_close(unit, best):
                    break
                if _is_exact(best) or time.time() >= deadline - 8:
                    break
                if _rung == "package" and (not _PKG or float(best.get("seq_exact") or 0) < 99.99):
                    continue
                if _rung == "extab_break" and (not _EXT or float(best.get("seq_exact") or 0) < 99.99):
                    continue
                try:
                    if _rung == "extab_break":
                        # Same post as close_exact_wave: text phase + current packaging +
                        # explicit gate-cycle tail. See last_mile_post in protofast.
                        if _last_mile is None:
                            continue
                        _cmd = _last_mile(unit, best["src"], best.get("effective_compiler")
                                          or best.get("compiler"),
                                          _flags(best.get("effective_flags")
                                                 or best.get("flags")), _lm_base)
                        if not _cmd:
                            continue
                    else:
                        _tail_cmd = _post_command(module, name, list(_tail))
                        _cmd = f"{_lm_base} && {_tail_cmd}" if _lm_base else _tail_cmd
                except Exception:  # noqa: BLE001 - a refused rung is not a failure
                    continue
                # The tail chain is rebuilt and recompiled from the SAME cell on every wave.
                # A measured non-improving (body, compiler, flags, base post, rung) will not
                # improve on the next wave either: main:fn_80174A94 (relocation-only residue)
                # and main:__init_data (source-level .init size mismatch) burned ~3,955 CPU-s
                # over 25 such tries with 0 installs.  Unlike the stage-0 close rungs this
                # ladder had no failure memo.  Skip a recorded-failed cell; record on a
                # non-improving result (lever_failure_key already folds in post_chain_sig,
                # so landing a new fixer invalidates the memo automatically).
                _ctsig = "|".join([
                    str(best.get("src_sha1") or ""), str(_lm_comp or ""),
                    normalise_flags(" ".join(_lm_flags or [])), _rung, _cmd])
                _ctkey = lever_failure_key(unit, "close_tail", _ctsig)
                if _lever_failure_get(_ctkey):
                    continue
                _pk = _timed_measure(best["src"], _lm_comp, _lm_flags, _cmd)
                _pk["post"] = _cmd
                _imp = _is_exact(_pk) or _better(_pk, best)
                if _imp:
                    best = _pk
                _note("close", f"post-tail:{_rung}", _pk, _imp,
                      str(best.get("src_sha1") or ""))
                if source_only_packaging_block(_pk):
                    record_source_block(unit, _pk, "post-tail met a source-level section "
                                                   "mismatch")
                    break
                if not _imp:
                    _lever_failure_put(_ctkey, unit, "close_tail", _ctsig,
                                       f"post-tail:{_rung} did not improve")

    best = _enforce_seq_anchor(best)
    # 3.42 FIXER-FAMILY CLIMB (opt-in).  Every chain above is a fixed recipe: `all` is 79
    # fixers in one order, and the post stage samples at most a handful of such points.  A
    # chain is NOT monotone - measured 2026-11-17, `all` takes m10:fn_13_79E0 from 264 to 147
    # differing WORDS while its block count RISES 50 -> 64 - so a unit whose chain is a net
    # loss can still contain a repair the pipeline throws away.  `fixer_climb` drops one fixer
    # FAMILY at a time from `all` and keeps the drop when the word residue shrinks, which is
    # ~9 compiles instead of the 79 a one-fixer prune costs.  Off by default: it spends real
    # compiles and the family table is new, so a wave turns it on deliberately.
    if (os.environ.get("SFA_FIXER_CLIMB", "0") == "1" and best and not _is_exact(best)
            and time.time() < deadline - 60 and _stage_on("climb")):
        _t0 = time.time()
        try:
            import fixer_climb as _FC  # noqa: PLC0415
            _cl = _FC.climb(unit, max_tries=int(os.environ.get("SFA_FIXER_CLIMB_TRIES") or 4),
                            rounds=1, prune=True)
            _cand = None
            if not _cl.get("skipped") and _cl.get("gain", 0) >= 0:
                _m = _timed_measure(_cl["src"], _cl["compiler"], _flags(_cl["flags"]),
                                    _cl["post"])
                if _m:
                    _m["post"] = _cl["post"]
                    _cand = _m
            _improved = bool(_cand and _better(_cand, best))
            if _improved:
                best = _cand
            ledger.append({"stage": "climb",
                           "strategy": ("families-" + ",".join(_cl.get("dropped_families") or []))
                           if _cl.get("dropped_families") else "none-dropped",
                           "built": not _cl.get("skipped"),
                           "objective": list(objective(best)) if best else [],
                           "improved": _improved,
                           "installable": bool(best and _is_exact(best)),
                           "verdict": (f"{_cl.get('base_words')}w -> {_cl.get('best_words')}w"
                                       f" in {_cl.get('tries')} tries"),
                           "cost_s": round(time.time() - _t0, 2),
                           "src_sha1": best.get("src_sha1") if best else ""})
        except Exception as exc:  # noqa: BLE001 - a broken climb must not lose the unit
            ledger.append({"stage": "climb", "strategy": "error", "built": False,
                           "objective": list(objective(best)) if best else [],
                           "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:200],
                           "cost_s": round(time.time() - _t0, 2), "src_sha1": ""})

    # 3.45 THE WORD-DRIVEN CLIMB.  Everything above edits the OBJECT.  The bodies that are
    # still open at this point are the ones no fixer can reach: a word diff of one to five
    # instructions where the difference is a condition, an argument order, a literal or a
    # signedness in the SOURCE.  `tools/word_climb.py` compiles the body, diffs it against the
    # retail split and generates source variants from that diff, keeping only strict
    # improvements.  Gated on size equality and near-exact sequence, because a one-token edit
    # cannot move a body whose shape is wrong; the chain then gets one chance to close the
    # climbed body, so a source-level win still becomes an installable one.
    # Not gated on post_allowed: that admits/fences fixer chains by residual block count
    # (the climb's blocks>12 population is its target - see wc_pending, auto116_072934).
    # The failed-lever memo stops the measured auto118 repeat: 20 climbs / 3,026 s / 0
    # accepted, the same bodies re-climbed 3-4 times with identical equal-word verdicts.
    # The skip is written to the ledger so per-wave stage analysis can count the time saved
    # (single-unit probe: 158.2 s climb on the first run, 0 s and 72 redirected tries on the
    # second).
    _climb_here = (WORD_CLIMB_ENABLED
                   and word_climb_eligible(best, _stage_on("word_climb")) and not _text_exact)
    if _climb_here and word_climb_exhausted(unit, best):
        ledger.append({"stage": "word_climb", "strategy": "memo-skip", "built": False,
                       "objective": list(objective(best)) if best else [],
                       "improved": False, "installable": False,
                       "verdict": "failed-lever memo: no accepted gain on this body/tool epoch",
                       "cost_s": 0.0,
                       "src_sha1": best.get("src_sha1") if best else ""})
    elif _climb_here and time.time() < deadline - 20:
        try:
            import word_climb as _WC  # noqa: PLC0415
            t0 = time.time()
            _budget = min(word_climb_budget(best), max(8.0, deadline - time.time() - 15))
            _comp = (best.get("effective_compiler") or best.get("compiler") or "GC/2.6")
            _flg = _flags(best.get("effective_flags") or best.get("flags"))
            # The score in `best` is the product of a fixer chain.  Climbing the raw source
            # measured a different object (98.56 -> 57.55 on prove20's fn_800267A4), so the
            # hints described residue the body does not have and every move lost.  Hand the
            # climb the chain that produced the score it is trying to improve.
            _pst = str(best.get("post") or "")
            if not _pst:
                try:
                    from handlers.lanes import _conf  # noqa: PLC0415
                    _mw2, _fl2, _posts2 = _conf()
                    _pst = (_posts2.get(f"{module}:{name}") or _posts2.get(name) or "")
                except Exception:  # noqa: BLE001 - no chain is a valid state
                    _pst = ""
            _wc = _WC.climb(unit, best["src"], _comp, _flg, post=_pst,
                            budget_s=_budget, max_tries=WORD_CLIMB_TRIES)
            _gain = int(_wc.get("gain") or 0)
            _cand = None
            _improved = False
            if _gain > 0 and _wc.get("best_text"):
                _suffix = Path(str(best["src"])).suffix or ".c"
                _p = _write(wave, module, name, _wc["best_text"], _suffix)
                # SAME CHAIN THE CLIMB SCORED WITH.  word_climb.build_obj compiles every
                # variant with `post=_pst` and counts equal .text words on THAT object, but
                # this measurement used post="" - an unchained body - so every equal-word
                # gain compared against `best`'s fully-chained seq_exact and was rejected.
                # Measured auto119_112505: 7 climbs / 813.7 s / 0 accepted, verdicts like
                # "10/127 -> 83/127 equal words" with no tuple movement.  score and accept
                # must describe the same object or the lever can never fire.
                _cand = _timed_measure(_p, _comp, _flg, _pst)
                if not _is_exact(_cand) and time.time() < deadline - 8:
                    try:
                        _cl = post_chain(unit, str(_p), fixes=["all", "close"],
                                         order="explicit", compiler=_comp, flags=_flg)
                    except Exception:  # noqa: BLE001 - a refused chain is not a failure
                        _cl = None
                    if _cl and _cl.get("command") and (
                            _cl.get("after_ok")
                            or float(_cl.get("after_pct") or 0) > float(_cand.get("pct") or 0)):
                        _packed = _timed_measure(_p, _comp, _flg, _cl.get("command") or "")
                        _packed["post"] = _cl.get("command") or ""
                        _cand = _packed
                if _accept_candidate(_cand, best):
                    best = _cand
                    _improved = True
                    if _seq_anchor is not None and not _is_exact(best):
                        try:
                            bseq = float(best.get("seq_exact") or -1.0)
                            if bseq >= float(_seq_anchor) - 0.5:
                                _seq_anchor = max(float(_seq_anchor), bseq)
                                _seq_anchor_row = dict(best)
                        except Exception:
                            pass
            _wc_verdict = (f"{_wc.get('equal_before')}/{_wc.get('words')} -> "
                           f"{_wc.get('equal_after')}/{_wc.get('words')} equal "
                           f"words, {_wc.get('tries')} tries, {_wc.get('elapsed_s')}s")
            ledger.append({"stage": "word_climb",
                           "strategy": f"climb+{_gain}w" if _gain > 0 else "climb",
                           "built": bool(_wc.get("tries")),
                           "objective": list(objective(best)) if best else [],
                           "improved": _improved,
                           "installable": bool(best and _is_exact(best)),
                           "verdict": _wc_verdict,
                           "cost_s": round(time.time() - t0, 2),
                           "src_sha1": best.get("src_sha1") if best else ""})
            # Equal-word gains that the objective did not accept must not be paid for again
            # on the next wave (auto118: 20 tries, 3,026 s, 0 accepted, same bodies repeated).
            # DEFECT #2243: a ZERO-gain climb wrote no memo at all, so a body whose search
            # found nothing was re-climbed every pass under the same toolchain; only the
            # `gain > 0` case was priced.  Priced now unless the climb ACTUALLY raised the
            # equal-word count and still had tries left to spend (a budget cut is not
            # evidence); the op1_climb probe (2026-12-01) spent 153.6 s / 21 tries on
            # main:auto_fn_8004DB24_text for 385/462 -> 385/462 equal words and must not
            # pay that again.
            _wc_equal_before = int(_wc.get("equal_before") or 0)
            _wc_equal_after = int(_wc.get("equal_after") or 0)
            _climb_budget_hit = (float(_wc.get("elapsed_s") or 0.0)
                                 >= 0.9 * max(1.0, float(_budget)))
            _climb_reachable = _climb_budget_hit and _wc_equal_after > _wc_equal_before
            if not _improved and not _climb_reachable:
                word_climb_record_failure(unit, best, _wc_verdict)
        except Exception as exc:  # noqa: BLE001 - a broken climb must not lose the unit
            ledger.append({"stage": "word_climb", "strategy": "error", "built": False,
                           "objective": list(objective(best)) if best else [],
                           "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:200],
                           "cost_s": 0.0, "src_sha1": ""})

    best = _enforce_seq_anchor(best)
    # 3.5 Annealed local search (C5).  Gated: permute_run compiles every variant,
    # so this only runs when SFA_ANNEAL=1 and there is budget left.  It applies one
    # lever at a time, accepts on objective improvement, and records a stage row.
    if (os.environ.get("SFA_ANNEAL", "0") == "1" and best and not _is_exact(best)
            and time.time() < deadline and _stage_on("anneal")):
        try:
            import random as _rnd  # noqa: PLC0415
            wl = wall_levers(unit).get("strategies") or []
            # top permute_effect strategies as fallback pool
            try:
                _con = advisory_connect()
                try:
                    pool = [r[0] for r in _con.execute(
                        "SELECT strategy FROM permute_effect ORDER BY "
                        "1.0*fixed/(fixed+broke) DESC, fixed DESC LIMIT 12").fetchall()]
                finally:
                    _con.close()
                pool = [s for s in pool if s not in wl]
            except Exception:  # noqa: BLE001
                pool = []
            pool = (wl + pool)[:8]
            _rnd.seed(42)
            t0 = time.time()
            abudget = min(20.0, deadline - time.time())
            aend = time.time() + max(5.0, abudget)
            tries = 0
            while time.time() < aend and pool and not _is_exact(best):
                strat = _rnd.choice(pool)
                try:
                    wl_res = permute_run(
                        unit, best["src"], strategies=[strat],
                        budget=4, jobs=jobs,
                        compilers=[best.get("effective_compiler") or best.get("compiler")]
                        if (best.get("effective_compiler") or best.get("compiler")) else None,
                        flags_sets=[_flags(best.get("effective_flags") or best.get("flags"))])
                    res = wl_res.get("results") or []
                except Exception:  # noqa: BLE001
                    res = []
                tries += 1
                improved_any = False
                for r in res:
                    if r.get("built"):
                        compiles[0] += 1
                        cand_path = _variant_paths({"results": [r]}, 1)
                        if cand_path:
                            row = _timed_measure(cand_path[0],
                                                 best.get("effective_compiler") or best.get("compiler"),
                                                 _flags(best.get("effective_flags") or best.get("flags")))
                            if _accept_candidate(row, best):
                                best = row
                                improved_any = True
                                if _seq_anchor is not None and not _is_exact(best):
                                    try:
                                        bseq = float(best.get("seq_exact") or -1.0)
                                        if bseq >= float(_seq_anchor) - 0.5:
                                            _seq_anchor = max(float(_seq_anchor), bseq)
                                            _seq_anchor_row = dict(best)
                                    except Exception:
                                        pass
                ledger.append({"stage": "anneal", "strategy": strat,
                               "built": bool(res), "objective": list(objective(best)) if best else [],
                               "improved": improved_any, "installable": _is_exact(best),
                               "cost_s": round(time.time() - t0, 2) / max(1, tries),
                               "src_sha1": best.get("src_sha1") if best else "",
                               "verdict": f"{len(res)} variant(s)"})
            ledger.append({"stage": "anneal", "strategy": "done", "built": False,
                           "objective": list(objective(best)) if best else [],
                           "improved": False, "installable": _is_exact(best),
                           "cost_s": round(time.time() - t0, 2), "src_sha1": "",
                           "verdict": f"anneal finished: {tries} trials"})
        except Exception as exc:  # noqa: BLE001
            ledger.append({"stage": "anneal", "strategy": "error", "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "cost_s": 0.0, "src_sha1": "",
                           "verdict": f"{type(exc).__name__}: {exc}"[:200]})

    # 4. Classify the remaining residual so the hand-off names the next lever.
    holder = guard.check()
    if holder:
        return _claimed_result(module, name, unit, holder, unit_status,
                               cluster, tu_ready, mid=True)
    # EVERY FACTORY ARTIFACT LIVES UNDER scratch/cand.  A winning variant can come from
    # permute_run (tools/scratch/permute/...) or a prototyping directory, and persist() then
    # records a path outside the directory the factory owns: `factory_audit` reports every
    # one of those as `scratch-only` error, and a later cleanup can delete the file out from
    # under an installable row.  The text is identical, so re-materialise it under
    # scratch/cand/<wave>/<module>/ and keep the same sha.
    if best and best.get("src"):
        try:
            _p = Path(best["src"])
            _p = _p if _p.is_absolute() else (ROOT / _p)
            _own = (ROOT / "scratch" / "cand").resolve()
            if _p.exists() and _own not in _p.resolve().parents:
                _txt = _p.read_text(errors="replace")
                best["src"] = str(_write(wave, module, name, _txt, _p.suffix or ".c"))
        except OSError:
            pass
    best = _enforce_seq_anchor(best)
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
        next_lever += _prior_wall_note(prior, best)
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
    # DEFECT #1797 (auto150_160620): a wrong opcode bag on a size-equal >=90 body is
    # source-level work.  The generic RESIDUAL_LEVER branch above sends six near-close units
    # to post fixers that cannot add or remove an opcode, hiding the only lever that applies.
    # Keep the measured prior/fixer note after the pipe; the stronger SOURCE-section-wall,
    # TU, asm and packaging branches above still own their own advice.
    if (not _source_walled and bag_source_wall(best)
            and unit_status != "needs-tu"
            and not (best or {}).get("asm_block")
            and (best or {}).get("built")):
        next_lever = f"{bag_source_wall_lever(best)} | {next_lever}"
    if _source_walled:
        # DEFECT #1782: "packaging: run unit_sections" used to be the advice even after
        # the close stage had proved the mismatch needs a SOURCE edit.  Name the exact
        # verdict so the next agent edits the section instead of sweeping fixers.
        next_lever = (f"SOURCE-LEVEL SECTION WALL (no mechanical lever applies): "
                      f"{_source_wall_reason} Edit the source so the section byte count and "
                      "symbol layout match retail (run unit_sections for the exact diff); "
                      "fixer chains cannot change a section size. The source-block memo is "
                      "keyed on body sha + compiler + reason, so this cell reopens on a "
                      "source edit.")

    blocker = _blocker(best or {}, unit_status) if best else "lift"
    if _is_exact(best):
        blocker = ""
    # A body that only reaches a high score under a compiler OUTSIDE retail's own
    # `.comment` family is an artefact of that recipe, not progress: the object it scores
    # can never be built in the module and it will not install. Two lanes burned sweeps on
    # such bodies before noticing (mb05:fn_17_85E8 scored 85.89 only under
    # -opt nocommonsubs; main:fn_801D027C only at GC/3.0a5 against a gc-1.x stamp), so the
    # score is now labelled where the lane reads it.
    family = stamp_compilers(unit)
    comp = (best or {}).get("compiler") or ""
    artefact = bool(family and comp and comp not in family and not _is_exact(best))
    if artefact:
        # ADVISORY, NOT A BLOCKER.  This used to claim the body "cannot install", which is
        # false and steered the next wave off the only recipes that compile at all:
        # 2,372 MATCHED units have a registered compiler outside their .comment family
        # (e.g. GC/2.6 on a gc-1.x stamp), and a unit here whose only compiling recipe is
        # off-family has no family recipe to re-measure at.  The install predicate is the
        # authority, so the body is kept and the real residual lever stays visible.
        next_lever = (f"OFF-FAMILY RECIPE (advisory): best body is {comp}, retail's stamp "
                      f"is {', '.join(family[:2])}; off-family recipes do install (2,372 "
                      f"matched units are off-family) - price it with the install predicate "
                      f"instead of discarding it. " + next_lever)

    return {
        "unit": unit, "module": module, "name": name, "unit_status": unit_status,
        "built": bool(best and best.get("built")),
        "best": best, "ledger": ledger,
        "artefact_compiler": comp if artefact else "",
        "cost_s": round(time.time() - started, 2), "compiles": compiles[0],
        # `epoch` is what makes a repeat a repeat: the writer stores it on every
        # candidate_try row so the next wave can tell "already settled" from "settled
        # by an older version of the tools".  `skipped_repeat` counts the dispatches
        # this pass declined to re-run, which is the guard's own yield.
        "epoch": epoch, "skipped_repeat": skipped[0], "memo_hits": memo_hits[0],
        "chain_memo_hits": chain_memo_hits[0],
        "cache_hits": cache_hits[0],
        "source_kind": source_kind, "residual": residual,
        "residual_class": residual_class, "blocker": blocker,
        "next_lever": next_lever, "tu_cluster": cluster, "tu_ready": ready,
        "needs_new_fixer": bool(needs_new),
        "seq_anchor": _seq_anchor,
        "error_class": None if os.environ.get("SFA_ERROR_RULES", "1") == "0" else
                      _safe_error_class(unit),
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("--wave", default="probe")
    ap.add_argument("--budget-seconds", type=float, default=300)
    ap.add_argument("--shape-budget", type=int, default=32)
    ap.add_argument("--spell-budget", type=int, default=16)
    ap.add_argument("--shallow", action="store_true")
    ap.add_argument("--jobs", type=int, default=None,
                    help="threads inside one unit search (default: auto - fills the "
                         "box once; this CLI is a single unit, so it gets up to 12)")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--lane", default="",
                    help="your own lane name: your OWN live claims are searchable")
    ap.add_argument("--allow-claimed", action="store_true",
                    help="ignore every lane's claim (the factory's lane-scoped pass)")
    a = ap.parse_args(argv)
    if a.jobs is None:
        a.jobs = auto_jobs(1)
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
        # The 5th term: two bodies that tie on size/bag/seq/folded are separated by
        # residual blocks, and a body with NO block count ranks last rather than
        # winning by omission.
        assert _better({"size_equal": 1, "seq_exact": 60.0, "residual_blocks": 3},
                       {"size_equal": 1, "seq_exact": 60.0, "residual_blocks": 40})
        assert _better({"size_equal": 1, "seq_exact": 60.0, "residual_blocks": 3},
                       {"size_equal": 1, "seq_exact": 60.0})
        assert objective({})[4] == -(10 ** 6)
        # The post alternates: ranked by the tuple (which puts size-equal first), deduped
        # by source hash AND path, gate-filtered, and never the best body itself.
        # post_allowed requires residual_blocks <= POST_MAX_RESIDUAL_BLOCKS (0 by default)
        # for known block counts; bodies with more residual blocks are refused.
        _b = {"src": "/x/b.c", "src_sha1": "b", "built": True,
             "size_equal": False, "seq_exact": 70.0, "residual_blocks": 5}
        _rows = [_b,
                 {"src": "/x/w.c", "src_sha1": "w", "built": True,
                  "size_equal": True, "seq_exact": 55.0, "residual_blocks": 0},
                 {"src": "/x/v.c", "src_sha1": "v", "built": True,
                  "size_equal": True, "seq_exact": 96.0, "residual_blocks": 0},
                 {"src": "/x/u.c", "src_sha1": "u", "built": True,
                  "size_equal": False, "seq_exact": 80.0, "residual_blocks": 200},
                 {"src": "/x/t.c", "src_sha1": "t", "built": False,
                  "size_equal": True, "seq_exact": 99.0, "residual_blocks": 0},
                 _b]
        assert [r["src_sha1"] for r in _post_alternates(_b, _rows, 1)] == ["v"]
        # `u` is far (200 blocks) so the gate must drop it.
        assert [r["src_sha1"] for r in _post_alternates(_b, _rows, 9)] == ["v", "w"]
        assert _post_alternates(_b, _rows, 0) == []
        assert _post_alternates(None, [], 3) == []
        # Even high-seq bodies with residual blocks beyond the gate are refused.
        _far = dict(_rows[3], seq_exact=99.0)
        assert [r["src_sha1"] for r in _post_alternates(_b, [_far], 1)] == []
        # auto_jobs keeps workers*jobs near the core count and NEVER above it.
        assert auto_jobs(8, 16) == 2 and auto_jobs(4, 16) == 4
        assert auto_jobs(2, 16) == 8 and auto_jobs(1, 16) == 12
        # The two defaults actually shipped (factory --workers 8, loop --workers 6) keep
        # their old effective value, so deriving changes nothing for a running setup.
        assert auto_jobs(6, 16) == 2 and auto_jobs(8, 16) == 2
        # A worker count at or above the core count gets ONE thread each: 16*2=32
        # compiles on 16 cores is pure oversubscription, not throughput.
        assert auto_jobs(16, 16) == 1 and auto_jobs(24, 16) == 1
        assert auto_jobs(1, 1) == 1  # a one-core box cannot overlap anything
        assert auto_jobs(0, 8) == 8  # a degenerate worker count is treated as 1
        for _w in range(1, 33):
            assert 1 <= auto_jobs(_w, 16) <= 12
            # The product stays at or under the core count, except where one thread per
            # worker already exceeds it - there is no way to run 24 workers on 16 cores
            # without that, and it is the caller's choice of --workers, not ours.
            assert _w * auto_jobs(_w, 16) <= max(16, _w)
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
