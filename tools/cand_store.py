#!/usr/bin/env python3
"""Persist every scored candidate body, so a near miss can be finished instead of re-derived.

The measurement tables (`attempt`, `hint`, `w_small_ledger`) record the *score* and the
recipe, not the source. A 97 % body lived only in `/var/tmp` or a scratch lane, so a wave
that found it could not hand it to the next one: the work was repeated from the lift every
time, and after a `/tmp` clean the only copy was gone. Measured in the `w_small` wave: 311
near-miss rows with exact residuals and no recoverable body.

`w_cand_src` is content-addressed: `(unit, sha1(src))` is the key, so saving the same body
twice is one row, and saving it under a better recipe updates the recipe rather than adding a
duplicate. It is deliberately independent of `SFA_NO_RECORD`: bulk lanes switch the attempt
log off because a row per compile costs ~1 s, but the body itself is cheap and is the one
thing that must survive the lane.

    python3 tools/cand_store.py stats
    python3 tools/cand_store.py show main:auto_fn_800D782C_text
    python3 tools/cand_store.py recover main:auto_fn_800D782C_text --out DIR
    python3 tools/cand_store.py backfill            # w_small_ledger -> w_cand_src
    python3 tools/cand_store.py gc --min-pct 90     # drop rows that scored below a floor

Library use: `save(unit, text_or_path, compiler, flags, pct)` returns the stored row or None;
`get(unit, min_pct)` returns rows newest/best first. Both take a bare unit ("main" implied) or
a qualified one ("m4:fn_8_2BD4").
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_cand_src (
    unit     TEXT NOT NULL,
    src      TEXT NOT NULL,
    compiler TEXT NOT NULL DEFAULT '',
    flags    TEXT NOT NULL DEFAULT '',
    pct      REAL NOT NULL DEFAULT 0,
    ts       REAL NOT NULL,
    sha1     TEXT NOT NULL,
    suffix   TEXT NOT NULL DEFAULT '.c',
    PRIMARY KEY (unit, sha1)
);
CREATE INDEX IF NOT EXISTS w_cand_src_unit ON w_cand_src(unit, pct DESC);
"""

# Columns added after the first wave wrote rows. `CREATE TABLE IF NOT EXISTS` does not
# alter an existing table, and the suffix is not cosmetic: a `.cp` body compiled as `.c`
# is a different language mode and can score differently.
_ADDED = {"suffix": "TEXT NOT NULL DEFAULT '.c'"}


def qualified(unit: str, module: str | None = None) -> str:
    """`fn_x` -> `main:fn_x`; a qualified name is returned untouched."""
    if ":" in unit:
        return unit
    return f"{module or 'main'}:{unit}"


def split_unit(unit: str) -> tuple[str, str]:
    module, _, name = unit.rpartition(":")
    return (module or "main"), name


def _text(src) -> str:
    if isinstance(src, (bytes, bytearray)):
        return bytes(src).decode("utf-8", "replace")
    if isinstance(src, Path):
        return src.read_text()
    text = str(src)
    # A path that exists is a source file, not a body that happens to look like a path.
    if "\n" not in text and len(text) < 4096:
        p = Path(text)
        if p.is_file():
            return p.read_text()
    return text


def connect(path: Path | str | None = None) -> sqlite3.Connection:
    # Several lanes + a drain write this table; 5 s lost rows with "database is locked" while
    # a body was still returned (big8's relift).
    conn = sqlite3.connect(path or DB, timeout=60)
    conn.execute("PRAGMA busy_timeout=60000")
    conn.executescript(SCHEMA)
    have = {r[1] for r in conn.execute("PRAGMA table_info(w_cand_src)")}
    for col, decl in _ADDED.items():
        if col not in have:
            conn.execute(f"ALTER TABLE w_cand_src ADD COLUMN {col} {decl}")
    conn.commit()
    return conn


def _suffix(src) -> str:
    """The extension the body was compiled as; `.c` when the input is already a body."""
    if isinstance(src, Path):
        return src.suffix or ".c"
    text = str(src)
    if "\n" not in text and len(text) < 4096 and Path(text).is_file():
        return Path(text).suffix or ".c"
    return ".c"


