#!/usr/bin/env python3
"""Accumulated matching knowledge, in one place, for every agent and tool.

Each wave reports what worked. Those reports are recorded in the `finding` table;
this module turns them into the playbook that `tools/unit.py brief` prints and the
screening rules that decide whether a unit can be promoted at all. Nothing here is
allowed to be folklore: every entry cites the measurement behind it.

    python3 tools/knowledge.py playbook          # the compact brief
    python3 tools/knowledge.py screen <unit>     # promotability screening for a unit
    python3 tools/knowledge.py plan <listfile>   # screen a whole wave list before dispatch
    python3 tools/knowledge.py scan [--out F]     # screen every unmatched unit, cache the result
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import db  # noqa: E402
import match as M  # noqa: E402
import split_data as SD  # noqa: E402

SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"

# Ordering only: the highest-yield levers first, so a brief is actionable.
PRIORITY = ("compiler-selection", "opt-level", "switch-tables", "sdk-source-lever",
            "sdk-idioms", "struct-typing", "register-homes", "float-constants",
            "extab", "section-placement", "asm-functions", "blocked", "tooling",
            "tu-join", "promotion-hash", "sdata2-pool", "asm-only-units",
            "paired-single", "gx-register-packing", "far-addressing",
            "tiny-units", "tu-join-ownership")


def findings() -> list[dict]:
    conn = db.connect()
    db.init(conn)
    rows = [dict(r) for r in conn.execute(
        "select topic, claim, evidence, confidence from finding order by rowid")]
    order = {t: i for i, t in enumerate(PRIORITY)}
    rows.sort(key=lambda r: (order.get(r["topic"], 99),))
    return rows


def playbook(limit: int | None = None) -> str:
    rows = findings()
    if limit:
        rows = rows[:limit]
    out = ["PLAYBOOK (measured on this project; each line cites its evidence)"]
    seen = set()
    for r in rows:
        key = r["claim"]
        if key in seen:
            continue
        seen.add(key)
        out.append(f"- [{r['topic']}] {r['claim']}")
        out.append(f"    evidence: {r['evidence']}")
    return "\n".join(out)


BLOCKED = {
    "ctors": "retail object owns a .ctors entry; no C TU emits the ctor table",
    "jump-foreign": "switch table belongs to another unit (ownership is not authorship)",
    "pool-foreign": "needs a shared .sdata2/.sdata pool word owned by another unit",
    "paired-single": "body uses psq_l/ps_mul/ps_madd; mwcc emits none of these from C",
    "asm-body": "body is hand assembly (mtspr/mtmsr/rfi/stmw) - needs an asm block",
    "string-pool": "references a string blob that the split does not own",
}


def owned_units() -> tuple[set[str], set[str]]:
    """(units with a .data claim, units with a .sdata2/.sdata claim)."""
    data, pool = set(), set()
    cur = None
    for line in SPLITS.read_text().splitlines():
        m = re.match(r"^(\S+):$", line)
        if m:
            cur = m.group(1)
            continue
        if cur and re.match(r"^\t\.(data|rodata)\s+start", line):
            data.add(cur)
        if cur and re.match(r"^\t\.(sdata2|sdata)\s+start", line):
            pool.add(cur)
    return data, pool


def screen(unit: str, module: str = "main") -> dict:
    paths = M.unit_paths(module, unit)
    retail = paths["retail"]
    out: dict = {"unit": unit, "blocked": [], "notes": []}
    if not retail.is_file():
        out["blocked"].append(("missing", "no retail object"))
        return out
    secs = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
    if ".ctors" in secs:
        out["blocked"].append(("ctors", BLOCKED["ctors"]))
    syms = SD.load_symbols()
    refs = SD.referenced_data(retail, syms)
    claimed_data, claimed_pool = owned_units()
    for name, (sec, addr, size) in refs.items():
        if name.startswith("jumptable_") and unit not in claimed_data:
            out["blocked"].append(("jump-foreign", f"{name} is not owned by this unit"))
        elif sec in (".sdata2", ".sdata") and unit not in claimed_pool:
            # A NOTE, not a blocker: the pool word lives in another unit, so this object still
            # matches retail and the link uses that unit's pool. mid17 reached 100% on a unit
            # this listed as "blocked".
            out["notes"].append(("pool-foreign",
                                 f"{name} ({sec}) is owned by another unit; matching is still "
                                 f"possible (the link uses that unit's pool)"))
        elif sec in (".rodata", ".data") and size > 0x40 and unit not in claimed_data:
            out["notes"].append(("string-pool", f"{name} {sec} 0x{addr:08X}+0x{size:X}"))
    disasm = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                    str(retail)]).stdout
    matched = set()
    for line in disasm.splitlines():
        parts = line.split("\t")
        if len(parts) < 2:
            continue
        mnem = parts[1].split()[0].strip(".") if parts[1].split() else ""
        # Only paired-single ARITHMETIC/MERGE is a wall: MWCC emits none of it from C.
        # `psq_l`/`psq_st` are quantised loads/stores and MWCC emits them for the FPR
        # save/restore prologue of ordinary scalar C (measured on m9:fn_12_F560, which
        # `unit_brief` wrongly marked blocked and hid from the frontier).
        if mnem.startswith("ps_"):
            matched.add("paired-single")
        elif mnem in ("mtspr", "mtmsr", "mtsrr0", "mtsrr1", "rfi", "mtcrf", "mtsprg"):
            matched.add("asm-body")
    for kind in sorted(matched):
        out["blocked"].append((kind, BLOCKED.get(kind, kind)))
    return out


def hint_get(unit: str) -> dict | None:
    conn = db.connect()
    db.init(conn)
    row = conn.execute("select unit, compiler, flags, pct, source, ts from hint where unit=?",
                       (unit,)).fetchone()
    if not row:
        return None
    return {"unit": row["unit"], "compiler": row["compiler"],
            "flags": json.loads(row["flags"]), "pct": row["pct"], "source": row["source"]}


def hint_put(unit: str, compiler: str, flags: list[str], pct: float, source: str) -> None:
    conn = db.connect()
    db.init(conn)
    conn.execute("insert or replace into hint(unit, compiler, flags, pct, source, ts) "
                 "values(?,?,?,?,?,strftime('%s','now'))",
                 (unit, compiler, json.dumps(flags), pct, source))
    conn.commit()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("command", choices=["playbook", "screen", "plan", "scan"])
    ap.add_argument("--out", default=str(ROOT / "scratch" / "data" / "screen.json"))
    ap.add_argument("unit", nargs="?")
    args = ap.parse_args(argv)
    if args.command == "playbook":
        print(playbook())
        return 0
    if args.command == "scan":
        conn = db.connect()
        db.init(conn)
        rows = conn.execute("select name from unit where module='main' and status!='matched' "
                            "and kind='code' order by text_size").fetchall()
        out: dict[str, dict] = {}
        for row in rows:
            s = screen(row["name"])
            out[row["name"]] = {"blocked": [k for k, _ in s["blocked"]],
                                "notes": [k for k, _ in s["notes"]]}
        Path(args.out).write_text(json.dumps(out, indent=1, sort_keys=True) + "\n")
        clean = sum(1 for v in out.values() if not v["blocked"])
        print(f"screened {len(out)}: {clean} candidate, {len(out) - clean} blocked -> {args.out}")
        return 0
    if args.command == "plan":
        if not args.unit:
            print("plan needs a list file")
            return 2
        keep, blocked = [], []
        for line in Path(args.unit).read_text().split():
            s = screen(line)
            if s["blocked"]:
                blocked.append((line, s["blocked"][0][0]))
            else:
                keep.append(line)
        print(f"candidate {len(keep)}  blocked {len(blocked)}")
        for name, kind in blocked:
            print(f"  blocked {name:34s} {kind}")
        return 0
    if not args.unit:
        print("screen needs a unit")
        return 2
    s = screen(args.unit)
    print(f"{s['unit']}: {'BLOCKED' if s['blocked'] else 'candidate'}")
    for kind, why in s["blocked"]:
        print(f"  blocked [{kind}] {why}")
    for kind, why in s["notes"]:
        print(f"  note    [{kind}] {why}")
    h = hint_get(args.unit)
    if h:
        print(f"  hint    {h['compiler']} {' '.join(h['flags'])} -> {h['pct']:.2f}%")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
