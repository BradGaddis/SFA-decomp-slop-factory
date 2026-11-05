#!/usr/bin/env python3
"""Assemble one translation unit's source from its cluster's members, then price it.

For every cluster the work is the same three mechanical steps:

  1. members in *address* order (a TU's functions are laid out in the order the
     original source declared them; alphabetical order cost one wave a 703-byte
     image difference),
  2. a body per member: an installed source if the member is matched, otherwise an
     m2c lift of its retail asm,
  3. one preamble (typedefs, externs, structs) with duplicates collapsed, because
     the members were one compilation unit and a repeated typedef is a redeclaration.

`--sweep` then prices the result under a compiler/flag space. Everything extreme
(`--write`) lands under /var/tmp/w_tu2; nothing here installs.

    python3 tools/w_tu2_auto.py --cluster main:auto_fn_800A6ED8_text --write --sweep
    python3 tools/w_tu2_auto.py --all --write --sweep --jobs 3
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import subprocess
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_tu2")
LIFT = WORK / "lift"
TU = WORK / "tu"
CONF = ROOT / "config" / "GF7E01"

EXT_SRC = (".c", ".cp", ".cpp", ".cc")

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_tu2_status (
  cluster TEXT PRIMARY KEY, module TEXT NOT NULL, members TEXT NOT NULL,
  open TEXT NOT NULL, bytes INTEGER NOT NULL, src TEXT, state TEXT NOT NULL,
  best_pct REAL, compiler TEXT, flags TEXT, note TEXT, ts REAL);
"""


def conn():
    c = sqlite3.connect(DB)
    c.executescript(SCHEMA)
    return c


def src_of(module: str, stem: str) -> Path | None:
    d = ROOT / "src" / "GF7E01" / ("" if module == "main" else module)
    for ext in EXT_SRC:
        p = d / f"{stem}{ext}"
        if p.is_file():
            return p
    return None


def members(cluster: str) -> tuple[str, list[str]]:
    c = sqlite3.connect(DB)
    row = c.execute("select module, units from tu_cluster where cluster=?",
                    (cluster,)).fetchone()
    if row:
        return row[0], json.loads(row[1])
    row = c.execute("select module, units from tu_cluster where cluster like ?",
                    (f"%:{cluster}",)).fetchone()
    if not row:
        raise SystemExit(f"no cluster {cluster}")
    return row[0], json.loads(row[1])


def order(module: str, units: list[str]) -> list[str]:
    c = sqlite3.connect(DB)
    starts = {}
    for u in units:
        stem = u.rpartition(":")[2]
        r = c.execute("select text_start from tu_index where module=? and unit=?",
                      (module, stem)).fetchone()
        if r:
            starts[u] = r[0]
        else:
            r = c.execute("select min(address) from function where module=? and unit=?",
                          (module, stem)).fetchone()
            starts[u] = (r[0] if r and r[0] else 0)
    return sorted(units, key=lambda u: starts[u])


# ------------------------------------------------------------------ source split
def strip_linkage(text: str) -> str:
    """Drop `extern "C" { ... }` wrappers: one TU is compiled in one language."""
    lines = text.splitlines()
    out, i, n = [], 0, len(lines)
    while i < n:
        s = lines[i].strip()
        if s.startswith('extern "C"') and s.endswith("{"):
            i += 1
            depth = 1
            while i < n and depth > 0:
                depth += lines[i].count("{") - lines[i].count("}")
                i += 1
            continue
        out.append(lines[i])
        i += 1
    return "\n".join(out)


