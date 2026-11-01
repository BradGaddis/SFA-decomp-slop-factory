#!/usr/bin/env python3
"""Produce candidate sources for the data units `tools/data_gen.py` cannot transcribe as-is.

data_gen reads dtk's split asm literally, and four things in that asm are not source data:

1. a trailing `# NaN` comment on a `.4byte` (dtk annotating a float-looking word) — the cell is
   still a plain integer word;
2. `.ascii "sim:"` — a rodata string with no terminator; data_gen has no `.ascii` because no
   *text* unit needed one. Transcribe it as the same bytes (`.byte 0x73,...`), which is what the
   original source's `char[]` initialiser compiled to;
3. `.obj` blocks with no directives — zero-byte alignment placeholders;
4. `gap_*` / `pad_*` blocks — the retail compiler's *alignment padding*, which dtk materialised as
   objects. The shipped source never declared them; declaring them again makes mwcc align the
   padding object itself to 4 and shifts every following symbol. Dropping them lets ordinary
   object alignment regenerate the padding, which is both byte-exact and the faithful source —
   but for NOBITS sections the declared form sometimes lays out better, so both variants are
   emitted and the scorer picks.

Cells that reference dtk's internal `@etb_` labels are not the transcriber's problem: they are
relocations against a name C cannot declare, and `tools/data_sym.py` renames our object's symbol
to that name after the compile. So this emits a candidate for every unit that has *data* at all;
`solve.py` decides which candidates are audit-clean.

    python3 data_fix.py --units all --out /var/tmp/w_prep/src_data2
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))

import data_gen as G  # noqa: E402

DIRECTIVE = re.compile(r"^(\s*)(\.\w+)(\s+)(.*)$")
GAPNAME = re.compile(r"^(gap|pad)_")
STRING = re.compile(r'^"((?:[^"\\]|\\.)*)"\s*$')
QUOTED_SYM = re.compile(r'^"(@[^"]+)"(\s*\+\s*(?:0x[0-9A-Fa-f]+|\d+))?$')


def dtk_alias(name: str) -> str:
    """dtk's `@etb_80008000` -> a C identifier tools/data_sym.py renames back."""
    return "_dtk_" + re.sub(r"[^A-Za-z0-9_]", "_", name).lstrip("_")


def clean_cell(value: str) -> str:
    """Strip a trailing dtk comment, and give a quoted dtk label a C-legal stand-in."""
    # The comment marker is `#`, but a string literal may contain one: `.string "#%d %s"` lost
    # its contents to a naive split and emitted zeros (measured: 8 bytes of
    # main:auto_11_80386C20_sdata2 at 0x1450). Only strip from outside the quoted run.
    text = value.strip()
    if text.startswith('"'):
        i = 1
        while i < len(text):
            if text[i] == "\\":
                i += 2
                continue
            if text[i] == '"':
                break
            i += 1
        head, tail = text[:i + 1], text[i + 1:]
        text = (head + tail.split("#", 1)[0]).strip()
    else:
        text = text.split("#", 1)[0].strip()
    m = QUOTED_SYM.match(text)
    if m:
        return dtk_alias(m.group(1)) + (m.group(2) or "")
    return text


def ascii_to_bytes(value: str) -> str | None:
    """`"sim:"` -> `.byte` list of the same bytes, for the `.ascii` directive data_gen lacks."""
    m = STRING.match(value.strip())
    if not m:
        return None
    raw = m.group(1).encode("latin-1").decode("unicode_escape").encode("latin-1")
    return ".byte " + ", ".join(f"0x{b:02X}" for b in raw)


