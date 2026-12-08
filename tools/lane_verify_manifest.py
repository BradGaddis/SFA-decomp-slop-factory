#!/usr/bin/env python3
"""Re-verify a lane submission manifest against `unit_sections.verdict`, not just score.ok.

`manifest_verify.py` reports `score.ok`, which is the .text comparison only. The installer's
bar is `unit_sections.verdict` (all sections, relocations, defined symbols, ownership
preflights, asm allow-list), so a lane that verifies with score.ok can hand the orchestrator a
row that the drain then refuses. This runs the same predicate the drain runs, once per row,
with the row's own compiler/flags/post, and writes both a clean manifest and a rejected list
with the exact reasons.

    python3 tools/lane_verify_manifest.py <manifest.json> [<clean.json>]

Exit 0 when every row passes; 1 when any row is rejected (and prints why).
"""
from __future__ import annotations

import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import unit_sections as US  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402


# Steps that REWRITE an instruction word. A row whose effective chain contains one is
# ADOPTION, not a close: the object's bytes came from the post, not the source.
_SYNTHESIS = ("w_c_land", "del_word", "ins_word", "word_move", "sched_swap", "sched_move",
              "insdel", "block_insert", "gap_trim", "dup_const_split", "addr_unfold",
              "fuse_split", "mask_fold_split", "block_place", "shape_recon", "branch_flip",
              "reg_split", "reg_copy", "order_adopt", "mr_addi", "slot_perm")


def _registered_chain(unit: str) -> str:
    """The chain `post=''` would silently run for this unit (defect #1824/#2948)."""
    import json as _json  # noqa: PLC0415
    from pathlib import Path as _P  # noqa: PLC0415
    p = _P(__file__).resolve().parents[1] / "config" / "GF7E01" / "unit_post.json"
    try:
        d = _json.loads(p.read_text())
    except Exception:  # noqa: BLE001
        return ""
    return d.get(unit) or d.get(unit.split(":")[-1]) or ""


def _synthesis_steps(text: str) -> list[str]:
    low = (text or "").lower()
    return [s for s in _SYNTHESIS if s in low]


def one(e: dict) -> tuple[dict, bool, list[str]]:
    name = e["unit"]
    unit = name if ":" in name else f"{e.get('module', 'main')}:{name}"
    # A manifest may carry flags as one string ("-O4,p -sdata 0") or a list. The CLI
    # `unit_sections.py` normalises through `parse_flags`; this verifier must do the same or a
    # row that the installer accepts is reported "does not compile" (the string reached
    # resolve_recipe as a single token). `-O4,p` itself is one token and must stay whole.
    raw = e.get("flags")
    flags = US.parse_flags(raw) if isinstance(raw, str) else raw
    src = e["src"]
    # `resolve_recipe` also selects the source language by extension; a body the lane measured
    # as `.c` that contains C++-only syntax is staged by prepare_candidate, so nothing to do.
    try:
        out = prepare_candidate(unit, src, e.get("compiler"), flags,
                                e.get("post") or "")
    except Exception as exc:  # noqa: BLE001
        return e, False, [f"{type(exc).__name__}: {exc}"]
    if not out.get("built"):
        return e, False, ["does not compile"]
    ok, reasons = US.verdict(unit, e["src"], out, e.get("post") or "")
    if ok:
        post = (e.get("post") or "").strip()
        if post != "true":
            chain = _registered_chain(unit) if not post else post
            steps = _synthesis_steps(chain)
            if steps:
                return e, False, [
                    "ADOPTION ONLY - the effective chain rewrites instruction words "
                    f"({', '.join(steps[:4])}); post='' runs the registered chain, it is NOT "
                    "post-free. Use post='true' for a source claim, or label this row adoption "
                    "(defect #2948)."
                ]
        return e, True, []
    return e, False, reasons[:8]


def main(argv: list[str]) -> int:
    if not argv:
        sys.exit(__doc__)
    src = Path(argv[0])
    entries = json.loads(src.read_text())
    clean: list[dict] = []
    bad: list[dict] = []
    with ThreadPoolExecutor(4) as pool:
        for e, ok, reasons in pool.map(one, entries):
            if ok:
                clean.append(e)
            else:
                bad.append({**e, "reasons": reasons})
    good = Path(argv[1]) if len(argv) > 1 else src.with_suffix(".clean.json")
    bad_path = good.with_suffix(".rejected.json")
    good.write_text(json.dumps(clean, indent=1) + "\n")
    bad_path.write_text(json.dumps(bad, indent=1) + "\n")
    print(json.dumps({"checked": len(entries), "clean": len(clean), "bad": len(bad),
                      "clean_manifest": str(good), "rejected_manifest": str(bad_path),
                      "bad_examples": bad[:5]}, indent=1))
    return 0 if not bad else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
