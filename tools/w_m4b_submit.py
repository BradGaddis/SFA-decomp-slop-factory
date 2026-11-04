#!/usr/bin/env python3
"""w_m4b_submit.py - build the wave manifest from the accepted-unit list and submit.

The wave keeps one JSON list, /var/tmp/w_m4b/accepted.json, of every unit whose
candidate already printed "sections match (100.00%)".  This renders candidates,
writes the manifest with each unit's own compiler/flags (a .cp host needs
-Cpp_exceptions off, which is what removes the extab/extabindex sections retail
does not carry) and hands it to integrate.py for the drain.

    python3 tools/w_m4b_submit.py --add fn_8_9114 fn_8_37148
    python3 tools/w_m4b_submit.py            # manifest only
    python3 tools/w_m4b_submit.py --submit
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WORK = Path("/var/tmp/w_m4b")
CAND = WORK / "cand"
ACCEPTED = WORK / "accepted.json"
MANIFEST = WORK / "manifest.json"
PLAIN = ["-O4,p", "-sdata", "0", "-sdata2", "0"]
CPP = PLAIN + ["-Cpp_exceptions", "off"]


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--add", nargs="*", default=[])
    ap.add_argument("--submit", action="store_true")
    ap.add_argument("--wave", default="w_m4b")
    a = ap.parse_args()
    units = json.loads(ACCEPTED.read_text()) if ACCEPTED.is_file() else []
    for u in a.add:
        if u not in units:
            units.append(u)
    ACCEPTED.write_text(json.dumps(units, indent=1))
    subprocess.run([sys.executable, str(ROOT / "tools/w_m4b_mk.py"), "--all"],
                   check=True, cwd=ROOT, capture_output=True)
    man = []
    for u in units:
        src = CAND / (u + ".cp")
        if not src.is_file():
            src = CAND / (u + ".c")
        man.append({"unit": "m4:" + u, "src": str(src), "compiler": "GC/1.3",
                    "flags": CPP if src.suffix == ".cp" else PLAIN})
    MANIFEST.write_text(json.dumps(man, indent=1))
    print(f"{len(man)} units in manifest")
    if a.submit:
        r = subprocess.run([sys.executable, str(ROOT / "tools/integrate.py"),
                            "--submit", str(MANIFEST), "--wave", a.wave],
                           cwd=ROOT, capture_output=True, text=True)
        print(r.stdout.strip() or r.stderr.strip())
        return r.returncode
    return 0


if __name__ == "__main__":
    sys.exit(main())
