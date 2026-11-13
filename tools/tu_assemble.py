#!/usr/bin/env python3
"""TU assembly stage (D1).

WHY
---
`tu_cluster` holds 4,804 clusters of units that share a text range; `tu_members`/
`tu_ready` are recorded per unit but nothing acts on `tu_ready >= tu_members`.
When every member of a cluster is matched, the whole TU can be verified as one
unit instead of N independent ones - that is how the 385 `needs-tu` units close.

This tool finds clusters whose members are ALL matched, writes a single manifest
(`--out`) that `install_units.py --manifest ... --check` can validate, and
records the result in `tu_manifest`.  It never installs: landing stays gated.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
DEFAULT_OUT = ROOT / "scratch" / "manifests" / "tu_assemble.json"

SCHEMA = """CREATE TABLE IF NOT EXISTS tu_manifest (
    cluster TEXT PRIMARY KEY,
    members INTEGER NOT NULL DEFAULT 0,
    ready   INTEGER NOT NULL DEFAULT 0,
    manifest_path TEXT NOT NULL DEFAULT '',
    ts      REAL NOT NULL DEFAULT 0
);
"""


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


def scan(con, min_members: int = 2) -> dict:
    status = {}
    try:
        for r in con.execute("SELECT module, name, status FROM unit"):
            status[f"{r['module']}:{r['name']}"] = r["status"] or ""
    except sqlite3.Error:
        pass
    ready_clusters = []
    for r in con.execute("SELECT cluster, units FROM tu_cluster"):
        try:
            members = json.loads(r["units"] or "[]")
        except (json.JSONDecodeError, TypeError):
            continue
        if len(members) < min_members:
            continue
        ready = sum(1 for m in members if status.get(m) == "matched")
        if ready < len(members):
            continue
        ready_clusters.append((r["cluster"], members, ready))
    manifests = []
    for cluster, members, ready in ready_clusters:
        entries = []
        for m in members:
            _, name = m.split(":", 1) if ":" in m else ("", m)
            src = ROOT / "src" / "GF7E01" / f"{name}.c"
            entries.append({"unit": name, "src": str(src),
                            "cluster": cluster})
        manifests.append({"cluster": cluster, "members": members,
                          "entries": entries})
    return {"clusters": ready_clusters, "manifests": manifests}


def apply(con, agg: dict, out_path: Path) -> dict:
    con.executescript(SCHEMA)
    con.execute("DELETE FROM tu_manifest")
    flat = []
    for m in agg["manifests"]:
        for e in m["entries"]:
            flat.append(e)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(flat, indent=2))
    ts = time.time()
    for cluster, members, ready in agg["clusters"]:
        con.execute(
            "INSERT OR REPLACE INTO tu_manifest(cluster, members, ready, manifest_path, ts) "
            "VALUES (?,?,?,?,?)",
            (cluster, len(members), ready, str(out_path), ts))
    con.commit()
    return {"tu_clusters": len(agg["clusters"]), "manifest_entries": len(flat),
            "out": str(out_path)}


def _self_test() -> dict:
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript("""
    CREATE TABLE tu_cluster (cluster text primary key, units text);
    CREATE TABLE unit (module text, name text, status text);
    """)
    con.execute("INSERT INTO tu_cluster VALUES ('c1','[\"m:a\",\"m:b\"]')")
    con.executemany("INSERT INTO unit VALUES (?,?,?)",
                    [("m", "a", "matched"), ("m", "b", "matched")])
    agg = scan(con, min_members=2)
    out_path = Path("/tmp/opencode/tu_self.json")
    res = apply(con, agg, out_path)
    failures = []
    if res["tu_clusters"] != 1:
        failures.append(f"clusters: {res}")
    if not out_path.is_file():
        failures.append("manifest not written")
    con.close()
    return {"self_test": "ok" if not failures else "fail", "failures": failures,
            "clusters": res["tu_clusters"]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--min-members", type=int, default=2)
    ap.add_argument("--out", default=str(DEFAULT_OUT))
    ap.add_argument("--verify", action="store_true",
                    help="run install_units --check on the emitted manifest")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        print(__import__("json").dumps(_self_test()))
        return 0
    con = _connect()
    try:
        if a.apply:
            t0 = __import__("time").time()
            agg = scan(con, min_members=a.min_members)
            out = {"scan_s": round(__import__("time").time() - t0, 2)}
            out.update(apply(con, agg, Path(a.out)))
            if a.verify:
                import subprocess as _sp  # noqa: PLC0415
                proc = _sp.run([sys.executable, str(ROOT / "tools" / "install_units.py"),
                                "--manifest", a.out, "--check"],
                               cwd=str(ROOT), capture_output=True, text=True, timeout=1800)
                out["verify_rc"] = proc.returncode
                out["verify_tail"] = (proc.stdout + proc.stderr)[-800:]
            print(__import__("json").dumps(out))
        if a.stats or not a.apply:
            try:
                r = con.execute("SELECT COUNT(*) n FROM tu_manifest").fetchone()
                print(__import__("json").dumps(dict(r)))
            except sqlite3.Error as exc:
                print(__import__("json").dumps({"error": str(exc)}))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))