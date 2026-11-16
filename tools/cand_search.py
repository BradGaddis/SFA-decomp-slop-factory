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
             "transform:fp_assoc", "transform:global_direct"],
    "extab": ["transform:aligned16_local", "transform:dead_store_guard",
              "transform:global_direct", "transform:fp_assoc",
              "transform:negated_sum", "transform:plain_f32_cast",
              "transform:decl_permute"],
    # jumptable wave 5/6: the table base in the prologue, the indexed (X-form) store, the
    # unscaled byte add, a padded element struct (the stride), and a flat counted loop.
    "jumptable": ["transform:global_base_first", "transform:index_loop",
                  "transform:byte_ptr", "transform:call_arity", "transform:flat_loop",
                  "transform:struct_pad"],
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


# The post stage runs a ~55-step gated chain (~3.5 s per trial). On a body 50+ blocks from
# retail no post fixer can close, so the budget belongs to lift/acquire. Measured blocks are
# the only distance the factory carries; the threshold is deliberately conservative and
# overridable while it is calibrated.
POST_MAX_RESIDUAL_BLOCKS = int(os.environ.get("SFA_POST_MAX_BLOCKS") or 12)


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
    # A SIZE-EQUAL body is worth the chain whatever its block count.  The fixers that close
    # this class are insdel_word (pairs of words), reg_copy (colouring) and the adopters -
    # none of which cares how many blocks are misordered, and all of which need the size to
    # agree.  Measured 2026-11-15 on six size-equal/different-multiset bodies that the old
    # gate SKIPPED: `all,close` improved five of them, took main:auto_03_80057218_text
    # 18.2 % -> 100.0 % and main:auto_fn_800267A4_text 28.8 % -> 71.9 %.  The gate exists to
    # protect the budget, not to protect a body the chain can actually close.
    if best.get("size_equal"):
        return True
    return (best.get("seq_exact") or 0.0) >= 85.0


# How many bodies BEYOND the best one get a fixer chain.  A real chain costs 2.91 s
# measured (12,393 chains / 36,119 s of stage cost) and needs no compile here - the
# alternates are bodies acquire already built.  1 is the setting the measured pool
# supports: 401 open units own more than one size-equal body, 37,126
# size-equal cells in body_measure carry post='', and post is the best-yield heavy stage
# (1.72 installs per 1000 s, 582.6 s per install).  The lever is reported separately by
# candidate_factory.stage_yield -> `post_bodies` so it can be judged on its own numbers.
# Set SFA_POST_EXTRA_BODIES=0 to restore best-only behaviour.
POST_EXTRA_BODIES = int(os.environ.get("SFA_POST_EXTRA_BODIES") or 1)


# How many HISTORICAL size-equal bodies the post stage chains beyond the current best.
# The post stage used to see only the body acquire just built, so 7,794 measured
# size-equal bodies across 320 open units had never had a chain run on them at all
# (`candidate` rows with size_equal=1, post=''): the body was compiled, scored, written
# to the corpus and then abandoned.  A chain is the cheapest thing the factory owns
# (~25 s, no compile) and it is the ONLY thing that can turn such a body into an install.
# `_corpus_bodies` (the acquire ranker's own corpus window) is reused, with a small cap:
# acquire wants DIVERSITY to score, post wants ONE body it can close.
# Set SFA_POST_CORPUS_BODIES=0 to disable.
POST_CORPUS_BODIES = int(os.environ.get("SFA_POST_CORPUS_BODIES") or 2)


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
GENERATOR_VERSION = "2026-11-14.1"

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


