#!/usr/bin/env python3
"""Regression gates for the measurement/gating defects recorded in the `toolfix` table.

Every file in this directory named `test_*.py` is a reproducer kept as a test: each
`check_*` callable is one case. A case passes when it returns (or asserts), fails on
AssertionError, and is an error on anything else. Exit status is non-zero on any failure, so
this is the one command a later change has to keep green:

    python3 scratch/tests/run.py            # every reproducer
    python3 scratch/tests/run.py bss asm    # only files whose name contains a substring

The point of the directory is that a defect is not "fixed" by editing a tool: it is fixed
when a test that failed before the edit passes after it.
"""
from __future__ import annotations

import importlib.util
import os
import sys
import tempfile
import traceback
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
TOOLS = ROOT / "tools"
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(TOOLS / "mcp"))

# The project works in scratch/, never in /tmp or /var/tmp. Routing tempfile here means a
# reproducer cannot leave compiler scratch outside the tree.
_TMP = ROOT / "scratch" / "tmp" / "tests"
_TMP.mkdir(parents=True, exist_ok=True)
tempfile.tempdir = str(_TMP)


def _load(path: Path):
    spec = importlib.util.spec_from_file_location(f"sfa_test_{path.stem}", path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)          # a broken reproducer is an error, not a skip
    return mod


def _suite_lock():
    """One suite at a time.

    Every reproducer uses fixed fixture paths under scratch/tmp/tests, so two concurrent runs
    clobber each other's objects. That happened: a commit-time run overlapped a background run
    and reported two failures in the .bss/.sbss reproducers that were fixture collisions, not
    regressions. A stale lock (dead owner) is reclaimed so a killed run cannot wedge the suite.
    """
    path = _TMP / ".suite.lock"
    for _ in range(2):
        try:
            fd = os.open(path, os.O_CREAT | os.O_EXCL | os.O_WRONLY, 0o644)
        except FileExistsError:
            try:
                owner = int(path.read_text().strip() or 0)
            except (OSError, ValueError):
                owner = 0
            if owner > 0 and Path(f"/proc/{owner}").exists() and owner != os.getpid():
                print(f"refused: another test suite is running (pid {owner}); "
                      f"fixtures are shared. Wait for it.", file=sys.stderr)
                return None
            path.unlink(missing_ok=True)
            continue
        os.write(fd, str(os.getpid()).encode())
        os.close(fd)
        return path
    return None


def main(argv: list[str]) -> int:
    lock = _suite_lock()
    if lock is None:
        return 2
    try:
        return _run(argv)
    finally:
        lock.unlink(missing_ok=True)


def _run(argv: list[str]) -> int:
    filters = [a for a in argv if not a.startswith("-")]
    files = sorted(HERE.glob("test_*.py"))
    if filters:
        files = [f for f in files if any(x in f.stem for x in filters)]
    if not files:
        print("no test files matched", file=sys.stderr)
        return 2
    passed = failed = 0
    failures: list[str] = []
    for path in files:
        try:
            mod = _load(path)
        except Exception:
            failed += 1
            failures.append(f"{path.name}: import error\n{traceback.format_exc()}")
            print(f"ERROR {path.name} (import)")
            continue
        cases = [(n, getattr(mod, n)) for n in sorted(vars(mod))
                 if n.startswith("check_") and callable(getattr(mod, n))]
        if not cases:
            failures.append(f"{path.name}: no check_* case (a test file must assert something)")
            failed += 1
            continue
        for name, fn in cases:
            label = f"{path.stem}:{name}"
            try:
                fn()
            except AssertionError as exc:
                failed += 1
                failures.append(f"{label}: {exc}")
                print(f"FAIL  {label}: {exc}")
            except Exception:
                failed += 1
                failures.append(f"{label}: error\n{traceback.format_exc()}")
                print(f"ERROR {label}")
            else:
                passed += 1
                print(f"ok    {label}")
    print(f"\n{passed} passed, {failed} failed")
    if failures:
        print("\n--- failures ---")
        for f in failures:
            print(f)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
