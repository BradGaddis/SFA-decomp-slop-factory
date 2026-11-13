#!/usr/bin/env python3
"""Assemble a joined-TU source skeleton from the members that are already installed.

WHY THIS EXISTS
---------------
A TU join is priced by what it costs to re-author the members that are already
matched: dtk cut the image by address, so the drain installs one function per
object, and a cluster can only be joined once every member is one source file
again. 152 clusters have exactly one open member and a matched member of only
40-264 B, i.e. a join that pays 800-3000 open bytes for a few hundred bytes of
copy work - but every lane that touched one started by hand-copying the matched
sources, deduplicating their includes and guessing the compiler, and two of them
guessed differently.

This tool does that copy once, deterministically:

  * members are emitted in retail address order (the order the original TU had);
  * `#include` lines are emitted once, at the top, in first-seen order;
  * a file-scope identifier defined by more than one member is reported - that is
    the one thing a lane has to resolve by hand (the original TU had one name);
  * the open members appear as a stub with their address, size and retail symbol;
  * the skeleton is scored against the concatenated retail `.text` through
    `tu_join.py --score`, so the lane starts from a measured baseline instead of
    a guess.

It never writes splits.txt, never installs, and writes only the file you name.

    python3 tools/tu_skeleton.py --cluster main:auto_03_800EFBD0_text \
        --out scratch/work/w_tu/auto_03_800EFBD0_text.c

Exit codes: 0 = skeleton written and scored, 1 = the cluster is not a join or
cannot be resolved.
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"

_INCLUDE = re.compile(r'^\s*#\s*include\b.*$', re.M)
# A top-level definition: column 0, not `extern`, not a prototype.
_DEF = re.compile(r'^(?!extern\b)(?!typedef\b)(?!static\s+extern\b)'
                  r'(?:static\s+)?[\w \*]+?\b(\w+)\s*(?:\(|=|\[|;)', re.M)


def load(path: Path):
    try:
        return json.loads(path.read_text())
    except Exception:  # noqa: BLE001
        return {}


def members(cluster: str) -> list[str]:
    """The cluster's member units in retail address order."""
    sys.path.insert(0, str(ROOT / "tools"))
    import tu_join  # noqa: PLC0415
    got = tu_join.cluster_members(cluster)
    if not got:
        return []
    con = sqlite3.connect(DB, timeout=120)
    try:
        rows = []
        for unit in got:
            module, _, name = unit.rpartition(":")
            module = module or "main"
            row = con.execute(
                "SELECT text_addr, text_size, status, c_path FROM unit "
                "WHERE module=? AND name=?", (module, name)).fetchone()
            rows.append((row[0] if row else 0, unit, row))
        rows.sort(key=lambda r: (r[0] or 0))
        return [r[1] for r in rows]
    finally:
        con.close()


def gaps(cluster: str) -> int:
    """Bytes inside the merged range that a NON-member owns (`tu_cluster.gaps`).

    A join writes one splits block over the whole range. If another unit owns bytes
    inside it, the block swallows a foreign unit: dtk then fails the link-order
    resolve with a cyclic dependency (`fn_801A834C -> fn_801A863C`, measured), and the
    join is not byte-neutral at all (defect #975).
    """
    con = sqlite3.connect(DB, timeout=120)
    try:
        row = con.execute("SELECT gaps FROM tu_cluster WHERE cluster=?",
                          (cluster,)).fetchone()
        return int(row[0] or 0) if row else 0
    finally:
        con.close()


