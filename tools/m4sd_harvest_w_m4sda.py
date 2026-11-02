#!/usr/bin/env python3
"""Re-score the m4 population with the addressing mode the module was ACTUALLY built
with: `-sdata 0 -sdata2 0` (small data disabled), paired against the default.

Measured by `m4sd_survey_w_m4sda.py`: of the 771 m4 code units, 476 carry relocations
and every one of them has ZERO `R_PPC_SDA21`; 375 carry `ADDR16_HA/LO` pairs instead.
So the default matrix this project has always used is the wrong arm for the whole
module, and a body can score 92/111 instructions on the right arm and 108/111 on the
wrong one purely from 14 SDA21 relocations retail never had.

This is prior_harvest with an m4-specific recipe matrix. Both arms are measured for
every candidate, so the delta is attributable from `wide_score` alone:

    default arm : -O4,p | -O3,p | -opt nopeephole | -opt nocse
    sd0 arm     : the same four with `-sdata 0 -sdata2 0`

Compiler list is m4's own: 456 of 466 installed m4 code units are GC/1.3 (from
config/GF7E01/unit_mw.json), and 164 of them need `-Cpp_exceptions off` because they
are `.cp` and their retail object owns no `.extab`.

    python3 tools/m4sd_harvest_w_m4sda.py --reach /var/tmp/w_m4sda/reach.json \\
        --db /var/tmp/w_m4sda/m4.db --out /var/tmp/w_m4sda/obj --jobs 10 --max-src 24
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import prior_harvest as P  # noqa: E402

SD0 = ["-sdata", "0", "-sdata2", "0"]
OFF = ["-Cpp_exceptions", "off"]

# Default arm (what every earlier m4 sweep measured) -- kept so the delta exists.
P.FLAGSETS = [
    ["-O4,p"],
    ["-O4,p", "-Cpp_exceptions", "off"],
    ["-O3,p"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-opt", "nocse"],
    ["-O4,p", "-sdata", "0"],            # addressable middle ground some TUs used
]
# sd0 arm: the arm the retail relocations demand.
P.WIDE_FLAGSETS = [
    ["-O4,p"] + SD0,
    ["-O4,p"] + SD0 + OFF,
    ["-O3,p"] + SD0,
    ["-O4,p", "-opt", "nopeephole"] + SD0,
    ["-O4,p", "-opt", "nocse"] + SD0,
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0", "-sdata", "0"],
    ["-O4,p", "-opt", "nopropagation"] + SD0,
]

# Pass 2 fills the recipes the first matrix cannot express. The install's own census
# (config/GF7E01/unit_flags.json, 466 matched m4 code units) is: -O4,p 229;
# -O4,p -Cpp_exceptions off 164; -O4,p -Cpp_exceptions off -sdata 0 40; -sdata 0
# -sdata2 0 8; -opt nocse 1. `-sdata 0` without `-sdata2 0` is used by 40 units and
# the first pass never paired it with `-Cpp_exceptions off`, which every one of those
# 40 also needs.
if os.environ.get("M4SD_PASS") == "2":
    P.WIDE_FLAGSETS = [
        ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0"],
        ["-O4,p", "-sdata", "0"],
        ["-O3,p", "-Cpp_exceptions", "off", "-sdata", "0"],
        ["-O3,p", "-sdata", "0"],
        ["-O4,p", "-opt", "nopeephole", "-sdata", "0"],
        ["-O4,p", "-opt", "nocse", "-sdata", "0"],
        ["-O2,p", "-sdata", "0"],
        ["-O4,p", "-opt", "nopeephole", "-Cpp_exceptions", "off"],
    ]
    P.FLAGSETS = []

# m4 is GC/1.3 by 97.9% of installed units; the rest of the list is the tail the
# install itself recorded, not a guess.
M4_COMPILERS = ["GC/1.3", "GC/1.3.2", "GC/1.2.5n", "GC/2.6", "GC/3.0a3", "GC/1.0"]

if __name__ == "__main__":
    argv = sys.argv[1:]
    if "--compilers" not in argv:
        argv += ["--compilers", *M4_COMPILERS]
    if "--widen" not in argv:
        argv.append("--widen")
    if "--probe-compilers" not in argv:
        argv += ["--probe-compilers", "GC/1.3", "GC/1.2.5n", "GC/2.6"]
    sys.exit(P.main(argv))
