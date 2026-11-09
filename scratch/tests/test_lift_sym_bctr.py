#!/usr/bin/env python3
"""m2c must lift `.sym NAME, global` branch targets and name the table a bctr wants.

Journal defects (`w_clone_tool` 10/11): the three-unit mbg0/mbg1/mbg2 fn_19_*1DEC family is
blocked because (a) dtk spells in-.text branch targets as `.sym NAME, global`, which m2c
reads as a global reference so a branch to it dies with "Cannot find branch target
lbl_19_text_1E90", and (b) the bctr whose CTR is a struct-field load names neither the
address nor the table it wants. The wrapper rewrites `.sym NAME, global` to `NAME:`, and the
bctr failure now says the exact address and the inferred table.
"""
from __future__ import annotations

import os
import subprocess
import sys
import tempfile
from pathlib import Path

import match as M

ROOT = Path(__file__).resolve().parents[2]
TOOLS = ROOT / "tools"
ASM = ROOT / "build" / "GF7E01" / "mbg0" / "asm" / "fn_19_1DEC.s"
CTX = ROOT / "build" / "GF7E01" / "ctx.h"

_output = None


def _m2c_output() -> str:
    global _output
    if _output is None:
        # ctx.h is a generated build artifact (tools/ctx_gen.py). It is not committed, so a
        # fresh checkout made this reproducer fail with "No such file or directory" - a test
        # that depends on a manual step is a test that will be red for the next person.
        if not CTX.is_file():
            import ctx_gen
            ctx_gen.main(["--out", str(CTX)])
        d = Path(tempfile.mkdtemp(prefix="lift-"))
        normalized = M.normalize_dtk_sym_labels(ASM.read_text())
        tmp = d / "fn_19_1DEC.sym.s"
        tmp.write_text(normalized)
        proc = subprocess.run(
            [sys.executable, "-m", "m2c", "-t", "ppc-mwcc", "--valid-syntax",
             "--context", str(CTX), str(tmp)],
            capture_output=True, text=True, cwd=str(ROOT),
            env={**os.environ, "PYTHONPATH": str(TOOLS)})
        _output = (proc.stdout or "") + (proc.stderr or "")
    return _output


def check_dtk_sym_labels_become_labels():
    raw = ASM.read_text()
    assert ".sym lbl_19_text_1E90, global" in raw, "test asm must carry the .sym spelling"
    out = M.normalize_dtk_sym_labels(raw)
    assert ".sym lbl_19_text_1E90" not in out or ", global" not in out
    # No .sym directive survives; the branch target is now a plain label.
    assert not any(line.strip().startswith(".sym ") for line in out.splitlines()), \
        "a .sym directive survived normalization"
    assert "lbl_19_text_1E90:" in out, "the branch target must become a colon label"


def check_sym_fix_gets_past_branch_target():
    out = _m2c_output()
    assert "Cannot find branch target lbl_19_text_1E90" not in out, \
        f"the .sym rewrite did not stop the branch-target failure:\n{out[-800:]}"
    assert "Decompilation failure" in out, "without the .sym miss, m2c still fails (on bctr)"


def check_bctr_failure_names_address_and_table():
    out = _m2c_output()
    assert "0x00002134" in out, f"bctr failure must name the address 0x2134:\n{out[-800:]}"
    assert "lbl_19_data_A274" in out, \
        f"bctr failure must name the jump table it wants:\n{out[-800:]}"
