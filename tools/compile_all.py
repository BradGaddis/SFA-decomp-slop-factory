#!/usr/bin/env python3
"""Compile every source in the tree on its own, as a clean build would.

The hash gate proves the *linked image* is right, but it compares whatever artifacts already
exist: a source that no longer compiles still passes if its object was built before the breakage.
That is how a single reverted line (`extern void DSPAddTask(...)` disagreeing with the header)
sat unnoticed until an unrelated install forced a rebuild.

This compiles every source with the unit's registered compiler and flags into a scratch directory,
in parallel, and reports the ones that fail. It links nothing, touches nothing, and takes minutes.

    python3 tools/compile_all.py
    python3 tools/compile_all.py --module main --jobs 12
"""
from __future__ import annotations

import argparse
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

CONF = ROOT / "config" / "GF7E01"
OUT = ROOT / "build" / "scratch" / "compile_all"


def unit_flags() -> tuple[dict, dict]:
    def load(name):
        try:
            return json.loads((CONF / name).read_text())
        except Exception:
            return {}
    return load("unit_mw.json"), load("unit_flags.json")


def sources(module: str) -> list[tuple[str, Path]]:
    base = ROOT / "src" / "GF7E01"
    dirs = [(module, base / module)] if module != "main" else [
        (m.name, m) for m in sorted(base.iterdir()) if m.is_dir() and m.name not in ("sdk",)]
    if module == "main":
        dirs = [("main", base)] + dirs
    out = []
    for name, d in dirs:
        for f in sorted(d.glob("*.c")) + sorted(d.glob("*.cp")):
            if f.stem in ("types",):
                continue
            out.append((f"{name}:{f.stem}" if name != "main" else f.stem, f))
    return out


def check(item: tuple[str, Path], mw: dict, flags: dict) -> dict:
    key, path = item
    module, _, stem = key.rpartition(":")
    if not stem:
        module, stem = "main", key
    compiler = mw.get(key) or mw.get(stem) or "GC/2.6"
    opts = list(flags.get(key) or flags.get(stem) or ["-O4,p"])
    obj = OUT / f"{module}__{stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(path, obj, compiler, opts)
    if ok:
        obj.unlink(missing_ok=True)
        return {"unit": key, "ok": True}
    errs = [line.strip() for line in log.splitlines() if "Error:" in line or "error:" in line]
    return {"unit": key, "ok": False, "compiler": compiler, "flags": opts,
            "errors": errs[:6]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)
    mw, flags = unit_flags()
    work = sources(args.module) if args.module else sources("main")
    if args.module and args.module != "main":
        work = sources(args.module)
    if args.limit:
        work = work[: args.limit]
    print(f"compiling {len(work)} source(s)", file=sys.stderr)
    results = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = [pool.submit(check, w, mw, flags) for w in work]
        for f in futures:
            results.append(f.result())
    bad = [r for r in results if not r["ok"]]
    for r in bad:
        print(f"FAIL {r['unit']}  ({r.get('compiler')})  {' '.join(r.get('flags') or [])}")
        for e in r.get("errors", []):
            print(f"     {e}")
    print(json.dumps({"compiled": len(results), "failed": len(bad),
                      "failed_units": [r["unit"] for r in bad]}, indent=1))
    return 0 if not bad else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
