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
    proc = subprocess.run(command, capture_output=True, text=True, env=os.environ.copy())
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
        print(f"post_step: {ours.name} skipped (no change; exit {proc.returncode})"
              + (f" - {reason[:200]}" if reason else " - not applicable to this body")
              + ", continuing", file=sys.stderr)
        return 0
    print(f"post_step: {ours.name} FAILED after changing the object (exit "
          f"{proc.returncode}) - stopping the chain", file=sys.stderr)
    return proc.returncode or 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
