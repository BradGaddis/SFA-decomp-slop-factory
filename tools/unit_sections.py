#!/usr/bin/env python3
"""Does a candidate object match retail in EVERY section, or only in .text?

`unit_score` compares .text bytes and relocations. It says nothing about the other allocatable
sections, and that gap cost this project a green image: 115 units passed their own score while
differing from their retail object in `.text` length, extab/extabindex, .sdata2 or .bss, and one
.bss difference moved every symbol after it, so all 23 hash targets failed at once.

A unit is only installable if its object's section *set, sizes and contents* equal the
split object's - NOBITS sections (.bss/.sbss) included, where the symbol layout is the
content - and its relocations and defined symbols match. This is the *measurement* bar.
The installer additionally runs the four cross-unit preflights (duplicate definition,
undefined reference, lost definition, in-batch conflict), which no single-object tool can
see; `sections match` here means the object is a candidate for those preflights, not that
the link is guaranteed.

    python3 tools/unit_sections.py main:fn_801595B8 /path/to/candidate.c [--compiler GC/1.3]
                                [--flags -O4,p,-Cpp_exceptions,off] [--post "..."]
    python3 tools/unit_sections.py --staged [--module m4]   # re-check every staged source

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


def section_diff(cand: Path, retail: Path) -> list[str]:
    """Every allocatable section by (name, size, contents), NOBITS included.

    `section_bytes` maps a NOBITS section to `b""`, so `char tail[64]` and `char tail[16]`
    compared equal and this tool printed `sections match (100.00%)` for a unit the installer
    refuses on `section_map`. That is a false install verdict, not a message: the installer's
    bar is section_map (name, size, bytes) plus the NOBITS symbol layout, so this compares the
    same two things. A `.bss` has no bytes, so its *layout* is its content.
    """
    a = M.section_map(cand)
    b = M.section_map(retail)
    diff: list[str] = []
    for key in sorted(set(a) | set(b)):
        if key not in b:
            if a[key][1]:
                diff.append(f"{key}: candidate {a[key][1]} B, not in retail")
            continue
        if key not in a:
            diff.append(f"{key}: missing (retail {b[key][1]} B)")
            continue
        if a[key][1] != b[key][1]:
            diff.append(f"{key}: candidate {a[key][1]} B, retail {b[key][1]} B")
        elif a[key][2] != b[key][2]:
            diff.append(f"{key}: contents differ")
    na = M.nobits_symbols(cand)
    nb = M.nobits_symbols(retail)
    for name in sorted(set(na) | set(nb)):
        if na.get(name) == nb.get(name):
            continue
        if any(d.startswith(f"{name}:") for d in diff):
            continue          # the size difference already names it
        diff.append(f"{name}: symbol layout differs "
                    f"(candidate {len(na.get(name) or [])}, retail {len(nb.get(name) or [])})")
    return diff


def compare(module: str, stem: str, cand: Path, retail: Path) -> list[str]:
    """Kept as the name every caller already uses; one implementation, one bar."""
    return section_diff(cand, retail)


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
    from faithful import find_asm  # noqa: PLC0415 - one definition of an asm block, not two
    found = find_asm(text)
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


def parse_flags(raw: str) -> list[str] | None:
    """One flag list from every spelling a caller may use.

    `-O4,p` contains a comma, so splitting on commas turns it into `-O4` and a file named
    `p`, and mwcc then dies with an `-O` usage error that reads like a body defect. A
    comma-joined *list* (`-sdata,0`) still has to separate. Both rules are here, not in
    `main()`, so a reproducer can prove them without a compile.
    """
    import re as _re
    if not raw:
        return None
    out: list[str] = []
    # Split at a ",-" boundary so a flag that legally contains a comma keeps it.
    for chunk in _re.split(r",(?=-)", raw):
        for token in chunk.split():
            if "," in token and not _re.fullmatch(r"-O\d+,[a-z]", token):
                out.extend(part for part in token.split(",") if part)
            else:
                out.append(token)
    return out or None


_C_SOURCE_SUFFIXES = {".c", ".cp", ".cpp", ".cc", ".cxx", ".c++"}


def _ignored_extension(source: str) -> str | None:
    """The suffix mwcc will not treat as a source, or None if it will.

    mwcc decides a file is "ignored" by its extension before it reads the body, so a
    `.draft` reports "All specified files were ignored" whatever is inside it. That is an
    input-path defect, not a body defect: name the extension as the cause.
    """
    suff = Path(source).suffix.lower()
    return None if suff in _C_SOURCE_SUFFIXES else (suff or None)


def one(unit: str, source: str, compiler: str | None, flags: list[str] | None,
        post: str, built: list | None = None) -> int:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unlisted = asm_blocks(source, unit)
    if unlisted:
        print(f"{unit}: asm block(s) {unlisted} not allow-listed - not installable whatever "
              f"the sections say")
        return 1
    bad_ext = _ignored_extension(source)
    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        if bad_ext:
            print(f"{unit}: does not compile - source {source!r} has extension {bad_ext!r}, "
                  f"which mwcc does not treat as a source file (it reports 'All specified "
                  f"files were ignored'); copy it to a .c file and retry.")
        else:
            print(f"{unit}: does not compile\n{(out.get('error') or '')[-800:]}")
        return 1
    if built is not None:
        # A caller that has to look at the *object* (data symbol boundaries, which section
        # bytes cannot express) or at the *recipe* (a manifest must carry the compiler and
        # flags the measurement used) needs what this verdict was computed from; compiling
        # again would be a second compile and a second truth.
        built.append(out)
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
    # `M.score`'s `ok` is the installer's own verdict. It was computed and never read, so a
    # NOBITS layout difference (which section bytes cannot express) reached the "sections
    # match" branch. Anything `ok` names is a verdict here, whatever section class it is in.
    if not score.get("ok"):
        for name, state in sorted((score.get("sections") or {}).items()):
            if state == "diff" and not any(name in d for d in diff):
                diff.append(f"{name}: differs from retail")
    got = _defined_text(Path(out["obj"]))
    want = _defined_text(retail)
    if want and got != want:
        diff.append(f"defined symbols {got} but retail has {want}")
    pct = score.get("pct")
    if not diff:
        print(f"{unit}: sections match ({pct:.2f}%); relocations equal; "
              f"defined symbols equal")
        return 0
    print(f"{unit}: {pct:.2f}% text, but sections differ:")
    for line in diff:
        print(f"  {line}")
    return 1


def staged(src_root: Path | None = None, build_root: Path | None = None,
           runner=None, module_filter: str | None = None) -> int:
    """Check every source already staged in src/ the way one unit is checked.

    This used to call `compare()` only, on whatever `.o` happened to be on disk: no
    relocations, no NOBITS layout, no asm, no defined symbols, and no evidence the object
    came from the source at all. It reported `0 object(s) differ` for a tree the installer
    would refuse. Each staged unit now goes through `one()`, which compiles from the source
    with the registered recipe and applies every check a single-unit run applies.
    """
    src_root = Path(src_root or ROOT / "src" / "GF7E01")
    build_root = Path(build_root or ROOT / "build" / "GF7E01")
    runner = runner or one
    bad = stale = checked = 0
    for module, base in [("main", src_root)] + [(d.name, d) for d in src_root.iterdir()
                                                if d.is_dir()]:
        if module_filter and module != module_filter:
            continue
        built = build_root / ("" if module == "main" else module) / "src"
        if not built.is_dir():
            continue
        for obj in sorted(built.glob("*.o")):
            try:
                if obj.stat().st_size == 0:
                    continue      # staged but not built yet; not a section difference
            except OSError:
                continue          # vanished mid-rebuild (a concurrent gate is rewriting it)
            src = base / f"{obj.stem}.c"
            if not src.is_file():
                src = base / f"{obj.stem}.cp"
            if not src.is_file():
                continue          # object of a source that was reverted
            # A staged object older than its source is a tree that was not rebuilt after the
            # edit. The object on disk is not evidence for the source, and --staged is a gate
            # on the tree, so say that instead of silently judging the new source (or the old
            # object) as green.
            try:
                if obj.stat().st_mtime < src.stat().st_mtime:
                    stale += 1
                    print(f"{module}:{obj.stem}: stale object older than its source - rebuild "
                          f"before trusting --staged")
                    continue
            except OSError:
                continue
            checked += 1
            try:
                rc = runner(f"{module}:{obj.stem}", str(src), None, None, "")
            except Exception as exc:  # noqa: BLE001 - name it, do not hide it
                bad += 1
                print(f"{module}:{obj.stem}: measurement failed: {exc}")
                continue
            if rc:
                bad += 1
    print(f"staged: {bad} of {checked} object(s) differ from retail"
          + (f"; {stale} stale object(s) not measured" if stale else ""))
    return 1 if (bad or stale) else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("source", nargs="?")
    ap.add_argument("--staged", action="store_true")
    ap.add_argument("--module", default=None,
                    help="with --staged: only this module (main, m4, mb01a, ...)")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="")
    ap.add_argument("--post", default="")
    a = ap.parse_args(argv)
    if a.staged:
        return staged(module_filter=a.module)
    if not a.unit or not a.source:
        ap.error("need <unit> <source>, or --staged")
    return one(a.unit, a.source, a.compiler, parse_flags(a.flags), a.post)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
