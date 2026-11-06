#!/usr/bin/env python3
"""The mbg pool ladder is generated from retail bytes and is provably exact.

`scratch/work/w_hand_mbg/ladder.c` was a hand-built artefact that reproduced retail's
`lbl_19_rodata_E8` block and validated itself by re-authoring the already-installed
`mbg0:fn_19_6260`. A hand artefact cannot be reused by the next wave, so
`tools/mbg_pool_ladder.py` derives it from retail's own bytes. These cases pin the four
properties that make it safe to hand a wave:

  * the pool base and displacements come from the unit's `.text`, not a hard-coded offset;
  * the generated ladder reproduces the block byte for byte (compiled, not asserted);
  * a unit that cannot use one ladder is refused with the *reason* (byte table / two pools),
    never with a wrong ladder;
  * seeding is idempotent-hostile: a body that already carries a pool helper is refused.
"""
from __future__ import annotations

import match
import mbg_pool_ladder as L


def check_refs_finds_the_pool_base_and_displacements():
    """`fn_19_8580` loads five slots of `lbl_19_rodata_E8`; the tool must find all five."""
    refs = L.pool_refs(match.unit_paths("mbg0", "fn_19_8580")["retail"])
    assert list(refs) == ["lbl_19_rodata_E8"], refs
    offs = refs["lbl_19_rodata_E8"]
    assert set(offs) == {0x00, 0x10, 0x1c, 0x54, 0x58}, {hex(o) for o in offs}
    assert offs[0x10] == 8, "the int->float bias is an 8-byte entry (lfd)"


def check_ladder_reproduces_retail_bytes():
    """The compiled ladder's `.rodata` must equal retail's block, slot for slot."""
    for unit in ("mbg0:fn_19_7CA0", "mbg1:fn_20_8580", "mbg2:fn_21_8F40"):
        info = L.plan(unit)
        ok, why = L.verify(info["module"], info["symbol"], info["extent"])
        assert ok, f"{unit}: {why}"
    # 8F20's block is 0x8c bytes and holds three f64 entries beyond the bias; it is the case
    # that proves the slot-kind split (an f64 literal in a function that also has f32
    # literals is allocated before them, so one entry kind per helper is load-bearing).
    info = L.plan("mbg0:fn_19_8F20")
    assert info["extent"] == 0x8C, hex(info["extent"])
    ok, why = L.verify(info["module"], info["symbol"], info["extent"])
    assert ok, why


def check_byte_table_is_refused_with_its_reason():
    """`fn_19_1088` only passes `.rodata` as an address: a ladder cannot help, say so."""
    try:
        L.plan("mbg0:fn_19_1088")
    except SystemExit as exc:
        message = str(exc)
    else:
        raise AssertionError("a byte-table unit was accepted as a float pool")
    assert "only takes the address" in message, message
    assert "data_extern" in message, message


def check_two_pool_bases_are_refused():
    """`fn_19_3890` loads from two `.rodata` anchors; one candidate pool symbol cannot be two."""
    try:
        L.plan("mbg0:fn_19_3890")
    except SystemExit as exc:
        message = str(exc)
    else:
        raise AssertionError("a two-anchor unit was accepted")
    assert "relocates to 2 .rodata pools" in message, message


def check_seed_puts_the_ladder_before_the_body():
    body = match.ROOT / "scratch" / "work" / "w_tool4" / "bodies" / "8580.c"
    out = L.seed("mbg0:fn_19_8580", str(body),
                 match.ROOT / "scratch" / "work" / "w_tool4" / "seed" / "t8580.c")
    text = out.read_text()
    assert text.count('#include "types.h"') == 1, "the ladder added a second include"
    assert text.index("poolLadder1") < text.index("fn_19_8580("), "ladder is not first"
    assert "32768.0f" in text and "500.4375f" in text
    out.unlink()


def check_seed_refuses_a_body_that_already_has_a_pool_helper():
    """Two ladders would shift every offset; refuse instead of measuring a wrong pool."""
    tmp = match.ROOT / "scratch" / "work" / "w_tool4" / "seed" / "double.c"
    tmp.parent.mkdir(parents=True, exist_ok=True)
    tmp.write_text('#include "types.h"\n'
                   '__declspec(section ".data") static f32 poolLadder1(s32 n) '
                   '{ return (f32) n; }\n')
    try:
        L.seed("mbg0:fn_19_8580", str(tmp), tmp.with_name("double_out.c"))
    except SystemExit as exc:
        assert "already carries a pool helper" in str(exc), exc
    else:
        raise AssertionError("a body with a ladder was seeded twice")
    finally:
        tmp.unlink(missing_ok=True)
        tmp.with_name("double_out.c").unlink(missing_ok=True)


def check_the_installed_6260_re_authors_on_the_generated_ladder():
    """The hand wave's proof, automated: seed + pool_sym must reproduce the installed unit.

    `mbg0:fn_19_6260` is already in the tree, so this is a *known-good* body: if the
    generated ladder and the post chain are right, `unit_sections` reports the four facts.
    """
    import unit_sections
    body = match.ROOT / "scratch" / "work" / "w_tool4" / "bodies" / "6260.c"
    assert body.is_file(), f"missing reproducer body {body}"
    seeded = L.seed("mbg0:fn_19_6260", str(body),
                    match.ROOT / "scratch" / "work" / "w_tool4" / "seed" / "t6260.c")
    try:
        rc = unit_sections.one("mbg0:fn_19_6260", str(seeded), "GC/1.3",
                               ["-O4,p", "-sdata", "0", "-sdata2", "0"],
                               "$python tools/pool_sym.py "
                               "build/GF7E01/mbg0/src/fn_19_6260.o")
    finally:
        seeded.unlink(missing_ok=True)
    assert rc == 0, "the generated ladder no longer reproduces the installed unit"
