#!/bin/sh
# wibo with a private temp directory per invocation, and a ceiling on its runtime.
#
# wibo's GetTempFileNameA collides when concurrent processes share one TMPDIR. The
# compile path was already given a per-worker TMPDIR for exactly this reason; the
# LINK path was not, and it wedged the gate: four concurrent mwldeppc links were
# measured at 15-62 minutes for a ~1-minute step with main.dol never rewritten, so
# a wave that only wanted to read the gate waited behind orphaned linkers.
#
# Every invocation now gets its own directory. The real wibo is still the pinned
# artefact under build/tools/bin, so the toolchain contract is unchanged; only the
# temp namespace differs.
#
# The ceiling is the second half of the same lesson. A wedged Metrowerks tool does not
# fail, it spins at 100% CPU with a 0-byte output for as long as it is left, and every
# lane that waits for the gate waits with it. A healthy step is 1-10 s (a whole-image
# link under three concurrent spinners was measured at 135 s), so a run past
# A whole-image link of ~4,900 objects takes 5-15 minutes on this host and longer when
# another process holds the memory, so the default ceiling is 1800 s: at 600 s a healthy
# link was being killed and reported as a wedge, which reddened the gate twice.
# SFA_WIBO_TIMEOUT (default 1800 s) is a wedge, and the useful thing to do is say so at
# the step that caused it: ninja then reports FAILED with the object's name and the
# next check is `tools/comment_fix.py --check <obj>`.
#
# `exec` is not used: it would drop the cleanup trap and leak one temp directory per
# invocation.
set -e
here=$(cd "$(dirname "$0")" && pwd)
real="${SFA_WIBO_REAL:-$here/../build/tools/bin/wibo}"
if [ ! -x "$real" ]; then
    echo "wibo_private: no wibo at $real" >&2
    exit 127
fi
limit="${SFA_WIBO_TIMEOUT:-1800}"
base="${TMPDIR:-/tmp}"
tmp="$base/wibo.$$.$(date +%s%N)"
mkdir -p "$tmp" || exit 1
trap 'rm -rf "$tmp"' EXIT INT TERM HUP
rc=0
TMPDIR="$tmp" timeout "$limit" "$real" "$@" || rc=$?
if [ "$rc" = 124 ]; then
    echo "wibo_private: killed after ${limit}s: $1 $2 $3 has wedged" >&2
    echo "wibo_private: check its object with 'python3 tools/comment_fix.py --check <obj>'" >&2
fi
exit "$rc"
