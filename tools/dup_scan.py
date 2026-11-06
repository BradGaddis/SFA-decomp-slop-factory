#!/usr/bin/env python3
"""Find unmatched units whose retail `.text` is the same code under different symbols.

Every module in this game carries its own copy of some engine code: the three
`mbg` modules are 34 units of 32,848 B each, and a triplet body installs all
three.  That lever was found by hand.  This tool generalises it: hash each
unmatched unit's retail `.text` with the bytes covered by relocations masked out,
so two units that differ only in which symbol a `bl`/`lis` points at land in the
same bucket.

Output is a cluster table in SQLite (`scratch/data/dup_scan.db`):

    cluster(hash, bytes, ntext, members_json, open_units, open_bytes, module_set)

`open_*` count only members that are still unmatched, which is the number that
matters: a cluster with `open_units = 3` is one body away from three units.

Usage:
    python3 tools/dup_scan.py                 # rescan, print the top clusters
    python3 tools/dup_scan.py --top 40
    python3 tools/dup_scan.py --min-open-bytes 512
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import struct
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build" / "GF7E01"
DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "scratch" / "data" / "dup_scan.db"

SHT_NOBITS = 8


def sections(data: bytes) -> list[dict]:
    if data[:4] != b"\x7fELF":
        raise ValueError("not an ELF")
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    out = []
    for i in range(shnum):
        base = shoff + i * shentsize
        name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(
            ">IIIIIIIIII", data, base)
        out.append({"name_off": name, "type": typ, "off": off, "size": size, "link": link})
    strtab = out[shstrndx]
    for sh in out:
        o = strtab["off"] + sh["name_off"]
        end = data.index(b"\x00", o)
        sh["name"] = data[o:end].decode("latin-1")
    return out


def masked_text(path: Path) -> tuple[bytes, int] | None:
    """`.text` bytes with every relocation-covered field zeroed, plus reloc count."""
    data = path.read_bytes()
    shs = sections(data)
    text = next((s for s in shs if s["name"] == ".text" and s["type"] != SHT_NOBITS), None)
    if text is None or text["size"] == 0:
        return None
    buf = bytearray(data[text["off"]:text["off"] + text["size"]])
    rela = next((s for s in shs if s["name"] in (".rela.text", ".rel.text")), None)
    nrel = 0
    if rela is not None:
        entsize = 12 if rela["name"].startswith(".rela") else 8
        nrel = rela["size"] // entsize
        for k in range(nrel):
            base = rela["off"] + k * entsize
            off, = struct.unpack_from(">I", data, base)
            if rela["name"].startswith(".rela"):
                _, = struct.unpack_from(">I", data, base + 8)
            # A relocation names a field, not a byte range. Never trust a type we do
            # not decode: 4 bytes covers every field the PPC relocations in this game
            # use except the 16-bit immediates, and those never change the opcode.
            for j in range(off, min(off + 4, len(buf))):
                buf[j] = 0
    return bytes(buf), nrel


def refresh_status(db, status) -> int:
    """Recompute `open_units`/`open_bytes` from the current `unit.status`.

    The cluster table is a snapshot; the installer changes status after it is written, so a
    wave that trusts it works on `fn_801BE2A8`/`fn_801E5EC0` (both installed). Cheap enough
    to run on every read, so it runs before every scan and can be asked for alone.
    """
    if not db.execute("SELECT name FROM sqlite_master WHERE type='table' AND name='cluster'"
                      ).fetchone():
        return 0
    size = {}
    for module, name, text_size in status_db().execute(
            "SELECT module, name, text_size FROM unit"):
        size[(module, name)] = text_size
    changed = 0
    for h, members in list(db.execute("SELECT hash, members FROM cluster")):
        mem = json.loads(members)
        openm = [u for u in mem if status.get(tuple(u.split(":", 1))) != "matched"]
        openb = sum(size.get(tuple(u.split(":", 1)), 0) for u in openm)
        db.execute("UPDATE cluster SET open_units=?, open_bytes=? WHERE hash=?",
                   (len(openm), openb, h))
        changed += 1
    db.commit()
    return changed


def status_db():
    return sqlite3.connect(f"file:{DB}?mode=ro", uri=True)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--top", type=int, default=30)
    ap.add_argument("--min-open-bytes", type=int, default=0)
    ap.add_argument("--refresh-only", action="store_true",
                    help="recompute open counts from unit.status and exit (no rescan)")
    args = ap.parse_args(argv)

    con = status_db()
    rows = list(con.execute(
        "select module, name, text_size, status from unit where text_size > 0"))
    status = {(m, n): s for m, n, _, s in rows}
    if OUT.is_file():
        outdb = sqlite3.connect(OUT)
        n = refresh_status(outdb, status)
        outdb.close()
        if args.refresh_only:
            print(f"refreshed {n} cluster row(s) from unit.status")
            return 0

    buckets: dict[str, dict] = defaultdict(
        lambda: {"bytes": 0, "nrel": 0, "members": [], "open": [], "modules": set()})
    missing = 0
    for module, name, size, st in rows:
        obj = BUILD / module / "obj" / f"{name}.o"
        if not obj.is_file():
            missing += 1
            continue
        try:
            got = masked_text(obj)
        except Exception:
            missing += 1
            continue
        if got is None:
            missing += 1
            continue
        buf, nrel = got
        h = hashlib.sha1(buf).hexdigest()[:16]
        b = buckets[h]
        b["bytes"] = len(buf)
        b["nrel"] = nrel
        b["members"].append(f"{module}:{name}")
        b["modules"].add(module)
        if status.get((module, name)) != "matched":
            b["open"].append(f"{module}:{name}")

    OUT.parent.mkdir(parents=True, exist_ok=True)
    db = sqlite3.connect(OUT)
    db.execute("drop table if exists cluster")
    db.execute("create table cluster(hash text primary key, bytes int, nrel int, "
               "units int, open_units int, open_bytes int, modules text, members text)")
    sizemap = {(m, n): s for m, n, s, _ in rows}
    out = []
    for h, b in buckets.items():
        if len(b["members"]) < 2 and b["bytes"] < 32:
            continue
        openb = sum(sizemap.get(tuple(u.split(":", 1)), 0) for u in b["open"])
        db.execute("insert into cluster values(?,?,?,?,?,?,?,?)",
                   (h, b["bytes"], b["nrel"], len(b["members"]), len(b["open"]), openb,
                    ",".join(sorted(b["modules"])), json.dumps(b["members"])))
        if b["open"]:
            out.append((openb, len(b["open"]), b["bytes"], h, b["open"], sorted(b["modules"])))
    db.commit()

    out.sort(reverse=True)
    tot_open = sum(o[0] for o in out)
    tot_units = sum(o[1] for o in out)
    print(f"objects hashed: {len(rows) - missing} of {len(rows)} "
          f"({missing} without a retail object)")
    print(f"clusters holding unmatched code: {len(out)}  "
          f"open units: {tot_units}  open bytes: {tot_open:,}")
    print()
    shown = 0
    for openb, n, size, h, members, mods in out:
        if openb < args.min_open_bytes:
            continue
        print(f"  {openb:6d} B  x{n:<3d} body {size:6d} B  "
              f"{'+'.join(mods)[:28]:28s}  {h}  {' '.join(members[:4])}"
              f"{' ...' if len(members) > 4 else ''}")
        shown += 1
        if shown >= args.top:
            break
    print(f"\nwrote {OUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
