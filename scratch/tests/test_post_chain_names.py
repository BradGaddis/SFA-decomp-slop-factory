"""post_chain request resolution: repeated fixers and chain_variant_sweep names (#1002, #1318)."""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def check_repeated_fixers_survive_ordering():
    """#1002: insdel_word applies one pair per run, so a repeat must stay a repeat."""
    from handlers.protofast import canonical_fixer_names, order_fixes

    assert order_fixes(["insdel_word", "insdel_word", "reg_split"])[0] == \
        ["insdel_word", "insdel_word", "reg_split"]
    assert canonical_fixer_names(["insdel_word", "insdel_word"]) == \
        ["insdel_word", "insdel_word"]


def check_chain_variant_names_resolve():
    """#1318: `double_pass` / `fixpoint` were rejected as 'no known fixer'."""
    import chain_variant_sweep as CVS
    from handlers.protofast import FIXERS, named_chain_spec

    names = CVS.named_chains()
    assert "double_pass" in names and "fixpoint" in names and "all" not in names
    assert "explicit" not in names, "the per-unit stored chain is not a name"
    assert named_chain_spec("fixpoint") == \
        "insdel_to_fixpoint,reg_copy,order_adopt,reloc_adopt_equal"
    assert named_chain_spec("insdel_word") == ""
    for name, spec in names.items():
        for part in spec.split(","):
            assert part == "all" or part.split()[0] in FIXERS, (name, part)
    src = (ROOT / "tools" / "mcp" / "handlers" / "protofast.py").read_text()
    assert "named_chain_spec(token)" in src, "post_chain does not expand chain names"
    assert "expand_chain_spec(" in src, "post_chain no longer uses the shared grammar"


def check_chain_variant_sweep_offers_multi_pass_chains():
    """#1348: m8:fn_11_3FF50 closes only with a TRIPLE pass; the tool offered at most two."""
    import chain_variant_sweep as CVS

    names = CVS.named_chains()
    p = "insdel_to_fixpoint,addr_form_pre,reg_copy,order_adopt,reloc_adopt_equal"
    assert names["pass3"] == "all," + ",".join([p] * 3) + ",all"
    assert names["triple_pass"] == names["pass3"]
    assert names["pass5_adopt"].endswith(",reloc_adopt_equal")
    assert names["pass4_sym"].endswith(",sym_size_fix")
    assert "pass3" not in CVS.MEASURED_RUNG_ORDER, "the factory order changes only on a measurement"


def check_chain_variant_manifest_is_per_run_and_merged():
    """#1273 (concurrent sweeps clobbered one file) and #1325 (rows pointed at deleted dirs)."""
    import json
    import tempfile
    from pathlib import Path

    import chain_variant_sweep as CVS

    d = Path(tempfile.mkdtemp())
    m = d / "m.json"
    CVS.write_manifest_merged(m, [{"unit": "a:1", "post": "x"}])
    CVS.write_manifest_merged(m, [{"unit": "b:2", "post": "y"}])
    CVS.write_manifest_merged(m, [{"unit": "a:1", "post": "z"}])
    rows = {r["unit"]: r["post"] for r in json.loads(m.read_text())}
    assert rows == {"a:1": "z", "b:2": "y"}, rows
    tmp = ROOT / "build" / "scratch" / "chainvar-test" / "body.c"
    tmp.parent.mkdir(parents=True, exist_ok=True)
    tmp.write_text("int stable_row_probe;\n")
    try:
        r = CVS.stable_row({"unit": "m8:x", "src": str(tmp.relative_to(ROOT))})
        assert r["src"].startswith("scratch/cand/chainvar/m8/"), r
        assert (ROOT / r["src"]).read_text() == "int stable_row_probe;\n"
        keep = {"unit": "m8:x", "src": "src/GF7E01/does_not_matter.c"}
        assert CVS.stable_row(keep) == keep, "a stable path must not be rewritten"
    finally:
        tmp.unlink()
        tmp.parent.rmdir()
    src = (ROOT / "tools" / "chain_variant_sweep.py").read_text()
    assert 'default="scratch/manifests/chain_variant.json"' not in src


