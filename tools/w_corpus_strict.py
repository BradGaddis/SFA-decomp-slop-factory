#!/usr/bin/env python3
"""Strict re-check of submitted units with `tools/unit_sections.py` semantics.

`match.score`'s `ok` treats an *empty* extra allocatable section as harmless and
compares NOBITS layout by symbol; `unit_sections.compare` compares the section
*set* and contents, which is the bar the install gate and this wave's acceptance
use. The difference is real and it is what the drain log reports as
"100.0% reloc_equal=True extra=['.sdata2']": a candidate that emits an empty or
constant `.sdata2`/`.sbss` section retail does not have.

    python3 tools/w_corpus_strict.py --manifest /var/tmp/w_corpus/manifest_x.json
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def one(unit: str, src: str, compiler: str | None, flags: list[str] | None) -> tuple[str, bool, str]:
    cmd = [sys.executable, str(ROOT / "tools" / "unit_sections.py"), unit, src]
    if compiler:
        cmd += ["--compiler", compiler]
    if flags:
        cmd += ["--flags", " ".join(flags)]
    proc = subprocess.run(cmd, capture_output=True, text=True, cwd=str(ROOT))
    out = (proc.stdout + proc.stderr).strip().splitlines()
    return unit, proc.returncode == 0, out[-1] if out else ""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", nargs="*", default=[])
    ap.add_argument("--db", default="/var/tmp/w_corpus/strict.db")
    a = ap.parse_args(argv)
    import sqlite3
    conn = sqlite3.connect(a.db)
    conn.execute("create table if not exists strict(unit text primary key, ok int, note text)")
    fails = 0
    for mf in a.manifest:
        for e in json.loads(Path(mf).read_text()):
            unit, ok, note = one(e["unit"], e["src"], e.get("compiler"), e.get("flags"))
            conn.execute("insert or replace into strict values (?,?,?)", (unit, int(ok), note))
            print(f"{'PASS' if ok else 'FAIL'} {unit}: {note}")
            fails += 0 if ok else 1
    conn.commit()
    n = conn.execute("select count(*), sum(ok) from strict").fetchone()
    print(f"{n[1]}/{n[0]} strict-pass")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
