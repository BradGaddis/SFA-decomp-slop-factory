#!/usr/bin/env python3
"""Delete local prototypes that a system header already declares differently.

Reconstructed SDK sources carry the library's own forward declarations (`s32 tolower(s32 c);`),
and the project compiles them against the Dolphin/MSL headers that declare the same functions with
their real signatures. mwcc then refuses with "identifier 'tolower(int)' redeclared". The local
declaration is redundant — the header already provides one, and int/long are the same width here —
so deleting it is the honest fix rather than bending the signature to fit.

    python3 tools/fix_redeclared.py --check
    python3 tools/fix_redeclared.py --apply
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

CONF = ROOT / "config" / "GF7E01"
SRC = ROOT / "src" / "GF7E01"
OUT = ROOT / "build" / "scratch" / "redeclared"
REDECL = re.compile(r"#\s+(\d+): ([^\n]*)\n#\s+Error:.*\n#\s+(identifier '[^']+' redeclared)")


def load(name: str) -> dict:
    try:
        return json.loads((CONF / name).read_text())
    except Exception:
        return {}


def sources() -> list[tuple[str, Path]]:
    out = [("main", p) for p in sorted(SRC.glob("*.c")) + sorted(SRC.glob("*.cp"))]
    for d in sorted(SRC.iterdir()):
        if d.is_dir():
            out += [(d.name, p) for p in sorted(d.glob("*.c")) + sorted(d.glob("*.cp"))]
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)
    mw, flags = load("unit_mw.json"), load("unit_flags.json")
    OUT.mkdir(parents=True, exist_ok=True)
    work = sources()
    if args.limit:
        work = work[: args.limit]
    fixed = 0
    for module, path in work:
        stem = path.stem
        compiler = mw.get(stem) or mw.get(f"{module}:{stem}") or "GC/2.6"
        opts = list(flags.get(stem) or flags.get(f"{module}:{stem}") or ["-O4,p"])
        for _ in range(12):
            obj = OUT / f"{module}__{stem}.o"
            ok, log = M.build(path, obj, compiler, opts)
            if ok:
                break
            m = REDECL.search(log)
            if not m:
                break
            line_no = int(m.group(1))
            lines = path.read_text().splitlines(keepends=True)
            if not (0 < line_no <= len(lines)):
                break
            removed = lines[line_no - 1]
            if ";" not in removed or "(" not in removed:
                break
            print(f"{module}:{stem}: drop local prototype {removed.strip()[:70]}")
            del lines[line_no - 1]
            if args.apply:
                path.write_text("".join(lines))
            fixed += 1
            if not args.apply:
                break
    print(json.dumps({"prototypes_removed": fixed, "applied": bool(args.apply)}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
