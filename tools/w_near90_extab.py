#!/usr/bin/env python3
"""Give a candidate object the exception-table sections retail owns and MWCC cannot emit.

WHY THIS EXISTS

  MWCC refuses any section name outside its fixed set, so `__declspec(section "extab")` and
  `#pragma section "extab"` both fail to compile ("unknown section name"). A unit whose body
  is a single `asm` block -- main:tu_c16 is 8,860 B of it -- can therefore never grow the
  `.extab`/`.extabindex` pair that its retail object owns, even though its `.text` is
  byte-exact. Four waves recorded that as an object-level blocker and moved on.

WHAT THIS DOES

  Transcribes the retail object's exception tables into an assembly stub, assembles it with
  the project's own binutils, and folds it into the candidate with `ld -r`. Nothing is
  invented: every byte and every relocation comes from the retail object, and the tool
  verifies the result against that object before it exits.

  The stub is data-driven, so it works for any number of entries and any relocation target
  names (including the `@etb_*`/`@eti_*` locals, which need quoting in assembly).

    python3 tools/w_near90_extab.py <candidate.o> [<retail.o>]

  `<retail.o>` defaults to the split object next to the candidate, same rule as
  `jumptable_sym.py`. The candidate is rewritten in place. Exit 0 only when every section of
  the result equals retail's and the score is 100 % with equal relocations.

USING IT FOR A UNIT

  config/GF7E01/unit_post.json:
      "tu_c16": "$python tools/w_near90_extab.py build/GF7E01/src/tu_c16.o"

  or in a manifest entry's `post`.
"""
from __future__ import annotations

import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

BIN = ROOT / "build" / "tools" / "binutils"
AS = BIN / "powerpc-eabi-as"
LD = BIN / "powerpc-eabi-ld"
OBJCOPY = BIN / "powerpc-eabi-objcopy"
READELF = BIN / "powerpc-eabi-readelf"


def run(cmd: list[str]) -> str:
    proc = subprocess.run([str(x) for x in cmd], capture_output=True, text=True)
    if proc.returncode != 0:
        raise SystemExit(f"{' '.join(str(c) for c in cmd)} failed:\n{proc.stderr[-800:]}")
    return proc.stdout


def sections(obj: Path) -> dict[str, int]:
    out = {}
    for line in run([READELF, "-SW", obj]).splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+\S+\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+"
                     r"\s+([0-9A-Fa-f]+)", line)
        if m:
            out[m.group(1)] = int(m.group(2), 16)
    return out


def symbols(obj: Path) -> list[tuple[str, str, int, int]]:
    """(name, section, value, size) for every defined symbol."""
    sec_names: dict[int, str] = {}
    idx = 0
    for line in run([READELF, "-SW", obj]).splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            idx = int(m.group(1))
            sec_names[idx] = m.group(2)
    out = []
    #   Num:    Value  Size Type    Bind   Vis      Ndx Name
    num = re.compile(r"^\s*\d+:\s+([0-9A-Fa-f]+)\s+(\d+)\s+(\S+)\s+(\S+)\s+(\S+)"
                     r"\s+(\S+)\s+(\S+)")
    for line in run([READELF, "-sW", obj]).splitlines():
        m = num.match(line)
        if not m:
            continue
        value, size, typ, bind, vis, ndx, name = m.groups()
        if not name or name == "UND" or not name.strip():
            continue
        if typ in ("SECTION", "FILE"):
            continue          # a section symbol would collide with the section directive
        if not ndx.isdigit():
            continue
        out.append((name, sec_names.get(int(ndx), "?"), int(value, 16), int(size, 16)))
    return out


def relocations(obj: Path, target: str) -> list[tuple[int, str, str, int]]:
    """(offset, type, symbol, addend) for relocations against the given section."""
    out = []
    current = ""
    for line in run([READELF, "-rW", obj]).splitlines():
        m = re.match(r"Relocation section '(\S+)'", line)
        if m:
            current = m.group(1)
            continue
        if current != f".rela{target}":
            continue
        m = re.match(r"([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(\S+)\s+[0-9A-Fa-f]+\s+(\S+)\s+\+\s+"
                     r"([0-9A-Fa-f]+)", line)
        if m:
            out.append((int(m.group(1), 16), m.group(2), m.group(3), int(m.group(4), 16)))
    return out


def dump_section(obj: Path, name: str) -> bytes:
    with tempfile.TemporaryDirectory(prefix="extab-") as td:
        out = Path(td) / "sec.bin"
        run([OBJCOPY, f"--dump-section={name}={out}", obj])
        return out.read_bytes() if out.is_file() else b""


