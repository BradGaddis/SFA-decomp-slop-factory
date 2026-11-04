#!/usr/bin/env python3
"""w_tri_sib.py - derive the mbg1/mbg2 siblings of an mbg0 body by relocation map.

    python3 tools/w_tri_sib.py --group mbg0:fn_19_98A0 mbg1:fn_20_98A0 mbg2:fn_21_98C0 \
        --src /var/tmp/w_tri/src/fn_19_98A0.c --out /var/tmp/w_tri/sib

A triplet's three retail `.text` sections are byte-identical apart from
relocations, so the *only* thing that differs between the three sources is the
symbol names. Prefix substitution is wrong (mbg2 renumbers data symbols), so the
rename map is built from the relocation records: both objects relocate the same
instruction offset, and the pair of symbol names at that offset is one mapping
entry. The function's own name comes from the group's unit list.

Prints the map when --verbose; exits non-zero when the two retail texts are not
relocation-congruent (which means the group is not a real triplet).
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402


def relocs(obj: Path) -> list[tuple[int, str, str]]:
    out = []
    text = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-r", "--section=.text",
                  str(obj)]).stdout
    for line in text.splitlines():
        p = line.split()
        if len(p) >= 3 and re.fullmatch(r"[0-9a-f]{8}", p[0]) and p[1].startswith("R_PPC"):
            out.append((int(p[0], 16), p[1], p[2]))
    return out


def text_words(obj: Path) -> list[bytes]:
    b = M.section_bytes(obj).get(".text", b"")
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def build_map(base: Path, other: Path) -> tuple[dict[str, str], list[str]]:
    rb, ro = relocs(base), relocs(other)
    db = {o: (t, s) for o, t, s in rb}
    do = {o: (t, s) for o, t, s in ro}
    problems = []
    if set(db) != set(do):
        only_b = sorted(set(db) - set(do))
        only_o = sorted(set(do) - set(db))
        problems.append(f"reloc offsets differ: {len(only_b)} only-base, {len(only_o)} only-other")
    m: dict[str, str] = {}
    for off in sorted(set(db) & set(do)):
        (tb, sb), (to, so) = db[off], do[off]
        if tb != to:
            problems.append(f"0x{off:x}: type {tb} vs {to}")
        if sb in m and m[sb] != so:
            problems.append(f"{sb} maps to both {m[sb]} and {so}")
        m[sb] = so
    return m, problems


def rename(text: str, mapping: dict[str, str]) -> str:
    if not mapping:
        return text
    # Longest first so fn_19_1DEC never eats fn_19_1DEC_2-style longer names.
    pat = re.compile(r"\b(" + "|".join(re.escape(k) for k in
                                       sorted(mapping, key=len, reverse=True)) + r")\b")
    return pat.sub(lambda mo: mapping[mo.group(1)], text)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--group", nargs=3, required=True,
                    help="mbg0:fn_.. mbg1:fn_.. mbg2:fn_..")
    ap.add_argument("--src", required=True, help="source authored against group[0]")
    ap.add_argument("--out", help="directory to write <member-stem>.c for each member")
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args(argv)

    paths = []
    for unit in a.group:
        mod, _, stem = unit.partition(":")
        paths.append(M.unit_paths(mod, stem)["retail"])
    base = paths[0]
    bw, tw = text_words(base), text_words(paths[1])
    if len(bw) != len(tw):
        print(f"NOT A TRIPLET: {a.group[0]} {len(bw)} words, {a.group[1]} {len(tw)}")
        return 1
    # Words differ only where a relocation sits (and not always then).
    rel_off = {o for o, _, _ in relocs(base)}
    bad = [i for i, (x, y) in enumerate(zip(bw, tw)) if x != y and i * 4 not in rel_off]
    if bad:
        print(f"NOT A TRIPLET: {len(bad)} differing words off relocation sites, "
              f"first at w{bad[0]} (0x{bad[0]*4:x})")
        return 1

    src = Path(a.src).read_text()
    stem0 = a.group[0].partition(":")[2]
    outs = []
    for prior, unit in zip(a.group[1:], a.group[1:]):
        pass
    for unit, other in list(zip(a.group[1:], paths[1:])) + []:
        pass
    # mbg0 body is the reference; derive the other two.
    results = [(a.group[0], src)]
    for unit, other in zip(a.group[1:], paths[1:]):
        m, problems = build_map(base, other)
        m[stem0] = unit.partition(":")[2]
        if problems and a.verbose:
            for p in problems:
                print(f"  {unit}: {p}")
        results.append((unit, rename(src, m)))
        if a.verbose:
            print(f"{unit}: {len(m)} symbols")
            for k in sorted(m):
                print(f"   {k} -> {m[k]}")
    for unit, text in results:
        mod, _, stem = unit.partition(":")
        if a.out:
            p = Path(a.out) / f"{stem}.c"
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(text)
            print(f"wrote {p}")
        else:
            print(f"===== {unit}\n{text}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
