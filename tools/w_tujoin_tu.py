#!/usr/bin/env python3
"""Close a cluster into the translation unit it actually came from.

`tu_cluster` groups units by shared pool literals, then `segments()` cuts the
component wherever `.text` is not adjacent. That cut is wrong in one direction
that matters: a TU's pool blob is contiguous, so the *outermost* literals of a
blob bound the whole TU, and every function between them was compiled with them.
A cluster holding only the middle of a blob asks the compiler to emit the pool in
an order those literals did not have (first use decides `.sdata2` order), which
is why such a join reproduces `.text` but can never reproduce `.sdata2`.

So the closure here is three rules applied to a seed:

  * every pool literal the TU's functions reference is in the TU's blob, so its
    users are in the TU;
  * `.text` is one contiguous run, so every unit whose range falls inside the
    span is in the TU (dtk cut text at function boundaries, not TU boundaries);
  * repeat until neither rule adds a unit.

    python3 tools/w_tujoin_tu.py --seed main:auto_fn_800A6ED8_text
    python3 tools/w_tujoin_tu.py --build      # close every cluster, rank into db
    python3 tools/w_tujoin_tu.py --list 20
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"

POOL_NAME = re.compile(r"^(?:@\d+|lbl_[0-9A-Fa-f]{8}"
                       r"|lbl_\d+_(?:rodata|data|sdata2|sdata)_[0-9A-Fa-f]+"
                       r"|gap_\d+_[0-9A-Fa-f]+_\w+)$")
POOL_SECS = {".sdata2", ".rodata"}

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_tujoin_tu (
  tu TEXT PRIMARY KEY, module TEXT NOT NULL,
  members INTEGER NOT NULL, open_members INTEGER NOT NULL,
  text_start INTEGER NOT NULL, text_end INTEGER NOT NULL,
  text_bytes INTEGER NOT NULL, open_bytes INTEGER NOT NULL,
  pool_lo INTEGER, pool_hi INTEGER, pool_entries INTEGER NOT NULL,
  whole_pool INTEGER NOT NULL, score INTEGER NOT NULL, ts REAL,
  pool_clean INTEGER NOT NULL DEFAULT 0, pool_note TEXT,
  open_pool_refs INTEGER NOT NULL DEFAULT 0
);
CREATE TABLE IF NOT EXISTS w_tujoin_tu_member (
  tu TEXT NOT NULL, member TEXT NOT NULL, status TEXT NOT NULL, bytes INTEGER NOT NULL,
  PRIMARY KEY (tu, member)
);
"""


def symbol_files() -> list[tuple[str, Path]]:
    """(module, symbols.txt) for the DOL and every REL.

    A REL's literals live in its own symbol map; reading only the DOL's made every
    m4/m8/m9 cluster look pool-free, which overstates what a join can take.
    """
    out = [("main", CONF / "symbols.txt")]
    for d in sorted(CONF.iterdir()):
        if d.is_dir() and (d / "symbols.txt").is_file():
            out.append((d.name, d / "symbols.txt"))
    return out


def symbol_addresses() -> dict[tuple[str, str], tuple[str, int, int]]:
    """(module, name) -> (section, absolute address, size) from every symbol map."""
    out: dict[tuple[str, str], tuple[str, int, int]] = {}
    for module, path in symbol_files():
        for line in path.read_text().splitlines():
            m = re.match(r"^(\S+)\s*=\s*(\.\w+):0x([0-9A-Fa-f]+);"
                         r".*?size:0x([0-9A-Fa-f]+)", line)
            if m:
                out[(module, m.group(1))] = (m.group(2), int(m.group(3), 16),
                                             int(m.group(4), 16))
    return out


def load() -> tuple[dict, dict, dict]:
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    index: dict[tuple[str, str], dict] = {}
    for module, unit, ts, te, secs, defined, refs in con.execute(
            "SELECT module,unit,text_start,text_end,sections,defined,refs FROM tu_index"):
        index[(module, unit)] = {"text": (ts, te), "sections": json.loads(secs),
                                 "defined": json.loads(defined),
                                 "refs": set(json.loads(refs))}
    state = {(m, n): (s, size) for m, n, s, size in con.execute(
        "SELECT module,name,status,text_size FROM unit")}
    return index, state, con


def pool_map(index: dict, syms: dict) -> tuple[dict, dict]:
    """(symbol -> {units referencing it}, symbol -> (module, addr, size)) for literals."""
    users: dict[str, set] = {}
    addr: dict[str, tuple[str, int, int]] = {}
    for (module, unit), info in index.items():
        for name in info["refs"]:
            key = (module, name)
            if key not in syms:
                continue
            sec, a, size = syms[key]
            if sec not in POOL_SECS or not POOL_NAME.match(name):
                continue
            users.setdefault((module, name), set()).add(unit)
            addr[(module, name)] = (module, a, size)
    return users, addr


