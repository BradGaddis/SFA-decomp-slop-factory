#!/usr/bin/env python3
"""`dtk dol diff`'s messages must classify, and the iteration must not touch the tree.

The defect this guards is the one the wave was created for: dtk aborts on the first structural
error, so one run reports one symbol and the size of the problem stays unknown. A driver is
only worth its iteration if it recognises *every* message dtk can emit; an unrecognised line
that is quietly skipped would make the inventory look converged when it is not.

The four shapes below are the ones this tree actually produced, each taken verbatim from
dtk 1.8.4 (the fragments are the literals in the binary), including the two-line data mismatch
whose continuation is prefixed `ERROR` like the first line. The last case is a warning that is
not a symbol defect at all: dtk cannot place an ELF STT_FILE symbol at address 0 and says
`Failed to find section containing address 0x00000000 in file <unit>.c`, one per compiled
object. Treating those as blockers would inflate the count by one per C file in the link.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import dtk_diff as D  # noqa: E402

failures: list[str] = []


def check(name: str, fn) -> None:
    try:
        fn()
        print(f"ok    {name}")
    except Exception as exc:  # noqa: BLE001 - a test reports, it does not raise
        failures.append(f"{name}: {exc}")
        print(f"FAIL  {name}: {exc}")


def check_missing_symbol() -> None:
    recs = D.parse(["ERROR Expected to find symbol lbl_80262B09 (type Object, size 0x207) "
                    "at 0x80262B09"])
    assert len(recs) == 1, recs
    r = recs[0]
    assert r["class"] == "missing_symbol", r
    assert r["symbol"] == "lbl_80262B09"
    assert r["size"] == 0x207 and r["address"] == 0x80262B09
    assert r["fatal"] is True


def check_wrong_address() -> None:
    recs = D.parse([
        "ERROR Expected to find symbol a (type Object, size 0x4) at 0x80200000",
        "ERROR Instead, found b (type Object, size 0x8)",
    ])
    assert len(recs) == 1, recs
    assert recs[0]["class"] == "wrong_address", recs[0]
    assert "Instead, found b" in recs[0]["detail"]


def check_wrong_size() -> None:
    recs = D.parse(["ERROR Size mismatch for lbl_802172E0 (type Object) at 0x802172E0: "
                    "Expected 0x29, found 0x30"])
    assert len(recs) == 1, recs
    r = recs[0]
    assert r["class"] == "wrong_size" and r["size"] == 0x29 and r["found_size"] == 0x30
    assert r["address"] == 0x802172E0


def check_data_mismatch_with_continuation() -> None:
    recs = D.parse([
        "ERROR Data mismatch for lbl_802083F8 (type Object, size 0x6) at 0x802083F8",
        "ERROR Original: 73696D3A7365",
        "ERROR Linked:   73696D3A73652F76735F636872312E63626400",
    ])
    assert len(recs) == 1, recs
    assert recs[0]["class"] == "mismatch", recs[0]
    assert "Original: 73696D3A7365" in recs[0]["detail"]
    assert "Linked:" in recs[0]["detail"]


def check_section_warning_is_not_fatal() -> None:
    recs = D.parse(["WARN Failed to find section containing address 0x00000000 in file "
                    "auto_fn_800C2570_text.cp"])
    assert len(recs) == 1, recs
    assert recs[0]["class"] == "section_not_found", recs[0]
    assert recs[0]["fatal"] is False


def check_unknown_error_is_unclassified() -> None:
    recs = D.parse(["ERROR something dtk has never said before"])
    assert recs and recs[0]["class"] == "unclassified", recs
    assert recs[0]["fatal"] is True, "an unknown ERROR must not be treated as clean"


def check_ansi_and_info_lines() -> None:
    recs = D.parse(["\x1b[32m INFO\x1b[0m Loading config.yml",
                    "\x1b[31mERROR\x1b[0m Expected to find symbol x (type Object, size 0x1) "
                    "at 0x80000000"])
    assert len(recs) == 1 and recs[0]["class"] == "missing_symbol", recs


def check_config_copy_rebases_module_paths() -> None:
    """A module's symbols.txt must stay a module's file after the rebase.

    The first version resolved `config/GF7E01/md0/symbols.txt` against the absolute CONF and
    fell back to the basename, so every REL module was diffed against the executable's symbols.
    That would have hidden every module defect and invented others.
    """
    want = ("scratch/work/w_dtkdiff/config/GF7E01/md0/symbols.txt")
    got = D._copy_path("config/GF7E01/md0/symbols.txt")
    assert got == want, got
    assert D._copy_path("config/GF7E01/symbols.txt") == \
        "scratch/work/w_dtkdiff/config/GF7E01/symbols.txt"


def check_size_mismatch_then_at_found_is_a_wrong_address() -> None:
    """dtk's other spelling: `At 0xADDR, found: NAME (type, size)` after a size mismatch.

    This is the form the tree produced on a real defect (`lbl_8038AAC0` declared at 0x8038AAC0
    while the block already holds `lbl_8038AAC4`). It is not a continuation the driver can skip:
    treating it as unknown stopped the iteration at one record and left the rest uncounted.
    """
    recs = D.parse([
        "ERROR Size mismatch for lbl_8038AAC0 (type Object) at 0x8038AAC0: Expected 0x4, found 0x0",
        "ERROR At 0x8038AAC0, found: lbl_8038AAC4 (type Object, size 0x4)",
    ])
    assert len(recs) == 1, recs
    r = recs[0]
    assert r["class"] == "wrong_address", r
    assert r["symbol"] == "lbl_8038AAC0"
    assert r["address"] == 0x8038AAC0
    assert "found: lbl_8038AAC4" in r["detail"], r["detail"]
