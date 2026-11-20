#!/usr/bin/env python3
"""Prove every registered `transform` strategy actually generates something.

WHY THIS EXISTS
---------------
A `permute_strategy` row of kind `transform` names a generator in
`tools/mcp/handlers/permute.py:TRANSFORMS`. Nothing connected the two: a row whose name had
no generator returned an empty variant list, and every caller read that as "this lever does
not apply to this body". Eight such rows accumulated (`call_arity`, `assign_in_null_test`,
`byte_ptr`, `index_loop`, `escaping_array`, `early_return_guard_ordered_float`,
`min_max_gt_operand_order`, `fp_contract_off`) and were counted as priced levers by the
factory's lever query.

This is the gate that makes the next silent no-op impossible: it resolves every registered
name against TRANSFORMS, runs each generator on a body built to trigger it, and fails
non-zero naming whatever did not produce a distinct variant.

    python3 tools/transform_selftest.py            # gate
    python3 tools/transform_selftest.py --json     # same, machine-readable
    python3 tools/transform_selftest.py --list     # names + registry status only

Exit codes: 0 = every registered transform generates, 1 = a gap (printed).
"""
from __future__ import annotations

import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
sys.path.insert(0, str(ROOT / "tools" / "mcp" / "handlers"))
sys.path.insert(0, str(ROOT))

DB = ROOT / "scratch" / "data" / "project.db"

