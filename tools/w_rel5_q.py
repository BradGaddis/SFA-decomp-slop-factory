#!/usr/bin/env python3
"""w_rel5 quick iteration: compile+score source variants for one unit, then diff the best.

    python3 q.py <module:unit> <src...> [--flags -O4,p]
    python3 q.py <module:unit> --dir <dir>
"""
import sys
import tempfile, os
from pathlib import Path

ROOT = Path('/var/home/brad/Projects/starfox-decomp-v5')
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/mcp'))
sys.path.insert(0, str(ROOT / 'tools/mcp/handlers'))
import insn_diff  # noqa
import match as M  # noqa
import paths  # noqa


def score(module, stem, src, comp, flags):
    retail = M.unit_paths(module, stem)['retail']
    opts = M.with_module_flags(module, list(flags))
    os.environ.setdefault('TMPDIR', '/var/tmp/w_rel5/tmp')
    Path('/var/tmp/w_rel5/tmp').mkdir(parents=True, exist_ok=True)
    tempfile.tempdir = '/var/tmp/w_rel5/tmp'
    obj = Path(tempfile.mkdtemp(prefix='q-')) / f'{module}__{stem}.o'
    ok, log, used = M.build_like_install(Path(src), obj, comp, opts, retail)
    if not ok:
        return {'built': False, 'error': log, 'obj': obj}
    r = M.score(module, stem, obj=obj)
    r['built'] = True
    r['obj'] = obj
    r['flags'] = used
    return r


def main():
    unit = sys.argv[1]
    args = sys.argv[2:]
    flags = ['-O4,p']
    comp = 'GC/1.3'
    if '--flags' in args:
        i = args.index('--flags')
        flags = args[i + 1].split()
        args = args[:i] + args[i + 2:]
    if '--compiler' in args:
        i = args.index('--compiler')
        comp = args[i + 1]
        args = args[:i] + args[i + 2:]
    if args and args[0] == '--dir':
        srcs = sorted(str(p) for p in Path(args[1]).glob('*.c*'))
    else:
        srcs = args
    module, _, stem = unit.rpartition(':')
    if not stem:
        module, stem = 'main', unit
    best = None
    for s in srcs:
        r = score(module, stem, s, comp, flags)
        pct = r.get('pct')
        print(f"{str(pct):>8} reloc={r.get('reloc_equal')} ok={r.get('ok')} "
              f"extra={r.get('extra_sections')} {s}", flush=True)
        if not r.get('built'):
            print('   build: ' + (r.get('error') or '')[:600].replace('\n', ' | '), flush=True)
        if pct is not None and (best is None or pct > best[0]):
            best = (pct, s, r)
    if best:
        print(f"--- best {best[1]} {best[0]}%")
        retail = M.unit_paths(module, stem)['retail']
        print(insn_diff.align(best[2]['obj'], retail, context=2))


if __name__ == '__main__':
    main()
