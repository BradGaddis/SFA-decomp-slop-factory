#!/usr/bin/env python3
"""The retail split-object path is `build/GF7E01/<module>/obj/<unit>.o`.

`build/GF7E01/obj/<unit>.o` is *main's* layout: 5,160 objects sit there, and every REL
module keeps its own directory (`build/GF7E01/mbg0/obj/`, `build/GF7E01/m4/obj/`, ...). A
tool that constructs the main path for a REL unit names a file that does not exist, which is
how the mbg lane's first `dtk_run elf disasm` call failed and why the wave hand-derived a
disassembly harness. `match.retail_obj` is the one resolver; these cases pin it, pin the
documents, and pin `pool_sym --report`, which is the pool lane's only intermediate signal.
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import match
import pool_sym


def check_retail_obj_resolves_a_qualified_rel_unit():
    path = match.retail_obj("mbg0:fn_19_8580")
    assert path.is_file(), path
    assert path.parent.parent.name == "mbg0", path
    assert path.name == "fn_19_8580.o"


def check_retail_obj_resolves_a_bare_rel_stem():
    """A manifest row or a ledger column often carries the stem without its module."""
    path = match.retail_obj("fn_19_8580")
    assert path.is_file() and path.parent.parent.name == "mbg0", path
    main = match.retail_obj("fn_801595B8")
    assert main.is_file() and main.parent == match.BUILD / "obj", main


def check_retail_obj_is_loud_about_a_missing_unit():
    try:
        match.retail_obj("fn_19_DOES_NOT_EXIST")
    except FileNotFoundError as exc:
        assert "build/GF7E01/[<module>/]obj/<unit>.o" in str(exc), exc
    else:
        raise AssertionError("a missing unit resolved to a path")


def check_the_canonical_pattern_is_documented_where_tools_quote_it():
    for name in ("insn_seq.py", "mbg_pool_ladder.py", "pool_sym.py"):
        text = (match.ROOT / "tools" / name).read_text()
        assert "build/GF7E01/[<module>/]obj" in text or "<module>/obj" in text, name


def check_pool_sym_derives_the_module_obj_path():
    cand = Path("build/GF7E01/mbg0/src/fn_19_8580.o")
    assert pool_sym.retail_path_for(cand) == Path("build/GF7E01/mbg0/obj/fn_19_8580.o")
    main = Path("build/GF7E01/src/fn_801595B8.o")
    assert pool_sym.retail_path_for(main) == Path("build/GF7E01/obj/fn_801595B8.o")


def check_pool_sym_refusal_still_names_the_pool_state():
    """A 93.10 % body must not read as "0/29 words" just because pool_sym refuses to retarget."""
    import os
    import match
    from unit_sections import parse_flags
    root = match.ROOT / "scratch" / "work" / "w_tool4"
    body = root / "bodies" / "8580.c"
    assert body.is_file(), body
    import mbg_pool_ladder as L
    seeded = L.seed("mbg0:fn_19_8580", str(body), root / "seed" / "t_report.c")
    obj = root / "probe" / "report_8580.o"
    os.environ.setdefault("SFA_NO_RECORD", "1")
    try:
        ok, log, _used = match.build_like_install(
            seeded, obj, "GC/1.3",
            match.with_module_flags("mbg0", parse_flags("-O4,p -sdata 0 -sdata2 0")),
            match.unit_paths("mbg0", "fn_19_8580")["retail"])
        assert ok, log[-400:]
        diag = pool_sym.diagnose(obj, match.unit_paths("mbg0", "fn_19_8580")["retail"])
        assert diag["text_words_equal"] == 27 and diag["text_words"] == 29, diag
        assert diag["text_equal"] is False
        assert diag["pool_shape"].startswith("section base"), diag
        assert diag["private_symbols"] and diag["private_symbols"][0]["bytes_match"] is True
        # The write path must still refuse: the near miss is visible, the bar is not lowered.
        proc = subprocess.run([sys.executable, str(match.ROOT / "tools" / "pool_sym.py"),
                               str(obj), str(match.unit_paths("mbg0", "fn_19_8580")["retail"])],
                              capture_output=True, text=True)
        # The write path may REFUSE (the near miss is visible, the bar is not lowered) or
        # retarget by name while saying the code still differs - the latter is the documented
        # behaviour since the (type, symbol) pairing landed (defect #1062), and refusing there
        # deadlocked every object whose relocations moved. What must never happen is a silent
        # success that claims the .text matched, so assert THAT.
        out = (proc.stdout or "") + (proc.stderr or "")
        assert proc.returncode in (0, 1), proc
        assert "differs" in out, out
        assert ".text byte 0x" in out or "still differs from retail" in out, out
        assert "text now equals retail" not in out.lower(), out
    finally:
        seeded.unlink(missing_ok=True)
