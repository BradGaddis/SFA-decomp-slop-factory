#!/usr/bin/env python3
"""An orphan object must not make the gate image look stale.

Measured: a drain refused five verified units with

    FAILED: gate image is stale
    build/GF7E01/main.elf was written 23:39:03 but 00:51:34 is newer
    (build/GF7E01/mb05/src/fn_17_40B4.o)

That object's source had already been swept as stale by `sweep_stale_sources`, so nothing
could ever rebuild it - it was a leftover from a concurrent wave, not an input. ninja
correctly did not relink, the object stayed newer than the image, and the staleness check
counted every file under `build/` as an input.

An object counts only when the source that produces it still exists. Anything outside the
`src/` tree (linker stubs, `_prolog.o`) is still counted, so the check stays conservative
where a source cannot be named.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import install_units  # noqa: E402

TMP = ROOT / "scratch" / "tmp" / "tests" / "orphan_object"


def _tree() -> tuple[Path, Path]:
    if TMP.exists():
        for p in sorted(TMP.rglob("*"), reverse=True):
            p.unlink() if p.is_file() else p.rmdir()
    out = TMP / "build" / "GF7E01"
    src = TMP / "src" / "GF7E01"
    (out / "mb05" / "src").mkdir(parents=True)
    (out / "src").mkdir(parents=True)
    src.mkdir(parents=True)
    (src / "mb05").mkdir(parents=True)
    return out, src


def check_a_main_object_without_its_source_is_ignored():
    out, src = _tree()
    obj = out / "src" / "gone.o"
    obj.write_bytes(b"x")
    assert install_units._object_has_source(obj, out, src) is False


def check_a_module_object_with_its_source_is_counted():
    out, src = _tree()
    (src / "mb05" / "here.c").write_text("void f(void){}")
    obj = out / "mb05" / "src" / "here.o"
    obj.write_bytes(b"x")
    assert install_units._object_has_source(obj, out, src) is True


def check_a_module_object_without_its_source_is_ignored():
    # The exact failure: build/GF7E01/mb05/src/fn_17_40B4.o with no src/GF7E01/mb05/...
    out, src = _tree()
    obj = out / "mb05" / "src" / "fn_17_40B4.o"
    obj.write_bytes(b"x")
    assert install_units._object_has_source(obj, out, src) is False


def check_a_cpp_source_counts():
    out, src = _tree()
    (src / "here2.cp").write_text("")
    obj = out / "src" / "here2.o"
    obj.write_bytes(b"x")
    assert install_units._object_has_source(obj, out, src) is True


def check_an_object_outside_the_src_tree_is_still_counted():
    # A linker stub has no derivable source; dropping it from the input set would weaken the
    # check, so it stays.
    out, src = _tree()
    obj = out / "mb05" / "_prolog.o"
    obj.write_bytes(b"x")
    assert install_units._object_has_source(obj, out, src) is True
