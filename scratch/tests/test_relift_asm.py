#!/usr/bin/env python3
"""`relift`'s asm reading: the three rules that decide whether a unit is liftable at all.

Each case is a defect this wave measured on the real listings, pinned without compiling:

  * `bctrl`/`blrl` return, so the instructions after a computed call are reachable - treating
    them as no-return refused 18 units as `unliftable:r0` whose only peculiarity is a computed
    call;
  * `sym@sda21(r0)` does not read r0 (the small-data base is r13) - reading it refused units
    whose body is perfectly expressible;
  * an argument register that only survives *across* a call is not an argument at this site,
    and one written for an earlier call is not either.

The parser is pure text, so these run in milliseconds and fail loudly before any wave spends
a compiler minute.
"""
from __future__ import annotations

import relift as R


def _asm(tmp_path, body: str):
    p = tmp_path / "u.s"
    p.write_text(body)
    return p


def _insns(tmp_path, body: str):
    return R.parse_asm(_asm(tmp_path, body))


def check_bctrl_falls_through_to_the_epilogue(tmp_path=None):
    import pathlib
    import tempfile
    with tempfile.TemporaryDirectory() as d:
        ins = _insns(pathlib.Path(d), """
/* 80000000 00000000  94 21 FF F0 */\tstwu r1, -0x10(r1)
/* 80000004 00000004  7C 08 02 A6 */\tmflr r0
/* 80000008 00000008  90 01 00 14 */\tstw r0, 0x14(r1)
/* 8000000C 0000000C  7D 8C 00 2E */\tlwzx r12, r4, r0
/* 80000010 00000010  7D 89 03 A6 */\tmtctr r12
/* 80000014 00000014  4E 80 04 21 */\tbctrl
/* 80000018 00000018  80 01 00 14 */\tlwz r0, 0x14(r1)
/* 8000001C 0000001C  7C 08 03 A6 */\tmtlr r0
/* 80000020 00000020  4E 80 00 20 */\tblr
""")
        assert R.unset_reads(ins) == [], R.unset_reads(ins)


def check_sda21_r0_base_is_not_a_register_read(tmp_path=None):
    import pathlib
    import tempfile
    with tempfile.TemporaryDirectory() as d:
        ins = _insns(pathlib.Path(d), """
/* 80000000 00000000  38 60 00 00 */\tli r3, 0x0
/* 80000004 00000004  90 6D 91 00 */\tstw r3, lbl_80386220@sda21(r0)
/* 80000008 00000008  4E 80 00 20 */\tblr
""")
        assert R.unset_reads(ins) == [], R.unset_reads(ins)


def check_a_register_killed_by_a_call_is_not_an_argument(tmp_path=None):
    import pathlib
    import tempfile
    with tempfile.TemporaryDirectory() as d:
        ins = _insns(pathlib.Path(d), """
/* 80000000 00000000  7F 83 E3 78 */\tmr r3, r28
/* 80000004 00000004  7F 65 DB 78 */\tmr r5, r27
/* 80000008 00000008  4B FF FF F9 */\tbl fn_80000000
/* 8000000C 0000000C  38 60 FE D1 */\tli r3, -0x12F
/* 80000010 00000010  4B FF FF F1 */\tbl fn_80000010
""")
        calls = R.call_sites(ins)
        # r3 and r5 are written for the first call and r4 is a parameter the function never
        # assigns, so all three are arguments; r4/r5 are dead at the second call, which
        # therefore passes only r3.
        assert calls[0]["gpr"] == 3, calls[0]
        assert calls[1]["gpr"] == 1, calls[1]


def check_body_arity_sees_a_parameter_used_as_a_load_base(tmp_path=None):
    """`lwz r3, 0xe4(r3)` reads r3.  A parser that misses the base scores the arity 0."""
    import pathlib
    import tempfile
    with tempfile.TemporaryDirectory() as d:
        ins = _insns(pathlib.Path(d), """
/* 80000000 00000000  80 63 00 E4 */\tlwz r3, 0xe4(r3)
/* 80000004 00000004  80 03 00 94 */\tlwz r0, 0x94(r3)
/* 80000008 00000008  7C 04 00 00 */\tcmpw r4, r0
/* 8000000C 0000000C  4E 80 00 20 */\tblr
""")
        a = R.body_arity(ins)
        assert a["gpr"] == 2, a


def check_varargs_evidence_does_not_read_back_past_a_call(tmp_path=None):
    """A `crclr` that belongs to an earlier call is not evidence about this one."""
    import pathlib
    import tempfile
    with tempfile.TemporaryDirectory() as d:
        ins = _insns(pathlib.Path(d), """
/* 80000000 00000000  4C C6 31 82 */\tcrclr cr1eq
/* 80000004 00000004  4B FF FF F9 */\tbl fn_80000000
/* 80000008 00000008  4B FF FF F5 */\tbl fn_80000008
""")
        calls = R.call_sites(ins)
        assert calls[0]["varargs"] is True, calls
        assert calls[1]["varargs"] is False, calls


def check_indirect_dispatch_is_spelled_as_a_function_pointer():
    text, n = R.fix_indirect_calls("    tbl[(i * 4) & 0x1C](a, b);\n")
    assert n == 1, n
    assert "((void (*)())tbl[(i * 4) & 0x1C])(a, b)" in text, text


def check_retune_replaces_only_the_return_type():
    decl = "extern void * fn_8012EE04(s32, s32);"
    assert R.retune(decl, "s32") == "extern s32 fn_8012EE04(s32, s32);"


def check_a_generated_struct_tag_survives_context_sanitising():
    """The parameter *name* is not part of the type; folding it discarded every struct layout."""
    assert R.m2c_param("S_fn_8017B5CC_0 *arg0") == "S_fn_8017B5CC_0 *"
    assert R.m2c_param("void *") == "void *"
    assert R.m2c_param("unsigned char * p") == "unsigned char *"
    assert R.m2c_param("s32") == "s32"
    assert R.m2c_param("DVDCommandBlock* block") == "void *"


def check_stack_slot_normalisation_is_identity_when_nothing_is_missing():
    """It rewrites the whole file by brace balance; a dropped `}` destroys every body.

    The first version of this pass advanced its cursor past the closing brace *and* appended
    `lines[cursor]`, so it both lost the `}` and skipped the line after it - every body in the
    231 stopped compiling with `expression syntax error`.
    """
    src = ('#include "types.h"\n\nextern void g(s32);\n\nvoid f(s32 a) {\n'
           '    s32 t;\n\n    t = a;\n    g(t);\n}\n')
    out, added = R.declare_stack_slots(src)
    assert added == 0, added
    assert out == src, repr(out)


def check_stack_slot_is_declared_once_and_only_when_missing():
    src = ('#include "types.h"\n\nvoid f(void) {\n    g(spC);\n}\n')
    out, added = R.declare_stack_slots(src)
    assert added == 1, added
    assert out.count("u32 spC;") == 1, out
    assert out.rstrip().endswith("}"), out
    # A slot m2c already declared (even as M2C_UNK) is left alone.
    already = '#include "types.h"\n\nvoid f(void) {\n    M2C_UNK spC;\n    g(spC);\n}\n'
    out2, added2 = R.declare_stack_slots(already)
    assert added2 == 0, (added2, out2)