_GHIDRA_BUILTIN = re.compile(r"\b(CONCAT[1-4][1-4]|SUB(?:41|42|84)|CARRY4)\s*\(")
_GHIDRA_PREAMBLE = (
    "/* Ghidra emitter builtins (x is the high part, y the low part). A raw decompiler body\n"
    " * names these but the lifting scaffold's prefix is not stored with it, so MWCC emitted a\n"
    " * CALL to an undefined function - `bl CONCAT11` - in a body the factory ranked best\n"
    " * (lane121 #293). Definitions use plain C types, so they cannot clash with a body's own\n"
    " * typedefs. */\n"
    "#ifndef CONCAT11\n"
    "#define CONCAT11(x, y) ((unsigned short)(((unsigned short)(unsigned char)(x) << 8) | "
    "(unsigned char)(y)))\n"
    "#define CONCAT12(x, y) ((unsigned int)(((unsigned int)(unsigned char)(x) << 16) | "
    "(unsigned short)(y)))\n"
    "#define CONCAT13(x, y) ((unsigned int)(((unsigned int)(unsigned char)(x) << 24) | "
    "(unsigned int)(y)))\n"
    "#define CONCAT21(x, y) ((unsigned int)(((unsigned int)(unsigned short)(x) << 8) | "
    "(unsigned char)(y)))\n"
    "#define CONCAT22(x, y) ((unsigned int)(((unsigned int)(unsigned short)(x) << 16) | "
    "(unsigned short)(y)))\n"
    "#define CONCAT31(x, y) ((unsigned int)(((unsigned int)(x) << 8) | (unsigned char)(y)))\n"
    "#define CONCAT44(x, y) ((unsigned long long)(((unsigned long long)(unsigned int)(x) << 32)"
    " | (unsigned int)(y)))\n"
    "#define SUB41(x, y) ((unsigned char)((unsigned char)(x) - (unsigned char)(y)))\n"
    "#define SUB42(x, y) ((unsigned short)((unsigned short)(x) - (unsigned short)(y)))\n"
    "#define SUB84(x, y) ((unsigned int)((unsigned long long)(x) - (unsigned int)(y)))\n"
    "#define CARRY4(x, y) ((unsigned int)(((unsigned long long)(unsigned int)(x) + "
    "(unsigned int)(y)) >> 32) & 1)\n"
    "#endif\n\n")


def ensure_ghidra_builtins(text: str) -> str:
    """Define the Ghidra emitter builtins a raw body names but never declares.

    Idempotent: a body that already defines them (or includes m2c_macros.h) is untouched.
    """
    if not text or "#define CONCAT11" in text or "m2c_macros.h" in text:
        return text
    if not _GHIDRA_BUILTIN.search(text):
        return text
    return _GHIDRA_PREAMBLE + text


#: A lift that lost the stack frame declares the frame slot as a FILE-SCOPE extern and then
#: assigns it like a global (`extern M2C_UNK arg_spF0; ... arg_spF0 = ...;`). Such a body cannot
#: be repaired by any fixer - the frame is gone, not mis-scheduled - yet it used to be stored and
#: ranked, so the factory kept building on top of it (defect #888: m8:fn_11_7C40 measured 0.61 %
#: positional and the same unit re-authored from build/GF7E01/m8/asm/fn_11_7C40.s reached 92.86
#: folded in one pass). m2c names frame slots `arg_sp<hex>`/`var_sp<hex>`.
_FRAME_AS_GLOBAL = re.compile(
    r"^\s*extern\s+[A-Za-z_][\w \t*]*?\b(?:arg|var)_sp[0-9A-Fa-f]+\s*(?:\[[^\]]*\])?\s*;",
    re.MULTILINE)


def frame_destroyed(text: str) -> str | None:
    """Why this body is a frame-destroyed lift (or None). Cheap: one regex, no compile."""
    m = _FRAME_AS_GLOBAL.search(text or "")
    if m:
        return (f"frame destroyed: the lift declares a stack slot as a file-scope extern "
                f"({m.group(0).strip()}) - re-author from the split assembly instead")
    return None


