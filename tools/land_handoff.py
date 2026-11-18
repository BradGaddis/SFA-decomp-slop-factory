#!/usr/bin/env python3
"""Gated lander (D2): the supervisor-owned path from installable_handoff to the tree.

WHY
---
The factory never drives the build (d13): it only writes `installable_handoff`
rows.  This tool is the single place that reads that queue, writes a manifest,
and calls `install_units.py` (check by default, --apply to land).  One landing
at a time, gated, with rollback handled by install_units itself.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
GF7E01 = "GF7E01"


def fixers_in(cmd: str) -> tuple[str, ...]:
    """The ordered fixer names a chain runs (`--name X` or a `tools/w_X.py` path)."""
    names = re.findall(r"--name[ =](\w+)", cmd or "")
    if not names:
        names = re.findall(r"tools/w_(\w+?)(?:_fix)?\.py", cmd or "")
    return tuple(names)


def pick_chain(chains: list[tuple[str, str, str, str]], sha1: str,
               registered: str) -> tuple[str, str]:
    """(chain to carry, why nothing travels) for one body.

    A chain is body-specific: `addr_form_mixed --allow-reorder` measured on one body says
    nothing about another, and applying the wrong chain produces an object no measurement ever
    scored.  `candidate.sha1` is the SHA-1 of the *source*, so it is the body identity that
    survives a re-measurement into another directory (`live_proof_6/.../e81c9bb868cb.c` and
    `live_proof_7/.../e81c9bb868cb.c` are the same bytes).

    The tree already carries a recipe for most units (`unit_post.json`), and a body that
    measured installable with an empty `post` was produced BY that recipe.  A manifest `post`
    REPLACES the registered one (`install_units.stage`), so carrying a chain there would
    silently drop whatever the registered recipe did.  Therefore:

      * no registered entry -> carry the measured chain (the close-tier case);
      * registered entry, same fixer sequence -> carry nothing, the tree already builds it;
      * registered entry, different sequence -> carry nothing and SAY SO, so an operator can
        merge instead of a manifest silently replacing a registered step.
    """
    found = [c for c in (chains or []) if c[0] == sha1]
    if not found:
        return "", ""
    measured = found[-1][3]
    if not registered:
        return measured, ""
    if fixers_in(registered) == fixers_in(measured):
        return "", ""
    return "", (f"registered chain {fixers_in(registered)} differs from the measured one "
                f"{fixers_in(measured)}; merge by hand, nothing carried")


def _con() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=30)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=30000")
    return con


SELFTEST_CHAIN = "$python tools/post_step.py --object build/GF7E01/src/x.o --name surplus_section -- $python tools/surplus_section.py build/GF7E01/src/x.o build/GF7E01/obj/x.o"
SELFTEST_REG = "$python tools/post_step.py --object build/GF7E01/src/x.o --name link_alias -- $python tools/link_alias.py build/GF7E01/src/x.o build/GF7E01/obj/x.o"


def self_test() -> int:
    """The three decisions `pick_chain` exists to make, without a database.

    A regression here is expensive and silent: the queue row still says "ready" (--check
    stages, it does not measure) and the red appears one full link later as a section
    mismatch, attributed to the body rather than to the manifest.
    """
    fails: list[str] = []
    rows = [("deadbeef", "GC/2.6", "-O4,p", SELFTEST_CHAIN)]
    # 1. an unregistered body carries the chain that closed it
    carry, why = pick_chain(rows, "deadbeef", "")
    if carry != SELFTEST_CHAIN or why:
        fails.append(f"unregistered: expected the measured chain, got carry={carry!r} why={why!r}")
    # 2. a different body never borrows another body's chain
    carry, why = pick_chain(rows, "cafebabe", "")
    if carry or why:
        fails.append(f"other body: expected nothing, got carry={carry!r} why={why!r}")
    # 3. a registered recipe with the same fixers is authoritative (a manifest post REPLACES it)
    same = "$python tools/post_step.py --object build/GF7E01/src/x.o --name surplus_section -- $python tools/surplus_section.py build/GF7E01/src/x.o build/GF7E01/obj/x.o"
    carry, why = pick_chain(rows, "deadbeef", same)
    if carry or why:
        fails.append(f"same recipe: expected nothing, got carry={carry!r} why={why!r}")
    # 4. a DIFFERENT registered recipe is reported, not replaced
    carry, why = pick_chain(rows, "deadbeef", SELFTEST_REG)
    if carry or "differs" not in why:
        fails.append(f"conflict: expected a report, got carry={carry!r} why={why!r}")
    for f in fails:
        print("FAIL " + f)
    print(json.dumps({"self_test": "ok" if not fails else "fail", "failures": fails}))
    return 0 if not fails else 1


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--apply", action="store_true",
                    help="actually land (default: --check only)")
    ap.add_argument("--wave", default="", help="label for the manifest filename")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        return self_test()
    con = _con()
    try:
        rows = con.execute(
            "SELECT unit, src, compiler, flags, folded FROM installable_handoff").fetchall()
    finally:
        con.close()
    if not rows:
        print(json.dumps({"landed": 0, "reason": "no hand-off rows"}))
        return 0
    # A QUEUE ROW IS NOT A BUILD CLAIM.  One stale row - `main:__selftest__`, a probe with a
    # source path that no longer exists - made `install_units --check` refuse the WHOLE batch
    # with "cannot install: source missing", so 28 verified installable units could not be
    # priced or landed until someone deleted one junk row by hand.  Rows whose unit is not in
    # `unit` and rows whose source is gone are dropped from THIS landing and reported as
    # `skipped`, loudly, without hiding the real units behind them.
    chains: dict[str, list[tuple[str, str, str, str]]] = {}
    con = _con()
    try:
        known = {f"{r[0]}:{r[1]}" for r in con.execute("SELECT module, name FROM unit")}
        # THE POST CHAIN IS PART OF THE BODY.  A close-tier body is only the object it is
        # because of its chain: `main:__OSUnhandledException` needs `surplus_section` to hand
        # back the 64-byte `.data` jump table, and `main:auto_fn_8003B000_text` needs
        # `extab_fpstate` to clear bit 17.  This tool wrote manifests with only
        # unit/src/compiler/flags, so `install_units --check` said "ready" (it stages, it does
        # not re-measure) and the later `--apply` would have compiled those bodies WITHOUT the
        # tail and failed the section gate.  Carry the chain from the `candidate` row that
        # produced the hand-off.  `sha1` is the SOURCE's hash, so it identifies the body even
        # when the same bytes were measured again into another directory.
        for c in con.execute(
                "SELECT unit, sha1, compiler, flags, post FROM candidate "
                "WHERE installable=1 AND coalesce(post,'')!='' ORDER BY ts ASC"):
            chains.setdefault(c["unit"], []).append(
                (c["sha1"] or "", c["compiler"] or "", c["flags"] or "", c["post"]))
    finally:
        con.close()

    def source_sha1(path: str) -> str:
        try:
            return hashlib.sha1(Path(path).read_bytes()).hexdigest()
        except OSError:
            return ""

    try:
        registered = json.loads((ROOT / "config" / GF7E01 / "unit_post.json").read_text())
    except (OSError, json.JSONDecodeError):
        registered = {}

    def post_for(unit: str, src: str) -> tuple[str, str]:
        """(chain to carry, why not) for THIS body."""
        want = source_sha1(src)
        if not want:
            return "", ""
        stem = unit.split(":", 1)[1]
        reg = registered.get(unit) or registered.get(stem) or ""
        carry, why = pick_chain(chains.get(unit) or [], want, reg)
        return carry, why

    entries, skipped, unposted = [], [], []
    for r in rows:
        src = r["src"] or ""
        if src and not Path(src).is_absolute():
            src = str(ROOT / src)
        if r["unit"] not in known:
            skipped.append({"unit": r["unit"], "why": "unit not in the split"})
            continue
        if not src or not Path(src).is_file():
            skipped.append({"unit": r["unit"], "why": f"source missing: {src or '(none)'}"})
            continue
        entry = {"unit": r["unit"], "src": src,
                 "compiler": r["compiler"] or "",
                 "flags": (r["flags"] or "").split()}
        post, why_not = post_for(r["unit"], src)
        if post:
            entry["post"] = post
        elif why_not:
            unposted.append({"unit": r["unit"], "src": src, "why": why_not})
        entries.append(entry)
    if not entries:
        print(json.dumps({"landed": 0, "reason": "no usable hand-off rows",
                          "skipped": skipped}))
        return 0
    label = a.wave or time.strftime("%H%M%S")
    manifest = ROOT / "scratch" / "manifests" / f"land_{label}.json"
    manifest.parent.mkdir(parents=True, exist_ok=True)
    manifest.write_text(json.dumps(entries, indent=2))
    cmd = [sys.executable, str(ROOT / "tools" / "install_units.py"),
           "--manifest", str(manifest)]
    cmd.append("--apply" if a.apply else "--check")
    proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True, timeout=1800)
    out = {"manifest": str(manifest), "rc": proc.returncode,
           "units": len(entries), "skipped": skipped,
           "post_attached": sum(1 for e in entries if e.get("post")),
           "post_unmatched": unposted,
           "tail": (proc.stdout + proc.stderr)[-1500:]}
    print(json.dumps(out))
    return 0 if proc.returncode == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))