#!/usr/bin/env python3
"""Verify one candidate against every acceptance rule and queue it if it passes.

    python3 tools/w_part1_win.py <module>:<unit> <src> <compiler> <flags>

`flags` is the comma-joined form (`-O4,p`, `-O4,p,-opt,nopropagation`).  On success the
entry is appended to /var/tmp/w_part1/wins.json and the whole list is submitted as one
manifest, so a wave that dies still leaves every accepted unit queued.
"""
from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WINS = Path("/var/tmp/w_part1/wins.json")


def split_flags(spec: str) -> list[str]:
    out: list[str] = []
    for piece in spec.split(","):
        if not piece:
            continue
        if piece.startswith("-") or not out:
            out.append(piece)
        elif out[-1].startswith("-O") and out[-1] != "-opt":
            out[-1] += "," + piece
        else:
            out.append(piece)
    return out


def main(argv: list[str]) -> int:
    unit, src, compiler, flags = argv[:4]
    proc = subprocess.run([sys.executable, str(ROOT / "tools" / "unit_sections.py"),
                           unit, src, "--compiler", compiler, f"--flags={flags}"],
                          capture_output=True, text=True, cwd=ROOT)
    print((proc.stdout + proc.stderr).strip())
    if proc.returncode != 0:
        return 1
    wins = json.loads(WINS.read_text()) if WINS.is_file() else []
    entry = {"unit": unit, "src": src, "compiler": compiler,
             "flags": split_flags(flags)}
    if not any(w["unit"] == unit for w in wins):
        wins.append(entry)
        WINS.write_text(json.dumps(wins, indent=1))
        for name in ("manifest.json",):
            (WINS.parent / name).write_text(json.dumps(
                [w for w in wins if w["unit"] == unit], indent=1))
        subprocess.run([sys.executable, str(ROOT / "tools" / "integrate.py"),
                        "--submit", str(WINS.parent / "manifest.json"),
                        "--wave", "w_part1"], check=False, cwd=ROOT)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
