#!/usr/bin/env python3
"""Generate the two `w_cgwall` rule spellings as source variants, and measure them.

The rules are *spelling* rules, so the experiment is a source rewrite with a fixed shape:

  hoist  a pointer parameter becomes `const`, and one load through it is lifted into a
         declared local before its first use - MWCC then hoists that load above the
         callee-save block.
  launder a pointer parameter is renamed to `Xp` and re-declared as a local
         `T *X = (T *)(u32)Xp;` so it takes a callee-saved home in declaration order
         instead of the incoming-parameter block.

Neither rewrite changes behaviour: the cast is the identity, and the hoisted local is the
same load.  Variants are written under scratch/work/w_cgrule/src and measured through
`unit_sections.one`, whose verdict is the install bar.

    python3 tools/w_cgrule_variants.py --unit mb10a:fn_18_36A0 --class hoist
    python3 tools/w_cgrule_variants.py --unit m4:fn_8_2FB4 --class launder --measure
    python3 tools/w_cgrule_variants.py --from-db --class launder --measure
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_cgrule"
SRC = WORK / "src"

DDL = """
CREATE TABLE IF NOT EXISTS w_cgrule_try (
  ts REAL, unit TEXT, variant TEXT, src TEXT, compiler TEXT, flags TEXT,
  built INT, rc INT, pct REAL, note TEXT, PRIMARY KEY(unit, variant))
