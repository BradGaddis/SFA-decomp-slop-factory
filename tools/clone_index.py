#!/usr/bin/env python3
"""Project-wide clone index: one normalised instruction stream per unit, grouped.

`tools/sib_census.py` looks for clones *inside* one reconstructed translation unit and
`tools/twin_harvest.py` for `.text` that is byte-identical once relocation slots are zeroed.
Neither crosses module boundaries with a loose mask, which is where the repeated library code
lives: mbg0/mbg1/mbg2 are one library linked three times, m4/m8/m9 and the mb0x/mb1x pairs are
the same pattern. A unit that is already matched in one module is a *template* for its twin in
another whose retail `.text` differs only in resolved addresses, pool offsets and branch
displacements.

The skeleton is `sib_census.normalise` (immediates, branch displacements and symbol names
masked; opcodes and register numbers kept), so this index is a strict superset of the exact
twin relation and a strict subset of "same instruction count". Registers stay on purpose: the
allocator is deterministic for the same written routine, so a body that agrees on register
homes as well as on shape is evidence of one source, not coincidence.

    python3 tools/clone_index.py --rebuild
    python3 tools/clone_index.py --report
    python3 tools/clone_index.py --group <id>

Tables in scratch/data/project.db:
    clone_group   one row per skeleton with >=2 units in different places
    clone_member  one row per (group, module, unit): status, bytes, source
    clone_census  headline numbers, so the report never re-derives them
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import sys
import time
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sib_census as S  # noqa: E402  (one definition of normalisation in the project)

DB = ROOT / "scratch" / "data" / "project.db"
SRC = ROOT / "src" / "GF7E01"

SCHEMA = """
CREATE TABLE IF NOT EXISTS clone_group (
    level TEXT NOT NULL,            -- 'regs' (registers kept) or 'shape' (registers masked)
    skel TEXT NOT NULL,             -- sha1 of the normalised stream
    instrs INTEGER NOT NULL,
    bytes INTEGER NOT NULL,         -- one copy, text_size of the first member
    n_members INTEGER NOT NULL,
    n_modules INTEGER NOT NULL,
    n_matched INTEGER NOT NULL,
    n_targets INTEGER NOT NULL,     -- unmatched members with a matched template in the group
    modules TEXT NOT NULL,
    template TEXT NOT NULL,         -- best matched member, "module:unit"
    targets TEXT NOT NULL,          -- json list of "module:unit"
    bytes_cover INTEGER NOT NULL,   -- target bytes a template could buy
    verdict TEXT NOT NULL,          -- how far the best target was proven
    PRIMARY KEY (level, skel)
);
CREATE TABLE IF NOT EXISTS clone_member (
    level TEXT NOT NULL,
    skel TEXT NOT NULL,
    module TEXT NOT NULL,
    unit TEXT NOT NULL,
    status TEXT NOT NULL,
    text_size INTEGER NOT NULL,
    src TEXT NOT NULL,
    compiler TEXT NOT NULL,
    flags TEXT NOT NULL,
    pct REAL NOT NULL DEFAULT 0,
    note TEXT NOT NULL DEFAULT '',
    PRIMARY KEY (level, skel, module, unit)
);
CREATE TABLE IF NOT EXISTS clone_try (
    ts REAL NOT NULL,
    module TEXT NOT NULL,
    unit TEXT NOT NULL,
    template TEXT NOT NULL,
    src TEXT NOT NULL,
    compiler TEXT NOT NULL,
    flags TEXT NOT NULL,
    pct REAL NOT NULL DEFAULT 0,
    ok INTEGER NOT NULL DEFAULT 0,
    reloc_equal INTEGER NOT NULL DEFAULT 0,
    extra TEXT NOT NULL DEFAULT '',
    first_diff INTEGER NOT NULL DEFAULT -1,
    residual TEXT NOT NULL DEFAULT '',
    PRIMARY KEY (module, unit, template, compiler)
);
CREATE TABLE IF NOT EXISTS clone_census (
    key TEXT PRIMARY KEY, value TEXT NOT NULL, ts REAL NOT NULL
);
"""


def src_of(module: str, unit: str) -> str:
    d = SRC if module == "main" else SRC / module
    for ext in (".c", ".cp"):
        p = d / f"{unit}{ext}"
        if p.is_file():
            return str(p)
    return ""


def load_conf(name: str) -> dict:
    p = ROOT / "config" / "GF7E01" / name
    try:
        return json.loads(p.read_text())
    except Exception:  # noqa: BLE001 - a missing conf is an empty conf
        return {}


def unit_recipe(module: str, unit: str, mw: dict, flags_c: dict, hints: dict) -> tuple[str, list[str]]:
    """The recipe the build would use for this unit, from the same config files install reads."""
    def key(d):
        return d.get(f"{module}:{unit}") or (d.get(unit) if module == "main" else None)

    hint = hints.get(unit) or hints.get(f"{module}:{unit}") or {}
    comp = key(mw) or hint.get("compiler") or "GC/2.6"
    flags = key(flags_c) or (json.loads(hint["flags"]) if hint.get("flags") else ["-O4,p"])
    return comp, list(flags)


REG = re.compile(r"\b(r|f|vs|v|cr|qr|gqr)\d+\b")


def shape_of(body: str) -> str:
    """Loose level: mask the register numbers too, keeping only the instruction shape.

    This is not trusted as evidence of one source - the allocator's choice is part of the
    evidence - but it measures the size of the lane if register homes were allowed to differ,
    which is the only way to say the conservative level is not leaving something behind.
    """
    return REG.sub(lambda m: m.group(1), body)


def rebuild() -> dict:
    conn = sqlite3.connect(DB)
    # clone_group/clone_member are derived: rebuilt from the split objects every run.
    for t in ("clone_group", "clone_member"):
        conn.execute(f"DROP TABLE IF EXISTS {t}")
    conn.executescript(SCHEMA)
    conn.execute("DELETE FROM clone_census")
    rows = conn.execute("SELECT module, name, status, text_size, match_pct FROM unit "
                        "WHERE text_size > 0").fetchall()
    meta = {(m, n): (s, t, p) for m, n, s, t, p in rows}
    dis = S.disassemble_all()
    mw = load_conf("unit_mw.json")
    flags_c = load_conf("unit_flags.json")
    try:
        hints = {r[0]: {"compiler": r[1], "flags": r[2]}
                 for r in conn.execute("SELECT unit, compiler, flags FROM hint")}
    except sqlite3.Error:
        hints = {}
    recipes = {k: unit_recipe(k[0], k[1], mw, flags_c, hints) for k in meta}

    census: dict[str, object] = {}
    for level in ("regs", "shape"):
        # Unit -> stream at this level. Empty bodies (rodata/data-only units) never group.
        streams: dict[str, list[tuple[str, str]]] = defaultdict(list)
        instrs: dict[str, int] = {}
        for (module, unit), insns in dis.items():
            if not insns or (module, unit) not in meta:
                continue
            body, n = S.skeleton(insns)
            if level == "shape":
                body = shape_of(body)
            skel = hashlib.sha1(body.encode()).hexdigest()
            streams[skel].append((module, unit))
            instrs[skel] = n
        groups = tot_members = tot_matched = tot_targets = tot_cover = 0
        for skel, members in streams.items():
            if len(members) < 2:
                continue
            groups += 1
            recs = [(m, u, meta[(m, u)][0], meta[(m, u)][1], meta[(m, u)][2])
                    for m, u in members]
            n_mod = len({m for m, *_ in recs})
            matched = [r for r in recs if r[2] == "matched"]
            # A template must be matched *and* have the source on disk: without the source
            # there is nothing to copy and the group is not actionable yet.
            templ = sorted((r for r in matched if src_of(r[0], r[1])), key=lambda r: -r[3])
            targets = [r for r in recs if r[2] != "matched"] if templ else []
            conn.execute(
                "INSERT INTO clone_group (level,skel,instrs,bytes,n_members,n_modules,"
                "n_matched,n_targets,modules,template,targets,bytes_cover,verdict) "
                "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                (level, skel, instrs[skel], max(r[3] for r in recs), len(recs), n_mod,
                 len(matched), len(targets), json.dumps(sorted({r[0] for r in recs})),
                 f"{templ[0][0]}:{templ[0][1]}" if templ else "",
                 json.dumps([f"{r[0]}:{r[1]}" for r in targets]),
                 sum(r[3] for r in targets), "census"))
            for module, unit, status, size, pct in recs:
                comp, flags = recipes[(module, unit)]
                conn.execute("INSERT INTO clone_member (level,skel,module,unit,status,"
                             "text_size,src,compiler,flags,pct) VALUES (?,?,?,?,?,?,?,?,?,?)",
                             (level, skel, module, unit, status, size, src_of(module, unit),
                              comp, json.dumps(flags), pct))
            tot_members += len(recs)
            tot_matched += len(matched)
            tot_targets += len(targets)
            tot_cover += sum(r[3] for r in targets)

        def scalar(sql: str, *a) -> object:
            return conn.execute(sql, (level, *a)).fetchone()[0]

        census.update({
            f"{level}.groups": groups,
            f"{level}.groups_multimodule": scalar(
                "SELECT COUNT(*) FROM clone_group WHERE level=? AND n_modules>1"),
            f"{level}.members": tot_members,
            f"{level}.matched_members": tot_matched,
            f"{level}.groups_templated": scalar(
                "SELECT COUNT(*) FROM clone_group WHERE level=? AND template != ''"),
            f"{level}.groups_templated_multi": scalar(
                "SELECT COUNT(*) FROM clone_group WHERE level=? AND template != '' "
                "AND n_modules>1"),
            f"{level}.targets": tot_targets,
            f"{level}.targets_multimodule": scalar(
                "SELECT COUNT(*) FROM clone_member cm JOIN clone_group cg USING (level, skel) "
                "WHERE cm.level=? AND cg.template != '' AND cg.n_modules > 1 "
                "AND cm.status != 'matched'"),
            f"{level}.target_bytes": tot_cover,
            f"{level}.target_bytes_multimodule": scalar(
                "SELECT COALESCE(SUM(cm.text_size),0) FROM clone_member cm "
                "JOIN clone_group cg USING (level, skel) WHERE cm.level=? AND cg.template != '' "
                "AND cg.n_modules > 1 AND cm.status != 'matched'"),
            f"{level}.target_modules": json.dumps(sorted({r[0] for r in conn.execute(
                "SELECT DISTINCT cm.module FROM clone_member cm JOIN clone_group cg "
                "USING (level, skel) WHERE cm.level=? AND cg.template != '' "
                "AND cm.status != 'matched'", (level,))})),
            # No template at all: the group is a *family*. Writing one member buys the rest,
            # which is the leverage figure rather than a free win.
            f"{level}.family_groups": scalar(
                "SELECT COUNT(*) FROM clone_group WHERE level=? AND n_matched=0 "
                "AND n_members>=2"),
            f"{level}.family_members": scalar(
                "SELECT COALESCE(SUM(n_members),0) FROM clone_group WHERE level=? "
                "AND n_matched=0 AND n_members>=2"),
            f"{level}.family_bytes_cover": scalar(
                "SELECT COALESCE(SUM(bytes*(n_members-1)),0) FROM clone_group WHERE level=? "
                "AND n_matched=0 AND n_members>=2"),
        })
        del tot_members, tot_matched, tot_targets, tot_cover
    ts = time.time()
    for k, v in census.items():
        conn.execute("INSERT OR REPLACE INTO clone_census VALUES (?,?,?)", (k, str(v), ts))
    conn.commit()
    return census


def report(level: str = "regs") -> dict:
    conn = sqlite3.connect(DB)
    q = lambda s, *a: conn.execute(s, a).fetchall()  # noqa: E731
    out = {k: v for k, v in q("SELECT key, value FROM clone_census ORDER BY key")}
    out["by_module"] = {
        module: {"units": units, "bytes": byts} for module, units, byts in q(
            "SELECT cm.module, COUNT(*), SUM(cm.text_size) FROM clone_member cm "
            "JOIN clone_group cg USING (level, skel) WHERE cm.level=? AND cg.template != '' "
            "AND cm.status != 'matched' GROUP BY cm.module ORDER BY 3 DESC", level)}
    out["top_groups"] = [
        {"skel": s, "bytes": b, "members": n, "modules": json.loads(m), "template": t,
         "targets": json.loads(tg), "cover": c}
        for s, b, n, m, t, tg, c in q(
            "SELECT skel, bytes, n_members, modules, template, targets, bytes_cover "
            "FROM clone_group WHERE level=? AND template != '' ORDER BY bytes_cover DESC "
            "LIMIT 30", level)]
    out["tried"] = [
        dict(zip(("unit", "template", "pct", "ok", "residual"), r)) for r in q(
            "SELECT module || ':' || unit, template, pct, ok, residual FROM clone_try "
            "ORDER BY ok DESC, pct DESC")]
    return out


def group(skel_prefix: str, level: str = "regs") -> list[dict]:
    conn = sqlite3.connect(DB)
    skels = [r[0] for r in conn.execute(
        "SELECT skel FROM clone_group WHERE level=? AND skel LIKE ?",
        (level, skel_prefix + "%"))]
    return [{"skel": s,
             "members": [dict(zip(("module", "unit", "status", "bytes", "src", "compiler",
                                   "flags", "pct"), r)) for r in conn.execute(
                 "SELECT module, unit, status, text_size, src, compiler, flags, pct "
                 "FROM clone_member WHERE level=? AND skel=? ORDER BY module, unit",
                 (level, s))]}
            for s in skels]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--rebuild", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--group", default="")
    ap.add_argument("--level", default="regs", choices=("regs", "shape"))
    a = ap.parse_args(argv)
    if a.rebuild:
        print(json.dumps(rebuild(), indent=1))
    elif a.group:
        print(json.dumps(group(a.group, a.level), indent=1))
    else:
        print(json.dumps(report(a.level), indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
