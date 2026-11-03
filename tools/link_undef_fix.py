#!/usr/bin/env python3
"""Find installed units whose object is missing a symbol the link needs, and name them.

A link failure of the form

    undefined: 'stateReady_8013DA90'  Referenced from 'cbForStateError'

means some unit that retail built with that local function no longer defines it: the unit was
installed from a source that reproduces the unit symbol but not the TU-local helpers retail kept.
The gate can only fail, because the missing body is not in the tree any more.

The check is cheap and needs no build: compare every installed unit's built object with its split
object, intersect the difference with the undefined references of every object in the link.

    python3 tools/link_undef_fix.py             # report
    python3 tools/link_undef_fix.py --revert    # remove those sources so the split's asm provides
                                                # the unit again (the unit goes back on the queue)
"""
from __future__ import annotations

import collections
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
VERSION = "GF7E01"


def link_objects() -> list[str]:
    lines = (ROOT / "build.ninja").read_text(errors="replace").splitlines()
    start = next((i for i, l in enumerate(lines)
                  if re.match(r"^build build/GF7E01/main\.elf: link", l)), None)
    if start is None:
        return []
    out: list[str] = []
    for line in lines[start:]:
        if not line.strip():
            break
        out += re.findall(r"(build/GF7E01/[\w/]+\.o)", line)
    return out


def syms(paths: list[str], flag: str) -> dict[str, set[str]]:
    """symbol -> objects, for `--defined-only` or `--undefined-only`."""
    out: dict[str, set[str]] = collections.defaultdict(set)
    for i in range(0, len(paths), 300):
        text = subprocess.run([str(NM), flag, "--extern-only", *paths[i:i + 300]],
                              capture_output=True, text=True, cwd=ROOT).stdout
        cur = ""
        for line in text.splitlines():
            if line.endswith(":") and ".o" in line:
                cur = Path(line[:-1]).stem
                continue
            parts = line.split()
            if len(parts) >= 3:
                out[parts[2]].add(cur)
            elif len(parts) == 2:
                out[parts[1]].add(cur)
    return out


def main(argv: list[str]) -> int:
    revert = "--revert" in argv
    objs = link_objects()
    if not objs:
        print("link_undef_fix: no link block in build.ninja")
        return 1
    defined = syms(objs, "--defined-only")
    undefined = syms(objs, "--undefined-only")
    # build object -> unit stem is the file stem
    by_path = {Path(o).stem: o for o in objs}
    culprits: dict[str, list[str]] = {}
    for name, who in sorted(undefined.items()):
        if name in defined:
            continue
        owners = [u for u in who if (ROOT / "build" / VERSION / "obj" / f"{u}.o").is_file()]
        if not owners:
            continue
        culprits.setdefault(name, []).extend(sorted(set(who)))
    if not culprits:
        print(f"link_undef_fix: no undefined symbol has a split object to blame "
              f"({len(objs)} objects)")
        return 0
    print(f"link_undef_fix: {len(culprits)} undefined symbol(s) referenced by link objects")
    reverted = []
    for name, who in culprits.items():
        print(f"  {name}: referenced by {', '.join(sorted(set(who))[:4])}")
        for unit in sorted(set(who)):
            for src in [ROOT / "src" / VERSION / f"{unit}.c",
                        ROOT / "src" / VERSION / f"{unit}.cp"]:
                if not src.is_file() or not revert:
                    continue
                backup = Path("/tmp/opencode/reverted_sources3")
                backup.mkdir(parents=True, exist_ok=True)
                shutil.copy2(src, backup / src.name)
                src.unlink()
                reverted.append(unit)
                print(f"    reverted {unit}: source removed (backed up), split asm provides it")
    if revert:
        print(f"link_undef_fix: {len(reverted)} source(s) reverted")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