#: One body per generator, written to trigger exactly that lever. The bodies are m2c-shaped
#: on purpose: that is what the factory lifts.
SAMPLES: dict[str, str] = {
    "decl_permute": """void f(u8 *a, u8 *b) {
    u8 *p;
    u8 *q;
    u8 *r;
    s32 n;
    p = a;
    q = b;
    r = a + 4;
    n = 1;
    p[0] = q[0] + r[0] + n;
}
""",
    "signed_byte_lvalue": """void f(u8 *p) {
    *(u8 *)p &= 0xFFFFFF80;
}
""",
    "stmt_split_compound_mask": """void f(s32 i, s32 *o) {
    s32 j;
    j = 4 - i & -((i == 0) & 1);
    o[0] = j;
}
""",
    "hoist_repeated_s32_float_const": """void f(s32 *o) {
    s32 a;
    s32 b;
    a = (s32) lbl_6_rodata_7C4 + 1;
    b = (s32) lbl_6_rodata_7C4 + 2;
    o[0] = a + b;
}
""",
    "m2c_placeholder_unwrap": """void f(u32 *o) {
    if (((u32) ((s32)0) >> 0x1FU) != 0) {
        goto out;
    }
    o[0] = 1;
out:
    o[1] = 2;
}
""",
    "negated_le_compare": """void f(s32 a, s32 b, u32 *o) {
    if (a > b) {
        o[0] = 1;
    }
}
""",
    "bitor_swap": """void f(u32 v, u32 f, u32 *o) {
    o[0] = ((v >> 6) & 3) | ((f >> 2) & 4);
}
""",
    "extern_c_proto": """extern M2C_UNK fn_80090000(u32);
void f(u32 x, u32 *o) {
    o[0] = fn_80090000(x);
}
""",
    "m2c_bitwise_f32_identity": """void f(f32 *o, u8 *p) {
    f32 v;
    v = M2C_BITWISE(f32, fn_801F75F0(p));
    o[0] = v;
}
""",
    "plain_f32_cast": """void f(u32 n, f32 *o) {
    union { u64 u; f64 d; } cvt;
    f32 v;
    cvt.u = 0x4330000000000000ULL | (u64) ((u32) n ^ 0x80000000U);
    v = (f32) (cvt.d - lbl_80389838);
    o[0] = v;
}
""",
    "split_base_pointer": """void f(u8 *arg0, s32 n) {
    u8 *p = arg0 + 0x260;
    if (p[0] != 0) {
        p[4] = 1;
    } else {
        p[8] = 2;
        p[0xC] = 3;
    }
}
""",
    "negated_sum": """void f(f32 *o, f32 a, f32 b, f32 c, f32 t) {
    o[0] = t - (a + b + c);
}
""",
    "strip_m2c_error_args": """void f(u8 *a, f32 v) {
    fn_80090000(a, 1, M2C_ERROR(/* Read from unset register $r5 */), v);
}
""",
    "extern_array_form": """extern u8 *lbl_80215100;
void f(void) {
    lbl_80215100[0] = 1;
}
""",
    "const_param": """void f(u8 *a) {
    a[0] = 1;
}
""",
    "u32_counter": """void f(u8 *a) {
    s32 i;
    for (i = 0; i < 4; i++) a[i] = 0;
}
""",
    "chained_assign": """void f(s32 *o) {
    s32 x;
    s32 y;
    x = 0;
    y = x;
    o[0] = y;
}
""",
    "branch_polarity": """s32 f(s32 c) {
    if (c) {
        fn_80080000(c);
    }
    return 0;
}
""",
    "volatile_index": """void f(u8 *a) {
    u8 i;
    for (i = 0; i < 4; i++) a[i] = 0;
}
""",
    "restrict_alias": """void f(u8 *arg0, u8 *arg1) {
    arg0[0] = arg1[0];
}
""",
    "assign_in_null_test": """void *f(void *a) {
    void *p;
    p = fn_80010000(a);
    if (p == NULL) p = a;
    return p;
}
""",
    "call_arity": """void f(void *a) {
    fn_80020000(a, 1, 0, 0);
}
""",
    "min_max_gt_operand_order": """s32 f(s32 a, s32 b) {
    s32 m = (a) > (b) ? (b) : (a);
    return m;
}
""",
    "byte_ptr": """void f(u8 *arg0, s32 i) {
    s32 v;
    v = *(s32 *)(arg0 + i * 4 + 8);
}
""",
    "index_loop": """void f(u8 *out, s32 i) {
    *(u16 *)((u8 *)out + i * 2) = 0;
}
""",
    "escaping_array": """void f(void) {
    u32 a;
    u32 b;
    fn_80030000(&a);
    fn_80030000(&b);
}
""",
    "early_return_guard_ordered_float": """void f(f32 x) {
    if (x > 1.0f) {
        fn_80040000(x);
    }
}
""",
    "flat_loop": """void f(f32 *src, s32 n) {
    s32 i;
    s32 j;
    f32 sum = 0.0f;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 4; j++) {
            sum += src[i][j];
        }
    }
}
""",
    "dual_index": """void f(u8 *base, s32 n) {
    s32 off;
    s32 i;
    off = 0;
    for (i = 0; i < n; i++) {
        fn_80010000(*(u32 *)((u8 *)base + off));
        off += 4;
    }
}
""",
    "counted_removal": """void f(u32 *base, s32 n) {
    s32 i;
    for (i = n - 1; i >= 0; i--) {
        fn_80010000(base[i]);
    }
}
""",
    "struct_pad": """typedef struct {
    s16 type;
    s16 pad0;
    s32 word;
} Ent;
void f(Ent *e) {
    e->type = 1;
}
""",
    "index_scale": """void f(u8 *tbl, s32 sub) {
    u8 v = tbl[sub];
}
""",
    "aligned16_local": """void f(void) {
    f32 v[4];
    fn_80050000(v);
}
""",
    "global_direct": """void f(void *out) {
    u8 *p = (u8 *)lbl_80215100;
    M2C_FIELD(p, s32 *, 0x10) = 1;
}
""",
    "dead_store_guard": """void f(void *out) {
    M2C_FIELD(out, s32 *, 0x4) = 0;
    M2C_FIELD(out, s32 *, 0x8) = 0;
}
""",
    "fp_assoc": """void f(f32 *o, f32 a, f32 b, f32 c) {
    o[0 Thing] = a * b * c;
}
""",
    "default_case_first": """void f(s32 k) {
    switch (k) {
        case 1:
            fn_80060000(1);
            break;
        default:
            fn_80060000(0);
            break;
        case 5:
            fn_80060000(5);
            break;
    }
}
""",
    "global_base_first": """void f(s32 n) {
    s32 i;
    u32 *base;
    fn_80070000(n);
    base = (u32 *)lbl_6_data_0;
    for (i = 0; i < n; i++) fn_80070000(base[i]);
}
""",
}
# `fp_assoc` sample keeps the operator but drops the typo above before use.
SAMPLES["fp_assoc"] = SAMPLES["fp_assoc"].replace(" Thing", "")

#: Strategies whose work is a RECIPE (a flag set), not a source rewrite: these are consumed
#: by the flag ladder and must not claim to be a transform.
RECIPE_TRANSFORM_NAMES = frozenset({"fp_contract_off"})