# A prune (tools/db_prune.py) or another lane can own the write lock for minutes.  Until
# 2026-11-20 one locked INSERT silently dropped the body here, while candidate_factory's
# candidate-row path retried: auto126 pass 2 persisted 9/50 rows until the prune was killed.
# Retry locally so a body that was measured is never lost to a lock race.
WRITE_ATTEMPTS = int(os.environ.get("SFA_CAND_WRITE_ATTEMPTS") or "12")
WRITE_BACKOFF = float(os.environ.get("SFA_CAND_WRITE_BACKOFF") or "0.5")


def _locked(exc: sqlite3.OperationalError) -> bool:
    return any(k in str(exc).lower() for k in ("locked", "busy"))


def _write_with_retry(conn: sqlite3.Connection, sql: str, params: tuple) -> None:
    """INSERT with bounded backoff; a transient lock must not discard the body."""
    for attempt in range(WRITE_ATTEMPTS):
        try:
            conn.execute(sql, params)
            conn.commit()
            return
        except sqlite3.OperationalError as exc:
            if not _locked(exc) or attempt == WRITE_ATTEMPTS - 1:
                raise
            # A failed INSERT leaves an implicit transaction open.  Clear it before the
            # next attempt; no production caller passes a shared connection here, and a
            # connection whose write just lost the lock has no usable pending work.
            try:
                conn.rollback()
            except sqlite3.Error:
                pass
            time.sleep(WRITE_BACKOFF)


def save(unit: str, src, compiler: str = "", flags=None, pct: float = 0.0,
         module: str | None = None, ts: float | None = None,
         conn: sqlite3.Connection | None = None, enabled: bool | None = None,
         suffix: str | None = None) -> dict | None:
    """Insert one candidate body. Never raises: persistence must not block a measurement.

    `SFA_NO_CAND=1` disables it (a caller that is generating throwaway variants), and
    `enabled=False` is the same switch for one call. Everything else is best effort: a
    database error prints one line and returns None.  Locked/busy errors are retried with
    bounded backoff before that final give-up, so a concurrent prune cannot drop the body.
    """
    if enabled is False:
        return None
    if enabled is None and os.environ.get("SFA_NO_CAND"):
        return None
    try:
        text = _text(src)
    except OSError as exc:
        print(f"cand_store: {unit}: source not readable ({exc})", file=sys.stderr)
        return None
    if not text.strip():
        return None
    # A battle-selftest probe body must never become a unit's stored candidate: it appends a
    # `_selftest_*_probe` function to make the body compile fresh, and once persisted it padded
    # a real body by exactly the words that were missing, so `size_equal` read true for a body
    # that cannot install (lane198 #598).
    if "_selftest_fixture_probe" in text or "_selftest_session_probe" in text:
        print(f"cand_store: {unit}: refused a body containing a selftest probe function",
              file=sys.stderr)
        return None
    # A frame-destroyed lift is not a candidate: it is a body that is missing the stack frame,
    # so no fixer or permute can close it, and ranking it above an authored body poisons the
    # factory's materialiser selection (defect #888).
    if not os.environ.get("SFA_ALLOW_BROKEN_FRAME"):
        bad_frame = frame_destroyed(text)
        if bad_frame:
            print(f"cand_store: {unit}: refused - {bad_frame}", file=sys.stderr)
            return None
    # An `asm void` transcription is not a reconstruction: it reproduces retail's bytes by
    # construction and makes every funnel read the unit as solved (ten of them, 59,720 B, did
    # exactly that). One gate, in the same voice the installer uses.
    try:
        import faithful  # noqa: PLC0415
        why = faithful.reject_reason(text, unit)
    except Exception:  # noqa: BLE001 - a missing gate must not block persistence
        why = None
    if why:
        print(f"cand_store: {unit}: refused - {why}", file=sys.stderr)
        return None
    text = ensure_ghidra_builtins(text)
    key = qualified(unit, module)
    stamp = time.time() if ts is None else float(ts)
    digest = hashlib.sha1(text.encode("utf-8", "replace")).hexdigest()
    flag_text = flags if isinstance(flags, str) else " ".join(flags or [])
    ext = suffix or _suffix(src)
    own = conn is None
    conn = conn or connect()
    try:
        _write_with_retry(conn,
            "INSERT INTO w_cand_src(unit,src,compiler,flags,pct,ts,sha1,suffix)"
            " VALUES(?,?,?,?,?,?,?,?)"
            " ON CONFLICT(unit,sha1) DO UPDATE SET"
            "  compiler=CASE WHEN excluded.pct >= w_cand_src.pct"
            "                THEN excluded.compiler ELSE w_cand_src.compiler END,"
            "  flags=CASE WHEN excluded.pct >= w_cand_src.pct"
            "                THEN excluded.flags ELSE w_cand_src.flags END,"
            "  suffix=CASE WHEN excluded.pct >= w_cand_src.pct"
            "                THEN excluded.suffix ELSE w_cand_src.suffix END,"
            "  pct=MAX(w_cand_src.pct, excluded.pct),"
            "  ts=excluded.ts",
            (key, text, compiler or "", flag_text, float(pct or 0.0), stamp, digest, ext))
    except sqlite3.Error as exc:
        print(f"cand_store: {key}: not persisted ({exc})", file=sys.stderr)
        return None
    finally:
        if own:
            conn.close()
    return {"unit": key, "sha1": digest, "pct": float(pct or 0.0),
            "compiler": compiler or "", "flags": flag_text, "ts": stamp,
            "suffix": ext}


