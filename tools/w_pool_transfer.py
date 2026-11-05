#!/usr/bin/env python3
"""Move a range of bytes out of a reconstructed data unit's source.

A `--foreign` TU join makes the joined unit's splits block claim pool literals the
compiler emits into the translation unit's own `.rodata`/`.sdata2`. The bytes must
then be *defined by exactly one object*, and the split gives them to the joined
unit - but a reconstructed data unit (`src/GF7E01/auto_11_80386C20_sdata2.c`)
still defines every symbol of its section, so the link reports a multiply-defined
symbol and the joined object's bytes are refused.

This tool performs the other half of the transfer: it re-cuts the data unit's
source at the adopted boundaries, drops the declarations that were adopted, and
names the resulting pieces after the units dtk now generates for them
(`auto_<section index>_<start address:08X>_<section>`), so each object's size
matches the range the split assigns it and the image is unchanged byte for byte.

    python3 tools/w_pool_transfer.py --module main --unit auto_11_80386C20_sdata2 \
        --adopt 0x80386F10..0x80386F20            # report, then --write
    python3 tools/w_pool_transfer.py --unit m8:auto_03_00000000_rodata \
        --adopt 0x1234..0x1240 --write

Every declaration in these sources names its own address, so a cut only has to
fall between declarations. The tool refuses when it cannot prove that: an
unparsable declaration, an out-of-order address, or a piece whose name the split
does not have is a hard error, never a guessed layout.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01"
BUILD = ROOT / "build" / "GF7E01"

ADDR = (re.compile(r"\blbl_([0-9A-Fa-f]{8})\b"),
        re.compile(r"\bgap_\d+_([0-9A-Fa-f]{8})_"))
DECL_SEC = re.compile(r'__declspec\(section\s+"(\.[\w.]+)"\)')


def units_of(module: str) -> list[dict]:
    data = json.loads((BUILD / "config.json").read_text())
    out = list(data["units"])
    for m in data["modules"]:
        if m["name"] == module:
            out += m["units"]
    return out


def source_path(module: str, stem: str) -> Path:
    d = ROOT / "src" / "GF7E01" / ("" if module == "main" else module)
    for ext in (".c", ".cp", ".cpp"):
        p = d / f"{stem}{ext}"
        if p.is_file():
            return p
    raise SystemExit(f"no source for {module}:{stem}")


def split_source(text: str) -> tuple[list[str], list[tuple[int, str]]]:
    """(header lines, [(address, declaration line)]) for one data unit source."""
    head: list[str] = []
    body: list[tuple[int, str]] = []
    for line in text.splitlines():
        if not body and not line.startswith("__declspec"):
            head.append(line)
            continue
        if not line.strip():
            continue
        if not line.startswith("__declspec"):
            raise SystemExit(f"unparsable line in data source: {line[:70]}")
        name = line.split(")")[-1]
        hit = next((m for rx in ADDR for m in [rx.search(line)] if m), None)
        if not hit:
            raise SystemExit(f"declaration carries no address: {line[:70]}")
        body.append((int(hit.group(1), 16), line))
    return head, body


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="main:<stem> or <module>:<stem>")
    ap.add_argument("--adopt", action="append", required=True,
                    help="start..end taken by a joined TU (repeatable)")
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args(argv)

    module, _, stem = a.unit.rpartition(":")
    module = module or "main"
    path = source_path(module, stem)
    head, body = split_source(path.read_text())
    if not body:
        raise SystemExit("data source declares nothing")
    body.sort(key=lambda x: x[0])
    adopt = []
    for spec in a.adopt:
        lo, _, hi = spec.partition("..")
        adopt.append((int(lo, 0), int(hi, 0)))
    adopt.sort()
    for i in range(1, len(adopt)):
        if adopt[i][0] < adopt[i - 1][1]:
            raise SystemExit(f"adopted ranges overlap: {a.adopt}")
    secs = {m.group(1) for m in (DECL_SEC.search(l) for _a, l in body) if m}
    if len(secs) != 1:
        raise SystemExit(f"source mixes sections: {sorted(secs)}")
    sec = secs.pop()
    # Every declared address must be strictly increasing: the source is a memory
    # dump, so an out-of-order line means the file is not a faithful layout and a
    # cut computed from it would move bytes.
    for i in range(1, len(body)):
        if body[i][0] <= body[i - 1][0]:
            raise SystemExit(f"addresses not increasing at 0x{body[i][0]:08X} "
                             f"({body[i][1][:50]})")

    # A cut is legal only if no declaration straddles it. A declaration's extent is
    # unknown here, so the cut must sit exactly on a declared address (its low edge)
    # or past the last one; anything else is refused rather than guessed.
    starts = {addr for addr, _l in body}
    for lo, hi in adopt:
        if lo not in starts:
            raise SystemExit(f"0x{lo:08X} is not the start of a declaration: a cut there "
                             f"would split one")
        if hi not in starts:
            raise SystemExit(f"0x{hi:08X} is not a declaration start: the piece after "
                             f"0x{lo:08X} could not be named")

    # Partition: segment k starts at cut k's end; declarations before the first cut
    # stay with the original unit.
    bounds = [lo for lo, _hi in adopt]
    segments: dict[int, list[str]] = {}
    dropped = 0
    for addr, line in body:
        if any(lo <= addr < hi for lo, hi in adopt):
            dropped += 1
            continue
        seg = sum(1 for b in bounds if addr >= b)
        segments.setdefault(seg, []).append(line)
    starts_of: dict[int, int] = {0: body[0][0]}
    for k, (lo, hi) in enumerate(adopt, start=1):
        starts_of[k] = hi

    # The split must already know every piece: its autogenerated unit name is
    # auto_<section index>_<start>_<section>. A piece with no unit means the join was
    # not written, and creating the file would define symbols nothing links.
    known = {u["name"] for u in units_of(module)}
    names: dict[int, str] = {}
    for k, start in starts_of.items():
        if k == 0:
            names[k] = stem
            continue
        secname = sec.lstrip(".")
        cands = [n for n in known
                 if re.fullmatch(rf"auto_\d+_{start:08X}_{secname}", n)]
        if not cands:
            raise SystemExit(f"the split has no autogenerated unit starting at "
                             f"0x{start:08X} for {sec}; write the join first")
        names[k] = cands[0]
    print(f"{module}:{stem}: {len(body)} declarations, {dropped} adopted, "
          f"{len(segments)} piece(s) in {sec}"
          + "".join(f"\n   {names[k]}: 0x{starts_of[k]:08X}.."
                    + (f"0x{adopt[k][0]:08X}" if k < len(adopt) else "end")
                    + f"  ({len(segments[k])} declarations)"
                    for k in sorted(segments)))
    if not a.write:
        return 0
    head_lines = [h for h in head if h.strip()]
    for k in sorted(segments):
        out = path if k == 0 else path.with_name(f"{names[k]}{path.suffix}")
        # Each piece is a translation unit of its own: it needs the includes and the
        # dtk extern block the header carried, and nothing else.
        out.write_text("\n".join(head_lines + segments[k]) + "\n")
        print(f"  wrote {out.relative_to(ROOT) if str(out).startswith(str(ROOT)) else out}"
              f" ({len(segments[k])} declarations)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
