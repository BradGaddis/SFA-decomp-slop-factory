"""One gate for every tool that can rebuild the shared tree.

The image is linked from `src/`, so anything that stages a candidate and runs ninja rebuilds
the tree EVERYONE shares: two concurrent runs yield two different DOLs, half-built modules and
red baselines. Lanes were doing that through `unit_sections image=true`, `image_proof`,
`post_chain verify_image` and `verify` (lane105 #229, lane108 #233, lane106 #228).

Ownership: only the orchestrator builds. Build-triggering tools therefore require
`owner="orchestrator"`; every other caller is refused with a one-line reason and a pointer to
the object-level path. Lanes measure objects (`unit_sections` without image, `post_chain`
without verify_image); the orchestrator proves the image once, at install
(`land_manifest` -> `image_proof`).
"""
from __future__ import annotations

OWNER = "orchestrator"


def is_owner(owner: str | None) -> bool:
    return (owner or "").strip().lower() == OWNER


def refuse(tool: str, owner: str | None, lane: str | None = None) -> None:
    """Raise unless the caller is the build owner."""
    if is_owner(owner):
        return
    who = f"lane {lane}" if lane else "this caller"
    raise ValueError(
        f"{tool} rebuilds the shared tree and only the orchestrator may do that ({who} is not "
        f"the build owner). Verify OBJECT-level instead: unit_sections without image=true "
        f"checks .text, sections, relocations and the symbol table, which is everything the "
        f"install predicate needs from you. Put the unit in your manifest and the orchestrator "
        f"will prove the image at install."
    )


def lane_note(tool: str) -> str:
    return (f"{tool}: image proof not run - the shared tree is rebuilt only by the "
            f"orchestrator at install")
