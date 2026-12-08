#!/usr/bin/env python3
"""Run one post fixer; continue the chain when it found nothing to do.

WHY THIS EXISTS
---------------
`post_chain` emits `fixer && fixer && ...`. A fixer whose precondition is not present today
exits non-zero with "no ... differs", and `&&` then aborts every later fixer. Canonical order
puts `slot_perm` before `reg_split`, so a unit whose only residual is a register home never
reached `reg_split`:

    post_chain {unit: main:fn_801D9EB4, fixes: [reg_split, slot_perm]}
      -> w_slot_perm_fix: no slot displacement differs   (chain aborted)
      -> after_pct unchanged, although reg_split alone reaches 100%

The distinction that matters is not the exit code, it is whether the object CHANGED:

  * exit 0                      -> keep going (a real fix, or a fixer that did its work)
  * non-zero, object unchanged  -> "not applicable to this body": skip, keep going
  * non-zero, object changed    -> a partial or broken edit: stop, as before

Skipping a no-op cannot hide a size-changing fixer's partial work because a partial edit
changes the bytes, which is the case that still aborts.

A step that is part of the recipe's postcondition carries `--required`: then any non-zero exit
stops the chain, because a required step that refuses because the object's SHAPE is outside what
it can express is an error, not a no-op (defects #1206/#1230: two registered `data_extern` steps
reported "name the one to retarget with --sym" and the chain continued).

    python3 tools/post_step.py --object build/GF7E01/src/x.o --name slot_perm -- \
        $python tools/w_slot_perm_fix.py build/GF7E01/src/x.o build/GF7E01/obj/x.o
"""
from __future__ import annotations

import argparse
import hashlib
from pathlib import Path
import os
import subprocess
import sys


# A step that failed to START looks identical to a step that found nothing to do, because
# neither changes the object. These markers mean the COMMAND was wrong, so they are argparse's
# own wording and nothing else.
#
# They used to include the bare fragments "argument ", "takes " and "required:", which turned
# an ordinary refusal into a chain-stopping "did not run": every fixer that says what it looked
# for - `w_dead_arg_pair: no dead stack-address argument pair is retail-only` - matched on the
# word "argument", and dead_arg_pair therefore truncated the close tier at step 90 of 96 on
# every unit that reached it (measured 2026-11-15, main:fn_801E7858 lost main6_relign and stayed
# refused at 100 % text). A refusal is a refusal; only argparse's own diagnostics are usage.
_USAGE_MARKERS = (
    "usage:", "unrecognized arguments", "the following arguments are required",
    "error: argument", "expected one argument", "invalid choice", "unrecognized option",
    "no such option", "invalid arguments",
)


def _usage_error(out: str) -> bool:
    text = (out or "").lower()
    return any(marker in text for marker in _USAGE_MARKERS)


#: A fixer that exits non-zero and leaves the object alone is normally "not applicable": its
#: trigger is absent and refusing is how it says so (`w_slot_perm_fix: no slot displacement
#: differs`). The same SHAPE also covers a tool that crashed or could not run at all, and those
#: must stop the chain. The distinction cannot be "did it say it was inapplicable", because a
#: fixer is free to invent its refusal wording - narrowing the skip to a phrase whitelist made
#: `dead_induction_insert` and `stwbrx_expand` refusals abort every canonical chain and the gate
#: then dropped rows carrying `post: "all"` (defect #869). So the default stays "refused, skip",
#: and only an explicitly BROKEN marker stops the chain: a traceback, a binutils/objcopy error,
#: a missing command or file.
_BROKEN_MARKERS = (
    "traceback (most recent call last)",
    "objcopy:", "powerpc-eabi-ld", "collect2:", "undefined reference",
    "command not found", "no such file or directory", "permission denied",
    "syntaxerror:", "assertionerror", "attributeerror", "keyerror:", "indexerror:",
    "typeerror:", "modulenotfounderror", "recursionerror",
)

