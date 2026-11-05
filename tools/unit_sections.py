#!/usr/bin/env python3
"""Does a candidate object match retail in EVERY section, or only in .text?

`unit_score` compares .text bytes and relocations. It says nothing about the other allocatable
sections, and that gap cost this project a green image: 115 units passed their own score while
differing from their retail object in `.text` length, extab/extabindex, .sdata2 or .bss, and one
.bss difference moved every symbol after it, so all 23 hash targets failed at once.

A unit is only installable if its object's section *set and contents* equal the split object's.

    python3 tools/unit_sections.py main:fn_801595B8 /path/to/candidate.c [--compiler GC/1.3]
                                [--flags -O4,p,-Cpp_exceptions,off] [--post "..."]
    python3 tools/unit_sections.py --staged          # check everything already in src/

Exit 0 when every section matches, 1 when any differs (and it prints which).
"""
from __future__ import annotations

import argparse
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402


def _defined_text(path: Path) -> list[str]:
    """Global function symbols the object defines, sorted."""
    nm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
    if not nm.is_file() or not Path(path).is_file():
        return []
    import subprocess  # noqa: PLC0415
    out = subprocess.run([str(nm), "--defined-only", str(path)],
                         capture_output=True, text=True).stdout
    names = [line.split()[2] for line in out.splitlines()
             if len(line.split()) >= 3 and line.split()[1] in ("T", "W")]
    return sorted(names)


def compare(module: str, stem: str, cand: Path, retail: Path) -> list[str]:
    a = M.section_bytes(cand)
    b = M.section_bytes(retail)
    diff = []
    for key in sorted(set(a) | set(b)):
        if a.get(key) != b.get(key):
            la = len(a.get(key) or b"")
            lb = len(b.get(key) or b"")
            diff.append(f"{key}: candidate {la} B, retail {lb} B")
    return diff


def asm_blocks(source: str, unit: str) -> list[str]:
    """asm blocks in the candidate that the allow-list does not name.

    The installer refuses these (`asm block(s) [...] not allow-listed`) but this tool used to
    report `sections match`, so a drain measured units as installable and the install then
    rejected them for a reason the measurement never saw. `tu_c16` (8,860 B) and `OSContext`
    (2,076 B) both looked installable and both carry hand-written asm. Report it here, first,
    because it is a property of the source and outranks any section difference.
    """
    import json  # noqa: PLC0415
    import re  # noqa: PLC0415
    path = Path(source)
    if not path.is_file():
        return []
    text = path.read_text(errors="replace")
    found: list[str] = []
    from faithful import ASM_DEF  # noqa: PLC0415 - one definition of an asm block, not two
    for m in ASM_DEF.finditer(text):
        if not re.match(r"^\s*//", text[text.rfind("\n", 0, m.start()) + 1:m.start()]):
            found.append(m.group(1))
    if re.search(r"^\s*(?:__asm|asm)\s*\{", text, re.M):
        found.append("<asm{} block>")
    if not found:
        return []
    allowed_cfg = ROOT / "config" / "GF7E01" / "asm_allowed.json"
    try:
        allowed = json.loads(allowed_cfg.read_text())
    except (OSError, ValueError):
        allowed = {}
    names = set(allowed.get(unit, []) or allowed.get(unit.rpartition(":")[2], []))
    # A "*" entry allow-lists every block in that unit. `faithful.py` has honoured this since it
    # was written (`if "*" in names`); this function did not, so it refused units the installer
    # and the tree report both accept. 34 units carry "*"; 23 of them have a source with an asm
    # block, and every one of those measured "not installable" here while being installed work.
    if "*" in names:
        return []
    return [name for name in found if name not in names]


