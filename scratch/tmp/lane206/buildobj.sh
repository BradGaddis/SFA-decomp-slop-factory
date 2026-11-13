#!/bin/bash
# usage: buildobj.sh <src> <outbase>
set -e
cd /var/home/brad/Projects/starfox-decomp-v5
src="$1"; out="$2"
python3 tools/cc_show.py --unit main:auto_03_8001DA20_text --keep-object "$src" >/dev/null 2>&1
base=$(basename "$src"); stem="${base%.*}"
d=$(ls -dt scratch/tmp/ccshow-* | head -1)
cp "$d/$stem.o" "$out"
