#!/usr/bin/env python3
"""Derive the sdk_emit recipe for a unit whose SDK body does not compile or match as-is.

An SDK function refers to its library's own private objects and helpers. Those are externs whose
retail name is a split label, prototypes whose signature must be re-declared after a #define, or
bodies retail inlined into the unit. Working that out by hand is what made an SDK wave take an
afternoon for 45 units; this derives it:

* every same-file static the body references becomes an extern (retail owns that data),
* every same-file function it calls becomes an extern prototype first,
* then it hill-climbs: swapping a prototype for a `static inline` definition whenever the score
  improves, because retail inlined that callee into the unit,
* and it resolves undefined identifiers as the compiler reports them (a type definition is
  injected, a variable declaration becomes an extern).

    python3 tools/sdk_recipe.py --units fn_8014773C fn_80153250
    python3 tools/sdk_recipe.py --all --out /var/tmp/recipes.json

The output is the recipe file `tools/sdk_emit.py --recipes` consumes, so the emitter reproduces
every fix without a hand-edited source.

* every same-file static the target body references -> extern (retail owns the data)
* every same-file function the body calls (transitively) -> extern prototype first
* then hill-climb: replace a prototype with a `static inline` definition while it improves
  the score (retail inlined that callee into the unit).
"""
import json, re, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import match as M
import sdk_emit as E

RUNS = {r['units'][0]: r for r in json.loads((ROOT/'build/scratch/sdk_scan/runs.json').read_text())['runs']
        if len(r['units']) == 1}
OUT = ROOT / "build" / "scratch" / "sdk_recipe"; OUT.mkdir(parents=True, exist_ok=True)


def extract_text(text, func):
    m = re.search(rf'^(?:[A-Za-z_][\w \*]*?\b)?{re.escape(func)}\s*\([^;{{]*\)\s*\{{', text, re.M)
    if not m:
        return None
    start = text.rfind('\n', 0, m.start()) + 1
    depth = 0; j = m.end() - 1
    while j < len(text):
        if text[j] == '{': depth += 1
        elif text[j] == '}':
            depth -= 1
            if depth == 0: return text[start:j+1]
        j += 1
    return None


def file_defs(text):
    funcs = {}
    for m in re.finditer(r'^(?:static\s+)?(?:inline\s+)?[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*\([^;{]*\)\s*\{', text, re.M):
        name = m.group(1)
        body = extract_text(text, name)
        if body:
            funcs[name] = body
    return funcs


def find_var(text, name):
    for m in re.finditer(rf'\b{re.escape(name)}\b', text):
        if text.count('{', 0, m.start()) > text.count('}', 0, m.start()):
            continue
        j = m.start() - 1
        while j >= 0 and text[j].isspace():
            j -= 1
        if j >= 0 and text[j] == '}':
            # anonymous struct/union array: include the whole type definition
            depth = 0; k = j
            while k >= 0:
                if text[k] == '}': depth += 1
                elif text[k] == '{':
                    depth -= 1
                    if depth == 0: break
                k -= 1
            tags = list(re.finditer(r'\b(?:struct|union)\b', text[:k]))
            st = tags[-1].start() if tags else k
            pre = text[:st]
            pp = re.search(r'(?:static\s+|const\s+|volatile\s+)*$', pre)
            if pp: st = pp.start()
        else:
            i = m.start(); depth = 0
            while i > 0:
                i -= 1; c = text[i]
                if c in ')]}': depth += 1
                elif c in '([{':
                    if depth > 0: depth -= 1
                elif c == ';' and depth == 0:
                    break
                elif c == '\n' and depth == 0:
                    ls2 = text.rfind('\n', 0, i) + 1
                    if text[ls2:ls2+1] == '#':
                        break
            st = i + 1
        stmt = text[st:]
        semi = 0; depth = 0
        for j2, ch in enumerate(stmt):
            if ch in '({[': depth += 1
            elif ch in ')}]': depth -= 1
            elif ch == ';' and depth == 0:
                semi = j2; break
        if not semi: continue
        stmt = stmt[:semi+1].strip()
        if re.match(r'^(?:static\s+)?(?:const\s+)?(?:volatile\s+)?[\w\s\*]+', stmt) and '#' not in stmt:
            return stmt
    return None


def find_type_def(text, name):
    m = re.search(rf'^#define\s+{re.escape(name)}\b.*', text, re.M)
    if m:
        return m.group(0)
    for m in re.finditer(r'\btypedef\b', text):
        end = text.find(';', m.start())
        if end < 0: continue
        stmt = text[m.start():end+1]
        if re.search(rf'\b{re.escape(name)}\s*;', stmt):
            return stmt
    m = re.search(rf'\b(?:struct|union|enum)\s+{re.escape(name)}\s*\{{', text)
    if m:
        st = m.start()
        if re.search(r'\btypedef\s+$', text[:st]):
            st = text.rfind('typedef', 0, st)
        depth = 0; j = m.end() - 1
        while j < len(text):
            if text[j] == '{': depth += 1
            elif text[j] == '}':
                depth -= 1
                if depth == 0:
                    end = text.find(';', j)
                    return text[st:end+1] if end >= 0 else text[st:j+1]
            j += 1
    return None


def extern_decl(stmt):
    s = stmt.strip().rstrip(';')
    s = re.sub(r'\b(?:static|extern)\s+', '', s)
    depth = 0
    for i, c in enumerate(s):
        if c in '({[': depth += 1
        elif c in ')}]': depth -= 1
        elif c == '=' and depth == 0:
            s = s[:i].rstrip(); break
    return f'extern {s};'