def get(unit: str, min_pct: float = 0.0, limit: int | None = None,
        conn: sqlite3.Connection | None = None) -> list[dict]:
    """Every stored body for a unit, newest/best first.

    `limit` defaults to None: a near miss the previous wave recorded is the reason this table
    exists, and a default cap of 20 silently dropped rows once a unit had been swept a few
    times.  Callers that only want the head pass `limit=`.
    """
    key = qualified(unit)
    own = conn is None
    conn = conn or connect()
    try:
        sql = ("SELECT unit,src,compiler,flags,pct,ts,sha1,suffix FROM w_cand_src"
               " WHERE unit=? AND pct>=? ORDER BY pct DESC, ts DESC")
        args: list = [key, min_pct]
        if limit is not None:
            sql += " LIMIT ?"
            args.append(limit)
        rows = conn.execute(sql, args).fetchall()
    finally:
        if own:
            conn.close()
    out = [dict(zip(("unit", "src", "compiler", "flags", "pct", "ts", "sha1", "suffix"), r))
           for r in rows]
    # Rows stored before the preamble existed still need it when a lane materialises them.
    for row in out:
        row["src"] = ensure_ghidra_builtins(row.get("src") or "")
    return out


def _has_table(conn: sqlite3.Connection, name: str) -> bool:
    return bool(conn.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name=?",
                             (name,)).fetchone())


def recorded(unit: str, conn: sqlite3.Connection | None = None,
             min_pct: float = 0.0) -> list[dict]:
    """Every row this database ever recorded for a unit, across waves and across tables.

    A wave stores the *body* in `w_cand_src` (content-addressed), but before that table
    existed the same measurement went to `attempt` - score, approach, tool, recipe - with no
    body at all.  `show` read only `w_cand_src`, so `mbg0:fn_19_98A0`'s fourteen recorded
    97.297 % rows were invisible and the wave re-derived the body from the disassembly.  The
    row cannot give back a body that was never stored, but it can give back the number, the
    recipe and the wave, and it can say `body=no` instead of pretending the row does not
    exist.

    `attempt.unit` is sometimes bare (`fn_20_98A0`) and sometimes qualified
    (`mbg0:fn_19_98A0`), because `match.record` did not always know the module, so both
    spellings are matched.
    """
    key = qualified(unit)
    module, name = split_unit(key)
    own = conn is None
    conn = conn or connect()
    out: list[dict] = []
    try:
        for row in get(key, min_pct, conn=conn):
            row["store"] = "w_cand_src"
            row["body"] = True
            out.append(row)
        if _has_table(conn, "attempt"):
            for ts, u, approach, tool, pct, equal, notes in conn.execute(
                    "SELECT ts,unit,approach,tool,match_pct,bytes_equal,notes FROM attempt"
                    " WHERE unit IN (?,?) AND match_pct>=? ORDER BY match_pct DESC, ts DESC",
                    (key, name, min_pct)):
                out.append({"unit": qualified(u), "store": "attempt", "body": False,
                            "src": None, "sha1": "", "suffix": "", "compiler": "",
                            "flags": "", "pct": float(pct), "ts": ts,
                            "approach": approach, "tool": tool, "bytes_equal": equal,
                            "notes": notes or ""})
    finally:
        if own:
            conn.close()
    out.sort(key=lambda r: (-r["pct"], -r["ts"]))
    return out


