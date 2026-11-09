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
    lift      m2c re-runs with switch detection and the frame rewrite toggled;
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


def _sha(text: str) -> str:
    return hashlib.sha1(text.encode()).hexdigest()


def _float(value, default: float | None = 0.0):
    try:
        return float(value)
    except (TypeError, ValueError):
        return default


def _flags(value):
    if value is None or value == "":
        return None
    if isinstance(value, str):
        return value.split()
    return list(value)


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


def _is_exact(row: dict) -> bool:
    return bool(row.get("installable"))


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


def _write(wave: str, module: str, name: str, text: str, suffix: str) -> Path:
    d = CAND / wave / module
    d.mkdir(parents=True, exist_ok=True)
    suffix = suffix if suffix in (".c", ".cp", ".cpp", ".cc") else ".c"
    p = d / f"{_sha(text)[:12]}{suffix}"
    if not p.is_file() or p.read_text(errors="replace") != text:
        p.write_text(text)
    return p


def _stored_sources(unit: str) -> list[dict]:
    """Every body the tree already holds for this unit, best-positional first."""
    out: list[dict] = []
    try:
        for row in cand_store.get(unit, min_pct=0):
            out.append({"text": row.get("src") or "",
                        "suffix": row.get("suffix") or ".c",
                        "kind": "stored",
                        "compiler": row.get("compiler") or None,
                        "flags": row.get("flags") or None,
                        "score": row.get("pct") or 0.0})
            if len(out) >= 6:
                break
    except Exception:  # noqa: BLE001 - acquisition continues with the other sources
        pass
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


def acquire(unit: str, wave: str) -> list[dict]:
    """Materialise the best existing bodies, then generate one if there are none."""
    module, name = unit.split(":", 1)
    seen: set[str] = set()
    out: list[dict] = []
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
        try:
            # Measure under the recipe that produced the base body: a variant of a
            # GC/1.2.5n body scored with the default GC/2.6 is a different cell.
            row = measure(unit, src, compiler, flags)
        except Exception as exc:  # noqa: BLE001 - a bad variant is data
            ledger.append({"stage": stage, "strategy": path.name, "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300],
                           "cost_s": 0.0, "src_sha1": digest})
            continue
        improved = _better(row, best)
        if improved:
            best = row
        ledger.append({"stage": stage, "strategy": path.stem, "built": bool(row.get("built")),
                       "objective": list(objective(row)), "improved": improved,
                       "installable": _is_exact(row),
                       "verdict": ("installable" if _is_exact(row)
                                   else "; ".join((row.get("not_installable") or [])[:2])),
                       "cost_s": 0.0, "src_sha1": digest})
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


