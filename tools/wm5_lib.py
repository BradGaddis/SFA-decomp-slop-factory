#!/usr/bin/env python3
"""w_main5 measurement core: compile a candidate and score it against retail.

Everything this wave does goes through one loop, so the loop is a library instead of
a copy in each script:

    measure(module, unit, src, compilers, flagsets, work) -> dict

Two-stage design: the first compiler/flagset is cheap (a compile is ~20 ms), and the
full grid is only entered when stage one is close (percent high or size equal). That is
what makes a corpus-wide sweep affordable: hopeless bodies cost one compile, not n*m.

All writes go to /var/tmp/w_main5 (the wave's scratch); the database rows live in
`wm5_measure` and `wm5_ledger`.
"""
from __future__ import annotations

import hashlib
import json
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

# `score` and `build_like_install` each shell out to readelf on the retail object. Over a
# 34k-body sweep that is 68k readelf invocations for a handful of distinct objects, which is
# pure overhead: the retail tree does not change while a wave measures. Cache by path+stat.
_RAW_SECTION_BYTES = M.section_bytes
_SECTION_CACHE: dict[tuple, dict] = {}


def _section_bytes(obj):
    key = (str(obj), getattr(obj, "stat", lambda: None)() and obj.stat().st_mtime_ns)
    hit = _SECTION_CACHE.get(key)
    if hit is None:
        hit = _RAW_SECTION_BYTES(obj)
        _SECTION_CACHE[key] = hit
    return hit


M.section_bytes = _section_bytes

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_main5")
COMPILERS = [f"GC/{v}" for v in
             ("1.0", "1.1", "1.1p1", "1.2.5", "1.2.5n", "1.3", "1.3.2", "1.3.2r",
              "2.0", "2.0p1", "2.5", "2.6", "2.7", "3.0a3", "3.0a3.2", "3.0a3.3",
              "3.0a3.4", "3.0a3p1", "3.0a5", "3.0a5.2")]
# Ordered by observed yield in this project's findings: the registered defaults first,
# then the handful of -opt levers that were the *sole* closing recipe for units.
FLAGSETS = [
    [],
    ["-opt", "nocse"],
    ["-opt", "nopeephole"],
    ["-opt", "nopropagation"],
    ["-opt", "nocse", "-opt", "nopeephole"],
    ["-opt", "nodeadcode"],
    ["-schedule", "off"],
    ["-opt", "noschedule"],
    ["-sdata", "0", "-sdata2", "0"],
    ["-fp_contract", "off"],
    ["-opt", "nopeephole", "-sdata", "0", "-sdata2", "0"],
    ["-opt", "nopropagation", "-sdata", "0", "-sdata2", "0"],
    ["-use_lmw_stmw", "off"],
]

SCHEMA = """
create table if not exists wm5_measure (
  module text, unit text, sha text, src text, compiler text, flags text,
  pct real, ok int, reloc_equal int, size int, cand_size int,
  sections text, first_diff int, ts real,
  primary key (module, unit, sha, compiler, flags));
create table if not exists wm5_ledger (
  module text, unit text, bytes int, how text, src text, pct real,
  verdict text, note text, ts real,
  primary key (module, unit));
"""


def connect() -> sqlite3.Connection:
    c = sqlite3.connect(DB)
    c.executescript(SCHEMA)
    return c


def sha_of(text: bytes) -> str:
    return hashlib.sha256(text).hexdigest()[:16]


def _obj_path(work: Path, module: str, unit: str, sha: str, compiler: str, flags: list[str]) -> Path:
    tag = hashlib.sha256(("|".join(flags) + compiler).encode()).hexdigest()[:8]
    d = work / "obj" / module
    d.mkdir(parents=True, exist_ok=True)
    return d / f"{unit}__{sha}__{tag}.o"


def measure(module: str, unit: str, src: Path, work: Path = WORK,
            compilers: list[str] | None = None, flagsets: list[list[str]] | None = None,
            close_threshold: float = 0.0) -> dict:
    """Compile `src` for `unit` and return the best scored result.

    Stage 1 is (compilers[0], flagsets[0]). The grid is entered only if stage 1 compiles
    and either its percent is >= close_threshold or its .text size equals retail's - the
    two conditions under which a compiler or flag change has ever moved a unit to exact.
    """
    compilers = compilers or COMPILERS
    flagsets = flagsets or FLAGSETS
    try:
        raw = src.read_bytes()
    except OSError as exc:
        return {"ok": False, "pct": 0.0, "why": f"unreadable: {exc}"}
    sha = sha_of(raw)
    retail = M.unit_paths(module, unit)["retail"]
    if not retail.is_file():
        return {"ok": False, "pct": 0.0, "why": "no retail object"}
    retail_size = len(M.section_bytes(retail).get(".text", b""))

    best = {"ok": False, "pct": 0.0, "compiler": compilers[0], "flags": flagsets[0],
            "reloc_equal": False, "why": "no compile"}

    def attempt(compiler: str, flags: list[str]) -> dict:
        obj = _obj_path(work, module, unit, sha, compiler, flags)
        extra = M.with_module_flags(module, flags)
        ok, log, used = M.build_like_install(src, obj, compiler, extra, retail)
        if not ok:
            return {"ok": False, "pct": 0.0, "compiler": compiler, "flags": flags,
                    "reloc_equal": False, "why": (log.splitlines() or ["compile failed"])[-1][:200]}
        r = M.score(module, unit, obj, retail)
        r["compiler"] = compiler
        r["flags"] = flags
        r["cand_size"] = len(M.section_bytes(obj).get(".text", b""))
        return r

    best = attempt(compilers[0], flagsets[0])
    if best["ok"]:
        return best
    size_equal = best.get("cand_size") == retail_size
    if best.get("pct", 0.0) >= close_threshold or size_equal:
        for compiler in compilers:
            for flags in flagsets:
                if (compiler, flags) == (compilers[0], flagsets[0]):
                    continue
                r = attempt(compiler, flags)
                if r["ok"]:
                    return r
                if r.get("pct", 0.0) > best.get("pct", 0.0):
                    best = r
    return best


def record(conn: sqlite3.Connection, module: str, unit: str, sha: str, src: str, r: dict) -> None:
    conn.execute(
        "insert or replace into wm5_measure values (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        (module, unit, sha, src, r.get("compiler", ""), json.dumps(r.get("flags", [])),
         r.get("pct", 0.0), int(bool(r.get("ok"))), int(bool(r.get("reloc_equal"))),
         0, r.get("cand_size", 0), json.dumps(r.get("sections", {})),
         int(r.get("first_diff", -1)), time.time()))


def ledger(conn: sqlite3.Connection, module: str, unit: str, bytes_: int, how: str,
           src: str, pct: float, verdict: str, note: str = "") -> None:
    conn.execute("insert or replace into wm5_ledger values (?,?,?,?,?,?,?,?,?)",
                 (module, unit, bytes_, how, src, pct, verdict, note, time.time()))


def unit_bytes(conn: sqlite3.Connection, module: str, unit: str) -> int:
    row = conn.execute("select bytes from queue where module=? and unit=?", (module, unit)).fetchone()
    return row[0] if row else 0
