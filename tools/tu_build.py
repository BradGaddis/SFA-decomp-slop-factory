#!/usr/bin/env python3
"""Reconstruct translation units and write them into splits.txt.

Auto splits cut the DOL at function granularity, but the original compiler
emitted one literal pool, one jump table and one extab per TU. Reconstructing
TUs is therefore a prerequisite for compiling a unit from C++ and matching it.

The reconstruction is conservative and evidence-driven:
  * two units are joined when they reference the same per-TU data symbol
    (.sdata2 literal, .rodata string/jump table);
  * a group's unit is the convex hull of its members' text addresses, because
    the linker keeps one object's .text contiguous;
  * groups containing an already-matched unit are skipped, so the work that is
    already verified is never thrown away.

    python3 tools/tu_build.py --dry-run     # report the groups it would write
    python3 tools/tu_build.py --write       # append them to splits.txt
    python3 tools/tu_build.py --write --validate   # ... then split+link+hash

Validation is dtk split --no-update + ninja + dtk shasum: if the reconstruction
is wrong the hashes change, and the run is aborted without keeping the file.
"""
from __future__ import annotations

import argparse
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import tu_groups as T  # noqa: E402

SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
DTK = ROOT / "build" / "tools" / "bin" / "dtk"
MATCHED_DIR = ROOT / "src" / "GF7E01"


def matched_units() -> set[str]:
    out = set()
    if MATCHED_DIR.is_dir():
        for p in MATCHED_DIR.iterdir():
            if p.suffix in (".c", ".cp") and p.is_file():
                out.add(p.stem)
    return out


def build_entries() -> list[str]:
    groups, units = T.build_groups()
    matched = matched_units()

    # Candidate groups: at least two code units, none of them already matched.
    candidates = []
    for g in groups.values():
        members = [m for m in g["members"] if units.get(m, {}).get("code")]
        if len(members) < 2 or any(m in matched for m in members):
            continue
        candidates.append((min(units[m]["start"] for m in members),
                           max(units[m]["end"] for m in members)))

    # Hulls can overlap when two pools interleave; merge them until disjoint.
    candidates.sort()
    merged: list[list[int]] = []
    for start, end in candidates:
        if merged and start <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], end)
        else:
            merged.append([start, end])

    entries: list[str] = []
    for start, end in merged:
        # Every unit inside the hull belongs to this object, including members
        # of other groups swallowed by the merge.
        inside = [name for name, u in units.items()
                  if u["code"] and u["start"] >= start and u["end"] <= end]
        data: set[tuple[str, int, int]] = set()
        for name in inside:
            info = T.load_symbols()
            for ref in units[name]["refs"]:
                sym = info.get(ref)
                if sym and sym["section"] in T.MARKER_SECTIONS:
                    data.add((sym["section"], sym["addr"], max(sym["size"], 1)))
        lines = [f"auto_tu_{start:08X}:",
                 f"\t.text       start:0x{start:08X} end:0x{end:08X}"]
        for section in ("sdata2",):
            ranges = sorted((a, a + sz) for sec, a, sz in data if sec == section)
            if not ranges:
                continue
            cur_start, cur_end = ranges[0]
            for addr, r_end in ranges[1:]:
                if addr <= cur_end:
                    cur_end = max(cur_end, r_end)
                else:
                    lines.append(
                        f"\t.{section:<10s} start:0x{cur_start:08X} end:0x{cur_end:08X}")
                    cur_start, cur_end = addr, r_end
            lines.append(
                f"\t.{section:<10s} start:0x{cur_start:08X} end:0x{cur_end:08X}")
        entries.append("\n".join(lines))
    return entries


def validate() -> bool:
    steps = [
        [str(DTK), "dol", "split", "--no-update", "config/GF7E01/config.yml", "build/GF7E01"],
        [sys.executable, "configure.py"],
        ["ninja"],
    ]
    for cmd in steps:
        proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)
        if proc.returncode != 0:
            print((proc.stderr or proc.stdout)[-3000:], file=sys.stderr)
            return False
    proc = subprocess.run([str(DTK), "shasum", "-q", "-c", "config/GF7E01/build.sha1"],
                          cwd=str(ROOT), capture_output=True, text=True)
    print(proc.stdout.strip() or proc.stderr.strip())
    return proc.returncode == 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--validate", action="store_true")
    args = ap.parse_args(argv)

    entries = build_entries()
    print(f"{len(entries)} reconstructed TUs")
    if args.dry_run or not args.write:
        for entry in entries[:10]:
            print(entry)
        return 0

    backup = SPLITS.with_suffix(".txt.bak")
    shutil.copyfile(SPLITS, backup)
    text = SPLITS.read_text().rstrip() + "\n\n" + "\n\n".join(entries) + "\n"
    SPLITS.write_text(text)
    if args.validate and not validate():
        shutil.copyfile(backup, SPLITS)
        print("validation failed; splits.txt restored", file=sys.stderr)
        return 1
    backup.unlink()
    print("splits.txt updated")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
