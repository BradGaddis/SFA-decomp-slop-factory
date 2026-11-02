#!/usr/bin/env python3
"""Make `unit.status` agree with what is actually in the tree.

`status='matched'` is supposed to mean "a source for this unit is installed and the gate
accepts it". It drifted because measurement wrote it too: `match.record` flipped any 100 %
score to matched, so 28 units claimed to be matched while no source existed on disk, and
every lane that read `status` as install state was reading a lie.

This reconciles the flag with the filesystem, in one direction only: a unit marked
matched whose source is missing goes back to `asm`. It never *promotes* anything — a
source on disk is not proof the gate accepted it, and the installer is the only thing
entitled to say that.

    python3 tools/status_reconcile.py --check
    python3 tools/status_reconcile.py --apply
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"


def _exists(path: str | None) -> bool:
    if not path:
        return False
    p = Path(path)
    return (p if p.is_absolute() else ROOT / p).is_file()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--limit", type=int, default=20)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    rows = conn.execute(
        "SELECT module, name, status, c_path, match_pct FROM unit "
        "WHERE status='matched'").fetchall()
    stale = [r for r in rows if not _exists(r[3])]
    # A joined unit has no per-unit source by design; it points at the cluster's object.
    joined = [r for r in stale if (ROOT / "config" / "GF7E01" / "unit_post.json").is_file()]
    print(f"matched units: {len(rows)}; matched without a source on disk: {len(stale)}")
    for module, name, _status, cpath, pct in stale[: a.limit]:
        print(f"  {module}:{name}  pct={pct}  c_path={cpath or '(none)'}")
    if not a.apply:
        return 0
    for module, name, _status, _cpath, _pct in stale:
        conn.execute(
            "UPDATE unit SET status='asm' WHERE module=? AND name=?", (module, name))
    conn.commit()
    print(f"demoted {len(stale)} unit(s) from matched to asm")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
