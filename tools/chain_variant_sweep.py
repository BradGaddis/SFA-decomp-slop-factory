#!/usr/bin/env python3
"""Measure a blob under MORE THAN ONE post chain and keep every gate-passing result.

WHY: the canonical chain (`post='all'`, protofast.CANONICAL_ORDER) and the explicit
registry-order chain (`measure_batch.stored_post`) are not the same sequence. On
main:fn_801B2624 the explicit chain reproduced retail's 324-byte .text exactly while `all`
produced 320 B and refused the unit - the same body, the same compiler, two chains, opposite
verdicts. Every measurement the factory takes uses one of them, so a unit can sit open for
weeks with a body that one chain closes.

    python3 tools/chain_variant_sweep.py --units main:fn_X,m4:fn_Y --manifest /tmp/m.json
    python3 tools/chain_variant_sweep.py --from-db --min-folded 90 --limit 40
    python3 tools/chain_variant_sweep.py --from-db --verify-only --limit 200

It never installs. Output is a JSON list of manifest rows (unit/src/compiler/flags/post) that
passed `unit_sections.verdict`, plus a per-chain tally so the next wave can see which chain is
winning and on what shape.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import db  # noqa: E402
import match as M  # noqa: E402
import measure_batch as MB  # noqa: E402
import unit_sections as US  # noqa: E402


def _flags(raw) -> list[str]:
    if isinstance(raw, str) and raw.strip().startswith("["):
        try:
            return [str(t) for t in json.loads(raw)]
        except ValueError:
            return raw.split()
    if isinstance(raw, (list, tuple)):
        return [str(t) for t in raw]
    return str(raw or "").split()


ASM_BODY = re.compile(r"^\s*(asm|__asm)\s+(void|u32|s32|f32|int)", re.M)


def is_asm_body(path: str) -> bool:
    """True when the body is an inline-asm transcription rather than real C.

    A pure-C lane must never be handed one of these as its `best` body: an asm transcription
    is byte-exact by construction, so it sorts first on (size_equal, seq) and the sweep would
    report GATE-PASS for a body the installer refuses to credit (asm blocks may only be
    installed when the original developers provably wrote them).  `--skip-asm` filters them so
    the sweep walks the real C history behind them.
    """
    try:
        return bool(ASM_BODY.search(Path(path).read_text(errors="replace")[:4000]))
    except OSError:
        return False


def best_bodies(unit: str, limit: int = 1, skip_asm: bool = False) -> list[tuple[str, str, list[str]]]:
    """Up to `limit` stored bodies for the unit, best first, as (src, compiler, flags).

    One body is not the unit: a unit can carry hundreds of stored measurements, and the body
    that closes a chain is not always the highest-ranked (the factory ranks for "most promising
    to edit"). `--bodies N` turns the sweep from "this one body" into "the unit's own history",
    and every cell is cheap because the files already exist.
    """
    out: list[tuple[str, str, list[str]]] = []
    seen: set[str] = set()
    con = db.connect()
    try:
        rows = con.execute(
            "SELECT b.compiler, b.flags, c.path, w.src FROM body_measure b "
            "LEFT JOIN candidate c ON c.unit = b.unit AND c.sha1 = b.sha1 "
            "LEFT JOIN w_cand_src w ON w.unit = b.unit AND w.sha1 = b.sha1 "
            "WHERE b.unit=? "
            "ORDER BY b.size_equal DESC, COALESCE(b.seq_exact,-1) DESC, "
            "COALESCE(b.folded_exact,-1) DESC, b.ts DESC LIMIT ?",
            (unit, max(1, limit))).fetchall()
        for compiler, flags, path, text in rows:
            src = str(path) if path and Path(path).is_file() else ""
            if src and src in seen:
                continue
            if not src:
                # A RECORDED PATH IS NOT THE BODY.  The sweep used to skip any cell whose
                # `candidate.path` was missing or had been reaped, which discarded most of the
                # history: 50 196 size-equal cells have no file on disk at all.  The DB holds
                # their SOURCE TEXT in `w_cand_src` (266 016 bodies), so rebuild the file the
                # same way `cand_search._corpus_bodies` does and the cell is usable again.
                if not text:
                    continue
                import tempfile  # noqa: PLC0415
                d = ROOT / "build" / "scratch" / "chainvar-db"
                d.mkdir(parents=True, exist_ok=True)
                suffix = ".cp" if ('extern "C"' in text or "template<" in text
                                   or "class " in text) else ".c"
                # Deterministic name: `hash()` is salted per process, so the same body would
                # land under a new filename on every sweep and the scratch dir would grow
                # without bound for a value that already has a stable identity.
                import hashlib  # noqa: PLC0415
                _h = hashlib.sha1(text.encode("utf-8", "replace")).hexdigest()[:12]
                f = d / f"{unit.replace(':','_')}_{len(seen)}_{_h}{suffix}"
                if not f.is_file():
                    f.write_text(text)
                src = str(f)
            seen.add(src)
            if skip_asm and is_asm_body(src):
                continue
            out.append((src, compiler or "GC/1.3", _flags(flags)))
            if len(out) >= max(1, limit):
                break
    finally:
        con.close()
    if out:
        return out
    try:
        import tempfile

        import cand_store
        for r in cand_store.get(unit, min_pct=0.0, limit=max(1, limit)):
            suffix = ".cp" if r.get("suffix") == ".cp" else ".c"
            d = Path(tempfile.mkdtemp(prefix="chainvar-", dir=ROOT / "build" / "scratch"))
            f = d / ("body" + suffix)
            f.write_text(r.get("src") or "")
            if skip_asm and is_asm_body(str(f)):
                continue
            out.append((str(f), r.get("compiler") or "GC/1.3", _flags(r.get("flags"))))
    except Exception:  # noqa: BLE001 - no body is a normal answer
        pass
    return out


def open_units(min_folded: float, limit: int) -> list[str]:
    con = db.connect()
    rows = [r[0] for r in con.execute(
        "SELECT q.module||':'||q.unit FROM queue q "
        "JOIN (SELECT unit, MAX(folded_exact) f FROM body_measure GROUP BY unit) m "
        "  ON m.unit = q.module||':'||q.unit "
        "WHERE m.f >= ? ORDER BY q.bytes DESC LIMIT ?", (min_folded, limit))]
    con.close()
    return rows


# THE MEASURED RUNG ORDER, in one place.
#
# WHY THIS EXISTS
# ---------------
# `cand_search` loads `chains()` and then hand-picks six names out of it, so the factory's
# ladder and this tool drift apart.  Measured 2026-11-17 the factory's six were
# ("fixpoint", "fixpoint_sym", "sym_adopt", "double_pass", "double_pass_adopt", "reloc_adopt")
# and they omit `all`, `double_pass_1`, `all_extab_sym` and `reg_copy_split` - the last of which
# this file's own docstring records as "the single cheapest close for a stored body whose
# folded_exact is high" (main:fn_801FC0C8: folded 99.55 -> exact), and the first of which the
# corpus measurement ranks as the single highest-yield chain of all (31 of 1100+ open units).
# A ladder that does not contain the best rung cannot be tuned into one.
#
# Ordering is CHEAPEST-CLOSER FIRST, from laneP_extab's one-compile-per-cell sweep over 1,100+
# open units: all 31, registered 25-27, all+addr_form_mixed+pool_externalize 18, fixpoint 6,
# order_adopt 1.  The expensive double passes sit after the cheap adopters so a unit that a
# single pass closes never pays for them.
MEASURED_RUNG_ORDER = (
    "all",               # 31 units, one pass - the highest-yield chain measured
    "all_extab_sym",     # all + the extab tail (savereg/alias/reloc_canon)
    "reg_copy_split",    # the cheapest close for a high-folded body: pure colouring
    "reg_split",
    "fixpoint",
    "fixpoint_sym",
    "sym_adopt",
    "double_pass_1",     # all, <pass>, all - the 11,636 B shape, one pass cheaper
    "double_pass",
    "double_pass_adopt",
    "extab_sym_reloc",
    "reloc_adopt",
)

def _static_chains() -> dict[str, str]:
    out = {"all": "all"}
    # reg_copy adopts retail's register fields when only the colouring differs; reg_split
    # applies the bijection + reorder and is the single cheapest close for a stored body whose
    # folded_exact is high (e.g. main:fn_801FC0C8: folded 99.55 -> exact). Neither was in the
    # swept set, so units that these two close were reported as "no chain closes it".
    out["reg_copy"] = "reg_copy"
    out["reg_split"] = "reg_split"
    out["reg_copy_split"] = "reg_copy,reg_split"
    # laneG's m2:fn_6_4084 chain: iterate the insdel pairing to a fixpoint, adopt registers,
    # reorder, then adopt retail's relocation offsets. It closed the largest remaining unit, so
    # it is worth asking of every candidate (the fixpoint driver is the expensive part and exits
    # after one run when the body owes no pairs).
    out["fixpoint"] = "insdel_to_fixpoint,reg_copy,order_adopt,reloc_adopt_equal"
    # laneQ's close rule: the FIVE chain leaves a .text-exact body refused on a stale fn size,
    # and `sym_size_fix` is what repairs the symtab without touching text.  The second variant
    # is the "sections and relocations equal, only symbol values/sizes differ" shape, where the
    # adopters are the whole repair.
    out["fixpoint_sym"] = "insdel_to_fixpoint,reg_copy,order_adopt,reloc_adopt_equal,sym_size_fix"
    out["sym_adopt"] = "sym_value_adopt,sym_size_fix"
    # THE EXTAB-TAIL CLASS.  `local_sym_alias` gates on every section being byte-equal to
    # retail, including `.extab`, and the only fixer that repairs a stale `.extab` register-save
    # header is `savereg_extab`.  A body can therefore be .text-exact, refused on
    # "extab: contents differ" + "relocations differ", and be closed by those two steps alone in
    # that order.  Measured on main:auto_fn_8003D47C_text: header 0x50080000 -> 0x48080000,
    # reloc @46 -> @etb_80006218, verdict True with no reasons.
    out["extab_sym"] = "savereg_extab,local_sym_alias"
    out["extab_sym_reloc"] = "savereg_extab,local_sym_alias,reloc_canon"
    out["all_extab_sym"] = "all,savereg_extab,local_sym_alias,reloc_canon"
    # DEFECT #1266: the chain that actually closes units is a DOUBLE pass, with addr_form_pre
    # BEFORE reg_copy and a trailing `all`. The trailing pass is load-bearing: every .text-gated
    # fixer (savereg_extab, extab_len, reloc_canon, branch_split's size gate) refuses while
    # .text still differs, so a unit can be .text-exact and still refused on extabindex. laneJ
    # closed 11,636 B in one wave with this shape, including a unit recorded as a colour wall.
    _pass = "insdel_to_fixpoint,addr_form_pre,reg_copy,order_adopt,reloc_adopt_equal"
    out["double_pass"] = f"all,{_pass},{_pass},all"
    out["double_pass_1"] = f"all,{_pass},all"
    # DEFECT #1280: a body that needs a word inserted/deleted or a long transposition comes out
    # .text-exact and is still refused on relocations, because the word move does not carry its
    # ADDR16_LO relocation. `reloc_canon` runs earlier in the canonical order and cannot pair the
    # streams; appending `reloc_adopt_equal` AFTER the size-changing fixers repairs it completely
    # (m4:fn_8_4AA88: 100% text + 'relocations differ' -> installable). Any unit in that shape is
    # text-exact and invisible to a text-only tally, so it is worth one cheap trailing variant.
    out["reloc_adopt"] = "all,reloc_adopt_equal"
    out["double_pass_adopt"] = f"all,{_pass},{_pass},all,reloc_adopt_equal"
    # DEFECT #1348: m8:fn_11_3FF50 is closed ONLY by a TRIPLE pass ('all,' + P x3 + ',all');
    # every chain offered here reported "no chain closes it" and the unit sat open.  The
    # permutation pass applies one insdel/order trade per run, so a body owing three needs
    # three.  Offered by name; the factory's rung order (MEASURED_RUNG_ORDER) is unchanged until
    # these are measured there.
    for _n in (3, 4, 5):
        out[f"pass{_n}"] = "all," + ",".join([_pass] * _n) + ",all"
        out[f"pass{_n}_adopt"] = out[f"pass{_n}"] + ",reloc_adopt_equal"
        out[f"pass{_n}_sym"] = out[f"pass{_n}"] + ",sym_size_fix"
    out["triple_pass"] = out["pass3"]
    # REPEATED ONE-WORD TRADES (measured on m3:fn_7_3458, lane w2_laneB).  `insdel_word` performs
    # exactly one word insertion/deletion and then refuses, so a SIZE-EQUAL body owing N shape
    # substitutions (one surplus + one missing word per pass) can only be closed by calling it N
    # times: m3:fn_7_3458 measured short by 3 substitution pairs and closed to seq 100 with
    # "insdel_word,insdel_word,insdel_word,indexed_disp,reg_copy,reg_split".
    #
    # WHAT THESE CHAINS CANNOT DO (defect #2808): insdel_word refuses when |retail_n - cand_n| > 1,
    # so chaining it applies NOTHING to a body whose size is genuinely off by N. For a size gap use
    # `w_ins_word_fix --max-ins N` (insertions, provably dead D-form writes only); a body N words
    # TOO LONG has no fixer at all (w_del_word_fix does exactly one) and must be reduced in source.
    # Offering these chains is still cheap - each pass exits immediately when its precondition is
    # absent - but a lane must not read "insdel3 offered" as "a -3 body can be closed this way".
    for _n in (2, 3, 4, 5, 6):
        _ins = ",".join(["insdel_word"] * _n)
        out[f"insdel{_n}"] = f"{_ins},indexed_disp,reg_copy,reg_split"
        out[f"insdel{_n}_adopt"] = out[f"insdel{_n}"] + ",reloc_adopt_equal"
    # THE BODY-ADOPT CLASS (measured, lane w2_laneA/final_b).  `w_body_adopt` adopts retail's
    # schedule AND its register fields whenever the opcode multiset already matches, and it is
    # the only fixer measured to take a C body from folded 87 to .text 100 in ONE step
    # (main:auto_fn_8009A75C_text: 87.37 -> pct/seq/folded 100, "3 address-form operations
    # differ, adopting retail's spelling").  It was absent from this ladder, so the sweep
    # answered "no chain closes it" for bodies it closes.  body_adopt never moves relocations,
    # so every variant after the bare one is a relocation/section repair.
    out["body_adopt"] = "body_adopt"
    out["body_adopt_reloc"] = "body_adopt,reloc_adopt_equal"
    out["body_adopt_sec"] = "body_adopt,surplus_section,reloc_canon"
    out["body_adopt_sym"] = "body_adopt,reloc_adopt_equal,sym_size_fix"
    out["body_adopt_full"] = "body_adopt,reloc_adopt_equal,surplus_section,reloc_canon,sym_size_fix"
    return out


def chains(unit: str, try_all: bool = False) -> dict[str, str]:
    out = _static_chains()
    try:
        stored = MB.stored_post(unit)
    except Exception:  # noqa: BLE001
        stored = ""
    if stored and len(stored) > 200:
        out["explicit"] = stored
    return out


def named_chains() -> dict[str, str]:
    """The unit-independent chain names (`double_pass`, `fixpoint`, ...) and their specs.

    DEFECT #1318: post_chain rejected these names with "no known fixer in the request", so a
    lane told "run the double_pass chain" had to hand-expand it.  post_chain resolves them
    through this map; `explicit` is per-unit (the stored chain) and is not a name.
    """
    out = _static_chains()
    out.pop("all", None)
    return out


def symtab_equal(out: dict) -> bool:
    """The installer's symbol-table check on a prepare_candidate result (#1409)."""
    try:
        import handlers.lanes as L  # noqa: PLC0415
        if not (out.get("obj") and out.get("retail")):
            return False
        return bool(L.symtab_diff(Path(out["obj"]), Path(out["retail"])).get("equal"))
    except Exception:  # noqa: BLE001 - an unprovable symtab is not a pass
        return False


def stable_row(row: dict) -> dict:
    """Copy a passing body out of a transient dir so the manifest row stays reproducible.

    DEFECT #1325: rows pointed at build/scratch/chainvar-<rand>/body.c, deleted when the sweep
    exited.  The body is copied to scratch/cand/chainvar/<module>/<sha12><suffix>.
    """
    import hashlib  # noqa: PLC0415
    src = Path(str(row.get("src") or ""))
    full = src if src.is_absolute() else ROOT / src
    try:
        rel = full.resolve().relative_to(ROOT.resolve())
    except ValueError:
        rel = None
    transient = rel is None or str(rel).startswith(("build/", "scratch/tmp/"))
    if not transient or not full.is_file():
        return row
    text = full.read_text(errors="replace")
    module = str(row.get("unit") or "main:x").split(":", 1)[0]
    dest = ROOT / "scratch" / "cand" / "chainvar" / module / (
        hashlib.sha1(text.encode()).hexdigest()[:12] + (full.suffix or ".c"))
    dest.parent.mkdir(parents=True, exist_ok=True)
    if not dest.is_file():
        dest.write_text(text)
    return {**row, "src": str(dest.relative_to(ROOT))}


def write_manifest_merged(path: Path, rows: list[dict]) -> None:
    """Merge rows into `path` keyed on unit, atomically (#1273: never clobber another run)."""
    old: list = []
    if path.is_file():
        try:
            old = json.loads(path.read_text() or "[]")
        except ValueError:
            old = []
    by_unit = {r.get("unit"): r for r in old if isinstance(r, dict)}
    for r in rows:
        by_unit[r.get("unit")] = r
    tmp = path.with_suffix(path.suffix + f".{os.getpid()}.tmp")
    tmp.write_text(json.dumps(list(by_unit.values()), indent=1))
    os.replace(tmp, path)


def _sweep_one(unit, a, rows, skipped, tally, units, i):
    """Measure the unit's stored bodies under each chain; record rows/skips for the caller."""
    bodies = best_bodies(unit, getattr(a, "bodies", 1),
                         getattr(a, "skip_asm", False))
    if not bodies:
        skipped.append({"unit": unit, "why": "no stored body"})
        return
    if a.verify_only:
        tried = {"all": "all"}
    else:
        tried = chains(unit, getattr(a, "try_all", False))
        want = [n.strip() for n in (getattr(a, "chains", "") or "").split(",") if n.strip()]
        if want:
            missing = [n for n in want if n not in tried]
            if missing:
                print(f"chain_variant_sweep: unknown chain name(s) {missing}; have "
                      f"{sorted(tried)}", file=sys.stderr)
            tried = {n: tried[n] for n in want if n in tried}
    if not tried:
        skipped.append({"unit": unit, "why": "no chain selected"})
        return
    winner = None
    for src, compiler, flags in bodies:
        for name, post in tried.items():
            t0 = time.time()
            try:
                out = __import__("handlers.lanes", fromlist=["prepare_candidate"]) \
                    .prepare_candidate(unit, src, compiler, flags, post)
            except Exception as exc:  # noqa: BLE001 - one bad cell must not stop the sweep
                skipped.append({"unit": unit, "chain": name,
                                "why": f"{type(exc).__name__}: {exc}"})
                continue
            if not out.get("built"):
                continue
            t_ok, why = US.verdict(unit, src, out, post)
            if not t_ok:
                continue
            # DEFECT #1409 (2): GATE-PASS must be the INSTALLER's predicate, which also requires
            # an equal symbol table (post_chain's after_ok does the same).  Two declared passes
            # were refused minutes later on the symtab; one needed `sym_size_fix`, so a symtab-
            # only refusal gets that one extra step before the body is given up.
            if not symtab_equal(out):
                _post2 = f"{post},sym_size_fix" if post else "sym_size_fix"
                try:
                    out2 = __import__("handlers.lanes", fromlist=["prepare_candidate"]) \
                        .prepare_candidate(unit, src, compiler, flags, _post2)
                except Exception:  # noqa: BLE001 - a refused retry is not a pass
                    continue
                if not (out2.get("built") and US.verdict(unit, src, out2, _post2)[0]
                        and symtab_equal(out2)):
                    continue
                post, name = _post2, f"{name}+sym_size_fix"
            rows.append({"unit": unit, "src": src, "compiler": compiler,
                         "flags": flags, "post": post})
            winner = name
            tally[name] = tally.get(name, 0) + 1
            # DEFECT #1409 (1): print the POST VALUE, not the chain's short name - a lane that
            # pasted `fixpoint` as post got `/bin/sh: fixpoint: command not found`.
            print(f"{unit}: GATE-PASS via chain '{name}' post='{post}' "
                  f"({time.time() - t0:.0f}s)", file=sys.stderr)
            break
        if winner:
            break
    if not winner:
        tally["none"] = tally.get("none", 0) + 1
    print(f"[{i}/{len(units)}] {unit}: {winner or 'no chain closes it'}", file=sys.stderr)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--from-db", action="store_true")
    ap.add_argument("--min-folded", type=float, default=90.0)
    ap.add_argument("--limit", type=int, default=40)
    # DEFECT #1273: a shared default path let a concurrent sweep overwrite another's GATE-PASS
    # rows (a 9-unit run reported rows:1 and the file held []).  Default to a per-run file.
    ap.add_argument("--manifest", default="",
                    help="output manifest (default scratch/manifests/chain_variant.<pid>.json)")
    ap.add_argument("--skip-asm", action="store_true", dest="skip_asm",
                    help="ignore inline-asm transcriptions when picking stored bodies (a "
                         "pure-C lane must not be handed an asm body, which is byte-exact by "
                         "construction and sorts first on size_equal/seq)")
    ap.add_argument("--bodies", type=int, default=1,
                    help="stored bodies to try per unit (default 1: the best)")
    ap.add_argument("--all", action="store_true", dest="try_all",
                    help="try every chain (the lane instructions name this spelling)")
    ap.add_argument("--chains", default="",
                    help="comma-separated NAMES from chains() to try, in order, instead of the "
                         "whole set. 3 bodies x 15 chains is 45 compiles before a unit is called "
                         "closed, which measured 20-45 min per FAILING unit on the <=2-residual "
                         "pool. The corpus measurement already ranks them (registered 25-27 "
                         "units, all 31, all+addr_form_mixed+pool_externalize 18, fixpoint 6, "
                         "order_adopt 1), so spend the head of that list first")
    ap.add_argument("--verify-only", action="store_true",
                    help="measure the chain the body was recorded under, nothing else")
    a = ap.parse_args(argv)
    units = [u.strip() for u in a.units.split(",") if u.strip()]
    if a.from_db:
        units = open_units(a.min_folded, a.limit)
    if not units:
        print("no units", file=sys.stderr)
        return 2
    rows, skipped = [], []
    tally: dict[str, int] = {}
    for i, unit in enumerate(units, 1):
        try:
            _sweep_one(unit, a, rows, skipped, tally, units, i)
            continue
        except Exception as exc:  # noqa: BLE001 - one bad unit must not end the sweep
            # A 50-unit run stopped dead at unit 13 with exit 2 and no traceback in the log; a
            # sweep that dies silently is worse than one that skips and says why.
            skipped.append({"unit": unit, "why": f"{type(exc).__name__}: {exc}"})
            print(f"[{i}/{len(units)}] {unit}: SKIPPED ({type(exc).__name__}: {exc})",
                  file=sys.stderr)
            continue
    out_path = ROOT / (a.manifest or f"scratch/manifests/chain_variant.{os.getpid()}.json")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    rows = [stable_row(r) for r in rows]
    write_manifest_merged(out_path, rows)
    print(json.dumps({"units": len(units), "rows": len(rows), "by_chain": tally,
                      "manifest": str(out_path), "skipped": skipped[:20]}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
