#!/usr/bin/env python3
"""w_rea_xmod: which open units are the same code compiled into another module?

A REL module that is a second build of the same library differs from its twin only in the
relocation fields: `.text` bytes and relocation *offsets* are identical, the addends differ.
Authoring one body therefore installs every member of the group.  Prior clone passes compared
instruction skeletons; this compares the actual object bytes with the relocation fields masked,
which is the strongest available identity and the only one that proves one source suffices.

    python3 tools/w_rea_xmod.py --build     # /var/tmp/w_rea/w_rea.db:xmod
    python3 tools/w_rea_xmod.py --report
"""
from __future__ import annotations

import argparse
import hashlib
import os
import sqlite3
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = Path(os.environ.get("W_REA_DIR", "/var/tmp/w_rea"))
DB = PROJ / "w_rea.db"
PROJECT_DB = ROOT / "scratch" / "data" / "project.db"
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

SCHEMA = """
CREATE TABLE IF NOT EXISTS xmod (
    module TEXT, unit TEXT, bytes INTEGER, hash TEXT, n_members INTEGER,
    modules TEXT, members TEXT, matched_pct REAL, src TEXT
);
"""


def text_and_relocs(obj: Path) -> tuple[bytes, list[int]]:
    """(.text bytes, offsets of every relocation inside .text) from an ELF32 relocatable."""
    data = obj.read_bytes()
    if data[:4] != b"\x7fELF":
        return b"", []
    # ELF32 big endian relocatable
    e_shoff = struct.unpack(">I", data[0x20:0x24])[0]
    e_shentsize = struct.unpack(">H", data[0x2E:0x30])[0]
    e_shnum = struct.unpack(">H", data[0x30:0x32])[0]
    e_shstrndx = struct.unpack(">H", data[0x32:0x34])[0]
    secs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        name, typ, _flags, addr, sh_off, size, link, info, _align, entsize = struct.unpack(
            ">IIIIIIIIII", data[off:off + 40])
        secs.append({"name": name, "type": typ, "off": sh_off, "size": size,
                     "link": link, "info": info, "entsize": entsize})
    strtab = secs[e_shstrndx]
    names = data[strtab["off"]:strtab["off"] + strtab["size"]]

    def nm(s: dict) -> str:
        n = names[s["name"]:].split(b"\0")[0]
        return n.decode("latin1")

    text = b""
    for s in secs:
        if nm(s) == ".text":
            text = data[s["off"]:s["off"] + s["size"]]
            break
    rel_offs: list[int] = []
    for s in secs:
        if s["type"] != 9:            # SHT_REL
            continue
        target = secs[s["info"]]
        if nm(target) != ".text":
            continue
        n = s["size"] // 8
        for k in range(n):
            p = s["off"] + k * 8
            r_off, r_info = struct.unpack(">II", data[p:p + 8])
            if r_info & 0xFF:          # R_PPC_ADDR32 and friends: a whole masked word
                rel_offs.append(r_off)
            elif (r_info & 0xFF) in (4, 6, 21, 22):   # ADDR16_HA / LO: half words
                rel_offs.append(r_off)
                rel_offs.append(r_off + 2)
    return text, rel_offs


def build() -> int:
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    conn.execute("DELETE FROM xmod")
    ro = sqlite3.connect(f"file:{PROJECT_DB}?mode=ro", uri=True)
    queue = ro.execute("SELECT module, unit, bytes FROM queue").fetchall()
    matched = {(m, n): (p, s) for m, n, p, s in
               ro.execute("SELECT module, name, match_pct, c_path FROM unit")}
    ro.close()
    rows = []
    for module, unit, nbytes in queue:
        p = M.unit_paths(module, unit)["retail"]
        if not p.is_file():
            continue
        text, rel = text_and_relocs(p)
        if not text:
            continue
        b = bytearray(text)
        for off in rel:
            if off + 4 <= len(b):
                b[off:off + 4] = b"\0\0\0\0"
        h = hashlib.sha256(bytes(b)).hexdigest()[:24]
        rows.append((module, unit, nbytes, h))
    groups: dict[str, list[tuple[str, str, int]]] = {}
    for module, unit, nbytes, h in rows:
        groups.setdefault(h, []).append((module, unit, nbytes))
    out = []
    for h, members in groups.items():
        mods = sorted({m for m, _u, _b in members})
        out.append((members[0][0], members[0][1], members[0][2], h, len(members),
                    ",".join(mods), json_dumps(members), 0.0, ""))
    conn.executemany("INSERT INTO xmod VALUES (?,?,?,?,?,?,?,?,?)", out)
    conn.commit()
    multi = [g for g in out if g[4] > 1 and len(g[5].split(",")) > 1]
    print(f"units: {len(rows)}  groups: {len(out)}  cross-module groups: {len(multi)}"
          f"  bytes covered: {sum(g[2] for g in multi)}")
    return 0


def json_dumps(x) -> str:
    import json
    return json.dumps(x)


def report() -> int:
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows = conn.execute(
        """SELECT n_members, modules, members, bytes FROM xmod
           WHERE n_members > 1 AND modules LIKE '%,%' ORDER BY n_members DESC, bytes DESC"""
    ).fetchall()
    total = 0
    for n, mods, members, nbytes in rows:
        import json
        mem = json.loads(members)
        total += sum(m[2] for m in mem)
        print(n, mods, nbytes, [f"{m}:{u}" for m, u, _b in mem][:6])
    print("cross-module bytes:", total)
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)
    return report() if a.report else build()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