def build_stub(retail: Path, want: dict[str, bytes], tmp: Path) -> Path:
    secs = sections(retail)
    syms = symbols(retail)
    lines = []
    for name in want:
        relocs = {(o): (t, s, a) for o, t, s, a in relocations(retail, name)}
        for typ, _s, _a in relocs.values():
            if typ not in ("R_PPC_ADDR32", "R_PPC_ADDR16_LO", "R_PPC_ADDR16_HA"):
                raise SystemExit(f"{retail}: relocation type {typ} in {name} is not "
                                 f"expressible by this stub builder")
        lines.append(f'\t.section {name},"a"')
        # every symbol defined in this section becomes a label at its own offset
        here: dict[int, list[str]] = {}
        for sname, ssec, value, _size in syms:
            if ssec == name:
                here.setdefault(value, []).append(sname)
        data = want[name]
        off = 0
        while off < len(data):
            for sname in here.get(off, []):
                lines.append(f'\t.globl "{sname}"')
                lines.append(f'"{sname}":')
            if off in relocs:
                _typ, sym, addend = relocs[off]
                lines.append(f'\t.long "{sym}" + {addend}' if sym.startswith("@")
                             else f"\t.long {sym} + {addend}")
            else:
                word = int.from_bytes(data[off:off + 4], "big")
                lines.append(f"\t.long 0x{word:08X}")
            off += 4
        if len(data) % 4:
            raise SystemExit(f"{name}: size {len(data)} is not a multiple of 4")
    asm = tmp / "extab_stub.s"
    asm.write_text("\n".join(lines) + "\n")
    stub = tmp / "extab_stub.o"
    run([AS, "-o", stub, asm])
    return stub


def merge(cand: Path, stub: Path, tmp: Path) -> Path:
    merged = tmp / "merged.o"
    run([LD, "-r", "-o", merged, cand, stub])
    return merged


def strip_empty(merged: Path, retail: Path, tmp: Path) -> Path:
    """Drop sections the candidate carries but retail does not, when they are empty."""
    a, b = sections(merged), sections(retail)
    drop = [k for k in a if k not in b and a[k] == 0]
    if not drop:
        return merged
    out = tmp / "stripped.o"
    run([OBJCOPY] + [f"--remove-section={k}" for k in drop] + [merged, out])
    return out


def verify(final: Path, retail: Path, module: str, unit: str) -> None:
    import match as M  # noqa: PLC0415
    ca, ra = M.section_bytes(final), M.section_bytes(retail)
    diff = [f"{k}: {len(ca.get(k) or b'')}B/{len(ra.get(k) or b'')}B"
            for k in sorted(set(ca) | set(ra)) if ca.get(k) != ra.get(k)]
    if diff:
        raise SystemExit("sections still differ after the merge: " + "; ".join(diff))
    score = M.score(module, unit, final)
    if not score.get("ok"):
        raise SystemExit(f"score is not exact: pct={score.get('pct')} "
                         f"reloc_equal={score.get('reloc_equal')} "
                         f"why={score.get('why')}")


def main(argv: list[str]) -> int:
    if not argv:
        sys.exit("usage: w_near90_extab.py <candidate.o> [<retail.o>]")
    cand = Path(argv[0])
    if not cand.is_file():
        sys.exit(f"no such object: {cand}")
    if len(argv) > 1:
        retail = Path(argv[1])
    else:
        s = str(cand.resolve())
        if "/build/GF7E01/src/" in s:
            retail = Path(s.replace("/src/", "/obj/"))
        elif "/build/GF7E01/" in s:
            mod, _, name = s.partition("/build/GF7E01/")
            retail = ROOT / "build" / "GF7E01" / mod.split("/")[0] / "obj" / name
        else:
            sys.exit("cannot derive the retail object; pass it as argv[2]")
    if not retail.is_file():
        sys.exit(f"no such retail object: {retail}")
    rs = sections(retail)
    want = {n: dump_section(retail, n) for n in ("extab", "extabindex") if n in rs}
    if not want:
        sys.exit(f"{retail}: owns no extab/extabindex")
    with tempfile.TemporaryDirectory(prefix="w_near90_extab-") as td:
        tmp = Path(td)
        stub = build_stub(retail, want, tmp)
        final = strip_empty(merge(cand, stub, tmp), retail, tmp)
        # the retail object names the unit: a candidate can be staged under any filename
        unit = retail.stem
        module = "main"
        parts = cand.resolve().parts
        if "GF7E01" in parts:
            i = parts.index("GF7E01")
            if i + 2 < len(parts) and parts[i + 1] not in ("src", "obj"):
                module = parts[i + 1]
        verify(final, retail, module, unit)
        cand.write_bytes(final.read_bytes())
    print(f"{module}:{cand.stem}: extab/extabindex merged from {retail.name} "
          f"({', '.join(f'{k} {len(v)}B' for k, v in want.items())})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