def split_file_text(text: str) -> tuple[list[str], list[str]]:
    """(declarations, top-level definitions) for a unit source.

    A top-level statement is a definition when a `{ ... }` block closes it and a
    declaration when it ends in `;` without one. Classifying by "which keyword does
    the line start with" is what silently merged a member's whole file into one
    block: `void *fn_12_18FCC(u32, void *);` starts with neither `extern` nor
    `typedef`, yet it declares nothing at all.
    """
    pre: list[str] = []
    defs: list[str] = []
    lines = strip_linkage(strip_comments(text)).splitlines()
    i, n = 0, len(lines)
    while i < n:
        line = lines[i]
        if not line.strip():
            i += 1
            continue
        if line.lstrip().startswith("#"):
            pre.append(line)
            i += 1
            continue
        block: list[str] = []
        depth = 0
        is_def = False
        while i < n:
            block.append(lines[i])
            depth += lines[i].count("{") - lines[i].count("}")
            if "{" in "".join(block):
                is_def = True
            i += 1
            if depth <= 0 and (is_def or block[-1].strip().endswith(";")):
                break
        first = block[0].strip()
        if first.startswith(("typedef", "struct", "union", "enum", "class",
                             "namespace", "using")):
            is_def = False
        (defs if is_def else pre).append("\n".join(block))
    return pre, defs


def norm_decl(line: str) -> str:
    return " ".join(line.split())


def strip_comments(s: str) -> str:
    s = re.sub(r"/\*.*?\*/", "", s)
    s = re.sub(r"//.*$", "", s)
    return s.strip()


