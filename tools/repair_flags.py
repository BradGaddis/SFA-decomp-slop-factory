#!/usr/bin/env python3
"""Try compiler/flag profiles on near-miss units and keep the winners.

Units that already compile and score high often differ only because the
original TU used a different optimization profile. For every candidate this tool
compiles the lifted source under each pinned compiler and each flag profile,
keeps any combination that reaches a byte-identical `.text`, records the flags
in config/GF7E01/unit_flags.json (consumed by configure.py) and promotes the
unit through the normal link gate.

    python3 tools/repair_flags.py --module main --min-pct 85 --limit 100
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import promote_tus as P  # noqa: E402
from flag_probe import PROFILES  # noqa: E402
from db import connect, init  # noqa: E402

FLAGS_PATH = ROOT / "config" / "GF7E01" / "unit_flags.json"


def load_flags() -> dict[str, list[str]]:
    return json.loads(FLAGS_PATH.read_text()) if FLAGS_PATH.is_file() else {}


def save_flags(flags: dict[str, list[str]]) -> None:
    FLAGS_PATH.write_text(json.dumps(flags, indent=1, sort_keys=True) + "\n")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--min-pct", type=float, default=85.0)
    ap.add_argument("--limit", type=int, default=100)
    args = ap.parse_args(argv)

    conn = connect()
    init(conn)
    rows = conn.execute(
        "SELECT name, match_pct FROM unit WHERE module=? AND status!='matched' "
        "AND match_pct>=? ORDER BY match_pct DESC LIMIT ?",
        (args.module, args.min_pct, args.limit),
    ).fetchall()
    print(f"{len(rows)} near-miss units", flush=True)
    flags = load_flags()
    kept = 0
    for i, row in enumerate(rows, 1):
        unit = row["name"]
        src = M.lift(args.module, unit, M.WORK / f"rf_{unit}.c")
        if not src.is_file():
            continue
        winner = None
        for version in M.MW_VERSIONS[:4]:
            for name, extra in PROFILES.items():
                obj = M.WORK / f"rf_{unit[:16]}_{name}.o"
                ok, _ = M.build(src, obj, version, extra)
                if not ok:
                    continue
                r = M.score(args.module, unit, obj)
                if r["pct"] == 100.0 and r["sections"].get(".text") == "ok":
                    winner = (version, extra, name)
                    break
            if winner:
                break
        if not winner:
            continue
        version, extra, name = winner
        merged = list(dict.fromkeys([*flags.get(unit, []), *extra]))
        if merged:
            flags[unit] = merged
            save_flags(flags)
        P.install(args.module, unit, src)
        P.run([sys.executable, "configure.py"])
        if not P.link_ok():
            P.uninstall(args.module, unit)
            flags.pop(unit, None)
            save_flags(flags)
            P.run([sys.executable, "configure.py"])
            print(f"  {unit}: {name} matched bytes but broke the link", flush=True)
            continue
        kept += 1
        conn.execute("UPDATE unit SET status='matched', match_pct=100 WHERE module=? AND name=?",
                     (args.module, unit))
        conn.commit()
        print(f"[{i}/{len(rows)}] {unit} -> {version} {name}", flush=True)
    print(f"kept {kept}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
