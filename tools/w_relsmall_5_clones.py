#!/usr/bin/env python3
"""Group the w_relsmall_5 slice by body skeleton and report what a template buys.

Retail retail `.s` per unit is normalised two ways:
  regs   registers kept, symbol names rebuilt as <kind>_<offset-in-module>
  shape  registers masked to rN/fN, so a different allocation still groups

A group with >=2 members whose bodies are identical under `regs` is a free unit:
whatever source closes one closes the other once every symbol that names a
module-local address is re-pointed.  Print the groups a wave should work in
bytes-descending order.

    python3 tools/w_relsmall_5_clones.py            # groups
    python3 tools/w_relsmall_5_clones.py --level regs --min-bytes 0
"""
from __future__ import annotations

import argparse
import hashlib
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"
MODS = ["m2", "m3", "m10", "mb05", "mbg0", "mbg1", "mbg2", "mb10a", "mb02",
        "mb01b", "m0", "m5", "m6", "m1"]
TRAIN = {("m2", "fn_6_6918"), ("m2", "fn_6_153D8")}

LINE = re.compile(r"^/\* [0-9A-F]{8} [0-9A-F]{8} +([0-9A-F ]+)\*/\s*(\S.*)$")


def stream(path: Path, level: str) -> tuple[str, int]:
    """Normalised instruction text for one unit plus its byte size."""
    n = 0
    out = []
    for ln in path.read_text(errors="replace").splitlines():
        m = LINE.match(ln)
        if not m:
            continue
        body = m.group(2).strip()
        if level == "shape":
            body = re.sub(r"\br\d+\b", "rN", body)
            body = re.sub(r"\bf\d+\b", "fN", body)
        body = re.sub(r"\.L_[0-9A-F]+", ".L", body)
        body = re.sub(r"lbl_\d+_", "lbl_", body)
        body = re.sub(r"fn_\d+_", "fn_", body)
        out.append(body)
        n += 4
    return "\n".join(out), n


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--level", default="regs", choices=["regs", "shape"])
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--only-multi-module", action="store_true")
    a = ap.parse_args(argv)
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows = con.execute(
        "select module,name from unit where status!='matched' and module in (%s)"
        % ",".join("'%s'" % m for m in MODS)).fetchall()
    groups: dict[str, list[tuple[str, str, int, str]]] = {}
    for module, name in rows:
        if (module, name) in TRAIN:
            continue
        p = ROOT / "build" / f"GF7E01/{module}/asm/{name}.s"
        if not p.is_file():
            continue
        text, size = stream(p, a.level)
        if size < a.min_bytes:
            continue
        groups.setdefault(hashlib.sha1(text.encode()).hexdigest(), []).append(
            (module, name, size, text))
    order = sorted(groups.values(), key=lambda g: -(g[0][2] * len(g)))
    total = 0
    for g in order:
        if len(g) < 2:
            continue
        mods = {x[0] for x in g}
        if a.only_multi_module and len(mods) < 2:
            continue
        same = len({x[3] for x in g}) == 1
        print(f'{g[0][2]:6d} B x{len(g):2d} mods={",".join(sorted(mods))} '
              f'identical={same} :: ' + " ".join(f"{m}:{n}" for m, n, _, _ in g))
        total += g[0][2] * len(g)
    print(f"# grouped bytes (all members of every multi-group): {total}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
