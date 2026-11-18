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
    assert "named_chain_spec(part)" in src, "post_chain does not expand chain names"