def one(unit: str, source: str, compiler: str | None, flags: list[str] | None,
        post: str) -> int:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unlisted = asm_blocks(source, unit)
    if unlisted:
        print(f"{unit}: asm block(s) {unlisted} not allow-listed - not installable whatever "
              f"the sections say")
        return 1
    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        print(f"{unit}: does not compile\n{(out.get('error') or '')[-800:]}")
        return 1
    score = out.get("score") or {}
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    diff = compare(module, stem, Path(out["obj"]), retail)
    # A candidate can be byte-exact in every section and still be unlinkable: in C++ a
    # definition without `extern "C"` is mangled, so the object exports `fn_8_27240__FP1B`
    # where the split expects `fn_8_27240`. Seven m4 destructor units passed this tool and
    # then failed the link with "Failed to find symbol fn_8_27240 in any module". The defined
    # text symbols are part of the contract, so check them here rather than at the link.
    # Section *bytes* equality is not relocation equality: two objects can hold identical
    # bytes in every section and still name different targets, and the installer refuses
    # those. `m10:fn_13_16C8` reported `sections match` here and `reloc_equal=False` at the
    # install, so a drain measured it as ready and the gate threw it away.
    if score.get("reloc_equal") is False:
        diff.append("relocations differ from retail")
    if score.get("extra_sections"):
        diff.append(f"extra section(s) {list(score['extra_sections'])}")
    got = _defined_text(Path(out["obj"]))
    want = _defined_text(retail)
    if want and got != want:
        diff.append(f"defined symbols {got} but retail has {want}")
    pct = score.get("pct")
    if not diff:
        print(f"{unit}: sections match ({pct:.2f}%)")
        return 0
    print(f"{unit}: {pct:.2f}% text, but sections differ:")
    for line in diff:
        print(f"  {line}")
    return 1


def staged() -> int:
    root = ROOT / "src" / "GF7E01"
    bad = 0
    for module, base in [(("main"), root)] + [(d.name, d) for d in root.iterdir() if d.is_dir()]:
        built = (ROOT / "build" / "GF7E01" / ("" if module == "main" else module) / "src")
        if not built.is_dir():
            continue
        for obj in built.glob("*.o"):
            try:
                if obj.stat().st_size == 0:
                    continue      # staged but not built yet; not a section difference
            except OSError:
                continue          # vanished mid-rebuild (a concurrent gate is rewriting it)
            retail = M.unit_paths(module, obj.stem)["retail"]
            if not retail.is_file():
                continue
            src = base / f"{obj.stem}.c"
            if not src.is_file() and not (base / f"{obj.stem}.cp").is_file():
                continue          # object of a source that was reverted
            try:
                diff = compare(module, obj.stem, obj, retail)
            except Exception:     # noqa: BLE001 - a concurrent rebuild is not a unit difference
                continue
            if diff:
                bad += 1
                print(f"{module}:{obj.stem}: " + "; ".join(diff[:4]))
    print(f"staged: {bad} object(s) differ from retail")
    return 1 if bad else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("source", nargs="?")
    ap.add_argument("--staged", action="store_true")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="")
    ap.add_argument("--post", default="")
    a = ap.parse_args(argv)
    if a.staged:
        return staged()
    if not a.unit or not a.source:
        ap.error("need <unit> <source>, or --staged")
    # `-O4,p` contains a comma, so splitting on commas turns it into `-O4` and a file named `p`.
    # Whitespace is the separator; a comma-separated list is still accepted when it is not part
    # of a flag value.
    # Split at a ",-" boundary so a comma-joined flag list works while a flag that legally
    # contains a comma keeps it: `-O4,p,-sdata,0` -> ['-O4,p', '-sdata', '0'], and
    # `-O4,p -sdata 0` works by whitespace. The old split broke every mwcc invocation that used
    # the documented comma form ('Unknown option -sdata ... while parsing option -O').
    import re as _re
    raw: list[str] = []
    for chunk in _re.split(r",(?=-)", a.flags):
        for token in chunk.split():
            # `-O4,p` is one legal option; `-sdata,0` is a joined list and must separate.
            if "," in token and not _re.fullmatch(r"-O\d+,[a-z]", token):
                raw.extend(part for part in token.split(",") if part)
            else:
                raw.append(token)
    flags = raw or None
    return one(a.unit, a.source, a.compiler, flags, a.post)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
