#!/usr/bin/env python3
"""Find bodies of functions we have already matched, inlined inside functions we have not.

A large share of the remaining work is writing code that is not one function but several
functions stacked: MWCC inlined a helper, so the retail body is that helper's instructions
spliced into the caller. Retail's listing names every *non-inlined* call (`bl raise`), so the
only anonymous code in a listing is the inlined kind - which is exactly the part a wave has to
reconstruct by hand. When the anonymous block is a body we already matched, the answer is not to
reverse-engineer it again: it is to call the helper we already have.

This tool answers one question: *which known body is this region?*

    python3 tools/inline_oracle.py --scan                 # rescan every retail listing
    python3 tools/inline_oracle.py --unit main:fn_801840E0
    python3 tools/inline_oracle.py --report
    python3 tools/inline_oracle.py --json /tmp/opencode/hits.json

WHY THE NORMALISATION IS SHAPED THE WAY IT IS
    A first attempt matched on mnemonic + operand *classes* (register/immediate/memory). It
    produced 451 hits over 145 KB and it was wrong: `stwu r1,-0x10; mflr r0; stw r0,0x14(r1)`
    opens thousands of functions and display-list/matrix code is templated, so two different
    write sequences align for hundreds of words once displacements are discarded. A second
    attempt used only the ordered global-symbol references and found 4.5 KB, because the helpers
    that actually get inlined (matrix math, display-list writers, byte writers) touch no globals.

    So: registers are canonicalised by *first appearance* within the function - the first GPR
    mentioned becomes `R0`, the first FPR `F0` - which keeps the dataflow roles while tolerating
    a different allocation. Displacements, constants and symbol names are kept **verbatim**,
    because a struct offset and a global are the same wherever the same source is inlined. Code
    labels become `L`. A hit must then also carry enough *distinctive* tokens (offsets and
    symbols) to rule out boilerplate, and must be long enough to be a body rather than a tail.

    Precision is the whole value, so each hit stores its length, its body length, its distinct
    offset/symbol count and the coverage fraction, and `--report` prints all of them. A lane that
    produces 8-word prologue matches is a lane that wastes time; the numbers let it be judged
    rather than believed.
"""
from __future__ import annotations

import argparse
import collections
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build" / "GF7E01"
PROJ = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "scratch" / "data" / "inline_oracle.db"

FN = re.compile(r"^\.fn\s+(\S+?)[,\s]")
INS = re.compile(r"^\s*/\*\s*([0-9A-Fa-f]{8})[^*]*\*/\s*(\S+)(.*)$")
REG = re.compile(r"\b(cr[0-7]|r\d+|f\d+)\b")
LABEL = re.compile(r"(\.L_[0-9A-Fa-f]+|\.label_[0-9A-Fa-f]+|@\d+)")
NUM = re.compile(r"^-?(?:0x[0-9A-Fa-f]+|\d+)$")
IDENT = re.compile(r"^[A-Za-z_][\w.]*$")

MIN_WORDS = 12          # a body, not a tail or an epilogue
MIN_FEATURES = 5        # distinct offsets/symbols inside the matched body
K = 6                   # index k-gram length
COVER = 0.5             # fraction of the matched body the region must cover
JUNK = {"invalid", "x00000000", "unknown", "lbl"}


def asm_dirs() -> dict[str, Path]:
    dirs = {"main": BUILD / "asm"}
    for d in sorted(BUILD.glob("m*/asm")):
        dirs[d.parent.name] = d
    return {k: v for k, v in dirs.items() if v.is_dir()}


def features(operands: str) -> list[str]:
    """The tokens that make one instruction sequence identifiable rather than boilerplate."""
    out = []
    for tok in operands.replace("(", ",").replace(")", "").split(","):
        tok = tok.strip()
        if not tok or REG.fullmatch(tok) or tok in JUNK:
            continue
        if LABEL.fullmatch(tok):
            continue
        if NUM.match(tok) or IDENT.match(tok):
            out.append(tok)
    return out