def close(seed: list[tuple[str, str]], index: dict, users: dict,
          addr: dict | None = None) -> dict:
    addr = addr or {}
    module = seed[0][0]
    members = set(seed)
    # .text is one contiguous run per TU: a unit whose range sits inside the span
    # is a member even when it shares no literal (it was between two that did).
    by_start = sorted(((index[m]["text"][0], index[m]["text"][1], m)
                       for m in index if m[0] == module and index[m]["text"][1] > 0))
    literals: set[str] = set()
    for _ in range(12):
        before = len(members)
        for m in members:
            literals |= {s for s in index[m]["refs"]
                         if (module, s) in users}
        # A TU's literal pool is one contiguous blob, so every literal between two
        # of its literals is its own - and the function that loads it was compiled
        # in this TU even if it shares nothing else. Without this rule a TU whose
        # middle literals belong to a member cut away by `segments()` looks like it
        # has gaps in its pool, and its source can never reproduce the blob order.
        by_sec: dict[str, list[tuple[int, str]]] = {}
        for lit in list(literals):
            if (module, lit) in addr:
                sec, a, _s = addr[(module, lit)]
                by_sec.setdefault(sec, []).append((a, lit))
        for sec, ents in by_sec.items():
            ents.sort()
            lo_a, hi_a = ents[0][0], ents[-1][0]
            for (m2, name2), (sec2, a2, _s2) in addr.items():
                if m2 == module and sec2 == sec and lo_a <= a2 <= hi_a:
                    literals.add(name2)
        # every user of a literal the TU owns is in the TU
        for lit in list(literals):
            for u in users.get((module, lit), ()):
                members.add((module, u))
        starts = [index[m]["text"] for m in members if index[m]["text"][1] > index[m]["text"][0]]
        if starts:
            lo = min(s for s, _e in starts)
            hi = max(e for _s, e in starts)
            for s, e, m in by_start:
                if e > lo and s < hi:
                    members.add(m)
        if len(members) == before:
            break
    starts = [index[m]["text"] for m in members if index[m]["text"][1] > index[m]["text"][0]]
    lo, hi = (min(s for s, _e in starts), max(e for _s, e in starts)) if starts else (0, 0)
    used = {s for m in members for s in index[m]["refs"] if (module, s) in users}
    return {"module": module, "members": sorted(members),
            "text": (lo, hi), "literals": used}


def report(tu: dict, index: dict, state: dict, addr: dict) -> dict:
    lo, hi = tu["text"]
    open_members, open_bytes = 0, 0
    rows = []
    for m in tu["members"]:
        st, size = state.get(m, ("asm", 0))
        if not size:
            size = max(0, index[m]["text"][1] - index[m]["text"][0])
        if st in ("asm", "needs-tu", None):
            open_members += 1
            open_bytes += size
        rows.append((m, st, size))
    mod0 = tu["module"]
    ents = sorted((addr[(mod0, k)][1], addr[(mod0, k)][2])
                  for k in tu["literals"] if (mod0, k) in addr)
    # The only literals a joined source can *avoid* emitting are those it can name:
    # every anonymous pool entry a member loads is a byte the object must own, and
    # on this tree every pool blob is already emitted by a reconstructed data-unit
    # source, so a take collides at link time. Members with no anonymous pool
    # reference can therefore be written with named externs and joined safely.
    open_refs = 0
    for m in tu["members"]:
        st = state.get(m, ("asm", 0))[0]
        if st == "matched":
            continue
        open_refs += sum(1 for s in index[m]["refs"] if (mod0, s) in addr)
    pool = [a for a, _s in ents]
    # A join can only reproduce a pool the compiler would emit as one blob: the
    # referenced literals must tile their range with no gap. An alignment pad
    # between a float and a double belongs to the data unit, so a merged block
    # that skips it is 4 bytes shorter than what the compiler emits.
    clean, note = 1, ""
    for i in range(1, len(ents)):
        prev_a, prev_s = ents[i - 1]
        if prev_a + prev_s != ents[i][0]:
            clean = 0
            note = (f"gap 0x{prev_a + prev_s:X}..0x{ents[i][0]:X} "
                    f"({ents[i][0] - prev_a - prev_s} B) between pool entries")
            break
    # Taking a pool literal from a *shared* data unit moves every byte after it in
    # that section: the linker places one input section per object, so a range cut
    # out of the middle cannot stay where it was. The take is byte-neutral only
    # when the literals are the whole of their owner unit (dtk then drops it).
    whole = 1
    if ents:
        owner_of: dict[str, str] = {}
        for (m2, u2), i2 in index.items():
            if m2 != tu["module"]:
                continue
            for sym2 in i2["defined"]:
                owner_of.setdefault(sym2, u2)
        taken: dict[str, set] = {}
        for k in tu["literals"]:
            if (mod0, k) not in addr:
                continue
            u2 = owner_of.get(k)
            if u2 is None:
                continue
            taken.setdefault(u2, set()).add(addr[(mod0, k)][1])
        from tu_ranges import unit_ranges  # noqa: PLC0415
        for u2, ranges in taken.items():
            owned = set()
            try:
                span = unit_ranges(tu["module"], u2)
            except Exception:
                span = {}
            for sec2, rs in span.items():
                if sec2 not in POOL_SECS:
                    continue
                for a2, b2 in rs:
                    for k, v in addr.items():
                        if k[0] == mod0 and a2 <= v[1] < b2:
                            owned.add(v[1])
            if not owned.issubset(ranges):
                whole = 0
                note = note or f"foreign literals do not consume owner {u2}"
                break
    return {"members": len(tu["members"]), "open_members": open_members,
            "open_bytes": open_bytes, "text_bytes": hi - lo,
            "pool_lo": pool[0] if pool else None, "pool_hi": pool[-1] if pool else None,
            "pool_entries": len(tu["literals"]), "rows": rows,
            "pool_clean": clean, "pool_note": note, "foreign_whole": whole,
            "open_pool_refs": open_refs,
            "foreign_whole": whole}


