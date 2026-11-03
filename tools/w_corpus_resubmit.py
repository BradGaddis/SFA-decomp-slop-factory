#!/usr/bin/env python3
"""Re-prove every submitted unit with `unit_sections` and pick the recipe that passes.

A manifest that carries the *resolved* flag list a lane used (`-nodefaults -proc gekko
...`) re-applies that whole list on top of the installer's own baseline, which
either duplicates options or contradicts them. The result is what the drain log
calls `Errors caused tool to abort` on units whose bodies are fine.

This walks a short ladder of *minimal* recipes and keeps the first one for which
`tools/unit_sections.py` prints `sections match` - the acceptance criterion, not a
proxy for it - then writes a manifest with only that recipe.

    python3 tools/w_corpus_resubmit.py --in /var/tmp/w_corpus/manifest_r2.json \
        --out /var/tmp/w_corpus/manifest_fix.json
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

RECIPES: list[tuple[str | None, list[str] | None]] = [
    (None, None),
    (None, ["-O4,p"]),
    ("GC/1.3", ["-O4,p"]),
    ("GC/1.2.5n", ["-O4,p"]),
    (None, ["-O4,p", "-Cpp_exceptions", "off"]),
    ("GC/1.3", ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    ("GC/1.2.5n", ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
]


def prove(entry: dict) -> dict:
    unit, src = entry["unit"], entry["src"]
    for comp, flags in RECIPES:
        cmd = [sys.executable, str(ROOT / "tools" / "unit_sections.py"), unit, src]
        if comp:
            cmd += ["--compiler", comp]
        if flags:
            cmd += ["--flags", " ".join(flags)]
        proc = subprocess.run(cmd, capture_output=True, text=True, cwd=str(ROOT))
        out = (proc.stdout + proc.stderr).strip().splitlines()
        note = out[-1] if out else ""
        if proc.returncode == 0 and "sections match" in note:
            got = dict(entry)
            got["compiler"] = comp or entry.get("compiler")
            if flags:
                got["flags"] = flags
            else:
                got.pop("flags", None)
            got["proof"] = note
            return got
    failed = dict(entry)
    failed["proof"] = note
    failed["ok"] = False
    return failed


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--in", dest="inputs", nargs="*", default=[])
    ap.add_argument("--out", default="/var/tmp/w_corpus/manifest_fix.json")
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args(argv)
    entries: dict[str, dict] = {}
    for f in a.inputs:
        for e in json.loads(Path(f).read_text()):
            entries.setdefault(e["unit"], e)
    print(f"{len(entries)} units to re-prove", flush=True)
    good, bad = [], []
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(prove, list(entries.values())):
            if r.get("ok") is False:
                bad.append(r)
                print(f"  FAIL {r['unit']}: {r['proof']}", flush=True)
            else:
                good.append(r)
                print(f"  PASS {r['unit']}: {r['compiler']} {r.get('flags')}", flush=True)
    Path(a.out).write_text(json.dumps(good, indent=1) + "\n")
    Path(a.out + ".failed.json").write_text(json.dumps(bad, indent=1) + "\n")
    print(f"{len(good)} proven, {len(bad)} not -> {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
