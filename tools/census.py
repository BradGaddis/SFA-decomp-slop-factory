#!/usr/bin/env python3
"""Classify every unit by its first failure mode, into the database.

The sweep records a percentage; this census records *why* a unit is not
matched, which is what decides the next fix:

    matched          byte-exact and promoted
    reloc-type       text matches but the compiler chose different relocation
                     kinds (SDA21 vs ADDR32 etc.), so the link would differ
    extra-data       the C object introduces sections the retail unit lacks
    data-mismatch    a section present in both differs
    text-diff        code itself differs
    compile          the lifted source does not compile under project flags
    lift             m2c could not lift the unit

    python3 tools/census.py --module main [--limit N]
"""
from __future__ import annotations

import argparse
import sys
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import sweep_par as S  # noqa: E402
from db import connect, init  # noqa: E402


def classify(r: dict) -> str:
    if r.get("ok"):
        return "matched"
    if r.get("stage") == "lift":
        return "lift"
    if r.get("stage") == "compile":
        return "compile"
    sections = r.get("sections", {})
    if sections.get(".text") != "ok":
        return "text-diff"
    if r.get("extra_sections"):
        return "extra-data"
    if r.get("reloc_types_equal") is False:
        return "reloc-type"
    return "data-mismatch"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--all", action="store_true", default=True)
    args = ap.parse_args(argv)

    conn = connect()
    init(conn)
    q = "SELECT name FROM unit WHERE module=? AND status!='matched' ORDER BY text_size"
    params: list = [args.module]
    if args.limit:
        q += f" LIMIT {args.limit}"
    units = [r["name"] for r in conn.execute(q, params)]
    print(f"{len(units)} units", flush=True)

    counts: Counter = Counter()
    with ProcessPoolExecutor(max_workers=12) as pool:
        futures = {pool.submit(S.work, (args.module, u, "GC/2.6")): u for u in units}
        for i, fut in enumerate(futures, 1):
            r = fut.result()
            kind = classify(r)
            counts[kind] += 1
            u = futures[fut]
            conn.execute("UPDATE unit SET notes=? WHERE module=? AND name=?", (kind, args.module, u))
            if i % 200 == 0:
                conn.commit()
                print(f"[{i}/{len(units)}] {dict(counts)}", flush=True)
    conn.commit()
    print(dict(counts))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
