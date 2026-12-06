#!/usr/bin/env python3
"""Break the extab/relocation/symbol gate cycle with retail-derived label pairs.

WHY (auto191_195926): a `.text`-exact body can be refused by three gates at once, each of
which waits for another:

  * `savereg_extab` refuses because a relocation still names the compiler's local `@N`
    instead of retail's `@etb_<address>`;
  * `reloc_canon` cannot prove the two names equal, because the symbol map is not in the tree;
  * `sym_meta_adopt` / `local_sym_alias` refuse while the extab bytes are stale.

`tools/extab_rename.py` is the one tool that breaks that cycle, but it takes an explicit
symbol map and was never in FIXERS, so no fixer-name chain could reach it. `install_units`
already derives the exact map from retail's own relocation stream. This wrapper turns that
derivation into a chain-expressible, gated fixer: it changes nothing unless retail proves a
local extab label should carry a different name, and it never guesses a name.

    python3 tools/w_extab_rename_adopt.py <candidate.o> <retail.o>

A no-op exits 1, which post_step skips; a partial edit is impossible because objcopy either
renames the derived pairs or fails.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print(__doc__)
        return 2
    cand, retail = Path(argv[0]), Path(argv[1])
    if not cand.is_file() or not retail.is_file():
        print(f"w_extab_rename_adopt: missing object ({cand} / {retail})")
        return 2

    from install_units import derive_extab_pairs  # noqa: PLC0415
    from w_sym_size_fix import symbols  # noqa: PLC0415

    pairs = derive_extab_pairs(cand, retail)
    if not pairs:
        print("w_extab_rename_adopt: no retail-derived extab label pair")
        return 1
    have = {s["name"] for s in symbols(cand)}
    applicable = [p for p in pairs if p.partition("=")[0] in have]
    if not applicable:
        print("w_extab_rename_adopt: no derived label is present in the candidate")
        return 1

    import extab_rename  # noqa: PLC0415 - does the objcopy + mwcomment.resync pair itself
    return extab_rename.main([str(cand), *applicable])


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
