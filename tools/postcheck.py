#!/usr/bin/env python3
"""Score every queued candidate twice - with its registered post step and without it.

The post column in a pending manifest is a command chain (trim_dead, wfin_reloc_pair,
data_extern, jumptable_sym ...) copied from whatever wave authored the unit.  A post that
no longer fits the source silently degrades a byte-exact candidate: four m8 units were
queued with a `w_corpus` post, measured 20-54 %, and are `sections match (100.00 %)` the
moment the post is dropped.  The installer reports the *post-applied* score, so those units
were rejected as if the body were wrong.

This walks `build/scratch/queue/pending/*.json`, keeps the entries whose unit is still
unmatched, and for each one compiles the queued source with and without the post, recording
both verdicts.  It writes `scratch/data/postcheck.db` and prints the unit/reward list.

    python3 tools/postcheck.py --jobs 4
    python3 tools/postcheck.py --jobs 4 --manifest /tmp/opencode/postfix.json
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
QUEUE = ROOT / "build" / "scratch" / "queue" / "pending"
DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "scratch" / "data" / "postcheck.db"
TOOL = ROOT / "tools" / "unit_sections.py"


def queued() -> list[dict]:
    best: dict[str, dict] = {}
    for p in sorted(QUEUE.glob("*.json"), key=lambda x: (x.stat().st_mtime, x.name)):
        try:
            ents = json.loads(p.read_text())
        except Exception:
            continue
        if not isinstance(ents, list):
            continue
        for e in ents:
            if not isinstance(e, dict) or "unit" not in e:
                continue
            u = e["unit"]
            m, _, n = u.rpartition(":")
            if not n:
                m, n = e.get("module", "main"), u
            key = f"{m or 'main'}:{n}"
            e = dict(e, _key=key)
            best[key] = e  # newest wins
    return list(best.values())


def score(entry: dict, use_post: bool) -> tuple[bool, str]:
    src = Path(entry.get("src", ""))
    if not src.is_file():
        return False, "src missing"
    flags = entry.get("flags") or ["-O4,p", "-sdata", "0", "-sdata2", "0"]
    cmd = [sys.executable, str(TOOL), entry["_key"], str(src),
           "--compiler", entry.get("compiler", "GC/1.3"),
           "--flags=" + ",".join(flags)]
    if use_post and entry.get("post"):
        cmd += ["--post", entry["post"]]
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=600,
                           cwd=str(ROOT), env=dict(os.environ, SFA_NO_RECORD="1"))
    except subprocess.TimeoutExpired:
        return False, "timeout"
    out = (p.stdout or p.stderr).strip().splitlines()
    text = out[-1] if out else f"rc={p.returncode}"
    return "sections match" in text, text[:200]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--manifest", default="")
    ap.add_argument("--all", action="store_true",
                    help="also score units the DB already calls matched")
    args = ap.parse_args(argv)

    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    matched = {(m, n) for m, n in con.execute("select module, name from unit where status='matched'")}
    known = {(m, n): t for m, n, t in con.execute("select module, name, text_size from unit")}
    ents = []
    for e in queued():
        m, _, n = e["_key"].rpartition(":")
        if (m, n) not in known:
            continue
        if not args.all and (m, n) in matched:
            continue
        ents.append(e)
    print(f"{len(ents)} queued entr(ies) still unmatched")

    def work(e: dict) -> dict:
        with_post = score(e, True) if e.get("post") else (False, "-")
        without = score(e, False)
        return {"unit": e["_key"], "src": e.get("src", ""), "post": e.get("post", ""),
                "flags": e.get("flags") or [], "compiler": e.get("compiler", "GC/1.3"),
                "with_post": with_post[0], "with_text": with_post[1],
                "no_post": without[0], "no_text": without[1],
                "bytes": known.get(tuple(e["_key"].split(":", 1)), 0)}

    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        rows = list(ex.map(work, ents))

    OUT.parent.mkdir(parents=True, exist_ok=True)
    db = sqlite3.connect(OUT)
    db.execute("drop table if exists score")
    db.execute("create table score(unit text primary key, src text, post text, flags text, "
               "compiler text, with_post int, with_text text, no_post int, no_text text, bytes int)")
    for r in rows:
        db.execute("insert or replace into score values(?,?,?,?,?,?,?,?,?,?)",
                   (r["unit"], r["src"], r["post"], json.dumps(r["flags"]), r["compiler"],
                    int(r["with_post"]), r["with_text"], int(r["no_post"]), r["no_text"], r["bytes"]))
    db.commit()

    fixed = sorted([r for r in rows if r["no_post"] and not r["with_post"]], key=lambda r: -r["bytes"])
    both = [r for r in rows if r["no_post"] and r["with_post"]]
    neither = [r for r in rows if not r["no_post"]]
    print(f"post removed -> installable: {len(fixed)} unit(s), {sum(r['bytes'] for r in fixed):,} B")
    for r in fixed:
        print(f"  {r['bytes']:5d} B  {r['unit']}")
    print(f"installable with post: {len(both)};  still not: {len(neither)}")
    if args.manifest and fixed:
        Path(args.manifest).write_text(json.dumps([{
            "unit": r["unit"], "src": r["src"], "compiler": r["compiler"],
            "flags": r["flags"] or ["-O4,p", "-sdata", "0", "-sdata2", "0"]} for r in fixed], indent=1))
        print(f"wrote {args.manifest}")
    print(f"wrote {OUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
