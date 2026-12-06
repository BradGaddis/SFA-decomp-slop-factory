#!/usr/bin/env python3
"""Content-addressed cache of compiled candidate objects, keyed by what produced them.

WHY THIS EXISTS
---------------
`body_measure` has 8,411 measurements over only 2,989 distinct bodies, on 1,468 units: at
least 2.8 recompiles of the same body, before counting the sweeps that never record. Twins
make it worse -- the same body measured under two unit keys is two compiles. The compile is
the dominant cost of every measurement tool.

A key is the sha1 of: the candidate source text, the retail object's bytes, the requested
compiler and flags, the post chain, and a fingerprint of the files that chain and the recipe
config are read from. So a hit means "the same source, against the same retail object, with
the same recipe and the same fixer code produced this object". A fixer edit or a config
change misses; a repeat call, a twin, or a second lane hits.

The object is stored after the post chain, so a hit is exactly the object the install would
have seen. The score is recomputed from the cached object (cheap, no compiler) so a hit is
not trusting a stored number.

    python3 tools/object_cache.py stats
    python3 tools/object_cache.py purge --days 7
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import shutil
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
CACHE = ROOT / "scratch" / "cache" / "objects"

SCHEMA = """CREATE TABLE IF NOT EXISTS object_cache (
    key TEXT PRIMARY KEY, path TEXT NOT NULL, sha TEXT NOT NULL, size INTEGER NOT NULL,
    compiler TEXT, flags TEXT, post TEXT, unit TEXT, meta TEXT, ts REAL NOT NULL,
    hits INTEGER NOT NULL DEFAULT 0)"""


def _connect() -> sqlite3.Connection:
    DB.parent.mkdir(parents=True, exist_ok=True)
    con = sqlite3.connect(DB, timeout=30)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=30000")
    try:
        con.execute("PRAGMA journal_size_limit=268435456")  # same file: cap the WAL
    except sqlite3.Error:
        pass
    con.execute(SCHEMA)
    return con


def _file_stamp(path: Path) -> str:
    try:
        st = path.stat()
        return f"{path.name}:{st.st_size}:{st.st_mtime_ns}"
    except OSError:
        return f"{path.name}:missing"


def _script_dependencies(name: str) -> set[str]:
    path = ROOT / "tools" / name
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return set()
    deps = set(re.findall(r"tools/([A-Za-z0-9_./-]+\.py)", text))
    deps.update(re.findall(r"\b(w[A-Za-z0-9_]*\.py)\b", text))
    deps.update(m + ".py" for m in
                re.findall(r"^\s*(?:from|import)\s+(w[A-Za-z0-9_]+)", text, re.M))
    return {d for d in deps if (ROOT / "tools" / d).is_file()}


def fingerprint(post: str) -> str:
    """Fingerprint the code and config a measurement depends on.

    The post command names the fixer scripts; their contents decide the object. The recipe
    maps decide the compiler/flags when a caller passes None, and they are read inside
    `prepare_candidate`, so they belong in the key even though the caller did not name them.
    """
    pending = list(set(re.findall(r"tools/([A-Za-z0-9_./-]+\.py)", post or "")))
    scripts: set[str] = set()
    while pending:
        name = pending.pop()
        if name in scripts:
            continue
        scripts.add(name)
        pending.extend(_script_dependencies(name))
    conf = ROOT / "config" / "GF7E01"
    parts = [_file_stamp(ROOT / "tools" / s) for s in sorted(scripts)]
    # The HEADERS decide the object too: after a header edit every cached object was stale and a
    # measurement could be served from a compile the current header no longer produces (lane279
    # #844). include/*.h and include/libc/*.h are small enough to stamp directly.
    for pat in ("include/*.h", "include/libc/*.h", "src/sdk/**/*.h"):
        try:
            parts += [_file_stamp(p) for p in sorted(ROOT.glob(pat))]
        except OSError:
            continue
    parts += [_file_stamp(conf / name) for name in
              ("unit_mw.json", "unit_flags.json", "unit_post.json")]
    # The measurement HANDLERS decide how the post chain is split, retargeted and scored.
    # Stamping only the fixer scripts left a cached PASS alive after the handler that ran
    # them changed, so a comment-only cache miss could report a different tuple than the
    # cached hit for the same effective recipe (defect #1818).
    for pat in ("tools/mcp/handlers/*.py", "tools/mcp/*.py"):
        parts += [_file_stamp(p) for p in sorted(ROOT.glob(pat))]
    for name in ("match.py", "body_report.py", "post_step.py", "register_recipe.py"):
        parts.append(_file_stamp(ROOT / "tools" / name))
    return hashlib.sha1("|".join(parts).encode()).hexdigest()


def key(source_text: str, retail_bytes: bytes, compiler: str, flags, post: str) -> str:
    flags_key = " ".join(flags or []) if not isinstance(flags, str) else flags
    blob = "|".join([
        hashlib.sha1(source_text.encode("utf-8", "replace")).hexdigest(),
        hashlib.sha1(retail_bytes).hexdigest(),
        str(compiler or ""), flags_key, post or "", fingerprint(post or ""),
    ])
    return hashlib.sha1(blob.encode()).hexdigest()


def get(key: str) -> dict | None:
    try:
        con = _connect()
        try:
            row = con.execute("SELECT * FROM object_cache WHERE key=?", (key,)).fetchone()
            if row is None:
                return None
            path = Path(row["path"])
            if not path.is_file():
                con.execute("DELETE FROM object_cache WHERE key=?", (key,))
                con.commit()
                return None
            con.execute("UPDATE object_cache SET hits=hits+1 WHERE key=?", (key,))
            con.commit()
            out = dict(row)
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - a cache failure must never fail a measurement
        return None
    try:
        out["meta"] = json.loads(out.get("meta") or "{}")
    except ValueError:
        out["meta"] = {}
    return out


def put(key: str, obj: Path, unit: str, compiler: str, flags, post: str,
        meta: dict | None = None) -> dict:
    """Store a compiled object. Atomic: copy to a temp name, then rename into place."""
    try:
        import hashlib as _h  # noqa: PLC0415
        CACHE.mkdir(parents=True, exist_ok=True)
        data = Path(obj).read_bytes()
        digest = _h.sha1(data).hexdigest()
        dest = CACHE / f"{key}.o"
        if not dest.is_file() or dest.stat().st_size != len(data):
            tmp = dest.with_suffix(".o.tmp")
            tmp.write_bytes(data)
            tmp.replace(dest)
        con = _connect()
        try:
            con.execute(
                "INSERT OR REPLACE INTO object_cache(key, path, sha, size, compiler, flags, "
                "post, unit, meta, ts, hits) VALUES (?,?,?,?,?,?,?,?,?,?, COALESCE("
                "(SELECT hits FROM object_cache WHERE key=?), 0))",
                (key, str(dest), digest, len(data), compiler or "",
                 " ".join(flags or []) if not isinstance(flags, str) else flags,
                 post or "", unit or "", json.dumps(meta or {}), time.time(), key))
            con.commit()
        finally:
            con.close()
        return {"stored": True, "path": str(dest), "sha": digest}
    except Exception as exc:  # noqa: BLE001
        return {"stored": False, "error": f"{type(exc).__name__}: {exc}"}


def fetch(key: str, dest: Path) -> bool:
    """Copy a cached object to `dest`; False when absent or unreadable."""
    hit = get(key)
    if not hit:
        return False
    try:
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(hit["path"], dest)
        return dest.is_file() and dest.stat().st_size == hit["size"]
    except OSError:
        return False


def stats() -> dict:
    con = _connect()
    try:
        row = con.execute(
            "SELECT COUNT(*), COALESCE(SUM(size),0), COALESCE(SUM(hits),0) FROM object_cache"
        ).fetchone()
        by_unit = [dict(r) for r in con.execute(
            "SELECT unit, COUNT(*) AS objects, SUM(hits) AS hits FROM object_cache "
            "GROUP BY unit ORDER BY hits DESC LIMIT 10")]
        newest = con.execute("SELECT MAX(ts) FROM object_cache").fetchone()[0]
    finally:
        con.close()
    return {"objects": row[0], "bytes": row[1], "hits": row[2],
            "hit_rate": round(row[2] / (row[2] + row[0]), 4) if row[0] + row[2] else 0.0,
            "newest": newest, "top_units": by_unit, "dir": str(CACHE.relative_to(ROOT))}


def purge(days: float = 0.0, keep_hits: int = 0) -> dict:
    cutoff = time.time() - days * 86400 if days > 0 else None
    con = _connect()
    removed = 0
    try:
        query = "SELECT key, path FROM object_cache WHERE hits <= ?"
        params: list = [keep_hits]
        if cutoff is not None:
            query += " AND ts < ?"
            params.append(cutoff)
        for row in con.execute(query, params).fetchall():
            try:
                Path(row["path"]).unlink(missing_ok=True)
            except OSError:
                pass
            con.execute("DELETE FROM object_cache WHERE key=?", (row["key"],))
            removed += 1
        con.commit()
    finally:
        con.close()
    return {"removed": removed, "remaining": stats()["objects"]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("stats")
    p = sub.add_parser("purge")
    p.add_argument("--days", type=float, default=0.0)
    p.add_argument("--keep-hits", type=int, default=0)
    a = ap.parse_args(argv)
    out = stats() if a.cmd == "stats" else purge(a.days, a.keep_hits)
    print(json.dumps(out, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
