#!/usr/bin/env python3
"""shape_mutate: the source-shape lattice is mechanical, ordered by the residual, composable.

No compiles here - the transforms and the residual reader are pure text functions, so a
regression in "which variant gets tried first" is caught in milliseconds instead of after a
400-compile sweep.
"""
from __future__ import annotations

import shape_mutate as S


def _one(name: str, src: str) -> list[tuple[str, str]]:
    fn = dict((t[0], t[1]) for t in S.TRANSFORMS)[name]
    return fn(src, {})


def check_unroll_expands_a_counted_copy_loop():
    src = ("void f(u32 *d, u32 *s) {\n"
           "    for (i = 0; i < 4; i++) {\n"
           "        d[i] = s[i];\n"
           "    }\n"
           "}\n")
    made = _one("unroll", src)
    assert made, "a four-iteration copy loop must produce an unrolled variant"
    label, body = made[0]
    assert "for (" not in body, body
    assert body.count("d[") == 4 and body.count("s[") == 4, body
    assert "d[3] = s[3];" in body, body
    assert label == "unroll:4", label


def check_operand_order_swaps_but_never_moves_a_unary_minus():
    src = "void f(f32 *p, f32 x) {\n    p[0] = x * 2.0f;\n    p[1] = -0.5f * x;\n}\n"
    bodies = [b for _l, b in _one("operand_order", src)]
    assert any("p[0] = 2.0f * x;" in b for b in bodies), bodies
    assert not any("-x * 0.5f" in b or "0.5f * -x" in b for b in bodies), \
        "swapping moved the unary minus onto the other operand - a value change, not a shape"


def check_stmt_swap_respects_dependencies():
    src = ("void f(T *p, u32 c) {\n"
           "    p->f28 = 1;\n"
           "    p->f20 = 2;\n"
           "    a = b;\n"
           "    b = c;\n"
           "}\n")
    bodies = [b for _l, b in _one("stmt_swap", src)]
    assert any(b.index("p->f20") < b.index("p->f28") for b in bodies), bodies
    assert not any(b.index("b = c;") < b.index("a = b;") for b in bodies), \
        "`a = b; b = c;` was swapped: the second statement reads the first's result"


def check_decl_order_swaps_exactly_one_pair():
    src = ("void f(void) {\n"
           "    u32 a;\n"
           "    u32 b;\n"
           "    u32 c;\n"
           "    a = b + c;\n"
           "}\n")
    made = dict(_one("decl_order", src))
    sw = [l for l in made if l.startswith("decl-order:swap")]
    assert len(sw) == 2, sw
    body = made["decl-order:swap1"]          # swaps the 1st/2nd declaration lines
    lines = [l.strip() for l in body.splitlines()]
    assert lines[1:4] == ["u32 b;", "u32 a;", "u32 c;"], lines


def check_decl_init_then_fold_composes():
    src = ("void f(u8 *arg0) {\n"
           "    u8 *o;\n"
           "    o = *(u8 **) arg0;\n"
           "    g(o + 0x20);\n"
           "}\n")
    merged = dict(_one("decl_init", src))
    assert "decl-init:o" in merged, list(merged)
    assert "u8 *o = *(u8 **) arg0;" in merged["decl-init:o"], merged["decl-init:o"]
    folded = dict(_one("fold_local", merged["decl-init:o"]))
    assert any("g((*(u8 **) arg0) + 0x20);" in b for b in folded.values()), folded


def check_residual_features_rank_operand_order_for_a_transposition():
    residual = {"first_differences": [
        {"offset": "0x01C", "retail": "lfs f1, 0x1c(r5)", "candidate": "lfs f1, 0(r4)"},
        {"offset": "0x020", "retail": "lfs f2, 0(r4)", "candidate": "lfs f2, 0x1c(r5)"},
    ]}
    feats = S.residual_features(residual)
    assert feats["order"] > 0, feats
    order = [t[0] for t in S.rank(S.TRANSFORMS, feats)]
    assert order[0] == "operand_order", order


def check_residual_features_rank_block_scope_for_a_hoisted_load():
    rows = [{"retail": "lwz r0, 0x40(r31)", "candidate": "lwz r0, 0x40(r30)"}] * 4
    feats = S.residual_features({"first_differences": rows})
    assert feats["hoist"] >= 3, feats
    order = [t[0] for t in S.rank(S.TRANSFORMS, feats)]
    assert "block_scope" in order[:3], order


def check_recipe_lattice_starts_at_home_and_carries_the_module_model():
    """A REL unit's home recipe must carry `-sdata 0 -sdata2 0` or the base score is a lie."""
    lattice = S.recipe_lattice("mbg0:fn_19_8580")
    comp, flags = lattice[0]
    assert comp == "GC/1.3", (comp, flags)
    assert "-sdata" in flags and "-use_lmw_stmw" in flags, flags
    assert any("-proc" in f for _c, f in lattice), "the -proc axis must be in the lattice"
    assert len(lattice) > 10, len(lattice)
