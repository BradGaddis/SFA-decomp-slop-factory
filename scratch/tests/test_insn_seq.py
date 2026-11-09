#!/usr/bin/env python3
"""Sequence scoring is a diagnostic that names a near miss, and never a verdict.

`match.score` compares word k with word k. One inserted instruction therefore makes a
16-instruction body score 0/16 and its identical twin 0/16, and a body whose only defect is
that two independent loads were scheduled the other way round looks exactly like a body that
does not compile. `tools/insn_seq.py` aligns the streams and names the residual. These cases
pin the classification and, crucially, that it cannot promote anything: the install bar stays
`unit_sections`' four facts.
"""
from __future__ import annotations

import insn_seq


# `fn_19_7E60` in miniature: retail materialises a sub-base (`addi r4,r5,0x154`) that the
# candidate does not emit, so every later word shifts by one instruction.
RETAIL_7E60 = [
    "stwu    r1,-16(r1)",
    "addi    r4,r5,340",
    "stw     r0,4(r4)",
    "stw     r3,20(r4)",
    "blr",
]
CAND_7E60 = [
    "stwu    r1,-16(r1)",
    "stw     r0,4(r4)",
    "stw     r3,20(r4)",
    "blr",
]
# `fn_19_8580`: same 29 instructions, two independent loads scheduled the other way round.
RETAIL_8580 = [
    "lis     r5,0",
    "lfs     f1,28(r5)",
    "lfs     f2,0(r4)",
    "xoris   r3,r0,32768",
    "fmuls   f1,f2,f1",
]
CAND_8580 = [
    "lis     r5,0",
    "lfs     f2,0(r4)",
    "lfs     f1,28(r5)",
    "xoris   r3,r0,32768",
    "fmuls   f1,f2,f1",
]


def check_one_inserted_instruction_is_a_near_miss_not_zero():
    out = insn_seq.analyse(CAND_7E60, RETAIL_7E60)
    assert out["candidate_instructions"] == 4 and out["retail_instructions"] == 5
    # Position-matched, only one word of five is "right" - that is the number the installer
    # reports, and it says nothing. The sequence says the body is one instruction short.
    positional = sum(1 for a, b in zip(CAND_7E60, RETAIL_7E60) if a == b)
    assert positional == 1, positional
    assert out["seq_ratio"] >= 85.0, out
    assert out["ops"] and out["ops"][0]["kind"] == "delete", out["ops"]
    # and the residual names the instruction instead of reporting "0%".
    assert "addi    r4,r5,340" in out["residual"], out["residual"]
    assert "candidate omits 1 instruction" in out["residual"], out["residual"]


def check_a_swapped_independent_load_is_named_a_swap():
    out = insn_seq.analyse(CAND_8580, RETAIL_8580)
    kinds = [op["kind"] for op in out["ops"]]
    assert "swap" in kinds, out["ops"]
    swap = next(op for op in out["ops"] if op["kind"] == "swap")
    assert "lfs     f1,28(r5)" in swap["describe"], swap
    assert out["seq_ratio"] == 80.0, out["seq_ratio"]
    assert out["bag_ratio"] == 100.0, "a pure reorder keeps every token"


def check_register_allocation_only_is_its_own_answer():
    retail = ["lwz     r4,896(r6)", "stfs    f1,904(r6)", "blr"]
    cand = ["lwz     r5,896(r3)", "stfs    f1,904(r3)", "blr"]
    out = insn_seq.analyse(cand, retail)
    assert out["register_only"] is True, out
    assert out["seq_ratio"] == 100.0 and out["residual"].startswith("register allocation only")
    # the raw stream is not equal: the *bytes* differ, which is why pct can be low
    assert out["residual"] != "exact: identical instruction stream"


def check_the_three_mbg_bodies_are_named_in_one_call():
    """The wave's own examples: 7E60 (15 vs 16), 98A0 (36 vs 37), 8580 (one swap)."""
    import match
    import mbg_pool_ladder as L
    from pathlib import Path
    root = match.ROOT / "scratch" / "work" / "w_tool4"
    bodies = {"fn_19_8580": ("8580.c", True), "fn_19_98A0": ("98A0.c", False),
              "fn_19_7E60": ("7E60.c", False)}
    for unit, (name, needs_ladder) in bodies.items():
        body = root / "bodies" / name
        assert body.is_file(), body
        src = body
        if needs_ladder:
            src = L.seed(f"mbg0:{unit}", str(body), root / "seed" / f"t_{unit}.c")
        out = insn_seq.report(f"mbg0:{unit}", _build(unit, src),
                              match.unit_paths("mbg0", unit)["retail"])
        assert out["seq_ratio"] >= 90.0 or unit == "fn_19_7E60", (unit, out["seq_ratio"])
        assert out["residual"] and out["residual"] != "identical normalised streams", unit
        if unit == "fn_19_98A0":
            assert "candidate omits 1 instruction" in out["residual"], out["residual"]
            assert out["candidate_instructions"] == 36 and out["retail_instructions"] == 37
        if unit == "fn_19_7E60":
            assert out["candidate_instructions"] == 15 and out["retail_instructions"] == 16
            assert "addi    r4,r5,340" in out["residual"], out["residual"]


def _build(unit: str, src) -> "Path":
    """Compile a body the way the lane does and return the candidate object."""
    import os
    from pathlib import Path
    import match
    from unit_sections import parse_flags
    os.environ.setdefault("SFA_NO_RECORD", "1")
    module, _, stem = unit.rpartition(":")
    obj = match.ROOT / "scratch" / "work" / "w_tool4" / "probe" / f"seq_{stem}.o"
    ok, log, _used = match.build_like_install(
        Path(src), obj, "GC/1.3",
        match.with_module_flags("mbg0", parse_flags("-O4,p -sdata 0 -sdata2 0")),
        match.unit_paths(module, stem)["retail"])
    assert ok, log[-500:]
    return obj


def check_sequence_never_changes_the_install_verdict():
    """`unit_sections --seq` must still refuse a body the four facts refuse.

    The original reproducer compiled a stored body that was one word short. That body has
    since been reconstructed exactly, so the check was silently measuring a PASSING unit and
    reporting a regression in `one()`. Pin the invariant instead: with `verdict` refusing,
    `--seq` must return 1 whatever the sequence ratio says - the diagnostic is never a
    verdict.
    """
    import io
    import contextlib
    import unit_sections
    import handlers.lanes as lanes
    old_prep = lanes.prepare_candidate
    old_verdict = unit_sections.verdict
    try:
        lanes.prepare_candidate = lambda unit, src, comp, flags, post="": {
            "built": True, "obj": "/nonexistent/probe.o",
            "score": {"ok": False, "pct": 96.0, "reloc_equal": True,
                      "sections": {}, "extra_sections": []}}
        unit_sections.verdict = lambda unit, src, out, post="": (
            False, ["size is one word short"])
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = unit_sections.one("mbg0:fn_19_8580", "/nonexistent.c", None, None, "",
                                   seq=True)
    finally:
        lanes.prepare_candidate = old_prep
        unit_sections.verdict = old_verdict
    out = buf.getvalue()
    assert rc == 1, f"the sequence diagnostic promoted a body the four facts refuse:\n{out}"
    assert "sequence:" in out, out
    assert "not installable" in out, out
