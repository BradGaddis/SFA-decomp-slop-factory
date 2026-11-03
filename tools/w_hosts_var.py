#!/usr/bin/env python3
"""w_hosts_var.py - stage spelling variants of one host and score them together.

Each variant is written as <unit>@@<tag>.cp so w_hosts_bench reports them side by
side against the same retail object.  The point is to spend one compile round
trip on several ways of saying the same statement instead of one.

    stage(unit, {tag: (prelude, body)}, externs=...)
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))
from w_hosts_lib import BASE_EXTERNS, write_cpp, with_free  # noqa: E402


def stage(unit: str, variants: dict, externs: str = "", out="/var/tmp/w_hosts/v"):
    d = Path(out)
    d.mkdir(parents=True, exist_ok=True)
    for f in d.glob(f"{unit}@@*"):
        f.unlink()
    made = []
    for tag, spec in variants.items():
        prelude, body = spec if isinstance(spec, tuple) else ("", spec)
        p = d / f"{unit}@@{tag}.cp"
        p.write_text((BASE_EXTERNS + externs) and "")
        write_cpp(d, f"{unit}@@{tag}", BASE_EXTERNS + externs,
                  with_free(body), prelude)
        made.append(d / f"{unit}@@{tag}.cp")
    return made
