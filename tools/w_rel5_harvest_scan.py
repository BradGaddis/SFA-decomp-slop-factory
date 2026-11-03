#!/usr/bin/env python3
"""w_rel5 harvest: index every candidate that defines an unmatched slice unit, then score it.

Writes /var/tmp/w_rel5/harvest.db with:
  cand(unit, module, path, sha, bytes)
  score(unit, module, path, sha, compiler, flags, pct, ok, reloc_equal, extra, err)
"""
import hashlib
import json
import os
import re
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path('/var/home/brad/Projects/starfox-decomp-v5')
OUT = Path('/var/tmp/w_rel5/harvest.db')
SLICE = {'m4': '8', 'm2': '6', 'm3': '7', 'm10': '13', 'mbg0': '19', 'mbg1': '20', 'mbg2': '21'}

SCHEMA = """
drop table if exists cand;
create table cand (unit text, module text, path text, sha text, bytes int);
drop table if exists score;
create table score (unit text, module text, path text, sha text, compiler text,
                    flags text, pct real, ok int, reloc_equal int, extra text, err text);
create index if not exists score_key on score(module, unit);
"""

DEF = re.compile(
    r"^[ \t]*(?![ \t]*(?:return|if|while|for|else|case|sizeof|switch|do)\b)"
    r"(?:[A-Za-z_][A-Za-z0-9_]*[ \t\*]+|\*[ \t]*)*"
    r"\b(fn_(?:8|6|7|13|19|20|21)_[0-9A-Fa-f]{3,5})\b[^;\n]*$", re.M)


def targets():
    db = sqlite3.connect(ROOT / 'scratch/data/project.db')
    t = {}
    for m, name in db.execute("select module,name from unit where status='asm'"):
        if m in SLICE and name.startswith('fn_' + SLICE[m] + '_'):
            t[name] = m
    return t


def scan(tgt):
    """One ripgrep pass over the candidate roots, keeping files that name a target."""
    pats = Path('/var/tmp/w_rel5/pats.txt')
    # literal-ish: the stem followed by a non-hex char
    pats.write_text('\n'.join(sorted(tgt)) + '\n')
    roots = ['/var/tmp', str(ROOT / 'build/scratch'), str(ROOT / 'scratch/cand')]
    cmd = ['rg', '-l', '-F', '-f', str(pats),
           '--glob', '*.c', '--glob', '*.cpp', '--glob', '*.cp',
           '--no-messages'] + [r for r in roots if Path(r).is_dir()]
    p = subprocess.run(cmd, capture_output=True, text=True)
    return [l for l in p.stdout.splitlines() if l.strip()]


def main():
    tgt = targets()
    print('targets', len(tgt), flush=True)
    files = scan(tgt)
    print('files naming a target', len(files), flush=True)
    conn = sqlite3.connect(OUT)
    conn.executescript(SCHEMA)
    seen = set()
    rows = []
    for f in files:
        try:
            txt = Path(f).read_text(errors='replace')
        except Exception:
            continue
        sh = hashlib.sha1(txt.encode()).hexdigest()[:12]
        units = set()
        for m in DEF.finditer(txt):
            u = m.group(1)
            if u in tgt:
                units.add(u)
        # also accept any target stem that appears in the file name
        stem = Path(f).name
        for u in tgt:
            if u in stem:
                units.add(u)
        for u in units:
            k = (u, sh)
            if k in seen:
                continue
            seen.add(k)
            rows.append((u, tgt[u], f, sh, len(txt)))
    conn.executemany("insert into cand values (?,?,?,?,?)", rows)
    conn.commit()
    print('cand pairs', len(rows), 'unique units', len({r[0] for r in rows}), flush=True)
    conn.close()


if __name__ == '__main__':
    main()
