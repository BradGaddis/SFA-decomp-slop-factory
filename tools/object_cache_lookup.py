#!/usr/bin/env python3
import argparse
import json
import sqlite3
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"


def _source(meta_text: str) -> str:
    try:
        meta = json.loads(meta_text or "{}")
    except ValueError:
        meta = {}
    cpp = meta.get("cpp_mode") if isinstance(meta.get("cpp_mode"), dict) else {}
    values = (cpp.get("source"), meta.get("source"), meta.get("src"))
    for value in values:
        if value:
            return str(value)
    return ""


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--sha")
    ap.add_argument("--key")
    ap.add_argument("--unit")
    ap.add_argument("--limit", type=int, default=50)
    ap.add_argument("--full-post", action="store_true")
    args = ap.parse_args()
    clauses = []
    params = []
    if args.sha:
        if len(args.sha) == 40:
            clauses.append("sha=?")
            params.append(args.sha)
        else:
            clauses.append("sha LIKE ?")
            params.append(args.sha + "%")
    if args.key:
        clauses.append("key=?")
        params.append(args.key)
    if args.unit:
        clauses.append("unit=?")
        params.append(args.unit)
    if not clauses:
        ap.error("one of --sha, --key, or --unit is required")
    query = (
        "SELECT key,path,sha,size,compiler,flags,post,unit,meta,ts,hits "
        "FROM object_cache WHERE " + " AND ".join(clauses) + " ORDER BY ts DESC LIMIT ?"
    )
    params.append(args.limit)
    con = sqlite3.connect(DB, timeout=30)
    con.row_factory = sqlite3.Row
    try:
        rows = con.execute(query, params).fetchall()
    finally:
        con.close()
    out = []
    for row in rows:
        post = row["post"] or ""
        if not args.full_post and len(post) > 240:
            post = post[:240] + "..."
        out.append({
            "key": row["key"],
            "sha": row["sha"],
            "unit": row["unit"],
            "compiler": row["compiler"],
            "flags": row["flags"],
            "hits": row["hits"],
            "ts": row["ts"],
            "source": _source(row["meta"]),
            "path": row["path"],
            "size": row["size"],
            "post": post,
        })
    print(json.dumps({"count": len(out), "rows": out}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
