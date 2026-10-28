#!/usr/bin/env python3
"""Split every large multi-function auto unit into one unit per function.

dtk can leave a whole section range as a single auto unit when its analysis
cannot find a boundary. A 600 KB unit holding 2,029 functions cannot be lifted
or matched as a whole; per-function units can. This tool emits explicit splits
entries for the functions inside each large unit, verifies that the link is
still byte-exact, and reverts on failure.

    python3 tools/split_large_units.py --min-size 2048
    python3 tools/split_large_units.py --min-size 2048 --write
"""
from __future__ import annotations

import argparse
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
SYMBOLS = ROOT / "config" / "GF7E01" / "symbols.txt"
BUILD = ROOT / "build" / "GF7E01"
DTK = ROOT / "build" / "tools" / "bin" / "dtk"
MARKER = "# --- per-function splits (tools/split_large_units.py) ---"


def symbols() -> dict[str, tuple[int, int]]:
    out = {}
    for line in SYMBOLS.read_text().splitlines():
        m = re.match(r"^(\S+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//(.*)$", line.strip())
        if not m or "type:function" not in m.group(3):
            continue
        size = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(3))
        if size:
            out[m.group(1)] = (int(m.group(2), 16), int(size.group(1), 16))
    return out


def already_split(text: str) -> set[str]:
    return set(re.findall(r"(?m)^(\S+):\n\t\.text", text))


def candidates(min_size: int) -> list[dict]:
    cfg = json.loads((BUILD / "config.json").read_text())
    syms = symbols()
    out = []
    for unit in cfg["units"]:
        name = unit["name"]
        if not name.startswith("auto_"):
            continue
        if unit.get("code_size", 0) < min_size:
            continue
        asm = BUILD / "asm" / f"{name}.s"
        if not asm.is_file():
            continue
        lines = asm.read_text(errors="replace").splitlines()
        start = end = None
        pending = None
        for line in lines:
            m = re.match(r"# 0x([0-9A-Fa-f]+)\.\.0x([0-9A-Fa-f]+)", line)
            if m:
                pending = (int(m.group(1), 16), int(m.group(2), 16))
                continue
            if line.strip().startswith(".text") and pending:
                start, end = pending
                break
        if start is None:
            continue
        funcs = [(n, a, a + s) for n, (a, s) in syms.items()
                 if start <= a and a + s <= end and s > 0]
        if len(funcs) < 2:
            continue
        funcs.sort(key=lambda f: f[1])
        out.append({"unit": name, "start": start, "end": end, "funcs": funcs})
    return out


def green() -> bool:
    for cmd in ([str(DTK), "dol", "split", "--no-update",
                 "config/GF7E01/config.yml", "build/GF7E01"],
                [sys.executable, "configure.py"], ["ninja"]):
        if subprocess.run(cmd, cwd=str(ROOT), capture_output=True).returncode != 0:
            return False
    return subprocess.run([str(DTK), "shasum", "-q", "-c",
                           "config/GF7E01/build.sha1"],
                          cwd=str(ROOT), capture_output=True).returncode == 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-size", type=int, default=2048)
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args(argv)

    text = SPLITS.read_text()
    done = already_split(text)
    entries: list[str] = []
    total_funcs = 0
    for cand in candidates(args.min_size):
        fresh = [f for f in cand["funcs"] if f[0] not in done]
        if len(fresh) < 2:
            continue
        for name, a, e in fresh:
            entries.append(f"{name}:\n\t.text       start:0x{a:08X} end:0x{e:08X}")
        total_funcs += len(fresh)
        print(f"{cand['unit']}: {len(fresh)} functions "
              f"0x{cand['start']:08X}..0x{cand['end']:08X}")
    print(f"{len(entries)} entries, {total_funcs} functions")
    if not args.write or not entries:
        return 0

    backup = SPLITS.with_suffix(".txt.bak")
    shutil.copyfile(SPLITS, backup)
    body = text.split(MARKER)[0].rstrip()
    SPLITS.write_text(body + f"\n\n{MARKER}\n" + "\n\n".join(entries) + "\n")
    if not green():
        shutil.copyfile(backup, SPLITS)
        green()
        print("validation failed; splits.txt restored", file=sys.stderr)
        return 1
    backup.unlink()
    print("splits.txt updated")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