def load_unit(path: Path) -> list[tuple[str, int, list[str], list[str]]]:
    """[(fn_name, address, canonical stream, feature tokens)] for one listing."""
    out: list[tuple[str, int, list[str], list[str]]] = []
    name, addr, stream, feats = None, 0, [], []
    names: dict[str, str] = {}

    def flush() -> None:
        if name and stream:
            out.append((name, addr, list(stream), list(feats)))

    for line in path.read_text(errors="replace").splitlines():
        m = FN.match(line)
        if m:
            flush()
            name, addr, stream, feats = m.group(1), 0, [], []
            names = {}
            continue
        m = INS.match(line)
        if not (m and name):
            continue
        if not stream:
            addr = int(m.group(1), 16)
        mn, operands, feats_buf = m.group(2), m.group(3), feats
        feats_buf.extend(features(operands))

        def sub(mm: re.Match) -> str:
            reg = mm.group(1)
            key = ("F" if reg[0] == "f" else "C" if reg[0] == "c" else "G") + reg
            if key not in names:
                prefix = "F" if reg[0] == "f" else "C" if reg[0] == "c" else "R"
                names[key] = prefix + str(len(names))
            return names[key]

        stream.append(mn + " " + LABEL.sub("L", REG.sub(sub, operands)).strip())
    flush()
    return out


def scan() -> int:
    units: dict[tuple[str, str], list[tuple[str, int, list[str], list[str]]]] = {}
    for module, d in asm_dirs().items():
        for p in sorted(d.glob("*.s")):
            units[(module, p.stem)] = load_unit(p)

    con = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
    status = {(m, n): s for m, n, s in con.execute("select module,name,status from unit")}
    con.close()

    # ---- corpus: every function of every matched unit --------------------------------
    body: dict[str, tuple[tuple[str, str], str, int, int, int]] = {}
    streams: dict[str, list[str]] = {}
    for (module, unit), rows in units.items():
        if status.get((module, unit)) != "matched":
            continue
        for name, addr, stream, feats in rows:
            if len(stream) < MIN_WORDS:
                continue
            key = f"{module}:{name}"
            body[key] = ((module, unit), name, addr, len(stream), len(set(feats)))
            streams[key] = stream
    index: dict[tuple[str, ...], list[tuple[str, int]]] = collections.defaultdict(list)
    for key, stream in streams.items():
        for i in range(len(stream) - K + 1):
            index[tuple(stream[i:i + K])].append((key, i))

    rows_out = []
    for (module, unit), funcs in units.items():
        if status.get((module, unit)) == "matched":
            continue
        if unit.startswith("pad_") or unit == module:
            continue                       # data misread as code, or the whole-module pseudo-function
        for name, addr, stream, _feats in funcs:
            n = len(stream)
            if n < MIN_WORDS:
                continue
            used = -1
            for j in range(n - K + 1):
                if j <= used:
                    continue
                cand = index.get(tuple(stream[j:j + K]))
                if not cand:
                    continue
                best = None
                for key, i in cand:
                    # The same bytes are listed under more than one unit name (a TU and the
                    # standalone function it contains, or an `auto_*` alias). A match inside the
                    # matched body's own address range is a duplicate listing, not inlining.
                    if body[key][0] == (module, unit):
                        continue
                    m0 = body[key][2]
                    m1 = m0 + body[key][3] * 4
                    if m0 < addr + n * 4 and addr < m1:
                        continue
                    ms = streams[key]
                    a = 0
                    while i - a - 1 >= 0 and j - a - 1 >= 0 and ms[i - a - 1] == stream[j - a - 1]:
                        a += 1
                    b = K
                    while i + b < len(ms) and j + b < n and ms[i + b] == stream[j + b]:
                        b += 1
                    if a + b > MIN_WORDS and (best is None or a + b > best[3]):
                        best = (key, i - a, j - a, a + b)
                if not best:
                    continue
                key, _mi, start, length = best
                body_words, body_feats = body[key][3], body[key][4]
                if length < max(MIN_WORDS, int(COVER * body_words)) or body_feats < MIN_FEATURES:
                    continue
                here = functools_len(stream, start, length)
                rows_out.append((module, unit, name, addr, start, key.partition(":")[2],
                                 body[key][0][1], body[key][2], length, body_words,
                                 body_feats, here, length / body_words))
                used = start + length - 1

    rows_out.sort(key=lambda r: (-r[8], r[0], r[1]))
    db = sqlite3.connect(OUT)
    db.executescript("""
        drop table if exists inline_hit;
        create table inline_hit(
            module text, unit text, open_fn text, open_addr int,
            offset_words int, matched_fn text, matched_unit text,
            matched_addr int, len_words int, body_words int,
            body_features int, region_features int, cover real,
            primary key(module, unit, open_fn, matched_fn, offset_words));
        drop table if exists inline_meta;
        create table inline_meta(key text primary key, value text);
    """)
    db.executemany("insert or replace into inline_hit values(?,?,?,?,?,?,?,?,?,?,?,?,?)", rows_out)
    db.execute("insert into inline_meta values('hits',?)", (str(len(rows_out)),))
    db.execute("insert into inline_meta values('min_words',?)", (str(MIN_WORDS),))
    db.commit()
    db.close()
    print(f"{len(rows_out)} inline hit(s) across {len({(r[0], r[1]) for r in rows_out})} open unit(s)")
    print(f"  corpus: {len(body)} matched function(s) usable as fingerprints; db {OUT.relative_to(ROOT)}")
    return 0


