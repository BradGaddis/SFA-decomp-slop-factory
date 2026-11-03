#!/usr/bin/env python3
"""w_big2_survey: rank a wave's slice by *authorability*, not by size.

Every previous wave measured the same thing the hard way: a large body is only
worth attacking when its structure is one the compiler will reproduce. This tool
answers that question from the retail asm alone, before a line of C is written:

  twins    byte-identical .text (or identical after relocation masking) shared by
           two or more units in the slice -> one authored source closes N units
  ss       self-similarity: the fraction of the body covered by repeated
           instruction n-grams (with registers/immediates masked). A high value
           means the body is a loop or a repeated member idiom, which cgen
           reproduces; a low value means 200 unique hand-written statements.
  flt      fraction of float/vector ops (FPR homes are a measured wall)
  jt       jumptable refs (measured wall)
  calls    number of bl, distinct callees
  pro      number of callee-saved GPRs in the prologue (the savereg wall)

    python3 tools/w_big2_survey.py --out /var/tmp/w_big2/survey.json
    python3 tools/w_big2_survey.py --rank 25
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"
ROW = re.compile(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)")
FLOAT = re.compile(r"^(lfs|stfs|lfd|stfd|lfsx|stfsx|fadd|fsub|fmul|fdiv|fneg|frsp|"
                   r"fcmp|fmr|fabs|fres|frsqrte|ps_|lvx|lvxl|stvx|stvxl|psq_l|psq_st)")


def slice_units(min_size: int = 2048, skip: tuple[str, ...] = ("m4",)) -> list[tuple]:
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    q = ("select module,name,text_size,status,functions from unit where status!='matched'"
         " and text_size>=? and kind='code'")
    rows = [r for r in con.execute(q, (min_size,)) if r[0] not in skip]
    con.close()
    return rows


def parse(path: Path) -> list[tuple[int, bytes, str]]:
    out = []
    for line in path.read_text().splitlines():
        m = ROW.match(line)
        if m:
            out.append((int(m.group(1), 16),
                        bytes.fromhex(m.group(3).replace(" ", "")),
                        re.sub(r"\s+", " ", m.group(4).strip())))
    return out


def norm(ins: str) -> str:
    op, _, rest = ins.partition(" ")
    rest = re.sub(r"\.L_[0-9A-Fa-f]+", "@", rest)
    rest = re.sub(r"lbl_[0-9A-Fa-f]+", "lbl", rest)
    rest = re.sub(r"\br\d+\b", "r", rest)
    rest = re.sub(r"\bf\d+\b", "f", rest)
    rest = re.sub(r"0x[0-9A-Fa-f]+|-?\d+", "#", rest)
    return op


def masked_text_hash(module: str, unit: str) -> str:
    """sha1 of the retail .text with every relocated word zeroed."""
    import match as M  # noqa: PLC0415
    p = M.unit_paths(module, unit)["retail"]
    if not p.is_file():
        return ""
    tb = M.section_bytes(p)
    text = tb.get(".text")
    if text is None:
        return ""
    relocs = M.relocations(p).get(".text", [])
    buf = bytearray(text)
    for rec in relocs:
        off = int(rec.split()[0], 16)
        buf[off:off + 4] = b"\0\0\0\0"
    return hashlib.sha1(bytes(buf)).hexdigest()


def selfsim(rows: list[tuple], n: int = 6) -> float:
    """Fraction of instructions inside an n-gram that occurs more than once."""
    seq = [norm(i) for _, _, i in rows]
    if len(seq) < n:
        return 0.0
    grams = Counter(tuple(seq[i:i + n]) for i in range(len(seq) - n + 1))
    hit = [False] * len(seq)
    for i in range(len(seq) - n + 1):
        if grams[tuple(seq[i:i + n])] > 1:
            for j in range(i, i + n):
                hit[j] = True
    return sum(hit) / len(seq)


def prologue_saves(rows: list[tuple]) -> int:
    n = 0
    for _, _, ins in rows:
        if ins.startswith(("blr", "b ", "mtctr")):
            break
        if ins.startswith("stmw"):
            n = 32 - int(re.search(r"r(\d+),", ins).group(1))
            break
        if re.match(r"stw r(1[3-9]|2\d|3[01]),", ins):
            n += 1
        elif ins.startswith(("lwz", "cmp", "mr ", "li ", "lis ", "lfs", "stfd")):
            continue
    return n


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="/var/tmp/w_big2/survey.json")
    ap.add_argument("--rank", type=int, default=0)
    ap.add_argument("--min-size", type=int, default=2048)
    args = ap.parse_args(argv)

    rows = []
    groups: dict[str, list[str]] = defaultdict(list)
    for module, name, size, status, funcs in sorted(rows_units := slice_units(args.min_size),
                                                   key=lambda r: -r[2]):
        u = f"{module}:{name}"
        asm = ROOT / "build" / "GF7E01" / ("" if module == "main" else module) / "asm" / f"{name}.s"
        if module != "main":
            asm = ROOT / "build" / "GF7E01" / module / "asm" / f"{name}.s"
        else:
            asm = ROOT / "build" / "GF7E01" / "asm" / f"{name}.s"
        if not asm.is_file():
            continue
        r = parse(asm)
        if not r:
            continue
        # relocation-masked hash of the retail .text: identical bodies that only
        # differ in the symbols they reference collide, which is exactly the twin
        # relation (one authored source closes every member of the group).
        h = masked_text_hash(module, name)
        groups[h].append(u)
        words = len(r)
        flt = sum(1 for _, _, i in r if FLOAT.match(i))
        bls = [i.split(None, 1)[1].split("@")[0].strip() for _, _, i in r if i.startswith("bl ")]
        targets = len({t for t in bls if t})
        jt = sum(1 for _, _, i in r if "jumptable" in i)
        rows.append({
            "unit": u, "bytes": size, "words": words, "funcs": funcs,
            "status": status, "ss": round(selfsim(r), 3),
            "flt": round(flt / words, 3) if words else 0,
            "jt": jt, "bl": len(bls), "callees": targets,
            "pro": prologue_saves(r), "hash": h,
        })

    twin = {u: g for g, us in groups.items() if len(us) > 1 for u in us}
    for r in rows:
        r["twin"] = twin.get(r["unit"], "")
        r["twin_n"] = len(groups[r["twin"]]) if r["twin"] else 1
    rows.sort(key=lambda r: (-r["bytes"]))
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text(json.dumps(rows, indent=1))
    print(f"{len(rows)} units, {sum(r['bytes'] for r in rows)} B, "
          f"{sum(1 for r in rows if r['twin'])} in twin groups")
    for r in rows[:args.rank or 0]:
        print(f"{r['unit']:34s} {r['bytes']:6d} w{r['words']:5d} ss={r['ss']:.2f} "
              f"flt={r['flt']:.2f} jt={r['jt']:3d} bl={r['bl']:3d}/{r['callees']:2d} "
              f"pro={r['pro']:2d} twin={r['twin_n']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
