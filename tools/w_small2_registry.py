#!/usr/bin/env python3
"""The unit's *own* build recipe, read from build.ninja, instead of a matrix guess.

`mw_version` is not uniform across this image: configure.py compiles the Dolphin SDK
libraries with GC/1.2.5n and the game units with GC/2.6, and the rule's `cflags` line is the
only place that fact is written down. Every measurement path that defaults to GC/2.6 (which
both `unit_sections` and every wave's scorer do) therefore measures an SDK unit under the
wrong compiler: `main:CARDMountAsync` scores 28.85 % at GC/2.6 and 100 % at GC/1.2.5n.

This module answers one question - "what recipe does the build use for this unit" - so a
sweep can start from the truth and vary only what is genuinely unknown.

    python3 tools/w_small2_registry.py            # fill w_small2_home
    python3 tools/w_small2_registry.py --show      # print a few rows
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"
NINJA = ROOT / "build.ninja"
UNIT_FLAGS = ROOT / "config" / "GF7E01" / "unit_flags.json"

_BUILD = re.compile(r"^build (build/GF7E01/(?:(?P<mod>[A-Za-z0-9]+)/)?src/(?P<stem>[^.:]+)\.o): mwcc ")


def parse() -> dict[str, dict]:
    """unit -> {compiler, flags} straight out of build.ninja's per-object bindings."""
    out: dict[str, dict] = {}
    cur: dict | None = None
    with NINJA.open(errors="replace") as fh:
        for line in fh:
            m = _BUILD.match(line)
            if m:
                mod = m.group("mod") or "main"
                cur = {"unit": f"{mod}:{m.group('stem')}", "compiler": "", "flags": []}
                out[cur["unit"]] = cur
                continue
            if cur is None:
                continue
            s = line.strip()
            if s.startswith("mw_version = "):
                cur["compiler"] = s.split("=", 1)[1].strip()
            elif s.startswith("cflags = "):
                cur["flags"] = _split(s.split("=", 1)[1], fh)
            elif line.startswith("build "):
                cur = None
    return out


def _split(first: str, fh) -> list[str]:
    """Ninja joins a long `cflags` with `$` continuations; undo that, keep the quoting."""
    text = first.rstrip("\n")
    while text.endswith("$"):
        text = text[:-1] + next(fh, "").strip()
    # `-pragma "cats off"` is one argument made of two words; shlex would also eat Windows
    # backslashes in the include paths, so split on the quoted pairs explicitly.
    toks, buf, quoted = [], "", False
    for chunk in re.findall(r'"[^"]*"|\S+', text):
        if chunk.startswith('"') and chunk.endswith('"'):
            chunk = chunk[1:-1]
            buf = (buf + " " + chunk).strip() if quoted else chunk
            quoted = True
            continue
        if quoted and buf:
            toks.append(buf)
            buf, quoted = "", False
        toks.append(chunk)
    if buf:
        toks.append(buf)
    return toks


def load_flags() -> dict[str, list[str]]:
    try:
        return json.loads(UNIT_FLAGS.read_text())
    except (OSError, ValueError):
        return {}


def table() -> dict[str, dict]:
    """unit -> {compiler, extras}: the recipe the build uses, minus the base flag set.

    The base `cflags` in build.ninja are `match.CFLAGS` verbatim plus the include paths, so
    only two facts are unit-specific: `mw_version` and the `unit_flags.json` extras that
    configure.py appends after the base. Replaying the whole rule line would duplicate the
    include set and make the measurement disagree with `unit_sections` for no reason.
    """
    reg = parse()
    extra = load_flags()
    for unit, row in reg.items():
        module, _, stem = unit.partition(":")
        # Two spellings are in use: a module unit's extras are registered under
        # `m8:fn_11_371F4` (that is what stage() writes and what configure.py reads for a REL
        # unit), a main unit's under the bare stem. Reading only the bare stem left every REL
        # unit's home recipe without its memory model, so `-sdata 0 -sdata2 0
        # -use_lmw_stmw off` was lost and a body measured at 93% scored 27% at home.
        row["extras"] = list(extra.get(f"{module}:{stem}") or extra.get(stem) or [])
        row["base_ok"] = row["flags"][:6] == ["-nodefaults", "-proc", "gekko", "-align",
                                              "powerpc", "-enum"]
    return reg


