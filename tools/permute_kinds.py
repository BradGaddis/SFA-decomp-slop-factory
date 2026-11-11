#!/usr/bin/env python3
"""What a `permute_strategy` row is: a source generator, a recipe, or a recall.

This lived inside `handlers/permute.py`, so the monkey factory could not share it without
importing the MCP layer.  The monkey now needs the same classification to stop selecting
`flags`/`recipe` rows that `permute_run` intentionally skips (they are consumed by the
factory's flag ladder, not by a source permuter).
"""
from __future__ import annotations

#: Kinds that describe a RECIPE (flags/compiler/post chain), not a source rewrite.
RECIPE_KINDS = frozenset({"recipe", "flags", "flag", "post", "post_chain", "post-fixer",
                          "fixer-chain", "post_fixer", "measure", "compiler-selection"})
#: Kinds that are RECALL ROWS - a prose rule plus evidence, with no generator parameters.
RECALL_KINDS = frozenset({"rewrite", "source", "source-shape", "shape", "body", "body-shape",
                          "body_transform", "source_edit", "source_spelling", "source-type",
                          "source-qualifier", "opcode-class", "slot", "source+post"})


def strategy_kind_reason(kind: str) -> str | None:
    """Why a strategy kind generates no source variants, or None if it does generate."""
    if kind in RECIPE_KINDS:
        return ("a RECIPE strategy (flags/compiler/post chain): the factory's flag ladder "
                "applies it, a source permuter cannot")
    if kind in RECALL_KINDS:
        return "a RECALL row (a prose rule with evidence, no generator parameters)"
    return None
