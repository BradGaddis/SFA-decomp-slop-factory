#!/usr/bin/env python3
"""Stage the candidate bodies that do not compile, repair them, and hand back a plan.

69 % of the candidate bodies in this corpus are m2c lifts that mwcc rejects outright, and a
body that does not compile is not a body that scores 0: nothing downstream can measure it.
`lift_scaffold.py` answers each diagnostic with the smallest edit that makes mwcc accept the
line, taking the build/scratch/lift corpus from 61 % to 90 % compilable.

This tool is only the plumbing between the two: it reads the failures a `relm_rescore` run
recorded, copies each distinct body to a short, unique basename (mwcc stops reading a source
name after 63 characters), runs the rule engine over the whole batch once, and writes the
`short -> (module, unit, original src)` map back into the score database so the repaired
body can be scored against the unit it came from.

    python3 tools/relm_repair.py --db /var/tmp/w_relm/score.db --out /var/tmp/w_relm
    python3 tools/relm_rescore.py --plan /var/tmp/w_relm/plan_repaired.json --stage 1 ...
"""
from __future__ import annotations

import argparse
import hashlib
import json
import shutil
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--db", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--plan-in", required=True)
    ap.add_argument("--plan-out", required=True)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--max", type=int, default=0)
    a = ap.parse_args(argv)
    out = Path(a.out)
    src_in = out / "repair_in"
    fixed = out / "fixed"
    src_in.mkdir(parents=True, exist_ok=True)
    fixed.mkdir(parents=True, exist_ok=True)

    con = sqlite3.connect(a.db)
    con.execute("create table if not exists relm_repair ("
                "sha text primary key, module text, unit text, src text, short text, "
                "ok int, ts real)")
    rows = con.execute(
        "select sha, module, unit, src from relm_score where cand_len=-1 "
        "group by sha").fetchall()
    mapping = {}
    for sha, module, unit, src in rows:
        if not Path(src).is_file():
            continue
        short = f"{module}__{unit}__{sha[:8]}"
        dst = src_in / f"{short}.c"
        if not dst.is_file():
            shutil.copy2(src, dst)
        mapping[short] = (sha, module, unit, src)
    if a.max:
        mapping = dict(list(mapping.items())[: a.max])
    print(f"{len(mapping)} distinct failing bodies staged", flush=True)
    if not mapping:
        return 0
    t0 = time.time()
    proc = subprocess.run(
        [sys.executable, str(ROOT / "tools" / "lift_scaffold.py"),
         "--dir", str(src_in), "--out", str(fixed), "--jobs", str(a.jobs),
         "--db", str(a.db)],
        capture_output=True, text=True)
    print(proc.stdout[-1500:], flush=True)
    # lift_scaffold names its repair table by basename; join it back to the unit.
    rep = {r[0]: r[1] for r in con.execute(
        "select name, ok from scaffold_repair")}
    plan = json.loads(Path(a.plan_in).read_text())
    okn = 0
    for short, (sha, module, unit, src) in mapping.items():
        ok = 0
        for ext in (".c", ".cp"):
            f = fixed / f"{short}{ext}"
            if not f.is_file():
                continue
            ok = int(rep.get(f"{short}{ext}", 1) or 0)
            if ok:
                plan.setdefault(f"{module}:{unit}", []).append(str(f))
                okn += 1
            break
        con.execute("insert or replace into relm_repair values (?,?,?,?,?,?,?)",
                    (sha, module, unit, src, short, ok, time.time()))
    con.commit()
    con.close()
    Path(a.plan_out).write_text(json.dumps(plan, indent=0) + "\n")
    print(f"repaired {okn}/{len(mapping)} bodies in {round(time.time() - t0, 1)}s "
          f"-> {a.plan_out}")
    return 0 if okn else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
