#!/usr/bin/env python3
"""One round of the object-join harvest: re-index, join, filter, verify, manifest.

Other waves compile continuously, so the object corpus on this host grows every
minute and an exact object for an unmatched unit can appear at any time. The
whole harvest is cheap (index is incremental, the join is a hash lookup), so the
right shape is a repeatable round rather than a one-shot pass:

    python3 tools/w_corpus_round.py --tag r3
    python3 tools/w_corpus_round.py --tag r4 --no-index   # reuse the index

Writes /var/tmp/w_corpus/manifest_<tag>.json with every unit that passed the
installability bar and was not already in an earlier manifest of this wave.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
W = Path("/var/tmp/w_corpus")
PY = sys.executable


def run(cmd: list[str]) -> int:
    print("+", " ".join(str(c) for c in cmd), flush=True)
    return subprocess.run(cmd, cwd=str(ROOT)).returncode


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="r")
    ap.add_argument("--no-index", action="store_true")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--roots", nargs="*",
                    default=["/var/tmp", "/tmp/opencode",
                             str(ROOT / "build")])
    a = ap.parse_args(argv)
    W.mkdir(parents=True, exist_ok=True)
    if not a.no_index:
        cmd = [PY, "tools/w_corpus_objjoin.py", "index", "--db", str(W / "obj.db"),
               "--depth", "10", "--jobs", "12"]
        for r in a.roots:
            cmd += ["--root", r]
        if run(cmd):
            return 1
    if run([PY, "tools/w_corpus_objjoin.py", "join", "--db", str(W / "obj.db"),
            "--out", str(W / "objjoin.db")]):
        return 1
    src_roots = []
    for r in a.roots:
        src_roots += ["--src-root", r]
    src_roots += ["--src-root", str(ROOT / "src")]
    if run([PY, "tools/w_corpus_objscan.py", "--src-root", "/var/tmp",
            "--src-root", "/tmp/opencode", "--src-root", str(ROOT / "src"),
            "--jobs", "12"]):
        return 1
    if run([PY, "tools/w_corpus_verify.py", "--jobs", str(a.jobs)]):
        return 1
    v = sqlite3.connect(W / "verify.db")
    c = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
    already: set[str] = set()
    for old in W.glob("manifest_*.json"):
        try:
            for e in json.loads(old.read_text()):
                already.add(e["unit"])
        except (OSError, ValueError):
            continue
    rows = v.execute("select unit, module, src, compiler, flags from result where ok=1 "
                     "order by unit").fetchall()
    seen: dict[str, tuple] = {}
    for u, m, s, comp, fl in rows:
        seen.setdefault(u, (s, comp, fl))
    man = []
    for u, (s, comp, fl) in sorted(seen.items()):
        if u in already:
            continue
        m, n = u.split(":", 1)
        r = c.execute("select text_size from unit where module=? and name=?", (m, n)).fetchone()
        e = {"unit": u, "src": s, "compiler": comp, "text_size": r[0] if r else 0,
             "how": "w_corpus-objjoin"}
        if fl:
            e["flags"] = fl.split(",")
        man.append(e)
    out = W / f"manifest_{a.tag}.json"
    out.write_text(json.dumps(man, indent=1) + "\n")
    print(f"{len(man)} new exact units, {sum(e['text_size'] for e in man)} B -> {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