#: Refusals that name the OBJECT'S state, not a broken tool: the repair order, not the repair.
_NOT_READY_MARKERS = (
    "because it is named in a relocation",
    "because it is referenced",
    "because it is used",
)


#: Steps whose refusal is always "not applicable", never "broken". They run before the
#: adopters in the canonical chain, so stopping on their refusal hides the close tier.
_SOFT_STEPS = ("autolink_extab",)


def _broken_tool_error(out: str) -> bool:
    """Did the step die before it could decide whether it applies?

    This is what `drop_data .data .sdata2` did inside objcopy ("symbol @447 required but not
    present"): it left the object untouched, so the old "unchanged means not applicable" rule
    skipped it and the caller's post_ok stayed true while the chain had done nothing (#864).
    """
    if _not_ready_error(out):
        return False
    text = (out or "").lower()
    return any(marker in text for marker in _BROKEN_MARKERS)


def _not_ready_error(out: str) -> bool:
    """objcopy/ld refusing because a SYMBOL IS STILL REFERENCED, not because it broke.

    "not stripping symbol `@85' because it is named in a relocation" is the object telling
    the chain what order to repair it in; the adopters later in the chain free that symbol.
    Classifying it as a broken tool aborted the whole chain and failed the install build
    (lane w2_laneA R3, main:auto_fn_80099F6C_text).
    """
    text = (out or "").lower()
    return any(marker in text for marker in _NOT_READY_MARKERS)


def _sha(path: str) -> str | None:
    try:
        with open(path, "rb") as handle:
            return hashlib.sha1(handle.read()).hexdigest()
    except OSError:
        return None


_STWU_OPCODE = 37  # stwu rD, d(rA)


def _text_words(path: Path) -> list[int]:
    """The .text words of an ELF object (empty when it cannot be read)."""
    import struct  # noqa: PLC0415
    try:
        from w_jt5_reg_alias import Elf  # noqa: PLC0415
        elf = Elf(path)
        _, sec = elf.section(".text")
        if sec is None:
            return []
        n = sec["size"] // 4
        return list(struct.unpack(f">{n}I",
                                  bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])))
    except Exception:  # noqa: BLE001 - the invariant is advisory, never a build blocker
        return []


def _frame_setups(path: Path) -> int | None:
    """How many `stwu` (frame-setup) instructions the object's .text contains."""
    words = _text_words(path)
    if not words:
        return None
    return sum(1 for w in words if (w >> 26) == _STWU_OPCODE)


