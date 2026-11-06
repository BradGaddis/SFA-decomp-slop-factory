#!/usr/bin/env python3
"""Census of clone bodies *inside* one reconstructed translation unit.

Retail was compiled per TU, and MWCC emitted many routines of a TU from one
source template: same statement shape, differing only in a case constant, a
table index, a callee or a struct offset. A project-wide family scan sees these
as unrelated because the absolute constants and callee addresses differ; inside
one TU the skeleton is identical. `tu_join` already proved which units were
compiled together (`tu_cluster`), so the comparison is per cluster.

A skeleton is the instruction stream with every immediate, branch displacement
and symbol masked out, registers kept. Registers are kept on purpose: the
compiler's allocator is deterministic for the same template, so two members that
came from one written routine also share register homes. Masking them too would
merge bodies that only agree by accident and cost a compile for each.

Measured over the whole project: whole-function clones are almost exhausted -
6911 intra-cluster skeleton groups, of which 27 have two or more members
(28 open members, 13992 B) and *none* has a matched member, so no group carries
a template; the 5 cross-TU groups that do carry one hold 708 B between them.
What actually repeats is a statement body inlined several times inside a
function (5 copies of the same 36-instruction run inside fn_8006900C), which is
why `--bodies` exists: K-gram windows find 518 clusters with shared bodies,
19002 shared windows and 271348 redundant bytes.

Output: tables `sib_skel` and `sib_clone` in scratch/data/project.db, one row per
(cluster, skeleton) with the member list, which members are already matched, and
how many bytes a template instantiation would buy; `sib_body`/`sib_body_stat`
for the K-gram census; `sib_template` for the cross-TU groups.

    python3 tools/sib_census.py --rebuild
    python3 tools/sib_census.py --report --min-members 2 --min-bytes 200
    python3 tools/sib_census.py --bodies
    python3 tools/sib_census.py --templates
    python3 tools/sib_census.py --cluster main:auto_fn_80068ABC_text
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
BUILD = ROOT / "build" / "GF7E01"

SCHEMA = """
CREATE TABLE IF NOT EXISTS sib_skel (
    skel TEXT PRIMARY KEY,
    body TEXT NOT NULL,
    instrs INTEGER NOT NULL
);
CREATE TABLE IF NOT EXISTS sib_clone (
    cluster TEXT NOT NULL,
    module TEXT NOT NULL,
    skel TEXT NOT NULL,
    n_members INTEGER NOT NULL,
    members TEXT NOT NULL,
    n_matched INTEGER NOT NULL,
    matched TEXT NOT NULL,
    n_open INTEGER NOT NULL,
    open_members TEXT NOT NULL,
    bytes INTEGER NOT NULL,
    bytes_matched INTEGER NOT NULL,
    bytes_open INTEGER NOT NULL,
    template TEXT,
    PRIMARY KEY (cluster, skel)
);
CREATE TABLE IF NOT EXISTS sib_meta (
    key TEXT PRIMARY KEY,
    value TEXT NOT NULL
);
CREATE TABLE IF NOT EXISTS sib_template (
    skel TEXT PRIMARY KEY,
    matched TEXT NOT NULL,
    open_members TEXT NOT NULL,
    n_matched INTEGER NOT NULL,
    n_open INTEGER NOT NULL,
    bytes_open INTEGER NOT NULL
);
CREATE TABLE IF NOT EXISTS sib_body (
    cluster TEXT NOT NULL,
    module TEXT NOT NULL,
    k INTEGER NOT NULL,
    window TEXT NOT NULL,
    n_units INTEGER NOT NULL,
    n_copies INTEGER NOT NULL,
    redundant_bytes INTEGER NOT NULL,
    units TEXT NOT NULL,
    PRIMARY KEY (cluster, window)
);
CREATE TABLE IF NOT EXISTS sib_body_stat (
    cluster TEXT PRIMARY KEY,
    module TEXT NOT NULL,
    units INTEGER NOT NULL,
    open_units INTEGER NOT NULL,
    shared_windows INTEGER NOT NULL,
    max_units INTEGER NOT NULL,
    redundant_bytes INTEGER NOT NULL,
    open_bytes INTEGER NOT NULL
);
"""


def _skel_key(dis, size, skels, key):
    """(skel hash, instruction count, text size) for one unit, registering the body."""
    insns = dis.get(key, [])
    if not insns:
        return ("", 0, size.get(key, 0))
    body, n = skeleton(insns)
    h = hashlib.sha1(body.encode()).hexdigest()[:16]
    skels[h] = (body, n)
    return (h, n, size.get(key, 0))

# Branch mnemonics (capstone prints bcl-eliminated forms such as `beq`, `blt`).
BRANCH = {"b", "ba", "bl", "bla", "bc", "bca", "bcl", "bcla",
          "beq", "bne", "blt", "bge", "bgt", "ble", "bso", "bns",
          "beqa", "bnea", "blta", "bgea", "bgta", "blea", "bsoa", "bnsa",
          "bdnz", "bdz", "bdnzt", "bdnzf", "bdzt", "bdzf",
          "bdnza", "bdza", "bdnzta", "bdnzfa", "bdzta", "bdzfa"}


def _obj_dir(module: str) -> Path:
    return BUILD / "obj" if module == "main" else BUILD / module / "obj"


DIS = re.compile(r"^\s*([0-9a-f]+):\t(?:[0-9a-f]{2} )*\t?(\S+)\s*(.*)$")


def _num(o: str) -> bool:
    s = o.strip().lstrip("-+")
    return bool(s) and (s.startswith("0x") or s.isdigit())


def _mask(op: str) -> str:
    """`-64(r1)` -> `I(r1)`, `0` -> `I`; `qr0`/`gqr2`/`vs31` are kept as written."""
    o = op.strip()
    if not o:
        return o
    disp, sep, reg = o.partition("(")
    if sep:
        return ("I" if _num(disp) else disp) + "(" + reg
    return "I" if _num(o) else o


def normalise(instr: str) -> str:
    """Mask immediates, branch displacements and symbol names; keep registers."""
    mnem, _, ops = instr.partition(" ")
    mnem = mnem.rstrip("+-") + ("-" if mnem.endswith("-") else "")
    base = mnem.rstrip("-")
    branch = base in BRANCH or base.startswith("bd")
    if not ops:
        return mnem
    parts = []
    for op in ops.split(","):
        o = op.strip()
        if branch:
            # Branch operands are `target` or `crN,target`: the condition register is what
            # the source tested, the target is a displacement.
            parts.append(o if re.fullmatch(r"cr\d", o) else "@")
        else:
            parts.append(_mask(o))
    return mnem + " " + ",".join(parts)


def skeleton(insns: list[str]) -> tuple[str, int]:
    return "\n".join(normalise(i) for i in insns), len(insns)



def disassemble_all() -> dict[tuple[str, str], list[str]]:
    """{ (module, unit): ["mnemonic op,op", ...] } for every split object's .text.

    objdump is used in ONE batch per module directory: one process disassembles a whole
    module in ~0.2 s, where a process per object would cost two minutes for the project.
    Capstone 5 desyncs on Gekko paired-single (`psq_st` at 0x10 of a 216-byte body is
    silently dropped), and objdump reproduces the same stream for every unit, so the
    grouping is stable either way - but only objdump keeps the instruction count right.
    """
    out: dict[tuple[str, str], list[str]] = {}
    for module in ["main"] + sorted(p.name for p in BUILD.iterdir()
                                    if p.is_dir() and (p / "obj").is_dir()):
        objs = sorted(_obj_dir(module).glob("*.o"))
        if not objs:
            continue
        text = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                      *map(str, objs)], check=False).stdout
        unit, section, body = None, None, []

        def flush():
            if unit is not None:
                out[(module, unit)] = body

        for line in text.splitlines():
            m = re.match(r"^(\S+\.o):\s+file format", line)
            if m:
                flush()
                unit, body = Path(m.group(1)).stem, []
                continue
            m = re.match(r"^Disassembly of section (\S+):", line)
            if m:
                section = m.group(1)
                continue
            if section != ".text":
                continue
            m = DIS.match(line)
            if m:
                body.append(m.group(2) + (" " + m.group(3) if m.group(3).strip() else ""))
        flush()
    return out



K = 8


def bodies() -> int:
    """Census at body granularity: k-gram windows a cluster's members share.

    Whole-function skeletons are too strict to see the reuse the compiler actually
    performed: what repeats is a *statement body* that was inlined several times, so
    the same 30-instruction run appears inside several units of a TU with different
    prologue, case table and frame. Windows of K normalised instructions find those
    without needing to know the body's extent.

    `redundant_bytes` is the size the shared windows account for *beyond one copy*
    ((copies - 1) * 4 bytes), i.e. the C that one written routine replaces.
    """
    db = sqlite3.connect(DB)
    db.executescript(SCHEMA)
    for table in ("sib_body", "sib_body_stat"):
        db.execute(f"DELETE FROM {table}")
    dis = disassemble_all()
    size = {(m, n): s for m, n, s in db.execute("SELECT module, name, text_size FROM unit")}
    status = {(m, n): s for m, n, s in db.execute("SELECT module, name, status FROM unit")}
    streams: dict[tuple[str, str], list[str]] = {
        key: [normalise(i) for i in ins] for key, ins in dis.items()}
    n_clusters = 0
    for cluster, module, units_json in db.execute(
            "SELECT cluster, module, units FROM tu_cluster").fetchall():
        n_clusters += 1
        keys = []
        for full in json.loads(units_json):
            mod, _, unit = full.partition(":")
            key = (mod or module, unit)
            if len(streams.get(key, ())) >= K:
                keys.append(key)
        if len(keys) < 2:
            continue
        seen: dict[str, list[tuple[str, str]]] = defaultdict(list)
        copies: dict[str, int] = defaultdict(int)
        for key in keys:
            stream = streams[key]
            local: set[str] = set()
            for i in range(len(stream) - K + 1):
                w = "\n".join(stream[i:i + K])
                copies[w] += 1
                if w not in local:
                    local.add(w)
                    seen[w].append(key)
        shared = {w: u for w, u in seen.items() if len(u) >= 2}
        for w, u in shared.items():
            db.execute("INSERT OR IGNORE INTO sib_body VALUES (?,?,?,?,?,?,?,?)",
                       (cluster, module, K, w[:512], len(u), copies[w],
                        (copies[w] - 1) * 4,
                        json.dumps([f"{m}:{x}" for m, x in u])))
        db.execute("INSERT INTO sib_body_stat VALUES (?,?,?,?,?,?,?,?)",
                   (cluster, module, len(keys),
                    sum(1 for k in keys if status.get(k) != "matched"),
                    len(shared),
                    max((len(u) for u in shared.values()), default=0),
                    sum((copies[w] - 1) * 4 for w in shared),
                    sum(size.get(k, 0) for k in keys if status.get(k) != "matched")))
    db.commit()
    top = db.execute("SELECT cluster, module, units, shared_windows, max_units, "
                     "redundant_bytes, open_bytes FROM sib_body_stat "
                     "ORDER BY redundant_bytes DESC LIMIT 12").fetchall()
    tot = db.execute("SELECT COUNT(*), SUM(shared_windows), SUM(redundant_bytes) "
                     "FROM sib_body_stat").fetchone()
    print(f"body census over {n_clusters} clusters: {tot[0]} clusters with shared bodies, "
          f"{tot[1]} shared windows, {tot[2]} redundant bytes")
    for r in top:
        print(f"  {r[0]:44s} units={r[2]:2d} windows={r[3]:4d} maxShare={r[4]:2d} "
              f"redundant={r[5]:5d} openB={r[6]:5d}")
    return 0


def census() -> int:
    db = sqlite3.connect(DB)
    db.executescript(SCHEMA)
    for table in ("sib_clone", "sib_skel", "sib_template"):
        db.execute(f"DELETE FROM {table}")
    dis = disassemble_all()
    skels: dict[str, tuple[str, int]] = {}
    cache: dict[tuple[str, str], tuple[str, int, int]] = {}
    size = {(m, n): s for m, n, s in db.execute("SELECT module, name, text_size FROM unit")}
    rows = db.execute("SELECT cluster, module, units FROM tu_cluster").fetchall()
    status = {(m, n): s for m, n, s in db.execute("SELECT module, name, status FROM unit")}
    n_members = 0
    for cluster, module, units_json in rows:
        units = json.loads(units_json)
        groups: dict[str, list[tuple[str, str]]] = defaultdict(list)
        for full in units:
            mod, _, unit = full.partition(":")
            key = (mod or module, unit)
            cache.setdefault(key, _skel_key(dis, size, skels, key))
            h, _n, nbytes = cache[key]
            groups[h].append((key[0], key[1]))
            n_members += 1
        for h, mem in groups.items():
            matched = [u for m, u in mem if status.get((m, u)) == "matched"]
            openm = [u for m, u in mem if status.get((m, u)) != "matched"]
            nbytes = {u: size.get((m, u), 0) for m, u in mem}
            bytes_all = sum(nbytes.values())
            bytes_m = sum(nbytes[u] for u in matched)
            db.execute(
                "INSERT INTO sib_clone VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                (cluster, module, h, len(mem),
                 json.dumps([u for _m, u in mem]),
                 len(matched), json.dumps(matched), len(openm),
                 json.dumps(openm), bytes_all, bytes_m, bytes_all - bytes_m,
                 matched[0] if matched else None))
    # Project-wide view. A clone does not have to stay inside the TU it was found in: when
    # a *matched* unit anywhere shares an open unit's skeleton, that matched source is the
    # template. Measured: zero intra-cluster groups have a matched member, so this is the
    # only grouping that already carries a template.
    by_skel: dict[str, list[tuple[str, str]]] = defaultdict(list)
    for key in dis:
        if key in cache:
            by_skel[cache[key][0]].append(key)
    for h, mem in by_skel.items():
        if len(mem) < 2 or not h:
            continue
        matched = [f"{m}:{u}" for m, u in mem if status.get((m, u)) == "matched"]
        openm = [f"{m}:{u}" for m, u in mem if status.get((m, u)) != "matched"]
        if not (matched and openm):
            continue
        db.execute("INSERT INTO sib_template VALUES (?,?,?,?,?,?)",
                   (h, json.dumps(matched), json.dumps(openm),
                    len(matched), len(openm),
                    sum(size.get((m, u), 0) for m, u in mem
                        if status.get((m, u)) != "matched")))
    db.executemany("INSERT INTO sib_skel VALUES (?,?,?)",
                   [(h, b, n) for h, (b, n) in skels.items()])
    db.execute("INSERT INTO sib_meta VALUES ('census', ?) "
               "ON CONFLICT(key) DO UPDATE SET value=excluded.value",
               (json.dumps({"clusters": len(rows), "members": n_members,
                            "skels": len(skels)}),))
    db.commit()
    print(f"{len(rows)} clusters, {n_members} member instances, {len(skels)} distinct skeletons")
    return 0


def refresh_status(db: sqlite3.Connection) -> dict:
    """Recompute every matched/open column from the current `unit.status`.

    `sib_clone`/`sib_template` are snapshots; the installer changes status after they are
    written. A wave that reads the snapshot is told `fn_801BE2A8` (44 B) and `fn_801E5EC0`
    (160 B) are open when both are installed, and spends its budget on them. Recomputing is
    two indexed reads and a handful of updates, so every read path does it instead of
    trusting the last rebuild.
    """
    status = {(m, n): s for m, n, s in db.execute("SELECT module, name, status FROM unit")}
    size = {(m, n): s for m, n, s in db.execute("SELECT module, name, text_size FROM unit")}
    stats = {"sib_clone": 0, "sib_template": 0, "templates_dropped": 0}
    for cluster_id, module, skel, members in list(db.execute(
            "SELECT cluster, module, skel, members FROM sib_clone")):
        mem = json.loads(members)
        matched = [u for u in mem if status.get((module, u)) == "matched"]
        openm = [u for u in mem if status.get((module, u)) != "matched"]
        bytes_all = sum(size.get((module, u), 0) for u in mem)
        bytes_m = sum(size.get((module, u), 0) for u in matched)
        db.execute(
            "UPDATE sib_clone SET n_matched=?, matched=?, n_open=?, open_members=?,"
            " bytes=?, bytes_matched=?, bytes_open=?, template=? WHERE cluster=? AND skel=?",
            (len(matched), json.dumps(matched), len(openm), json.dumps(openm),
             bytes_all, bytes_m, bytes_all - bytes_m,
             matched[0] if matched else None, cluster_id, skel))
        stats["sib_clone"] += 1
    for skel, matched_json, open_json in list(db.execute(
            "SELECT skel, matched, open_members FROM sib_template")):
        matched = json.loads(matched_json)
        openm = [u for u in json.loads(open_json) if status.get(tuple(u.split(":", 1))) != "matched"]
        matched = [u for u in matched if status.get(tuple(u.split(":", 1))) == "matched"]
        if not openm or not matched:
            db.execute("DELETE FROM sib_template WHERE skel=?", (skel,))
            stats["templates_dropped"] += 1
            continue
        db.execute(
            "UPDATE sib_template SET matched=?, open_members=?, n_matched=?, n_open=?,"
            " bytes_open=? WHERE skel=?",
            (json.dumps(matched), json.dumps(openm), len(matched), len(openm),
             sum(size.get(tuple(u.split(":", 1)), 0) for u in openm), skel))
        stats["sib_template"] += 1
    db.commit()
    return stats


def report(min_members: int, min_bytes: int, limit: int) -> int:
    db = sqlite3.connect(DB)
    refresh_status(db)
    q = db.execute(
        "SELECT COUNT(*), SUM(n_members), SUM(n_open), SUM(bytes_open) FROM sib_clone "
        "WHERE n_members >= ? AND bytes >= ?", (min_members, min_bytes)).fetchone()
    print(f"groups>={min_members} members, >={min_bytes}B: {q[0]} groups, "
          f"{q[1] or 0} member instances, {q[2] or 0} open, {q[3] or 0} open bytes")
    tot = db.execute("SELECT COUNT(*), SUM(bytes_open) FROM sib_clone").fetchone()
    print(f"all groups: {tot[0]}, open bytes in reusable groups: {tot[1] or 0}")
    rows = db.execute(
        "SELECT cluster, n_members, n_matched, n_open, bytes, bytes_open, template "
        "FROM sib_clone WHERE n_members >= ? AND n_open > 0 AND bytes_open >= ? "
        "ORDER BY n_open DESC, bytes_open DESC LIMIT ?",
        (min_members, min_bytes, limit)).fetchall()
    for cluster, nm, nmatch, nopen, b, bo, tpl in rows:
        print(f"{cluster:44s} mem={nm:2d} matched={nmatch:2d} open={nopen:2d} "
              f"bytes={b:5d} openB={bo:5d} tpl={tpl}")
    return 0


def cluster(name: str) -> int:
    db = sqlite3.connect(DB)
    refresh_status(db)
    rows = db.execute(
        "SELECT skel, n_members, n_matched, n_open, bytes, bytes_open, matched, open_members "
        "FROM sib_clone WHERE cluster=? ORDER BY n_open DESC, bytes DESC", (name,)).fetchall()
    for skel, nm, nmatch, nopen, b, bo, m, o in rows:
        print(f"{skel} mem={nm} matched={nmatch} open={nopen} bytes={b} openB={bo}")
        print(f"   matched: {json.loads(m)}")
        print(f"   open   : {json.loads(o)}")
    return 0


def templates(min_bytes: int, limit: int) -> int:
    """Groups where a matched unit anywhere shares an open unit's skeleton."""
    db = sqlite3.connect(DB)
    refresh_status(db)
    q = db.execute("SELECT COUNT(*), SUM(n_open), SUM(bytes_open) FROM sib_template").fetchone()
    print(f"{q[0]} cross-TU template groups, {q[1] or 0} open members, {q[2] or 0} open bytes")
    rows = db.execute(
        "SELECT matched, n_matched, n_open, bytes_open FROM sib_template "
        "WHERE bytes_open >= ? ORDER BY n_open DESC, bytes_open DESC LIMIT ?",
        (min_bytes, limit)).fetchall()
    for matched, nm, nopen, bo in rows:
        print(f"open={nopen:2d} bytes={bo:5d} template={json.loads(matched)[0]}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--rebuild", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--templates", action="store_true")
    ap.add_argument("--bodies", action="store_true")
    ap.add_argument("--refresh-status", action="store_true",
                    help="recompute matched/open columns from unit.status without a rescan")
    ap.add_argument("--cluster")
    ap.add_argument("--min-members", type=int, default=2)
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--limit", type=int, default=40)
    a = ap.parse_args(argv)
    if a.refresh_status:
        db = sqlite3.connect(DB)
        print(json.dumps(refresh_status(db), indent=1))
        return 0
    if a.cluster:
        return cluster(a.cluster)
    if a.rebuild:
        return census()
    if a.bodies:
        return bodies()
    if a.templates:
        return templates(a.min_bytes, a.limit)
    return report(a.min_members, a.min_bytes, a.limit)



if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
