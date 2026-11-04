#!/usr/bin/env python3
"""w_probe: sweep the preprocessor-pragma axis against a known residual.

Every earlier wave swept compilers, -opt tokens and source spellings. A `#pragma` is a
third axis: the build already passes `-pragma "cats off"`, and MWCC evaluates pragmas at
the point they appear, so a pragma can be scoped to one function or one statement.

    python3 tools/w_probe_prag.py --unit mbg0:fn_19_51A4 --source CAND.c \
        --flags=-O4,p,-sdata,0 ... --pragmas "peephole off" "scheduling off"

Each variant is compiled (0.04 s), compared word by word with the retail object, and
recorded in /var/tmp/w_probe/probe.db so a later sweep does not repeat it.
"""
from __future__ import annotations

import argparse
import os
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as ID  # noqa: E402

WORK = Path("/var/tmp/w_probe")
DB = WORK / "probe.db"

DEF_RE = re.compile(r"^[A-Za-z_][\w \t\*]*\b[A-Za-z_]\w*\s*\([^;]*$")


def init_db():
    WORK.mkdir(parents=True, exist_ok=True)
    c = sqlite3.connect(DB)
    c.execute("""create table if not exists sweep(
        ts real, unit text, compiler text, flags text, pragma text, where_ text,
        pct real, ndiff int, words int, diffs text, src text, ok int)""")
    c.commit()
    return c


def retail_obj(unit: str) -> Path:
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    return M.unit_paths(module, stem)["retail"]


def insert(text: str, pragma: str, where: str) -> str:
    line = f"#pragma {pragma}\n"
    if where == "top":
        return line + text
    lines = text.splitlines(True)
    if where == "func":
        out, last_include = [], -1
        for i, ln in enumerate(lines):
            if ln.lstrip().startswith("#include"):
                last_include = i
        out = []
        for i, ln in enumerate(lines):
            if i > last_include and DEF_RE.match(ln.rstrip("\n")) and not ln.rstrip().endswith(";"):
                out.append(line)
            out.append(ln)
        return "".join(out)
    if where.startswith("line:"):
        n = int(where.split(":", 1)[1])
        lines.insert(n - 1, line)
        return "".join(lines)
    return line + text


def compile_var(src_text: str, comp: str, flags: list[str], tag: str,
                suffix: str = ".c") -> Path | None:
    tag = re.sub(r"[^A-Za-z0-9_.+-]", "_", tag)
    d = WORK / "variants"
    d.mkdir(parents=True, exist_ok=True)
    src = d / f"{tag}{suffix}"
    src.write_text(src_text)
    obj = WORK / "obj" / f"{tag}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, obj, comp, flags)
    if not ok:
        return None
    return obj


def compare(obj: Path, retail: Path):
    a = M.section_bytes(obj).get(".text", b"")
    b = M.section_bytes(retail).get(".text", b"")
    total = max(len(a), len(b)) // 4
    n = min(len(a), len(b)) // 4
    diffs = [i for i in range(n) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4]]
    if len(a) != len(b):
        diffs.append(-1)
    pct = 100.0 * (total - len(diffs)) / max(total, 1)
    return pct, len(diffs), total, diffs


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compilers", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--pragmas", nargs="*", default=[""])
    ap.add_argument("--wheres", nargs="*", default=["top"])
    ap.add_argument("--limit", type=int, default=8)
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    import re as _re
    flags: list[str] = []
    for chunk in _re.split(r",(?=-)", a.flags):
        flags += chunk.split()
    retail = retail_obj(a.unit)
    text = Path(a.source).read_text()
    base = Path(a.source).stem
    suffix = Path(a.source).suffix
    conn = init_db()
    rows = []
    # baseline
    for comp in a.compilers.split():
        obj = compile_var(text, comp, flags, f"{base}__base__{comp.replace('/','_')}", suffix)
        if obj:
            pct, nd, total, diffs = compare(obj, retail)
            rows.append((pct, nd, total, diffs, comp, "(baseline)", "-"))
            print(f"  {pct:7.2f}% {nd:3d}d {total:5d}w {comp:12s} (baseline)")
        for pragma in a.pragmas:
            if not pragma:
                continue
            for where in a.wheres:
                variant = insert(text, pragma, where)
                tag = f"{base}__{pragma.replace(' ','_').replace(':','')}__{where}__{comp.replace('/','_')}"
                obj = compile_var(variant, comp, flags, tag, suffix)
                if obj is None:
                    print(f"       FAIL {comp:12s} {pragma!r} {where}")
                    conn.execute("insert into sweep values(strftime('%s','now'),?,?,?,?,?,?,?,?,?,?,0)",
                                 (a.unit, comp, a.flags, pragma, where, 0, -1, 0, "", tag))
                    continue
                pct, nd, total, diffs = compare(obj, retail)
                rows.append((pct, nd, total, diffs, comp, pragma, where))
                conn.execute("insert into sweep values(strftime('%s','now'),?,?,?,?,?,?,?,?,?,?,1)",
                             (a.unit, comp, a.flags, pragma, where, pct, nd, total,
                              ",".join(map(str, diffs[:20])), tag))
                print(f"  {pct:7.2f}% {nd:3d}d {total:5d}w {comp:12s} {pragma:22s} {where}")
    conn.commit()
    rows.sort(key=lambda r: (-r[0], r[1]))
    print("\nBEST")
    for pct, nd, total, diffs, comp, pragma, where in rows[: a.limit]:
        print(f"  {pct:7.2f}% {nd:3d}d {comp:12s} {pragma:24s} {where:8s} {diffs[:10]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
