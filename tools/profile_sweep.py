#!/usr/bin/env python3
"""Search optimization profiles for units whose code almost matches.

For every unmatched unit this compiles the lifted source under a small matrix of
CodeWarrior profiles and keeps the first one whose `.text`, extra sections and
relocation kinds all match retail. Winning flags are recorded per unit so
configure.py reproduces them, and the unit is then installed through the normal
link gate.

    python3 tools/profile_sweep.py --module main --workers 12
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sweep_par as S  # noqa: E402
from db import connect, init  # noqa: E402

FLAGS_PATH = ROOT / "config" / "GF7E01" / "unit_flags.json"
PROFILES = [
    ("base", []),
    ("pool", ["-str", "reuse,pool,readonly"]),
    ("deferred", ["-inline", "deferred"]),
    ("nodeferred", ["-inline", "nodeferred"]),
    ("lmw", ["-use_lmw_stmw", "on"]),
    ("o4", ["-O4,p"]),
    ("o3", ["-O3,p"]),
    ("size", ["-O4,s"]),
]


def work(task: tuple[str, str]) -> dict:
    module, unit = task
    text = S.lift_text(module, unit)
    if text is None:
        return {"unit": unit, "stage": "lift"}
    retail = M.unit_paths(module, unit)["retail"]
    rc = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
    base_extra = ["-Cpp_exceptions", "on"] if " extab " in rc else []
    src = M.WORK / f"ps_{unit}.c"
    obj = M.WORK / f"ps_{unit}.o"
    for name, extra in PROFILES:
        src.write_text('#include "types.h"\n\n' + text)
        ok, _ = M.build(src, obj, "GC/2.6", base_extra + extra)
        if not ok:
            fixed = M.autofix_compile('#include "types.h"\n\n' + text, "GC/2.6",
                                      base_extra + extra)
            src.write_text(fixed)
            ok, _ = M.build(src, obj, "GC/2.6", base_extra + extra)
            if not ok:
                continue
        r = M.score(module, unit, obj)
        if r["pct"] == 100.0 and r["sections"].get(".text") == "ok" \
                and r.get("promotable", False):
            return {"unit": unit, "profile": name, "extra": extra,
                    "base_extra": base_extra, "src": str(src)}
    return {"unit": unit, "stage": "no-match"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--workers", type=int, default=12)
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)

    conn = connect()
    init(conn)
    q = "SELECT name FROM unit WHERE module=? AND status!='matched'"
    if args.limit:
        q += f" LIMIT {args.limit}"
    units = [r["name"] for r in conn.execute(q, (args.module,))]
    print(f"{len(units)} units", flush=True)

    flags = json.loads(FLAGS_PATH.read_text()) if FLAGS_PATH.is_file() else {}
    winners = []
    with ProcessPoolExecutor(max_workers=args.workers) as pool:
        futures = {pool.submit(work, (args.module, u)): u for u in units}
        for i, fut in enumerate(as_completed(futures), 1):
            r = fut.result()
            if "profile" in r:
                winners.append(r)
            if i % 200 == 0:
                print(f"[{i}/{len(units)}] winners={len(winners)}", flush=True)
    print(f"{len(winners)} profile winners")

    import promote_tus as P
    kept = 0
    for w in winners:
        unit = w["unit"]
        merged = list(dict.fromkeys([*w["base_extra"], *w["extra"]]))
        if merged != flags.get(unit):
            flags[unit] = merged
            FLAGS_PATH.write_text(json.dumps(flags, indent=1, sort_keys=True) + "\n")
        P.install(args.module, unit, Path(w["src"]))
        P.run([sys.executable, "configure.py"])
        if P.link_ok():
            kept += 1
            conn.execute("UPDATE unit SET status='matched', match_pct=100 WHERE module=? AND name=?",
                         (args.module, unit))
            conn.commit()
        else:
            P.uninstall(args.module, unit)
            flags.pop(unit, None)
            FLAGS_PATH.write_text(json.dumps(flags, indent=1, sort_keys=True) + "\n")
    P.run([sys.executable, "configure.py"])
    P.run(["ninja"])
    print(f"kept {kept} of {len(winners)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