def _corpus_bodies(unit: str, limit: int, seen: set[str]) -> list[dict]:
    """Size-equal bodies this unit has ALREADY been measured with, from any source.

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
            rows = con.execute(
                "SELECT b.sha1, b.compiler, b.flags, "
                "       MAX(c.path) path, MAX(w.src) src "
                "FROM body_measure b "
                "LEFT JOIN candidate c ON c.unit=b.unit AND c.sha1=b.sha1 "
                "     AND COALESCE(c.built,0)=1 AND COALESCE(c.asm_block,0)=0 "
                "LEFT JOIN w_cand_src w ON w.unit=b.unit AND w.sha1=b.sha1 "
                "WHERE b.unit=? AND b.size_equal=1 AND COALESCE(b.post,'')='' "
                "  AND (COALESCE(b.seq_exact,0)>=? OR COALESCE(b.folded_exact,0)>=99.99) "
                "GROUP BY b.sha1 "
                "ORDER BY COALESCE(MAX(b.multiset_equal),0) DESC, "
                "         COALESCE(MAX(b.seq_exact),-1) DESC, "
                "         COALESCE(MAX(b.folded_exact),-1) DESC "
                "LIMIT ?", (unit, CORPUS_MIN_SEQ, int(limit) * 4)).fetchall()
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - an empty corpus is not a failure
        return []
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
            suffix = ".cp" if 'extern "C"' in text or "class " in text else ".c"
            p = CAND / "corpus" / module / f"{row['sha1'][:12]}{suffix}"
            p.parent.mkdir(parents=True, exist_ok=True)
            if not p.is_file():
                p.write_text(text)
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
            import re as _re  # noqa: PLC0415
            _con = advisory_connect()
            try:
                for donor, ov in _DI.donors_for(_con, unit, limit=3):
                    _, dname = donor.split(":", 1) if ":" in donor else ("", donor)
                    sp = ROOT / "src" / "GF7E01" / f"{dname}.c"
                    if not sp.is_file():
                        continue
                    text = sp.read_text(errors="replace")
                    # rename the donor's defined function to the target's name
                    text = _re.sub(r"\\b" + _re.escape(dname) + r"\\b", name, text)
                    text = text.rstrip() + "\\n"
                    sha = _sha(text)
                    if sha in seen:
                        continue
                    seen.add(sha)
                    out.append({"text": text, "suffix": ".c", "kind": "donor",
                                "compiler": None, "flags": None, "score": 0.0,
                                "sha1": sha,
                                "path": str(_write(wave, module, name, text, ".c"))})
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
                    sp = ROOT / "src" / "GF7E01" / f"{dname}.c"
                    if not sp.is_file():
                        continue
                    text = sp.read_text(errors="replace").rstrip() + "\\n"
                    sha = _sha(text)
                    if sha in seen:
                        continue
                    seen.add(sha)
                    out.append({"text": text, "suffix": ".c", "kind": "twin",
                                "compiler": None, "flags": None, "score": 0.0,
                                "sha1": sha,
                                "path": str(_write(wave, module, name, text,
                                                   ".c"))})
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
                    p = r.get("path") or ""
                    if not p or not Path(p).is_file():
                        continue
                    seen.add(r["sha1"])
                    text = Path(p).read_text(errors="replace").rstrip() + "\\n"
                    out.append({"text": text, "suffix": Path(p).suffix or ".c",
                                "kind": "corpus", "compiler": r.get("compiler"),
                                "flags": (r.get("flags") or "").split() or None,
                                "score": 0.0, "sha1": r["sha1"],
                                "path": str(_write(wave, module, name, text,
                                                   Path(p).suffix or ".c"))})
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


def run_unit(unit: str, wave: str = "cand", budget_s: float = 600.0,
             shape_budget: int = 48, spell_budget: int = 24,
             deep: bool = True, jobs: int = 2,
             compiled: list[str] | None = None, rounds: int = 2, flag_budget: int = 5,
             compiler_budget: int = 4,
             priors: dict | None = None, tu_ready: dict | None = None,
             allow_claimed: bool = False, own_lane: str = "",
             stages: list[str] | None = None,
             skip_stages: list[str] | None = None) -> dict:
    """Search one unit.  Returns the candidate row the caller should persist.

    `stages` / `skip_stages` name the ladder blocks a caller wants (`acquire`, `lift`,
    `cpp`, `recipe`, `flags`, `shape`, `post`, `anneal`).  A companion loop that has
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
    """
    started = time.time()
    deadline = started + max(30.0, float(budget_s))
    _only = {str(x).strip().lower() for x in (stages or []) if str(x).strip()}
    _skip = {str(x).strip().lower() for x in (skip_stages or []) if str(x).strip()}

    def _stage_on(name: str) -> bool:
        """Should this ladder block run?  `stages` is an allow-list, `skip` wins."""
        if name in _skip:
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
    cache_hits = [0]

    def _repeat(stage: str, key: str, sha: str) -> bool:
        """True when this exact dispatch already completed under this epoch."""
        if not prior or (stage, f"dispatch:{key}", sha) not in prior:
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
        improved = _better(row, best)
        if improved:
            best = row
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
    lift_modes = ["gotos", "passes1", "void", "no-andor", "no-frame"]
    if has_body:
        # A BODY THAT IS WRONG IN SHAPE NEEDS A DIFFERENT SHAPE, NOT ANOTHER EDIT.  Below
        # seq 40 the body's control flow itself is wrong, and the only lever that changes
        # it is m2c's own reconstruction knob: `--passes 3` restructures, `--no-stack-spill`
        # changes the frame model, `--no-unk-inference` types the temporaries differently.
        # The two modes tried before (gotos, no-frame) both keep the DEFAULT structural
        # pass, so every low-seq unit in the bottom-50 - whose bodies are at seq 0-33 -
        # was re-lifted into the same wrong shape and could never improve.  Measured: the
        # six modes cost ~1-2 s each, against a 25 s fixer chain.
        lift_modes = (["gotos", "passes1", "passes3", "no-spill", "no-unk", "no-frame"]
                      if (best.get("seq_exact") or 0) < 40 else [])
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
    if best and not _is_exact(best) and _structurally_near(best) and _stage_on("recipe"):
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
    if deep and best and not _is_exact(best) and _structurally_near(best) \
            and _stage_on("flags"):
        default_flags = " ".join(_flags(best.get("effective_flags") or best.get("flags")))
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
            improved = _better(row, best)
            if improved:
                best = row
            _note("flags", flagline, row, improved, best.get("src_sha1") or "")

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
                    tried, compiles, _base_comp, _base_flags) or best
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
                    class_levers = class_transforms(unit)
                    if class_levers:
                        base_sha = best.get("src_sha1") or ""
                        if not _repeat("classlever", "+".join(class_levers), base_sha):
                            cl = permute_run(
                                unit, best["src"], strategies=class_levers,
                                budget=max(4, 4 * len(class_levers)), jobs=jobs,
                                compilers=[best.get("compiler") or
                                           best.get("effective_compiler") or None],
                                flags_sets=[fl] if fl else None)
                            results = cl.get("results") or []
                            compiles[0] += len(results)
                            best = _search_stage(
                                unit, _variant_paths(cl, 4 * len(class_levers)),
                                best, ledger, "classlever", started, deadline, tried,
                                compiles, best.get("compiler") or best.get("effective_compiler"),
                                fl)
                            _mark_dispatch("classlever", "+".join(class_levers), base_sha,
                                           f"{len(results)} variant(s) from {len(class_levers)} class lever(s)")
                    lever = wall_levers(unit)
                    lever_names = lever.get("strategies") or []
                    base_sha = best.get("src_sha1") or ""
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
                    if lever_names and not _repeat("walllever", "+".join(lever_names),
                                                   base_sha):
                        wl = permute_run(
                            unit, best["src"], strategies=lever_names,
                            budget=max(4, min(shape_budget, 4 * len(lever_names))),
                            jobs=jobs,
                            compilers=[comp] if comp else None,
                            flags_sets=[fl] if fl else None)
                        results = wl.get("results") or []
                        round_rows += results
                        # permute_run compiles its own variants internally, so these are
                        # real compiles whatever the memo did for the ladder's measures.
                        compiles[0] += len(results)
                        best = _search_stage(
                            unit, _variant_paths(wl, 4 * len(lever_names)),
                            best, ledger, "walllever", started, deadline, tried,
                            compiles, comp, fl)
                        _mark_dispatch("walllever", "+".join(lever_names), base_sha,
                                       f"{len(results)} variant(s) from "
                                       f"{len(lever_names)} lever(s) [{basis_note}]")
                        if not results:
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
                if round_no == 1 and _structurally_near(best):
                    spell_sha = best.get("src_sha1") or ""
                    if not _repeat(f"spell{round_no}", "spell", spell_sha):
                        spell = permute_spell(unit, best["src"], budget=spell_budget,
                                              jobs=jobs,
                                              compilers=[comp] if comp else None,
                                              flags_sets=[fl] if fl else None)
                        round_rows += spell.get("results") or []
                        compiles[0] += len(spell.get("results") or [])
                        best = _search_stage(unit, _variant_paths(spell, spell_budget),
                                             best, ledger, f"spell{round_no}", started,
                                             deadline, tried, compiles, comp, fl)
                        _mark_dispatch(f"spell{round_no}", "spell", spell_sha,
                                       f"{len(spell.get('results') or [])} spelling "
                                       f"variant(s)")
                near_enough = _structurally_near(best) or (best.get("seq_exact") or 0) >= 60
                if not _is_exact(best) and time.time() < deadline and near_enough:
                    shape_sha = best.get("src_sha1") or ""
                    if not _repeat(f"shape{round_no}", "shape", shape_sha):
                        shape = permute_run(unit, best["src"], budget=shape_budget,
                                            jobs=jobs,
                                            compilers=[comp] if comp else None,
                                            flags_sets=[fl] if fl else None)
                        round_rows += shape.get("results") or []
                        compiles[0] += len(shape.get("results") or [])
                        best = _search_stage(unit, _variant_paths(shape, shape_budget),
                                             best, ledger, f"shape{round_no}", started,
                                             deadline, tried, compiles, comp, fl)
                        _mark_dispatch(f"shape{round_no}", "shape", shape_sha,
                                       f"{len(shape.get('results') or [])} shape "
                                       f"variant(s)")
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
    if best and not _is_exact(best) and _stage_on("post"):
        post_bodies.append(best)
        if POST_EXTRA_BODIES > 0 and time.time() < deadline:
            post_bodies += _post_alternates(best, acquired_rows, POST_EXTRA_BODIES)
    for rank, body in enumerate(post_bodies):
        if rank and (time.time() >= deadline or _is_exact(best)):
            break  # the budget is spent, or an earlier body already closed the unit
        body_sha1 = body.get("src_sha1") or ""
        if not body_sha1:
            try:
                body_sha1 = _sha(Path(body["src"]).read_text(errors="replace"))
            except OSError:
                body_sha1 = ""
        if not post_allowed(body):
            # Only the primary body gets a ledger row: one "skipped-far" per unit keeps
            # the stage's verdict readable, and an alternate that fails the same gate is
            # not new information.
            if not rank:
                ledger.append({
                    "stage": "post", "strategy": "skipped-far", "built": True,
                    "objective": list(objective(body)), "improved": False,
                    "installable": False, "cost_s": 0.0,
                    "verdict": (f"{body.get('residual_blocks')} residual blocks > "
                                f"{POST_MAX_RESIDUAL_BLOCKS}; a post fixer cannot close "
                                f"this and the budget belongs to lift/acquire"
                                + (f"; {len(post_bodies) - 1} alternate body(ies) also "
                                   f"gated" if len(post_bodies) > 1 else ""))[:300],
                    "src_sha1": body_sha1})
            continue
        # The fixer chain does real work (plan + run + re-measure) but every `post` row
        # used to be written with cost_s=0.0, so post-stage yield had no cost and the
        # ladder could not see how expensive a repair is.  Time the whole block and
        # attribute it to the one post row, so `stage-cost` is honest.
        post_t0 = time.time()
        try:
            from handlers.protofast import FIXERS, post_chain, post_plan  # noqa: PLC0415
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
            # CHAIN-FIRST FALLBACK (institutionalised from laneChainFirst, which closed 10
            # units / 4,840 B with ZERO source edits): the plan's subset can fail while the
            # CANONICAL chain closes the same body, and a plan-A subset is chosen from priors,
            # not from what this body needs. When the plan's chain does not reach the install
            # verdict, give the body one canonical-chain attempt before it is parked - that is
            # the difference between "needs authoring" and "needs a registered post".
            chain = post_chain(unit, body["src"], fixes=fixers or None,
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
                _all = post_chain(unit, body["src"], fixes=None,
                                  compiler=body.get("compiler"),
                                  flags=_flags(body.get("flags")))
                if _all.get("after_ok"):
                    chain = _all
                    fixers = ["all"]
                elif _all.get("command"):
                    _cand = _timed_measure(body["src"], body.get("compiler"),
                                           body.get("flags"), _all.get("command") or "")
                    _cand["post"] = _all.get("command") or ""
                    if _better(_cand, best):
                        chain = _all
                        fixers = ["all"]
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
                    and body.get("size_equal"):
                try:
                    _ct = post_chain(unit, body["src"], fixes=["all", "close"],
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
            if not chain.get("after_ok") and not _is_exact(improved_by_all or best) \
                    and body.get("size_equal"):
                try:
                    import chain_variant_sweep as _CVS  # noqa: PLC0415
                    _ladder = _CVS.chains(unit)
                except Exception:  # noqa: BLE001
                    _ladder = {}
                for _rung in ("double_pass", "reloc_adopt"):
                    _spec = _ladder.get(_rung)
                    if not _spec or chain.get("after_ok"):
                        continue
                    try:
                        _lt = post_chain(unit, body["src"], fixes=[_spec],
                                         order="explicit",
                                         compiler=body.get("compiler"),
                                         flags=_flags(body.get("flags")))
                    except Exception:  # noqa: BLE001 - a refused rung is not a failure
                        continue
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
            if not chain.get("after_ok") and not _is_exact(improved_by_all or best) \
                    and time.time() < deadline:
                for hb in _corpus_bodies(unit, POST_CORPUS_BODIES,
                                         {body.get("src_sha1") or ""}):
                    if chain.get("after_ok") or time.time() >= deadline:
                        break
                    try:
                        _ht = post_chain(unit, hb["path"], fixes=["all", "close"],
                                         order="explicit",
                                         compiler=hb.get("compiler"),
                                         flags=_flags(hb.get("flags")))
                    except Exception:  # noqa: BLE001 - a refused body is not a failure
                        continue
                    _ok = bool(_ht and _ht.get("after_ok"))
                    _pct = float((_ht or {}).get("after_pct") or 0)
                    if not _ok and _pct <= float(best.get("pct") or 0):
                        continue
                    _cand = _timed_measure(hb["path"], hb.get("compiler"),
                                           _flags(hb.get("flags")),
                                           (_ht or {}).get("command") or "")
                    _cand["post"] = (_ht or {}).get("command") or ""
                    if not _better(_cand, best):
                        continue
                    chain = _ht
                    fixers = ["all", "close"]
                    improved_by_all = _cand if not _ok else None
                    body = hb          # the packaged row describes THIS body now
                    if _ok:
                        break
            if True:
                # An alternate's strategy is tagged `altN+...` so the ledger can answer
                # "did chaining a second body ever pay?" with one LIKE, instead of the
                # question being unanswerable because both rows look identical.
                tag = ("+".join(fixers) if not rank
                       else f"alt{rank}+" + "+".join(fixers))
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
                                   "cost_s": round(time.time() - post_t0, 2),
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
                                   "cost_s": round(time.time() - post_t0, 2),
                                   "src_sha1": body_sha1})
        except Exception as exc:  # noqa: BLE001
            ledger.append({"stage": "post", "strategy": "error", "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300], "cost_s": 0.0,
                           "src_sha1": body_sha1})
            break  # the fixers themselves are broken; another body will fail the same way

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
                            if _better(row, best):
                                best = row
                                improved_any = True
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
        next_lever = (f"ARTEFACT SCORE: this body compiles only under {comp}, outside retail's "
                      f".comment family ({', '.join(family[:2])}); it cannot install - re-"
                      f"measure it at the family compiler before spending shape work. "
                      + next_lever)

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
        "cache_hits": cache_hits[0],
        "source_kind": source_kind, "residual": residual,
        "residual_class": residual_class, "blocker": blocker,
        "next_lever": next_lever, "tu_cluster": cluster, "tu_ready": ready,
        "needs_new_fixer": bool(needs_new),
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
        _b = {"src": "/x/b.c", "src_sha1": "b", "built": True,
             "size_equal": False, "seq_exact": 70.0, "residual_blocks": 5}
        _rows = [_b,
                 {"src": "/x/w.c", "src_sha1": "w", "built": True,
                  "size_equal": True, "seq_exact": 55.0, "residual_blocks": 9},
                 {"src": "/x/v.c", "src_sha1": "v", "built": True,
                  "size_equal": True, "seq_exact": 96.0, "residual_blocks": 3},
                 {"src": "/x/u.c", "src_sha1": "u", "built": True,
                  "size_equal": False, "seq_exact": 80.0, "residual_blocks": 200},
                 {"src": "/x/t.c", "src_sha1": "t", "built": False,
                  "size_equal": True, "seq_exact": 99.0},
                 _b]
        assert [r["src_sha1"] for r in _post_alternates(_b, _rows, 1)] == ["v"]
        # `u` is size-unequal AND far (200 blocks, seq below the 85 escape) so the gate
        # must drop it rather than spend a chain on it.
        assert [r["src_sha1"] for r in _post_alternates(_b, _rows, 9)] == ["v", "w"]
        assert _post_alternates(_b, _rows, 0) == []
        assert _post_alternates(None, [], 3) == []
        # ...but the documented escape hatch holds: a far body whose ORDER is nearly
        # right (seq >= 85) is exactly what sched/word_move can still close, so it is
        # admitted despite 200 blocks.  Dropping it would re-create the old best-only
        # behaviour for high-seq units.
        _far = dict(_rows[3], seq_exact=99.0)
        assert [r["src_sha1"] for r in _post_alternates(_b, [_far], 1)] == ["u"]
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