def build(limit_seeds: int = 0) -> int:
    index, state, con = load()
    syms = symbol_addresses()
    users, addr = pool_map(index, syms)
    seeds = [[tuple(u.split(":", 1)) for u in json.loads(units)] for (units,) in
             con.execute("SELECT units FROM tu_cluster "
                         "WHERE json_array_length(units) > 1 ORDER BY text_bytes DESC")]
    if limit_seeds:
        seeds = seeds[:limit_seeds]
    con.execute("DELETE FROM w_tujoin_tu")
    con.execute("DELETE FROM w_tujoin_tu_member")
    seen: set[frozenset] = set()
    n = 0
    for seed in seeds:
        tu = close(seed, index, users, addr)
        key = frozenset(tu["members"])
        if key in seen:
            continue
        seen.add(key)
        r = report(tu, index, state, addr)
        if r["open_members"] == 0:
            continue
        name = f"{tu['module']}:{tu['members'][0][1]}"
        # payoff per open byte, minus a penalty for every member that has to be
        # written or reconciled: a 20-member TU costs far more than its bytes.
        score = r["open_bytes"] // max(1, r["open_members"]) - 40 * r["members"]
        con.execute("INSERT OR REPLACE INTO w_tujoin_tu VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (name, tu["module"], r["members"], r["open_members"], tu["text"][0],
                     tu["text"][1], r["text_bytes"], r["open_bytes"], r["pool_lo"],
                     r["pool_hi"], r["pool_entries"], 1, score, time.time(),
                     r["pool_clean"], r["pool_note"], r["foreign_whole"],
                     r["open_pool_refs"]))
        for m, st, size in r["rows"]:
            con.execute("INSERT OR REPLACE INTO w_tujoin_tu_member VALUES (?,?,?,?)",
                        (name, f"{m[0]}:{m[1]}", st, size))
        n += 1
    con.commit()
    print(f"w_tujoin_tu: {n} closed TUs "
          f"({con.execute('SELECT sum(open_bytes) FROM w_tujoin_tu').fetchone()[0]} open B)")
    return 0


def show(seed: str) -> int:
    index, state, con = load()
    syms = symbol_addresses()
    users, addr = pool_map(index, syms)
    module, _, stem = seed.partition(":")
    tu = close([(module or "main", stem)], index, users, addr)
    r = report(tu, index, state, addr)
    print(f"pool_clean={r['pool_clean']} {r['pool_note']}")
    print(f"{tu['module']}:{stem} -> TU {len(tu['members'])} units "
          f"0x{r['text_bytes']} B "
          f"(.text 0x{tu['text'][0]:08X}..0x{tu['text'][1]:08X}), "
          f"{r['open_members']} open / {r['open_bytes']} B, "
          f"pool {r['pool_entries']} entries "
          f"0x{(r['pool_lo'] or 0):08X}..0x{(r['pool_hi'] or 0):08X}")
    for m, st, size in r["rows"]:
        print(f"   {m[0]}:{m[1]:32s} {st:9s} {size:5d}")
    return 0


def listing(limit: int, module: str) -> int:
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    sql = ("SELECT tu,members,open_members,text_bytes,open_bytes,pool_entries,score "
           "FROM w_tujoin_tu")
    args: tuple = ()
    if module:
        sql += " WHERE module=?"
        args = (module,)
    for tu, nm, om, tb, ob, pe, sc in con.execute(
            sql + " ORDER BY score DESC LIMIT ?", args + (limit,)):
        done = con.execute("SELECT 1 FROM w_tujoin_done WHERE cluster=? OR unit=?",
                           (tu, tu)).fetchone()
        print(f"{tu:34s} {nm:2d}u open={om} {ob:6d}B tb={tb:6d}B pool={pe:3d} "
              f"score={sc:6d}{'  DONE' if done else ''}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--seed")
    ap.add_argument("--list", type=int, default=0)
    ap.add_argument("--module", default="")
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    if a.seed:
        return show(a.seed)
    if a.list:
        return listing(a.list, a.module)
    return build(a.limit)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
