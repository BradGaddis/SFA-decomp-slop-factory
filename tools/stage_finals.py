#!/usr/bin/env python3
"""Collect the per-unit `final` sources produced by match waves into one staging dir.

Waves work in /tmp/opencode/rep<WAVE>/ and record `results.json` with
{unit, pct, promotable, compiler, flags}. This tool copies the best source for
every unit that scored 100 % into a staging directory that
`tools/promote_batch.py --add` can then validate against the link hashes.

    python3 tools/stage_finals.py --stage build/scratch/stage --waves repW1 repW2
"""
from __future__ import annotations

import argparse
import json
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
EXT = (".c", ".cp", ".cpp", ".final.c", ".final.cpp", ".final.cp")


def records(base: Path) -> dict[str, dict]:
    out: dict[str, dict] = {}
    for name in ("results.json", "MANIFEST.json", "finals.json"):
        p = base / name
        if not p.is_file():
            continue
        try:
            data = json.loads(p.read_text())
        except json.JSONDecodeError:
            continue
        items = data.items() if isinstance(data, dict) else [(e.get("unit"), e) for e in data]
        for unit, info in items:
            if not unit or not isinstance(info, dict):
                continue
            if info.get("pct") == 100.0 or info.get("pct") == 100:
                out.setdefault(unit, info)
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--stage", default="build/scratch/stage")
    ap.add_argument("--waves", nargs="+", required=True)
    ap.add_argument("--tmp", default="/tmp/opencode")
    args = ap.parse_args(argv)
    stage = ROOT / args.stage
    stage.mkdir(parents=True, exist_ok=True)
    meta: dict[str, dict] = {}
    copied = 0
    for wave in args.waves:
        base = Path(args.tmp) / wave
        if not base.is_dir():
            print(f"missing {base}")
            continue
        good = records(base)
        for unit, info in good.items():
            src = None
            for cand in sorted(base.rglob(f"{unit}*")):
                if cand.is_file() and cand.suffix in (".c", ".cpp", ".cp"):
                    src = cand
                    break
            if src is None:
                continue
            ext = ".cp" if src.suffix == ".cp" or src.name.endswith(".final.cpp") else ".c"
            dst = stage / f"{unit}{ext}"
            shutil.copyfile(src, dst)
            meta[unit] = {"wave": wave, "compiler": info.get("compiler"),
                          "flags": info.get("flags") or info.get("extra_flags") or []}
            copied += 1
    (stage / "meta.json").write_text(json.dumps(meta, indent=1, sort_keys=True) + "\n")
    print(f"staged {copied} units from {len(args.waves)} waves into {stage}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