def patch(src: Path, dst: Path, mode: str) -> tuple[Path, list[str]]:
    """mode: 'drop' (never declare padding), 'keep' (always), 'auto' (declare it when its retail
    offset is 4-aligned, which is the only case mwcc can reproduce)."""
    notes: list[str] = []
    out: list[str] = []
    cur: str | None = None
    head = ""
    block: list[str] = []
    dropped = kept = 0
    offset = 0
    for line in src.read_text(errors="replace").splitlines():
        m = G.OBJ_OFF_RE.match(line)
        if m:
            offset = int(m.group(1), 16)
        m = G.OBJ_RE.match(line)
        if m:
            cur, block, head = m.group(1), [], line
            continue
        if G.END_RE.match(line) and cur is not None:
            body = [b for b in block if DIRECTIVE.match(b)]
            padding = GAPNAME.match(cur) is not None
            gauge = padding and (mode == "drop" or (mode == "auto" and offset % 4))
            if not body:
                notes.append(f"dropped zero-size object {cur}")
            elif gauge:
                dropped += 1
            else:
                if padding:
                    kept += 1
                out.append(head)
                out.extend(block)
                out.append(".endobj")
            cur, block = None, []
            continue
        if cur is not None:
            d = DIRECTIVE.match(line)
            if d:
                directive, value = d.group(2), clean_cell(d.group(4))
                if directive == ".ascii":
                    converted = ascii_to_bytes(value)
                    if converted:
                        block.append(f"{d.group(1)}{converted}")
                        continue
                block.append(f"{d.group(1)}{directive}{d.group(3)}{value}")
            else:
                block.append(line)
            continue
        out.append(line)
    if dropped:
        notes.append(f"dropped {dropped} alignment-padding object(s)")
    if kept:
        notes.append(f"kept {kept} 4-aligned padding object(s)")
    dst.write_text("\n".join(out) + "\n")
    return dst, notes


def drop_self_externs(text: str) -> str:
    """`extern u8 X[];` for a symbol this same file defines is a redeclaration, not an extern.

    A table that points at itself (`lbl_A[3] = { ..., (u8*) lbl_A + 0x10 }`) makes data_gen treat
    its own object as an external reference; emitting both the extern and the definition is a
    compile error, and the extern is the one that is wrong.
    """
    defined = set(re.findall(r"^\s*(?:static\s+)?(?:__declspec\(section \"[^\"]+\"\)\s*)?"
                             r"u8\*?\s+([A-Za-z_]\w*)\s*\[[^\]]*\]\s*=", text, re.M))
    out = []
    for line in text.splitlines():
        m = re.match(r"^extern u8 ([A-Za-z_]\w*)\[\];$", line)
        if m and m.group(1) in defined:
            continue
        out.append(line)
    return "\n".join(out) + "\n"


def unmatched() -> list[tuple[str, str, int]]:
    conn = sqlite3.connect(ROOT / "scratch" / "data" / "project.db")
    return conn.execute(
        "SELECT module, name, data_size FROM unit WHERE kind='data' AND status='asm' "
        "ORDER BY data_size").fetchall()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*", default=["all"])
    ap.add_argument("--out", default="/var/tmp/w_prep/src_data2")
    ap.add_argument("--candidates", default="/var/tmp/w_prep/cand_data.json")
    args = ap.parse_args(argv)

    rows = unmatched() if args.units == ["all"] else [
        (u.rpartition(":")[0] or "main", u.rpartition(":")[2], 0) for u in args.units]
    base = Path(args.out)
    real_asm = G.asm_path
    cands: list[dict] = []
    rejected: list[dict] = []
    for module, unit, size in rows:
        for variant, mode in (("auto", "auto"), ("drop", "drop"), ("keep", "keep")):
            work = base / variant
            (work / "asm").mkdir(parents=True, exist_ok=True)
            patched, notes = patch(real_asm(module, unit),
                                   work / "asm" / f"{module}__{unit}.s", mode)
            G.asm_path = lambda m, u, _p=patched: _p
            try:
                text, problems = G.generate(module, unit)
            finally:
                G.asm_path = real_asm
            if text is None:
                if variant == "auto":
                    rejected.append({"unit": unit, "module": module, "size": size,
                                     "why": "; ".join(problems)})
                    print(f"{module}:{unit:<30} {size:7d}B REJECT {'; '.join(problems)}")
                break
            src = work / f"{module}__{unit}.c"
            src.write_text(drop_self_externs(text))
            cands.append({"unit": unit, "module": module, "size": size, "src": str(src),
                          "notes": notes})
    Path(args.candidates).write_text(json.dumps(cands, indent=1) + "\n")
    Path(str(args.candidates).replace(".json", "_rejected.json")).write_text(
        json.dumps(rejected, indent=1) + "\n")
    print(json.dumps({"candidates": len(cands), "rejected": len(rejected)}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
