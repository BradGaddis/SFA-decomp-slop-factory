#!/usr/bin/env python3
"""Make a fixer's silent refusal visible (defect #1148).

Five scheduling/ordering fixers (w_sched_swap, w_sched_move, w_word_move_fix,
w_order_adopt, w_block_place) can exit 1 having printed NOTHING. A lane cannot then tell
"the trigger was absent" from "a site matched and the swap did not help" - and the
canonical chain's post_step wrapper only sees the same empty string.

Use it as the last lines of such a tool:

    if __name__ == "__main__":
        sys.exit(run_quiet(main, "w_sched_swap", sys.argv[1:]))

It forwards the tool's own output unchanged and, when a non-zero exit produced no output at
all, appends one line naming the tool and the exit code. A caller that parses stdout is
unaffected: the added line goes to stderr.
"""
from __future__ import annotations

import contextlib
import io
import sys


def run_quiet(main, tool: str, argv: list[str]) -> int:
    out, err = io.StringIO(), io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
        rc = main(argv)
    caught_out, caught_err = out.getvalue(), err.getvalue()
    if caught_out:
        sys.stdout.write(caught_out)
    if caught_err:
        sys.stderr.write(caught_err)
    if rc and not (caught_out.strip() or caught_err.strip()):
        print(f"{tool}: no change (no site matched; exit {rc})", file=sys.stderr)
    return rc
