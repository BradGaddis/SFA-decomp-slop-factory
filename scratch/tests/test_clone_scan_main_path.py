#!/usr/bin/env python3
"""clone_scan / fn_scan must read main's objects, not forget the whole main module.

Journal defect (`w_clone_tool` 2/3): both tools looked under `build/GF7E01<module>/obj`,
which for main is `build/GF7E01/main/obj` - a directory that does not exist, so all of
main's 4802 split objects were silently skipped and the clone lane was under-reported by
78 + 105 open units. main's objects live at `build/GF7E01/obj`.
"""
from __future__ import annotations

import clone_scan
import fn_scan
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / "build" / "GF7E01"


def check_main_objects_resolve_to_real_directory():
    assert not (BUILD / "main" / "obj").exists(), \
        "main objects are not under build/GF7E01/main/obj - the old path never exists"
    assert clone_scan.retail_obj("main", "abort") == BUILD / "obj" / "abort.o"
    assert clone_scan.retail_obj("mbg0", "fn_19_1DEC") == BUILD / "mbg0" / "obj" / "fn_19_1DEC.o"
    assert clone_scan.retail_obj("main", "abort").is_file(), \
        "main's retail object must resolve to a real file"


def check_fn_scan_uses_same_path():
    assert fn_scan.retail_obj("main", "abort") == BUILD / "obj" / "abort.o"
    assert fn_scan.retail_obj("m4", "fn_8_42A3C") == BUILD / "m4" / "obj" / "fn_8_42A3C.o"
    assert fn_scan.retail_obj("main", "abort").is_file()


def check_both_read_main():
    # A main unit the old loop never even attempted: the object is on disk at BUILD/obj.
    main_obj = clone_scan.retail_obj("main", "AlarmHandler")
    assert main_obj.is_file(), main_obj
