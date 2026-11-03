#!/usr/bin/env python3
"""w_rel5 lab: seed body + systematic source/flag variants -> exact or nothing.

Every unit in this slice lands 1-3 decisions away from retail (a register home, a
declaration order, a loop-invariant hoist).  This runs the *reusable* part of that search
so a wave does not hand-permute one unit at a time:

  flags   the whole compiler flag space that matters for REL units, including
          `-opt noloop` (retail has no loop-invariant motion; the default -O4 hoists case
          constants out of a switch-in-loop and scrambles the whole function)
  source  declaration order (all permutations of the top-of-function declarations),
          s32/u32 swaps on index-like locals, split-initialisation vs initialise-in-place

    python3 rel5_lab.py <module:unit> <seed.c> [--jobs 3] [--quick]
"""
import argparse
import itertools
import re
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path('/var/home/brad/Projects/starfox-decomp-v5')
LAB = Path('/var/tmp/w_rel5/lab')

FLAGSETS = [
    ['-O4,p'],
    ['-O4,p', '-opt', 'noloop'],
    ['-O4,p', '-Cpp_exceptions', 'off'],
    ['-O4,p', '-opt', 'noloop', '-Cpp_exceptions', 'off'],
    ['-O4,p', '-use_lmw_stmw', 'off'],
    ['-O4,p', '-opt', 'noloop,use_lmw_stmw=off'] if False else ['-O4,p', '-opt', 'noloop', '-use_lmw_stmw', 'off'],
    ['-O3,p'],
    ['-O4,s'],
    ['-O2,p'],
]
QUICK_FLAGS = [['-O4,p'], ['-O4,p', '-opt', 'noloop'], ['-O4,p', '-Cpp_exceptions', 'off']]


def decl_block(text):
    """Split a function body into (prefix, decls, rest) where decls are leading declarations."""
    lines = text.splitlines(keepends=True)
    m = re.search(r'^[A-Za-z_].*\b(\w+)\([^;]*\)\s*\{\s*$', text, re.M)
    if not m:
        return None
    start = text.index(m.group(0)) + len(m.group(0))
    head, tail = text[:start], text[start:]
    del lines
    tl = tail.splitlines(keepends=True)
    decls, i = [], 0
    while i < len(tl):
        if re.match(r'^\s{4}([A-Za-z_][\w \*]*;)\s*$', tl[i]):
            decls.append(tl[i])
            i += 1
        else:
            break
    return head, decls, ''.join(tl[i:])


def variants(src: str):
    out = {'seed': src}
    parts = decl_block(src)
    if not parts:
        return out
    head, decls, rest = parts
    # declaration order permutations (cap: 4 decls -> 24)
    names = [re.sub(r'^\s+|\s*;.*$', '', d).split()[-1].lstrip('*') for d in decls]
    uniq = list(dict.fromkeys(names))
    if 1 < len(uniq) <= 4:
        for perm in itertools.permutations(range(len(decls))):
            body = head + ''.join(decls[i] for i in perm) + rest
            out['ord' + ''.join(str(i) for i in perm)] = body
    # s32 <-> u32 swaps
    for i, d in enumerate(decls):
        if re.search(r'\bs32\b', d):
            nd = list(decls)
            nd[i] = d.replace('s32', 'u32')
            out[f'u{i}'] = head + ''.join(nd) + rest
        if re.search(r'\bu32\b', d):
            nd = list(decls)
            nd[i] = d.replace('u32', 's32')
            out[f's{i}'] = head + ''.join(nd) + rest
    # split initialisation: `T x = expr;` -> `T x; x = expr;` (before the first loop)
    split = []
    for d in decls:
        m = re.match(r'^(\s+)([^=]+?)\s*=\s*(.+);\s*$', d)
        if m:
            split.append(f"{m.group(1)}{m.group(2)};\n")
            split.append(f"{m.group(1)}{m.group(3)};\n")
        else:
            split.append(d)
    out['split'] = head + ''.join(split) + rest
    return out


def _score(args):
    module, stem, path, comp, flags = args
    import sys as _s
    _s.path.insert(0, str(ROOT / 'tools'))
    _s.path.insert(0, str(ROOT / 'tools/mcp'))
    _s.path.insert(0, '/var/tmp/w_rel5')
    from q import score
    try:
        r = score(module, stem, path, comp, list(flags))
    except Exception as e:
        return (path, comp, ' '.join(flags), None, False, False, str(e)[:80])
    return (path, comp, ' '.join(flags), r.get('pct'), bool(r.get('ok')),
            bool(r.get('reloc_equal')), str(r.get('extra_sections')))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('unit')
    ap.add_argument('seed')
    ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('--quick', action='store_true')
    ap.add_argument('--timeout', type=int, default=0)
    args = ap.parse_args()
    module, _, stem = args.unit.rpartition(':')
    src = Path(args.seed).read_text()
    LAB.mkdir(parents=True, exist_ok=True)
    vdir = LAB / f'{module}__{stem}'
    vdir.mkdir(exist_ok=True)
    vs = variants(src)
    flagsets = QUICK_FLAGS if args.quick else FLAGSETS
    tasks = []
    for name, text in vs.items():
        p = vdir / f'{name}.c'
        if not p.is_file() or p.read_text() != text:
            p.write_text(text)
        for fl in flagsets:
            tasks.append((module, stem, str(p), 'GC/1.3', fl))
    print('variants', len(vs), 'tasks', len(tasks), flush=True)
    hits = []
    best = (0, None)
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=args.jobs) as ex:
        for res in ex.map(_score, tasks, chunksize=4):
            path, comp, fl, pct, ok, reloc, extra = res
            if pct is not None and pct > best[0]:
                best = (pct, path, fl, extra)
            if ok and reloc and extra == '[]':
                hits.append(res)
                print('EXACT', args.unit, Path(path).name, comp, fl, flush=True)
            if args.timeout and time.time() - t0 > args.timeout:
                break
    print('best', best)
    print('hits', len(hits))
    if hits:
        print(hits[0])


if __name__ == '__main__':
    main()
