#!/usr/bin/env python3
"""Measure the clone lane: how many open units sit in a duplicate group, and at what bytes.

The lane's tools each answer a slice (`dup_harvest` = byte-identical .text, `clone_index` =
register-preserving skeleton, `clone_scan` = >=2 open units by shape, `fn_scan` = per-function
body identical in 2+ unmatched units, `shape_families` = register-masked families) but none of
them answers the question the wave is actually planned on:

    how many open units are reachable by writing ONE body, and how many bytes is that?

So this reads every tool's own output database and prints one union, per-tool first and then
the merged family list ordered by bytes. It writes `w_clone_lane` (per-tool census) and
`w_clone_family` (merged, actionable) into scratch/data/project.db.

    python3 tools/clone_lane_census.py            # print + write
    python3 tools/clone_lane_census.py --print    # print only, no tables
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DATA = ROOT / "scratch" / "data"
DB = DATA / "project.db"

LANE_SCHEMA = """
CREATE TABLE IF NOT EXISTS w_clone_lane (
    tool TEXT PRIMARY KEY,
    command TEXT NOT NULL,
    groups INTEGER NOT NULL,
    groups_with_template INTEGER NOT NULL,
    free_targets INTEGER NOT NULL,
    free_target_bytes INTEGER NOT NULL,
    family_groups INTEGER NOT NULL,
    family_members INTEGER NOT NULL,
    family_bytes INTEGER NOT NULL,
    note TEXT NOT NULL DEFAULT '',
    ts REAL NOT NULL
);
CREATE TABLE IF NOT EXISTS w_clone_family (
    fam TEXT NOT NULL,           -- sha1-ish id from the tool that found it
    tools TEXT NOT NULL,         -- which tools saw this family
    members TEXT NOT NULL,       -- json ["module:unit", ...]
    n_members INTEGER NOT NULL,
    body_bytes INTEGER NOT NULL, -- bytes of ONE reconstruction
    cover_bytes INTEGER NOT NULL,-- bytes all members buy
    in_scope INTEGER NOT NULL,   -- members in this wave's slice
    ts REAL NOT NULL,
    PRIMARY KEY (fam, tools)
);
"""


def q(conn: sqlite3.Connection, sql: str, *a):
    return conn.execute(sql, *a).fetchall()


def _names(raw) -> list[str]:
    """Tool outputs spell members three ways: "m:u", {"module","unit"}, [module, unit]."""
    if isinstance(raw, str):
        raw = json.loads(raw)
    out = []
    for m in raw:
        if isinstance(m, dict):
            if "unit" in m and ":" in str(m["unit"]):
                out.append(m["unit"].split("#", 1)[0])
            else:
                out.append(f"{m['module']}:{m['unit']}")
        elif isinstance(m, (list, tuple)):
            out.append(f"{m[0]}:{m[1]}")
        else:
            out.append(str(m).split("#", 1)[0])
    return out


def slice_of(conn: sqlite3.Connection) -> set[tuple[str, str]]:
    """This wave's population: the queue minus jumptable minus units another wave owns."""
    # The artefact index lives in scratch_index.db; project.db has a same-named table of
    # its own, so attach it explicitly instead of trusting the name.
    try:
        conn.execute("ATTACH DATABASE ? AS si", (str(ROOT / "scratch" / "data" /
                                                    "scratch_index.db"),))
    except sqlite3.Error:
        pass  # already attached on this connection
    owned = set()
    # Same rule as `scratch_index.py --unmatched`: a *source* artefact whose (module, unit)
    # joins the `unit` table. Without the join, artefact rows whose module was never parsed
    # (module='') and rows for units that have since matched both count as "owned" and
    # wrongly exclude ~1,250 units of this wave's population.
    for module, unit in q(conn, "SELECT DISTINCT a.module, a.unit FROM si.scratch_artifact a "
                                "JOIN unit u ON u.module=a.module AND u.name=a.unit "
                                "WHERE a.kind='source' AND u.status!='matched'"):
        owned.add((module, unit))
    out = set()
    for module, unit, blocker in q(conn, "SELECT module, unit, blocker FROM queue"):
        if blocker == "jumptable":
            continue
        if (module, unit) in owned:
            continue
        out.add((module, unit))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--print", dest="print_only", action="store_true")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    if not a.print_only:
        conn.executescript(LANE_SCHEMA)
        conn.execute("DELETE FROM w_clone_lane")
        conn.execute("DELETE FROM w_clone_family")
    ts = time.time()
    inscope = slice_of(conn)
    print(f"slice: {len(inscope)} open units, "
          f"{sum(b for m, u, b in q(conn, 'SELECT module, unit, bytes FROM queue') if (m, u) in inscope):,} B")

    lanes = []

    # ---- dup_harvest: byte-identical .text with a matched donor --------------------------
    # Re-derived from the unit table because dup_harvest prints only a count.
    import hashlib
    import sys
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: E402

    groups: dict[tuple[str, int], list[tuple[str, str, str]]] = {}
    for module, name, status in q(conn, "SELECT module, name, status FROM unit WHERE text_size > 0"):
        p = M.unit_paths(module, name)["retail"]
        if not p.is_file():
            continue
        data = M.section_bytes(p).get(".text", b"")
        if not data:
            continue
        groups.setdefault((hashlib.md5(data).hexdigest(), len(data)), []).append(
            (module, name, status))
    dh_groups = dh_templ = dh_targets = dh_bytes = 0
    dup_fams = []
    for key, members in groups.items():
        donors = [(m, u) for m, u, s in members if s == "matched" and (ROOT / "src" / "GF7E01" /
                  (m if m != "main" else "") / f"{u}.c").is_file()]
        if not donors:
            continue
        tg = [(m, u) for m, u, s in members if s != "matched" and (m, u) in inscope]
        dh_groups += 1
        if tg:
            dh_templ += 1
            dh_targets += len(tg)
            dh_bytes += len(members[0][0]) and len(M.section_bytes(
                M.unit_paths(*tg[0][:2])["retail"]).get(".text", b"")) * len(tg)
            for m, u in tg:
                dup_fams.append((f"dup:{key[0]}", ["dup_harvest"], [f"{m}:{u}"], key[1]))
    lanes.append(("dup_harvest", "python3 tools/dup_harvest.py --check", dh_groups, dh_templ,
                  dh_targets, dh_bytes, 0, 0, 0, "exact .text incl. reloc slots"))

    # ---- clone_index: register-preserving / shape skeletons ------------------------------
    for level in ("regs", "shape"):
        g = q(conn, "SELECT COUNT(*), SUM(template != ''), SUM(n_targets), "
                    "SUM(CASE WHEN template != '' THEN bytes_cover ELSE 0 END) "
                    "FROM clone_group WHERE level=?", (level,))[0]
        f = q(conn, "SELECT COUNT(*), SUM(n_members), SUM(bytes*(n_members-1)) "
                    "FROM clone_group WHERE level=? AND n_matched=0 AND n_members>=2",
              (level,))[0]
        lanes.append((f"clone_index.{level}", "python3 tools/clone_index.py --rebuild --report",
                      g[0] or 0, g[1] or 0, g[2] or 0, g[3] or 0, f[0] or 0, f[1] or 0,
                      f[2] or 0, "template = matched twin with source on disk"))
        if level == "regs":
            for skel, cover, n, tmpl, tg in q(
                    conn, "SELECT skel, bytes_cover, n_members, template, targets FROM "
                          "clone_group WHERE level='regs' AND template != '' ORDER BY bytes_cover DESC"):
                pass

    # ---- clone_scan: families of >=2 open units by masked opcode stream ------------------
    try:
        cs = sqlite3.connect(DATA / "clone_scan.db")
        rows = q(cs, "SELECT shape, open_units, open_bytes, members FROM family "
                     "ORDER BY open_bytes DESC")
    except sqlite3.Error:
        rows = []
    scan_fams = [(f"scan:{s}", ["clone_scan"], _names(m), b) for s, n, b, m in rows]
    lanes.append(("clone_scan", "python3 tools/clone_scan.py --top 30", len(rows), 0,
                  sum(r[1] for r in rows) if rows else 0,
                  sum(r[2] for r in rows) if rows else 0, len(rows),
                  sum(r[1] for r in rows) if rows else 0,
                  sum(r[2] for r in rows) if rows else 0,
                  "open-only: a family has no matched member by construction"))
    # clone_scan globs build/GF7E01/<module>/obj, which does not exist for main: every main
    # unit is skipped and the printed totals exclude 72% of the corpus. Re-run its own
    # grouping with the correct path so the census row is the real figure.
    import clone_scan as CS  # noqa: PLC0415
    fam2: dict[bytes, list] = {}
    for module, name, size, _st in q(conn, "SELECT module, name, text_size, status FROM unit "
                                           "WHERE text_size > 0"):
        obj = (ROOT / "build" / "GF7E01" / "obj" if module == "main"
               else ROOT / "build" / "GF7E01" / module / "obj") / f"{name}.o"
        if not obj.is_file():
            continue
        try:
            fns = CS.functions(obj)
        except Exception:  # noqa: BLE001
            continue
        matched = _st == "matched"
        for _v, fsz, _sym, shp in fns:
            if len(shp) < 8:
                continue
            fam2.setdefault(shp, []).append((module, name, fsz, matched))
    cs2 = []
    for shp, g in fam2.items():
        openu = [x for x in g if not x[3]]
        seen, uniq = set(), []
        for x in openu:
            if (x[0], x[1]) in seen:
                continue
            seen.add((x[0], x[1]))
            uniq.append(x)
        if len(uniq) < 2:
            continue
        cs2.append((f"{len(uniq)}", sum(x[2] for x in uniq)))
    lanes.append(("clone_scan (main included)", "clone_scan.functions with the main object path "
                  "corrected", len(cs2), 0, sum(int(a) for a, _ in cs2),
                  sum(b for _, b in cs2), len(cs2), sum(int(a) for a, _ in cs2),
                  sum(b for _, b in cs2), "the same tool, its own grouping, main not dropped"))

    # ---- fn_scan: identical code in 2+ unmatched units -----------------------------------
    try:
        fs = sqlite3.connect(DATA / "fn_scan.db")
        rows = q(fs, "SELECT hash, body_bytes, class, open_units, open_bytes, members FROM hit")
    except sqlite3.Error:
        rows = []
    free = [r for r in rows if r[2] == "free-body"]
    once = [r for r in rows if r[2] == "write-once"]
    fs_fams = [(f"fn:{r[0]}", ["fn_scan"], _names(r[5]), r[1]) for r in once]
    lanes.append(("fn_scan", "python3 tools/fn_scan.py --top 30", len(rows), len(free),
                  sum(r[3] for r in free), sum(r[4] for r in free), len(once),
                  sum(r[3] for r in once), sum(r[4] for r in once),
                  "free-body = body already written in a matched unit"))

    # ---- shape_families ------------------------------------------------------------------
    sp = ROOT / "scratch" / "work" / "w_clone" / "shape.json"
    sf_fams = []
    if sp.is_file():
        j = json.loads(sp.read_text())
        fams = j.get("families", j) if isinstance(j, dict) else j
        n = 0
        tb = 0
        for f in fams:
            mem = _names(f.get("members", []))
            n += 1
            tb += f.get("bytes", 0) * max(1, len(mem) - 1)
            sf_fams.append((f"shape:{f.get('sha1', f.get('hash', n))}", ["shape_families"],
                            mem, f.get("bytes", 0) // max(1, len(mem))))
        lanes.append(("shape_families", "python3 tools/shape_families.py --min-members 2", n, 0,
                      0, 0, n, sum(len(m) for _, _, m, _ in sf_fams), tb,
                      "register-masked; leverage figure not a free win"))

    # ---- merged families, restricted to this wave's slice --------------------------------
    # Tools disagree on granularity (a fn_scan hit is one *function* inside a unit; a
    # shape_families row is a whole-unit skeleton), so families are kept per tool and merged
    # only when their member sets are identical. The greedy plan below then picks distinct
    # bodies: a unit already covered by a bigger family is not worth a second body.
    merged: dict[frozenset, dict] = {}
    for fam, tools, members, body in scan_fams + fs_fams + sf_fams + dup_fams:
        key = frozenset(members)
        if key in merged:
            merged[key]["tools"] |= set(tools)
            merged[key]["bytes"] = max(merged[key]["bytes"], body)
        else:
            merged[key] = {"tools": set(tools), "bytes": body}
    rows_out = []
    for key, v in merged.items():
        ins = [m for m in key if tuple(m.split(":", 1)) in inscope]
        if not ins:
            continue
        rows_out.append((",".join(sorted(key)), ",".join(sorted(v["tools"])),
                         json.dumps(sorted(ins)), len(ins), v["bytes"],
                         v["bytes"] * len(ins), len(ins)))
    rows_out.sort(key=lambda r: -r[5])
    # one-body-per-family plan: largest cover first, skip a family whose units are all taken
    taken: set[str] = set()
    plan = []
    for r in rows_out:
        units = json.loads(r[2])
        if len(units) < 2:      # one in-slice member: nothing a clone buys
            continue
        if all(u in taken for u in units):
            continue
        taken |= set(units)
        plan.append(r)
    if not a.print_only:
        conn.executescript(LANE_SCHEMA)
        conn.execute("DELETE FROM w_clone_lane")
        conn.execute("DELETE FROM w_clone_family")
    ts = time.time()
    inscope = slice_of(conn)
    print(f"slice: {len(inscope)} open units, "
          f"{sum(b for m, u, b in q(conn, 'SELECT module, unit, bytes FROM queue') if (m, u) in inscope):,} B")

    lanes = []

    # ---- dup_harvest: byte-identical .text with a matched donor --------------------------
    # Re-derived from the unit table because dup_harvest prints only a count.
    import hashlib
    import sys
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: E402

    groups: dict[tuple[str, int], list[tuple[str, str, str]]] = {}
    for module, name, status in q(conn, "SELECT module, name, status FROM unit WHERE text_size > 0"):
        p = M.unit_paths(module, name)["retail"]
        if not p.is_file():
            continue
        data = M.section_bytes(p).get(".text", b"")
        if not data:
            continue
        groups.setdefault((hashlib.md5(data).hexdigest(), len(data)), []).append(
            (module, name, status))
    dh_groups = dh_templ = dh_targets = dh_bytes = 0
    dup_fams = []
    for key, members in groups.items():
        donors = [(m, u) for m, u, s in members if s == "matched" and (ROOT / "src" / "GF7E01" /
                  (m if m != "main" else "") / f"{u}.c").is_file()]
        if not donors:
            continue
        tg = [(m, u) for m, u, s in members if s != "matched" and (m, u) in inscope]
        dh_groups += 1
        if tg:
            dh_templ += 1
            dh_targets += len(tg)
            dh_bytes += len(members[0][0]) and len(M.section_bytes(
                M.unit_paths(*tg[0][:2])["retail"]).get(".text", b"")) * len(tg)
            for m, u in tg:
                dup_fams.append((f"dup:{key[0]}", ["dup_harvest"], [f"{m}:{u}"], key[1]))
    lanes.append(("dup_harvest", "python3 tools/dup_harvest.py --check", dh_groups, dh_templ,
                  dh_targets, dh_bytes, 0, 0, 0, "exact .text incl. reloc slots"))

    # ---- clone_index: register-preserving / shape skeletons ------------------------------
    for level in ("regs", "shape"):
        g = q(conn, "SELECT COUNT(*), SUM(template != ''), SUM(n_targets), "
                    "SUM(CASE WHEN template != '' THEN bytes_cover ELSE 0 END) "
                    "FROM clone_group WHERE level=?", (level,))[0]
        f = q(conn, "SELECT COUNT(*), SUM(n_members), SUM(bytes*(n_members-1)) "
                    "FROM clone_group WHERE level=? AND n_matched=0 AND n_members>=2",
              (level,))[0]
        lanes.append((f"clone_index.{level}", "python3 tools/clone_index.py --rebuild --report",
                      g[0] or 0, g[1] or 0, g[2] or 0, g[3] or 0, f[0] or 0, f[1] or 0,
                      f[2] or 0, "template = matched twin with source on disk"))
        if level == "regs":
            for skel, cover, n, tmpl, tg in q(
                    conn, "SELECT skel, bytes_cover, n_members, template, targets FROM "
                          "clone_group WHERE level='regs' AND template != '' ORDER BY bytes_cover DESC"):
                pass

    # ---- clone_scan: families of >=2 open units by masked opcode stream ------------------
    try:
        cs = sqlite3.connect(DATA / "clone_scan.db")
        rows = q(cs, "SELECT shape, open_units, open_bytes, members FROM family "
                     "ORDER BY open_bytes DESC")
    except sqlite3.Error:
        rows = []
    scan_fams = [(f"scan:{s}", ["clone_scan"], _names(m), b) for s, n, b, m in rows]
    lanes.append(("clone_scan", "python3 tools/clone_scan.py --top 30", len(rows), 0,
                  sum(r[1] for r in rows) if rows else 0,
                  sum(r[2] for r in rows) if rows else 0, len(rows),
                  sum(r[1] for r in rows) if rows else 0,
                  sum(r[2] for r in rows) if rows else 0,
                  "open-only: a family has no matched member by construction"))
    # clone_scan globs build/GF7E01/<module>/obj, which does not exist for main: every main
    # unit is skipped and the printed totals exclude 72% of the corpus. Re-run its own
    # grouping with the correct path so the census row is the real figure.
    import clone_scan as CS  # noqa: PLC0415
    fam2: dict[bytes, list] = {}
    for module, name, size, _st in q(conn, "SELECT module, name, text_size, status FROM unit "
                                           "WHERE text_size > 0"):
        obj = (ROOT / "build" / "GF7E01" / "obj" if module == "main"
               else ROOT / "build" / "GF7E01" / module / "obj") / f"{name}.o"
        if not obj.is_file():
            continue
        try:
            fns = CS.functions(obj)
        except Exception:  # noqa: BLE001
            continue
        matched = _st == "matched"
        for _v, fsz, _sym, shp in fns:
            if len(shp) < 8:
                continue
            fam2.setdefault(shp, []).append((module, name, fsz, matched))
    cs2 = []
    for shp, g in fam2.items():
        openu = [x for x in g if not x[3]]
        seen, uniq = set(), []
        for x in openu:
            if (x[0], x[1]) in seen:
                continue
            seen.add((x[0], x[1]))
            uniq.append(x)
        if len(uniq) < 2:
            continue
        cs2.append((f"{len(uniq)}", sum(x[2] for x in uniq)))
    lanes.append(("clone_scan (main included)", "clone_scan.functions with the main object path "
                  "corrected", len(cs2), 0, sum(int(a) for a, _ in cs2),
                  sum(b for _, b in cs2), len(cs2), sum(int(a) for a, _ in cs2),
                  sum(b for _, b in cs2), "the same tool, its own grouping, main not dropped"))

    # ---- fn_scan: identical code in 2+ unmatched units -----------------------------------
    try:
        fs = sqlite3.connect(DATA / "fn_scan.db")
        rows = q(fs, "SELECT hash, body_bytes, class, open_units, open_bytes, members FROM hit")
    except sqlite3.Error:
        rows = []
    free = [r for r in rows if r[2] == "free-body"]
    once = [r for r in rows if r[2] == "write-once"]
    fs_fams = [(f"fn:{r[0]}", ["fn_scan"], _names(r[5]), r[1]) for r in once]
    lanes.append(("fn_scan", "python3 tools/fn_scan.py --top 30", len(rows), len(free),
                  sum(r[3] for r in free), sum(r[4] for r in free), len(once),
                  sum(r[3] for r in once), sum(r[4] for r in once),
                  "free-body = body already written in a matched unit"))

    # ---- shape_families ------------------------------------------------------------------
    sp = ROOT / "scratch" / "work" / "w_clone" / "shape.json"
    sf_fams = []
    if sp.is_file():
        j = json.loads(sp.read_text())
        fams = j.get("families", j) if isinstance(j, dict) else j
        n = 0
        tb = 0
        for f in fams:
            mem = _names(f.get("members", []))
            n += 1
            tb += f.get("bytes", 0) * max(1, len(mem) - 1)
            sf_fams.append((f"shape:{f.get('sha1', f.get('hash', n))}", ["shape_families"],
                            mem, f.get("bytes", 0) // max(1, len(mem))))
        lanes.append(("shape_families", "python3 tools/shape_families.py --min-members 2", n, 0,
                      0, 0, n, sum(len(m) for _, _, m, _ in sf_fams), tb,
                      "register-masked; leverage figure not a free win"))

    # ---- merged families, restricted to this wave's slice --------------------------------
    merged: dict[frozenset, dict] = {}
    for fam, tools, members, body in scan_fams + fs_fams + sf_fams + dup_fams:
        key = frozenset(members)
        if key in merged:
            merged[key]["tools"] |= set(tools)
            merged[key]["bytes"] = max(merged[key]["bytes"], body)
        else:
            merged[key] = {"tools": set(tools), "bytes": body}
    rows_out = []
    for key, v in merged.items():
        ins = [m for m in key if tuple(m.split(":", 1)) in inscope]
        if not ins:
            continue
        rows_out.append((",".join(sorted(key)), ",".join(sorted(v["tools"])),
                         json.dumps(sorted(ins)), len(ins), v["bytes"],
                         v["bytes"] * len(ins), len(ins)))
    rows_out.sort(key=lambda r: -r[5])
    if not a.print_only:
        for r in lanes:
            conn.execute("INSERT OR REPLACE INTO w_clone_lane VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                         (*r, ts))
        for r in rows_out:
            conn.execute("INSERT OR REPLACE INTO w_clone_family VALUES (?,?,?,?,?,?,?,?)",
                         (r[0], r[1], r[2], r[3], r[4], r[5], r[6], ts))
        conn.commit()

    print(f"{'tool':26} {'groups':>6} {'tmpl':>6} {'free':>5} {'free B':>8} "
          f"{'fams':>5} {'fammem':>6} {'fam B':>8}")
    for r in lanes:
        print(f"{r[0]:26} {r[2]:>6} {r[3]:>6} {r[4]:>5} {r[5]:>8,} "
              f"{r[6]:>5} {r[7]:>6} {r[8]:>8,}")
    # The same plan over the whole backlog (jumptable excluded, ownership NOT excluded) is
    # the figure a wave should plan on if it is allowed to re-open units another wave has an
    # attempt for; both are printed because the difference is 96% of the lane.
    whole = set()
    for module, unit, blocker in q(conn, "SELECT module, unit, blocker FROM queue"):
        if blocker != "jumptable":
            whole.add((module, unit))
    w_rows = [r for r in merged.items()]
    w_cover = w_members = 0
    for key, v in merged.items():
        ins = [m for m in key if tuple(m.split(":", 1)) in whole]
        if len(ins) >= 2:
            w_cover += v["bytes"] * len(ins)
            w_members += len(ins)
    print(f"whole backlog (jumptable excluded, ownership ignored): "
          f"{w_members} unit-memberships, {w_cover:,} B cover")
    print(f"\nfamily bodies in slice: {len(rows_out)}, "
          f"{sum(r[3] for r in rows_out)} unit-memberships, "
          f"{sum(r[5] for r in rows_out):,} B cover")
    print(f"one-body plan: {len(plan)} bodies, {len(taken)} distinct units, "
          f"{sum(r[5] for r in plan):,} B")
    for r in plan[:60]:
        print(f"  {r[5]:>7,} B  x{r[3]}  {r[4]:>5} B body  [{r[1]}]  {r[2]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
