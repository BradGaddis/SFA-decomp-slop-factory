#!/usr/bin/env python3
"""w_rel5 corpus sweep v2: submit/complete so one wedged compile cannot stall the wave.

Every finished item is committed immediately (`as_completed`), so the table is always a
true record of what has been measured and a restart resumes where it stopped.
"""
import argparse
import json
import signal
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

ROOT = Path('/var/home/brad/Projects/starfox-decomp-v5')
PROJ = ROOT / 'scratch' / 'data' / 'project.db'
HARV = Path('/var/tmp/w_rel5/harvest.db')
COMPILERS = ['GC/1.3']
FLAGS = ['-O4,p']
ITEM_TIMEOUT = 90


class Timeout(Exception):
    pass


def _alarm(signum, frame):
    raise Timeout()


def work(args):
    module, unit, src, sha = args
    signal.signal(signal.SIGALRM, _alarm)
    signal.alarm(ITEM_TIMEOUT)
    sys.path.insert(0, str(ROOT / 'tools'))
    sys.path.insert(0, str(ROOT / 'tools/mcp'))
    out = []
    try:
        from handlers import lanes
        for comp in COMPILERS:
            try:
                r = lanes.unit_score(f'{module}:{unit}', src, comp, list(FLAGS))
            except Exception as e:
                out.append((module, unit, src, sha, comp, '[]', 0, None, 0, 0, '[]',
                            str(e)[:200], time.time()))
                continue
            out.append((module, unit, src, sha, comp, json.dumps(r.get('flags')),
                        1 if r.get('built') else 0, r.get('pct'),
                        1 if r.get('ok') else 0, 1 if r.get('reloc_equal') else 0,
                        json.dumps(r.get('extra_sections')), (r.get('error') or '')[:300],
                        time.time()))
    except Timeout:
        out.append((module, unit, src, sha, 'timeout', '[]', 0, None, 0, 0, '[]',
                    'timeout', time.time()))
    finally:
        signal.alarm(0)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('--limit', type=int, default=0)
    args = ap.parse_args()
    conn = sqlite3.connect(PROJ, timeout=120)
    conn.executescript("""
    create table if not exists w_rel5_score (
      module text, unit text, src text, sha text, compiler text, flags text,
      built int, pct real, ok int, reloc int, extra text, err text, ts real,
      primary key (module, unit, sha, compiler));
    create table if not exists w_rel5_hit (
      module text, unit text, src text, sha text, compiler text, flags text,
      pct real, reloc int, extra text, ts real,
      primary key (module, unit, sha, compiler));
    create table if not exists w_rel5_lane (
      ts real, module text, unit text, bytes int, how text, src text,
      pct real, verdict text, note text);
    """)
    conn.commit()
    h = sqlite3.connect(HARV)
    done = {(m, u, s, c) for m, u, s, c in
            conn.execute("select module,unit,sha,compiler from w_rel5_score")}
    rows = [r for r in h.execute("select unit, module, path, sha from cand")]
    rows = [r for r in rows if '/w_convnode/' not in r[2]]
    from collections import Counter
    cnt = Counter((r[1], r[0]) for r in rows)
    order = {k: i for i, (k, _) in enumerate(sorted(cnt.items(), key=lambda kv: kv[1]))}
    rows.sort(key=lambda r: (order[(r[1], r[0])], r[3]))
    todo, seenu = [], Counter()
    for unit, module, path, sha in rows:
        if not Path(path).is_file():
            continue
        k = (module, unit)
        if seenu[k] >= 40:
            continue
        if (module, unit, sha, COMPILERS[0]) in done or (module, unit, sha, COMPILERS[-1]) in done:
            continue
        seenu[k] += 1
        todo.append((module, unit, path, sha))
    if args.limit:
        todo = todo[:args.limit]
    print('todo', len(todo), flush=True)
    n = 0
    with ProcessPoolExecutor(max_workers=args.jobs) as ex:
        futs = {ex.submit(work, t): t for t in todo}
        for f in as_completed(futs):
            try:
                res = f.result()
            except Exception as e:
                conn.execute("insert or replace into w_rel5_score values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                             (*futs[f], 'crash', '[]', 0, None, 0, 0, '[]', str(e)[:200], time.time()))
                continue
            conn.executemany(
                "insert or replace into w_rel5_score values (?,?,?,?,?,?,?,?,?,?,?,?,?)", res)
            for r in res:
                if r[7] is not None and r[8] and r[9] and r[10] == '[]':
                    conn.execute("insert or replace into w_rel5_hit values (?,?,?,?,?,?,?,?,?,?)",
                                 (r[0], r[1], r[2], r[3], r[4], r[5], r[7], r[9], r[10], time.time()))
                    print('HIT', r[0], r[1], r[4], r[2], flush=True)
            n += 1
            if n % 50 == 0:
                conn.commit()
                print('scored', n, flush=True)
    conn.commit()
    print('done', n, 'hits', conn.execute("select count(*) from w_rel5_hit").fetchone()[0])


if __name__ == '__main__':
    main()
