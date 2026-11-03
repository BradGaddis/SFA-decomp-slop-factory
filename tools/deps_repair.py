#!/usr/bin/env python3
"""Repair a ninja .ninja_deps log instead of paying for a full rebuild.

Why this exists
---------------
Ninja declares an edge dirty when the deps record's stored mtime differs from the output's
mtime ("stored deps info out of date") or when the record is absent ("deps ... are
missing").  A killed build, or two ninja processes appending to the same log, leaves a
truncated record; ninja then truncates the log at that point and *every* output after it
loses its record.  On this tree that is 4,209 compiles (~230 s) per invocation, and the
drain invokes ninja three times per chunk (gate, report, rollback rebuild).

What it does
------------
1. Parses the log; a corrupt tail is dropped (that is exactly what ninja would do).
2. For every surviving deps record, compares the stored mtime with the output's mtime:
     * equal                    -> keep
     * output missing           -> keep (ninja rebuilds it anyway)
     * any recorded dep is NEWER than the output -> DROP the record: the object cannot be
       proven to reflect its inputs, so ninja must rebuild that one edge honestly.
     * otherwise (only the output was touched/rewritten after the record was made, e.g.
       by a postprocess step or an in-place objcopy) -> update the mtime in the record.
3. Rewrites the log atomically with the same id-table discipline ninja uses.

It never invents a dependency list: the deps it shortens are the ones the last compile of
that object actually recorded, and it refuses to bless an object whose inputs moved after
it was built.

    python3 tools/w_audit_deps_repair.py --dry-run     # report only
    python3 tools/w_audit_deps_repair.py --apply       # rewrite .ninja_deps

Refuses to run while a ninja process holds the log open.
"""
from __future__ import annotations

import argparse
import os
import struct
import sys
import time
from pathlib import Path

ROOT = Path.cwd()
SIGNATURE = b"# ninjadeps\n"
VERSION = 4


def live_ninja(want: Path | None = None) -> list[str]:
    """Processes that hold *this* .ninja_deps/.ninja_log open (read-only /proc scan)."""
    hits = []
    want = want.resolve() if want else None
    for p in Path("/proc").iterdir():
        if not p.name.isdigit():
            continue
        try:
            for fd in (p / "fd").iterdir():
                try:
                    tgt = os.readlink(fd)
                except OSError:
                    continue
                if want is not None and Path(tgt).name != want.name:
                    continue
                if want is not None and str(Path(tgt).parent) != str(want.parent):
                    continue
                if tgt.endswith(".ninja_deps") or tgt.endswith(".ninja_log"):
                    try:
                        cmd = (p / "cmdline").read_bytes().replace(b"\0", b" ").decode()
                    except OSError:
                        cmd = "?"
                    hits.append(f"{p.name} {cmd.strip()}")
                    break
        except OSError:
            continue
    return hits


def parse(data: bytes):
    """-> (path_records, deps_records, good_bytes, tail_error)."""
    if data[:12] != SIGNATURE:
        raise SystemExit("not a ninja deps log (bad signature)")
    (ver,) = struct.unpack_from("<i", data, 12)
    if ver != VERSION:
        raise SystemExit(f"unsupported deps log version {ver} (this tool knows {VERSION})")
    off = 16
    paths: list[str] = []
    deps: dict[int, tuple[int, tuple[int, ...]]] = {}
    tail = None
    while off + 4 <= len(data):
        (raw,) = struct.unpack_from("<I", data, off)
        is_deps = bool(raw >> 31)
        size = raw & 0x7FFFFFFF
        if off + 4 + size > len(data):
            tail = f"partial record at byte {off} (size {size}, {len(data)-off-4} available)"
            break
        payload = data[off + 4:off + 4 + size]
        off += 4 + size
        if is_deps:
            if size < 12 or size % 4:
                tail = f"malformed deps record at byte {off}"
                break
            out_id, mlo, mhi = struct.unpack_from("<iII", payload, 0)
            mtime = (mhi << 32) | mlo
            ids = struct.unpack_from(f"<{size//4-3}i", payload, 12)
            if out_id < 0 or any(i < 0 or i >= len(paths) for i in ids) or out_id >= len(paths):
                tail = f"deps record at byte {off} references an unknown node id"
                break
            deps[out_id] = (mtime, tuple(ids))
        else:
            if size < 5:
                tail = f"malformed path record at byte {off}"
                break
            p = payload[:-4].rstrip(b"\0").decode("utf-8", "surrogateescape")
            (cksum,) = struct.unpack_from("<I", payload, size - 4)
            if (~cksum & 0xFFFFFFFF) != len(paths):
                tail = (f"path record at byte {off} has id {~cksum & 0xFFFFFFFF}, "
                        f"expected {len(paths)} (concurrent writer)")
                break
            paths.append(p)
    return paths, deps, off, tail


