#!/usr/bin/env python3
"""w_probe: the cheap measurement loop for the four code-generation blockers.

One compile is 0.04 s (measured), so the axis search does not need a wave: it needs
a loop that reports the exact diverging words. This tool compiles a candidate with an
explicit recipe, compares `.text` word by word against the retail split object, and
prints the diff indices with both sides. It also scores a directory of variants in
one process, so a pragma x compiler x flag sweep costs one interpreter start.

    python3 tools/w_probe_lab.py one   mbg0:fn_19_51A4 cand.c [--flags ...]
    python3 tools/w_probe_lab.py dir   mbg0:fn_19_51A4 dir/   [--flags ...]
    python3 tools/w_probe_lab.py probe cand.c [--flags ...]   # no retail, just disassemble
"""
from __future__ import annotations

import argparse
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as ID  # noqa: E402

RETAIL = {}


def retail_obj(unit: str) -> Path:
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    return M.unit_paths(module, stem)["retail"]


def compile_one(src: Path, comp: str, flags: list[str], tag: str) -> Path | None:
    out = Path("/var/tmp/w_probe/obj") / f"{tag}.o"
    out.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, out, comp, flags)
    if not ok:
        # The last line of an mwcc log is "User break, cancelled..." - the diagnostic is ABOVE
        # it, so a syntax error cost a manual bisect (lane112 #267). Show the tail of the log.
        lines = [ln for ln in (log or "").strip().splitlines() if ln.strip()]
        tail = lines[-15:] if lines else ["(no compiler output)"]
        print(f"  {tag}: build failed:")
        for ln in tail:
            print(f"    {ln[:200]}")
        return None
    return out


def cmp(obj: Path, retail: Path) -> tuple[int, int, list[int]]:
    a = M.section_bytes(obj).get(".text", b"")
    b = M.section_bytes(retail).get(".text", b"")
    n = min(len(a), len(b)) // 4
    diffs = [i for i in range(n) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4]]
    same = n - len(diffs)
    pct = 100.0 * same / max(len(a), len(b)) * 4 // 1 if False else 100.0 * same * 4 / max(len(a), len(b), 1)
    return same, n, diffs


def show(obj: Path, retail: Path, limit: int = 40):
    same, n, diffs = cmp(obj, retail)
    total = max(len(M.section_bytes(obj).get(".text", b"")), len(M.section_bytes(retail).get(".text", b""))) // 4
    ia = ID.instructions(obj)
    ib = ID.instructions(retail)
    print(f"  words {n}/{total} match={same} pct={100.0*same/total:.2f}% diffs={len(diffs)}")
    for i in diffs[:limit]:
        ca = ia[i] if i < len(ia) else "-"
        rb = ib[i] if i < len(ib) else "-"
        print(f"    @{i:4d} {ca:34s} | {rb}")
    return diffs


def flags_from(a) -> list[str]:
    import re as _re
    raw: list[str] = []
    for chunk in _re.split(r",(?=-)", a.flags or ""):
        raw += chunk.split()
    return raw


def one(unit: str, src: str, comp: str, flags: list[str]):
    obj = compile_one(Path(src), comp, flags, Path(src).stem)
    if obj:
        show(obj, retail_obj(unit))


def directory(unit: str, d: str, comp: str, flags: list[str], pattern: str):
    retail = retail_obj(unit)
    rows = []
    for src in sorted(Path(d).glob(pattern)):
        obj = compile_one(src, comp, flags, f"{unit.replace(':','_')}__{src.stem}")
        if not obj:
            continue
        same, n, diffs = cmp(obj, retail)
        total = max(len(M.section_bytes(obj).get(".text", b"")), len(M.section_bytes(retail).get(".text", b""))) // 4
        rows.append((100.0 * same / total, src.name, diffs, len(M.section_bytes(obj).get(".text", b""))))
    rows.sort(reverse=True)
    for pct, name, diffs, nb in rows:
        print(f"  {pct:7.2f}%  {nb:6d}B  {name:40s} {diffs[:12]}")


def probe(src: str, comp: str, flags: list[str]):
    obj = compile_one(Path(src), comp, flags, Path(src).stem)
    if obj:
        for i, ins in enumerate(ID.instructions(obj)):
            print(f"  @{i:4d} {ins}")


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["one", "dir", "probe"])
    ap.add_argument("unit")
    ap.add_argument("path", nargs="?")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default=None)
    ap.add_argument("--pattern", default="*.c")
    a = ap.parse_args(argv)
    flags = flags_from(a) or ["-O4,p"]
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_probe/tmp")
    if a.mode == "one":
        one(a.unit, a.path, a.compiler, flags)
    elif a.mode == "dir":
        directory(a.unit, a.unit if a.path is None else a.path, a.compiler, flags, a.pattern)
    else:
        probe(a.unit if a.path is None else a.path, a.compiler, flags)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
