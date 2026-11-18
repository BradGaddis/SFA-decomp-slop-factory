#!/usr/bin/env python3
"""Reproducers for the 2026-11-15 "the factory cannot reach its own tools" defects.

Each case failed before its fix and passes after it. The defects, all measured on the live
ledger (68,779 `candidate` rows):

  * `post_step` classified ANY refusal that merely mentioned the word "argument" as a broken
    step and stopped the chain. `w_dead_arg_pair` refuses with "no dead stack-address argument
    pair is retail-only", so the close tier was truncated at step 90 of 96 on every unit that
    reached it (main:fn_801E7858 lost main6_relign and stayed refused at 100 % text).
  * `order_fixes` hoisted every non-canonical fixer to the FRONT, so `["all", "close"]` ran
    the last-mile adopters before the canonical chain - and each adopter is gated on .text
    already equalling retail's, so the tier was a guaranteed refusal.
  * `drop_data` is registered as a chain step but its argument (the section name) was only
    ever supplied by hand, so a bare name was an argparse usage error that stopped the chain.
    Given the retail object the answer is a diff, not a guess: `_pick_drop`.
"""
from __future__ import annotations

import importlib.util
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def _post_step():
    spec = importlib.util.spec_from_file_location("sfa_post_step_t",
                                                  ROOT / "tools" / "post_step.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def _drop_sections():
    spec = importlib.util.spec_from_file_location(
        "sfa_drop_t", ROOT / "tools" / "w_repair2_drop_sections.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def check_refusal_mentioning_argument_is_not_a_usage_error():
    ps = _post_step()
    refusal = ("w_dead_arg_pair: no dead stack-address argument pair is retail-only; "
               "nothing to insert")
    assert not ps._usage_error(refusal), (
        "a refusal that mentions the word 'argument' must be skipped, not treated as a "
        "broken step - this is what truncated the close tier at step 90 of 96")


def check_real_argparse_diagnostics_are_usage_errors():
    ps = _post_step()
    for text in ("usage: w_repair2_drop_sections.py <obj> <sec> [...]",
                 "w_x: error: argument --sec: expected one argument",
                 "unrecognized arguments: --bogus"):
        assert ps._usage_error(text), f"argparse wording must still stop the chain: {text!r}"


def check_order_fixes_keeps_the_callers_placement():
    from handlers import protofast as P
    flat = list(P.CANONICAL_ORDER) + [f for f in P.CLOSE_TIER if f not in P.CANONICAL_ORDER]
    ordered, _moved = P.order_fixes(flat)
    # The canonical block comes first, then the adopters: that is what "all, close" means.
    # CANONICAL_ORDER repeats four names on purpose (the scheduler fixpoint and frame_shift),
    # so compare the canonical SUBSET's relative order, not a prefix slice.
    canon = set(P.CANONICAL_ORDER)
    assert [n for n in ordered if n in canon] == list(P.CANONICAL_ORDER), \
        "the canonical block's relative order must be preserved"
    first_nc = next(i for i, n in enumerate(ordered) if n not in canon)
    assert first_nc == len(P.CANONICAL_ORDER), (
        f"an adopter appeared at step {first_nc}, before the canonical chain ended at "
        f"{len(P.CANONICAL_ORDER)}")
    # ...and a caller who names the adopters FIRST still gets them first.
    adopters_first = list(P.CLOSE_TIER) + list(P.CANONICAL_ORDER)
    o2, _ = P.order_fixes(adopters_first)
    assert o2[0] in P.CLOSE_TIER, "a caller's own order must be preserved, not 'corrected'"


def check_order_fixes_still_sorts_canonical_within_a_segment():
    from handlers import protofast as P
    # slot_perm precedes reg_split in CANONICAL_ORDER; a caller who typed them backwards still
    # gets canonical order because nothing separates them.
    ordered, moved = P.order_fixes(["reg_split", "slot_perm"])
    assert ordered == ["slot_perm", "reg_split"], ordered
    assert moved is True


def check_data_extern_is_rejected_at_plan_time():
    from handlers import protofast as P
    assert "data_extern" in P.NEEDS_ARGS
    # The guard lives before the compile, so a bogus src still proves the ordering: the
    # NEEDS_ARGS error is the one that must win when both are wrong.
    # A real source file, because the src check runs before the guard; the object is never
    # compiled - the NEEDS_ARGS guard fires while the chain is still being planned.
    try:
        P.post_chain(unit="main:fn_801E7858", src=str(ROOT / "tools" / "post_step.py"),
                     fixes=["data_extern"], order="explicit")
    except ValueError as exc:
        assert "need an explicit argument" in str(exc), str(exc)
        return
    raise AssertionError("a bare data_extern in a chain must be refused at plan time")


def check_drop_data_finds_the_sections_retail_does_not_own():
    ds = _drop_sections()
    cand = [(".text", "PROGBITS", 2, 652), (".rela.text", "RELA", 0, 360),
            (".sdata2", "PROGBITS", 2, 16), (".sbss.test", "NOBITS", 2, 0),
            (".comment", "PROGBITS", 0, 124), (".symtab", "SYMTAB", 0, 160)]
    retail = [(".text", "PROGBITS", 2, 480), (".comment", "PROGBITS", 0, 100)]
    assert ds._pick_drop(cand, retail) == [".sdata2", ".sbss.test"], ds._pick_drop(cand, retail)
    # Nothing to drop is a clean no-op, not a usage error.
    clean = [(".text", "PROGBITS", 2, 480), (".comment", "PROGBITS", 0, 100)]
    assert ds._pick_drop(clean, retail) == []


def check_drop_data_is_registered_with_retail():
    from handlers import protofast as P
    script, takes, *_ = P.FIXERS["drop_data"]
    assert script == "w_repair2_drop_sections.py"
    assert takes == "cr", "discovery needs the retail object; 'c' re-creates the usage error"
    assert "drop_data" in P.CLOSE_TIER


def check_every_close_tier_fixer_is_registered():
    from handlers import protofast as P
    missing = [f for f in P.CLOSE_TIER if f not in P.FIXERS]
    assert not missing, missing

def check_lift_scratch_never_lands_in_the_source_tree():
    """A lift's probe/side files must not be written beside a src/ body.

    `lift()` defaults `out` to src/GF7E01/<unit>.c and every probe was `str(out)+".probe.o"`
    or `out.with_suffix(".autofix.c")`. One run left FOUR artefacts in src/ for
    main:auto_fn_8005AE7C_text (.o, .c.probe.o, .autofix.c, .autofix.o); defect check d153
    then failed because a .c file in src/ whose stem is not a unit is an ORPHANED SOURCE.
    """
    from pathlib import Path as _P

    import match as M

    src_root = (ROOT / "src").resolve()
    fake = _P("src/GF7E01/auto_fn_8005AE7C_text.c")   # lift's default out
    for tag, suffix in (("autofix", ""), ("probe", ".o"), ("ctxdata", ".c"),
                        ("liftypes", ".c"), ("liftypesprobe", ".o")):
        got = M._scratch_path(fake, tag, suffix).resolve()
        assert src_root not in got.parents, f"scratch written into the source tree: {got}"
        assert got.parent.is_dir(), f"scratch dir not created: {got.parent}"
    # An --out path outside the repo must still get a unique, usable scratch path.
    other = M._scratch_path(_P("/tmp/opencode/x/fn_1.c"), "probe", ".o")
    assert other.name.endswith(".probe.o"), other