def expand_members(cluster: str) -> tuple[list[str], list[tuple[int, int]]]:
    """Every unit that owns bytes in the cluster's range, and the holes that remain.

    `tu_cluster` cut the TU at every 4-byte `blr` boundary, so a run of tiny units
    (`fn_12_196C4`, `fn_12_1979C` - both matched `void f(void){}`) sits BETWEEN members
    and is counted as `gaps`. They are not foreign code, they are the padding of the
    same object: joining with only the indexed members swallows them and dtk refuses
    with a cyclic link order. Adding every unit whose range lies inside
    [first.start, last.end) makes the join one contiguous run (measured on the m9
    five-unit join: gaps 4 -> 0).

    Returns (members in address order, [(start, end)] ranges no unit covers).
    """
    mem = members(cluster)
    if len(mem) < 2:
        return mem, []
    rows = unit_rows(mem)
    # A unit whose split row has a NULL/0 text_addr or no size is NOT measurable in this cluster
    # (defect #1000: m8:fn_11_426C, m8:fn_11_500, m9:fn_12_E8CC, mb02:fn_16_4EF4). Drop it
    # rather than letting min()/max() compare None with int.
    live = [u for u in mem
            if (rows.get(u) or {}).get("size") and (rows.get(u) or {}).get("addr") is not None]
    if not live:
        return mem, []
    lo = min(rows[u]["addr"] for u in live)
    hi = max(rows[u]["addr"] + rows[u]["size"] for u in live)
    module = mem[0].rpartition(":")[0] or "main"
    con = sqlite3.connect(DB, timeout=120)
    try:
        inside = [r[0] for r in con.execute(
            "SELECT name FROM unit WHERE module=? AND text_size>0 "
            "AND text_addr >= ? AND text_addr + text_size <= ?",
            (module, lo, hi))]
    finally:
        con.close()
    merged = list(dict.fromkeys(list(mem) + [f"{module}:{n}" for n in inside]))
    # The padding units are NOT in `mem`, so they have no row yet: spans built from the
    # members alone would still show the hole they fill (defect found on the m9 five-unit
    # join, where two 4-byte `blr` units own the inter-member padding).
    rows = unit_rows(merged)
    spans = sorted((rows[u]["addr"], rows[u]["addr"] + rows[u]["size"])
                   for u in merged if (rows.get(u) or {}).get("size"))
    if not spans:
        return merged, []
    holes, cursor = [], spans[0][0]
    for start, end in spans:
        if start > cursor:
            holes.append((cursor, start))
        cursor = max(cursor, end)
    if not holes:
        return merged, []
    # A hole with no unit in it is alignment padding between functions: the merged block
    # absorbs it and dtk is happy (tu_join reports it as padding, not as a swallowed unit).
    # A hole that INTERSECTS a unit we did not include is the real danger - that unit owns
    # bytes we would swallow, which is the cyclic-link-order failure. Only those are
    # returned.
    con = sqlite3.connect(DB, timeout=120)
    try:
        others = [(r[0], r[1], r[2]) for r in con.execute(
            "SELECT name, text_addr, text_size FROM unit WHERE module=? AND text_size>0",
            (module,))]
    finally:
        con.close()
    foreign = []
    for start, end in holes:
        clash = [n for n, a, s in others
                 if a < end and a + s > start and f"{module}:{n}" not in merged]
        if clash:
            foreign.append((start, end))
    return merged, foreign


def unit_rows(units: list[str]) -> dict[str, dict]:
    con = sqlite3.connect(DB, timeout=120)
    out: dict[str, dict] = {}
    try:
        for unit in units:
            module, _, name = unit.rpartition(":")
            module = module or "main"
            # `unit.text_addr` is NULL for 88 open units (the asm drain does not fill it), and
            # sorting by it put those members at address 0 - every cluster in laneJoinD/JoinC's
            # slice was unopenable for that reason (defect #999). tu_index.text_start is the
            # same fact from the split index, so fall back to it.
            row = con.execute(
                "SELECT u.text_addr, u.text_size, u.status, u.c_path, t.text_start "
                "FROM unit u LEFT JOIN tu_index t ON t.module = u.module AND t.unit = u.name "
                "WHERE u.module=? AND u.name=?", (module, name)).fetchone()
            if row:
                addr = row[0] if row[0] is not None else row[4]
                out[unit] = {"addr": addr, "size": row[1],
                             "status": row[2], "c_path": row[3]}
    finally:
        con.close()
    return out


def _stored_hint(unit: str) -> str:
    """A one-line pointer at the best stored candidate body for an OPEN member."""
    module, _, name = unit.rpartition(":")
    module = module or "main"
    con = sqlite3.connect(DB, timeout=60)
    try:
        row = con.execute(
            "SELECT path, folded_exact, seq_exact, compiler FROM candidate "
            "WHERE unit=? ORDER BY COALESCE(folded_exact,0) DESC LIMIT 1",
            (f"{module}:{name}",)).fetchone()
    except Exception:  # noqa: BLE001 - a hint must never stop a skeleton
        row = None
    finally:
        con.close()
    if not row or not row[0]:
        return ""
    return (f"/* best stored body: {row[0]}  folded {row[1]}  seq {row[2]}  {row[3] or ''}\n"
            f"   - NOT installed; open it before authoring if the tuple is close. */\n")


def strip_includes(text: str) -> tuple[list[str], str]:
    inc = _INCLUDE.findall(text)
    return inc, _INCLUDE.sub("", text)


def defined_names(text: str) -> set[str]:
    return {m.group(1) for m in _DEF.finditer(text)}


