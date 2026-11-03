#!/usr/bin/env python3
"""w_rel5 flag lattice recheck: every recorded high-scoring source for a slice unit,
re-measured under the flag axes this project had not tried.

Two flags are new to this wave and each closes units on its own:
  -Cpp_exceptions off   drops extab/extabindex (5 m4 units were byte-exact all along)
  -opt noloop           stops loop-invariant motion; retail has none, and -O4 hoists a
                        switch's case constants out of the loop and shifts everything

The recorded percentages in the scoring tables come from waves that never tried either,
so the whole >=80% population is re-measured rather than trusted.
"""
import json
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

ROOT = Path('/var/home/brad/Projects/starfox-decomp-v5')
PROJ = ROOT / 'scratch/data/project.db'
OUT = Path('/var/tmp/w_rel5/recheck.db')
SL = {'m4', 'm2', 'm3', 'm10', 'mbg0', 'mbg1', 'mbg2'}

TABLES = {
    'wide_score': ('module', 'unit', 'pct', 'src'),
    'reloclass': ('module', 'unit', 'pct', 'src'),
    'shortpath': ('module', 'unit', 'pct', 'src'),
    'lift_score': ('module', 'unit', 'pct', 'src'),
    'w_pool_score': ('module', 'unit', 'pct', 'src'),
    'split_score': ('module', 'unit', 'pct', 'src'),
    'w_mbg2_score': ('module', 'unit', 'pct', 'src'),
    'poolfam_score': ('module', 'unit', 'pct', 'src'),
    'wm5_measure': ('module', 'unit', 'pct', 'src'),
    'w_ataddr_score': ('module', 'unit', 'pct', 'src'),
    'w_m89_measure': ('module', 'unit', 'pct', 'src'),
    'savereg_rescore': ('module', 'unit', 'pct', 'src'),
}
FLAGS = [
    ['-O4,p', '-Cpp_exceptions', 'off'],
    ['-O4,p', '-opt', 'noloop'],
    ['-O4,p', '-opt', 'noloop', '-Cpp_exceptions', 'off'],
    ['-O4,p', '-opt', 'noloop', '-use_lmw_stmw', 'off', '-Cpp_exceptions', 'off'],
    ['-O3,p', '-opt', 'noloop', '-Cpp_exceptions', 'off'],
]


def collect():
    db = sqlite3.connect(PROJ)
    want = {(m, n) for m, n in db.execute("select module,name from unit where status='asm'")}
    got = {}
    for t, (cm, cu, cp, cs) in TABLES.items():
        try:
            rows = db.execute(f"select {cm},{cu},{cp},{cs} from {t} where {cp} >= 80").fetchall()
        except Exception:
            continue
        for m, u, p, s in rows:
            m = (m or '').split(':')[0]
            u = (u or '').split(':')[-1]
            if (m, u) not in want or not s:
                continue
            if not Path(s).is_file():
                continue
            got.setdefault((m, u), {}).setdefault(s, p)
    return got


def _one(args):
    m, u, s = args
    sys.path.insert(0, str(ROOT / 'tools'))
    sys.path.insert(0, str(ROOT / 'tools/mcp'))
    sys.path.insert(0, '/var/tmp/w_rel5')
    from q import score
    out = []
    for fl in FLAGS:
        try:
            r = score(m, u, s, 'GC/1.3', fl)
        except Exception:
            continue
        if r.get('pct') is None:
            continue
        out.append((m, u, s, ' '.join(fl), r['pct'], 1 if r.get('ok') else 0,
                    1 if r.get('reloc_equal') else 0, json.dumps(r.get('extra_sections'))))
    return out


def main():
    got = collect()
    todo = [(m, u, s) for (m, u), d in got.items() for s in d]
    print('units', len(got), 'sources', len(todo), flush=True)
    conn = sqlite3.connect(OUT, timeout=120)
    conn.executescript("drop table if exists r;"
                       "create table r (module text, unit text, src text, flags text, pct real,"
                       " ok int, reloc int, extra text);")
    n = 0
    with ProcessPoolExecutor(max_workers=3) as ex:
        futs = {ex.submit(_one, t): t for t in todo}
        for f in as_completed(futs):
            try:
                rs = f.result()
            except Exception:
                continue
            for r in rs:
                conn.execute("insert into r values (?,?,?,?,?,?,?,?)", r)
                if r[5] and r[6] and r[7] == '[]':
                    print('EXACT', r, flush=True)
            n += 1
            if n % 25 == 0:
                conn.commit()
                print('done', n, flush=True)
    conn.commit()
    for row in conn.execute("select module,unit,max(pct),src,flags from r group by module,unit "
                            "order by max(pct) desc limit 20"):
        print(row)
    print('exact', conn.execute("select count(*) from r where ok=1 and reloc=1 and extra='[]'").fetchone()[0])


if __name__ == '__main__':
    main()
