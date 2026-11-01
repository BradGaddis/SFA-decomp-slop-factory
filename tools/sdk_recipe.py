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


HEADER_BLOB: list[str] = []


def header_blob() -> str:
    """Every header the emitter includes, concatenated once.

    A file-local typedef that a header already provides must NOT be injected: a second
    definition of the same name is a compile error, and the compiler's own headers are the
    authority on what the unit already has.
    """
    if HEADER_BLOB:
        return HEADER_BLOB[0]
    chunks = []
    for d in (ROOT / 'include', ROOT / 'src' / 'sdk'):
        for p in sorted(d.rglob('*')):
            if p.suffix in ('.h', '.inc') and p.is_file():
                try:
                    chunks.append(p.read_text(errors='replace'))
                except OSError:
                    pass
    HEADER_BLOB.append('\n'.join(chunks))
    return HEADER_BLOB[0]


def file_scope_defines(text):
    """[(name, block)] for the #define blocks a source declares, continuations joined."""
    out = []
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        line = lines[i]
        if line.startswith('#define'):
            block = [line]
            while block[-1].rstrip().endswith('\\') and i + 1 < len(lines):
                i += 1
                block.append(lines[i])
            m = re.match(r'#define\s+([A-Za-z_]\w*)', line)
            if m:
                out.append((m.group(1), '\n'.join(block)))
        i += 1
    return out


def define_injections(text, body):
    """File-local macros the body uses, with the macros they depend on, in file order."""
    need = set()
    defines = file_scope_defines(text)
    changed = True
    words = set(re.findall(r'\b[A-Za-z_]\w*\b', body or ''))
    while changed:
        changed = False
        for name, block in defines:
            if name in need or name not in words:
                continue
            need.add(name)
            words |= set(re.findall(r'\b[A-Za-z_]\w*\b', block))
            changed = True
    return [block for name, block in defines if name in need]


def file_scope_types(text):
    """name -> definition text for the typedefs/tags a source declares at file scope."""
    out = {}
    for m in re.finditer(r'\btypedef\b', text):
        depth = 0
        end = -1
        for i in range(m.start(), len(text)):
            c = text[i]
            if c == '{':
                depth += 1
            elif c == '}':
                depth -= 1
            elif c == ';' and depth == 0:
                end = i
                break
        if end < 0:
            continue
        stmt = text[m.start():end + 1]
        for n in re.findall(r'\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;', stmt):
            out.setdefault(n, stmt)
        # `typedef struct {...} NAME;` - the closing declarator is the name
        for n in re.findall(r'\}\s*([A-Za-z_]\w*)\s*;', stmt):
            out.setdefault(n, stmt)
        # `typedef T (*NAME)(args);` - a function-pointer typedef (OSFont.c's ParseString)
        for n in re.findall(r'\(\s*\*\s*([A-Za-z_]\w*)\s*\)', stmt):
            out.setdefault(n, stmt)
    for m in re.finditer(r'^(?:typedef\s+)?(?:struct|union|enum)\s+([A-Za-z_]\w*)\s*\{', text, re.M):
        end = text.find('};', m.start())
        if end < 0:
            continue
        out.setdefault(m.group(1), text[m.start():end + 2])
    return out


def file_scope_vars(text):
    """name -> declaration text for variables declared at file scope (depth 0)."""
    out = {}
    depth = 0
    cur = ''
    for line in text.splitlines(keepends=True):
        if depth == 0 and line.lstrip().startswith('#'):
            continue
        for ch in line:
            cur += ch
            if ch == '{':
                depth += 1
            elif ch == '}':
                depth -= 1
            elif ch == ';' and depth == 0:
                stmt = cur.strip()
                cur = ''
                if not stmt or stmt.startswith('typedef') or '#' in stmt:
                    continue
                head = stmt.split('=')[0].rstrip().rstrip(';')
                if '(' in head or '}' in head:
                    continue
                names = re.findall(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*(?:,|$)', head)
                for n in names:
                    out.setdefault(n, stmt)
    return out


def scope_injections(text, body, protos):
    """Definitions/externs for the file-local types and variables this unit's code uses.

    A function split out of its translation unit loses every file-scope declaration above
    it. Some of those are types (`MIXChannel`, `STRUCT_TIMELOG`) and some are objects retail
    keeps as a separate split label (`profile`, `ParseString`) - the object must be an
    extern, never a definition, or the unit duplicates data another unit owns.
    """
    words = set(re.findall(r'\b[A-Za-z_]\w*\b', body or ''))
    for p in protos:
        words |= set(re.findall(r'\b[A-Za-z_]\w*\b', p))
    blob = header_blob()
    defined = file_scope_types(text)
    types, externs = [], []
    for name, stmt in defined.items():
        if name not in words or re.search(rf'\b{re.escape(name)}\b', blob):
            continue
        if stmt not in types:
            types.append(stmt)
    variables = file_scope_vars(text)
    for name, stmt in variables.items():
        if name not in words or name in defined:
            continue
        if re.search(rf'\b(?:extern|typedef|struct|union|enum)\b[^;]*\b{re.escape(name)}\b', blob):
            # the header already declares it; a second declaration is legal but pointless
            continue
        d = extern_decl(stmt)
        if d not in externs:
            externs.append(d)
    return types, externs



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
    module = r.get('module') or 'main'
    src = OUT / f'{unit}.c'
    src.write_text(E.emit(ROOT / r['file'], r['funcs'][0], unit, rec,
                          globalise=E.retail_symbol_type(module, unit) == 'T'))
    obj = OUT / f'{unit}.o'
    flags = list(rec.get('flags') or ['-O4,p'])
    cc = rec.get('compiler') or r['compiler']
    ok, log = M.build(src, obj, cc, flags)
    if not ok:
        return {'status': 'compile', 'errs': re.findall(r"undefined identifier '(\w+)'", log),
                'log': [l.strip() for l in log.splitlines() if 'Error' in l][:4]}
    for tool in ('helper_sym.py','retarget_sym.py','privdrop.py'):
        t = ROOT/'tools'/tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj),
                            str(M.unit_paths(module, unit)['retail'])], capture_output=True)
    # The build applies config/<ver>/unit_post.json + autopost after every compile; scoring
    # without the same chain measures the unit before its structural retargets (a private
    # switch table, a pool constant, a table retail keeps under its own name).
    subprocess.run([sys.executable, str(ROOT/'tools'/'autopost.py'), str(obj),
                    str(M.unit_paths(module, unit)['retail'])], capture_output=True)
    s = M.score(module, unit, obj)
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
    # A callee that is only *referenced* (a callback passed by address, `__CARDEraseSector(...,
    # FormatCallback)`) is not a call, so the call scan above misses it and the definition is
    # left undeclared. Any same-file function whose name appears in the body needs a
    # declaration too; retail keeps it as a real function another unit owns.
    for n in alldefs:
        if n != r['funcs'][0] and re.search(rf'\b{re.escape(n)}\b', body or ''):
            refs.add(n)
    rec = {'type': [], 'proto': [], 'extern': [], 'inject': []}
    for line in re.findall(r'^#include\s+[<"][^>"]+[>"]\s*$', text, re.M):
        rec['inject'].append(line)
    for block in define_injections(text, body):
        rec['inject'].append(block)
    for n in sorted(refs):
        rec['proto'].append(proto_for(alldefs[n]))
    rec['type'], rec['extern'] = scope_injections(text, body, rec['proto'])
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