def run_unit(unit: str, wave: str = "cand", budget_s: float = 600.0,
             shape_budget: int = 48, spell_budget: int = 24,
             deep: bool = True, jobs: int = 2,
             compiled: list[str] | None = None, rounds: int = 2,
             priors: dict | None = None, tu_ready: dict | None = None) -> dict:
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
    unit_status = (resolved.get("row") or {}).get("status") or ""
    ledger: list[dict] = []
    best: dict | None = None
    source_kind = ""
    compiles = [0]

    def _timed_measure(src, compiler=None, flags=None, post=""):
        compiles[0] += 1
        return measure(unit, src, compiler, flags, post)

    def _note(stage: str, strategy: str, row: dict, improved: bool, digest: str) -> None:
        # A failed compile has its reason in `error`, not `not_installable`; dropping it
        # left fifteen pilot rows saying only "compile" with no diagnostic at all.
        err = (row.get("error") or "").strip()
        ledger.append({"stage": stage, "strategy": strategy, "built": bool(row.get("built")),
                       "objective": list(objective(row)), "improved": improved,
                       "installable": _is_exact(row),
                       "verdict": ("installable" if _is_exact(row) else
                                   (err[-300:] if err else
                                    "; ".join((row.get("not_installable") or [])[:2]))),
                       "cost_s": 0.0, "src_sha1": digest})

    # Only a needs-tu member closes through a join; a standalone unit's TU row is noise.
    cluster = _tu_cluster(unit) if unit_status == "needs-tu" else None
    acquired = acquire(unit, wave)
    if not acquired:
        return {"unit": unit, "module": module, "name": name, "unit_status": unit_status,
                "built": False, "best": None, "ledger": ledger,
                "cost_s": round(time.time() - started, 2), "compiles": 0,
                "error": "no body could be acquired or lifted",
                "source_kind": "", "residual": {}, "blocker": "lift",
                "next_lever": "write/lift a body", "tu_cluster": cluster,
                "tu_ready": tu_ready or tu_readiness(cluster, wave),
                "needs_new_fixer": False}

    tried: set[str] = set()
    for cand in acquired[:6]:
        if time.time() >= deadline:
            break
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

    # 0. Re-lift variants.  m2c's four measured switches (switch detection, frame
    #    rewrite) produce genuinely different bodies from the SAME retail object; a
    #    stored body lifted under one setting cannot be fixed into the other.  Cheap
    #    to rule out and often the difference on a low-sequence unit.
    if deep and best and not _is_exact(best) and (best.get("seq_exact") or 0) < 75 \
            and time.time() < deadline:
        for label, kwargs in (("lift:no-switches", {"switches": False}),
                              ("lift:switches", {"switches": True}),
                              ("lift:no-frame", {"frame": False})):
            if time.time() >= deadline:
                break
            target = CAND / wave / module / f"{name}.{label.replace(':', '_')}.c"
            target.parent.mkdir(parents=True, exist_ok=True)
            try:
                M.lift(module, name, target, **kwargs)
            except (SystemExit, Exception):  # noqa: BLE001 - a failed lift is data
                continue
            if not target.is_file():
                continue
            digest = _sha(target.read_text(errors="replace"))
            if digest in tried:
                continue
            tried.add(digest)
            try:
                row = _timed_measure(target)
            except Exception:  # noqa: BLE001
                continue
            improved = _better(row, best)
            if improved:
                best = row
                source_kind = label
            _note("lift", label, row, improved, digest)
            if _is_exact(best):
                break

    # 0.5 Compile repair.  An m2c body that does not compile is not a dead end: the
    #     project's own rule engine (lift_scaffold, 93.3 % -> 96.7 % of the corpus
    #     compiling) is the one implementation of that repair, and relift already
    #     sends m2c output through it.  Without this stage the pilot reported
    #     fifteen units as blocker=compile with no body to hand to anyone.
    #     Three distinct acquired bodies are tried, cheapest first, and a refusal is
    #     recorded with the compiler's own last line instead of vanishing.
    if (best is None or not best.get("built")) and time.time() < deadline:
        try:
            import handlers.lanes as L  # noqa: PLC0415
            import lift_scaffold  # noqa: PLC0415
            comp, fl = L.resolve_recipe(module, name, None, None)
        except Exception as exc:  # noqa: BLE001 - no recipe, no repair
            comp, fl = None, None
            ledger.append({"stage": "repair", "strategy": "error", "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300],
                           "cost_s": 0.0, "src_sha1": ""})
        if comp:
            sources: list[dict] = []
            seen_text: set[str] = set()
            for cand in acquired:
                p = Path(cand["path"])
                if not p.is_file():
                    continue
                text = p.read_text(errors="replace")
                if text in seen_text:
                    continue
                seen_text.add(text)
                sources.append({"text": text, "kind": cand["kind"]})
                if len(sources) >= 3:
                    break
            for n, source in enumerate(sources):
                if time.time() >= deadline:
                    break
                work = CAND / wave / module / f"{name}.repair{n}.c"
                work.parent.mkdir(parents=True, exist_ok=True)
                try:
                    ok, fixed, _ctx, log = lift_scaffold.repair(
                        source["text"], work, comp, fl)
                except Exception as exc:  # noqa: BLE001 - a failed repair is data
                    ledger.append({"stage": "repair", "strategy": f"error:{n}",
                                   "built": False, "objective": [], "improved": False,
                                   "installable": False,
                                   "verdict": f"{type(exc).__name__}: {exc}"[:300],
                                   "cost_s": 0.0, "src_sha1": ""})
                    continue
                if not ok or not fixed:
                    tail = (log or "").strip().splitlines()
                    ledger.append({"stage": "repair",
                                   "strategy": f"{source['kind']}:{n}", "built": False,
                                   "objective": [], "improved": False,
                                   "installable": False,
                                   "verdict": (tail[-1] if tail else "repair did not compile")[:300],
                                   "cost_s": 0.0, "src_sha1": _sha(source["text"])})
                    continue
                digest = _sha(fixed)
                if digest in tried:
                    continue
                tried.add(digest)
                try:
                    row = _timed_measure(work)
                except Exception:  # noqa: BLE001
                    continue
                improved = _better(row, best)
                if improved:
                    best = row
                    source_kind = "repair"
                _note("repair", f"{source['kind']}:{n}", row, improved, digest)
                if _is_exact(best):
                    break

    # 1. Recipe discovery.  A wrong compiler is cheap to rule out; a wrong body is not.
    for comp in ([] if _is_exact(best) or not best else
                 (compiled or M.MW_VERSIONS[:4])):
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

    # 2. Source shape.  Registered levers only; no free-form rewriting.  Repeated in
    #    rounds: a winning edit is a new base, and the next round applies a different
    #    lever to it.  One pass stops as soon as the first edit lands, which is what
    #    made the pilot's shape stage improve only 11 of 728 trials.
    if deep and best and not _is_exact(best):
        round_no = 0
        while round_no < max(1, int(rounds)) and time.time() < deadline \
                and not _is_exact(best):
            round_no += 1
            before = objective(best)
            try:
                from handlers.permute import permute_spell, permute_run  # noqa: PLC0415
                comp = best.get("compiler") or best.get("effective_compiler")
                fl = _flags(best.get("flags") or best.get("effective_flags"))
                if round_no == 1:
                    spell = permute_spell(unit, best["src"], budget=spell_budget,
                                          jobs=jobs,
                                          compilers=[comp] if comp else None,
                                          flags_sets=[fl] if fl else None)
                    compiles[0] += len(spell.get("results") or [])
                    best = _search_stage(unit, _variant_paths(spell, spell_budget),
                                         best, ledger, f"spell{round_no}", started,
                                         deadline, tried, compiles, comp, fl)
                if not _is_exact(best) and time.time() < deadline:
                    shape = permute_run(unit, best["src"], budget=shape_budget,
                                        jobs=jobs,
                                        compilers=[comp] if comp else None,
                                        flags_sets=[fl] if fl else None)
                    compiles[0] += len(shape.get("results") or [])
                    best = _search_stage(unit, _variant_paths(shape, shape_budget),
                                         best, ledger, f"shape{round_no}", started,
                                         deadline, tried, compiles, comp, fl)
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
    post = ""
    if best and not _is_exact(best) and time.time() < deadline:
        try:
            from handlers.protofast import post_chain, post_plan  # noqa: PLC0415
            plan = post_plan(unit, src=best["src"], compiler=best.get("compiler"),
                             flags=_flags(best.get("flags")))
            fixers = plan.get("planned_fixers") or []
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
                                   "cost_s": 0.0,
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
                                   "cost_s": 0.0,
                                   "src_sha1": _sha(Path(best["src"]).read_text(errors="replace"))})
        except Exception as exc:  # noqa: BLE001
            ledger.append({"stage": "post", "strategy": "error", "built": False,
                           "objective": [], "improved": False, "installable": False,
                           "verdict": f"{type(exc).__name__}: {exc}"[:300], "cost_s": 0.0,
                           "src_sha1": ""})

    # 4. Classify the remaining residual so the hand-off names the next lever.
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
        assert objective({"seq_exact": None})[2] == -1.0
        print(json.dumps({"self_test": "ok", "objective_fields": list(OBJECTIVE_FIELDS)}))
        return 0
    if not a.unit:
        ap.error("unit is required (or pass --self-test)")
    try:
        out = run_unit(a.unit, wave=a.wave, budget_s=a.budget_seconds,
                       shape_budget=a.shape_budget, spell_budget=a.spell_budget,
                       deep=not a.shallow, jobs=a.jobs)
    except Exception:  # noqa: BLE001 - a crash is a result, not a stack trace to the user
        out = {"unit": a.unit, "error": traceback.format_exc()[-2000:]}
    print(json.dumps(out, indent=1, default=str))
    return 0 if out.get("built") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
