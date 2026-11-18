#!/usr/bin/env python3
"""w_repair2: delete allocatable sections the retail object does not have.

`data_extern.py` zeroes a section (SHF_ALLOC off, size 0) which satisfies the
installer's preflight - it ignores zero-size extras - but `unit_sections.py`
compares section *names* too, so a zero-size `.sbss` left behind prints
"candidate 0 B, retail 0 B" and fails the acceptance the operator reads. The
retail object for a text-only unit has no such section at all, so the honest fix is
to remove it once its symbols have been externalised or stripped.

    python3 tools/w_repair2_drop_sections.py <obj> <sec> [<sec>...]
"""
from __future__ import annotations

import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"

sys.path.insert(0, str(ROOT / "tools"))
import mwcomment  # noqa: E402


SECTION_RX = re.compile(
    r"^\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+"
    r"([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+(\S+)")


def _sections(path: Path) -> list[tuple[str, str, int, int]]:
    """(name, type, flags, size) for every section, in table order.

    Parsed by COLUMN, not by "the Nth whitespace token": the flags column is a letter string
    that may be blank, and the empty name of section 0 shifts every naive split.
    """
    hdr = subprocess.run([str(READELF), "-SW", str(path)], capture_output=True,
                         text=True).stdout
    out: list[tuple[str, str, int, int]] = []
    for line in hdr.splitlines():
        m = SECTION_RX.match(line)
        if not m:
            continue
        name, typ, _addr, _off, size, _es, flags = m.groups()
        try:
            size_i = int(size, 16)
        except ValueError:
            size_i = 0
        out.append((name, typ, 0x2 if "A" in flags else 0, size_i))
    return out


def _candidate_only_alloc(obj: Path, retail: Path) -> list[str]:
    """ALLOC sections the candidate carries that the retail object does not own.

    The whole point of this tool is "retail's unit does not own this section", so the
    operator had to name the section by hand - and a chain (which cannot know the name)
    either omitted the step or died on a usage error. Given the retail object the answer is
    a diff, not a guess. `.text`/`.comment`/relocation and symbol sections are never dropped:
    they are the object's own contents, not surplus data; a ZERO-SIZE extra `.sbss` is still
    an extra - unit_sections compares names, so it fails the acceptance while contributing
    nothing.
    """
    return _pick_drop(_sections(obj), _sections(retail))


def _pick_drop(cand: list[tuple[str, str, int, int]],
               retail: list[tuple[str, str, int, int]]) -> list[str]:
    """The pure selection: candidate ALLOC sections absent from the retail object."""
    keep = {".text", ".comment", ".shstrtab", ".symtab", ".strtab"}
    want = {n for n, _t, _f, _s in retail}
    drop = []
    for name, _typ, flags, _size in cand:
        if not flags & 0x2 or not name or name in keep or name in want:
            continue
        if name.startswith((".rela", ".rel.")):
            continue
        drop.append(name)
    return drop


def _defined_symbols(obj: Path, sections: list[str]) -> list[str]:
    """Names of the symbols DEFINED in one of `sections`, so objcopy can strip them."""
    hdr = subprocess.run([str(READELF), "-sW", str(obj)], capture_output=True,
                         text=True).stdout
    # Section indices come from the section table; readelf prints them in brackets there and
    # as a bare number (or UND/ABS/COM) in the symbol table's Ndx column.
    idx = {}
    for line in subprocess.run([str(READELF), "-SW", str(obj)], capture_output=True,
                               text=True).stdout.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            idx[m.group(2)] = m.group(1)
    want = {idx[n] for n in sections if n in idx}
    out: list[str] = []
    for line in hdr.splitlines():
        # Num: Value Size Type Bind Vis Ndx Name
        m = re.match(r"\s*\d+:\s+[0-9A-Fa-f]+\s+\d+\s+(\S+)\s+(\S+)\s+(\S+)"
                     r"\s+(\S+)\s+(\S+)\s*$", line)
        if not m:
            continue
        _typ, bind, _vis, ndx, name = m.groups()
        if ndx in want and name not in ("", "UND") and bind in ("LOCAL", "GLOBAL", "WEAK"):
            out.append(name)
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: w_repair2_drop_sections.py <obj> [<sec> ...] | <obj> <retail.o>\n"
              "       with the retail object and no section names, drop every ALLOC data "
              "section retail does not own", file=sys.stderr)
        return 1
    obj = Path(argv[0])
    retail = Path(argv[1])
    if len(argv) == 2 and retail.suffix == ".o" and retail.is_file():
        names = _candidate_only_alloc(obj, retail)
        if not names:
            print("w_repair2_drop_sections: the object owns no section retail does not",
                  file=sys.stderr)
            return 0
    else:
        names = argv[1:]
    hdr = subprocess.run([str(READELF), "-SW", str(obj)], capture_output=True,
                         text=True).stdout
    have = set()
    for line in hdr.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)", line)
        if m:
            have.add(m.group(1))
    drop = [n for n in names if n in have]
    skip = [n for n in names if n not in have]
    if skip:
        print(f"w_repair2_drop_sections: not present: {', '.join(skip)}", file=sys.stderr)
    if not drop:
        return 0
    with tempfile.NamedTemporaryFile(delete=False, dir=str(obj.parent)) as tmp:
        out = tmp.name
    snap = mwcomment.snapshot(obj)
    args = [str(OBJCOPY)]
    # A SECTION OWNS ITS SYMBOLS.  `--remove-section .data` fails with "symbol `@33' required
    # but not present" whenever the compiler parked a local symbol inside the section (a
    # private `@N` initialiser, a static array), which is the normal case for the data this
    # tool exists to drop - main:__OSUnhandledException's 64-byte `.data` is exactly that, and
    # the whole close stopped there.  Strip every symbol DEFINED in a dropped section first;
    # a symbol a surviving section still references then fails objcopy loudly rather than
    # leaving a dangling relocation, which is the refusal we want.
    for n in _defined_symbols(obj, drop):
        args += ["--strip-symbol", n]
    for n in drop:
        args += ["--remove-section", n]
    args += [str(obj), out]
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"w_repair2_drop_sections: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    Path(out).replace(obj)
    if mwcomment.realign(snap, obj):
        print(f"w_repair2_drop_sections: {obj.name}: .comment realigned to the "
              f"{len(mwcomment.symbols(obj))}-symbol table")
    print(f"w_repair2_drop_sections: {obj.name}: removed {', '.join(drop)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
