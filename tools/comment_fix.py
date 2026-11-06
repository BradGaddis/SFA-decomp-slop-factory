#!/usr/bin/env python3
"""Make MWCC's `.comment` array agree with the symbol table of a split object.

mwldeppc parses `.comment` as a PARALLEL ARRAY to `.symtab`: a 0x2C header followed
by one 8-byte record per symbol entry, indexed by symbol number. dtk synthesises a
split object's `.comment` from the retail section, so the array can be any length -
and when it is the wrong length the linker does not fail, it spins: measured on
`auto_03_80135C1C_text.o`, whose 0x1D4-byte comment made `mwldeppc` read the whole
4,906-object response file and then sit at 99% CPU with a 0-byte output for as long
as it was left. Every other object linked in 10 ms, and the same object with its
`.comment` stripped linked in 6.5 s.

Stripping is not the fix: the records carry the per-symbol kind that decides the
extabindex entry width (a pool marker on an extab symbol makes mwldeppc emit 16
bytes where retail has 12), so dropping them trades a hang for a wrong image. This
rebuilds the array to exactly one record per symbol, deriving the kind from the
symbol's own binding and section, and leaves a correct array untouched.

    python3 tools/comment_fix.py --check build/GF7E01/obj/x.o            # main
    python3 tools/comment_fix.py --check build/GF7E01/mbg0/obj/fn_19_8580.o

Retail split objects live at `build/GF7E01/[<module>/]obj/<unit>.o`: the `--glob` default
below covers main only, so a REL module needs its directory named.
    python3 tools/comment_fix.py --apply            # every split object
"""
from __future__ import annotations

import argparse
import subprocess
import sys
import tempfile
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
BIN = ROOT / "build" / "tools" / "binutils"
OBJCOPY = BIN / "powerpc-eabi-objcopy"
HEADER = 0x2C
RECORD = 8
MAGIC = b"CodeWarrior"
POOL = b"\0\0\0\x08"
FILE = b"\0\0\0\x01"
UNDEF = b"\0\0\0\0"
DEFINED = b"\0\0\0\x04"


def _sections(path: Path, pattern: str) -> list[Path]:
    if path.is_file():
        return [path]
    if "*" in str(path):
        return sorted(path.parent.glob(path.name))
    return sorted(path.glob(pattern))


def inspect(obj: Path) -> tuple[int, int, bytes, list[dict]] | None:
    """(symbols, needed records, header, symbol rows) or None when there is no comment."""
    with open(obj, "rb") as fh:
        elf = ELFFile(fh)
        sec = elf.get_section_by_name(".comment")
        if sec is None:
            return None
        blob = sec.data()
        symtab = elf.get_section_by_name(".symtab")
        if symtab is None:
            return None
        rows = []
        for sym in symtab.iter_symbols():
            rows.append({
                "name": sym.name,
                "sec": sym["st_shndx"] if isinstance(sym["st_shndx"], str) else None,
                "type": sym["st_info"]["type"],
                "undef": sym["st_shndx"] == "SHN_UNDEF",
            })
    return len(rows), HEADER + RECORD * len(rows), blob, rows


def rebuild(blob: bytes, rows: list[dict]) -> bytes:
    """The header as-is, then one record per symbol, kinds derived from the symbols."""
    header = blob[:HEADER] if blob[:len(MAGIC)] == MAGIC else (MAGIC + b"\0" * (HEADER - len(MAGIC)))
    out = bytearray(header.ljust(HEADER, b"\0"))
    for row in rows:
        if row["type"] == "STT_FILE":
            kind = FILE
        elif row["undef"]:
            kind = UNDEF
        elif row["name"].startswith("@") or "@" in row["name"]:
            kind = POOL
        else:
            kind = DEFINED
        out += kind + b"\0" * (RECORD - len(kind))
    return bytes(out)


def fix(obj: Path, apply: bool) -> str:
    got = inspect(obj)
    if got is None:
        return "no-comment"
    have, want, blob, rows = got
    if want == len(blob):
        return "ok"
    if not apply:
        return f"mismatch {len(blob)} != {want} ({have} symbols)"
    with tempfile.NamedTemporaryFile(prefix="comment-", suffix=".bin", delete=False) as fh:
        fh.write(rebuild(blob, rows))
        tmp = Path(fh.name)
    try:
        proc = subprocess.run(
            [str(OBJCOPY), "--remove-section", ".comment",
             "--add-section", f".comment={tmp}",
             "--set-section-flags", ".comment=noload,readonly", str(obj)],
            capture_output=True, text=True)
        if proc.returncode != 0:
            return f"objcopy failed: {(proc.stderr or proc.stdout).strip()[:160]}"
    finally:
        tmp.unlink(missing_ok=True)
    after = inspect(obj)
    if after is None or after[1] != len(after[2]):
        return "rewrite did not converge"
    return f"fixed {len(blob)} -> {after[1]}"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("paths", nargs="*", default=[])
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--glob", default="build/GF7E01/obj/*.o")
    a = ap.parse_args(argv)
    targets: list[Path] = []
    for name in a.paths or [a.glob]:
        targets.extend(_sections(Path(name), "*"))
    if not targets:
        print("comment_fix: nothing to do")
        return 0
    counts: dict[str, int] = {}
    for obj in targets:
        state = fix(obj, a.apply)
        key = state.split(" ")[0]
        counts[key] = counts.get(key, 0) + 1
        if key not in ("ok", "no-comment") and a.apply:
            print(f"  {obj.name}: {state}")
    print("comment_fix: " + ", ".join(f"{k}={v}" for k, v in sorted(counts.items())))
    return 1 if (not a.apply and counts.get("mismatch")) else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
