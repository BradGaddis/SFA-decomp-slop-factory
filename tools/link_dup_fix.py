#!/usr/bin/env python3
"""Repair multiply-defined data symbols in the link, from the split rather than from guesswork.

Two different drains staged units in different chunks; each chunk passed its own preflight, and the
gate then linked them together and died:

    multiply-defined: '__PADFixBits' in SITransfer.o   / Previously defined in SIInterruptHandler.o
    multiply-defined: '__cpReg'      in GXInit.o       / Previously defined in __GXInitGX.o

The rule is the split's, not a heuristic:

  * if a retail object defines the symbol, that unit owns it and every other source that defines it
    must declare it `extern`;
  * if no retail object defines it, the symbol is TU-local in the shipped build (retail spells it
    `calledOnce$146_803868B4`), so every source that defines it must define it `static`.

Only plain top-level definitions are rewritten (`u32 __cpReg;` -> `extern u32 __cpReg;`). A symbol
that comes from a header the source includes is reported, not touched.

    python3 tools/link_dup_fix.py            # report
    python3 tools/link_dup_fix.py --apply    # rewrite the definitions
"""
from __future__ import annotations

import collections
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
VERSION = "GF7E01"

# symbols whose owner the split cannot express (compiler/runtime names) are never touched
SKIP = re.compile(r"^(_|\.|@|__start|__end)")


def link_objects(build_ninja: Path) -> list[str]:
    lines = build_ninja.read_text(errors="replace").splitlines()
    start = next((i for i, line in enumerate(lines)
                  if re.match(r"^build build/GF7E01/main\.elf: link", line)), None)
    if start is None:
        return []
    paths: list[str] = []
    for line in lines[start:]:
        if not line.strip():
            break
        paths += re.findall(r"(build/GF7E01/[\w/]+\.o)", line)
    return paths


def defined(objs: list[str]) -> dict[str, set[str]]:
    owners: dict[str, set[str]] = collections.defaultdict(set)
    for i in range(0, len(objs), 300):
        out = subprocess.run([str(NM), "--defined-only", "--extern-only", *objs[i:i + 300]],
                             capture_output=True, text=True, cwd=ROOT).stdout
        cur = ""
        for line in out.splitlines():
            if line.endswith(":") and ".o" in line:
                cur = Path(line[:-1]).stem
                continue
            parts = line.split()
            if len(parts) >= 3 and parts[1] in ("T", "D", "B", "R", "S", "G", "W"):
                owners[parts[2]].add(cur)
    return owners


def retail_owner(sym: str, units: set[str]) -> str | None:
    """The unit whose split object defines `sym`, if any of these units does."""
    for unit in sorted(units):
        retail = ROOT / "build" / VERSION / "obj" / f"{unit}.o"
        if not retail.is_file():
            continue
        out = subprocess.run([str(NM), "--defined-only", "--extern-only", str(retail)],
                             capture_output=True, text=True, cwd=ROOT).stdout
        if any(line.split()[-1:] == [sym] for line in out.splitlines() if line.split()):
            return unit
    return None


def source_of(unit: str) -> Path | None:
    base = ROOT / "src" / VERSION
    for cand in [base / f"{unit}.c", base / f"{unit}.cp", base / f"{unit}.cpp"]:
        if cand.is_file():
            return cand
    for d in base.iterdir():
        if d.is_dir():
            for stem in (".c", ".cp", ".cpp"):
                cand = d / f"{unit}{stem}"
                if cand.is_file():
                    return cand
    return None


def rewrite(path: Path, sym: str, make: str) -> bool:
    """Turn a plain top-level definition of `sym` into `extern` or `static`."""
    text = path.read_text(errors="replace")
    pattern = re.compile(
        r"^(?!\s*(?:extern|static|typedef|return|#))"
        r"([A-Za-z_][\w \t\*]*?)\b" + re.escape(sym) + r"\b"
        r"(\s*(?:\[[^\]]*\])?\s*(?:=[^;]*)?;)\s*$", re.M)
    match = pattern.search(text)
    if not match:
        return False
    head, tail = match.group(1), match.group(2)
    if make == "extern" and "extern" in head:
        return False
    if make == "static" and "static" in head:
        return False
    new = f"{make} {head.strip()}{sym}{tail}"
    path.write_text(text[:match.start()] + new + text[match.end():])
    return True


def main(argv: list[str]) -> int:
    apply = "--apply" in argv
    objs = link_objects(ROOT / "build.ninja")
    if not objs:
        print("link_dup_fix: no link block in build.ninja; run configure.py first")
        return 1
    owners = defined(objs)
    dups = {s: u for s, u in owners.items() if len(u) > 1 and not SKIP.match(s)}
    if not dups:
        print(f"link_dup_fix: no multiply-defined symbols in {len(objs)} objects")
        return 0
    print(f"link_dup_fix: {len(dups)} multiply-defined symbol(s) in {len(objs)} objects")
    changes = 0
    manual = []
    for sym, units in sorted(dups.items()):
        owner = retail_owner(sym, units)
        make = "extern" if owner else "static"
        who = owner or "(no retail owner: TU-local in the shipped build)"
        print(f"  {sym}: {', '.join(sorted(units))}  -> owner {who}; others must be {make}")
        for unit in sorted(units):
            if owner == unit:
                continue
            src = source_of(unit)
            if src is None:
                manual.append(f"{sym}: {unit} has no source (assembly unit) - "
                              f"its definition cannot be edited")
                continue
            if not apply:
                continue
            if rewrite(src, sym, make):
                print(f"    {src.relative_to(ROOT)}: {sym} -> {make}")
                changes += 1
            else:
                manual.append(f"{sym}: {src.relative_to(ROOT)} defines it indirectly "
                              f"(macro/header) - edit by hand")
    for note in manual:
        print(f"  manual: {note}")
    if apply:
        print(f"link_dup_fix: {changes} definition(s) rewritten")
    return 0 if not manual else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
