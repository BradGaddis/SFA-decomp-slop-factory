#!/usr/bin/env python3
"""Full-corpus .text screen: every .o under the candidate roots, matched by bytes.

Naming is unreliable (a convnode lab names its objects v00000_...o and puts the unit in
the directory), so screen *all* objects and let the bytes decide.
"""
import os, sqlite3, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
sys.path.insert(0, '/var/tmp/w_rel5')
from objscan import elf_text, ROOT, OUT

def walk():
    roots = ['/var/tmp', str(ROOT / 'build/scratch'), str(ROOT / 'scratch/cand')]
    for r in roots:
        for dp, dn, fn in os.walk(r):
            dn[:] = [d for d in dn if d not in ('__pycache__', '.git', 'obj-tmp')]
            for f in fn:
                if f.endswith('.o'):
                    yield os.path.join(dp, f)

def _one(args):
    path, retail = args
    t = elf_text(Path(path))
    if not t:
        return None
    hits = retail.get(len(t))
    if not hits:
        return None
    for blob, m, u in hits:
        if blob == t:
            return (m, u, path)
    return None

def main():
    conn = sqlite3.connect(OUT)
    retail = {}
    for m, u, ts, blob in conn.execute("select module,unit,size,text from retail"):
        retail.setdefault(len(blob), []).append((blob, m, u))
    conn.executescript("drop table if exists hitall;"
                       "create table hitall (module text, unit text, path text);")
    n = 0
    hits = []
    with ProcessPoolExecutor(max_workers=6) as ex:
        it = ex.map(_one, ((p, retail) for p in walk()), chunksize=500)
        for r in it:
            n += 1
            if r:
                hits.append(r)
            if n % 200000 == 0:
                print('screened', n, 'hits', len(hits), flush=True)
    conn.executemany("insert into hitall values (?,?,?)", hits)
    conn.commit()
    print('screened', n, 'hits', len(hits), 'units', len({(m, u) for m, u, _ in hits}))

if __name__ == '__main__':
    main()
