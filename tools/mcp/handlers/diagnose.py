#!/usr/bin/env python3
"""One implementation of per-word database recall, shared by every diff tool.

WHY THIS EXISTS
---------------
Four tools grew their own copy of "attach project history to this bad word":
`_resid` (residual_class), `region_diff`, `unit_diff` and `probe_body`'s `_word_guesses`.
They drifted: different caps (8 rows vs every row), different skip rules (none vs
register-only), different call sites to `_diagnose`, and only some of them labelled the
caveat. A lane could not tell whether an empty `guesses` meant "no history" or "this tool
does not ask".

This module is the single answer. `annotate(rows, ...)` attaches `guesses` to the rows that
deserve it, under one budget rule:

    budget = -1   legacy: annotate every displayed row (register-only rows skipped)
    budget =  0   no recall at all
    budget =  N   annotate the first N rows that are not register-only

Rows are annotated in the order the tool produced them (sequence-aligned, so they are real
residuals, not cascade tails). `register` is skipped because a colour difference is
`reg_split`'s job and has no history worth recalling per word.

The evidence is a RECALL of project history - wall atlas, phantom-argument audits,
saved-register pops, past attempts, findings, live lane claims - and is labelled as a guess.
"""
from __future__ import annotations

GUESS_CAVEAT = ("These diagnostics are database recalls (wall atlas, phantom-argument "
                "audits, saved-register pops, past attempts, findings). They are guesses, "
                "not proof: the unit may have moved on since they were recorded. Verify "
                "with unit_sections.")

SKIP_DEFAULT = ("register",)


def annotate(rows, module: str, unit: str, budget: int = -1,
             off_key: str = "off", class_key: str = "class",
             retail_key: str = "retail", cand_key: str = "candidate",
             skip: tuple[str, ...] = SKIP_DEFAULT, per_word: int = 2):
    """Attach `guesses` to the rows that carry a structural difference.

    Mutates and returns `rows` for chaining. Never raises: diagnostics are advisory and a
    broken row must not take the diff with it.
    """
    if not rows or budget == 0 or not module or not unit:
        return rows
    try:
        from handlers import prototyping as PT  # noqa: PLC0415 - avoids an import cycle
    except Exception:  # noqa: BLE001
        return rows
    picked = 0
    for row in rows:
        if budget > 0 and picked >= budget:
            break
        try:
            cls = row.get(class_key) or ""
            if cls in skip:
                continue
            off = row.get(off_key)
            if isinstance(off, str):
                off = int(off, 16)
            off = int(off or 0)
            row["guesses"] = PT._diagnose(module, unit, cls, off,
                                          row.get(retail_key) or "",
                                          row.get(cand_key) or "", limit=per_word,
                                          allow_general=(picked == 0))
            picked += 1
        except Exception:  # noqa: BLE001 - one bad row must not stop the rest
            continue
    return rows
