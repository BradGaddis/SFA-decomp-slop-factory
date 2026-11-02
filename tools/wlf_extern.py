#!/usr/bin/env python3
"""Turn a carved TU's file-scope data into externs that point at the retail symbols.

A function unit's retail object owns no data: every global the body touches lives in
its own data unit and is referenced by the name dtk gave it (`lbl_803868BC`,
`WaitingQueue_802DE718`, ...). A body carved out of an SDK translation unit still
carries that TU's statics, so it compiles to the same instruction words but relocates
against a private `.sdata`/`.bss` copy — text-identical, not installable.

This tool rewrites the prologue mechanically:

  * a file-scope object definition becomes an `extern` declaration (initialisers
    dropped, anonymous-struct arrays given a typedef so member access still works);
  * then each local name is renamed to the retail name at the same relocation site,
    taken from the pinned retail object, so the relocation list matches too.

    python3 tools/wlf_extern.py --src carved/X.c --unit X --out fixed/X.c
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

RELOC_RE = re.compile(r"^([0-9a-fA-F]{8})\s+\S+\s+(\S+)\s+([0-9a-fA-F]{8})\s+(\S+)")


def relocs(obj: Path) -> dict[int, tuple[str, str]]:
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(obj)]).stdout
    got = {}
    for line in out.splitlines():
        m = RELOC_RE.match(line.strip())
        if m:
            got[int(m.group(1), 16)] = (m.group(2), m.group(4))
    return got


def split_prologue(lines: list[str]) -> int:
    """Index of the first line of the first function body."""
    for i, line in enumerate(lines):
        if re.match(r"^[A-Za-z_][\w \t\*]*\s*\([^;]*$", line) or \
           re.match(r"^[A-Za-z_][\w \t\*]*\s*\([^;]*\)\s*\{", line):
            return i
    return len(lines)


SKIP = ("#", "typedef", "}", "{", "//", "/*", "*")


def to_extern(lines: list[str], upto: int) -> tuple[list[str], dict[str, str]]:
    """Rewrite file-scope object definitions in lines[:upto] as extern declarations."""
    out: list[str] = []
    renamed: dict[str, str] = {}
    i = 0
    while i < upto:
        line = lines[i]
        s = line.strip()
        if s.startswith(SKIP) or not s.endswith(";") or s.startswith("extern"):
            out.append(line)
            i += 1
            continue
        # a multi-line anonymous struct/union object: "static struct {" ... "} Name[4];"
        if s.startswith("typedef"):
            # a typedef's own trailing `} Name;` must not be read as an object
            j = i
            while j < upto and "}" not in lines[j]:
                j += 1
            out.extend(lines[i:j + 1])
            i = j + 1
            continue
        m = re.match(r"^(static\s+)?(struct|union)\s*\{", s)
        if m:
            j = i
            while j < upto and not re.match(r"^\}\s*\w+", lines[j].strip()):
                j += 1
            if j < upto:
                close = lines[j].strip()
                name = re.match(r"^\}\s*(\w+)\s*(\[[^\]]*\])?\s*(=.*)?;$", close)
                if name:
                    local = name.group(1)
                    tag = f"_wlf_{local}"
                    body = lines[i:j]
                    head = re.sub(r"^(static\s+)?(struct|union)\s*\{", r"\2 {", body[0])
                    out.append(f"typedef {head.strip()}")
                    out.extend(body[1:])
                    out.append(f"}} {tag};")
                    out.append(f"extern {tag} {local}[];")
                    renamed[local] = tag
                    i = j + 1
                    continue
            out.append(line)
            i += 1
            continue
        # single-line definition: strip the initialiser, force extern
        decl = re.sub(r"\s*=\s*.*;$", ";", s)
        decl = re.sub(r"^static\s+", "", decl)
        out.append(f"extern {decl}")
        i += 1
    return out, renamed


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", required=True)
    ap.add_argument("--unit", required=True)
    ap.add_argument("--retail", default="/var/tmp/w_lenfirst/retail")
    ap.add_argument("--obj", default="", help="the candidate object that already "
                                              "matches retail's words; omitted means "
                                              "blind (no symbol renames)")
    ap.add_argument("--out", required=True)
    args = ap.parse_args(argv)

    text = Path(args.src).read_text()
    lines = text.splitlines()
    upto = split_prologue(lines)
    head, renamed = to_extern(lines, upto)
    body = lines[upto:]

    tr = relocs(Path(args.retail) / f"{args.unit}.o")
    cr = relocs(Path(args.obj)) if args.obj and Path(args.obj).is_file() else {}
    mapping = {}
    for off, (typ, sym) in cr.items():
        if off in tr and tr[off][0] == typ and tr[off][1] != sym:
            mapping[sym] = tr[off][1]
    text2 = "\n".join(head + body) + "\n"
    for local, retail_sym in mapping.items():
        text2 = re.sub(rf"\b{re.escape(local)}\b", retail_sym, text2)
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text(text2)
    print(f"{args.unit}: {len(mapping)} symbol renames {mapping}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
