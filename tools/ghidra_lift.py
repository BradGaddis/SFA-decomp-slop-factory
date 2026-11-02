#!/usr/bin/env python3
"""Turn Ghidra's exported C into per-unit candidate bodies and score them.

m2c reconstructs expressions well and structure badly: no types, no struct layouts, and
control flow flattened into gotos. Ghidra's decompiler is the other way round — it infers
types and recovers `if`/`for`/`switch` — so its output is a genuinely different attempt at
the same function rather than another spelling of m2c's guess. This takes the file that
`ghidra_export.java` writes (`/* ==== name @ addr ==== */` followed by a function body),
cuts it per function, matches each function to a project unit by symbol name or address,
repairs it to compile (`lift_scaffold`), and scores it against the retail object.

    tools/ghidra_12.1.4_PUBLIC/support/analyzeHeadless /tmp/g gc \\
        -import build/GF7E01/main.elf -processor PowerPC:BE:32:Gekko \\
        -scriptPath tools -postScript ghidra_export.java -deleteProject
    python3 tools/ghidra_lift.py --c /tmp/opencode/ghidra_main.c --module main

Nothing here installs or links; a hit is written to a manifest for the operator's drain.
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
BLOCK = re.compile(r"/\* ==== (\S+) @ ([0-9a-fA-Fx]+) ==== \*/")


def split_functions(text: str) -> list[dict]:
    """Ghidra's export markers -> [{name, addr, body}]."""
    out, pos = [], 0
    marks = list(BLOCK.finditer(text))
    for i, m in enumerate(marks):
        end = marks[i + 1].start() if i + 1 < len(marks) else len(text)
        body = text[m.end():end].strip()
        if body:
            out.append({"name": m.group(1), "addr": m.group(2), "body": body})
    return out


def address_index(module: str) -> dict[int, str]:
    """address -> unit, so a raw-binary import (all FUN_xxxx names) still matches.

    Importing the DOL rather than the linked ELF means Ghidra has no symbol names, but
    it does have exact addresses, and the project database knows which unit owns each
    function address. Matching by address is therefore both simpler and more reliable
    than matching by name.
    """
    conn = sqlite3.connect(DB)
    out = {}
    for unit, addr in conn.execute(
            "SELECT unit, MIN(address) FROM function WHERE module=? GROUP BY unit", (module,)):
        if addr:
            out[int(addr)] = unit
    return out


def unit_index(module: str) -> dict[str, str]:
    """name -> unit, plus lowercased names, from the project database."""
    conn = sqlite3.connect(DB)
    names = {}
    for name, in conn.execute("SELECT name FROM unit WHERE module=?", (module,)):
        names[name] = name
        names[name.lower()] = name
    return names


def repair(body: str, workdir: Path, label: str) -> Path:
    """Write the body as a translation unit and let lift_scaffold fix what it can.

    Ghidra emits its own types (`undefined4`, `code *`, `uint3`) and calls to `FUN_xxxx`
    for unresolved callees, so a raw body only sometimes parses. lift_scaffold already
    knows the m2c corpus's error classes (undeclared identifiers, illegal conversions,
    unprototyped calls) and those are the same classes here.
    """
    src = workdir / f"{label}.c"
    text = ('#include "types.h"\n'
            "typedef unsigned char undefined1;\n"
            "typedef unsigned short undefined2;\n"
            "typedef unsigned int undefined4;\n"
            "typedef unsigned long long undefined8;\n"
            "typedef int int3;\n"
            "typedef unsigned int uint3;\n"
            f"{body}\n")
    src.write_text(text)
    scaffold = ROOT / "tools" / "lift_scaffold.py"
    if scaffold.is_file():
        subprocess.run([sys.executable, str(scaffold), "--repair", str(src)],
                       cwd=ROOT, capture_output=True, check=False)
    return src


def score_one(job) -> dict:
    module, unit, src, workdir = job
    retail = M.unit_paths(module, unit.split(":")[-1])["retail"]
    obj = Path(workdir) / (unit.split(":")[-1] + ".o")
    flags = M.with_module_flags(module, ["-O4,p"])
    ok, log, used = M.build_like_install(src, obj, "GC/1.3", flags, retail)
    if not ok:
        return {"unit": unit, "built": False,
                "error": (log.strip().splitlines() or ["?"])[-1]}
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        script = ROOT / "tools" / tool
        if not script.is_file():
            continue
        argv = [sys.executable, str(script), str(obj)]
        if tool != "autopost.py":
            argv.append(str(retail))
        subprocess.run(argv, cwd=ROOT, capture_output=True, check=False)
    sc = M.score(module, unit.split(":")[-1], obj, retail)
    return {"unit": unit, "built": True, "pct": sc.get("pct"), "ok": bool(sc.get("ok")),
            "reloc_equal": sc.get("reloc_equal"), "extra": sc.get("extra_sections"),
            "flags": used}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--c", required=True, help="Ghidra export produced by ghidra_export.java")
    ap.add_argument("--module", default="main")
    ap.add_argument("--by-address", action="store_true",
                    help="match functions by entry address (for a raw DOL import, which "
                         "has no symbol names)")
    ap.add_argument("--out", default="/tmp/opencode/ghidra_lift")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--manifest", default="")
    a = ap.parse_args(argv)
    text = Path(a.c).read_text(errors="replace")
    funcs = split_functions(text)
    index = unit_index(a.module)
    by_addr = address_index(a.module) if a.by_address else {}
    workdir = Path(a.out)
    workdir.mkdir(parents=True, exist_ok=True)
    jobs, matched = [], 0
    for f in funcs:
        unit = index.get(f["name"]) or index.get(f["name"].lower())
        if not unit and by_addr:
            try:
                unit = by_addr.get(int(f["addr"], 0))
            except (TypeError, ValueError):
                unit = None
        if not unit:
            continue
        matched += 1
        src = repair(f["body"], workdir, unit)
        jobs.append((a.module, f"{a.module}:{unit}", src, workdir))
    if a.limit:
        jobs = jobs[: a.limit]
    print(f"ghidra_lift: {len(funcs)} functions exported, {matched} matched a unit, "
          f"{len(jobs)} scored", flush=True)
    results = []
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for row in pool.map(score_one, jobs):
            results.append(row)
    built = [r for r in results if r.get("built")]
    hits = [r for r in built if r.get("ok")]
    built.sort(key=lambda r: -(r.get("pct") or 0))
    for r in built[:15]:
        print(f"  {r['pct']:6.2f}%  {r['unit']}  reloc={r['reloc_equal']}", flush=True)
    print(f"ghidra_lift: {len(built)} built, {len(hits)} exact of {len(jobs)}")
    if hits and a.manifest:
        Path(a.manifest).write_text(json.dumps(
            [{"unit": h["unit"], "src": str(workdir / (h["unit"].split(':')[-1] + ".c")),
              "compiler": "GC/1.3", "flags": h["flags"]} for h in hits], indent=1) + "\n")
        print(f"ghidra_lift: manifest -> {a.manifest}")
    return 0 if hits else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
