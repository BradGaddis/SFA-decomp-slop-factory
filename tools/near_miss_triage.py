#!/usr/bin/env python3
"""Triage the units that already score ~100 % and still cannot install.

A hundred units in this project measure `100.00 %` of `.text` and never land, and they do not
share one cause. They share a *shape*: a body that exists, in a queue manifest or a wave work
directory, failing one of the four facts. Treating them per-unit is what has cost waves whole
days, because the diagnosis is mechanical:

  asm          the source carries a hand-written `asm` block the allow-list does not name.
               Nothing to fix in the body; the block has to be replaced with C.
  rename       every section matches, but the object defines a different symbol name than
               retail (`__OSDoHotReset` where retail defines `fn_80134818`). One rename.
  define       retail defines a text symbol the candidate does not (`static` where retail
               had external, or a member that was merged into a TU).
  sections     a section differs: a real residual, with the section and both lengths.
  reloc        the words match but a relocation target differs: a pool/local-symbol retarget.
  nocompile    the stored source is not the source that measured - usually a mangled splice.

    python3 tools/near_miss_triage.py                    # measure and classify
    python3 tools/near_miss_triage.py --min-pct 99 --jobs 3
    python3 tools/near_miss_triage.py --report

The result goes to `near_miss_triage` in the project database so a drain can pick the `rename`
rows up instead of a person re-deriving them.
"""
from __future__ import annotations

import argparse
import collections
import json
import os
import re
import sqlite3
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = ROOT / "scratch" / "data" / "project.db"
QUEUE = ROOT / "build" / "scratch" / "queue"
TMP = Path("/var/tmp")
COMPILERS = ["GC/2.6", "GC/1.2.5n", "GC/1.3"]


def unmatched(min_pct: float) -> list[tuple[int, str, str]]:
    con = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
    status = collections.defaultdict(set)
    size: dict[str, int] = {}
    for m, n, s, sz in con.execute("select module,name,status,text_size from unit"):
        status[n].add((m, s))
        size[n] = max(size.get(n, 0), sz or 0)
    best: dict[str, float] = {}
    for n, p in con.execute("select unit,match_pct from attempt"):
        k = n.rpartition(":")[2]
        if p and p > best.get(k, 0):
            best[k] = p
    out = []
    for name, pct in best.items():
        if pct < min_pct:
            continue
        for module, st in status.get(name, ()):
            if st != "matched":
                out.append((size.get(name, 0), module, name))
    con.close()
    out.sort(reverse=True)
    return out


def sources(name: str) -> list[Path]:
    """Candidate sources for a unit: queue manifests first (they carry the measured recipe)."""
    found: list[Path] = []
    for p in sorted(QUEUE.rglob("*.json")):
        try:
            data = json.loads(p.read_text())
        except (OSError, ValueError):
            continue
        if not isinstance(data, list):
            continue
        for e in data:
            if isinstance(e, dict) and str(e.get("unit", "")).rpartition(":")[2] == name:
                s = Path(str(e.get("src", "")))
                if s.is_file() and s not in found:
                    found.append(s)
    for p in sorted(TMP.glob(f"**/*{name}*.c")):
        if p.is_file() and p not in found:
            found.append(p)
    return found[:3]


def classify(unit: str, src: Path, compiler: str) -> tuple[str, str]:
    cmd = [sys.executable, str(ROOT / "tools" / "unit_sections.py"), unit, str(src),
           "--compiler", compiler, "--flags=-O4,p"]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=str(ROOT),
                       env=dict(os.environ, SFA_NO_RECORD="1"), timeout=1200)
    out = ((r.stdout or "") + (r.stderr or "")).strip()
    if "sections match" in out:
        return "ok", out.splitlines()[-1][:200]
    if "asm block(s)" in out:
        return "asm", out.splitlines()[0][:200]
    if "does not compile" in out:
        first = next((l for l in out.splitlines()[1:] if "Error" in l), "compile error")
        return "nocompile", first.strip()[:200]
    m = re.search(r"defined symbols (\[.*?\]) but retail has (\[.*?\])", out)
    if m:
        try:
            got = json.loads(m.group(1).replace("'", '"'))
            want = json.loads(m.group(2).replace("'", '"'))
        except ValueError:
            return "define", out.splitlines()[-1][:200]
        only_got = [s for s in got if s not in want]
        only_want = [s for s in want if s not in got]
        if only_got and only_want:
            mapping = list(zip(sorted(only_got), sorted(only_want)))
            return "rename", json.dumps(mapping)[:200]
        return "define", json.dumps({"got": only_got, "want": only_want})[:200]
    reason = "; ".join(l.strip() for l in out.splitlines()[1:4])[:200]
    if "reloc" in out.lower():
        return "reloc", reason
    return "sections", reason


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=99.0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)

    if a.report:
        con = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
        rows = list(con.execute("select unit, size, verdict, detail from near_miss_triage"
                                " order by verdict, size desc"))
        if not rows:
            print("no triage rows - run without --report")
            return 0
        by = collections.Counter(r[2] for r in rows)
        print("; ".join(f"{k} {v}" for k, v in by.most_common()))
        for unit, size, verdict, detail in rows:
            if verdict in ("ok", "rename"):
                print(f"  {verdict:10s} {size:5d} B  {unit:34s} {detail[:90]}")
        return 0

    targets = unmatched(a.min_pct)
    if a.limit:
        targets = targets[:a.limit]
    print(f"{len(targets)} unmatched unit(s) at >= {a.min_pct}% to triage")

    def job(item: tuple[int, str, str]) -> dict:
        size, module, name = item
        unit = f"{module}:{name}"
        cands = sources(name)
        if not cands:
            return {"unit": unit, "size": size, "verdict": "nosource", "detail": "",
                    "src": None, "compiler": None}
        best = ("nosource", "", None, None)
        for src in cands:
            for compiler in COMPILERS:
                verdict, detail = classify(unit, src, compiler)
                if best[0] in ("nosource", "nocompile") or verdict == "ok":
                    best = (verdict, detail, src, compiler)
                if verdict == "ok":
                    return {"unit": unit, "size": size, "verdict": "ok", "detail": detail,
                            "src": str(src), "compiler": compiler}
        return {"unit": unit, "size": size, "verdict": best[0], "detail": best[1],
                "src": str(best[2]) if best[2] else None, "compiler": best[3]}

    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        results = list(pool.map(job, targets))

    con = sqlite3.connect(PROJ)
    con.executescript("""
        drop table if exists near_miss_triage;
        create table near_miss_triage(unit text primary key, size int, verdict text,
                                      detail text, src text, compiler text);
    """)
    con.executemany("insert or replace into near_miss_triage values(?,?,?,?,?,?)",
                    [(r["unit"], r["size"], r["verdict"], r["detail"], r["src"], r["compiler"])
                     for r in results])
    con.commit()
    con.close()
    by = collections.Counter(r["verdict"] for r in results)
    print("; ".join(f"{k} {v}" for k, v in by.most_common()))
    for r in results:
        if r["verdict"] in ("ok", "rename"):
            print(f"  {r['verdict']:8s} {r['size']:5d} B  {r['unit']:32s} "
                  f"{r['compiler'] or ''} {r['detail'][:80]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
