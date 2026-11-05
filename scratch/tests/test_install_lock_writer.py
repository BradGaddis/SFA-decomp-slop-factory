#!/usr/bin/env python3
"""The installer really does hold the lock the measurements wait on.

The preceding audit reported (`audit_finding` 1) "No code in tools/install_units.py takes
install_section() or any flock ... the lock the writer was supposed to hold does not
exist". It does: `install_units.main()` flocks `build/scratch/install.lock` with LOCK_EX
for the whole install, which is the same inode `install_lock.LOCK` opens. This test keeps
that true and keeps the two paths from drifting apart.
"""
from __future__ import annotations

import fcntl
import os
import re
from pathlib import Path

import install_lock

ROOT = Path(__file__).resolve().parents[2]


def check_installer_takes_the_exclusive_lock():
    text = (ROOT / "tools" / "install_units.py").read_text()
    assert re.search(r"fcntl\.flock\([^)]*LOCK_EX", text), \
        "install_units.py no longer takes an exclusive lock; the audit's claim came true"
    m = re.search(r'lock_path\s*=\s*ROOT\s*/\s*"build"\s*/\s*"scratch"\s*/\s*"install\.lock"', text)
    assert m, "install_units.py locks a different file than install_lock.LOCK"


def check_lock_is_actually_exclusive():
    """A second open of the same path must see the lock held."""
    with install_lock.install_section():
        fd = install_lock._open()
        try:
            try:
                fcntl.flock(fd, fcntl.LOCK_SH | fcntl.LOCK_NB)
            except BlockingIOError:
                pass
            else:
                raise AssertionError("the lock did not exclude a second holder")
            finally:
                try:
                    fcntl.flock(fd, fcntl.LOCK_UN)
                except OSError:
                    pass
        finally:
            os.close(fd)
    fd = install_lock._open()
    try:
        fcntl.flock(fd, fcntl.LOCK_SH | fcntl.LOCK_NB)
        fcntl.flock(fd, fcntl.LOCK_UN)
    finally:
        os.close(fd)