SYM = re.compile(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;?\s*$")
TYPEDEF_NAME = re.compile(r"typedef\s+.*?([A-Za-z_]\w*)\s*;$", re.S)


def decl_symbol(line: str) -> str:
    """The name a top-level declaration introduces, '' if it introduces none."""
    s = strip_comments(line)
    if not s.startswith(("extern", "__declspec", "typedef")):
        return ""
    if s.startswith("typedef"):
        m = TYPEDEF_NAME.search(s)
        return m.group(1) if m else ""
    m = SYM.search(s.rstrip(";"))
    return m.group(1) if m else ""


def clean_decl(line: str) -> str:
    """m2c's placeholder declarations, in a form the compiler accepts.

    `M2C_UNK` is m2c's "unknown type"; the only thing a body ever does with such a
    symbol is take its address (`M2C_FIELD(sym, T *, off)`), so an unsized byte
    array is the faithful declaration - and it is what the project's own sources
    use for these labels.
    """
    s = strip_comments(line)
    if not s:
        return ""
    if "M2C_UNK" in s and s.startswith(("extern", "__declspec")):
        sym = decl_symbol(s)
        return f"extern u8 {sym}[];" if sym else ""
    return line.strip()


def assemble(module: str, units: list[str], bodies: dict[str, str]) -> tuple[str, list[str]]:
    """One compilation unit: canonical typedefs, then each member's declarations
    (deduplicated by *name* - the members were one file, so a second declaration is
    a redeclaration and the first one is the one the rest of the TU was written
    against), then the bodies in address order.
    """
    # The project already ships the fixed-width types and m2c's --valid-syntax
    # helpers; a reconstructed TU is a normal TU, so it includes that header
    # instead of redefining them (M2C_BITWISE and the rest then resolve).
    head = ['#include "types.h"']
    shim: list[str] = []
    canon = {"u8", "u16", "s8", "s16", "u32", "s32", "f32", "f64", "u64", "s64",
             "M2C_UNK", "M2C_UNK8", "M2C_UNK16", "M2C_UNK32", "M2C_UNK64",
             "undefined", "undefined1", "undefined2", "undefined4", "BOOL",
             "uint", "NULL", "TRUE", "FALSE", "M2C_FIELD", "M2C_BITWISE"}
    decls: dict[str, str] = {}
    order: list[str] = []
    defs: list[str] = []
    missing: list[str] = []
    # A member's own definition must not also arrive as a prototype from a sibling:
    # they were one file, so the second declaration is a redeclaration, and m2c's
    # unprototyped guess usually disagrees with the definition's real signature.
    defined: set[str] = set()
    protos: list[str] = []
    split: dict[str, tuple[list[str], list[str]]] = {}
    for u in units:
        stem = u.rpartition(":")[2]
        text = bodies.get(stem)
        if text is None:
            missing.append(stem)
            continue
        p, d = split_file_text(text)
        split[stem] = (p, d)
        for block in d:
            head_line = block.splitlines()[0] if block.splitlines() else ""
            m = re.match(r"^\s*[\w\s\*]*(\w+)\s*\(", head_line)
            if m:
                defined.add(m.group(1))
            # a call earlier in the TU would otherwise create an implicit `int f()`
            # and the definition that follows it would be a redeclaration
            if "static" not in head_line and "\"" not in head_line:
                sig = re.sub(r"\{.*$", "", " ".join(block.split()))
                cut = sig.find("(")
                if cut > 0:
                    depth = 0
                    for k in range(cut, len(sig)):
                        if sig[k] == "(":
                            depth += 1
                        elif sig[k] == ")":
                            depth -= 1
                            if depth == 0:
                                sig = sig[:k + 1]
                                break
                    protos.append(f"extern {sig};")
    for u in units:
        stem = u.rpartition(":")[2]
        if stem not in split:
            continue
        p, d = split[stem]
        for line in p:
            s = strip_comments(line)
            if not s or (s.startswith("#include") and "\n" not in s):
                continue
            name = decl_symbol(s)
            if not name:
                key = norm_decl(s)[:80]
                if key not in decls:
                    decls[key] = line
                    order.append(key)
                continue
            if name in canon or name in decls or name in defined:
                continue
            decls[name] = clean_decl(line) or line
            order.append(name)
        defs.extend(d)
    out = ("\n".join(head + shim) + "\n"
           + "\n".join(protos) + "\n"
           + "\n".join(decls[k] for k in order) + "\n\n"
           + "\n\n".join(defs) + "\n")
    return out, missing


PTR_DECL = re.compile(r"^\s*\w+\s*\*\s*(\w+)\s*;", re.M)


def fixup_lift(text: str) -> str:
    """m2c keeps arguments as u32; a pointer-shaped local needs the cast back."""
    text = text.replace("M2C_FIELD(&", "M2C_FIELD(")
    # A label is declared as an unsized array, so `&lbl_X` is a pointer-to-array
    # and cannot initialise a `u8 *`. m2c means the address; the array decays.
    text = re.sub(r"= &(lbl_\w+)", r"= \1", text)
    text = re.sub(r"\(u8 \*\)&(lbl_\w+)", r"\1", text)
    ptrs = set(PTR_DECL.findall(text))
    out = []
    for line in text.splitlines():
        m = re.match(r"^(\s*)(\w+) = arg(\d+);\s*$", line)
        if m and m.group(2) in ptrs and ";" not in m.group(3):
            line = f"{m.group(1)}{m.group(2)} = (u8 *)arg{m.group(3)};"
        else:
            m = re.match(r"^(\s*)(\w+) = (\w+)\((.*)\);\s*$", line)
            if m and m.group(2) in ptrs and ";" not in m.group(3):
                line = f"{m.group(1)}{m.group(2)} = (u8 *){m.group(3)}({m.group(4)});"
            else:
                m = re.match(r"^(\s*)(\w+) = (\w+);\s*$", line)
                if m and m.group(2) in ptrs and m.group(3).startswith("arg"):
                    line = f"{m.group(1)}{m.group(2)} = (u8 *){m.group(3)};"
        out.append(line)
    return "\n".join(out) + "\n"


PTR_TYPE = re.compile(r"^\s*(\w+)\s*\*+\s*(\w+)\s*;", re.M)
FIELD_PTR = re.compile(r"^(\s*M2C_FIELD\([^,]+,\s*)(\w+)(\s*\*\*,\s*[^)]+\)\s*=\s*)(.*);$")


def fix_pointer_types(text: str) -> str:
    """Give m2c's int/pointer mismatches the type the *target* already has.

    m2c types an argument or a field as `u32` and then stores a pointer in it (or
    the reverse), and mwcc refuses the implicit conversion - 90 clusters stall on
    exactly this, and none of it is a decompilation problem: the address is right
    and only the spelling of the type is missing. Casting at the store/assignment
    site is the minimal repair and cannot change codegen (a pointer cast is not an
    instruction).
    """
    ptrs = dict((name, base) for base, name in PTR_TYPE.findall(text))
    out = []
    for line in text.splitlines():
        m = FIELD_PTR.match(line)
        if m:
            base, rhs = m.group(2), m.group(4).strip()
            if not rhs.startswith("(") and ";" not in rhs:
                line = f"{m.group(1)}{base}{m.group(3)}({base} *){rhs};"
            out.append(line)
            continue
        m = re.match(r"^(\s*)(\w+) = (.*);$", line)
        if m and m.group(2) in ptrs and ";" not in m.group(3):
            base, rhs = ptrs[m.group(2)], m.group(3).strip()
            if rhs.startswith("(u8 *)") and base != "u8":
                rhs = "(" + base + " *)" + rhs[len("(u8 *)"):]
            elif not rhs.startswith("("):
                rhs = f"({base} *){rhs}"
            line = f"{m.group(1)}{m.group(2)} = {rhs};"
        out.append(line)
    return "\n".join(out) + "\n"


def lift(module: str, stem: str) -> str | None:
    LIFT.mkdir(parents=True, exist_ok=True)
    out = LIFT / f"{module}__{stem}.c"
    if out.is_file() and out.stat().st_size:
        return out.read_text()
    try:
        p = M.lift(module, stem, out)
    except SystemExit:
        return None
    if not p.is_file():
        return None
    t = p.read_text(errors="replace")
    if not t.strip():
        return None
    subprocess.run([sys.executable, str(ROOT / "tools" / "m2c_clean.py"),
                    str(out), "--write"], capture_output=True, check=False)
    t = out.read_text(errors="replace")
    t = fix_pointer_types(fixup_lift(t))
    out.write_text(t)
    return t or None


def build_cluster(cluster: str) -> dict:
    module, units = members(cluster)
    units = order(module, units)
    bodies: dict[str, str] = {}
    open_units = []
    c = sqlite3.connect(DB)
    for u in units:
        stem = u.rpartition(":")[2]
        p = src_of(module, stem)
        if p:
            bodies[stem] = p.read_text(errors="replace")
            continue
        st = c.execute("select status from unit where module=? and name=?",
                       (module, stem)).fetchone()
        open_units.append(u)
        t = lift(module, stem)
        if t:
            bodies[stem] = t
    text, missing = assemble(module, units, bodies)
    TU.mkdir(parents=True, exist_ok=True)
    out = TU / f"{module}__{units[0].rpartition(':')[2]}.c"
    out.write_text(text)
    return {"cluster": cluster, "module": module, "units": units,
            "open": open_units, "src": out, "missing": missing}


def score(src: Path, module: str, units: list[str], compiler: str,
          flags: list[str], tag: str = "") -> tuple[float, int, int, str]:
    stems = [u.rpartition(":")[2] for u in units]
    texts = [M.section_bytes(M.unit_paths(module, s)["retail"]).get(".text", b"")
             for s in stems]
    obj = src.with_suffix(f".t{tag}.o")
    ok, log = M.build(src, obj, compiler, flags)
    if not ok:
        return (-1.0, 0, 0, (log or "")[-300:])
    got = M.section_bytes(obj).get(".text", b"")
    want = b"".join(texts)
    n = sum(1 for x, y in zip(got, want) if x == y)
    pct = 100.0 * n / max(1, len(want))
    exact = 0
    off = 0
    for t in texts:
        if got[off:off + len(t)] == t:
            exact += 1
        off += len(t)
    return (pct, exact, len(got) - len(want), "")


def run_one(cluster: str, do_sweep: bool, jobs: int, space: str) -> dict:
    info = build_cluster(cluster)
    src = info["src"]
    module = info["module"]
    units = info["units"]
    res = {"cluster": cluster, "src": str(src), "exact": 0,
           "units": info["units"], "open": info["open"]}
    if info["missing"]:
        res["state"] = "no-lift"
        res["note"] = "missing body: " + ",".join(info["missing"][:3])
        return res
    if not do_sweep:
        res["state"] = "built"
        return res
    import w_tu2_sweep as S
    space_items = S.spaces(space)
    best = None
    def work(item):
        i, (comp, fl) = item
        c2 = M.with_module_flags(module, fl)
        pct, exact, dsize, note = score(src, module, units, comp, c2, str(i))
        return (exact, pct, -abs(dsize), comp, " ".join(c2), note)
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        for r in ex.map(work, list(enumerate(space_items))):
            if best is None or r[:3] > best[:3]:
                best = r
    res.update({"exact": best[0], "best_pct": best[1], "compiler": best[3],
                "flags": best[4], "note": best[5],
                "state": "full" if best[0] == len(units) else "near"})
    return res


def status_row(r: dict, con) -> tuple:
    """The measured `w_tu2_status` row for one run.

    This used to write `bytes=0`, `open='[]'` and `ts=0.0` as literals, so `sum(bytes)` was
    0 and the table read "no work here" while `w_tu2_residual` listed 288 clusters / 443 KB.
    Every field here is a measurement: open bytes are the members without a source file, and
    `ts` is when the run finished.
    """
    import time
    open_units = list(r.get("open") or [])
    bytes_open = 0
    for unit in open_units:
        module, _, stem = unit.rpartition(":")
        row = con.execute("select text_size from unit where module=? and name=?",
                          (module or "main", stem)).fetchone()
        if row:
            bytes_open += int(row[0] or 0)
    return (r["cluster"], r["cluster"].split(":")[0], json.dumps(r.get("units") or []),
            json.dumps(open_units), bytes_open, r.get("src", ""), r["state"],
            r.get("best_pct", 0.0), r.get("compiler", ""), r.get("flags", ""),
            r.get("note", ""), time.time())


def backfill_status(c) -> int:
    """Rewrite the stored rows' measured columns from the split.

    The 288 rows written before this was a measurement carry `bytes=0`, `open=[]` and
    `ts=0.0`. The members and sizes are in the split, so they can be recomputed without
    re-running a sweep; `state` and `best_pct` are left as measured then.
    """
    import time
    n = 0
    for cluster, members_json in list(c.execute("select cluster, members from w_tu2_status")):
        row = c.execute("select units from tu_cluster where cluster=?", (cluster,)).fetchone()
        try:
            units = json.loads(row[0]) if row else json.loads(members_json or "[]")
        except Exception:
            units = []
        open_units = [u for u in units
                      if src_of(u.rpartition(":")[0] or "main", u.rpartition(":")[2]) is None]
        bytes_open = 0
        for unit in open_units:
            module, _, stem = unit.rpartition(":")
            r = c.execute("select text_size from unit where module=? and name=?",
                          (module or "main", stem)).fetchone()
            if r:
                bytes_open += int(r[0] or 0)
        c.execute("update w_tu2_status set members=?, open=?, bytes=?, ts=?, "
                  "note=case when instr(note,'backfilled')>0 then note "
                  "else note || ' [backfilled: bytes/open recomputed from the split]' end "
                  "where cluster=?",
                  (json.dumps(units), json.dumps(open_units), bytes_open, time.time(), cluster))
        n += 1
    c.commit()
    return n


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cluster", default="")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--slice", default="/tmp/opencode/tu_small.json")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--sweep", action="store_true")
    ap.add_argument("--space", default="default")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--show", type=int, default=40)
    ap.add_argument("--backfill", action="store_true",
                    help="recompute bytes/open/ts for rows written as literals")
    a = ap.parse_args(argv)
    if a.backfill:
        c = conn()
        n = backfill_status(c)
        print(f"backfilled {n} row(s)")
        return 0
    clusters = []
    if a.cluster:
        clusters = [a.cluster]
    elif a.all:
        entries = [e for e in json.loads(Path(a.slice).read_text()) if e["bytes"] > 0]
        entries.sort(key=lambda e: e["bytes"])
        clusters = [e["cluster"] for e in entries]
        if a.limit:
            clusters = clusters[:a.limit]
    if not clusters:
        ap.print_help()
        return 2
    out = []
    # m2c and wibo both dislike wide concurrency; sweep workers already parallelise.
    for cl in clusters:
        r = run_one(cl, a.sweep, a.jobs, a.space)
        out.append(r)
        print(f"{r['state']:8s} {str(r.get('best_pct', 0))[:6]:>6s} "
              f"{r['exact']}ex {cl}  {r.get('note', '')[:70]}", flush=True)
        c = conn()
        c.execute("INSERT OR REPLACE INTO w_tu2_status VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                  status_row(r, c))
        c.commit()
    full = [r for r in out if r["state"] == "full"]
    print(f"\n{len(full)}/{len(out)} clusters full")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