def check_spellings() -> dict:
    """Every `kind='spelling'` row must compile and reference only groups it defines.

    A spelling is a regex generator, so a typo in the pattern (Python needs `(?P<name>`,
    not the .NET `(?<name>`) or a `\\k<name>` back-reference makes the row match NOTHING and
    look like a lever that simply never applies. Four rows were broken this way: three with
    .NET syntax and one whose replacement was the empty string, which the loader read as a
    missing key.
    """
    import re  # noqa: PLC0415

    db = ROOT / "scratch" / "data" / "project.db"
    if not db.is_file():
        return {"checked": 0, "bad": []}
    con = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
    try:
        rows = list(con.execute(
            "SELECT name, params FROM permute_strategy WHERE kind='spelling' "
            "AND COALESCE(scope,'') <> '__retired__'"))
    finally:
        con.close()
    checked, bad = 0, []
    for name, params in rows:
        checked += 1
        try:
            p = json.loads(params or "{}")
        except ValueError as exc:
            bad.append({"name": name, "why": f"params: {exc}"})
            continue
        pat = p.get("pattern")
        if not pat:
            bad.append({"name": name, "why": "no pattern"})
            continue
        if "replacement" not in p and "replace" not in p:
            bad.append({"name": name, "why": "no replacement key (use \"\" to delete)"})
            continue
        rep = p.get("replacement")
        rep = p.get("replace") if rep is None else rep
        try:
            rx = re.compile(pat)
        except re.error as exc:
            bad.append({"name": name, "why": f"regex: {exc}"})
            continue
        for grp in set(re.findall(r"\\g<(\w+)>", rep or "")) | set(
                re.findall(r"\{(\w+)\}", rep or "")):
            if grp not in rx.groupindex:
                bad.append({"name": name,
                            "why": f"replacement group {grp!r} is not defined by the pattern"})
                break
        for bad_ref in re.findall(r"\\k<(\w+)>", rep or ""):
            bad.append({"name": name,
                        "why": f"\\k<{bad_ref}> back-reference is .NET, not Python - use "
                               f"\\g<{bad_ref}>"})
            break
    return {"checked": checked, "bad": bad}


def registered(con: sqlite3.Connection) -> list[tuple[str, str]]:
    """(row name, transform name) for every row that names a generator."""
    out = []
    for name, kind, params in con.execute(
            "SELECT name, kind, COALESCE(params,'') FROM permute_strategy "
            "WHERE COALESCE(scope,'') <> '__retired__'"):
        if kind != "transform":
            continue
        try:
            tname = json.loads(params or "{}").get("name") or name.split(":", 1)[-1]
        except ValueError:
            tname = name.split(":", 1)[-1]
        out.append((name, tname))
    return out


def main(argv: list[str]) -> int:
    as_json = "--json" in argv
    only_list = "--list" in argv
    from mcp.handlers import permute as PM  # noqa: PLC0415

    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True) if DB.is_file() else None
    if con is None:
        print(json.dumps({"error": f"no database at {DB}"}))
        return 1
    rows = registered(con)
    con.close()

    unknown, empty, ok, recipe = [], [], [], []
    for row_name, tname in rows:
        if tname in RECIPE_TRANSFORM_NAMES:
            recipe.append({"strategy": row_name, "name": tname,
                           "note": "recipe lever: the flag ladder applies it, not a "
                                   "source permuter"})
            continue
        if tname not in PM.TRANSFORMS:
            unknown.append({"strategy": row_name, "name": tname})
            continue
        sample = SAMPLES.get(tname)
        if sample is None:
            empty.append({"strategy": row_name, "name": tname,
                          "why": "no sample body in transform_selftest.SAMPLES"})
            continue
        try:
            variants = PM._gen_transform(tname, sample, 8)
        except Exception as exc:  # noqa: BLE001 - a generator that raises is the finding
            empty.append({"strategy": row_name, "name": tname,
                          "why": f"{type(exc).__name__}: {exc}"[:200]})
            continue
        distinct = [(label, t) for label, t in variants if t != sample]
        if not distinct:
            empty.append({"strategy": row_name, "name": tname,
                          "why": "generated no variant that differs from the input"})
        else:
            ok.append({"strategy": row_name, "name": tname, "variants": len(distinct),
                       "sample": distinct[0][0]})

    spelling_report = check_spellings()

    if only_list:
        print(json.dumps({"ok": ok, "unknown": unknown, "empty": empty, "recipe": recipe},
                         indent=1))
        return 1 if (unknown or empty) else 0

    report = {"registered": len(rows), "generate": len(ok), "unknown": unknown,
              "empty": empty, "recipe": recipe, "spellings": spelling_report,
              "verdict": "pass" if not (unknown or empty or spelling_report["bad"]) else "FAIL"}
    if as_json:
        print(json.dumps(report, indent=1))
    else:
        for row in ok:
            print(f"  ok      {row['strategy']:<46} {row['variants']} variant(s) "
                  f"({row['sample']})")
        for row in recipe:
            print(f"  recipe  {row['strategy']:<46} flag ladder")
        for row in unknown:
            print(f"  MISSING {row['strategy']:<46} no generator named {row['name']!r}",
                  file=sys.stderr)
        for row in empty:
            print(f"  EMPTY   {row['strategy']:<46} {row['why']}", file=sys.stderr)
        print(f"  spellings: {spelling_report['checked']} checked, "
              f"{len(spelling_report['bad'])} broken")
        for row in spelling_report["bad"]:
            print(f"  BAD SPELLING {row['name']:<40} {row['why']}", file=sys.stderr)
        print(f"\ntransform_selftest: {len(ok)} generate, {len(recipe)} recipe, "
              f"{len(unknown)} unknown, {len(empty)} empty, "
              f"{spelling_report['checked']} spelling(s) -> {report['verdict']}")
    return 0 if report["verdict"] == "pass" else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