def check_chain_variant_gate_pass_is_the_installer_predicate():
    """#1409: GATE-PASS must also require an equal symtab, and the log must print the post."""
    import chain_variant_sweep as CVS

    assert CVS.symtab_equal({}) is False, "no object is not a pass"
    src = (ROOT / "tools" / "chain_variant_sweep.py").read_text()
    assert "if not symtab_equal(out):" in src
    assert "post='{post}'" in src, "the GATE-PASS line must name the post value"


def check_autolink_extab_is_registered_after_savereg():
    """Retail owns an extab the compiler never emitted: only packaging can add it.

    main:auto_fn_800C93A0_text reports "extab: missing (retail 8 B)" on a text-exact body;
    no compiler flag can make a C or asm-block body grow the pair, so the chain needs the
    tool that folds retail's own bytes in.  It must run last, with savereg_extab, because it
    gates on .text being byte-identical and local_sym_alias gates on section equality.
    """
    import handlers.protofast as PF

    assert "autolink_extab" in PF.FIXERS
    script, takes = PF.FIXERS["autolink_extab"][:2]
    assert script == "w_autolink_extab.py" and takes == "cr"
    order = list(PF.CANONICAL_ORDER)
    assert "autolink_extab" in order
    assert order.index("autolink_extab") > order.index("savereg_extab")
    assert order.index("autolink_extab") > order.index("local_sym_alias") or \
        order.index("autolink_extab") == len(order) - 1, order[-3:]
    assert order[-1] == "autolink_extab", "it must see the finished body"
    src = (ROOT / "tools" / "mcp" / "handlers" / "protofast.py").read_text()
    assert 'if any("missing" in x for x in _diffs):' in src


def check_last_mile_tail_can_add_a_missing_extab():
    """3.41's packaging tail must be able to give a body retail's extab, not only fix one.

    `extab_len` repairs a pair that exists; a body that never emitted one (a C body with
    nothing to attach, an asm-block body that cannot name the section) needs
    `autolink_extab`, and it must run before `local_sym_alias`, which gates on every section
    matching retail.  It refuses unless .text is byte-identical, so it is a no-op elsewhere.
    """
    src = (ROOT / "tools" / "cand_search.py").read_text()
    block = src[src.index("def _closeable_bodies"):]
    tail_at = block.index('("tail", (')
    tail = block[tail_at:tail_at + 1800]
    assert "autolink_extab" in tail, tail[:200]
    assert tail.index("autolink_extab") < tail.index("local_sym_alias")
    assert tail.index("savereg_extab") < tail.index("autolink_extab")
    # A private jump table on a text-exact body is the same last-mile class: the adopter
    # must run before local_sym_alias, which gates on every section/symbol matching retail.
    assert "jumptable_sym" in tail
    assert tail.index("jumptable_sym") < tail.index("local_sym_alias")


def check_chain_spec_accepts_groups_and_repeats():
    """Parenthesised/repeated chain strings must parse, not reach the shell half-built.

    Lanes write `(savereg_extab, local_sym_alias)*2` and `insdel_word*3`; the old parser
    split only on `,`/`+`/`&&`, so the group produced two unknown fixers and the repeat
    collapsed.  Repeats are load-bearing: each pass of insdel_word applies one pair.
    """
    from handlers.protofast import expand_chain_spec

    assert expand_chain_spec("reg_split, local_sym_alias") == \
        ["reg_split", "local_sym_alias"]
    assert expand_chain_spec("(savereg_extab, local_sym_alias)*2") == \
        ["savereg_extab", "local_sym_alias"] * 2
    assert expand_chain_spec("2*(a,b), c") == ["a", "b", "a", "b", "c"]
    assert expand_chain_spec("((a,b),(c,d))x2") == ["a", "b", "c", "d"] * 2
    assert expand_chain_spec("insdel_word*3") == ["insdel_word"] * 3
    assert expand_chain_spec("2*reg_split") == ["reg_split"] * 2
    assert expand_chain_spec("a+b&&c;d") == ["a", "b", "c", "d"]
    for bad in ("(a,b", "a)", "2*a)"):
        try:
            expand_chain_spec(bad)
        except ValueError:
            continue
        raise AssertionError(f"unbalanced chain accepted: {bad}")


def check_chain_spec_groups_reach_post_chain():
    """post_chain must route list elements through the shared grammar."""
    src = (ROOT / "tools" / "mcp" / "handlers" / "protofast.py").read_text()
    assert "flat.extend(expand_chain_spec(item))" in src
