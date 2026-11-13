#!/bin/bash
# try3.sh <src.c> <retail.s>
cd /var/home/brad/Projects/starfox-decomp-v5
SRC="$1"; RET="$2"
B=$(basename "$SRC" .c)
./scratch/tmp/cc2.sh "$SRC" "scratch/tmp/$B" >/dev/null 2>&1
[ -f "scratch/tmp/$B.o" ] || { echo "COMPILE FAIL"; exit 1; }
python3 scratch/tmp/normdiff.py "scratch/tmp/$B.s" "$RET"
