#!/usr/bin/env python3
"""The hash gate must never certify an image the build did not write.

Measured failure this guards: two `static` definitions (`stateReady_8013DA90`,
`GetTypeCallback_8013A54C`) broke the link, but an older `main.dol` stayed on disk and all
23 hashes passed against bytes no build produced. Three installs were reported "gated
green" while `ninja` could not produce a DOL at all.

`_stale_image()` compares the image against the inputs it is built from: sources, the
registered recipes, the splits, and the objects the link consumes. Generated bookkeeping
(report.json, config.json) is deliberately excluded so a report run cannot look stale.
"""
from __future__ import annotations

import os
import tempfile
from pathlib import Path

import install_units as IU


def _touch(path: Path, when: float) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("x")
    os.utime(path, (when, when))


def _with_root(tmp: Path, version: str = "GF7E01"):
    """Run _stale_image against a temporary tree instead of the real one."""
    real_root, real_version = IU.ROOT, IU.VERSION
    IU.ROOT, IU.VERSION = tmp, version
    return real_root, real_version


def check_a_fresh_image_is_not_stale():
    with tempfile.TemporaryDirectory() as d:
        tmp = Path(d)
        out = tmp / "build" / "GF7E01"
        _touch(tmp / "src" / "GF7E01" / "a.c", 1000)
        _touch(out / "obj" / "a.o", 1001)
        _touch(out / "main.dol", 2000)
        _touch(out / "main.elf", 2000)
        saved = _with_root(tmp)
        try:
            assert IU._stale_image() is None, IU._stale_image()
        finally:
            IU.ROOT, IU.VERSION = saved


def check_an_image_older_than_a_source_is_stale():
    with tempfile.TemporaryDirectory() as d:
        tmp = Path(d)
        out = tmp / "build" / "GF7E01"
        _touch(out / "main.dol", 1000)
        _touch(tmp / "src" / "GF7E01" / "later.c", 2000)
        saved = _with_root(tmp)
        try:
            stale = IU._stale_image()
            assert stale is not None, "a source newer than the image must be stale"
            image, _when, newer, _nwhen = stale
            assert image.endswith("main.dol"), image
            assert newer.endswith("later.c"), newer
        finally:
            IU.ROOT, IU.VERSION = saved


def check_an_image_older_than_an_object_is_stale():
    """The link consumes objects; a new object with an old image means no relink."""
    with tempfile.TemporaryDirectory() as d:
        tmp = Path(d)
        out = tmp / "build" / "GF7E01"
        _touch(out / "main.dol", 1000)
        _touch(out / "obj" / "b.o", 1500)
        saved = _with_root(tmp)
        try:
            assert IU._stale_image() is not None
        finally:
            IU.ROOT, IU.VERSION = saved


def check_a_missing_image_is_not_reported_as_stale():
    """The build itself reports a missing image; staleness is a different failure."""
    with tempfile.TemporaryDirectory() as d:
        tmp = Path(d)
        _touch(tmp / "src" / "GF7E01" / "a.c", 2000)
        saved = _with_root(tmp)
        try:
            assert IU._stale_image() is None
        finally:
            IU.ROOT, IU.VERSION = saved


def check_config_json_and_report_do_not_make_a_fresh_image_stale():
    with tempfile.TemporaryDirectory() as d:
        tmp = Path(d)
        out = tmp / "build" / "GF7E01"
        _touch(out / "main.dol", 1000)
        _touch(out / "config.json", 5000)
        _touch(out / "report.json", 5000)
        saved = _with_root(tmp)
        try:
            assert IU._stale_image() is None, "generated bookkeeping is not a build input"
        finally:
            IU.ROOT, IU.VERSION = saved
