#!/usr/bin/env python3
"""w_rel5 cp sweep: every C++ candidate for a slice unit, measured with the exception
tables off.

`extab`/`extabindex` are what `-Cpp_exceptions on` adds, and this project's bar rejects an
extra section.  Five m4 units were byte-exact for months and were only ever measured with
exceptions on, so they read as failures.  This sweep applies the rule to the whole C++
population at once instead of unit by unit.

Results go to /var/tmp/w_rel5/cpsweep.db (the project DB is single-writer while the
operator's gate runs); exact hits are printed and copied to /var/tmp/w_rel5/exact/.
"""
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

ROOT = Path('/var/home/brad/Projects/starfox-decomp-v5')
DB = Path('/var/tmp/w_rel5/cpsweep.db')
UNIT = re.compile(r'[_-]?(fn_(?:8|6|7|13|19|20|21)_[0-9A-F]{3,5})(?:[^0-9A-F]|$)')
PREFIX = {'fn_8_': 'm4', 'fn_6_': 'm2', 'fn_7_': 'm3', 'fn_13_': 'm10',
          'fn_19_': 'mbg0', 'fn_20_': 'mbg1', 'fn_21_': 'mbg2'}
FLAGS = ['-O4,p', '-Cpp_exceptions', 'off']
ALT = ['-O4,p', '-opt', 'noloop', '-Cpp_exceptions', 'off']


def targets():
    db = sqlite3.connect(ROOT / 'scratch/data/project.db')
    return {(m, n) for m, n in db.execute("select module,name from unit where status='asm'")}


def files():
    out = []
    for dp, dn, fn in os.walk('/var/tmp'):
        dn[:] = [d for d in dn if d not in ('__pycache__', '.git')]
        for f in fn:
            if not f.endswith(('.cp', '.cpp', '.cc')):
                continue
            m = UNIT.search(f)
            if not m:
                continue
            u = m.group(1)
            mod = next((v for k, v in PREFIX.items() if u.startswith(k)), None)
            if mod:
                out.append((mod, u, os.path.join(dp, f)))
    return out


def _one(args):
    mod, unit, src = args
    sys.path.insert(0, str(ROOT / 'tools'))
    sys.path.insert(0, str(ROOT / 'tools/mcp'))
    sys.path.insert(0, '/var/tmp/w_rel5')
    from q import score
    best = None
    for fl in (FLAGS, ALT):
        try:
            r = score(mod, unit, src, 'GC/1.3', fl)
        except Exception as e:
            continue
        p = r.get('pct')
        if p is None:
            continue
        row = (mod, unit, src, ' '.join(fl), p, 1 if r.get('ok') else 0,
               1 if r.get('reloc_equal') else 0, json.dumps(r.get('extra_sections')), time.time())
        if r.get('ok') and r.get('reloc_equal') and r.get('extra_sections') == []:
            return row
        if best is None or p > best[4]:
            best = row
    return best


def main():
    want = targets()
    todo = [(m, u, s) for m, u, s in files() if (m, u) in want]
    # dedupe by (unit, content) so a body copied by ten waves compiles once
    seen, uniq = set(), []
    for m, u, s in todo:
        try:
            key = (m, u, Path(s).read_text(errors='replace'))
        except Exception:
            continue
        if key in seen:
            continue
        seen.add(key)
        uniq.append((m, u, s))
    print('candidates', len(todo), 'unique', len(uniq), flush=True)
    conn = sqlite3.connect(DB, timeout=120)
    conn.executescript("drop table if exists cp;"
                       "create table cp (module text, unit text, src text, flags text, pct real,"
                       " ok int, reloc int, extra text, ts real);")
    conn.commit()
    done = 0
    with ProcessPoolExecutor(max_workers=3) as ex:
        futs = {ex.submit(_one, t): t for t in uniq}
        for f in as_completed(futs):
            try:
                r = f.result()
            except Exception:
                r = None
            if r:
                conn.execute("insert into cp values (?,?,?,?,?,?,?,?,?)", r)
                done += 1
                if done % 100 == 0:
                    conn.commit()
                    print('scored', done, flush=True)
                if r[5] and r[6] and r[7] == '[]':
                    print('EXACT', r[0], r[1], r[3], r[2], flush=True)
    conn.commit()
    print('scored', done, 'exact', conn.execute(
        "select count(*) from cp where ok=1 and reloc=1 and extra='[]'").fetchone()[0])


if __name__ == '__main__':
    main()
