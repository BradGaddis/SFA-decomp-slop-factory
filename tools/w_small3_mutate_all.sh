#!/usr/bin/env bash
# w_small3: run shape_mutate over every unit this wave has a body for.
#
# The residual on these units is a compiler canonicalisation far more often than a wrong
# statement, and shape_mutate is the machine that tries the compositions a human loses the
# plot on. Home recipe is the one this wave actually measured the body under, so the beam
# starts from the right cell instead of GC/2.6.
set -u
cd "$(dirname "$0")/.." || exit 1
LIST=${1:-scratch/work/w_small3/mut/list.db}
OUT=scratch/work/w_small3/mut
export SFA_NO_CAND=1 SFA_NO_RECORD=1
mkdir -p "$OUT"
run_one() {
    IFS='|' read -r unit src comp flags <<<"$1"
    unit=$(echo "$unit" | xargs)
    src=$(echo "$src" | xargs)
    comp=$(echo "$comp" | xargs)
    flags=$(echo "$flags" | xargs)
    stem=$(echo "$unit" | tr ':' '_')
    home="$comp|$flags"
    python3 tools/shape_mutate.py --unit "$unit" --source "$src" \
        --home-recipe "$home" --rounds 2 --max-compiles 160 --jobs 2 \
        > "$OUT/$stem.log" 2>&1
    if grep -q "installable" "$OUT/$stem.log" 2>/dev/null; then
        echo "HIT $unit $home" >> "$OUT/hits.db"
        echo "HIT $unit"
    fi
}
export -f run_one
export OUT
tr '\n' '\0' < "$LIST" | xargs -0 -I{} -P 6 bash -c 'run_one "$@"' _ {}
echo "done"
