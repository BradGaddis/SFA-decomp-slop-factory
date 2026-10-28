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
    for name in ("results.json", "MANIFEST.json", "finals.json", "results_jt4.json", "results_final.json"):
        p = base / name
        if not p.is_file():
            continue
        try:
            data = json.loads(p.read_text())
        except json.JSONDecodeError:
            continue
        if isinstance(data, dict) and "units" in data and isinstance(data["units"], list):
            data = data["units"]
        items = data.items() if isinstance(data, dict) else [(e.get("unit"), e) for e in data]
        for unit, info in items:
            if not unit or not isinstance(info, dict):
                continue
            if info.get("pct") == 100.0 or info.get("pct") == 100:
                out.setdefault(unit, info)
    return out


VALUED = {"-opt", "-schedule", "-sdata", "-use_lmw_stmw", "-use_lm_stmw", "-i"}


def clean_flags(raw) -> list[str]:
    """Keep only flags that differ from cflags_base, dropping dangling options."""
    toks = raw.split() if isinstance(raw, str) else [str(t) for t in (raw or [])]
    keep: list[str] = []
    i = 0
    while i < len(toks):
        t = toks[i]
        if t in VALUED:
            if i + 1 < len(toks):
                val = toks[i + 1]
                i += 2
                if (t, val) in {("-opt", "on"), ("-schedule", "on"), ("-use_lmw_stmw", "on")}:
                    continue
                keep += [t, val]
                continue
            i += 1
            continue
        if t in {"-O0", "-O1,p", "-O2,p", "-O3,p", "-O4,s"}:
            keep.append(t)
        i += 1
    return keep


def apply_config(meta: dict[str, dict]) -> None:
    mw_path = ROOT / "config" / "GF7E01" / "unit_mw.json"
    fl_path = ROOT / "config" / "GF7E01" / "unit_flags.json"
    mw = json.loads(mw_path.read_text())
    fl = json.loads(fl_path.read_text())
    for unit, info in meta.items():
        comp = info.get("compiler")
        if isinstance(comp, str) and comp.startswith("GC/") and comp != "GC/2.6":
            mw[unit] = comp
        flags = clean_flags(info.get("flags"))
        if flags:
            fl[unit] = flags
    mw_path.write_text(json.dumps(mw, indent=1, sort_keys=True) + "\n")
    fl_path.write_text(json.dumps(fl, indent=1, sort_keys=True) + "\n")
    print(f"config: {len(meta)} units updated")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--stage", default="build/scratch/stage")
    ap.add_argument("--waves", nargs="+", required=True)
    ap.add_argument("--tmp", default="/tmp/opencode")
    ap.add_argument("--apply-config", action="store_true",
                    help="write per-unit mw_version / extra cflags for the staged units")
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
    if args.apply_config:
        apply_config(meta)
    print(f"staged {copied} units from {len(args.waves)} waves into {stage}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
