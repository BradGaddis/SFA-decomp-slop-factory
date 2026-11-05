#!/usr/bin/env python3
"""Why a cluster's assembled TU will not compile - one line per cluster.

The lane's bottleneck is not scoring but getting 2-3 m2c lifts and an installed
source into one compilation unit when the pieces were written independently: the
same global declared twice with different types, a struct that one member sizes
and another leaves open, an `sp` m2c could not resolve. Those failures are
textual and mechanical, so they are worth classifying in bulk rather than
rediscovering per cluster.

    python3 tools/w_tu2_why.py --limit 60
    python3 tools/w_tu2_why.py --cluster main:fn_8018E670
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
import w_tu2_auto as A  # noqa: E402

ERR = re.compile(r"#\s+(\d+): (.+)")
NOTE = re.compile(r"#\s+Error:\s+(.+)")


def first_error(log: str) -> tuple[str, str]:
    lines = log.splitlines()
    for i, line in enumerate(lines):
        if "Error:" in line and i + 1 < len(lines):
            msg = lines[i + 1].strip()
            src = lines[i - 1].strip() if i else ""
            return (msg or line.strip(), src)
    for line in lines:
        if "Error" in line:
            return (line.strip(), "")
    return ("", "")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cluster", default="")
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p -Cpp_exceptions on")
    a = ap.parse_args(argv)
    clusters = [a.cluster] if a.cluster else None
    if clusters is None:
        entries = [e for e in json.loads(
            Path("/tmp/opencode/tu_small.json").read_text()) if e["bytes"] > 0]
        entries.sort(key=lambda e: e["bytes"])
        clusters = [e["cluster"] for e in entries][:a.limit]
    kinds: Counter = Counter()
    for cl in clusters:
        info = A.build_cluster(cl)
        if info["missing"]:
            print(f"no-lift   {cl}: missing {info['missing'][:2]}")
            kinds["no-lift"] += 1
            continue
        obj = Path("/var/tmp/w_tu2/why.o")
        ok, log = M.build(info["src"], obj, a.compiler, a.flags.split())
        if ok:
            print(f"OK        {cl}")
            kinds["ok"] += 1
            continue
        err, src = first_error(log)
        kinds[err[:50]] += 1
        print(f"ERR       {cl}: {err[:90]}")
    print("\n--- kinds")
    for k, v in kinds.most_common(20):
        print(f"{v:4d} {k}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