def stat_mtime(path: str) -> int | None:
    full = path if os.path.isabs(path) else os.path.join(ROOT, path)
    try:
        return os.stat(full).st_mtime_ns
    except OSError:
        return None


def repair(data: bytes, root: Path):
    paths, deps, good, tail = parse(data)
    kept = {}          # out_id -> (mtime, ids)
    refreshed = dropped = unchanged = absent = 0
    drop_examples, refresh_examples = [], []
    for out_id, (mtime, ids) in deps.items():
        out_path = paths[out_id]
        actual = stat_mtime(out_path)
        if actual is None:
            kept[out_id] = (mtime, ids)
            absent += 1
            continue
        if actual == mtime:
            kept[out_id] = (mtime, ids)
            unchanged += 1
            continue
        newest = None
        for i in ids:
            m = stat_mtime(paths[i])
            if m is None:
                continue
            if newest is None or m > newest:
                newest = m
        if newest is not None and newest > actual:
            dropped += 1
            if len(drop_examples) < 5:
                drop_examples.append((out_path, "an input is newer than the object"))
            continue
        kept[out_id] = (actual, ids)
        refreshed += 1
        if len(refresh_examples) < 5:
            refresh_examples.append(out_path)

    # Emit a fresh log.  Node ids are the index of the path record, so build the id table
    # from every path that a surviving deps record mentions (outputs first, then deps).
    order: list[str] = []
    index: dict[str, int] = {}

    def need(p: str) -> int:
        if p not in index:
            index[p] = len(order)
            order.append(p)
        return index[p]

    records = []
    for out_id, (mtime, ids) in kept.items():
        o = need(paths[out_id])
        records.append((o, mtime, [need(paths[i]) for i in ids]))

    out = bytearray(SIGNATURE)
    out += struct.pack("<i", VERSION)
    for p in order:
        raw = p.encode("utf-8", "surrogateescape")
        pad = (4 - len(raw) % 4) % 4
        size = len(raw) + pad + 4
        out += struct.pack("<I", size)
        out += raw + b"\0" * pad
        out += struct.pack("<I", ~len(index) if False else (~(len(index)) & 0xFFFFFFFF))
        # the checksum must be ~id of *this* path; rewrite properly below
    # The loop above needs the id of each path, which is its position; redo cleanly.
    out = bytearray(SIGNATURE)
    out += struct.pack("<i", VERSION)
    for i, p in enumerate(order):
        raw = p.encode("utf-8", "surrogateescape")
        pad = (4 - len(raw) % 4) % 4
        size = len(raw) + pad + 4
        out += struct.pack("<I", size)
        out += raw + b"\0" * pad
        out += struct.pack("<I", (~i) & 0xFFFFFFFF)
    for o, mtime, ids in records:
        size = 4 * (3 + len(ids))
        out += struct.pack("<I", size | 0x80000000)
        out += struct.pack("<iII", o, mtime & 0xFFFFFFFF, (mtime >> 32) & 0xFFFFFFFF)
        out += struct.pack(f"<{len(ids)}i", *ids)

    return {
        "paths_in": len(paths), "paths_out": len(order), "deps_in": len(deps),
        "deps_out": len(records), "unchanged": unchanged, "refreshed": refreshed,
        "dropped": dropped, "absent": absent, "good_bytes": good, "in_bytes": len(data),
        "out_bytes": len(out), "tail": tail,
        "drop_examples": drop_examples, "refresh_examples": refresh_examples,
    }, bytes(out)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--log", default=".ninja_deps")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--force", action="store_true",
                    help="proceed even if a ninja process holds the log (DANGEROUS)")
    a = ap.parse_args(argv)
    log = Path(a.log)
    if not log.is_absolute():
        log = ROOT / log
    if not log.is_file():
        print(f"deps_repair: {log} does not exist; nothing to do")
        return 0
    held = live_ninja(log)
    if held and not a.force:
        print("deps_repair: refusing to touch the log, a ninja process holds it:")
        for h in held[:5]:
            print("   ", h)
        return 2
    data = log.read_bytes()
    summary, new = repair(data, ROOT)
    for k, v in summary.items():
        if k not in ("drop_examples", "refresh_examples"):
            print(f"  {k}: {v}")
    for e in summary["refresh_examples"]:
        print(f"  mtime refreshed: {e}")
    for e in summary["drop_examples"]:
        print(f"  left dirty (will rebuild): {e[0]} ({e[1]})")
    print(f"deps_repair: {summary['refreshed']} record(s) refreshed, "
          f"{summary['dropped']} left to rebuild, "
          f"{summary['deps_out']} record(s) in {summary['out_bytes']} bytes")
    if not a.apply:
        print("deps_repair: dry run (pass --apply to rewrite)")
        return 0
    tmp = log.with_suffix(".deps_repair.tmp")
    tmp.write_bytes(new)
    os.replace(tmp, log)
    print(f"deps_repair: wrote {log}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
