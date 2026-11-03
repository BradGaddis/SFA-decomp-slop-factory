#!/usr/bin/env python3
"""w_jt5: record a finding in the project database.

    python3 tools/w_jt5_finding.py <topic> <claim> <evidence> [--confidence high]

Kept separate from tools/knowledge.py so a wave can write rows without touching an
existing tool; the schema is the one scratch/data/project.db already uses.
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("topic")
    ap.add_argument("claim")
    ap.add_argument("evidence")
    ap.add_argument("--confidence", default="high")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute("insert into finding (ts, topic, claim, evidence, confidence) "
                 "values (?,?,?,?,?)",
                 (time.time(), a.topic, a.claim, a.evidence, a.confidence))
    conn.commit()
    print(f"finding {a.topic}: recorded")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