def fill() -> dict:
    reg = table()
    c = sqlite3.connect(DB, timeout=60)
    c.execute("""CREATE TABLE IF NOT EXISTS w_small2_home (
        unit TEXT PRIMARY KEY, compiler TEXT, flags TEXT)""")
    c.execute("DELETE FROM w_small2_home")
    c.executemany("INSERT OR REPLACE INTO w_small2_home VALUES (?,?,?)",
                  [(u, r["compiler"], " ".join(r["extras"])) for u, r in reg.items()])
    c.commit()
    return reg


def _unit_mw() -> dict[str, str]:
    path = ROOT / "config" / "GF7E01" / "unit_mw.json"
    try:
        return json.loads(path.read_text())
    except (OSError, ValueError):
        return {}


_NB: dict[str, list[tuple[int, str]]] = {}


def _neighbours() -> dict[str, list[tuple[int, str]]]:
    """module -> [(address, unit)] sorted, from the `function` table.

    build.ninja only has a `mwcc` rule for units that already own a source, so an unmatched
    unit has no recorded compiler anywhere - but the address neighbourhood does: the SDK was
    built as a unit and its functions sit in one address run, and `unit_mw.json` records the
    compiler for 3,404 of them. The nearest recorded neighbour is the best available inference
    and it is a measurement input, not a guess baked into a submission.
    """
    global _NB
    if _NB:
        return _NB
    mw = _unit_mw()
    c = sqlite3.connect(DB, timeout=60)
    rows = c.execute("SELECT module, unit, MIN(address) FROM function GROUP BY module, unit").fetchall()
    for module, unit, addr in rows:
        comp = mw.get(f"{module}:{unit}") or mw.get(unit)
        if comp:
            _NB.setdefault(module, []).append((addr, comp))
    for v in _NB.values():
        v.sort()
    return _NB


def infer_compiler(unit: str) -> str | None:
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    mw = _unit_mw()
    for key in (f"{module}:{stem}", stem):
        if mw.get(key):
            return mw[key]
    nb = _neighbours().get(module) or []
    if not nb:
        return None
    c = sqlite3.connect(DB, timeout=60)
    row = c.execute("SELECT MIN(address) FROM function WHERE module=? AND unit=?",
                    (module, stem)).fetchone()
    if not row or row[0] is None:
        return None
    addr = row[0]
    import bisect
    i = bisect.bisect_left(nb, (addr, ""))
    cands = [nb[j] for j in (i - 1, i) if 0 <= j < len(nb)]
    return min(cands, key=lambda t: abs(t[0] - addr))[1] if cands else None


def home(unit: str) -> tuple[str, list[str]]:
    c = sqlite3.connect(DB, timeout=60)
    try:
        row = c.execute("SELECT compiler, flags FROM w_small2_home WHERE unit=?",
                        (unit,)).fetchone()
    except sqlite3.OperationalError:
        row = None
    if row and row[0]:
        return row[0], row[1].split()
    extra = _unit_flags(unit)
    inferred = infer_compiler(unit)
    return inferred or "GC/2.6", extra


def _unit_flags(unit: str) -> list[str]:
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    flags = load_flags()
    return list(flags.get(f"{module}:{stem}") or flags.get(stem) or [])


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--show", action="store_true")
    ap.add_argument("--unit", default=None)
    a = ap.parse_args(argv)
    reg = fill()
    print(f"registry: {len(reg)} unit(s) from build.ninja")
    from collections import Counter
    print(Counter(r["compiler"] for r in reg.values()).most_common())
    if a.unit:
        print(a.unit, home(a.unit))
    if a.show:
        for u in sorted(reg)[:10]:
            print(f"  {u:34s} {reg[u]['compiler']:12s} {' '.join(reg[u]['extras'])[:90]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