"""

_IDENT = r"[A-Za-z_]\w*"
_DECL = re.compile(
    rf"^\s*(?:const\s+)?{_IDENT}(?:\s*\*+\s*|\s+){_IDENT}"
    rf"(?:\s*\[[^\]]*\])?\s*(?:=.*)?;\s*$")
_KEYWORDS = ("if", "return", "while", "for", "do", "switch", "else", "goto",
             "break", "continue", "case", "default")


def _db():
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute(DDL)
    return conn


def _split_params(raw: str) -> list[str]:
    out, depth, cur = [], 0, []
    for ch in raw:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if "".join(cur).strip():
        out.append("".join(cur).strip())
    return out


def _param_info(param: str) -> dict | None:
    m = re.search(rf"({_IDENT})\s*(\[[^\]]*\])?\s*$", param)
    if not m:
        return None
    name = m.group(1)
    type_part = param[:m.start(1)].strip()
    if not type_part:
        return None
    ptr = "*" in type_part
    base = re.sub(r"\b__restrict\b", "", type_part)
    base = re.sub(r"\s+", " ", base).strip()
    if ptr and not base.rstrip().endswith("*"):
        base = base.rstrip() + " *"
    return dict(full=param, name=name, type=type_part, base=base, ptr=ptr)


def _decl_block(text: str, body_start: int) -> int:
    """Index (in body lines) of the first statement after the declaration block."""
    lines = text[body_start:].splitlines(keepends=True)
    i = 0
    while i < len(lines):
        s = lines[i].strip()
        if not s or s.startswith("/*") or s.startswith("//") or s.startswith("*"):
            i += 1
            continue
        if s.split()[0] in _KEYWORDS or s.startswith("#"):
            break
        if _DECL.match(lines[i]) or _DECL.match(s):
            i += 1
            continue
        break
    return i


def _replace_word(text: str, name: str, repl: str) -> str:
    return re.sub(rf"\b{re.escape(name)}\b", repl, text)


def _signature(text: str):
    m = re.search(r"^([A-Za-z_][\w \t\*]*?)\b(\w+)\s*\(([^;{}]*)\)\s*\{", text, re.M | re.S)
    return m


# ---------------------------------------------------------------- laundering

def _launder(text: str, indices: list[int], position: str) -> str:
    m = _signature(text)
    if not m:
        return text
    params = _split_params(m.group(3))
    infos = [_param_info(p) for p in params]
    sel = [i for i in indices if i < len(infos) and infos[i] and infos[i]["ptr"]]
    if not sel:
        return text
    new_params = []
    for i, p in enumerate(params):
        pi = infos[i]
        new_params.append(p[:p.rfind(pi["name"])] + pi["name"] + "p"
                          if i in sel else p)
    new_sig = ", ".join(new_params)
    text = text[:m.start(3)] + new_sig + text[m.end(3):]
    brace = text.index("{", m.start(3) + len(new_sig))
    body_start = brace + 1
    stop = _decl_block(text, body_start)
    head = text[:body_start]
    lines = text[body_start:].splitlines(keepends=True)
    at = position if isinstance(position, int) else (0 if position == "top" else stop)
    at = max(0, min(at, len(lines)))
    # Only the declarations *above* the new local need the raw parameter name: they are
    # initialised before the laundered local exists.  Statements keep the local name, which
    # is what forces the compiler to allocate it a callee-saved home (w_cgwall's proof).
    for j in range(at):
        for i in sel:
            lines[j] = _replace_word(lines[j], infos[i]["name"], infos[i]["name"] + "p")
    decls = []
    for i in sel:
        pi = infos[i]
        t = pi["base"].rstrip()
        sep = "" if t.endswith("*") else " "
        decls.append(f"    {t}{sep}{pi['name']} = ({t})(u32){pi['name']}p;\n")
    lines[at:at] = decls
    return head + "".join(lines)


# ---------------------------------------------------------------- hoisting

def _struct_fields(text: str) -> dict[tuple[str, str], str]:
    """(struct name, field) -> declared field type, for the typedefs in this source."""
    out: dict[tuple[str, str], str] = {}
    for m in re.finditer(r"typedef\s+struct\s+(\w*)\s*\{([^}]*)\}\s*(\w+)\s*;", text, re.S):
        tag, body, name = m.group(1) or m.group(3), m.group(2), m.group(3)
        for line in body.splitlines():
            f = re.match(rf"^\s*([A-Za-z_]\w*(?:\s*\*+)?)\s+({_IDENT})\s*(?:\[[^\]]*\])?\s*;",
                         line)
            if f:
                out[(name, f.group(2))] = f.group(1).strip()
                out.setdefault((tag, f.group(2)), f.group(1).strip())
    return out


def _load_sites(text: str, body_start: int, params: list[dict],
                fields: dict) -> list[tuple[int, str, str, int]]:
    """(text offset, expression, value type, param index) for loads through a pointer param."""
    out = []
    window = text[body_start:body_start + 1200]
    for idx, p in enumerate(params):
        pi = _param_info(p)
        if not pi or not pi["ptr"]:
            continue
        name = re.escape(pi["name"])
        base_struct = pi["base"].replace("*", "").strip().split()[-1]
        for m in re.finditer(rf"\b{name}->({_IDENT})\b", window):
            ftype = fields.get((base_struct, m.group(1)))
            if ftype:
                out.append((m.start(), m.group(0), ftype, idx))
        for m in re.finditer(rf"\*\(\s*([A-Za-z_]\w*(?:\s*\*+)?)\s*\)\s*\(\s*{name}"
                             rf"(?:\s*[-+]\s*[^)]+)?\)", window):
            vtype = re.sub(r"\s+", " ", m.group(1)).strip()
            if vtype.endswith("*"):
                vtype = vtype[:-1].strip()     # `*(u8 *)` yields `u8`, not `u8 *`
            out.append((m.start(), m.group(0), vtype, idx))
    out.sort()
    # Deduplicate identical expressions, keep textual order.
    seen, uniq = set(), []
    for row in out:
        if row[1] in seen:
            continue
        seen.add(row[1])
        uniq.append(row)
    return uniq


def _hoist_init(text: str) -> dict[str, str]:
    """Fold a first-statement assignment into its declaration, the proof's exact shape.

    `s32 id; id = arg0->f0;` becomes `s32 id = arg0->f0;` with `arg0` const.  That is the
    declared-local-initialised-from-the-pointer form MWCC hoists; adding a separate `t`
    also moves the load but leaves the assignment behind.
    """
    out = {}
    m = _signature(text)
    if not m:
        return out
    params = _split_params(m.group(3))
    infos = [_param_info(p) for p in params]
    body_start = m.end()
    stop = _decl_block(text, body_start)
    lines = text[body_start:].splitlines(keepends=True)
    decl_names = {}
    for i in range(stop):
        d = re.match(rf"^\s*([A-Za-z_]\w*(?:\s*\*+)?)\s+({_IDENT})\s*;\s*$", lines[i])
        if d:
            decl_names[d.group(2)] = (i, d.group(1).strip())
    for n, i in enumerate(range(stop, min(stop + 10, len(lines)))):
        asg = re.match(rf"^\s*({_IDENT})\s*=\s*(.+);\s*$", lines[i])
        if not asg:
            continue
        name, rhs = asg.group(1), asg.group(2).strip()
        if name not in decl_names:
            continue
        pidx = None
        for idx, pi in enumerate(infos):
            if pi and pi["ptr"] and re.search(rf"\b{re.escape(pi['name'])}\b", rhs):
                pidx = idx
                break
        if pidx is None:
            continue
        new_params = []
        for j, p in enumerate(params):
            pi = infos[j]
            if j == pidx and pi and not re.search(r"\bconst\b", pi["type"]):
                new_params.append(p.replace(pi["type"], "const " + pi["type"], 1))
            else:
                new_params.append(p)
        sig = ", ".join(new_params)
        text2 = text[:m.start(3)] + sig + text[m.end(3):]
        brace = text2.index("{", m.start(3) + len(sig))
        bs = brace + 1
        stop2 = _decl_block(text2, bs)
        body = text2[bs:].splitlines(keepends=True)
        if i >= len(body):
            continue
        di, dtype = decl_names[name]
        if di >= len(body):
            continue
        body[di] = f"    {dtype} {name} = {rhs};\n"
        del body[i]
        # Recompute the assignment index after the declaration rewrite (same length class,
        # but deletion shifts only later lines, and di < i for a first-statement use).
        out[f"hoist_init_{n}"] = text2[:bs] + "".join(body)
    return out


def _hoist(text: str, site) -> str:
    off, expr, vtype, pidx = site
    m = _signature(text)
    params = _split_params(m.group(3))
    infos = [_param_info(p) for p in params]
    if pidx >= len(infos) or not infos[pidx]:
        return text
    target = infos[pidx]
    # Make the parameter const.
    new_params = []
    for i, p in enumerate(params):
        pi = infos[i]
        if i == pidx and pi and not re.search(r"\bconst\b", pi["type"]):
            new_params.append(p.replace(pi["type"], "const " + pi["type"], 1))
        else:
            new_params.append(p)
    new_sig = ", ".join(new_params)
    text = text[:m.start(3)] + new_sig + text[m.end(3):]
    brace = text.index("{", m.start(3) + len(new_sig))
    body_start = brace + 1
    stop = _decl_block(text, body_start)
    lines = text[body_start:].splitlines(keepends=True)
    decl = f"    {vtype} t = {expr};\n"
    lines[stop:stop] = [decl]
    body = "".join(lines)
    decl_end = body.index(decl) + len(decl)
    before, after = body[:decl_end], body[decl_end:]
    if expr not in after:
        return text
    body = before + after.replace(expr, "t", 1)
    cast = target["base"].rstrip()
    body = re.sub(rf"(?<=[(,])\s*{re.escape(target['name'])}\s*(?=[,)])",
                  f"({cast}){target['name']}", body)
    # Declaration and replacement may need the local declared before the first statement
    # that uses it; `stop` is exactly that point.
    body_start2 = body_start
    return text[:body_start2] + body


# ---------------------------------------------------------------- driver

def _measure(unit: str, src: Path, compiler: str, flags: list[str]) -> tuple[int, float]:
    import unit_sections as U  # noqa: PLC0415
    built: list = []
    rc = U.one(unit, str(src), compiler, flags, "", built)
    pct = (built[0].get("score") or {}).get("pct") if built else None
    return rc, float(pct or 0.0)


def _variants(text: str) -> dict[str, str]:
    m = _signature(text)
    if not m:
        return {}
    params = _split_params(m.group(3))
    infos = [_param_info(p) for p in params]
    pointers = [i for i, p in enumerate(infos) if p and p["ptr"]]
    out: dict[str, str] = {}
    m2 = _signature(text)
    stop = _decl_block(text, m2.end()) if m2 else 0
    for label, subset in (("all", pointers), ("first", pointers[:1]),
                          ("last", pointers[-1:]), ("first2", pointers[:2])):
        if not subset:
            continue
        for pos in range(stop + 1):
            try:
                body = _launder(text, subset, pos)
            except Exception:  # noqa: BLE001
                continue
            if body != text:
                out[f"launder_{label}_i{pos}"] = body
    fields = _struct_fields(text)
    body_start = m.end()
    try:
        sites = _load_sites(text, body_start, params, fields)
    except Exception:  # noqa: BLE001
        sites = []
    for n, site in enumerate(sites[:6]):
        try:
            body = _hoist(text, site)
        except Exception:  # noqa: BLE001
            continue
        if body != text and body not in out.values():
            out[f"hoist_{n}_{site[1].replace(' ', '')[:14].translate(str.maketrans('*>()[]+', '_______'))}"] = body
    try:
        out.update(_hoist_init(text))
    except Exception:  # noqa: BLE001
        pass
    return out


def _rows_from_db(conn, unit=None):
    rows = []
    if unit:
        r = conn.execute("select unit, src, compiler, flags, class from w_cgrule_scan "
                         "where unit=?", (unit,)).fetchone()
        if r:
            rows.append(dict(unit=r[0], src=r[1], compiler=r[2], flags=r[3], klass=r[4]))
        return rows
    for unit, src, comp, flags, klass in conn.execute(
            "select unit, src, compiler, flags, class from w_cgrule_scan"):
        rows.append(dict(unit=unit, src=src, compiler=comp, flags=flags, klass=klass))
    return rows


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", default=None)
    ap.add_argument("--src", default=None)
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--class", dest="klass", default=None, choices=[None, "hoist", "launder"])
    ap.add_argument("--from-db", action="store_true")
    ap.add_argument("--measure", action="store_true")
    a = ap.parse_args()

    conn = _db()
    rows = _rows_from_db(conn, a.unit)
    if not rows:
        print("no scan rows", file=sys.stderr)
        return 2
    if a.src and len(rows) == 1:
        rows[0]["src"] = a.src
    if a.compiler and len(rows) == 1:
        rows[0]["compiler"] = a.compiler
    if a.flags and len(rows) == 1:
        rows[0]["flags"] = a.flags

    if a.klass:
        ok_classes = ("prologue_hoist", "both", "save_shape") if a.klass == "hoist" \
            else ("home_permutation",)
        rows = [r for r in rows if r["klass"] in ok_classes]
    if not rows:
        print("no rows after class filter", file=sys.stderr)
        return 2

    manifest = []
    ts = time.time()
    for row in rows:
        src = Path(row["src"])
        if not src.is_absolute():
            src = ROOT / src
        if not src.is_file():
            continue
        text = src.read_text(errors="replace")
        variants = _variants(text)
        if a.klass:
            variants = {k: v for k, v in variants.items() if k.startswith(a.klass)}
        module, _, stem = row["unit"].rpartition(":")
        odir = SRC / f"{module or 'main'}__{stem}"
        odir.mkdir(parents=True, exist_ok=True)
        for name, body in variants.items():
            path = odir / f"{name}.c"
            path.write_text(body)
            if not a.measure:
                print(f"{row['unit']:24s} {name:26s} -> {path.relative_to(ROOT)}")
                continue
            rc, pct = _measure(row["unit"], path, row["compiler"],
                               (row["flags"] or "").split())
            conn.execute("insert or replace into w_cgrule_try values (?,?,?,?,?,?,?,?,?,?)",
                         (ts, row["unit"], name, str(path), row["compiler"], row["flags"],
                          1 if pct else 0, rc, pct, ""))
            print(f"{row['unit']:24s} {name:26s} {pct:6.2f}% rc={rc}"
                  f"{' INSTALLABLE' if rc == 0 else ''}")
            if rc == 0:
                manifest.append(dict(unit=row["unit"], src=str(path),
                                     compiler=row["compiler"],
                                     flags=(row["flags"] or "").split()))
    conn.commit()
    conn.close()
    if a.measure:
        mpath = WORK / "manifest.json"
        old = json.loads(mpath.read_text()) if mpath.is_file() else []
        seen = {(e["unit"], e["src"]) for e in old}
        old += [e for e in manifest if (e["unit"], e["src"]) not in seen]
        mpath.write_text(json.dumps(old, indent=1))
        print(f"manifest: {mpath} ({len(manifest)} new installable, {len(old)} total)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