def _module_for(conn: sqlite3.Connection, unit: str, draft: str | None) -> str:
    """Best module for a bare ledger unit: path first, then the unit table, then main."""
    if ":" in unit:
        return split_unit(unit)[0]
    if draft:
        m = re.search(r"/(?:lift|sweep)/([A-Za-z0-9]+)__", draft)
        if m:
            return m.group(1)
        m = re.search(r"/([A-Za-z0-9_]+)/obj/", draft)
        if m:
            return m.group(1)
    mods = [r[0] for r in conn.execute("SELECT DISTINCT module FROM unit WHERE name=?", (unit,))]
    if len(mods) == 1:
        return mods[0]
    return "main"


def _draft_sources(note: str) -> list[Path]:
    """Every source body named by a ledger note (`src=...` or `drafts: <file|dir>`)."""
    out: list[Path] = []
    for m in re.finditer(r"src=(\S+)", note or ""):
        p = Path(m.group(1))
        if not p.is_absolute():
            p = ROOT / p
        out.append(p)
    for m in re.finditer(r"drafts:\s*(\S+)", note or ""):
        p = Path(m.group(1))
        if not p.is_absolute():
            p = ROOT / p
        out.append(p)
    files: list[Path] = []
    for p in out:
        if p.is_dir():
            for ext in ("*.c", "*.cp", "*.cpp", "*.cxx"):
                files.extend(sorted(p.glob(ext)))
        elif p.is_file():
            files.append(p)
    # The same body can be named by both spellings; keep one copy.
    seen, uniq = set(), []
    for p in files:
        rp = str(p.resolve())
        if rp not in seen:
            seen.add(rp)
            uniq.append(p)
    return uniq


def backfill(table: str = "w_small_ledger", min_pct: float = 0.0,
            conn: sqlite3.Connection | None = None) -> dict:
    """Re-read a ledger's near/exact rows and store every draft body that still resolves.

    A `drafts: DIR` row names a *set* of variants, only one of which measured the row's
    percentage. The set's score is stored on every member (the row is the set's best, and
    dropping it would hide the 97 % drafts this table exists to keep); a later wave re-measures
    a recovered body in seconds, and `stats`/`show` print the set score, not a per-file claim.
    """
    own = conn is None
    conn = conn or connect()
    have = {r[0] for r in conn.execute(
        "SELECT name FROM sqlite_master WHERE type='table' AND name=?", (table,))}
    if not have:
        if own:
            conn.close()
        raise SystemExit(f"no table {table} in {DB}")
    stats = {"rows": 0, "stored": 0, "duplicate": 0, "missing": 0,
             "ambiguous": 0, "bytes": 0}
    try:
        rows = conn.execute(
            f"SELECT unit, compiler, flags, verdict, note FROM {table}"
            " WHERE verdict LIKE 'near:%' OR verdict = 'exact'").fetchall()
        for unit, compiler, flags, verdict, note in rows:
            stats["rows"] += 1
            files = _draft_sources(note or "")
            if not files:
                stats["missing"] += 1
                continue
            pct = 0.0
            m = re.match(r"near:([0-9.]+)", verdict or "")
            if m:
                pct = float(m.group(1))
                if len(files) > 1:
                    stats["ambiguous"] += 1
            module = _module_for(conn, unit, str(files[0]))
            for f in files:
                try:
                    text = f.read_text()
                except OSError:
                    stats["missing"] += 1
                    continue
                before = conn.execute(
                    "SELECT 1 FROM w_cand_src WHERE unit=? AND sha1=?",
                    (qualified(unit, module),
                     hashlib.sha1(text.encode("utf-8", "replace")).hexdigest())).fetchone()
                rec = save(unit, text, compiler or "", flags or "", pct, module=module,
                           conn=conn, suffix=f.suffix or ".c")
                if rec is None:
                    stats["missing"] += 1
                elif before:
                    stats["duplicate"] += 1
                else:
                    stats["stored"] += 1
                    stats["bytes"] += len(text)
        conn.commit()
    finally:
        if own:
            conn.close()
    return stats