def inline_def(body):
    body = re.sub(r'^static\s+', '', body)
    return 'static inline ' + body


def proto_for(body):
    head = body.split('{')[0].strip()
    head = re.sub(r'\s+(?:static\s+)?inline\b', '', head)
    head = re.sub(r'^static\s+', '', head)
    return head + ';'


def score_recipe(unit, rec):
    r = RUNS[unit]
    src = OUT / f'{unit}.c'
    src.write_text(E.emit(ROOT / r['file'], r['funcs'][0], unit, rec))
    obj = OUT / f'{unit}.o'
    flags = list(rec.get('flags') or ['-O4,p'])
    cc = rec.get('compiler') or r['compiler']
    ok, log = M.build(src, obj, cc, flags)
    if not ok:
        return {'status': 'compile', 'errs': re.findall(r"undefined identifier '(\w+)'", log),
                'log': [l.strip() for l in log.splitlines() if 'Error' in l][:4]}
    for tool in ('helper_sym.py','retarget_sym.py','privdrop.py','jumptable_sym.py','pool_sym.py'):
        t = ROOT/'tools'/tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj),
                            str(M.unit_paths('main', unit)['retail'])], capture_output=True)
    s = M.score('main', unit, obj)
    s['status'] = 'ok' if (s.get('pct') == 100.0 and s.get('reloc_equal')
                           and not s.get('extra_sections')) else 'miss'
    return s


def evaluate(unit, rec, text):
    """Compile+score, resolving undefined identifiers as they appear; returns (rec, score)."""
    rec = json.loads(json.dumps(rec))
    for _ in range(60):
        s = score_recipe(unit, rec)
        if s['status'] != 'compile' or not s['errs']:
            return rec, s
        n = s['errs'][0]
        td = find_type_def(text, n)
        if td and td not in rec['inject']:
            rec['inject'].append(td); continue
        stmt = find_var(text, n)
        if stmt:
            d = extern_decl(stmt)
            if d not in rec['extern']:
                rec['extern'].append(d)
            else:
                return rec, s
            continue
        return rec, s
    return rec, s


def derive(unit):
    r = RUNS[unit]
    text = (ROOT / r['file']).read_text()
    body = extract_text(text, r['funcs'][0])
    alldefs = file_defs(text)
    refs = set(); todo = [body or '']
    while todo:
        src = todo.pop()
        for m in re.finditer(r'\b([A-Za-z_]\w*)\s*\(', src):
            n = m.group(1)
            if n in alldefs and n not in refs and n != r['funcs'][0]:
                refs.add(n); todo.append(alldefs[n])
    rec = {'proto': [], 'extern': [], 'inject': []}
    for line in re.findall(r'^#include\s+[<"][^>"]+[>"]\s*$', text, re.M):
        rec['inject'].append(line)
    for n in sorted(refs):
        rec['proto'].append(proto_for(alldefs[n]))
    rec, best = evaluate(unit, rec, text)
    # hill climb inline decisions
    changed = True
    while changed and best['status'] != 'ok':
        changed = False
        for n, b in sorted(alldefs.items()):
            if n not in refs or inline_def(b) in rec['inject']:
                continue
            trial = json.loads(json.dumps(rec))
            trial['proto'] = ['static ' + re.sub(r'^static\s+', '', p)
                              if p == proto_for(b) else p for p in trial['proto']]
            trial['inject'].append(inline_def(b))
            trec, ts = evaluate(unit, trial, text)
            if ts['status'] == 'ok' or (ts.get('pct') or 0) > (best.get('pct') or 0):
                rec, best, changed = trec, ts, True
                break
    # last resort: inline every referenced function
    if best['status'] != 'ok':
        trial = json.loads(json.dumps(rec))
        trial['proto'] = [re.sub(r'^static\s+', '', p) for p in trial['proto']]
        for n, b in sorted(alldefs.items()):
            if n in refs:
                trial['proto'] = ['static ' + re.sub(r'^static\s+', '', p)
                                  if p == proto_for(b) else p for p in trial['proto']]
                trial['inject'].append(inline_def(b))
        trec, ts = evaluate(unit, trial, text)
        if ts['status'] == 'ok' or (ts.get('pct') or 0) > (best.get('pct') or 0):
            rec, best = trec, ts
    return rec, best


def clean(rec):
    return {k: v for k, v in rec.items() if v}


def main(argv: list[str]) -> int:
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*", default=[])
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--out", default="")
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)
    units = args.units or (list(RUNS) if args.all else [])
    if args.limit:
        units = units[: args.limit]
    if not units:
        print("give --units ... or --all", file=sys.stderr)
        return 1
    path = Path(args.out) if args.out else (ROOT / "build" / "scratch" / "sdk_emit" / "recipes.json")
    path.parent.mkdir(parents=True, exist_ok=True)
    out = json.loads(path.read_text()) if path.is_file() else {}
    for u in units:
        rec, s = derive(u)
        out[u] = clean(rec)
        if s['status'] == 'ok':
            print(f'{u}: OK {RUNS[u]["size"]}B')
        else:
            print(f'{u}: {s["status"]} pct={s.get("pct")} reloc={s.get("reloc_equal")} '
                  f'extra={s.get("extra_sections")} secs={s.get("sections")} errs={s.get("errs")}')
        path.write_text(json.dumps(out, indent=1))
    print(f"{len(units)} recipe(s) -> {path}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
