#!/usr/bin/env python3
"""Single deterministic gate for the project.

    python3 tools/verify.py            # full gate
    python3 tools/verify.py --quick    # skip the link/hash check

Every check fails loudly at the earliest point it can:
  1. config.yml/build.sha1 still describe the shipped bytes (gen_config --check)
  2. splits.txt/symbols.txt are consistent with the DOL (dtk split --no-update)
  3. the ninja graph regenerates without error
  4. every object builds and the DOL + RELs link
  5. all 23 output hashes equal the shipped files
  6. the database reflects the current split

Exit status is non-zero if any step fails; the failing step is named.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DTK = ROOT / "build" / "tools" / "bin" / "dtk"
PY = sys.executable


def step(name: str, cmd: list[str], cwd: Path = ROOT) -> None:
    print(f"== {name}", flush=True)
    proc = subprocess.run(cmd, cwd=str(cwd))
    if proc.returncode != 0:
        print(f"FAILED: {name} (exit {proc.returncode})", file=sys.stderr)
        sys.exit(proc.returncode)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--quick", action="store_true")
    args = ap.parse_args(argv)

    step("config is derived from the shipped bytes", [PY, "tools/gen_config.py", "--check"])
    step("split config is consistent (no rewrites)", [
        str(DTK), "dol", "split", "--no-update",
        "config/GF7E01/config.yml", "build/GF7E01",
    ])
    step("m2c context", [PY, "tools/ctx_gen.py"])
    step("split objects' .comment arrays agree with their symbol tables",
         [PY, "tools/comment_fix.py", "--check", "build/GF7E01/obj/*.o"])
    step("configure", [PY, "configure.py"])
    step("build", ["ninja"])
    if not args.quick:
        step("hashes", [str(DTK), "shasum", "-q", "-c", "config/GF7E01/build.sha1"])
    step("database sync", [PY, "tools/db.py", "sync"])
    step("candidate factory self-test",
         [PY, "tools/candidate_factory.py", "--self-test"])
    step("factory ops self-test", [PY, "tools/factory_ops.py", "--self-test"])
    step("monkey factory self-test", [PY, "tools/monkey_factory.py", "--self-test"])
    step("factory watch self-test", [PY, "tools/factory_watch.py", "--self-test"])
    step("mcp manifest", [PY, "tools/db.py", "mcp-sync"])
    step("mcp server", [PY, "tools/mcp/selftest.py"])
    step("progress", [PY, "configure.py", "progress"])
    print("VERIFY OK")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
