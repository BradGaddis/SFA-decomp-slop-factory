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

    python3 tools/post_step.py --object build/GF7E01/src/x.o --name slot_perm -- \
        $python tools/w_slot_perm_fix.py build/GF7E01/src/x.o build/GF7E01/obj/x.o
"""
from __future__ import annotations

import argparse
import hashlib
import os
import subprocess
import sys


# A step that failed to START looks identical to a step that found nothing to do, because
# neither changes the object. These markers mean the command itself was wrong.
_USAGE_MARKERS = (
    "usage:", "unrecognized arguments", "the following arguments are required",
    "unknown option", "invalid arguments", "error: argument", "expected one argument",
    "no such option", "missing required", "takes ", "required:", "argument ",
)


def _usage_error(out: str) -> bool:
    text = (out or "").lower()
    return any(marker in text for marker in _USAGE_MARKERS)


#: A fixer that exits non-zero and left the object alone is usually "not applicable", but the
#: same shape also covers a tool that CRASHED before it could write. The difference is in what
#: it said, so the skip is only taken on an explicit not-applicable phrasing; anything else is
#: a broken step. Without this, `drop_data .data .sdata2` failing inside objcopy
#: ("symbol `@447' required but not present") was reported as "skipped (no change)" and the
#: caller's `post_ok` stayed true while the chain had done nothing (defect #864).
_SKIP_MARKERS = (
    "nothing to do", "nothing to redirect", "no change", "unchanged", "not applicable",
    "does not apply", "no-op", "already ", "skipped", "nothing to drop", "no ... differs",
    "no slot", "no multiply-defined", "no single-word", "no fixer", "no candidate",
)


def _not_applicable(out: str) -> bool:
    text = (out or "").lower()
    if any(marker in text for marker in _SKIP_MARKERS):
        return True
    # the dominant real shape is "no <something> differs|differs from retail|to do"
    import re as _re  # noqa: PLC0415
    return bool(_re.search(r"\bno\b[^\n]{0,80}\b(differ|found|match|to)\b", text))


def _sha(path: str) -> str | None:
    try:
        with open(path, "rb") as handle:
            return hashlib.sha1(handle.read()).hexdigest()
    except OSError:
        return None


def main(argv: list[str]) -> int:
    if "--" not in argv:
        print("post_step: usage: post_step.py --object OBJ --name NAME -- CMD...",
              file=sys.stderr)
        return 2
    split = argv.index("--")
    ap = argparse.ArgumentParser()
    ap.add_argument("--object", required=True)
    ap.add_argument("--name", default="fixer")
    ours = ap.parse_args(argv[:split])
    command = [sys.executable if arg == "$python" else arg for arg in argv[split + 1:]]
    if not command:
        print(f"post_step: {ours.name}: no command after --", file=sys.stderr)
        return 2
    before = _sha(ours.object)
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
        if before == after:
            reason = next((line.strip() for line in reversed(out.splitlines())
                           if line.strip() and not line.startswith("post_step:")), "")
            print(f"post_step: {ours.name} no change (the object is unchanged; step skipped)"
                  + (f" - {reason[:160]}" if reason else ""), file=sys.stderr)
        return 0
    if before == after:
        reason = next((line.strip() for line in reversed(out.splitlines())
                       if line.strip() and not line.startswith("post_step:")), "")
        if _usage_error(out):
            # A command that never ran (missing argument, unknown option) also leaves the
            # object unchanged, but it is a BROKEN STEP, not "not applicable". Skipping it
            # silently let a chain report post_ok:true while a fixer had never executed
            # (mid19's reg_split without its retail argument).
            print(f"post_step: {ours.name} did not run: {reason[:300]} - stopping the chain",
                  file=sys.stderr)
            return 2
        if not _not_applicable(out):
            # It exited non-zero, changed nothing, and did not say it was inapplicable - so it
            # failed before it could write. Reporting that as "skipped, continuing" makes the
            # whole chain a silent no-op and post_ok a lie (defect #864).
            print(f"post_step: {ours.name} FAILED before touching the object (exit "
                  f"{proc.returncode}): {reason[:300]} - stopping the chain", file=sys.stderr)
            return 2
        print(f"post_step: {ours.name} skipped (no change; exit {proc.returncode})"
              + (f" - {reason[:200]}" if reason else " - not applicable to this body")
              + ", continuing", file=sys.stderr)
        return 0
    print(f"post_step: {ours.name} FAILED after changing the object (exit "
          f"{proc.returncode}) - stopping the chain", file=sys.stderr)
    return proc.returncode or 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
