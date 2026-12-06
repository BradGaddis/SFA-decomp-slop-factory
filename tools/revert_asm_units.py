#!/usr/bin/env python3
"""Take transcribed-asm units out of the tree and out of the score.

A unit whose body is a pasted retail listing is not a decompilation of anything: it compiles,
links and hashes, so it counts as matched, and every percentage the project reports from then on
includes machine code nobody wrote. `config/GF7E01/asm_allowed.json` is the only place such a
body may legally live and it is meant for vendor assembly - the Dolphin SDK routines NAMCO
shipped as assembly - not for a transcription of a game function.

`tools/faithful.py` identifies them (an `asm void fn_<retail-addr>(void){ nofralloc ... }` block
with no SDK source behind it). This removes their sources from `src/` and proves the tree is still
byte-identical: the build falls back to the retail object for a unit with no source, so the 23
hash targets must stay green. If they don't, every source is restored and nothing is lost.

    python3 tools/revert_asm_units.py --check          # list what would go, score before
    python3 tools/revert_asm_units.py --apply          # move, rebuild, gate, sync

Sources are moved to `/var/tmp/w_asm_reverted/<timestamp>/`, never deleted: the reconstruction
work starts from them, and a revert must always be reversible.
"""
from __future__ import annotations

import argparse
import json
import os
import shutil
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = ROOT / "scratch" / "data" / "project.db"
SRC = ROOT / "src" / "GF7E01"
GATE = ROOT / "config" / "GF7E01" / "build.sha1"


def score() -> tuple[int, int]:
    con = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
    total, matched = con.execute(
        "select sum(text_size), sum(case when status='matched' then text_size else 0 end)"
        " from unit").fetchone()
    con.close()
    return matched or 0, total or 0


def targets(units: list[str] | None = None) -> list[tuple[str, Path]]:
    """In-tree units whose asm triage says illegitimate, with the source that carries them.

    `units` reverts an explicit list instead of the asm_triage table: the triage scan only
    matches `fn_<retail-addr>` bodies, so named `asm void <name>` transcriptions (the main-
    executable psq wave) never entered it and had to be passed by name.
    """
    if units:
        rows = [(u,) for u in units]
    else:
        con = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
        rows = list(con.execute(
            "select distinct unit from asm_triage where verdict='illegitimate' and line>0"))
        con.close()
    out = []
    for (unit,) in rows:
        module, _, stem = unit.rpartition(":")
        if not stem:
            module, stem = "main", unit
        for cand in (SRC / stem, SRC / module / stem):
            for suffix in (".c", ".cp"):
                p = cand.with_suffix(suffix)
                if p.is_file():
                    out.append((unit, p))
                    break
            else:
                continue
            break
    return out


def build_and_gate() -> tuple[bool, str]:
    steps = [
        [sys.executable, "configure.py"],
        [str(ROOT / "build" / "tools" / "ninja")] if (ROOT / "build" / "tools" / "ninja").is_file()
        else ["ninja"],
    ]
    for cmd in steps:
        r = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)
        if r.returncode != 0:
            return False, f"{Path(cmd[0]).name} failed: {(r.stdout or r.stderr)[-400:]}"
    r = subprocess.run(["shasum", "-c", str(GATE)], cwd=str(ROOT),
                       capture_output=True, text=True)
    ok = r.returncode == 0
    n_ok = (r.stdout or "").count(": OK")
    return ok, f"hash gate {n_ok}/23"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--units", default="",
                    help="comma-separated module:unit list to revert instead of asm_triage")
    a = ap.parse_args(argv)

    explicit = [u.strip() for u in a.units.split(",") if u.strip()]
    todo = targets(explicit or None)
    matched, total = score()
    print(f"{len(todo)} unit(s) to revert; tree now {matched:,} / {total:,} = {100*matched/total:.2f}%")
    for unit, p in todo:
        print(f"  {unit:32s} {p.relative_to(ROOT)}")
    if not todo or not a.apply:
        return 0

    stamp = time.strftime("%Y%m%d-%H%M%S")
    keep = Path("/var/tmp/w_asm_reverted") / stamp
    moved: list[tuple[Path, Path]] = []
    for unit, p in todo:
        dest = keep / p.relative_to(SRC)
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.move(str(p), str(dest))
        moved.append((p, dest))
    print(f"moved {len(moved)} source(s) to {keep}")

    ok, why = build_and_gate()
    print(f"rebuild: {why}")
    if not ok:
        for orig, dest in moved:
            orig.parent.mkdir(parents=True, exist_ok=True)
            shutil.move(str(dest), str(orig))
        print("ROLLED BACK: nothing was lost")
        return 1
    subprocess.run([sys.executable, "tools/db.py", "sync"], cwd=str(ROOT),
                   capture_output=True, text=True)
    # Commit the deletions. `integrate.py` has a safety net that restores any tracked-but-
    # deleted src/ path after a drain (it once saved five installed sources from an unstage
    # bug). An intentional revert leaves exactly that shape, so a later drain resurrected all
    # 39 reverted sources and re-marked them matched. Recording the deletion in git makes the
    # revert part of the tree instead of an accident waiting to be undone.
    paths = [str(orig.relative_to(ROOT)) for orig, _dest in moved]
    if paths:
        subprocess.run(["git", "add", "--", *paths], cwd=str(ROOT),
                       capture_output=True, text=True)
        subprocess.run(["git", "commit", "-m",
                        f"revert: remove {len(paths)} unproven asm source(s)",
                        "--", *paths], cwd=str(ROOT), capture_output=True, text=True)
        print(f"committed the removal of {len(paths)} source(s)")
    matched2, total2 = score()
    print(f"tree now {matched2:,} / {total2:,} = {100*matched2/total2:.2f}% "
          f"({matched2 - matched:+,} B)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