def functools_len(stream: list[str], start: int, length: int) -> int:
    """Distinct offsets/symbols in the containing region - the same test applied to the copy."""
    toks: set[str] = set()
    for insn in stream[start:start + length]:
        for tok in features(insn.partition(" ")[2]):
            toks.add(tok)
    return len(toks)


def report(json_out: str | None) -> int:
    db = sqlite3.connect(f"file:{OUT}?mode=ro", uri=True)
    rows = list(db.execute("select * from inline_hit"))
    if json_out:
        Path(json_out).write_text(json.dumps(rows, indent=1))
        print(f"wrote {json_out} ({len(rows)} rows)")
        return 0
    if not rows:
        print("no hits recorded - run --scan first")
        return 0
    units = {(r[0], r[1]) for r in rows}
    print(f"{len(rows)} inline hit(s) across {len(units)} open unit(s)")
    reuse = collections.Counter(r[5] for r in rows)
    print("most-inlined known bodies:")
    for fn, c in reuse.most_common(8):
        r = next(x for x in rows if x[5] == fn)
        print(f"   {c:3d}x {r[9]:4d}w {fn} ({r[6]}) feats {r[10]}")
    print("longest regions:")
    for r in sorted(rows, key=lambda x: -x[8])[:12]:
        print(f"   {r[0]}:{r[1]} {r[2]}+{r[4]}w  <=  {r[5]} {r[8]}/{r[9]}w "
              f"feats {r[11]} cover {r[12]:.2f}")
    return 0


def unit_report(unit: str) -> int:
    module, _, name = unit.rpartition(":")
    if not name:
        module, name = "main", unit
    db = sqlite3.connect(f"file:{OUT}?mode=ro", uri=True)
    rows = list(db.execute(
        "select open_fn, open_addr, offset_words, matched_fn, matched_unit, len_words,"
        " body_words, region_features, cover from inline_hit where module=? and unit=?"
        " order by open_fn, offset_words", (module, name)))
    if not rows:
        print(f"no inline hit recorded for {module}:{name}")
        return 1
    print(f"{module}:{name}: {len(rows)} known body(ies) inlined inside it")
    for fn, addr, off, mfn, munit, ln, bw, feats, cover in rows:
        src = ROOT / "src" / "GF7E01" / (mfn + ".c")
        if not src.is_file():
            src = ROOT / "src" / munit / (mfn + ".c")
        where = str(src.relative_to(ROOT)) if src.is_file() else "retail listing only"
        print(f"   {fn}+{off}w @{addr + off * 4:#010x}  <=  {mfn} {ln}/{bw}w "
              f"feats {feats} cover {cover:.2f}  src: {where}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--scan", action="store_true")
    ap.add_argument("--unit")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--json")
    a = ap.parse_args(argv)
    if a.unit:
        return unit_report(a.unit)
    if a.scan or not OUT.is_file():
        return scan()
    return report(a.json)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
