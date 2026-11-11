#!/usr/bin/env python3
"""Fix "Small data relocation" link errors by giving the DECLARATION its real section.

WHY THIS EXISTS
---------------
MWCC picks the access form from the DECLARATION. `extern u32 lbl_80298300;` is compiled as an
sda21 (small-data) reference, and if the definition actually lives in `.data`, `.rodata` or
`.bss`, mwldeppc refuses the whole image:

    Small data relocation (109) in function 'fn_801E5D98'
    ... requires that symbol 'lbl_80298300'
    ... be in a small data section but is in .data

The object-level screen (`unit_sections`) cannot see this - the unit's own sections, relocations
and symtab all match retail - so a lane installs a body that is individually perfect and the
LINK breaks for everyone else. Four units did exactly that in one wave (fn_801D11C8,
fn_801E5D98, m0/fn_4_316C, m8/fn_11_38D38).

WHAT IT DOES
------------
Reads the linker's own refusal (the `Small data relocation (109)` blocks), and for each
(function, symbol, section) it finds the source that defines the function, rewrites the extern
declaration of that symbol to carry `__declspec(section "<sec>")`, and reports it. The linker's
message is the authority - a blanket "every extern needs a section" pass would rewrite 7000+
declarations that are correct today.

    python3 tools/fix_section_decls.py                     # report (parses the last link failure)
    python3 tools/fix_section_decls.py --write             # apply
    python3 tools/fix_section_decls.py --log path/to.log --write
    python3 tools/fix_section_decls.py --scan              # advisory: externs whose symbol is
                                                           # defined in a non-small section

Exit 0 when nothing is left to fix in the parsed log (after --write), 1 otherwise, 2 on setup
errors.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
DEFAULT_LOG = ROOT / "build" / "scratch" / "link_screen" / "last_build_failure.log"

SMALL = (".sdata", ".sbss", ".sdata2", ".sdata0", ".sbss2")
BLOCK = re.compile(
    r"Small data relocation \(\d+\) in function '(?P<fn>[^']+)'"
    r".*?requires that symbol '(?P<sym>[^']+)'"
    r".*?be in a small data section but is in (?P<sec>\.?[A-Za-z0-9_.]+);",
    re.DOTALL)


def parse_log(path: Path) -> list[dict]:
    text = path.read_text(errors="replace")
    out, seen = [], set()
    for m in BLOCK.finditer(text):
        key = (m.group("fn"), m.group("sym"), m.group("sec"))
        if key in seen:
            continue
        seen.add(key)
        out.append({"fn": m.group("fn"), "sym": m.group("sym"), "section": m.group("sec")})
    return out


def _files_defining(fn: str) -> list[Path]:
    pat = re.compile(r"^[A-Za-z_][\w \t\*]*\b" + re.escape(fn) + r"\s*\(", re.MULTILINE)
    hits = []
    for src in sorted((ROOT / "src").rglob("*")):
        if src.suffix not in (".c", ".cp", ".cpp"):
            continue
        try:
            if pat.search(src.read_text(errors="replace")):
                hits.append(src)
        except OSError:
            continue
    return hits


def fix_one(row: dict, write: bool) -> str:
    """Rewrite the extern for `row['sym']` in the file that defines `row['fn']`."""
    decl = re.compile(
        r"^(?P<ind>[ \t]*)extern\b(?P<pre>[^;{]*?)\b" + re.escape(row["sym"]) +
        r"\b(?P<post>[^;{]*);", re.MULTILINE)
    for src in _files_defining(row["fn"]):
        text = src.read_text(errors="replace")
        m = decl.search(text)
        if not m:
            continue
        if '__declspec(section' in m.group(0):
            return f"{src.relative_to(ROOT)}: already declared with a section"
        new = (f'{m.group("ind")}__declspec(section "{row["section"]}") extern'
               f'{m.group("pre")}{row["sym"]}{m.group("post")};')
        if write:
            src.write_text(text[:m.start()] + new + text[m.end():])
        return f"{src.relative_to(ROOT)}: {row['sym']} -> section \"{row['section']}\""
    return f"NO SOURCE FOUND that defines {row['fn']} and declares {row['sym']}"


def to_array_form(fn: str, sym: str, write: bool) -> str:
    """Rewrite `extern T sym;` to `extern T sym[];` and its value uses to `sym[0]`.

    MWCC picks SDA21 for a plain scalar extern and HA/LO for an unknown-size array, and retail
    uses HA/LO for every cross-unit data symbol in this game. `__declspec(section ".bss")` is a
    hard error ("only use the initialized section name") and a `.rodata` declspec can still
    produce an SDA21 that dtk cannot write into a REL, so the ARRAY is the spelling that both
    links and reproduces retail.
    """
    decl = re.compile(r"^(?P<ind>[ \t]*)extern[ \t]+(?P<type>[^;{]*?)\b" + re.escape(sym) +
                      r"\b(?P<post>[^;{]*);", re.MULTILINE)
    for src in _files_defining(fn):
        text = src.read_text(errors="replace")
        m = decl.search(text)
        if not m or m.group(0).rstrip().endswith("[];"):
            continue
        if "[" in m.group("post"):
            continue                      # already an array
        new_decl = f'{m.group("ind")}extern {m.group("type")}{sym}[]{m.group("post")};'
        body = text[:m.start()] + new_decl + text[m.end():]
        # value uses: sym not followed by '[' and not preceded by '&'
        body = re.sub(r"(?<![&\w])" + re.escape(sym) + r"(?!\s*\[)(?!\w)", sym + "[0]", body)
        # the declaration itself must not have been rewritten
        body = body.replace(f"{sym}[0][]", f"{sym}[]")
        if write:
            src.write_text(body)
        return f"{src.relative_to(ROOT)}: {sym} -> array form (HA/LO)"
    return f"NO SOURCE for {fn}/{sym}"


def scan() -> int:
    """Advisory: externs whose symbol is defined in a non-small section."""
    sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    secmap: dict[str, str] = {}
    for obj in sorted((ROOT / "build" / "GF7E01").rglob("obj/*.o")):
        try:
            elf = Elf(obj)
            names = [s["name"] for s in elf.sections]
            for s in elf.symbols():
                nm, shndx = s.get("name") or "", s.get("shndx")
                if nm.startswith("lbl_") and shndx and shndx < len(names) \
                        and names[shndx] not in (".text", "", "UND"):
                    secmap.setdefault(nm, names[shndx])
        except Exception:  # noqa: BLE001
            continue
    pat = re.compile(r"^[ \t]*extern\b[^;{]*?\b(lbl_[A-Za-z0-9_]+)\b[^;{]*;", re.MULTILINE)
    n = 0
    for src in sorted((ROOT / "src").rglob("*")):
        if src.suffix not in (".c", ".cp", ".cpp"):
            continue
        for m in pat.finditer(src.read_text(errors="replace")):
            sec = secmap.get(m.group(1))
            if sec and sec not in SMALL:
                n += 1
                print(f"{src.relative_to(ROOT)}: {m.group(1)} is in {sec} "
                      f"(declared plainly - fine unless the linker names it)")
    print(f"scan: {n} advisory declaration(s); the LINK LOG decides, not this list")
    return 0


def main(argv: list[str]) -> int:
    if "--scan" in argv:
        return scan()
    write = "--write" in argv
    log = DEFAULT_LOG
    for i, a in enumerate(argv):
        if a == "--log" and i + 1 < len(argv):
            log = Path(argv[i + 1])
        elif a.startswith("--log="):
            log = Path(a.split("=", 1)[1])
    if not log.is_file():
        print(f"fix_section_decls: no link log at {log} - run tools/build_tree.py first",
              file=sys.stderr)
        return 2
    rows = parse_log(log)
    if "--arrays" in argv:
        for r in rows:
            print(to_array_form(r["fn"], r["sym"], write))
        if not write:
            print(f"fix_section_decls: {len(rows)} declaration(s) to convert; re-run with "
                  f"--write")
            return 1
        return 0
    if not rows:
        print("fix_section_decls: no 'Small data relocation' block in the log")
        return 0
    for r in rows:
        print(f'{r["fn"]} needs {r["sym"]} declared in "{r["section"]}": '
              f"{fix_one(r, write)}")
    if not write:
        print(f"fix_section_decls: {len(rows)} declaration(s) to fix; re-run with --write "
              f"then tools/build_tree.py")
        return 1
    print(f"fix_section_decls: patched {len(rows)} declaration(s); rebuild with "
          f"tools/build_tree.py")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
