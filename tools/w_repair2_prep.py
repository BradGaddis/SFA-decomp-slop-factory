#!/usr/bin/env python3
"""w_repair2: prepare one candidate and keep its object where you can inspect it.

`prepare_candidate` builds into a throw-away temp dir, which is fine for scoring and
useless for repair: every section fix is derived from the object's own section table,
relocations and symbol table. This wrapper compiles + runs the whole post chain with
TMPDIR pinned to the wave's tree and copies the resulting object and retail object to
/var/tmp/w_repair2/cands/<stem>.o and <stem>.retail.o.

    python3 tools/w_repair2_prep.py <module:unit> <src> [--compiler C] [--flags ...]
                                    [--post "..."] [--force]
"""
from __future__ import annotations

import argparse
import os
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WORK = Path("/var/tmp/w_repair2")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", nargs="*", default=None)
    ap.add_argument("--post", default="")
    ap.add_argument("--force", action="store_true")
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    out_obj = WORK / "cands" / f"{stem}.o"
    if out_obj.is_file() and not a.force:
        print(f"{out_obj} exists; --force to rebuild")
        return 0
    os.environ["MWCC_TMP"] = str(WORK / "tmp")
    os.environ["TMPDIR"] = str(WORK / "lanes")
    (WORK / "lanes").mkdir(parents=True, exist_ok=True)
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = prepare_candidate(a.unit, a.src, a.compiler, a.flags, a.post)
    if not out.get("built"):
        print(f"compile failed:\n{(out.get('error') or '')[-2000:]}")
        return 1
    (WORK / "cands").mkdir(parents=True, exist_ok=True)
    shutil.copyfile(out["obj"], out_obj)
    shutil.copyfile(out["retail"], WORK / "cands" / f"{stem}.retail.o")
    score = out["score"]
    print(f"{a.unit}: pct={score.get('pct')} reloc_equal={score.get('reloc_equal')} "
          f"extra={score.get('extra_sections')}")
    print(f"obj={out_obj}")
    print(f"retail={WORK / 'cands' / (stem + '.retail.o')}")
    print(f"compiler={out.get('compiler')} flags={out.get('flags')} post={out.get('post')}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
