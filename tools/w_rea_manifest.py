#!/usr/bin/env python3
"""w_rea_manifest: prove a hit with the project's own checker, then write a submit manifest.

A sweep's number is not evidence: the install bar is "sections match, pct 100, reloc_equal", and
only `tools/unit_sections.py` prints that.  This takes candidate hits, runs each through that
checker with the recipe the sweep found, and writes a manifest containing only the units that
printed "sections match".  It also refuses units the install queue already holds.

    python3 tools/w_rea_manifest.py --from-hits /var/tmp/w_rea/diskfind_hits.json \
        --out /var/tmp/w_rea/manifest.json
    python3 tools/integrate.py --submit /var/tmp/w_rea/manifest.json --wave w_rea
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))


def queued() -> set[str]:
    out = subprocess.run([sys.executable, str(ROOT / "tools" / "pending_units.py"), "--json"],
                         capture_output=True, text=True, check=False)
    try:
        data = json.loads(out.stdout or "{}")
    except ValueError:
        return set()
    return set(data.get("backlog") or []) | set(data.get("installed") or [])


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--from-hits", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args(argv)
    hits = json.loads(Path(a.from_hits).read_text())
    blocked = queued()
    good = []
    for h in hits:
        unit = h["unit"]
        bare = unit.split(":")[-1]
        if unit in blocked or bare in blocked or f"main:{bare}" in blocked:
            print(f"skip {unit}: already queued")
            continue
        fl = h.get("flags") or ["-O4,p"]
        flags = fl if isinstance(fl, str) else " ".join(fl)
        cmd = [sys.executable, str(ROOT / "tools" / "unit_sections.py"), unit, h["src"],
               "--compiler", h.get("compiler") or "GC/1.3", "--flags=" + flags]
        r = subprocess.run(cmd, capture_output=True, text=True, check=False)
        line = (r.stdout or r.stderr).strip().splitlines()
        text = line[-1] if line else ""
        if r.returncode == 0 and "sections match" in r.stdout:
            print(f"PROVED {unit}: {text}")
            good.append({"unit": unit, "src": h["src"], "compiler": h.get("compiler"),
                         "flags": h.get("flags")})
        else:
            print(f"drop {unit}: {text[:120]}")
    Path(a.out).write_text(json.dumps(good, indent=1))
    print(f"manifest: {len(good)} unit(s) -> {a.out}")
    return 0 if good else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
