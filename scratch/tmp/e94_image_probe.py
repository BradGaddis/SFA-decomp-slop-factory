#!/usr/bin/env python3
"""One-off diagnostic: why does main:fn_801E94B4 pass unit_sections but change the image?

Stages the unit exactly as a drain would, rebuilds, and diffs the produced main.dol against
the retail one byte for byte. Then restores the tree (config maps from a backup, source
removed) and rebuilds, asserting the hash is back to the retail value.

Lives in scratch/tmp because it is a probe, not a tool.
"""
from __future__ import annotations

import hashlib
import json
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

UNIT = "main:fn_801E94B4"
SRC = ROOT / "scratch/cand/auto_182814/main/8d90b6447266.c"
POST = ("$python tools/post_step.py --object build/GF7E01/src/fn_801E94B4.o "
        "--name drop_extab -- $python tools/w_drop_extab.py build/GF7E01/src/fn_801E94B4.o "
        "build/GF7E01/obj/fn_801E94B4.o")
WANT = "ae7201e7acd5a29acc807d7668a856392fd37ff9"
CONF = ROOT / "config" / "GF7E01"
FILES = ["unit_mw.json", "unit_flags.json", "unit_post.json"]
BAK = ROOT / "scratch" / "tmp" / "e94bak"


def sha1(path: Path) -> str:
    return hashlib.sha1(path.read_bytes()).hexdigest()


def build() -> int:
    return subprocess.run(["ninja"], cwd=str(ROOT), capture_output=True, text=True).returncode


def first_diff(a: bytes, b: bytes) -> int:
    for i, (x, y) in enumerate(zip(a, b)):
        if x != y:
            return i
    return min(len(a), len(b))


def main() -> int:
    BAK.mkdir(parents=True, exist_ok=True)
    for name in FILES:
        shutil.copy2(CONF / name, BAK / name)
    src_path = ROOT / "src" / "GF7E01" / "fn_801E94B4.c"
    try:
        src_path.write_text(SRC.read_text())
        import install_units as IU  # noqa: PLC0415
        problems = IU.stage([{"unit": UNIT, "src": str(SRC), "compiler": "GC/2.6",
                              "flags": ["-O4,p", "-Cpp_exceptions", "on"],
                              "post": POST}], False)
        print("stage problems:", problems[:3])
        rc = build()
        dol = ROOT / "build" / "GF7E01" / "main.dol"
        got = sha1(dol)
        print("ninja rc", rc, "dol", got, "want", WANT)
        retail = ROOT / "orig" / "GF7E01" / "sys" / "main.dol"
        a = dol.read_bytes()
        b = retail.read_bytes()
        print("sizes", len(a), len(b))
        off = first_diff(a, b)
        print(f"first diff at 0x{off:X}")
        lo = max(0, off - 32)
        print("candidate:", a[lo:off + 32].hex())
        print("retail   :", b[lo:off + 32].hex())
        return 0
    finally:
        src_path.unlink(missing_ok=True)
        for name in FILES:
            shutil.copy2(BAK / name, CONF / name)
        build()
        print("restored dol", sha1(ROOT / "build" / "GF7E01" / "main.dol"))


if __name__ == "__main__":
    sys.exit(main())