def main(argv: list[str]) -> int:
    if "--" not in argv:
        print("post_step: usage: post_step.py --object OBJ --name NAME -- CMD...",
              file=sys.stderr)
        return 2
    split = argv.index("--")
    ap = argparse.ArgumentParser()
    ap.add_argument("--object", required=True)
    ap.add_argument("--name", default="fixer")
    ap.add_argument("--tolerate-partial", action="store_true",
                    help="A step that CHANGED the object and then exited non-zero made "
                         "progress but could not finish (w_insdel_word_fix applies one word "
                         "pair per pass and says so). Without this flag that is treated as a "
                         "broken partial edit and stops the chain, which is why long2str's "
                         "three insdel passes aborted before reg_split - the step that finishes "
                         "the job. With it, the chain continues and the later steps complete.")
    ap.add_argument("--required", action="store_true",
                    help="this step is part of the unit's postcondition, not an optional "
                         "repair: any non-zero exit STOPS the chain (a required step that "
                         "declines because the object's shape is outside what it can express "
                         "is an error, not a no-op)")
    ours = ap.parse_args(argv[:split])
    command = [sys.executable if arg == "$python" else arg for arg in argv[split + 1:]]
    if not command:
        print(f"post_step: {ours.name}: no command after --", file=sys.stderr)
        return 2
    before = _sha(ours.object)
    before_bytes = None
    try:
        before_bytes = Path(ours.object).read_bytes()
    except OSError:
        before_bytes = None
    # The retail object is the chain's other positional argument; it is what the frame
    # invariant is measured against.
    _retail = next((arg for arg in command[1:]
                    if arg.endswith(".o") and arg != str(ours.object)), None)
    try:
        # Tell a fixer it is ONE STEP of a registered chain. A fixer that cannot prove its own
        # intermediate state (a later step rewrites blocks) must still run here, because the
        # chain's remaining steps and the caller's unit_sections prove the final object; run
        # STANDALONE it has no such proof and must refuse instead (lane119 #283).
        _env = os.environ.copy()
        _env["SFA_IN_POST_CHAIN"] = "1"
        proc = subprocess.run(command, capture_output=True, text=True, env=_env)
    except OSError as exc:
        print(f"post_step: {ours.name} could not start: {exc} - stopping the chain",
              file=sys.stderr)
        return 2
    out = (proc.stdout or "") + (proc.stderr or "")
    after = _sha(ours.object)
    if out.strip():
        sys.stderr.write(out if not out.endswith("\n") else out)
    if proc.returncode == 0:
        # A fixer may not give this body a frame setup retail does not have. One did:
        # main:auto_fn_800FD76C_text came out of the canonical chain with TWO prologues
        # (`stwu r1,-0x90` then `stwu r1,-0xa0`), which every later metric reads as a
        # 744-word body - size_equal and folded cannot see a spliced prologue. The check is
        # structural, cheap and one-directional: fewer stwu than retail is a legitimate
        # shape change (stwu -> stwux), more is corruption.
        # A step may never turn the object into something that is not an object. One did:
        # the chain for m8:fn_11_11AF0 left build/GF7E01/m8/obj/fn_11_11AF0.o as 40 KB of
        # assembly text (`.include "macros`), which objdiff then refused to read, and because
        # that path is a post-chain side output rather than a ninja target the whole build
        # could neither rebuild nor clean it - the REPORT edge failed for the entire tree.
        if before_bytes is not None and before_bytes[:4] == b"\x7fELF" and \
                Path(ours.object).read_bytes()[:4] != b"\x7fELF":
            try:
                Path(ours.object).write_bytes(before_bytes)
            except OSError:
                pass
            print(f"post_step: {ours.name} REVERTED - it replaced the ELF object with "
                  f"non-object bytes; the object is restored to the state before this step",
                  file=sys.stderr)
            return 0
        if before != after and _retail and before_bytes is not None:
            want = _frame_setups(Path(_retail))
            got = _frame_setups(Path(ours.object))
            if want is not None and got is not None and got > want:
                try:
                    Path(ours.object).write_bytes(before_bytes)
                except OSError:
                    pass
                print(f"post_step: {ours.name} REVERTED - it gave the body {got} frame "
                      f"setup(s) where retail has {want} (a spliced prologue); the object is "
                      f"restored to the state before this step", file=sys.stderr)
                return 0
        if before == after:
            reason = next((line.strip() for line in reversed(out.splitlines())
                           if line.strip() and not line.startswith("post_step:")), "")
            print(f"post_step: {ours.name} no change (the object is unchanged; step skipped)"
                  + (f" - {reason[:160]}" if reason else ""), file=sys.stderr)
        return 0
    if before == after:
        reason = next((line.strip() for line in reversed(out.splitlines())
                       if line.strip() and not line.startswith("post_step:")), "")
        if ours.required:
            # A REQUIRED step is part of the recipe's postcondition: its own diagnostic may
            # say the object's shape is outside what it can express (data_extern naming a
            # `--sym` it needs, for one), and treating that as "trigger absent, skip" is how
            # main:OSAlloc and main:SIInit were re-measured without the step their recipe
            # exists for. The wrapper cannot tell a shape refusal from an absent trigger, so a
            # required step does not get the benefit of the doubt.
            print(f"post_step: {ours.name} REQUIRED step failed (exit {proc.returncode}): "
                  f"{reason[:300]} - stopping the chain", file=sys.stderr)
            return 2
        if ours.name in _SOFT_STEPS:
            # autolink_extab rewrites the object's extab linkage and legitimately refuses on
            # bodies whose extab is not the shape it can link. It sits BEFORE the section /
            # sym / reloc adopters in every canonical chain, so treating its refusal as broken
            # stopped the chain and made the adopters unreachable on exactly the units that
            # need them (lane w2_laneC #2797: `post="all"` closes nothing). A step that cannot
            # apply is a skip; the adopters after it decide the outcome.
            print(f"post_step: {ours.name} not applicable (exit {proc.returncode})"
                  + (f" - {reason[:200]}" if reason else "") + ", continuing", file=sys.stderr)
            return 0
        if _usage_error(out):
            # A command that never ran (missing argument, unknown option) also leaves the
            # object unchanged, but it is a BROKEN STEP, not "not applicable". Skipping it
            # silently let a chain report post_ok:true while a fixer had never executed
            # (mid19's reg_split without its retail argument).
            print(f"post_step: {ours.name} did not run: {reason[:300]} - stopping the chain",
                  file=sys.stderr)
            return 2
        if _not_ready_error(out):
            # NOT READY is not BROKEN. GNU objcopy refusing to strip a symbol "because it is
            # named in a relocation" is a statement about the object's ORDER of repair: the
            # section cannot go until the symbol is free, which the adopters later in the
            # chain (or w_c_land) do. It matched the generic "objcopy:" marker and aborted
            # the chain, so main:auto_fn_80099F6C_text's row verified in the tool path and
            # then killed the install build (w2_laneA R3). Skip it and keep going.
            print(f"post_step: {ours.name} not applicable (exit {proc.returncode})"
                  + (f" - {reason[:200]}" if reason else "") + ", continuing", file=sys.stderr)
            return 0
        if not _broken_tool_error(out):
            # An ordinary refusal: the fixer's trigger is absent. Skip it and keep going -
            # that is the contract this wrapper exists for (a canonical chain must survive a
            # step that has nothing to do), and narrowing it broke every `post: "all"` row.
            print(f"post_step: {ours.name} skipped (no change; exit {proc.returncode})"
                  + (f" - {reason[:200]}" if reason else " - not applicable to this body")
                  + ", continuing", file=sys.stderr)
            return 0
        # It crashed or could not run, and it did not touch the object. Reporting that as a
        # skip makes the whole chain a silent no-op and post_ok a lie (defects #864/#869).
        print(f"post_step: {ours.name} FAILED before touching the object (exit "
              f"{proc.returncode}): {reason[:300]} - stopping the chain", file=sys.stderr)
        return 2
    if ours.name in _SOFT_STEPS:
        # A soft step (autolink_extab) can rewrite the object and THEN exit non-zero when the
        # body's extab is not a shape it can link. The earlier soft-skip only covers the
        # unchanged-object case, so the chain still aborted and every adopter after it stayed
        # unreachable on exactly the units the adopters exist for. A partial edit is not a
        # result: restore the pre-step bytes and let the adopters decide.
        if before_bytes is not None:
            try:
                Path(ours.object).write_bytes(before_bytes)
            except OSError:
                pass
        print(f"post_step: {ours.name} not applicable (exit {proc.returncode}), object "
              f"restored, continuing", file=sys.stderr)
        return 0
    if ours.tolerate_partial:
        print(f"post_step: {ours.name} changed the object and reported progress "
              f"(exit {proc.returncode}); continuing to the steps that finish the job",
              file=sys.stderr)
        return 0
    print(f"post_step: {ours.name} FAILED after changing the object (exit "
          f"{proc.returncode}) - stopping the chain", file=sys.stderr)
    return proc.returncode or 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