def recipe(units: list[str]) -> tuple[str, list[str], list[str]]:
    """The members' compiler/flags. A real TU had one command line, so a
    disagreement is reported instead of silently picking one."""
    mw = load(CONF / "unit_mw.json")
    fl = load(CONF / "unit_flags.json")
    comps, flagsets = [], []
    for unit in units:
        module, _, name = unit.rpartition(":")
        module = module or "main"
        for key in (f"{module}:{name}", name):
            if key in mw and mw[key] not in comps:
                comps.append(mw[key])
            if key in fl and tuple(fl[key]) not in [tuple(f) for f in flagsets]:
                flagsets.append(list(fl[key]))
    compiler = comps[0] if comps else "GC/2.6"
    flags = flagsets[0] if flagsets else ["-O4,p"]
    notes = []
    if len(comps) > 1:
        notes.append(f"compiler disagreement {comps}")
    if len(flagsets) > 1:
        notes.append(f"flags disagreement {flagsets}")
    return compiler, flags, notes


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cluster", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--no-score", action="store_true")
    ap.add_argument("--allow-gaps", action="store_true",
                    help="build the skeleton anyway for a cluster whose range is interrupted "
                         "by a non-member; the join itself will still be refused")
    args = ap.parse_args()

    mem, foreign = expand_members(args.cluster)
    if len(mem) < 2:
        print(f"{args.cluster}: not a join ({len(mem)} member(s))")
        return 1
    if foreign and not args.allow_gaps:
        print(f"{args.cluster}: REFUSED - {len(foreign)} range(s) inside the cluster are owned "
              f"by a unit that cannot be a member ({foreign[:2]}). A join over that range "
              f"swallows the foreign unit and dtk fails the link-order resolve with a cyclic "
              f"dependency. Pick another cluster (pass --allow-gaps only to inspect one).")
        return 1
    if len(mem) > 2:
        # stderr, not stdout: consumers screen clusters programmatically and the JSON below must
        # be the only thing on stdout (defect #1001 - a lane could not parse >2-member clusters).
        print(f"  note: {len(mem)} members - the padding units inside the range are included "
              f"as members, which is what makes the join contiguous", file=sys.stderr)
    rows = unit_rows(mem)

    includes: list[str] = []
    bodies: list[str] = []
    owner: dict[str, list[str]] = {}
    open_units: list[str] = []
    at_risk = 0

    for unit in mem:
        info = rows.get(unit) or {}
        status = info.get("status") or "missing"
        cpath = info.get("c_path")
        if status == "matched" and cpath and (ROOT / cpath).is_file():
            text = (ROOT / cpath).read_text()
            inc, rest = strip_includes(text)
            for line in inc:
                line = line.strip()
                if line not in includes:
                    includes.append(line)
            for name in defined_names(rest):
                owner.setdefault(name, []).append(unit)
            bodies.append(f"/* ---- {unit}  {info.get('size')} B  matched ---- */\n"
                          + rest.strip() + "\n")
            at_risk += int(info.get("size") or 0)
        else:
            open_units.append(unit)
            bodies.append(
                f"/* ---- {unit}  addr 0x{int(info.get('addr') or 0):X}  "
                f"{info.get('size')} B  OPEN ---- */\n"
                f"/* TODO: author this member from build/GF7E01/asm/<unit>.s "
                f"(main) or the retail object disassembly (REL). */\n"
                # A stored candidate body is worth naming: a lane that does not know one
                # exists authors from scratch. It is not copied in (it is not installed and
                # may be short), but the tuple says whether it is worth opening first.
                + _stored_hint(unit))

    collisions = {k: v for k, v in owner.items() if len(v) > 1}
    compiler, flags, notes = recipe(mem)

    out = ROOT / args.out
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(includes) + "\n\n" + "\n".join(bodies))

    total = sum(int((rows.get(u) or {}).get("size") or 0) for u in mem)
    try:
        shown = str(out.relative_to(ROOT))
    except ValueError:
        shown = str(out)
    print(json.dumps({
        "cluster": args.cluster, "out": shown,
        "members": len(mem), "open": open_units, "matched_bytes_at_risk": at_risk,
        "text_bytes": total, "compiler": compiler, "flags": flags,
        "recipe_notes": notes,
        "duplicate_definitions": {k: v for k, v in collisions.items()},
        "score": "(skipped)" if args.no_score else "below",
    }, indent=1))

    if collisions:
        print("RESOLVE: the same file-scope name is defined by more than one member "
              "- one name per TU; rename or share the definition by hand.", file=sys.stderr)

    if not args.no_score:
        cmd = [sys.executable, str(ROOT / "tools" / "tu_join.py"), "--score",
               "--units", ",".join(mem), "--source", str(out),
               "--compiler", compiler, f"--flags={' '.join(flags)}"]
        p = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)
        print((p.stdout or "") + (p.stderr or ""))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
