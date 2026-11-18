#!/usr/bin/env python3
"""Audit whether the candidate factory can REACH the tools this project owns.

WHY THIS EXISTS
---------------
Tools accumulated faster than the producers that call them. Measured 2026-11-15: 12 of the
85 registered post fixers had never appeared in a single `candidate.post` value, and 10 more
fixer scripts on disk (the w_* files that take `<candidate.o> <retail.o>`) were not registered
at all - so no chain, no plan and no lane could even name them. A fixer that cannot be named
is a tool the factory does not have, however many bytes of Python it is.

This is the map, not the work. It answers, per tool: is it registered, is it reachable (in
the canonical chain, the close tier, or named by `post_plan`), has it ever been used, and how
many open units sit in the population it addresses. Rows land in `factory_toolaudit` so the
answer survives the next wave instead of living in a report.

    python3 tools/audit_factory_toolbox.py            # refresh the table + summary
    python3 tools/audit_factory_toolbox.py --json     # the rows, to stdout only
    python3 tools/audit_factory_toolbox.py --self-test

Exit code 0 always (this is a census); `--strict` exits non-zero when a registered fixer is
unreachable, so it can be a gate once the known gaps are closed.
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
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

PIPELINE = ("tools/cand_search.py", "tools/candidate_factory.py", "tools/factory_loop.py",
            "tools/smart_repair.py", "tools/chain_variant_sweep.py")

# The population each tool exists to close. Every predicate is over `best_candidate` joined
# to `unit` and restricted to open, non-asm bodies - the same pool the producers select from.
OPEN = ("u.status<>'matched' AND COALESCE(b.installable,0)=0 AND b.asm_block=0")
POPULATIONS = {
    "last-mile text (size+multiset equal)":
        f"SELECT COUNT(*) FROM best_candidate b JOIN unit u ON u.module=b.module "
        f"AND u.name=b.name WHERE {OPEN} AND b.size_equal=1 AND b.multiset_equal=1",
    "size equal, multiset differs":
        f"SELECT COUNT(*) FROM best_candidate b JOIN unit u ON u.module=b.module "
        f"AND u.name=b.name WHERE {OPEN} AND b.size_equal=1 AND b.multiset_equal=0",
    "text-exact but refused (seq>=99.5)":
        f"SELECT COUNT(*) FROM best_candidate b JOIN unit u ON u.module=b.module "
        f"AND u.name=b.name WHERE {OPEN} AND b.seq_exact>=99.5",
    "near text (seq 95-99.5)":
        f"SELECT COUNT(*) FROM best_candidate b JOIN unit u ON u.module=b.module "
        f"AND u.name=b.name WHERE {OPEN} AND b.seq_exact>=95 AND b.seq_exact<99.5",
    "all open non-asm bodies":
        f"SELECT COUNT(*) FROM best_candidate b JOIN unit u ON u.module=b.module "
        f"AND u.name=b.name WHERE {OPEN}",
}
# Tools whose whole reason for existing is one of those populations.
HEADROOM = {
    "word_copy_adopt": "last-mile text (size+multiset equal)",
    "bclr_fold": "last-mile text (size+multiset equal)",
    "dead_imm_adopt": "last-mile text (size+multiset equal)",
    "zero_copy_mr": "last-mile text (size+multiset equal)",
    "sched_equiv_fix": "last-mile text (size+multiset equal)",
    "jt5_disp_hoist": "last-mile text (size+multiset equal)",
    "insdel_to_fixpoint": "size equal, multiset differs",
    "reloc_adopt_equal": "text-exact but refused (seq>=99.5)",
    "sym_bind_fix": "text-exact but refused (seq>=99.5)",
    "main6_relign": "text-exact but refused (seq>=99.5)",
    "main6_strip_extra": "text-exact but refused (seq>=99.5)",
    "data_extern": "text-exact but refused (seq>=99.5)",
    "drop_data": "text-exact but refused (seq>=99.5)",
    "rename_post_alias": "text-exact but refused (seq>=99.5)",
    "s10y_sda": "text-exact but refused (seq>=99.5)",
    "prologue_move": "near text (seq 95-99.5)",
    "dead_arg_pair": "near text (seq 95-99.5)",
    "addr_unfuse": "near text (seq 95-99.5)",
    "addr_form_mixed": "near text (seq 95-99.5)",
    "bclr_fold_": "near text (seq 95-99.5)",
}

DDL = """
CREATE TABLE IF NOT EXISTS factory_toolaudit (
    name       TEXT PRIMARY KEY,
    kind       TEXT NOT NULL DEFAULT '',   -- post-fixer | source-tool
    registered INTEGER NOT NULL DEFAULT 0, -- in protofast.FIXERS
    in_canonical INTEGER NOT NULL DEFAULT 0,
    in_close_tier INTEGER NOT NULL DEFAULT 0,
    planned    INTEGER NOT NULL DEFAULT 0, -- post_plan can emit it
    used_rows  INTEGER NOT NULL DEFAULT 0, -- candidate rows whose `post` names it
    wired_refs INTEGER NOT NULL DEFAULT 0, -- references in the producer pipeline
    headroom   INTEGER,
    headroom_what TEXT NOT NULL DEFAULT '',
    verdict    TEXT NOT NULL DEFAULT '',
    note       TEXT NOT NULL DEFAULT '',
    ts         REAL NOT NULL DEFAULT 0
);
"""


def _fixers():
    from handlers import protofast as P  # noqa: PLC0415
    return P


def _post_usage(con) -> dict:
    """How many `candidate` rows name each fixer, counted from the recorded post command."""
    out: dict[str, int] = {}
    rows = con.execute("SELECT post, COUNT(*) FROM candidate WHERE post IS NOT NULL "
                       "AND post<>'' GROUP BY post").fetchall()
    for post, n in rows:
        if post.strip() == "all":
            out["all"] = out.get("all", 0) + int(n)
            continue
        for name in set(re.findall(r"--name\s+(\S+)", post)):
            out[name] = out.get(name, 0) + int(n)
    return out


def _pipeline_sources() -> dict:
    src = {}
    for rel in PIPELINE:
        p = ROOT / rel
        try:
            src[rel] = p.read_text(errors="replace")
        except OSError:
            src[rel] = ""
    return src


# Scripts that follow the `<candidate.o> <retail.o>` signature but do NOT edit the object:
# they are PROOF, not fixers, and calling them unfit for a chain would be a false gap.
PROOF_TOOLS = frozenset({"w_asm_proof"})


def _fixer_scripts() -> dict:
    """The w_*.py scripts that follow the fixer contract (`<candidate.o> <retail.o>`)."""
    pat = re.compile(r"<\s*(?:candidate|src)[^>]*\.o\s*>\s*<\s*retail[^>]*\.o\s*>", re.I)
    out = {}
    for p in sorted((ROOT / "tools").glob("w_*.py")):
        try:
            text = p.read_text(errors="replace")
        except OSError:
            continue
        if pat.search(text):
            out[p.name] = text.splitlines()[1][:120] if len(text.splitlines()) > 1 else ""
    return out


def audit() -> list[dict]:
    from handlers import protofast as P  # noqa: PLC0415
    con = sqlite3.connect(f"file:{ROOT/'scratch'/'data'/'project.db'}?mode=ro", uri=True)
    try:
        usage = _post_usage(con)
        pops = {}
        for name, sql in POPULATIONS.items():
            try:
                pops[name] = int(con.execute(sql).fetchone()[0] or 0)
            except sqlite3.Error:
                pops[name] = None
    finally:
        con.close()
    sources = _pipeline_sources()
    scripts = _fixer_scripts()
    plan_src = (ROOT / "tools" / "mcp" / "handlers" / "protofast.py").read_text(errors="replace")
    # `post_plan`'s class map is the only place a plan names fixers; a name that appears
    # exactly once in protofast.py is only its FIXERS definition.
    plan_zone = plan_src[plan_src.index("def post_plan"):] if "def post_plan" in plan_src else ""

    canon = list(P.CANONICAL_ORDER)
    close = list(getattr(P, "CLOSE_TIER", []) or [])
    registered = set(P.FIXERS)
    script_to_name = {v[0]: k for k, v in P.FIXERS.items()}

    rows: list[dict] = []
    for name in sorted(registered):
        script = P.FIXERS[name][0]
        in_canon = name in canon
        in_close = name in close
        planned = plan_zone.count(f'"{name}"') > 0
        used = int(usage.get(name, 0))
        refs = sum(text.count(name) for text in sources.values())
        if used:
            verdict = "used"
        elif in_canon or in_close or planned:
            verdict = "reachable-but-unused"
        else:
            verdict = "unreachable"
        rows.append({
            "name": name, "kind": "post-fixer", "registered": 1,
            "in_canonical": int(in_canon), "in_close_tier": int(in_close),
            "planned": int(planned), "used_rows": used, "wired_refs": refs,
            "headroom": pops.get(HEADROOM.get(name, ""), None),
            "headroom_what": HEADROOM.get(name, ""),
            "verdict": verdict,
            "note": f"script {script}" if script in scripts else f"script {script} (not in contract scan)",
        })
    for script, doc in scripts.items():
        if script in script_to_name:
            continue
        if Path(script).stem in PROOF_TOOLS:
            rows.append({
                "name": script[:-3], "kind": "proof", "registered": 0,
                "in_canonical": 0, "in_close_tier": 0, "planned": 0,
                "used_rows": 0, "wired_refs": 0, "headroom": None, "headroom_what": "",
                "verdict": "proof-tool",
                "note": "verifier, not a fixer: it writes no object"})
            continue
        rows.append({
            "name": script[:-3], "kind": "post-fixer", "registered": 0,
            "in_canonical": 0, "in_close_tier": 0, "planned": 0,
            "used_rows": 0, "wired_refs": 0, "headroom": None, "headroom_what": "",
            "verdict": "unregistered", "note": doc,
        })
    for row in rows:
        row["ts"] = time.time()
    return rows


def store(rows: list[dict]) -> None:
    con = sqlite3.connect(str(ROOT / "scratch" / "data" / "project.db"), timeout=120)
    try:
        con.executescript(DDL)
        con.executemany(
            "INSERT OR REPLACE INTO factory_toolaudit(name, kind, registered, in_canonical, "
            "in_close_tier, planned, used_rows, wired_refs, headroom, headroom_what, "
            "verdict, note, ts) VALUES "
            "(:name,:kind,:registered,:in_canonical,:in_close_tier,:planned,:used_rows,"
            ":wired_refs,:headroom,:headroom_what,:verdict,:note,:ts)", rows)
        con.commit()
    finally:
        con.close()


def summary(rows: list[dict]) -> dict:
    by = {}
    for r in rows:
        by[r["verdict"]] = by.get(r["verdict"], 0) + 1
    reachable_headroom = sum(int(r["headroom"] or 0) for r in rows
                             if r["verdict"] != "used")
    return {"tools": len(rows), "by_verdict": by,
            "unreachable": sorted(r["name"] for r in rows if r["verdict"] == "unreachable"),
            "unregistered": sorted(r["name"] for r in rows if r["verdict"] == "unregistered"),
            "headroom_sum_units": reachable_headroom}


def _self_test() -> int:
    rows = audit()
    checks = [
        ("rows", len(rows) > 50),
        ("fixers registered", any(r["name"] == "link_alias" and r["registered"] for r in rows)),
        ("close tier seen", any(r["name"] == "word_copy_adopt" and r["in_close_tier"]
                                for r in rows)),
        ("verdicts populated", all(r["verdict"] for r in rows)),
    ]
    ok = all(c for _, c in checks)
    print(json.dumps({"self_test": "audit_factory_toolbox", "ok": ok,
                      "checks": [{"check": n, "ok": c} for n, c in checks],
                      "summary": summary(rows)[:1] if False else summary(rows)["by_verdict"]}))
    return 0 if ok else 1


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--json", action="store_true", help="print rows, do not write the table")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--strict", action="store_true",
                    help="exit non-zero when a REGISTERED fixer is unreachable")
    a = ap.parse_args(argv)
    if a.self_test:
        return _self_test()
    rows = audit()
    if a.json:
        print(json.dumps({"rows": rows, "summary": summary(rows)}, indent=1, default=str))
        return 0
    store(rows)
    print(json.dumps(summary(rows), indent=1))
    if a.strict:
        bad = [r["name"] for r in rows if r["verdict"] == "unreachable"]
        return 1 if bad else 0
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
