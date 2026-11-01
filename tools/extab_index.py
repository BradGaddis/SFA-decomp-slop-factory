#!/usr/bin/env python3
"""Index every reconstruction candidate on the box by the symbol it can possibly match.

The recall lanes name their scratch files after the unit they were lifted from, but each lane
labels them differently (`main__<unit>.c`, `lf_<unit>_main__<unit>_<hash>.cp`, `sc_<unit>.c`,
`<unit>.c`), so matching `Path.stem == unit` - what `tools/extab_recall.py` used to do - found
almost nothing outside the handful of waves that happened to use the bare name. A source is a
candidate for a unit when it defines the unit's symbol, whatever the file is called.

This tool builds that map: key -> candidate file -> content hash, where a key is either the
8-hex-digit function address found in the file name or `#<hash>` content fingerprint, and the
content scan catches bodies stored under a generic name (`scratch/cand/u7.c`). Content is hashed
so a body copied by ten waves is compiled once.

    python3 tools/extab_index.py --out /var/tmp/w_extab3/index.db \
        --roots /var/tmp build/scratch scratch/cand

Writes two tables: `cand(key, path, sha, mtime)` and `key_unit(key, module, unit)` for every
queue row the key can serve.
"""
from __future__ import annotations

import argparse
import hashlib
import os
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
FN_IN_NAME = re.compile(r"(?:fn|tu)_([0-9A-Fa-f]{8})")
# The body scan has to find the symbol a file *defines*, not one it calls. Waves store a
# lift under a generic name (`/var/tmp/d14c/out/v_t3_03531.c`), which is why the content scan
# exists at all - but a body that calls fn_801AA304 is not a candidate for fn_801AA304, and
# indexing callers made that unit claim 46,689 "bodies" (946k of the 1.13M pairs in the queue,
# all of them bodies for other functions). Requiring the symbol to sit at the head of a
# declaration, with no ';' after it on the line, keeps definitions and drops callers and
# prototypes.
FN_IN_BODY = re.compile(
    r"^[ \t]*(?![ \t]*(?:return|if|while|for|else|case|sizeof|switch|do)\b)"
    r"(?:[A-Za-z_][A-Za-z0-9_]*[ \t\*]+|\*[ \t]*)*"
    r"\b(?:fn|auto_fn|auto_tu)_([0-9A-Fa-f]{8})\b[^;\n]*$", re.M)
STEM_OK = re.compile(r"^(?:[A-Za-z0-9_]+)$")
SKIP_DIR = ("/obj/", "/__pycache__/", "/.git/")
SKIP_ROOTS: list[str] = []
SCHEMA = """
drop table if exists cand;
create table cand (key text, path text, sha text, mtime real, bytes int);
create index cand_key on cand(key);
create index cand_sha on cand(sha);
"""


MOD_PREFIX = re.compile(r"^(m[0-9a-z]+?)__?(.+)$")


def keys_for(path: Path, text: str) -> set[str]:
    keys: set[str] = set()
    stem = path.stem
    keys.add(stem)
    # The recall lanes spell a REL unit's body `mb05__fn_17_A374.c` while the queue calls
    # the unit `fn_17_A374`. Without stripping the module prefix those bodies are indexed
    # under a key no unit has, which is why REL coverage of this index was ~2 bodies/unit
    # against ~400 for main.
    m = MOD_PREFIX.match(stem)
    if m:
        keys.add(m.group(2))
    for m in FN_IN_NAME.finditer(stem):
        keys.add(m.group(1).upper())
    # Bodies written under a generic name still name the symbol they came from.
    for m in FN_IN_BODY.finditer(text[:8000]):
        keys.add(m.group(1).upper())
    return keys


def walk(roots: list[str]) -> int:
    out = sqlite3.connect(os.environ.get("IDX", "/var/tmp/w_extab3/index.db"))
    out.executescript(SCHEMA)
    rows = []
    seen = 0
    for root in roots:
        if not os.path.isdir(root):
            continue
        for dirpath, dirs, files in os.walk(root):
            here = dirpath + "/"
            if any(s in here for s in SKIP_DIR):
                continue
            if any(s in here for s in SKIP_ROOTS):
                continue
            dirs[:] = [d for d in dirs if d not in ("obj", "__pycache__", ".git", "node_modules")]
            for f in files:
                if not f.endswith((".c", ".cp", ".cpp")):
                    continue
                p = Path(dirpath) / f
                try:
                    raw = p.read_bytes()
                except OSError:
                    continue
                seen += 1
                text = raw.decode("utf-8", "replace")
                sha = hashlib.sha256(raw).hexdigest()
                mtime = p.stat().st_mtime
                for k in keys_for(p, text):
                    rows.append((k, str(p), sha, mtime, len(raw)))
                if len(rows) > 200000:
                    out.executemany("insert into cand values (?,?,?,?,?)", rows)
                    rows.clear()
    if rows:
        out.executemany("insert into cand values (?,?,?,?,?)", rows)
    out.commit()
    out.close()
    return seen


def map_units(idx: str) -> int:
    con = sqlite3.connect(DB)
    units = con.execute("select module, unit from queue").fetchall()
    con.close()
    out = sqlite3.connect(idx)
    out.execute("drop table if exists key_unit")
    out.execute("create table key_unit (key text, module text, unit text)")
    n = 0
    for module, unit in units:
        keys = {unit}
        for m in FN_IN_NAME.finditer(unit):
            keys.add(m.group(1).upper())
        out.executemany("insert into key_unit values (?,?,?)",
                        [(k, module, unit) for k in keys])
        n += 1
    out.commit()
    out.close()
    return n


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="/var/tmp/w_extab3/index.db")
    ap.add_argument("--roots", nargs="*",
                    default=["/var/tmp", "build/scratch", "scratch/cand"])
    ap.add_argument("--skip-map", action="store_true")
    ap.add_argument("--exclude", nargs="*", default=[],
                    help="substrings of directory paths to skip (a lane's own scratch)")
    args = ap.parse_args(argv)
    os.environ["IDX"] = args.out
    global SKIP_ROOTS
    SKIP_ROOTS = [e if e.endswith("/") else e + "/" for e in args.exclude]
    seen = walk([str(ROOT / r) if not r.startswith("/") else r for r in args.roots])
    units = 0 if args.skip_map else map_units(args.out)
    con = sqlite3.connect(args.out)
    files = con.execute("select count(distinct path) from cand").fetchone()[0]
    shas = con.execute("select count(distinct sha) from cand").fetchone()[0]
    pairs = con.execute("select count(*) from (select distinct c.sha, k.unit from cand c "
                        "join key_unit k on k.key=c.key)").fetchone()[0]
    print(f"{seen} source files read, {files} indexed, {shas} distinct bodies, "
          f"{pairs} distinct (unit, body) pairs, {units} units mapped")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