def stats(conn: sqlite3.Connection | None = None) -> dict:
    own = conn is None
    conn = conn or connect()
    try:
        n, units, bodies, best = conn.execute(
            "SELECT COUNT(*), COUNT(DISTINCT unit), COUNT(DISTINCT sha1), MAX(pct)"
            " FROM w_cand_src").fetchone()
        by_unit = conn.execute(
            "SELECT unit, MAX(pct), COUNT(*) FROM w_cand_src GROUP BY unit"
            " ORDER BY MAX(pct) DESC LIMIT 12").fetchall()
    finally:
        if own:
            conn.close()
    return {"rows": n or 0, "units": units or 0, "bodies": bodies or 0,
            "best_pct": best or 0.0, "top": by_unit}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("stats")
    s = sub.add_parser("show")
    s.add_argument("unit")
    s.add_argument("--min-pct", type=float, default=0.0)
    s.add_argument("--json", action="store_true")
    r = sub.add_parser("recover")
    r.add_argument("unit")
    r.add_argument("--out", default=str(ROOT / "scratch" / "work" / "w_smallfix" / "recover"))
    r.add_argument("--min-pct", type=float, default=0.0)
    b = sub.add_parser("backfill")
    b.add_argument("--table", default="w_small_ledger")
    b.add_argument("--min-pct", type=float, default=0.0)
    g = sub.add_parser("gc")
    g.add_argument("--min-pct", type=float, default=0.0)
    a = ap.parse_args(argv)

    if a.cmd == "stats":
        print(json.dumps(stats(), indent=1))
        return 0
    if a.cmd == "show":
        rows = recorded(a.unit, min_pct=a.min_pct)
        if a.json:
            print(json.dumps(rows, indent=1))
        else:
            for row in rows:
                if row["store"] == "w_cand_src":
                    print(f"{row['pct']:6.2f}% {row['compiler']} {row['flags']} "
                          f"{row['sha1'][:12]} {len(row['src'])} B  body=yes")
                else:
                    print(f"{row['pct']:6.2f}% {row['approach']} ({row['tool']}) "
                          f"ts={row['ts']:.0f}  body=no  "
                          f"{row['notes'][:60]}")
        return 0 if rows else 1
    if a.cmd == "recover":
        rows = get(a.unit, a.min_pct)
        if not rows:
            print(f"no stored body for {a.unit}", file=sys.stderr)
            return 1
        out = Path(a.out)
        out.mkdir(parents=True, exist_ok=True)
        module, name = split_unit(qualified(a.unit))
        for i, row in enumerate(rows):
            p = out / f"{name}.{row['sha1'][:8]}{row.get('suffix') or '.c'}"
            p.write_text(row["src"])
            print(p)
        return 0
    if a.cmd == "backfill":
        print(json.dumps(backfill(a.table, a.min_pct), indent=1))
        return 0
    if a.cmd == "gc":
        conn = connect()
        n = conn.execute("DELETE FROM w_cand_src WHERE pct < ?", (a.min_pct,)).rowcount
        conn.commit()
        conn.close()
        print(f"deleted {n} row(s) below {a.min_pct}%")
        return 0
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
