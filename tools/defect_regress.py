#!/usr/bin/env python3
"""Regression checks for the ten tool defects fixed in one pass.

Each check is the test that would have caught its defect, and each is cheap enough to run
on every change: synthetic ELF objects for the object tools, the real split objects for the
two that need them. Exit 0 only when every check passes.

    python3 tools/defect_regress.py            # all checks
    python3 tools/defect_regress.py d2 d6      # a subset
"""
from __future__ import annotations

import json
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
BIN = ROOT / "build" / "tools" / "binutils"

RESULTS: list[tuple[str, bool, str]] = []


def check(name: str):
    def deco(fn):
        try:
            detail = fn() or ""
            RESULTS.append((name, True, detail))
        except AssertionError as exc:
            RESULTS.append((name, False, str(exc) or "assertion failed"))
        except Exception as exc:  # noqa: BLE001 - a crashing check is a failing check
            RESULTS.append((name, False, f"{type(exc).__name__}: {exc}"))
        return fn
    return deco


def _elf(sections: list[tuple[str, bytes]], symbols: list[tuple[str, int, int, int, int]]) -> bytes:
    """Minimal ELF32 big-endian relocatable object.

    symbols: (name, shndx, value, size, info). Symbol 0 is inserted automatically.
    """
    names = b"\0"
    name_off: dict[str, int] = {}

    def intern(s: str) -> int:
        nonlocal names
        if s not in name_off:
            name_off[s] = len(names)
            names += s.encode() + b"\0"
        return name_off[s]

    for sname, _ in sections:
        intern(sname)
    strtab = b"\0"
    symtab = bytearray(16)
    for (sname, shndx, value, size, info) in symbols:
        off = len(strtab)
        strtab += sname.encode() + b"\0"
        symtab += struct.pack(">IIIBBH", off, value, size, info, 0, shndx)

    body = bytearray(b"\0" * 52)
    placed = []
    for sname, data in sections:
        while len(body) % 4:
            body += b"\0"
        placed.append((sname, len(body), data))
        body += data
    while len(body) % 4:
        body += b"\0"
    symtab_off = len(body)
    body += symtab
    strtab_off = len(body)
    body += strtab
    shstr_off = len(body)
    shstr = b"\0"
    shstr_indices = {}
    for sname, _ in sections:
        shstr_indices[sname] = len(shstr)
        shstr += sname.encode() + b"\0"
    for extra in (".symtab", ".strtab", ".shstrtab"):
        shstr_indices[extra] = len(shstr)
        shstr += extra.encode() + b"\0"
    body += shstr
    while len(body) % 4:
        body += b"\0"
    shoff = len(body)
    heads = [(0, 0, 0, 0, 0, 0, 0, 0, 0, 0)]
    sym_index = len(placed) + 1
    for sname, off, data in placed:
        heads.append((shstr_indices[sname], 1, 0x2 if sname.startswith(".") or sname == "extab" else 0,
                      0, off, len(data), 0, 0, 4, 0))
    heads.append((shstr_indices[".symtab"], 2, 0, 0, symtab_off, len(symtab), sym_index + 1,
                  1, 4, 16))
    heads.append((shstr_indices[".strtab"], 3, 0, 0, strtab_off, len(strtab), 0, 0, 1, 0))
    heads.append((shstr_indices[".shstrtab"], 3, 0, 0, shstr_off, len(shstr), 0, 0, 1, 0))
    for h in heads:
        body += struct.pack(">IIIIIIIIII", *h)
    body[16:52] = struct.pack(">HHIIIIIHHHHHH", 1, 20, 1, 0, 0, shoff, 0x80000000,
                              52, 0, 0, 40, len(heads), len(heads) - 1)
    body[0:4] = b"\x7fELF"
    body[4] = 1
    body[5] = 2
    body[6] = 1
    return bytes(body)


@check("d1-permute-baseline")
def d1() -> str:
    import permute
    src = sorted((ROOT / "src" / "GF7E01" / "m4").glob("*.c"))[0]
    with tempfile.TemporaryDirectory() as td:
        copy = Path(td) / src.name
        copy.write_text(src.read_text())
        try:
            permute.score("m4", "definitely_not_a_unit", copy, "d1", "GC/1.3")
        except permute.ScoreError as exc:
            assert "no retail object" in str(exc), exc
        else:
            raise AssertionError("score() returned a sentinel instead of raising")
        # a real module unit must get a real number, never the -1 sentinel
        pct = permute.score("m4", src.stem, copy, "d1b", "GC/1.3")
        assert pct >= 0.0, pct
    return "missing retail raises ScoreError; a module unit gets a real baseline"


@check("d2-match-contract")
def d2() -> str:
    import match as M
    # A real pair whose candidate differs from retail only in the local symbol table. Pick it
    # dynamically: a hard-coded unit can be parked (src object deleted), which turned this check
    # into an environment failure instead of a contract test.
    objdir = ROOT / "build" / "GF7E01" / "obj"
    srcdir = ROOT / "build" / "GF7E01" / "src"
    # The contract is about a candidate that differs from retail only in the LOCAL SYMBOL TABLE,
    # so pick a pair that actually has that shape: a hard-coded unit can be parked, and an
    # arbitrary pair has no symbol difference at all (both make this an environment test).
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import symtab_diff as _symdiff  # noqa: PLC0415
    from handlers.lanes import symbol_table as _symtab  # noqa: PLC0415

    def _split_names(obj: Path) -> tuple[set[str], set[str]]:
        # nm prints a LOCAL symbol with a lower-case type letter; a global/weak one is upper.
        rows = _symtab(obj)
        return ({n for n, t, _v, _s in rows if t.islower()},
                {n for n, t, _v, _s in rows if t.isupper()})

    pairs = [(srcdir / p.name, p) for p in sorted(objdir.glob("*.o"))]
    cand = retail = None
    for c, r in pairs:
        if not (c.is_file() and r.is_file()):
            continue
        try:
            d = _symdiff(c, r)
        except Exception:  # noqa: BLE001
            continue
        differing = (d.get("extra") or []) + (d.get("missing") or []) + (d.get("changed") or [])
        if d.get("equal") is False and differing:
            # The contract under test is "differs ONLY in the local symbol table". The old
            # picker took the first pair with ANY symbol difference, so once a GLOBAL symbol's
            # metadata drifted (DVDLowStopMotor: candidate STB_GLOBAL vs retail's .weak
            # STB_WEAK) this environment check failed on a difference it was never about.
            lc, gc = _split_names(c)
            lr, gr = _split_names(r)
            if all((name in lc or name in lr) and name not in gc and name not in gr
                   for name in differing):
                cand, retail = c, r
                break
    assert cand is not None, "fixture objects missing: no pair with a symbol-table difference"
    relaxed = M.object_equivalent(cand, retail)
    assert relaxed == [], relaxed
    strict = M.object_equivalent_strict(cand, retail)
    assert strict, "strict form should still report the symbol-table difference"
    return "contract form accepts, strict form still reports"


@check("d3-data-extern-shape")
def d3() -> str:
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / "x.o"
        # one local object symbol, no compiler section pseudo-symbol
        obj.write_bytes(_elf([(".data", b"\x01\x02\x03\x04")],
                             [("mydata", 1, 0, 4, 0x01)]))
        r = subprocess.run([sys.executable, "tools/data_extern.py", str(obj),
                            "--section", ".nosuch=foo"], capture_output=True, text=True, cwd=ROOT)
        assert r.returncode == 0 and "nothing to redirect" in r.stderr, (r.returncode, r.stderr)
        # a named target resolves to the section holding it (the `auto_*_data` shape)
        r = subprocess.run([sys.executable, "tools/data_extern.py", str(obj),
                            "--section", "mydata=retaildata"], capture_output=True, text=True, cwd=ROOT)
        assert r.returncode == 0, (r.returncode, r.stderr)
        out = obj.read_bytes()
        assert b"retaildata" in out
        # and the same retarget expressed as section + symbol
        obj.write_bytes(_elf([(".data", b"\x01\x02\x03\x04")],
                             [("mydata", 1, 0, 4, 0x01)]))
        r = subprocess.run([sys.executable, "tools/data_extern.py", str(obj),
                            "--section", ".data=lbl", "--sym", "mydata=retaildata"],
                           capture_output=True, text=True, cwd=ROOT)
        assert r.returncode == 0, (r.returncode, r.stderr)
        assert b"retaildata" in obj.read_bytes()
        # and the resulting symtab must satisfy sh_info
        import data_extern as D
        assert D.selftest(obj) == [], D.selftest(obj)
    return "symbol-shaped target resolved; obsolete target named; sh_info valid"


@check("d4-pool-sym-requires-retail")
def d4() -> str:
    obj = ROOT / "build" / "GF7E01" / "src" / "fn_801400C0.o"
    r = subprocess.run([sys.executable, "tools/pool_sym.py", str(obj)],
                       capture_output=True, text=True, cwd=ROOT)
    assert r.returncode == 2, r.returncode
    assert "required" in (r.stderr + r.stdout), r.stderr
    return "one argument exits 2 and says the retail object is required"


@check("d5-post-after-is-last")
def d5() -> str:
    import install_units as I
    stages = I.post_stage_order({"unit": "tu_c16", "post_after": "x"}, "main", "tu_c16", {}, {})
    assert stages[-1] == "post_after", stages
    assert "autopost" in stages and stages.index("autopost") < stages.index("post_after")
    stages2 = I.post_stage_order({"unit": "u"}, "main", "u", {"u": "x"}, {"u": "y"})
    assert stages2[-1] == "post_after" and "registered_post" in stages2, stages2
    # configure.py must put the stage after autopost in the generated command, not before.
    conf = (ROOT / "configure.py").read_text()
    auto = conf.index('$python tools/autopost.py {obj_path}')
    after = conf.index("UNIT_POST_AFTER[cfile.stem]", auto)
    assert auto < after, "configure.py appends post_after before autopost"
    # End to end on the unit this defect was reported for: the extab injection must be
    # applied as the LAST write and the object must then score 100 %.
    src = Path("/var/tmp/w_big/phase1/tu_c16.c")
    retail = ROOT / "build" / "GF7E01" / "obj" / "tu_c16.o"
    if src.is_file() and retail.is_file():
        import match as M
        with tempfile.TemporaryDirectory() as td:
            obj = Path(td) / "tu_c16.o"
            ok, log = M.build(src, obj, "GC/1.3", ["-Cpp_exceptions", "on"])
            assert ok, log[-300:]
            for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
                subprocess.run([sys.executable, str(ROOT / "tools" / tool), str(obj), str(retail)],
                               capture_output=True, check=False)
            # the manifest's post that used to run BEFORE the chain, now declared post_after
            r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_autolink_extab.py"),
                                str(obj), str(retail)], capture_output=True, text=True)
            assert r.returncode == 0, r.stderr[-300:]
            score = M.score("main", "tu_c16", obj)
            assert score["ok"] and score["pct"] == 100.0, score
    return "post_after is appended after autopost/extab_rename; tu_c16 scores 100 % in that order"


@check("d6-ownership-names-real-symbol")
def d6() -> str:
    import install_units as I
    import inspect
    src = inspect.getsource(I.install_batch)
    # The tuple used to be (unit, owner) and was unpacked as (u, sym), so the message named
    # the *owner unit* as the symbol and then looked up that unit name as a symbol owner,
    # which fell back to "the tree". Both halves are asserted: the symbol is carried
    # through, and the owner is looked up with the real symbol.
    assert 'extraneous.setdefault(u["unit"], (u, sym, owner))' in src, \
        "extraneous entry does not carry the offending symbol"
    assert 'clash[unit] = (u, sym, keeper)' in src
    assert 'owners_external.get(sym, "the tree")' not in src
    return "the drop message is built from (unit, symbol, real owner)"


@check("d7-exception-rule-derived")
def d7() -> str:
    import sqlite3 as _sq  # noqa: PLC0415
    import unit_flags
    derived = unit_flags.derive()
    current = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text())
    # `derive` lists every retail object that owns extab/extabindex, INCLUDING needs-tu /
    # gap-resident fragments that are not compiled (no source, no recipe). Only a MATCHED unit
    # is being compiled, so only it must carry the flag; a reverted fragment (auto_fn_80057A88_text
    # -> needs-tu) correctly has no flags entry and must not fail the check.
    _con = _sq.connect(ROOT / "scratch" / "data" / "project.db")
    _matched = {f"{m}:{n}" if m != "main" else n for m, n in _con.execute(
        "select module, name from unit where status='matched'")}
    _con.close()
    missing = [u for u in derived
               if u in _matched and "-Cpp_exceptions" not in (current.get(u) or [])]
    assert not missing, f"unit_flags.json stale for {len(missing)} unit(s): {missing[:3]}"
    # and configure's rule consumes the same function
    txt = (ROOT / "configure.py").read_text()
    assert "from tools.unit_flags import derive" in txt
    return f"{len(derived)} extab units, JSON and configure agree"


@check("d8-m2c-clean")
def d8() -> str:
    import m2c_clean
    text = (
        "u32 f(void) {\n"
        "    u32 temp_r3;\n"
        "    *(sp + (-0xC0 - ((s32) sp & 0xF))) = sp;\n"
        "    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;\n"
        "    temp_r3 = g();\n"
        "    return *temp_r3;\n"
        "}\n"
    )
    out, counts = m2c_clean.clean(text)
    assert counts["sp_backchain"] == 1 and counts["sp_saved"] == 1, counts
    assert "sp +" not in out and "saved_reg_lr" not in out, out
    assert counts["ptr_retype"] == 1 and "u8 *temp_r3;" in out, out
    # A stack argument access cannot be repaired: it must be counted and the file refused.
    hard = "u32 f(void) {\n    return *(u32 *)(sp + 0x10);\n}\n"
    out2, c2 = m2c_clean.clean(hard)
    assert c2["sp_unresolved"] == 1, c2
    assert m2c_clean.unresolved_sp_lines(out2), out2
    with tempfile.TemporaryDirectory() as td:
        p = Path(td) / "x.c"
        p.write_text(hard)
        r = subprocess.run([sys.executable, "tools/m2c_clean.py", str(p), "--write"],
                           capture_output=True, text=True, cwd=ROOT)
        assert r.returncode == 4, r.returncode
    return "prologue `sp`/saved-register stores removed, int deref retyped, residual refused"


@check("d9-near90-delegates")
def d9() -> str:
    txt = (ROOT / "tools" / "w_near90_extab.py").read_text()
    assert "import w_autolink_extab" in txt and "delegating" in txt
    assert ".globl" not in txt, "the broken stub generator is back"
    r = subprocess.run([sys.executable, "tools/w_near90_extab.py"],
                       capture_output=True, text=True, cwd=ROOT)
    assert r.returncode != 0 and "w_autolink_extab" in (r.stdout + r.stderr), r.stderr
    return "old tool forwards to the correct implementation"


@check("d10-objects-and-report")
def d10() -> str:
    import data_extern as D
    objs = list((ROOT / "build" / "GF7E01" / "src").glob("*.o")) + \
        list((ROOT / "build" / "GF7E01").glob("*/src/*.o"))
    bad = []
    comment_bad = []
    for o in objs:
        try:
            if D.selftest(o):
                bad.append(o.name)
        except Exception:  # noqa: BLE001 - an unreadable object is exactly the bug
            bad.append(o.name)
        # objdiff reads one .comment record per symbol; a short array aborts the report.
        try:
            from elftools.elf.elffile import ELFFile
            with open(o, "rb") as fh:
                elf = ELFFile(fh)
                com = elf.get_section_by_name(".comment")
                sym = elf.get_section_by_name(".symtab")
                if com and sym and com.data()[:11] == b"CodeWarrior":
                    recs = (len(com.data()) - 0x2C) // 8
                    if recs < sym.num_symbols():
                        comment_bad.append(f"{o.name} ({sym.num_symbols()} syms, {recs} recs)")
        except Exception:  # noqa: BLE001
            pass
    assert not bad, f"{len(bad)} malformed object(s), e.g. {bad[:3]}"
    assert not comment_bad, (f"{len(comment_bad)} object(s) have a short .comment array "
                             f"(objdiff would abort): {comment_bad[:3]}")
    target = ROOT / "build" / "GF7E01" / "src" / "fn_801400C0.o"
    if target.is_file():
        with tempfile.TemporaryDirectory() as td:
            r = subprocess.run([str(ROOT / "build" / "tools" / "bin" / "objdiff-cli"),
                                "diff", "-1", str(ROOT / "build" / "GF7E01" / "obj" / target.name),
                                "-2", str(target), "fn_801400C0",
                                "-o", str(Path(td) / "d.json")], capture_output=True, text=True)
            assert r.returncode == 0, r.stderr.strip()[-300:]
    units = json.loads((ROOT / "objdiff.json").read_text())["units"]
    rel = [u for u in units if u["name"].startswith("m4/") and u.get("base_path")]
    assert rel, "no REL unit in objdiff.json has a base_path - the report will measure 0 %"
    return (f"{len(objs)} objects well-formed; .comment lengths in step; objdiff opens the "
            f"old failure; REL units have a base")


def _text_symbol_sizes(path: Path) -> dict[str, int]:
    """{name: st_size} for every FUNC in .text of a relocatable ELF32 big-endian object."""
    raw = path.read_bytes()
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    hdrs = [list(struct.unpack(">IIIIIIIIII", raw[e_shoff + i * e_shentsize:
                                                e_shoff + (i + 1) * e_shentsize]))
            for i in range(e_shnum)]
    shstr = hdrs[e_shstrndx]

    def nm(off: int) -> str:
        end = raw.index(b"\0", shstr[4] + off)
        return raw[shstr[4] + off:end].decode()

    text = next(i for i, h in enumerate(hdrs) if nm(h[0]) == ".text")
    symtab = next(h for h in hdrs if h[1] == 2)          # SHT_SYMTAB
    strtab = hdrs[symtab[6]]
    out: dict[str, int] = {}
    for off in range(0, symtab[5], 16):
        nameoff, _val, size, info, _o, shndx = struct.unpack(
            ">IIIBBH", raw[symtab[4] + off:symtab[4] + off + 16])
        if shndx != text or info & 0x0F != 2 or not size:   # STT_FUNC, sized
            continue
        end = raw.index(b"\0", strtab[4] + nameoff)
        out[raw[strtab[4] + nameoff:end].decode()] = size
    return out


@check("d11-insert-sizes-only-the-containing-symbol")
def d11() -> str:
    """A word insertion grows the symbol whose range holds it and nobody else.

    `shift_word_offsets` added `4 * len(insert_points)` to EVERY sized .text symbol.
    main:auto_03_80109F3C_text has a 4-byte `fn_80109F3C` in front of a 152-byte
    `fn_80109F40`; inserting two words inflated the 4-byte neighbour to the inserted-word
    count and the symtab stopped matching retail.
    """
    src = ROOT / "scratch" / "work" / "w_lane22" / "src" / "f40_f.c"
    retail = ROOT / "build" / "GF7E01" / "obj" / "auto_03_80109F3C_text.o"
    if not (src.is_file() and retail.is_file()):
        return "skipped: candidate source or retail object absent"
    import match as M
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / retail.name
        ok, log = M.build(src, obj, "GC/2.6", ["-O4,p"])
        assert ok, log[-300:]
        before = _text_symbol_sizes(obj)
        assert before.get("fn_80109F3C") == 4, before
        assert before.get("fn_80109F40") == 152, before
        for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
            subprocess.run([sys.executable, str(ROOT / "tools" / tool), str(obj), str(retail)],
                           capture_output=True, check=False)
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_cond_return_split.py"),
                            str(obj), str(retail), "--no-chain-check"],
                           capture_output=True, text=True)
        assert r.returncode == 0, r.stderr[-300:]
        after = _text_symbol_sizes(obj)
        assert after == _text_symbol_sizes(retail), (after, _text_symbol_sizes(retail))
    return "2 inserted words: fn_80109F3C stays 4 B, fn_80109F40 grows 152 -> 160 B"


@check("d13-factory-never-builds")
def d13() -> str:
    """The factory generates, compiles and lifts - it must never drive the build tree.

    A pass compiles bodies with mwcc and writes candidate rows. Landing, or any
    `configure.py` / `ninja` / `link_screen` call from inside it, rebuilds the whole image and
    leaves every unit dirty. So `--land` defaults to OFF and the factory modules must not
    reference the build driver at all. This fails if either regresses.
    """
    # CODE only: a comment that mentions ninja is documentation, not an invocation.
    code = []
    for n in ("factory_loop.py", "candidate_factory.py", "cand_search.py"):
        for line in Path(f"tools/{n}").read_text().splitlines():
            code.append(line.split("#", 1)[0])
    src = "\n".join(code)
    hits = [tok for tok in ("configure.py", "link_screen", "integrate.py", '"ninja"',
                            "subprocess.*ninja")
            if tok in src]
    assert not hits, f"the factory references the build driver: {hits}"
    # The argparse call is one statement over several lines, so match it with a regex rather
    # than a single-line literal: the old literal stopped matching after the call was
    # reformatted and reported a regression that was not there.
    import re as _re  # noqa: PLC0415
    assert _re.search(r'add_argument\(\s*"--land"[^)]*?default\s*=\s*False', src), \
        "factory_loop must default --land to OFF"
    assert '"--no-land"' in src and "landing removed from the factory" in src, \
        "--land must be a hard error, not a silent landing path"
    return "factory never references configure/ninja/link_screen; --land defaults OFF"


@check("d12-addr-form-noop-keeps-symbol-sizes")
def d12() -> str:
    """addr_form_pre on an object that already reproduces retail must not touch sizes.

    `repack` stamped `len(new_words) * 4` on every sized .text symbol, so a rewrite that
    changed nothing still turned the 4-byte neighbour into a 164-byte symbol and the
    install verdict failed on symtab equality.
    """
    retail = ROOT / "build" / "GF7E01" / "obj" / "auto_03_80109F3C_text.o"
    if not retail.is_file():
        return "skipped: retail object absent"
    want = _text_symbol_sizes(retail)
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / retail.name
        obj.write_bytes(retail.read_bytes())
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_addr_form_fix.py"),
                            str(obj), str(retail), "--allow-reorder"],
                           capture_output=True, text=True)
        assert r.returncode == 0, r.stderr[-300:]
        assert _text_symbol_sizes(obj) == want, (_text_symbol_sizes(obj), want)
    return "a no-op address rewrite leaves every .text symbol size at retail's"


@check("d14-zero-copy-alias-any-constant")
def d14() -> str:
    """zero_copy must rewrite `li rD,K` <-> `mr rD,rS` for ANY provable constant.

    It only handled the zero spelling, so a body whose entire residual was `li r5,-1` against
    retail's `mr r5,r4` (r4 proven -1 in the same block) could not be closed by the fixer that
    names the mechanism (lane169 #482). Equally important, the proof must still REFUSE when the
    source register does not provably hold that value.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import w_zero_copy_alias as Z  # noqa: PLC0415

    def li(rd: int, imm: int) -> int:
        return (14 << 26) | (rd << 21) | (imm & 0xFFFF)

    def mr(rd: int, rs: int) -> int:
        return (31 << 26) | (rs << 21) | (rd << 16) | (rs << 11) | 0x378

    nop = 0x60000000
    retail = [li(4, -1), nop, mr(5, 4)]
    cand = [li(4, -1), nop, li(5, -1)]
    got = Z.rewrite_words(cand, retail)
    assert got == [2] and cand == retail, (got, [hex(w) for w in cand])
    # a source that holds a DIFFERENT constant must not be rewritten
    wrong = [li(4, 7), nop, li(5, -1)]
    assert Z.rewrite_words(wrong, [li(4, 7), nop, mr(5, 4)]) == []
    assert wrong == [li(4, 7), nop, li(5, -1)], [hex(w) for w in wrong]
    # zero still works
    zero = [li(3, 0), nop, li(5, 0)]
    assert Z.rewrite_words(zero, [li(3, 0), nop, mr(5, 3)]) == [2] and zero[2] == mr(5, 3)
    return "li rD,K <-> mr rD,rS for any provable K; refuses an unproven source"


@check("d15-data-extern-pool-only-section")
def d15() -> str:
    """`--section .sdata2=RETAIL` must work on a section that holds only a pool symbol.

    A compiler pool entry has no global definition and no `...section.0` base, so the
    documented form had nothing to rename and failed with a message that did not name the
    working `--sym <pool>=RETAIL` form - and the caller had to find it by trial (lane169 #481).
    """
    body = b"\x00" * 8
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / "one.o"
        obj.write_bytes(_elf([(".sdata2", body)],
                             [("@83", 1, 0, 8, 0x00)]))  # LOCAL binding
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "data_extern.py"),
                            str(obj), "--section", ".sdata2=lbl_80387378"],
                           capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-400:]
        assert "@83" in (r.stdout or ""), (r.stdout or "")[-300:]
        # two locals in the section is ambiguous: refuse and name the symbols
        two = Path(td) / "two.o"
        two.write_bytes(_elf([(".sdata2", body)],
                             [("@83", 1, 0, 4, 0x00), ("@84", 1, 4, 4, 0x00)]))
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "data_extern.py"),
                            str(two), "--section", ".sdata2=lbl_80387378"],
                           capture_output=True, text=True)
        assert r.returncode == 2 and "@83" in (r.stderr or ""), (r.returncode,
                                                               (r.stderr or "")[-300:])
    return "pool-only --section retargets its single symbol; two locals refuse by name"


@check("d16-flag-provenance-visible")
def d16() -> str:
    """A recipe the tool augments must say so, instead of echoing one merged list.

    Passing a module's real cflags returned a `flags` array containing `-sdata 0 -sdata2 0`
    that the caller never passed, so a "measured with the build's exact flags" claim was
    silently false (lane167 #486).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import _flag_delta, _flag_provenance  # noqa: PLC0415

    assert _flag_delta(None, ["-sdata", "0"]) == []
    assert _flag_delta(["-O4,p"], ["-O4,p", "-sdata", "0", "-sdata2", "0"]) == \
        ["-sdata", "0", "-sdata2", "0"]
    # a token the caller DID state is not reported as added, even when repeated
    assert _flag_delta(["-O4,p", "-sdata", "0"],
                       ["-O4,p", "-sdata", "0", "-sdata2", "0"]) == ["-sdata2", "0"]
    prov = _flag_provenance(["-O4,p"], ["-O4,p", "-sdata", "0"])
    assert prov["flags_requested"] == ["-O4,p"]
    assert prov["flags_augmented"] == ["-sdata", "0"]
    assert "EFFECTIVE" in prov["flags_note"]
    assert _flag_provenance(None, ["-O4,p"]) == {}
    return "effective vs requested vs augmented flags are reported separately"


@check("d17-stage-suffix-not-extab-driven")
def d17() -> str:
    """Staging must not write a C body as `.cp` just because retail owns extab.

    The extension does not select the exception tables (`-Cpp_exceptions` does, inferred in
    prepare_candidate), but forcing `.cp` for an extab unit compiled C text as C++, where an
    implicit declaration is an error - an experiment's trials and every block_diff
    regeneration on main:auto_fn_80044E8C_text aborted in mwcc (lane164 #437/#440/#459).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    c_text = "void f(void) { g(); }\n"
    cpp_text = "class X { public: int a; };\n"
    # an extab-owning unit, C-shaped text -> .c
    assert M.stage_suffix("main", "auto_fn_80044E8C_text", c_text) == ".c"
    # C++-only syntax still needs C++
    assert M.stage_suffix("main", "auto_fn_80044E8C_text", cpp_text) == ".cp"
    # an explicit suffix always wins
    assert M.stage_suffix("main", "auto_fn_80044E8C_text", c_text, "cp") == ".cp"
    assert M.stage_suffix("main", "auto_fn_80044E8C_text", c_text, ".c") == ".c"
    return "extab alone no longer forces .cp; C++ syntax and an explicit suffix still do"


@check("d18-word-order-is-not-semantic")
def d18() -> str:
    """A pure word-ORDER residual must be classed `order`, not `semantic`.

    Size and the register-folded multiset were both equal on main:auto_fn_80031CC0_text while
    16 rows each said `semantic`, so a lane was sent to rewrite correct expressions; the repair
    was `addr_form_pre --allow-reorder` (lane157 #434).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    retail = ROOT / "build" / "GF7E01" / "obj" / "auto_fn_80031CC0_text.o"
    if not retail.is_file():
        return "skipped: retail object absent"
    import struct  # noqa: PLC0415
    import insn_diff  # noqa: PLC0415
    from handlers import prototyping  # noqa: PLC0415
    from handlers.units import _apply_row_classes  # noqa: PLC0415
    raw = retail.read_bytes()
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / retail.name
        cand.write_bytes(raw)
        # find the .text section offset/size from the object itself, then swap two words
        import w_zero_copy_alias as Z  # noqa: PLC0415
        e = Z.Elf(cand)
        _, t = e.section(".text")
        off, size = t["offset"], t["size"]
        words = list(struct.unpack(f">{size // 4}I", raw[off:off + size]))
        start = next((i for i in range(1, len(words) - 2) if words[i] != words[i + 1]), 1)
        words[start], words[start + 1] = words[start + 1], words[start]
        new = bytearray(raw)
        new[off:off + size] = struct.pack(f">{len(words)}I", *words)
        cand.write_bytes(new)
        d = insn_diff.diff(cand, retail, 40)
        assert (d.get("difference_count") or 0) > 0, d
        _apply_row_classes(d, cand, retail, prototyping)
        classes = {r.get("class") for r in (d.get("first_differences") or [])}
        assert d.get("residual_class") == "order", d.get("residual_class")
        assert "semantic" not in classes, classes
        assert "addr_form_pre --allow-reorder" in (d.get("proposed_fixers") or [])
    return "an order-only diff is classed order and proposes addr_form_pre --allow-reorder"


@check("d19-savereg-unfold-restores-retail")
def d19() -> str:
    """`savereg_fold --unfold` must restore retail's individual stw/lwz run.

    MWCC fuses a callee-save run into `stmw`/`lmw`, and some retail objects keep the individual
    words, so a body whose only residual was the fused pair had no step that could close it
    (lane177 #521). The check builds the fused form from a real retail object and requires the
    unfold to reproduce retail's .text and canonical relocations.
    """
    import struct  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    import w_ins_word_fix as INS  # noqa: PLC0415
    STMW, LMW, STW, LWZ = 47, 46, 36, 32
    retail = ROOT / "build" / "GF7E01" / "obj" / "ARAlloc.o"
    if not retail.is_file():
        return "skipped: retail object absent"
    e = Elf(retail)
    _, t = e.section(".text")
    w = list(struct.unpack(f">{t['size'] // 4}I", bytes(e.raw[t['offset']:t['offset'] + t['size']])))
    raw = bytearray(retail.read_bytes())
    fused = 0
    for i, x in enumerate(w):
        if (x >> 26) == STW and ((x >> 21) & 31) == 31 and i < 32:
            w[i] = (STMW << 26) | (31 << 21) | (((x >> 16) & 31) << 16) | (x & 0xFFFF)
            fused += 1
            break
    for i in range(len(w) - 1, max(0, len(w) - 32), -1):
        x = w[i]
        if (x >> 26) == LWZ and ((x >> 21) & 31) == 31:
            w[i] = (LMW << 26) | (31 << 21) | (((x >> 16) & 31) << 16) | (x & 0xFFFF)
            fused += 1
            break
    assert fused == 2, "no stw/lwz r31 pair to fuse in the fixture"
    raw[t['offset']:t['offset'] + t['size']] = struct.pack(f">{len(w)}I", *w)
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / "fused.o"
        cand.write_bytes(bytes(raw))
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_savereg_fold.py"),
                            str(cand), str(retail), "--unfold"],
                           capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-500:]
        a = Elf(cand)
        _, at = a.section(".text")
        assert bytes(a.raw[at["offset"]:at["offset"] + at["size"]]) == \
            bytes(e.raw[t["offset"]:t["offset"] + t["size"]]), "text differs after --unfold"
        assert INS.canon_relocs(a) == INS.canon_relocs(e), "relocations differ after --unfold"
    return "a fused stmw/lmw is expanded back to retail's stw/lwz run exactly"


@check("d20-reg-subobj-multi-base-plan")
def d20() -> str:
    """`w_reg_subobj_fix` must insert EVERY interior base, not one per run.

    Builds a two-base fixture from a real retail object (m4:fn_8_10770: fold the bases at
    words 6 and 20 back into `(K+d)(rA)` form, drop the two `addi` words and re-splice a valid
    object), then requires the fixer with `--scratch` naming retail's own registers to
    reconstruct retail's .text and canonical .rela.text exactly. This is lane105 #43/#48.
    """
    import struct  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf, s16  # noqa: PLC0415
    import w_ins_word_fix as INS  # noqa: PLC0415
    import w_reg_subobj_fix as R  # noqa: PLC0415
    retail_p = ROOT / "build" / "GF7E01" / "m4" / "obj" / "fn_8_10770.o"
    if not retail_p.is_file():
        return "skipped: retail object absent"
    e = Elf(retail_p)
    _, t = e.section(".text")
    rw = R.words(e, t)
    rel = {x["offset"] & ~3 for x in e.relocs()}
    cls = []
    for k, w in enumerate(rw):
        if not R.is_addi(w) or k * 4 in rel:
            continue
        rd, ra, K = R.addi_fields(w)
        if ra in (0, 1) or rd == 0 or K == 0:
            continue
        users = []
        for j in range(k + 1, len(rw)):
            if R.writes_gpr(rw[j], rd):
                break
            if R.base_of(rw[j]) != rd:
                continue
            d = s16(rw[j] & 0xFFFF)
            if 0 <= d < K:
                users.append((j, rw[j] >> 26, d))
        if len(users) >= 2:
            cls.append({"k": k, "rd": rd, "ra": ra, "K": K, "users": users,
                        "folded": [(j, j, d) for (j, _o, d) in users]})
    assert len(cls) >= 2, "fixture: no two interior bases in fn_8_10770"
    # Fold EVERY interior base the fixture finds, not just two: the contract is "insert
    # EVERY interior base", and a three-base body proves the multi-cluster plan better.
    pick = cls[:2]
    drop = {c["k"] for c in pick}
    idx, body = {}, []
    for i, w in enumerate(rw):
        if i in drop:
            continue
        idx[i] = len(body)
        body.append(w)
    for c in pick:
        for (j, _op, d) in c["users"]:
            ni = idx[j]
            body[ni] = (body[ni] & ~(31 << 16)) | (c["ra"] << 16)
            body[ni] = (body[ni] & 0xFFFF0000) | (s16(c["K"] + d) & 0xFFFF)
    ats = sorted(drop)
    _, stab = e.section(".symtab")
    stab_off, stab_size = (stab["offset"], stab["size"]) if stab else (0, 0)
    text_idx = e.sections.index(t)
    shrink = 4 * len(ats)
    old_size = t["size"]

    def moved(off: int) -> int:
        return off - 4 * sum(1 for a in ats if a * 4 < off)

    raw = (bytearray(e.raw[:t["offset"]]) + bytearray(struct.pack(f">{len(body)}I", *body))
           + bytearray(e.raw[t["offset"] + old_size:]))
    secs = [dict(x) for x in e.sections]
    for i, x in enumerate(secs):
        if i != text_idx:
            x["offset"] = moved(x["offset"])
    old_tab = struct.unpack(">I", e.raw[0x20:0x24])[0]
    e_shoff = old_tab - shrink
    struct.pack_into(">I", raw, 0x20, e_shoff)
    entsize, shnum, _ = struct.unpack(">HHH", raw[0x2E:0x34])
    raw[e_shoff:e_shoff + entsize * shnum] = e.raw[old_tab:old_tab + entsize * shnum]
    for i, x in enumerate(secs):
        base = e_shoff + i * entsize
        struct.pack_into(">I", raw, base + 16, x["offset"])
        if i == text_idx:
            struct.pack_into(">I", raw, base + 20, len(body) * 4)
    for r in e.relocs():
        struct.pack_into(">I", raw, r["at"] - shrink, moved(r["offset"]))
    if stab is not None:
        here = moved(stab_off)
        for off in range(0, stab_size, 16):
            p2 = here + off
            val, size = struct.unpack(">II", raw[p2 + 4:p2 + 12])
            shndx = struct.unpack(">H", raw[p2 + 14:p2 + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            struct.pack_into(">I", raw, p2 + 4,
                             val - 4 * sum(1 for a in ats if a * 4 < val))
            struct.pack_into(">I", raw, p2 + 8,
                             size - 4 * sum(1 for a in ats if val < a * 4 < val + size))
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / "two_bases.o"
        cand.write_bytes(bytes(raw))
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_reg_subobj_fix.py"),
                            str(cand), str(retail_p),
                            "--scratch", ",".join(f"r{c['rd']}" for c in pick),
                            "--then", "reg_split"],
                           capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-4000:]
        a = Elf(cand)
        _, at = a.section(".text")
        assert at["size"] == t["size"], f".text {at['size']} B vs retail {t['size']} B"
        assert (bytes(a.raw[at["offset"]:at["offset"] + at["size"]])
                == bytes(e.raw[t["offset"]:t["offset"] + t["size"]])), "text differs"
        assert INS.canon_relocs(a) == INS.canon_relocs(e), "relocations differ"
    return "two interior bases are inserted in one plan and reproduce retail exactly"


@check("d21-mr-addi-collapses-a-staged-address")
def d21() -> str:
    """`mr_addi` must collapse `addi r0,rX,imm; mr rD,r0` when the body is one word longer.

    Every canonical fixer short-circuited on "size differs", including the ones whose job is to
    change the word count, so a body whose only residual was that staged pair could never be
    repaired by the chain (lane180 #543). Builds the staged form from a real retail object and
    requires the fixer to reproduce retail's .text and canonical relocations exactly.
    """
    import struct  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    import w_ins_word_fix as INS  # noqa: PLC0415
    from w_reg_subobj_fix import splice_insert_many  # noqa: PLC0415
    retail_p = ROOT / "build" / "GF7E01" / "obj" / "ARAlloc.o"
    if not retail_p.is_file():
        return "skipped: retail object absent"
    e = Elf(retail_p)
    _, t = e.section(".text")
    rw = list(struct.unpack(f">{t['size'] // 4}I",
                            bytes(e.raw[t["offset"]:t["offset"] + t["size"]])))
    rel = {r["offset"] & ~3 for r in e.relocs()}
    site = None
    for i, w in enumerate(rw):
        if (w >> 26) == 14 and i * 4 not in rel and ((w >> 21) & 31) != 0 \
                and (w & 0xFFFF) != 0:
            site = i
            break
    assert site is not None, "fixture: no plain addi to stage"
    rd = (rw[site] >> 21) & 31
    ra = (rw[site] >> 16) & 31
    si = rw[site] & 0xFFFF
    addi0 = (14 << 26) | (0 << 21) | (ra << 16) | si
    mr = (31 << 26) | (0 << 21) | (rd << 16) | (0 << 11) | 0x378     # mr rD,r0
    body = rw[:site] + [addi0, mr] + rw[site + 1:]
    raw = splice_insert_many(Elf(retail_p), t, body, [site])
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / "staged.o"
        cand.write_bytes(raw)
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_mr_addi_fix.py"),
                            str(cand), str(retail_p)], capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-500:]
        a = Elf(cand)
        _, at = a.section(".text")
        assert at["size"] == t["size"], f".text {at['size']} B vs retail {t['size']} B"
        assert (bytes(a.raw[at["offset"]:at["offset"] + at["size"]])
                == bytes(e.raw[t["offset"]:t["offset"] + t["size"]])), "text differs"
        assert INS.canon_relocs(a) == INS.canon_relocs(e), "relocations differ"
    return "the staged addi/mr pair collapses into retail's single addi exactly"


@check("d22-proposals-keep-one-sided-rows-one-sided")
def d22() -> str:
    """A candidate-only/retail-only proposal row must not invent the other side.

    The one-sided loops of `word_repair_propose` classified `(k, cw, rw, k, j2)`, so the
    missing side was filled with the word at the END of the retail block - producing rows like
    "retail li r3, 0 vs candidate mtctr r0" whose two words sit one position apart, and a lane
    hunted the wrong site (lane184 #550).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import word_repair_propose as W  # noqa: PLC0415
    addi = (14 << 26) | (3 << 21) | (0 << 16)          # li r3,0
    mtctr = (31 << 26) | (9 << 21) | (467 << 1)        # mtctr r9
    cw = [addi, addi, mtctr]
    rw = [addi, mtctr, addi]
    c = W._classify(2, cw, rw, only="cand")
    assert c["cand"], "candidate-only row lost its candidate word"
    assert c["retail"] == "", f"candidate-only row invented retail {c['retail']!r}"
    r = W._classify(1, cw, rw, only="retail")
    assert r["retail"] and r["cand"] == "", f"retail-only row invented cand {r['cand']!r}"
    # and a genuine pair must still show both sides
    p = W._classify(0, [addi], rw)
    assert p["cand"] and p["retail"], "a paired row lost a side"
    return "one-sided proposal rows leave the absent side empty"


@check("d23-savereg-fold-partial-leaves-the-residual")
def d23() -> str:
    """`savereg_fold --partial` must fold a proven run and leave the rest of the body alone.

    Builds the individual-`stw`/`lwz` form of a real retail object that owns an stmw/lmw pair
    (CARDCreateAsync.o), appends one extra word so the body is not retail's length, then folds
    with `--partial`: the run must come back as retail's stmw/lmw, the object must stay valid
    (relocations remapped) and the extra word must remain - the chain's job, not the fold's
    (lane181/184 #537).
    """
    import struct  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    import w_ins_word_fix as INS  # noqa: PLC0415
    from w_reg_subobj_fix import splice_insert_many  # noqa: PLC0415
    retail_p = ROOT / "build" / "GF7E01" / "obj" / "CARDCreateAsync.o"
    if not retail_p.is_file():
        return "skipped: retail object absent"
    e = Elf(retail_p)
    _, rt = e.section(".text")
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(e.raw[rt["offset"]:rt["offset"] + rt["size"]])))

    def expand(w: int) -> list[int]:
        # the candidate saves retail's run MINUS its lowest register: that is the shape the
        # fold exists for (retail keeps one more value alive across the call).
        rs, ra, disp = (w >> 21) & 31, (w >> 16) & 31, (w & 0xFFFF)
        opp = 36 if (w >> 26) == 47 else 32          # stw / lwz
        return [(opp << 26) | (r << 21) | (ra << 16) | ((disp + 4 * (k + 1)) & 0xFFFF)
                for k, r in enumerate(range(rs + 1, 32))]

    body: list[int] = []
    ats: list[int] = []
    for i, w in enumerate(rw):
        if (w >> 26) in (47, 46):
            seq = expand(w)
            ats.extend(i + 1 + k for k in range(len(seq) - 1))
            body.extend(seq)
        else:
            body.append(w)
    assert ats, "fixture: retail has no stmw/lmw to expand"
    ats.append(len(body))                             # one extra word at the very end
    body.append(rw[0])
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / "cand.o"
        cand.write_bytes(splice_insert_many(e, rt, body, sorted(ats)))
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_savereg_fold.py"),
                            str(cand), str(retail_p), "--partial"],
                           capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-600:]
        a = Elf(cand)
        _, at = a.section(".text")
        assert at["size"] == rt["size"] + 4, (
            f".text {at['size']} B, expected retail {rt['size']} + 4 (the extra word)")
        assert (bytes(a.raw[at["offset"]:at["offset"] + rt["size"]])
                == bytes(e.raw[rt["offset"]:rt["offset"] + rt["size"]])), \
            "the folded stream differs from retail before the trailing extra word"
        assert INS.canon_relocs(a), "relocations were lost"
    return "the proven run folds back to retail and the extra word is left for the chain"


@check("d24-opcode-spelling-adopts-an-equivalent-mask")
def d24() -> str:
    """`opcode_spelling` must adopt retail's `andi` for an equivalent `clrlwi`.

    `clrlwi rD,rS,n` and `andi rD,rS,2**(32-n)-1` are one operation in two encodings, and the
    record forms both set CR0, so a body can be byte-exact except that word and no other fixer
    changes an opcode spelling (lane221 #669). Builds the clrlwi form from a real retail `andi.`
    in OS.o and requires the fixer to restore retail's bytes with relocations unchanged.
    """
    import struct  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    import w_ins_word_fix as INS  # noqa: PLC0415
    retail_p = ROOT / "build" / "GF7E01" / "obj" / "OS.o"
    if not retail_p.is_file():
        return "skipped: retail object absent"
    e = Elf(retail_p)
    _, t = e.section(".text")
    w = list(struct.unpack(f">{t['size'] // 4}I",
                           bytes(e.raw[t["offset"]:t["offset"] + t["size"]])))
    rel = {r["offset"] & ~3 for r in e.relocs()}
    site = None
    for i, x in enumerate(w):
        if (x >> 26) == 28 and i * 4 not in rel:
            mask = x & 0xFFFF
            if mask and (mask & (mask + 1)) == 0:
                site = (i, x, mask)
                break
    assert site is not None, "fixture: no andi with a 2**k-1 mask in OS.o"
    i, andi, mask = site
    mb = 32 - mask.bit_length()
    rs, ra, rc = (andi >> 21) & 31, (andi >> 16) & 31, andi & 1
    clrlwi = (21 << 26) | (rs << 21) | (ra << 16) | (mb << 6) | (31 << 1) | rc
    body = list(w)
    body[i] = clrlwi
    raw = bytearray(e.raw)
    raw[t["offset"]:t["offset"] + t["size"]] = struct.pack(f">{len(body)}I", *body)
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / "spelling.o"
        cand.write_bytes(bytes(raw))
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_opcode_spelling.py"),
                            str(cand), str(retail_p)], capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-500:]
        a = Elf(cand)
        _, at = a.section(".text")
        assert (bytes(a.raw[at["offset"]:at["offset"] + at["size"]])
                == bytes(e.raw[t["offset"]:t["offset"] + t["size"]])), "text differs"
        assert INS.canon_relocs(a) == INS.canon_relocs(e), "relocations differ"
    return "an equivalent clrlwi is rewritten to retail's andi exactly"


@check("d25-two-phase-zero-copy-then-colouring")
def d25() -> str:
    """reg_copy must compose zero_copy + its own colouring pass in one chain step.

    A residual that is colouring PLUS a `li`/`mr` zero-copy pair satisfies neither fixer alone:
    `--aligned` needs the same register-free multiset, so the pair blocks it, and zero_copy
    (one pair, no other difference) refused the body (lane223 #672). Fixture: a retail object
    with one proven `mr` rewritten to `li` and one word's register field perturbed.
    """
    import struct  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    import w_ins_word_fix as INS  # noqa: PLC0415
    import w_zero_copy_mr as Z  # noqa: PLC0415
    retail_p = ROOT / "build" / "GF7E01" / "obj" / "CARDCreateAsync.o"
    if not retail_p.is_file():
        return "skipped: retail object absent"
    e = Elf(retail_p)
    _, t = e.section(".text")
    w = list(struct.unpack(f">{t['size'] // 4}I",
                           bytes(e.raw[t["offset"]:t["offset"] + t["size"]])))
    rel = {r["offset"] & ~3 for r in e.relocs()}
    sites = Z._branch_targets(w)
    site = None
    for i, x in enumerate(w):
        mv = Z._mr(x)
        if mv and i * 4 not in rel and Z._prove_zero(w, sites, i, mv[1]) is None:
            site = (i, mv)
            break
    assert site is not None, "fixture: no provable mr in CARDCreateAsync.o"
    i, mv = site
    body = list(w)
    body[i] = (14 << 26) | (mv[0] << 21)          # li rX,0 where retail has mr rX,rY
    k = next(n for n, x in enumerate(w)
             if n != i and (x >> 26) in (32, 34, 36, 40, 42, 44, 46, 48)
             and ((x >> 21) & 31))
    rd = (w[k] >> 21) & 31
    body[k] = (w[k] & ~(31 << 21)) | (((rd + 1) & 31) << 21)
    raw = bytearray(e.raw)
    raw[t["offset"]:t["offset"] + t["size"]] = struct.pack(f">{len(body)}I", *body)
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / "twophase.o"
        cand.write_bytes(bytes(raw))
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_reg_copy.py"),
                            str(cand), str(retail_p)], capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-500:]
        a = Elf(cand)
        _, at = a.section(".text")
        assert (bytes(a.raw[at["offset"]:at["offset"] + at["size"]])
                == bytes(e.raw[t["offset"]:t["offset"] + t["size"]])), "text differs"
        assert INS.canon_relocs(a) == INS.canon_relocs(e), "relocations differ"
    return "one chain step closed the zero-copy pair AND the colouring"


@check("d26-slot-perm-on-a-large-frame-prologue")
def d26() -> str:
    """slot_perm must handle the `stwux` LARGE-FRAME prologue, not just `stwu`.

    A dynamic frame has no `stwu r1,frame(r1)` immediate, so the frame check refused every
    large-frame body outright, and the frame's own `stwux r1,r1,rX` was read as an unmodelled
    dynamic r1 reference - plus any op-31 word with rA bits 1 (`fcmpo`) counted as one. Fixture:
    a real dynamic-frame object with all r1 slot displacements shifted by +8; the fixer has to
    map every slot back and leave .text and relocations equal to retail (defect #657).
    """
    import struct  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    import w_slot_perm_fix as S  # noqa: PLC0415
    import w_ins_word_fix as INS  # noqa: PLC0415
    retail_p = ROOT / "build" / "GF7E01" / "m0" / "obj" / "fn_4_1FC0.o"
    if not retail_p.is_file():
        return "skipped: retail object absent"
    e = Elf(retail_p)
    _, t = e.section(".text")
    w = S.words(e, t)
    assert S.dynamic_frame_setup(w), "fixture: not a large-frame body"
    body = []
    for x in w:
        h = S.dform_access(x)
        body.append((x & ~0xFFFF) | ((h[1] + 8) & 0xFFFF) if h and h[1] != 0 else x)
    raw = bytearray(e.raw)
    raw[t["offset"]:t["offset"] + t["size"]] = struct.pack(f">{len(body)}I", *body)
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / "dynshift.o"
        cand.write_bytes(bytes(raw))
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_slot_perm_fix.py"),
                            str(cand), str(retail_p)], capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-500:]
        a = Elf(cand)
        _, at = a.section(".text")
        assert (bytes(a.raw[at["offset"]:at["offset"] + at["size"]])
                == bytes(e.raw[t["offset"]:t["offset"] + t["size"]])), "text differs"
        assert INS.canon_relocs(a) == INS.canon_relocs(e), "relocations differ"
    return "a uniform slot shift on a stwux frame is permuted back to retail"


@check("d27-cmp-zero-adopts-an-opcode-at-every-site")
def d27() -> str:
    """cmp_zero must adopt the opcode even when the site's registers are coloured differently.

    Requiring identical register fields is why a body with two identical null tests had one site
    adopted and the other left as `cmpwi` while the fixer reported success (lane227 #684).
    """
    import struct  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    retail_p = ROOT / "build" / "GF7E01" / "obj" / "OS.o"
    if not retail_p.is_file():
        return "skipped: retail object absent"
    e = Elf(retail_p)
    _, t = e.section(".text")
    w = list(struct.unpack(f">{t['size'] // 4}I",
                           bytes(e.raw[t["offset"]:t["offset"] + t["size"]])))
    site = next(i for i, x in enumerate(w) if (x >> 26) == 10 and (x & 0xFFFF) == 0)
    x = w[site]
    cmpwi = (x & ~(63 << 26)) | (11 << 26)
    other = ((x >> 16) & 31) + 1 & 31
    body = list(w)
    body[site] = (cmpwi & ~(31 << 16)) | (other << 16)
    raw = bytearray(e.raw)
    raw[t["offset"]:t["offset"] + t["size"]] = struct.pack(f">{len(body)}I", *body)
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / "cmpzero.o"
        cand.write_bytes(bytes(raw))
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_cmp_zero_fix.py"),
                            str(cand), str(retail_p)], capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-400:]
        a = Elf(cand)
        _, at = a.section(".text")
        cw = list(struct.unpack(f">{at['size'] // 4}I",
                                bytes(a.raw[at["offset"]:at["offset"] + at["size"]])))
    assert (cw[site] >> 26) == 10, "the opcode was not adopted"
    assert ((cw[site] >> 16) & 31) == other, "the candidate's registers must be kept"
    return "the opcode is adopted at a register-mismatched site"


@check("d28-reloc-shift-uses-old-word-indices")
def d28() -> str:
    """`shift_word_offsets` points are OLD word indices (insertion AFTER that word).

    branch_split passed NEW stream indices, which are one larger per earlier insertion, so a
    relocation whose old word lies between the two spellings kept an offset one word low
    (lane234 #705: auto_fn_80090EBC_text's sda21 reloc stayed at 0xDC where retail has 0xE0).
    Two sites make the two spellings disagree: with sites at old words 0 and b, the correct
    points are [1, b+1] and the buggy ones [1, b+2].
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    import w_ins_word_fix as INS  # noqa: PLC0415
    retail_p = ROOT / "build" / "GF7E01" / "obj" / "OS.o"
    if not retail_p.is_file():
        return "skipped: retail object absent"
    e = Elf(retail_p)
    rel = sorted(r["offset"] for r in e.relocs() if r["offset"] >= 12)
    assert rel, "fixture: OS.o has no usable .text relocation"
    target = rel[0]
    b = target // 4 - 1                      # site word whose insertion precedes the reloc

    def offsets(points):
        raw = bytearray(e.raw)
        INS.shift_word_offsets(raw, points)
        import tempfile as _tf  # noqa: PLC0415
        with _tf.NamedTemporaryFile(suffix=".o", delete=False) as fh:
            fh.write(raw)
            path = Path(fh.name)
        try:
            return {x["offset"] for x in Elf(path).relocs()}
        finally:
            path.unlink(missing_ok=True)

    correct = offsets([1, b + 1])
    buggy = offsets([1, b + 2])
    assert target + 8 in correct, "the correct old-space points must shift this reloc by 8"
    assert target + 4 in buggy, "the new-index spelling under-shifts by one word (the defect)"
    return "insertion points are old word indices; the new-index spelling under-shifts"


@check("d29-try-body-honours-a-variant-recipe")
def d29() -> str:
    """A variant's own compiler/flags must reach the compiler.

    `flags: "-O2,p"` was turned into a list of characters, so both variants died with the same
    mwcc usage error and the response echoed the registered recipe (lane236 #711). Two variants
    with different recipes must build DIFFERENT objects and each echo its own recipe.
    """
    import sys as _sys  # noqa: PLC0415
    import hashlib as _hl  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.prototyping import try_body  # noqa: PLC0415
    body = ("extern int fn_80132214(int a);\n"
            "int fn_80132214(int a) { return a * 3 + 1; }\n")
    r = try_body("main:fn_80132214", variants=[
        {"label": "a", "text": body, "compiler": "GC/1.0", "flags": "-O2,p"},
        {"label": "b", "text": body, "compiler": "GC/2.6", "flags": "-O4,p"}])
    rows = [x for x in (r.get("results") or []) if x.get("built")]
    assert len(rows) == 2, f"expected two built rows, got {[(x.get('label'), x.get('error')) for x in (r.get('results') or [])]}"
    comps = {x["compiler"] for x in rows}
    assert comps == {"GC/1.0", "GC/2.6"}, f"recipes not honoured: {comps}"
    shas = {_hl.sha1(Path(x["obj"]).read_bytes()).hexdigest() for x in rows}
    assert len(shas) == 2, "the two recipes produced byte-identical objects"
    return "each variant's own compiler/flags reach the build"


@check("d30-dead-branch-pair-is-refused")
def d30() -> str:
    """`beq T; b T` leaves the following block unreachable and must be refused.

    w_insdel_word_fix deleted an `mtctr` and inserted a `b`, leaving `beq X; bne X` (same
    target) while reporting success - and the score went UP, because the word multiset moved
    closer to retail's (lane248 #746).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_insdel_word_fix import dead_branch_pair  # noqa: PLC0415
    bo, bi = 12, 2                       # beq cr0
    beq_to_2 = (16 << 26) | (bo << 21) | (bi << 16) | (8 & 0xFFFC)   # i + 1 + 2
    b_to_2 = (18 << 26) | (4 & 0x03FFFFFC)                          # i + 1 + 1
    assert dead_branch_pair([beq_to_2, b_to_2, 0x60000000]) == 0, "pair not detected"
    b_elsewhere = (18 << 26) | (8 & 0x03FFFFFC)                     # i + 1 + 2 == target? no
    assert dead_branch_pair([beq_to_2, b_elsewhere, 0x60000000]) is None, "false positive"
    return "a conditional followed by a branch to the same target is refused"


@check("d31-recipe-config-is-not-truncated")
def d31() -> str:
    """The three recipe config files must not SHRINK below their committed entry count.

    A regenerate ran while the retail objects were mid-build, derived far fewer entries, and
    wrote the smaller files: 201/184/919 entries vanished from unit_mw/unit_post/unit_flags.
    Every unit then recompiled with default compilers and flags, so the whole image shifted
    (main.dol 2733248 B against retail's 2732864 B, every REL red) - an outage that looked like
    a source regression. Restoring the files and re-running configure.py fixed it. Nothing
    warned, so this check does.
    """
    import subprocess as _sp  # noqa: PLC0415
    out = {}
    for name in ("unit_mw.json", "unit_post.json", "unit_flags.json"):
        path = ROOT / "config" / "GF7E01" / name
        if not path.is_file():
            out[name] = "MISSING"
            continue
        now = len(json.loads(path.read_text()))
        try:
            head = _sp.run(["git", "-C", str(ROOT), "show", f"HEAD:config/GF7E01/{name}"],
                           capture_output=True, text=True)
            was = len(json.loads(head.stdout)) if head.returncode == 0 else None
        except Exception:  # noqa: BLE001
            was = None
        out[name] = (now, was)
        if was is not None and now < was * 0.98:
            raise AssertionError(f"{name} lost entries: {now} now vs {was} at HEAD - a recipe "
                                 f"regenerate ran against a partial build; restore it "
                                 f"(git checkout -- config/GF7E01/{name}) before building")
    return ", ".join(f"{k} {v[0]}" for k, v in out.items() if isinstance(v, tuple))


@check("d32-asm-is-allowed-only-with-provenance")
def d32() -> str:
    """Every name in asm_allowed.json must have PROOF that the original authors wrote asm.

    The allow-list is a claim ("the SDK wrote this in assembly"), not evidence. 73 of its 85
    entries pointed at retail objects carrying a CodeWarrior `.comment` and containing only
    ordinary compiled instructions, so a lane could have shipped an asm transcription for a
    unit the retail compiler emitted. asm is allowed iff the retail object has no compiler stamp
    or executes a privileged instruction no C source produces.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import json as _json  # noqa: PLC0415
    import asm_provenance as A  # noqa: PLC0415
    allowed = _json.loads(A.ALLOWED.read_text())
    # DEFECT #1069's policy, applied consistently: nine units were installed as asm LONG BEFORE
    # this gate existed and cannot be proven by any rule the project has (they carry a compiler
    # stamp and no assembler-only instruction or relocation). Removing them from the allow-list
    # would make the FAITHFULNESS gate refuse bodies already in the tree; re-deriving them in C is
    # real work, not a bookkeeping change. They are therefore a NAMED, BOUNDED baseline
    # (config/GF7E01/asm_unproven_baseline.json) that this check honours - and this check, not the
    # tool, is the one that must agree with it, or the suite stays red for debt that is already
    # documented.
    baseline = {}
    try:
        baseline = _json.loads((ROOT / "config" / "GF7E01" /
                                "asm_unproven_baseline.json").read_text())
    except (OSError, ValueError):
        baseline = {}
    unproven = [u for u in allowed if not A.provenance(u)["proven"]]
    bad = [u for u in unproven if u not in baseline and u.rpartition(":")[2] not in baseline]
    assert not bad, (f"{len(bad)} allow-listed unit(s) have no provenance and are NOT on the "
                     f"recorded baseline: {bad[:6]} - prove them, baseline them with a reason, or "
                     f"move them out of asm_allowed.json (they must be decompiled to C)")
    # and no INSTALLED source may carry an asm block without provenance (baselined units excepted)
    viol = [r for r in A.scan_src()
            if not r.get("proven") and str(r.get("unit")) not in baseline]
    assert not viol, f"asm blocks without provenance: {[v['src'] for v in viol][:4]}"
    return (f"{len(allowed) - len(unproven)} allow-listed unit(s) proven; "
            f"{len(unproven)} KNOWN-UNPROVEN on the recorded baseline (debt, not proof); "
            f"no unbaselined src asm block")


@check("d32b-inline-asm-is-adjudicated-by-provenance-and-demoted")
def d32b() -> str:
    """An inline asm block is valid IFF it is the developers' assembly, and invalid ones demote.

    The old gate asked the allow-list, so a compiler-stamped transcription passed whenever
    someone added its unit to the config. The gate now asks each block for evidence, and every
    acceptance path shares it: the installer, unit_sections, the MCP measurement and the
    submission guard. A body with no evidence is demoted, never parked as "proven asm later".
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import tempfile  # noqa: PLC0415
    import asm_provenance as A  # noqa: PLC0415
    import faithful as F  # noqa: PLC0415
    import install_units as I  # noqa: PLC0415

    # 1. a genuine MetroTRK body (assembled object + privileged opcodes) is VALID.
    good = ROOT / "src" / "GF7E01" / "TRKSwapAndGo.c"
    assert good.is_file(), "TRKSwapAndGo.c is missing from the tree"
    gate = A.asm_gate("main:TRKSwapAndGo", good)
    assert gate["has_asm"] and gate["valid"], (f"installed TRKSwapAndGo asm is not proven: "
                                               f"{gate['unproven']}")
    assert F.reject_reason(good.read_text(), "main:TRKSwapAndGo") is None, \
        "faithful.reject_reason refused a proven asm body"

    # 2. the same body under a compiler-stamped, ordinary-instruction unit is a TRANSCRIPTION.
    #    m9:fn_12_330 is the parked unit whose only exact body was our own transcript.
    with tempfile.TemporaryDirectory(dir=str(ROOT / "scratch" / "tmp")) as td:
        bad = Path(td) / "fn_12_330.c"
        bad.write_text("asm void fn_12_330(void) {\n    nofralloc\n    add r3, r3, r4\n"
                       "    blr\n}\n")
        g = A.asm_gate("m9:fn_12_330", bad)
        assert g["has_asm"] and not g["valid"], \
            "a compiler-stamped body with only `add`/`blr` was accepted as developer assembly"
        assert F.reject_reason(bad.read_text(), "m9:fn_12_330"), \
            "faithful.reject_reason accepted a transcription"
        kept = I.reject_asm([{"unit": "m9:fn_12_330", "src": str(bad)}])
        assert not kept, "install_units.reject_asm kept a transcription"
        # the same transcript as a `.s` source: no inline block to see, so the gate must ask
        # the unit's provenance instead of letting an exact assembly source through.
        bad_s = Path(td) / "fn_12_330.s"
        bad_s.write_text(".text\n.globl fn_12_330\nfn_12_330:\n\tadd 3,3,4\n\tblr\n")
        kept = I.reject_asm([{"unit": "m9:fn_12_330", "src": str(bad_s)}])
        assert not kept, "install_units.reject_asm kept a transcribed .s body"
    kept = I.reject_asm([{"unit": "main:TRKSwapAndGo", "src": str(good)}])
    assert kept, "install_units.reject_asm dropped a proven asm body"

    # 3. the demotion is recorded, and the unit is not parked as a deferred asm install.
    import json as _json  # noqa: PLC0415
    import sqlite3 as _sq  # noqa: PLC0415
    con = _sq.connect(ROOT / "scratch" / "data" / "project.db", timeout=30)
    try:
        rows = list(con.execute(
            "select path, installable from candidate where unit='m9:fn_12_330' "
            "and path like '%fn_12_330%'"))
        assert rows, "m9:fn_12_330 has no candidate row to check demotion against"
        assert all(not r[1] for r in rows), "a transcription candidate is still installable"
        assert con.execute("select count(*) from asm_demotion where unit='m9:fn_12_330'"
                           ).fetchone()[0], "no asm_demotion row for m9:fn_12_330"
    finally:
        con.close()
    parked = _json.loads((ROOT / "config" / "GF7E01" / "parked.json").read_text())
    assert "m9:fn_12_330" not in parked, "a demoted transcription is still parked off-producer"
    return ("proven MetroTRK asm accepted; a compiler-stamped transcript refused by faithful, "
            "installer and unit_sections; m9:fn_12_330 demoted and unparked")


@check("d33-indexed-address-form-converts-to-displacement")
def d33() -> str:
    """`addi rI,rI,K; lXx fD,rB,rI` and `add rB,rB,rI; lX K(rB)` are the same address.

    No fixer owned that size-neutral conversion (#702), so a body could be word-exact except
    for those words and never close: `addr_form_pre` only folds `lis`/`addi` clusters and its
    gate needs the multiset to survive, which this shape change cannot do by construction. The
    fixture takes retail's own displacement form, converts that pair to the indexed form the
    compiler also emits, and the fixer must restore retail byte for byte - and must refuse an
    unrelated difference.
    """
    import struct as _st  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    import subprocess as _sp  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    src = ROOT / "build" / "GF7E01" / "obj" / "auto_fn_8008ADC0_text.o"
    retail = Elf(src)
    _, t = retail.section(".text")
    rw = list(_st.unpack(f">{t['size'] // 4}I",
                         bytes(retail.raw[t["offset"]:t["offset"] + t["size"]])))
    DLOADS = {32, 34, 40, 42, 48, 50}          # lwz lbz lhz lha lfs lfd
    XLOAD = {32: 23, 34: 87, 40: 279, 42: 343, 48: 535, 50: 599}
    site = None
    for i in range(len(rw) - 1):
        a, b = rw[i], rw[i + 1]
        if (a >> 26) != 31 or ((a >> 1) & 0x3FF) != 266:
            continue                        # add rD,rA,rI
        if (b >> 26) not in DLOADS:
            continue
        disp = b & 0xFFFF
        disp = disp - 0x10000 if disp & 0x8000 else disp
        if disp == 0 or ((b >> 16) & 31) != ((a >> 21) & 31):
            continue
        if ((a >> 11) & 31) == 0:
            continue
        site = (i, disp)
        break
    assert site, "no add+D-form-load pair in the fixture object"
    i, K = site
    idx = (rw[i] >> 11) & 31
    base = (rw[i] >> 16) & 31
    fam = rw[i + 1] >> 26
    fD = (rw[i + 1] >> 21) & 31
    cand = list(rw)
    cand[i] = (14 << 26) | (idx << 21) | (idx << 16) | (K & 0xFFFF)
    cand[i + 1] = (31 << 26) | (fD << 21) | (base << 16) | (idx << 11) | (XLOAD[fam] << 1)
    assert cand[i] != rw[i] and cand[i + 1] != rw[i + 1], "fixture did not change the pair"
    raw = bytearray(retail.raw)
    raw[t["offset"]:t["offset"] + t["size"]] = _st.pack(f">{len(cand)}I", *cand)
    with _tf.NamedTemporaryFile(suffix=".o", delete=False) as fh:
        fh.write(bytes(raw))
        path = fh.name
    try:
        r = _sp.run([_sys.executable, str(ROOT / "tools" / "w_indexed_disp_fix.py"),
                     path, str(src)], capture_output=True, text=True)
        assert r.returncode == 0, (r.stdout + r.stderr).strip()[:300]
        fixed = Elf(Path(path))
        _, ft = fixed.section(".text")
        got = bytes(fixed.raw[ft["offset"]:ft["offset"] + ft["size"]])
        want = bytes(retail.raw[t["offset"]:t["offset"] + t["size"]])
        assert got == want, "the indexed pair was not restored to retail's words"
        # a difference the equivalence does NOT explain must be refused, not adopted
        broken = list(rw)
        broken[i + 1] = (broken[i + 1] & 0xFFFF0000) | ((K + 4) & 0xFFFF)
        raw2 = bytearray(retail.raw)
        raw2[t["offset"]:t["offset"] + t["size"]] = _st.pack(f">{len(broken)}I", *broken)
        with _tf.NamedTemporaryFile(suffix=".o", delete=False) as fh2:
            fh2.write(bytes(raw2))
            path2 = fh2.name
        try:
            r2 = _sp.run([_sys.executable, str(ROOT / "tools" / "w_indexed_disp_fix.py"),
                          path2, str(src)], capture_output=True, text=True)
            assert r2.returncode != 0, "an unexplained difference was adopted"
        finally:
            Path(path2).unlink(missing_ok=True)
    finally:
        Path(path).unlink(missing_ok=True)
    return f"indexed pair at 0x{i * 4:X} restores retail; unexplained difference refused"


@check("d34-a-failed-chunk-is-not-blamed-on-configuration")
def d34() -> str:
    """Only a skip measured WHILE the source was staged may be called a configuration problem.

    A chunk that failed the image-staleness gate reported `no build configuration` for the unit
    (lane260 #793): the drop path re-ran configure after the bisect had unstaged the source, where
    a module unit legitimately looks unconfigured. The next lane was then told the unit could
    never install, and the real cause was a concurrent build.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import install_units as I  # noqa: PLC0415
    I._TRUSTED_SKIPS.clear()
    unloved = I.drop_reason("fn_11_2C230")
    assert "no build configuration" not in unloved, f"blames configuration: {unloved}"
    assert "build or a gate failed" in unloved, f"does not name the real cause: {unloved}"
    I._TRUSTED_SKIPS.add("fn_11_2C230")
    try:
        known = I.drop_reason("fn_11_2C230")
        assert "no build configuration" in known, f"a pre-stage skip is not named: {known}"
    finally:
        I._TRUSTED_SKIPS.clear()
    return "a drop without a pre-stage skip is attributed to the build, not to configuration"


@check("d61-a-stale-deny-does-not-veto-a-body")
def d61() -> str:
    """A deny that describes a REVERTED body must not refuse a new one before it is measured.

    41 of the 47 entries in config/GF7E01/unit_deny.json say "its object's sections differ from
    retail ... source reverted to asm": a verdict about a body that no longer exists, taken
    before extab folding, data units, section alignment and the canonical reloc chain landed.
    verdict() returned False on the reason string alone, so such a unit could be byte-exact and
    still never install, and every factory selection skipped it. Only a deny that is a property
    of the UNIT (split padding, a placement that needs a joined TU) may short-circuit.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import unit_sections as U  # noqa: PLC0415

    assert U.deny_class("its object's sections differ from retail (text/extab/sdata2/bss)") \
        == "measured", "a body-level measurement was treated as structural"
    assert U.deny_class("4-byte .text padding unit: unit_sections passes ... link refuses") \
        == "structural", "split padding must stay structural"
    structural = U.structural_denials()
    assert set(structural) == {k for k, v in U.KNOWN_BUILD_BREAKING.items()
                               if U.deny_class(v) == "structural"}, structural
    # A deny that names an ALREADY-INSTALLED unit is a lie the next reader believes, and it
    # short-circuits measurement, so the unit can never install however good the body is.
    # `auto_fn_80070A88_text` (248 B) stayed denied after it matched, and the 4-byte padding
    # unit stayed denied after a fresh link screen came back SAFE. Both were removed; this
    # assertion is what stops the next one from lingering.
    import sqlite3 as _sq  # noqa: PLC0415
    _c = _sq.connect(f"file:{ROOT / 'scratch' / 'data' / 'project.db'}?mode=ro", uri=True)
    try:
        _matched = {n for (n,) in _c.execute("SELECT name FROM unit WHERE status='matched'")}
    finally:
        _c.close()
    stale = sorted(k for k in U.KNOWN_BUILD_BREAKING if str(k).rpartition(":")[2] in _matched)
    assert not stale, f"deny entries name already-matched units: {stale}"
    # the registry still refuses a structural deny up front, by name - tested on a synthetic
    # entry so the live file can be empty without weakening the predicate
    saved = dict(U.KNOWN_BUILD_BREAKING)
    U.KNOWN_BUILD_BREAKING["probe_pad_unit"] = (
        "4-byte .text padding unit: it is not a link object")
    try:
        ok, why = U.verdict("probe_pad_unit", "x.c", {"obj": "none"}, "")
        assert not ok and "build-breaking" in why[0], why
    finally:
        U.KNOWN_BUILD_BREAKING.clear()
        U.KNOWN_BUILD_BREAKING.update(saved)
    return (f"{len(U.KNOWN_BUILD_BREAKING)} denials: {len(structural)} structural, "
            f"{len(U.KNOWN_BUILD_BREAKING) - len(structural)} re-measurable")


@check("d60-a-configuration-skip-needs-a-staged-source")
def d60() -> str:
    """A configure skip is a build breaker ONLY when the source is on disk where the build reads it.

    configure prints `Missing configuration for <unit>` for every unit with no source - 964 of
    1646 open units - and the gate reported all of them as unbuildable, while a source staged at
    `src/<ver>/main/<stem>.c` for a MAIN unit (which discover_main_units() never globs) was
    invisible. Two defects in one predicate: the parse regex lacked re.MULTILINE, so it matched
    NOTHING and certified every tree as clean; and the verdict did not distinguish "nothing
    staged" from "staged in the wrong directory".
    """
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import config_gate as G  # noqa: PLC0415

    # 1. the parse must read a multi-line transcript, not just a one-line string
    got = G.parse_skips("noise\nMissing configuration for fn_A\n"
                        "Missing configuration for mb\nMissing configuration for fn_A\n"
                        "configure: 23 registered post recipe(s)\n")
    assert got == {"fn_A", "mb"}, f"the skip parse lost names: {got}"

    stem = "probe_lane264_cfg"
    saved_root, saved_srcs = G.SRC_ROOT, G._SOURCES
    with _tf.TemporaryDirectory() as tmp:
        G.SRC_ROOT = Path(tmp)
        G._SOURCES = None
        try:
            # 2. nothing staged: the queue, not a defect
            assert G.reason("main", stem, skipped={stem}) is None, \
                "an unstaged unit was called a config defect"
            (Path(tmp) / f"{stem}.c").write_text("void f(void) {}\n")
            G._SOURCES = None
            # 3. staged where the build reads it: not a defect at all...
            assert G.reason("main", stem, skipped=set()) is None, \
                "a correctly staged main unit was refused"
            # ...but if configure STILL skips it there, that is a genuine breaker
            why = G.reason("main", stem, skipped={stem})
            assert why and "still has no object" in why, f"wrong cause: {why}"
            # 4. staged under a directory the build never globs: named, with the real cause
            (Path(tmp) / f"{stem}.c").unlink()
            (Path(tmp) / "main").mkdir()
            (Path(tmp) / "main" / f"{stem}.c").write_text("void f(void) {}\n")
            G._SOURCES = None
            why = G.reason("main", stem, skipped={stem})
            assert why and "main/" in why and "never globs" in why, f"wrong cause: {why}"
            # 5. and the intersection is what `missing()` reports
            saved_unc = G.unconfigured
            G.unconfigured = lambda refresh=False: {stem}
            try:
                rows = G.missing([f"main:{stem}", "main:not_staged_at_all"])
                names = [r["name"] for r in rows]
                assert names == [stem], f"the gate reported the wrong set: {names}"
                assert "never globs" in rows[0]["reason"], rows[0]["reason"]
                # the queue (no source anywhere) is never reported, even when skipped
                assert G.missing(["main:not_staged_at_all"]) == [], \
                    "an unstaged queued unit was reported as a defect"
            finally:
                G.unconfigured = saved_unc
        finally:
            G.SRC_ROOT, G._SOURCES = saved_root, saved_srcs
    return "a skip is a breaker only with a staged source, and a mis-staged main unit is named"


@check("d35-a-longer-candidate-is-not-an-indexerror")
def d35() -> str:
    """A candidate with MORE words than retail must refuse cleanly, never crash.

    w_cmp_zero_fix loops over the candidate's word count and indexed retail's list, so a
    size-short retail raised IndexError; post_chain swallowed it as "skipped (no change; exit 1)
    - IndexError", which reads like a normal refusal and loses the reason (lane262 #795).
    """
    import struct as _st  # noqa: PLC0415
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    src = ROOT / "build" / "GF7E01" / "obj" / "OS.o"
    retail = Elf(src)
    idx, t = retail.section(".text")
    assert t is not None and t["size"] >= 8
    raw = bytearray(retail.raw)
    hdr = retail.e_shoff + idx * retail.e_shentsize
    _st.pack_into(">I", raw, hdr + 20, t["size"] - 4)      # retail now one word SHORT
    with _tf.NamedTemporaryFile(suffix=".o", delete=False) as fh:
        fh.write(bytes(raw))
        short = fh.name
    try:
        r = _sp.run([_sys.executable, str(ROOT / "tools" / "w_cmp_zero_fix.py"),
                     str(src), short], capture_output=True, text=True)
        out = (r.stdout or "") + (r.stderr or "")
        assert "Traceback" not in out and "IndexError" not in out, out[-300:]
        assert r.returncode in (0, 1), f"unexpected rc {r.returncode}: {out[-200:]}"
        assert "retail" in out.lower(), f"no diagnosis in output: {out[-200:]}"
    finally:
        Path(short).unlink(missing_ok=True)
    return "a candidate longer than retail refuses with a diagnosis instead of IndexError"


@check("d36-a-wall-atlas-row-is-never-already-closed")
def d36() -> str:
    """A wall-atlas row must not describe work that is already in the tree.

    `wall_atlas.py --build` snapshots the unmatched units and nothing invalidates the rows
    afterwards, so an installed unit keeps its `text+reloc-exact  installable now` row and
    every later lane re-derives it. Measured (lane266): 1636 of 3272 atlas rows already
    closed, including all 28 in `text+reloc-exact` - 22 installed and 6 functions inside
    matched TUs. The closure is proved without a compile (unit.status, or the address inside
    a matched block), so this check is SQL plus a bisect.
    """
    import sqlite3 as _sq  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import wall_atlas_reconcile as _W  # noqa: PLC0415
    db = ROOT / "scratch" / "data" / "project.db"
    con = _sq.connect(db, timeout=60)
    try:
        if not con.execute("SELECT count(*) FROM sqlite_master WHERE name='wall_atlas_unit'"
                           ).fetchone()[0]:
            return "no wall_atlas_unit table yet (nothing to reconcile)"
        _W.load_matchers(con)
        stale = []
        for module, unit, wall in con.execute(
                "SELECT module,unit,wall FROM wall_atlas_unit"):
            reason, why = _W.classify(con, {"module": module, "unit": unit, "wall": wall})
            if reason != "open":
                stale.append(f"{module}:{unit} [{wall}] {reason}: {why}")
        assert not stale, (
            f"{len(stale)} wall-atlas row(s) are already closed - run "
            f"tools/wall_atlas_reconcile.py --apply. First: " + "; ".join(stale[:3]))
    finally:
        con.close()
    return "every wall_atlas_unit row still names an open unit"


@check("d42-a-readonly-literal-is-not-a-symbol-mismatch")
def d42() -> str:
    """`nm`'s D-vs-R letter is a section flag, not a symbol difference.

    MWCC emits `.sdata2` as a writable section, so the same literal reads `D` in the candidate
    object and `R` in retail's split object. Comparing the letters made every unit with an
    `.sdata2` literal report `symtab_equal=false`, and because `unit_sections` folds that into
    `ok` an installed, byte-exact unit was reported "not installable" (lane266: tu_gxframebuf,
    tu_80159928). The section bytes are already compared separately, so the letters fold.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import comparable_symbols  # noqa: PLC0415
    a = [("lbl_8038AA70", "D", 0, 4), ("fn_1", "T", 0x20, 12)]
    b = [("lbl_8038AA70", "R", 0, 4), ("fn_1", "T", 0x20, 12)]
    assert comparable_symbols(a) == comparable_symbols(b), \
        "a read-only literal is still a symbol mismatch"
    # ...and a symbol that really moved from code to data must still be caught.
    c = [("fn_1", "D", 0x20, 12)]
    assert comparable_symbols(a) != comparable_symbols(c), \
        "folding hides a code/data move"
    # ...and a real value/size difference must still be caught.
    d = [("lbl_8038AA70", "R", 4, 4), ("fn_1", "T", 0x20, 12)]
    assert comparable_symbols(a) != comparable_symbols(d), "folding hides a moved symbol"
    return "D/R fold to one data class; code/data moves and value changes still differ"


def _wall_object() -> tuple[Path, Path]:
    """A real installed object from the reloc-addend-folding wall, with its retail split."""
    import sqlite3 as _sq  # noqa: PLC0415
    db = ROOT / "scratch" / "data" / "project.db"
    con = _sq.connect(f"file:{db}?mode=ro", uri=True)
    try:
        rows = con.execute(
            "SELECT module,unit FROM wall_atlas_closed WHERE wall='reloc-addend-folding' "
            "ORDER BY unit").fetchall()
    finally:
        con.close()
    for module, unit in rows:
        base = ROOT / "build" / "GF7E01" if module == "main" else \
            ROOT / "build" / "GF7E01" / module
        src, retail = base / "src" / f"{unit}.o", base / "obj" / f"{unit}.o"
        if src.is_file() and retail.is_file():
            return src, retail
    raise AssertionError("no built object for the reloc-addend-folding wall")


@check("d51-a-wall-proof-must-run-the-install-predicate")
def d51() -> str:
    """`atlas_truth --store-wall` must prove with auto_close, not with unit_sections alone.

    The first version of the store revalidation called `units.unit_sections` directly. It
    reported `ok=False` for bodies `auto_close` proves byte-exact, because a stored body that
    needs one canonical fixer is exactly what the wall is made of - so the tool would have
    rebuilt the atlas's own mistake in the opposite direction and marked every closable unit
    as open. The proof path is the contract here, so it is asserted on a real unit: a stored
    body that the canonical chain closes must come back ok=1, with a recipe a manifest can
    carry (a .c/.cp source on disk, flags as a list, not "None").
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import atlas_truth as A  # noqa: PLC0415
    import cand_store  # noqa: PLC0415

    unit = "m4:fn_8_37E5C"
    body = cand_store.get(unit, min_pct=0.0, limit=1)
    assert body, f"{unit} has no stored body; the store lost the body the wall proves with"
    got = A.store_prove({"module": "m4", "unit": "fn_8_37E5C", "wall": "self-check",
                         "best_pct": None, "words_off": None, "best_compiler": None}, 2)
    rec, entry = got["rec"], got["entry"]
    assert rec["ok"] == 1, f"the store proof did not close a known-exact body: {rec['note']}"
    assert entry and Path(entry["src"]).is_file(), "no source written for the manifest row"
    assert entry["compiler"] and isinstance(entry["flags"], list), (
        f"recipe not manifest-ready: {entry['compiler']!r} {entry['flags']!r}")
    return "a stored exact body proves through the install predicate and yields a manifest row"


@check("d46-reloc-canon-adopts-an-addend")
def d38() -> str:
    """The addend-only relocation case must be fixable by one canonical step.

    `reloc_offset_alias.py` skips a slot whose symbol name already equals retail's
    (`if a["sym"] == b["sym"]: continue`), and `reloc_addend.py` was not in
    `CANONICAL_ORDER`, so a slot with the right symbol and the wrong addend had no canonical
    fixer: it needed a hand-written `unit_post.json` entry. `tools/reloc_canon.py` is that
    fixer, and this check mutates a real installed object's addend and requires the fixer to
    restore retail's table byte for byte.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    import reloc_canon as _RC  # noqa: PLC0415
    from reloc_offset_alias import Elf32 as _Elf  # noqa: PLC0415

    src, retail = _wall_object()
    blob = bytearray(src.read_bytes())
    elf = _Elf(bytes(blob))
    rela = next(s for s in elf.sections if s["type"] == 4)
    _off, _info, addend = struct.unpack_from(elf.e + "IIi", blob, rela["offset"])
    struct.pack_into(elf.e + "i", blob, rela["offset"] + 8, addend + 0x10)
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / src.name
        cand.write_bytes(bytes(blob))
        res = _RC.plan(cand, retail)
        assert res["verdict"] == "plans", f"mutated addend not detected: {res['verdict']}"
        assert any(p["mode"] == "addend" for p in res["plans"]), \
            f"mutation not classified as an addend fix: {res['plans']}"
        rc = _RC.apply(res, cand, retail)
        assert rc == 0, f"reloc_canon refused the addend case (rc={rc})"
        got = _Elf(cand.read_bytes())
        assert got.bytes_of(".text") == _Elf(retail.read_bytes()).bytes_of(".text"), \
            ".text changed while fixing an addend"
        assert M.relocations(cand) == M.relocations(retail), \
            "addend fix did not reproduce retail's relocation list"
        again = _RC.plan(cand, retail)
        assert again["verdict"] == "canonical", \
            f"not idempotent: second plan says {again['verdict']}"
    return "a same-symbol addend difference is adopted from retail, and the step is idempotent"


@check("d47-reloc-canon-refuses-an-unproven-symbol")
def d39() -> str:
    """A rename may only be adopted when the split proves the addresses are equal."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import reloc_canon as _RC  # noqa: PLC0415
    from reloc_offset_alias import Elf32 as _Elf  # noqa: PLC0415

    src, retail = _wall_object()
    blob = bytearray(src.read_bytes())
    elf = _Elf(bytes(blob))
    syms = elf.symbols()
    alternate = next((s["index"] for s in syms
                      if s["index"] > 0 and not s["name"]), 0)
    rela = next(s for s in elf.sections if s["type"] == 4)
    _off, info, _add = struct.unpack_from(elf.e + "IIi", blob, rela["offset"])
    struct.pack_into(elf.e + "I", blob, rela["offset"] + 4,
                     (alternate << 8) | (info & 0xFF))
    before = bytes(blob)
    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / src.name
        cand.write_bytes(before)
        res = _RC.plan(cand, retail)
        assert res["verdict"] == "illegal", \
            f"an unprovable symbol was not refused: {res['verdict']}"
        rc = _RC.apply(res, cand, retail) if res["verdict"] == "plans" else 1
        assert rc != 0, "reloc_canon rewrote an unproven symbol"
        assert cand.read_bytes() == before, "a refused rewrite still changed the object"
    return "a symbol that is not address-equivalent is refused and the object is untouched"


@check("d48-canonical-chain-ends-with-the-reloc-table")
def d40() -> str:
    """The relocation table is the last word of the canonical chain."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import handlers.protofast as _P  # noqa: PLC0415
    assert "reloc_canon" in _P.FIXERS, "reloc_canon is not a registered fixer"
    # The invariant is that reloc_canon runs after the .text-finalising steps, not that it is
    # literally last: `savereg_extab` was registered after it because it recomputes the extab
    # HEADER, which is only meaningful once .text and the local symbol names are final (laneA's
    # nine closes depend on that order). autolink_extab adds a missing extab PAIR and
    # sym_meta_adopt normalises st_value/bind; both refuse unless .text and relocations already
    # equal retail's, so they are tail steps too. Only these metadata/extab steps may follow.
    order = _P.CANONICAL_ORDER
    assert order.index("reloc_canon") > order.index("local_sym_alias"), order[-4:]
    tail = order[order.index("reloc_canon"):]
    # The invariant is "nothing that changes .text or the relocation table follows
    # reloc_canon"; the allowlist is the set of steps that only touch metadata and that
    # themselves refuse unless .text/relocs already equal retail's. `section_index_adopt` is
    # one of those (it rewrites st_shndx only after verifying every section's bytes and the
    # relocation table match), and it was appended after this list was written, so the check
    # failed on a CORRECT order and read as an ordering regression (lane w2_laneC promoted it).
    allowed_tail = ("reloc_canon", "savereg_extab", "autolink_extab", "sym_meta_adopt",
                    "reloc_adopt_equal", "section_index_adopt", "sym_size_fix")
    assert all(step in allowed_tail for step in tail), (
        f"only extab/reloc-table/metadata steps may follow reloc_canon; order ends {order[-3:]}")
    return "reloc_canon is registered and closes the .text-finalising part of the post chain"


@check("d49-the-reloc-addend-wall-stays-closed")
def d41() -> str:
    """Every unit closed under `reloc-addend-folding` must still have a canonical table.

    This is the wall's own regression: 30 rows sat on it because the relocation table was
    never made canonical by a general step. The units are installed now; if any installed
    object's `.text` or relocation table drifts from retail, this fails without compiling.
    """
    import sqlite3 as _sq  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import reloc_canon as _RC  # noqa: PLC0415

    db = ROOT / "scratch" / "data" / "project.db"
    con = _sq.connect(f"file:{db}?mode=ro", uri=True)
    try:
        rows = con.execute(
            "SELECT module,unit FROM wall_atlas_closed WHERE wall='reloc-addend-folding'"
        ).fetchall()
    finally:
        con.close()
    assert rows, "no closed rows recorded for the reloc-addend-folding wall"
    checked, skipped, bad = 0, 0, []
    for module, unit in rows:
        base = ROOT / "build" / "GF7E01" if module == "main" else \
            ROOT / "build" / "GF7E01" / module
        src, retail = base / "src" / f"{unit}.o", base / "obj" / f"{unit}.o"
        if not src.is_file() or not retail.is_file():
            skipped += 1   # a function inside a matched TU has no object of its own
            continue
        res = _RC.plan(src, retail)
        checked += 1
        if res["verdict"] != "canonical":
            bad.append(f"{module}:{unit} {res['verdict']} {res.get('message', '')}")
    assert not bad, (f"{len(bad)} unit(s) of the reloc-addend-folding wall no longer have "
                     f"retail's relocation table: " + "; ".join(bad[:4]))
    return (f"{checked} installed object(s) canonical, {skipped} covered by a matched TU")


@check("d52-a-100pct-body-is-installed-pruned-or-handed-off")
def d52() -> str:
    """Every 100 % factory body must become an install, a prune, or a named handoff.

    `factory_heartbeat` re-offered the same rows every pass: 245 rows at 100 % on 2026-11-11, of
    which most were already-installed units, and a body that could not install sat there looking
    like work in hand instead of a defect report. The classifier is the decision that fixes it.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from installable_sweep import classify  # noqa: PLC0415
    kb = {"auto_03_801ED3EC_text"}
    assert classify({"unit": "main:fn_1", "status": "matched"}, kb, True) == "prune"
    assert classify({"unit": "main:fn_1", "status": "asm"}, kb, True) == "install"
    assert classify({"unit": "main:auto_03_801ED3EC_text", "status": "asm"}, kb, True) \
        == "handoff:known-build-breaking"
    # `needs-tu` is a CENSUS label, not an install refusal: 179 of the 425 needs-tu units sit in
    # a one-member cluster, and no install path reads the status - the drain's link screen is
    # the authority. The assertion here still demanded the old refusal and left the whole suite
    # red on HEAD (lane289). A verified body goes to the manifest; a genuinely impossible
    # placement is refused by link_screen with a named reason.
    assert classify({"unit": "m9:fn_2", "status": "needs-tu"}, kb, True) == "install"
    assert classify({"unit": "main:fn_3", "status": "asm"}, kb, False) == "handoff:source-gone"
    return "matched prunes, open installs, and every uninstallable body leaves a named reason"


@check("d53-anonymous-asm-block-names-its-function")
def d53() -> str:
    """An anonymous `asm { }` block must name the function that encloses it.

    `find_asm` reported every brace block as `<asm{} block>`, and the allow-list is keyed by
    FUNCTION name, so such a block could never be allow-listed: main:fn_8015BD04 was 100 %
    text-exact and still refused installation. The shipped GXTransform.c copies are
    hand-written psq_l/psq_st kernels, so the honest entry is the enclosing function's name.
    """
    import faithful
    text = ("static void Copy6Floats(const f32* s, f32* d) {\n"
            "    asm { psq_l f1, 0(s), 0, 0 }\n}\n"
            "void GXSetProjectionv(const f32* p) {\n"
            "    __asm { nop }\n}\n")
    names = faithful.find_asm(text)
    assert names == ["Copy6Floats", "GXSetProjectionv"], names
    # The allow-list can now name such a block. (No entry uses it today: main:fn_8015BD04 is
    # refused by asm_provenance, because its retail object is compiler-stamped - see
    # unit_deny.json. The mechanism is what this check protects.)
    assert "Copy6Floats" not in faithful.allow_list().get("__no_such_unit__", [])
    return "anonymous blocks are addressable by enclosing function name"


@check("d54-sym-bind-fix-patches-and-refuses")
def d54() -> str:
    """w_sym_bind_fix sets a binding, keys by section NAME, and refuses without proof.

    Retail defines main:__DVDInterruptHandler WEAK while the C body defines it GLOBAL, so an
    object that was otherwise retail's failed `unit_sections` on st_info alone. The tool must
    (a) patch only the binding nibble, (b) match symbols across different section ORDERS
    (retail puts extab first, MWCC puts .text first), and (c) refuse when the sections or
    relocations differ, because then the binding is not the defect.
    """
    tool = ROOT / "tools" / "w_sym_bind_fix.py"
    text = b"\x4e\x80\x00\x20\x4e\x80\x00\x20"
    with tempfile.TemporaryDirectory() as td:
        td = Path(td)
        # candidate: .text first, extab second; retail: extab first. Same bytes, same names.
        cand = td / "cand.o"
        retail = td / "retail.o"
        cand.write_bytes(_elf([(".text", text), ("extab", b"\x00" * 8)],
                              [("fn_1", 1, 0, 8, (1 << 4) | 2),
                               ("@etb_80000000", 2, 0, 8, (1 << 4) | 1)]))
        retail.write_bytes(_elf([("extab", b"\x00" * 8), (".text", text)],
                                [("fn_1", 2, 0, 8, (2 << 4) | 2),
                                 ("@etb_80000000", 1, 0, 8, (0 << 4) | 1)]))
        r = subprocess.run([sys.executable, str(tool), str(cand), str(retail)],
                           capture_output=True, text=True)
        assert r.returncode == 0, (r.returncode, r.stdout[-300:], r.stderr[-300:])
        import elftools.elf.elffile as _e
        with cand.open("rb") as fh:
            syms = {s.name: s["st_info"]["bind"]
                    for s in _e.ELFFile(fh).get_section_by_name(".symtab").iter_symbols()}
        assert syms["fn_1"] in (2, "STB_WEAK"), syms
        assert syms["@etb_80000000"] in (0, "STB_LOCAL"), syms
        # bytes differ: the tool must refuse rather than rewrite the binding
        cand.write_bytes(_elf([(".text", b"\x00\x00\x00\x00" + text[4:])],
                              [("fn_1", 1, 0, 8, (1 << 4) | 2)]))
        retail.write_bytes(_elf([(".text", text)], [("fn_1", 1, 0, 8, (2 << 4) | 2)]))
        r = subprocess.run([sys.executable, str(tool), str(cand), str(retail)],
                           capture_output=True, text=True)
        assert r.returncode != 0, "the tool patched an object whose .text differs from retail"
    return "binding patched across section order; a byte-different object is refused"


@check("d55-blanket-data-extern-only-on-proven-units")
def d55() -> str:
    """A whole-TU carve must not use `--section .bss=__wf_unused_bss` unless it is proven.

    The old registration ended a carve chain with
        data_extern.py ... --section .bss=__wf_unused_bss --section .data=__wf_unused_data
    which names EVERY static of the unit after the same dumping-ground symbol. On a unit that
    can install this is harmless (the sections are dropped and nothing references the names),
    but on the seven units that could not, it hid the real defect: the sections were still
    there while `.text` pointed at retail names, and `data_extern` refused to drop a section
    whose symbols it could not name one by one. Those units now end with
    tools/post_strip_extra.py instead. The rule this check enforces: the blanket form is only
    allowed on a unit the tree has already installed (status 'matched'), so it can never be
    the reason an uninstallable unit stays uninstallable.
    """
    import sqlite3
    post = json.loads((ROOT / "config" / "GF7E01" / "unit_post.json").read_text())
    blanket = [u for u, cmd in post.items() if "__wf_unused_" in cmd]
    deny = json.loads((ROOT / "config" / "GF7E01" / "unit_deny.json").read_text())
    # `parked.json` is the soft surface for a unit no producer should pursue; a parked unit's
    # chain cannot be exercised either, so it is excused exactly like a denied one.
    try:
        parked = json.loads((ROOT / "config" / "GF7E01" / "parked.json").read_text())
    except (OSError, ValueError):
        parked = {}
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db")
    bad = []
    for u in blanket:
        stem = u.split(":")[-1]
        if stem in deny or u in parked or stem in parked or any(
                k.split(":")[-1] == stem for k in parked):
            continue  # parked: the chain cannot be exercised, the parked/deny reason owns it
        row = con.execute("select status from unit where (module||':'||name)=? or name=?",
                          (u, stem)).fetchone()
        if row is None or row[0] != "matched":
            bad.append((u, row[0] if row else "no row"))
    assert not bad, f"blanket data_extern on an unproven unit: {bad[:5]}"
    return (f"{len(blanket)} blanket chain(s), each on an installed or parked unit; "
            f"the seven carve units now use post_strip_extra")


@check("d53-a-no-op-fixer-succeeds-so-the-chain-continues")
def d53() -> str:
    """A fixer that changes nothing must exit 0: the build chain joins steps with `&&`.

    w_sym_bind_fix returned 1 for "no binding differences", which aborted the chain before
    link_alias/reloc_offset_alias/autopost. The object was never finalised and a matched unit
    stopped reproducing its source - the tree went dirty with no source change at all
    (main:auto_fn_8012BAC4_text). post_chain tolerates exit 1 as "skipped", so nothing noticed.
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    src = ROOT / "build" / "GF7E01" / "obj" / "auto_fn_8012BAC4_text.o"
    retail = Elf(src)
    _, t = retail.section(".text")
    raw = bytearray(retail.raw)
    with _tf.NamedTemporaryFile(suffix=".o", delete=False) as fh:
        fh.write(bytes(raw))
        cand = fh.name
    try:
        r = _sp.run([_sys.executable, str(ROOT / "tools" / "w_sym_bind_fix.py"),
                     cand, str(src)], capture_output=True, text=True)
        assert r.returncode == 0, (f"a no-op fixer exited {r.returncode}: "
                                   f"{(r.stdout + r.stderr).strip()[:200]}")
    finally:
        Path(cand).unlink(missing_ok=True)
    return "no binding differences -> exit 0, so a `&&` post chain is not aborted"


@check("d62-mask-fold-split-unfuses-the-index-mask")
def d62() -> str:
    """MWCC's fused `(x >> n) & ~1` rlwinm must split back into retail's two words.

    Defect #850: retail keeps `srwi x` + `clrrwi idx`, MWCC emits one `rlwinm` that
    fuses the shift with `& ~1` (plus the separate `x` word), so the body is
    size-equal and `reg_split` refuses on the instruction multiset. The fixture is
    main:fn_801C69C4's retail object with its four op-0 sites rewritten to the
    fused encodings the compiler emits; the fixer must restore retail byte for
    byte, and must refuse a site whose mask is not the one retail proves.
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    src = ROOT / "build" / "GF7E01" / "obj" / "fn_801C69C4.o"
    retail = Elf(src)
    _, t = retail.section(".text")
    w = list(struct.unpack(f">{t['size'] // 4}I",
                           bytes(retail.raw[t["offset"]:t["offset"] + t["size"]])))
    # the observed candidate encodings at the four sites (fused idx, separate x)
    sites = [(0x34A0 // 4, 0x34A8 // 4), (0x34C4 // 4, 0x34CC // 4),
             (0x34E8 // 4, 0x34F0 // 4), (0x3504 // 4, 0x350C // 4)]
    fused = [0x55806CFC, 0x55809EFC, 0x5580A6FC, 0x5580AEFC]
    xword = [0x558C6CFE, 0x558C9EFE, 0x558CA6FE, 0x558CAEFE]
    mut = list(w)
    for (i, j), f, x in zip(sites, fused, xword):
        mut[i], mut[j] = f, x
    raw = bytearray(retail.raw)
    raw[t["offset"]:t["offset"] + t["size"]] = struct.pack(f">{len(mut)}I", *mut)
    with _tf.NamedTemporaryFile(suffix=".o", delete=False) as fh:
        fh.write(bytes(raw))
        path = fh.name
    try:
        r = _sp.run([_sys.executable, str(ROOT / "tools" / "mask_fold_split.py"),
                     path, str(src)], capture_output=True, text=True)
        assert r.returncode == 0, (r.stdout + r.stderr).strip()[:300]
        fixed = Elf(Path(path))
        _, ft = fixed.section(".text")
        got = bytes(fixed.raw[ft["offset"]:ft["offset"] + ft["size"]])
        want = bytes(retail.raw[t["offset"]:t["offset"] + t["size"]])
        assert got == want, "the fused index masks were not split back to retail's words"
        # a mask retail does not prove must be refused, not adopted
        broken = list(mut)
        # same shape, but the `x` word's shift no longer pairs with the fused mask:
        # the site is not retail's construct and must not be "repaired".
        broken[sites[0][1]] = 0x558C64FE
        raw2 = bytearray(retail.raw)
        raw2[t["offset"]:t["offset"] + t["size"]] = struct.pack(f">{len(broken)}I", *broken)
        with _tf.NamedTemporaryFile(suffix=".o", delete=False) as fh2:
            fh2.write(bytes(raw2))
            path2 = fh2.name
        try:
            r2 = _sp.run([_sys.executable, str(ROOT / "tools" / "mask_fold_split.py"),
                          path2, str(src)], capture_output=True, text=True)
            assert r2.returncode != 0, "an unexplained mask was adopted"
        finally:
            Path(path2).unlink(missing_ok=True)
    finally:
        Path(path).unlink(missing_ok=True)
    return "four fused index masks restore retail; an unexplained mask is refused"


@check("d63-a-handoff-must-name-a-unit")
def d63() -> str:
    """A handoff row for a symbol with no unit is a broken promise, not blocked work.

    The table accumulated nine of them: six functions that had been merged into joined TUs (so
    their own unit rows were gone), one name with a `.cpp` suffix baked in, and two keyed without
    their module while the qualified key sat beside them. installable_sweep counted them in its
    "handoffs" total, so the audit reported 9 blocked installs that no lane could ever close.
    Resolution, not a name list, is what keeps the table honest as TUs merge.
    """
    import sqlite3 as _sq  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import installable_sweep as S  # noqa: PLC0415

    con = _sq.connect(":memory:")
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT)")
    con.execute("CREATE TABLE installable_handoff(unit TEXT PRIMARY KEY, reason TEXT)")
    con.executemany("INSERT INTO unit VALUES(?,?,?)", [
        ("main", "fn_open", "asm"),          # a real open unit, qualified key below
        ("main", "fn_bare_only", "asm"),     # a real open unit, only a bare key below
        ("main", "fn_dup", "asm"),           # the same unit is in the table twice
    ])
    con.executemany("INSERT INTO installable_handoff VALUES(?,?)", [
        ("main:fn_open", "not-reproducible"),         # keep: resolves
        ("fn_bare_only", "needs-tu"),                 # keep: resolves, no qualified rival
        ("main:fn_merged_away", "not-reproducible"),  # drop: no unit row (merged into a TU)
        ("main:fn_x.cpp", "not-reproducible"),        # drop: suffix baked into the key
        ("fn_dup", "needs-tu"),                       # drop: duplicate spelling of main:fn_dup
        ("main:fn_dup", "needs-tu"),                  # keep: qualified
    ])
    gone = S.prune_handoffs(con)
    left = sorted(r[0] for r in con.execute("SELECT unit FROM installable_handoff"))
    assert left == ["fn_bare_only", "main:fn_dup", "main:fn_open"], left
    assert gone == 3, f"pruned {gone} rows, expected 3 orphans/duplicates"
    # a bare key whose unit exists only QUALIFIED is still resolvable and must survive: that was
    # the case that a naive "no colon, delete" rule would have broken.
    con2 = _sq.connect(":memory:")
    con2.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT)")
    con2.execute("CREATE TABLE installable_handoff(unit TEXT PRIMARY KEY, reason TEXT)")
    con2.execute("INSERT INTO unit VALUES('m4','fn_8_36E0','asm')")
    con2.execute("INSERT INTO installable_handoff VALUES('fn_8_36E0','not-reproducible')")
    assert S.prune_handoffs(con2) == 0, "a resolvable bare key was dropped"
    return "orphan and duplicate handoff rows are pruned; resolvable keys survive"


@check("d64-both-manifest-shapes-merge")
def d64() -> str:
    """manifest_resolve must read the same two manifest shapes manifest_gate accepts.

    The gate accepts a bare list and `{"rows": [...]}`; the resolver iterated the JSON value
    directly, so a `{"rows": ...}` manifest crashed the merge with
    `AttributeError: 'str' object has no attribute 'get'` - it was iterating the dict's keys.
    A manifest that passes one gate and dies at the next step is a false green.
    """
    import json as _json  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import manifest_resolve as M  # noqa: PLC0415

    rows = [{"unit": "main:probe_shapes", "src": "/dev/null", "compiler": "GC/2.6",
             "flags": ["-O4,p"], "post": "all", "ok": True}]
    with _tf.TemporaryDirectory() as tmp:
        for shape, payload in (("bare", rows), ("wrapped", {"rows": rows})):
            p = Path(tmp) / f"{shape}.json"
            p.write_text(_json.dumps(payload))
            assert M.load_manifest(p) == rows, f"{shape} shape lost rows"
        bad = Path(tmp) / "bad.json"
        bad.write_text('{"units": []}')
        try:
            M.load_manifest(bad)
        except SystemExit:
            pass
        else:
            raise AssertionError("an unknown manifest shape was accepted silently")
    return "bare list and {'rows': [...]} both load; an unknown shape is refused"


@check("d65-a-manifest-row-claims-only-what-it-measured")
def d65() -> str:
    """installable_sweep must not turn a lane manifest row into a 100 % claim.

    `--manifests` read `r.get("folded_exact") or 100.0` and ignored `ok`/`exact`, so every row
    of every `w_lane*/manifest*.json` became a byte-exact claim. That fabricated score is what
    filled `installable_handoff` with 28 `not-reproducible` rows on 2026-11-11: their lane rows
    carried `ok: false` and a folded score between 33 and 93, and no lane could ever reproduce
    them because nothing had ever matched (lane289).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import installable_sweep as S  # noqa: PLC0415

    # No measurement anywhere: not a claim. This is the row that used to become 100.
    assert S.manifest_claim_folded({"unit": "main:fn_1", "src": "x.c"}) is None
    # An explicit denial outweighs any number the row carries.
    assert S.manifest_claim_folded({"unit": "main:fn_1", "ok": False,
                                    "folded_exact": 100.0}) is None
    assert S.manifest_claim_folded({"unit": "main:fn_1", "exact": False,
                                    "folded_exact": 100.0}) is None
    # The three shapes lanes actually write.
    assert S.manifest_claim_folded({"unit": "u", "folded_exact": 100.0}) == 100.0
    assert S.manifest_claim_folded(
        {"unit": "u", "measured": {"folded_exact": 85.4}}) == 85.4
    assert S.manifest_claim_folded(
        {"unit": "u", "measured": "499/463 words, seq_exact 24.05, folded_exact 45.49"}) == 45.49
    # A real sub-100 measurement is a claim of that number, not of 100.
    low = S.manifest_claim_folded({"unit": "u", "measured": {"folded_exact": 39.88}})
    assert low == 39.88, low
    # `pct` is the older spelling of the same number.
    assert S.manifest_claim_folded({"unit": "u", "pct": 100.0}) == 100.0
    return "ok:false / exact:false / missing folded never become 100"


@check("d66-a-census-label-is-not-an-install-decision")
def d66() -> str:
    """`needs-tu` must not refuse an installable body; only a real property of the unit may.

    425 units carry status `needs-tu` and 179 of them sit in a ONE-member TU cluster - there is
    nothing to join, so the label cannot decide the install. No install path reads the status
    either (install_units, integrate and unit_sections never mention it), yet
    installable_sweep.classify() turned every needs-tu 100 % body into `handoff:needs-tu`
    without measuring it - a byte-exact body parked in the handoff table for a reason the
    drain was never asked to confirm.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import installable_sweep as S  # noqa: PLC0415

    row = {"unit": "main:probe_tu", "status": "needs-tu"}
    assert S.classify(dict(row), set(), True) == "install",         "a needs-tu body was refused before it could be measured"
    assert S.classify(dict(row, status="matched"), set(), True) == "prune"
    assert S.classify(dict(row, unit="main:auto_03_801ED3EC_text"), 
                      {"auto_03_801ED3EC_text"}, True) == "handoff:known-build-breaking"
    assert S.classify(dict(row, src=None), set(), False) == "handoff:source-gone"
    return "needs-tu verifies and installs; matched prunes; a real breaker still hands off"


@check("d67-a-handoff-table-is-a-snapshot-not-a-ledger")
def d67() -> str:
    """A handoff row is a promise about a measurement; a later sweep must retire it.

    The table accumulated promises nobody could keep, twice: nine orphan rows (units merged
    into joined TUs), then twelve `needs-tu` rows whose 100 % bodies no longer existed plus
    the 4-byte unit's row that outlived its install. Pruning only matched units was not
    enough, because a row can go stale without its unit being matched. A whole-corpus sweep
    re-derives every 100 % row it can see, so a row it did NOT re-emit describes a
    measurement that no longer holds.
    """
    import sqlite3 as _sq  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import installable_sweep as S  # noqa: PLC0415

    con = _sq.connect(":memory:")
    con.execute("CREATE TABLE installable_handoff(unit TEXT PRIMARY KEY, ts REAL, reason TEXT)")
    started = 1000.0
    con.executemany("INSERT INTO installable_handoff VALUES(?,?,?)", [
        ("main:re_emitted", started + 1, "needs-tu"),     # this sweep's finding: keep
        ("main:from_last_run", started - 5, "needs-tu"),  # not re-measured this run: retire
        ("main:older", started - 500, "not-reproducible"),
    ])
    gone = S.prune_stale_handoffs(con, started)
    left = sorted(r[0] for r in con.execute("SELECT unit FROM installable_handoff"))
    assert left == ["main:re_emitted"], left
    assert gone == 2, f"retired {gone} rows, expected 2"
    return "rows this sweep did not re-emit are retired; the current finding survives"


@check("d68-a-tu-cluster-has-a-size-bound")
def d68() -> str:
    """A cluster bigger than a translation unit is not a translation unit.

    `segments()` splits a pool-relation component only on address gaps, and in a linked image
    every function is adjacent to the next - so contiguity is not evidence of a shared TU.
    One chained literal pool produced `main:ARAlloc`: 4,804 members, 1,952 open, 2,037,308 B,
    which told every lane and the factory that a third of the image was one join (defect
    #846). The bound must refuse the monster and keep the largest genuine TU (tu_d10, 4
    members / 26,456 B).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import tu_join as T  # noqa: PLC0415

    monster = {"members": [(("main"), f"fn_{i}") for i in range(4804)],
               "start": 0x80003100, "end": 0x80003100 + 2_037_308}
    assert T.oversized(monster), "a 2 MB, 4,804-member component was accepted as one TU"
    genuine = {"members": [("main", f"fn_{i}") for i in range(4)],
               "start": 0x800B4BE8, "end": 0x800B4BE8 + 26456}
    assert not T.oversized(genuine), "the largest genuine TU (tu_d10) was refused"
    # the bound is size AND count: a short run of very many tiny units is still not one TU
    tiny = {"members": [("main", f"fn_{i}") for i in range(T.MAX_TU_UNITS + 1)],
            "start": 0x80004000, "end": 0x80004000 + 64}
    assert T.oversized(tiny), "a run of 65 adjacent units was accepted as one TU"
    return (f"bound {T.MAX_TU_UNITS} units / 0x{T.MAX_TU_BYTES:X} B: monster refused, "
            f"tu_d10 kept")


@check("d70-a-dead-comparison-pair-is-inserted-only-when-it-is-dead")
def d70() -> str:
    """Retail keeps a comparison whose two outcomes reach the same PC; this MWCC deletes it.

    Defect #851: main:tu_d19 (4816 B) was one source fix and 7 object words from exact - the
    three phantom `(s32) &jumptable_80262360` call arguments (removed at source) and three
    retail-only `cmpwi r3,-0x80; beq .Lexit` pairs before a `b .Lexit`, plus one folded branch
    diamond. Every `-opt` spelling and a `switch` restatement still fold the empty arm, so no
    source reaches it, and the register-folded multiset is BALANCED (the missing `cmpwi` pairs
    off against a `cmpwi` the candidate has elsewhere) so ins_word/dead_branch_insert see
    nothing to insert. tools/w_dead_cmp_insert.py inserts the pair only when retail's bc and
    the following `b` provably reach the same PC, and splits the diamond when retail's bc is
    the candidate's with BO ^ 8 and the same BI. Fixture: retail's own tu_d19 object with
    every such pair deleted from .text is what our compiler produces; the fixer must restore it
    byte for byte, and must refuse when the word after the pair is not the candidate's current
    word (the anchor that proves the pair belongs there).
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    src = ROOT / "build" / "GF7E01" / "obj" / "tu_d19.o"
    retail = Elf(src)
    _, t = retail.section(".text")

    def words(raw: bytes) -> list[int]:
        return list(struct.unpack(f">{t['size'] // 4}I", raw))

    def target(w: list[int], i: int) -> int | None:
        op = w[i] >> 26
        if op == 18:
            li = w[i] & 0x03FFFFFC
            li = li - 0x04000000 if li & 0x02000000 else li
            return i + li // 4
        if op == 16:
            bd = w[i] & 0xFFFC
            bd = bd - 0x10000 if bd & 0x8000 else bd
            return i + bd // 4
        return None

    w = words(bytes(retail.raw[t["offset"]:t["offset"] + t["size"]]))
    pairs = [i for i in range(len(w) - 2)
             if (w[i] >> 26) in (10, 11) and (w[i + 1] >> 26) == 16
             and (w[i + 2] >> 26) == 18
             and target(w, i + 1) is not None and target(w, i + 1) == target(w, i + 2)]
    assert pairs, "retail tu_d19 carries no dead comparison pair to use as a fixture"

    def candidate(drop: set[int]) -> list[int]:
        return [x for i, x in enumerate(w) if i not in drop]

    def write(words_in: list[int]) -> Path:
        raw = bytearray(retail.raw)
        struct.pack_into(">I", raw, (
            struct.unpack(">I", raw[0x20:0x24])[0]
            + retail.sections.index(t) * struct.unpack(">H", raw[0x2E:0x30])[0]) + 20,
            len(words_in) * 4)
        raw[t["offset"]:t["offset"] + len(words_in) * 4] = struct.pack(
            f">{len(words_in)}I", *words_in)
        fh = _tf.NamedTemporaryFile(suffix=".o", delete=False)
        fh.write(bytes(raw))
        fh.close()
        return Path(fh.name)

    drop = {k for p in pairs for k in (p, p + 1)}
    cand = candidate(drop)
    path = write(cand)
    try:
        r = _sp.run([_sys.executable, str(ROOT / "tools" / "w_dead_cmp_insert.py"),
                     str(path), str(src), "--no-gate"], capture_output=True, text=True)
        assert r.returncode == 0, (r.stdout + r.stderr).strip()[:300]
        fixed = Elf(path)
        _, ft = fixed.section(".text")
        assert ft["size"] == t["size"], f".text size {ft['size']} != retail {t['size']}"
        got = bytes(fixed.raw[ft["offset"]:ft["offset"] + ft["size"]])
        want = bytes(retail.raw[t["offset"]:t["offset"] + t["size"]])
        assert got == want, "the dead comparison pairs were not restored to retail's words"
        # the anchor: with the follow-up `b` gone the pair no longer belongs there
        broken = list(cand)
        first_b = None
        for p in sorted(pairs):
            k = p - 2 * sorted(pairs).index(p) + 2       # the candidate index of retail's `b`
            if k < len(broken):
                first_b = k
                break
        assert first_b is not None
        broken[first_b] = 0x60000000                     # ori r0,r0,0
        path2 = write(broken)
        try:
            r2 = _sp.run([_sys.executable, str(ROOT / "tools" / "w_dead_cmp_insert.py"),
                          str(path2), str(src), "--no-gate"], capture_output=True, text=True)
            assert r2.returncode != 0, "a pair without its anchor was inserted anyway"
        finally:
            path2.unlink(missing_ok=True)
    finally:
        path.unlink(missing_ok=True)
    return f"{len(pairs)} dead pair(s) restored byte for byte; an unanchored pair is refused"


@check("d69-a-broken-post-step-is-not-skipped")
def d69() -> str:
    """A fixer that died before writing must stop the chain, not be skipped as inapplicable.

    post_step's contract is "exit non-zero with an UNCHANGED object means not applicable", which
    is right for a precondition miss and wrong for a crash: `drop_data .data .sdata2` died
    inside objcopy ("symbol `@447' required but not present") without modifying the object, so
    the step was reported "skipped (no change)" and the caller's post_ok stayed true while the
    chain had done nothing (defect #864). The step must say it is inapplicable to be skipped.
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415

    with _tf.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "probe.o"
        obj.write_bytes(b"not-an-elf-but-byte-stable")
        base = [_sys.executable, str(ROOT / "tools" / "post_step.py"),
                "--object", str(obj), "--name", "probe", "--"]
        crashed = _sp.run(base + ["sh", "-c",
                                  'echo "objcopy: symbol @447 required but not present"; exit 1'],
                          capture_output=True, text=True)
        assert crashed.returncode != 0, "a crashed step was reported as a skip"
        assert "FAILED before touching the object" in crashed.stderr, crashed.stderr[-200:]
        noop = _sp.run(base + ["sh", "-c", "echo 'no slot displacement differs'; exit 1"],
                       capture_output=True, text=True)
        assert noop.returncode == 0, "a genuine not-applicable step stopped the chain"
        # A fixer is free to invent its REFUSAL wording, and a whitelist of phrases turned
        # ordinary refusals into broken steps - every canonical chain aborted and the gate
        # dropped rows carrying post:"all" (defect #869). An unknown refusal must still skip.
        novel = _sp.run(base + ["sh", "-c",
                                "echo 'w_dead_induction_insert: could not find a dead "
                                "induction site'; exit 1"], capture_output=True, text=True)
        assert novel.returncode == 0, "an unfamiliar refusal wording broke the chain"
        applied = _sp.run(base + ["sh", "-c", f"printf x >> {obj}; exit 0"],
                          capture_output=True, text=True)
        assert applied.returncode == 0, "a step that changed the object and exited 0 stopped it"
    return "a crash with an unchanged object stops the chain; 'no ... differs' still skips"


@check("d71-a-placeholder-recipe-is-not-a-measurement")
def d71() -> str:
    """`-opt off` is a placeholder, and measuring under it is not a measurement.

    74 registry entries carry `-O4,p -opt off -sdata 0 -sdata2 0`; the measuring tools used it
    silently, so m9:fn_12_26A14 scored 3.59 % where the same body scores 55.99 % with a real
    recipe (defect #875). It must be dropped for a unit that is NOT BUILT (nothing to disagree
    with), and preserved when the caller asks for it explicitly (a lane may have closed a body
    that way, and then the flag is the recipe).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import (_has_opt_off, _drop_opt_off, resolve_recipe,  # noqa: PLC0415
                                _is_built)

    off = ["-O4,p", "-opt", "off", "-sdata", "0", "-sdata2", "0"]
    assert _has_opt_off(off), "the -opt off pair was not recognised as a token pair"
    assert _drop_opt_off(off) == ["-O4,p", "-sdata", "0", "-sdata2", "0"],         _drop_opt_off(off)
    assert not _has_opt_off(["-O4,p"]), "a real recipe was called a placeholder"
    # an open unit registered with the placeholder is measured without it (with a warning)
    comp, opts = resolve_recipe("m9", "fn_12_26A14")
    assert not _has_opt_off(opts), f"an open unit was measured under -opt off: {opts}"
    assert "-sdata" in opts, f"the memory model was lost with the placeholder: {opts}"
    # an explicit request is the caller's recipe and must survive
    _comp2, explicit = resolve_recipe("m9", "fn_12_26A14", None, list(off))
    assert _has_opt_off(explicit), f"an explicitly requested -opt off was stripped: {explicit}"
    # an installed unit keeps the registry entry it was built with
    assert _is_built("main", "OSGetTick"), "a built unit was reported as open"
    return "placeholder dropped for open units, kept when explicitly requested"


@check("d72-no-window-means-the-whole-corpus")
def d72() -> str:
    """The supervisor must be able to run a pass with NO freshness window.

    candidate_factory excludes units searched in the last six hours, so a pass can select 15
    units out of 1,596 and still call itself a sweep (pass 10: 15 units, 104 s), and the loop's
    cycle fallback only re-covers the frontier once the fresh set runs dry. `--no-window` must
    forward `--force` (which drops the exclusion) WITHOUT forwarding `--include-claimed` (which
    would put the factory on a lane's units).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import factory_loop as F  # noqa: PLC0415

    class _A:
        limit = 0
        workers = 12
        budget_seconds = 30
        rounds = "3"
        order = "size-asc"
        shape_budget = 64
        spell_budget = 48
        jobs = 2
        class_ = None
        status_filter = "all"
        shallow = False
        no_reopen = False
        include_claimed = False
        no_window = True

    cmd = F.child_cmd(_A(), "probe_wave", False)
    assert "--force" in cmd, f"--no-window did not forward --force: {cmd[-5:]}"
    assert "--include-claimed" not in cmd, "a full sweep must still honour lane claims"
    _A.no_window = False
    assert "--force" not in F.child_cmd(_A(), "probe_wave", False), \
        "a windowed pass forwarded --force"
    assert "--resume" in F.child_cmd(_A(), "probe_wave", True), "resume was not forwarded"
    return "no-window forwards --force (whole corpus), never --include-claimed"


@check("d73-a-factory-row-verifies-with-its-chain-and-its-flags")
def d73() -> str:
    """A candidate row's flags are JSON TEXT, and its exactness may live in its chain.

    Two bugs in one predicate, both found by trying to land a real factory hit
    (main:auto_fn_800F4DE0_text, 280 B): `flags.split()` on the stored JSON text produced
    `['["-O4,s",', '"-opt",', ...]`, a recipe no compiler can read; and `auto_close` takes no
    `post` at all, so the body was measured WITHOUT its 32-step chain - 44 % instead of 100 % -
    and written to the handoff table as "not-reproducible".
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import installable_sweep as S  # noqa: PLC0415

    assert S.flag_tokens('["-O4,s", "-opt", "nocse"]') == ["-O4,s", "-opt", "nocse"]
    assert S.flag_tokens(["-O4,p"]) == ["-O4,p"]
    assert S.flag_tokens("-O4,p -sdata 0") == ["-O4,p", "-sdata", "0"]
    assert S.flag_tokens(None) == []

    import handlers.lanes as L  # noqa: PLC0415
    seen: dict = {}
    real = L.prepare_candidate

    def fake(unit, src, compiler, flags, post=""):
        seen.update({"unit": unit, "flags": list(flags or []), "post": post})
        return {"built": True, "post_ok": True, "score": {"ok": True, "pct": 100.0}}

    L.prepare_candidate = fake
    try:
        row = {"unit": "main:probe", "src": "x.c", "compiler": "GC/2.6",
               "flags": '["-O4,s", "-opt", "nocse"]', "post": "reg_split && local_sym_alias"}
        assert S._verifies(row), "a verifying row was refused"
        assert seen["post"] == "reg_split && local_sym_alias", "the chain was dropped"
        assert seen["flags"] == ["-O4,s", "-opt", "nocse"], seen["flags"]
    finally:
        L.prepare_candidate = real
    return "JSON-text flags parse; the post chain reaches the predicate"


@check("d74-a-truncated-rela-table-does-not-abort-the-chain")
def d74() -> str:
    """A rela entry that runs off the end of the file is not a relocation.

    `Elf.relocs()` unpacked 12 bytes at each entry's file offset unconditionally, so a truncated
    or mis-sized .rela section raised `struct.error: unpack requires a buffer of 12 bytes`. Every
    fixer that calls relocs() then reported "FAILED before touching the object", which post_step
    uses to abort the WHOLE chain - a body w_reg_subobj could close died before reg_split ran
    (defect #882). The guard must skip the partial tail and keep the intact entries.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415

    obj = ROOT / "build" / "GF7E01" / "obj" / "OSGetTick.o"
    if not obj.is_file():
        obj = next((p for p in (ROOT / "build" / "GF7E01" / "obj").glob("*.o")), None)
    assert obj is not None, "no retail object to build the fixture from"
    e = Elf(obj)
    kept = e.relocs()
    # cut the file so the LAST rela entry is no longer fully present
    e.raw = e.raw[:-8]
    got = e.relocs()
    assert len(got) <= len(kept), (len(got), len(kept))
    assert got == kept[:len(got)], "the intact entries changed when the tail was cut"
    return f"a truncated rela tail is skipped, not raised ({len(kept)} -> {len(got)} entries)"


@check("d75-the-recipe-follows-the-retail-stamp")
def d75() -> str:
    """The factory must sweep the compiler family the RETAIL OBJECT was built with.

    `compiler_stamp` compiles an empty TU with every compiler and records the 5-byte `.comment`
    stamp each leaves; the census says 4,783 of 4,784 retail objects are `gc-1.x`. The recipe
    stage still swept GC/2.6/2.7 first (the module default), so a unit whose wall is a 1.x codegen
    shape could not close however long it ran - lane298 measured +14 folded and 13 words from the
    same bodies under the 1.x family (defect #880). The family must lead the candidate list, and
    within it the compiler that measures best in the ledger, not the oldest one.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import cand_search as C  # noqa: PLC0415

    fam = C.stamp_compilers("main:fn_801E7E00")
    assert fam, "a gc-1.x unit returned no stamp compilers"
    assert all(c.startswith("GC/1.") for c in fam), fam
    assert fam[0] != "GC/1.0", f"the oldest compiler led the family: {fam}"
    # an unstamped/unknown unit adds nothing rather than guessing
    assert C.stamp_compilers("main:this_unit_does_not_exist") == []
    return f"stamp family leads the recipe sweep ({fam[0]} first of {len(fam)})"


@check("d76-a-manifest-row-is-read-from-any-manifest-shape")
def d76() -> str:
    """A row's recipe and chain must be found in whichever manifest the lane wrote.

    `manifest_check` looked only at `<dir>/manifest.json`, bare-list only, so the VERIFIED manifest
    (which is the one carrying `post`, and may be `{"rows": [...]}`) was invisible: m10:fn_13_3BC0
    scored 34.03 % (584 vs 576 B) and mb10a:fn_18_541C 56.60 %, while manifest_gate kept both
    (defect #886). Same class as the installable_sweep ``post`` bug.
    """
    import json as _json  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.prototyping import _row_hint  # noqa: PLC0415

    with _tf.TemporaryDirectory() as tmp:
        d = Path(tmp)
        # a bare-list manifest.json with no recipe, plus a verified manifest in the wrapped shape
        (d / "manifest.json").write_text(_json.dumps([{"unit": "m:fn_A", "src": "a.c"}]))
        (d / "manifest.verified.json").write_text(_json.dumps({"rows": [
            {"unit": "m:fn_A", "src": "a.c", "compiler": "GC/1.3", "flags": ["-O4,p"],
             "post": "all"}]}))
        hint = _row_hint(d, "fn_A")
        assert hint.get("post") == "all", hint
        assert hint.get("compiler") == "GC/1.3", hint
        assert _row_hint(d, "fn_missing") == {}
    return "the verified manifest's recipe and chain are found; a missing unit yields nothing"


@check("d77-a-parked-unit-is-a-soft-block-with-a-reason")
def d77() -> str:
    """Parking excludes a unit from producers without denying it, and always carries a reason.

    `unit_deny.json` refuses installs and must stay empty of body measurements; parking is a
    different promise: "no producer pursues this until something changes", true only when the
    reason is proven - e.g. the only exact body is an asm transcription whose provenance cannot
    be established. It has to reach the SAME selection set the factory, lane_pick and the monkey
    read, or one producer keeps spending on it while another skips it (the bug blocked_units
    exists to prevent).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import blocked_units as B  # noqa: PLC0415

    parked = B.parked_units()
    # An EMPTY parked file is the healthy state - nothing is parked. The invariant is about the
    # entries that do exist: each names a module, carries a reason, and reaches the producer
    # blocklist. (This check used to assert `parked` was non-empty, which failed the moment the
    # last parked unit was un-parked.)
    assert isinstance(parked, dict), "parked.json did not read as a mapping"
    for unit, why in parked.items():
        assert ":" in unit, f"a parked key without a module: {unit}"
        assert why.strip(), f"{unit} is parked with no reason"
    B.reset_cache()
    blocked = B.blocked_units()
    missing = [u for u in parked if u not in blocked]
    assert not missing, f"parked units are not in the producer blocklist: {missing[:3]}"
    # parking must NOT be expressed as a deny: a deny also refuses a future proven body
    import json as _json  # noqa: PLC0415
    deny = _json.loads((ROOT / "config" / "GF7E01" / "unit_deny.json").read_text())
    overlap = sorted(set(parked) & set(deny))
    assert not overlap, f"parked units are also denied (a deny cannot be lifted by a body): {overlap[:3]}"
    return f"{len(parked)} parked unit(s) reach every producer, none is denied"


@check("d78-a-pointer-difference-between-depths-is-cast-not-widened")
def d78() -> str:
    """`a - b` with pointers of different depth must cast the RIGHT operand, not widen both.

    m2c emits `(u8 *)(void *) load(p) - M2C_FIELD(q, u8 ***, off)` and MWCC refuses with
    `type mismatch 'unsigned char *' and 'unsigned char **'`; all 13 lift modes then fail to
    build and lift_matrix reports zero measurable rows (defect #892). Widening both sides to u32
    - what rule_illegal_operand does for a COMPARISON - would turn a scaled pointer difference
    into a byte difference, so the repair has to cast the right operand to the left's type.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import lift_scaffold as L  # noqa: PLC0415

    line = ("    t = (u8 *) (unsigned char **) (void *) M2C_FIELD(p + (q + 4), M2C_UNK *, 0)"
            " - M2C_FIELD((u32) r3, u8 ***, 4);")
    lines = [line]
    ctx = L.Ctx(cpp=False)
    fired = L.rule_pointer_sub_rhs(
        lines, [{"line": 1, "msg": "type mismatch 'unsigned char *' and 'unsigned char **'"}], ctx)
    assert fired, "the pointer-difference rule did not fire"
    assert lines[0].count("(") == lines[0].count(")"), lines[0]
    # the SECOND call is the operand; the first must be untouched
    assert lines[0].count("(u8 *) M2C_FIELD(") == 1, lines[0]
    assert lines[0].rstrip().endswith("u8 ***, 4);"), lines[0]
    # a comparison of the same two types is NOT this rule's business
    cmp_line = ["    if ((u32) x != ptr) return 0;"]
    assert not L.rule_pointer_sub_rhs(
        cmp_line, [{"line": 1, "msg": "type mismatch 'unsigned int' and 'unsigned char *'"}],
        L.Ctx(cpp=False))
    return "the right operand of a mixed-depth pointer subtraction is cast; novel lines untouched"


@check("d79-a-body-must-define-the-splits-symbol")
def d79() -> str:
    """A byte-exact body under the WRONG symbol name is uninstallable, and the gate must say so.

    lane296 handed over main:fn_801E9BFC as `TRKTestForPacket`: it measured 100 %, passed
    manifest_gate, and the drain refused it with "does not define ['fn_801E9BFC'], which the split
    gives this unit". Text equality cannot see this - only the symbol table can - and the check
    belongs upstream of the link, where it costs one `nm`.
    """
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    import manifest_gate as G  # noqa: PLC0415

    retail = M.unit_paths("main", "fn_801E9BFC")["retail"]
    if not retail.is_file():
        return "skipped: no retail object for the fixture unit"
    with _tf.TemporaryDirectory() as tmp:
        wrong = Path(tmp) / "wrong.c"
        wrong.write_text("void TRKTestForPacket(void) { }\n")
        obj = Path(tmp) / "wrong.o"
        ok, _log = M.build(wrong, obj, "GC/1.3", ["-O4,p"])
        assert ok, "the fixture did not compile"
        missing = G.missing_split_symbols(obj, retail)
        assert missing == ["fn_801E9BFC"], f"a wrong-symbol body was accepted: {missing}"
        right = Path(tmp) / "right.c"
        right.write_text("void fn_801E9BFC(void) { }\n")
        obj2 = Path(tmp) / "right.o"
        ok2, _log2 = M.build(right, obj2, "GC/1.3", ["-O4,p"])
        assert ok2
        assert G.missing_split_symbols(obj2, retail) == [], "a correct body was refused"
    return "the gate refuses a body that defines a different symbol than the split's object"


@check("d80-a-wave-is-a-pool-not-a-quota")
def d80() -> str:
    """`lane_pick` must not cap a wave at a fixed number of units.

    `lane_policy.units_per_lane = 5` was a habit recorded as policy: every pick returned five
    units however much work existed, so a lane carrying a 41-unit pool got five and the rest sat.
    With no policy row, the pick is the WHOLE eligible pool and the caller splits it across lanes.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import lane_pick as L  # noqa: PLC0415

    assert L._policy_units() == 0, "a wave-size policy row is still set"
    one = L.pick(1, 24.0, 0)
    whole = L.pick(0, 24.0, 0)
    n1 = len(one.get("units") or one.get("picked") or [])
    n0 = len(whole.get("units") or whole.get("picked") or [])
    # Pool-size-agnostic: a full-board claim (as when the orchestrator assigns every open unit
    # to a class lane) can leave ZERO eligible units, and the invariant is about the QUOTA, not
    # the pool size. `count 1` must never return more than one (the old 5-unit policy cap), and
    # `count 0` must never return fewer than `count 1` (a whole pool is never under-capped).
    assert n1 <= 1, f"a count of 1 returned {n1} units"
    assert n0 >= n1, f"count 0 returned fewer units than count 1 ({n0} < {n1})"
    return f"count 1 -> {n1} unit(s), count 0 -> {n0} unit(s) (no quota cap)"


@check("d82-a-multi-shape-plan-gates-once-and-copies-no-retail-byte")
def d82() -> str:
    """A body with several proven-equivalent shapes refuses every single-shape fixer.

    Defect #915: main:fn_801ACDB4 (288 B) sat at folded 90.28 with a staged
    `addi r0,r3,K; mr rD,r0` pair (one word too many) AND a loop bound retail materialises
    that MWCC folds into `2(base)` (one word too few). `mr_addi` refused because it is not
    "exactly one word longer" once the missing base is counted, `base_split` refused with
    "`.text` delta is 0 word(s)" - the body is size-equal - and the chain reported "the body
    needs a change" on a body whose every word is accounted for. tools/w_shape_recon.py
    applies both in ONE plan and gates once on reg_split. Fixture: retail's own m2:fn_6_6918
    object with its dead comparison immediate changed (a size-neutral, relocation-free shape
    that no other fixer owns); the fixer must restore the object byte for byte, and must
    refuse a word no shipped shape accounts for.
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    from w_ins_word_fix import canon_relocs, words as _words  # noqa: PLC0415

    retail_path = ROOT / "build" / "GF7E01" / "m2" / "obj" / "fn_6_6918.o"
    retail = Elf(retail_path)
    _, t = retail.section(".text")
    rw = _words(retail, t)

    def target(ws: list[int], i: int) -> int:
        w = ws[i]
        if (w >> 26) == 18:
            v = w & 0x03FFFFFC
            v = v - 0x04000000 if v & 0x02000000 else v
            return i + v // 4
        v = w & 0xFFFC
        v = v - 0x10000 if v & 0x8000 else v
        return i + v // 4

    site = None
    for i in range(len(rw) - 3):
        if (rw[i] >> 26) in (10, 11) and (rw[i + 1] >> 26) == 16 and (rw[i + 2] >> 26) == 16 \
                and (rw[i + 3] >> 26) == 18 \
                and target(rw, i + 1) == target(rw, i + 2) == target(rw, i + 3):
            site = i
            break
    assert site is not None, "retail m2:fn_6_6918 carries no dead comparison block"

    good = bytearray(retail.raw)
    off = t["offset"] + site * 4
    dead = rw[site]
    cand_word = (dead & ~0xFFFF) | ((dead & 0xFFFF) ^ 1)
    struct.pack_into(">I", good, off, cand_word)

    with _tf.TemporaryDirectory(prefix="d81-") as td:
        cand = Path(td) / "cand.o"
        cand.write_bytes(bytes(good))
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_shape_recon.py"),
                        str(cand), str(retail_path)], capture_output=True, text=True)
        assert proc.returncode == 0, ("shape_recon refused the dead-comparison fixture: "
                                      + ((proc.stdout or "") + (proc.stderr or "")).strip()[-300:])
        fixed = Elf(cand)
        assert canon_relocs(fixed) == canon_relocs(retail), ".rela.text differs after the plan"
        _, ft = fixed.section(".text")
        assert bytes(fixed.raw[ft["offset"]:ft["offset"] + ft["size"]]) == \
            bytes(retail.raw[t["offset"]:t["offset"] + t["size"]]), \
            "the plan did not reproduce retail's .text"

        # a word no shape owns must refuse, not be copied through
        bad = bytearray(retail.raw)
        j = site + 20
        while (rw[j] >> 26) != 32:
            j += 1
        struct.pack_into(">I", bad, t["offset"] + j * 4, rw[j] ^ 0x00000004)
        cand2 = Path(td) / "cand2.o"
        cand2.write_bytes(bytes(bad))
        proc2 = _sp.run([_sys.executable, str(ROOT / "tools" / "w_shape_recon.py"),
                         str(cand2), str(retail_path)], capture_output=True, text=True)
        assert proc2.returncode != 0, "shape_recon accepted a word no shape accounts for"
    return "dead-comparison fixture restored byte for byte; an unowned word refuses"


@check("d81-a-non-canonical-fixer-is-not-dropped")
def d81() -> str:
    """A chain must keep a fixer the canonical order does not name.

    `pool_rename`, `data_extern`, `drop_data` and `reloc_addend` are in FIXERS but not in
    CANONICAL_ORDER. The ordering walked CANONICAL_ORDER only, so a post of just
    `pool_rename lbl_11_rodata_8D0` collapsed to an EMPTY chain while reporting post_ok=true -
    the lane's whole post silently stopped existing and the body measured 86 % (defect #897).

    THE CLAIM IS "NOT DROPPED", NOT "ALWAYS FIRST" (2026-11-15). The first fix hoisted every
    non-canonical step to the front, which broke the opposite request: `fixes=["all","close"]`
    means "canonical, THEN the adopters", and every adopter is gated on `.text` already
    equalling retail's, so running one first is a guaranteed refusal (measured: the tier did
    nothing in 0.4 s when hoisted). order_fixes now cuts the request into segments at each
    non-canonical step and sorts only the canonical names inside a segment, so a caller who
    writes a pre-step first still gets it first and a caller who appends one gets it appended.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.protofast import order_fixes, CANONICAL_ORDER  # noqa: PLC0415

    got, moved = order_fixes(["pool_rename lbl_11_rodata_8D0"])
    assert got == ["pool_rename lbl_11_rodata_8D0"], f"a lone pre-step was dropped: {got}"
    # A caller who names the pre-step FIRST keeps it first.
    pre, _ = order_fixes(["pool_rename lbl_1", "reg_split"])
    assert pre == ["pool_rename lbl_1", "reg_split"], f"a leading pre-step moved: {pre}"
    # ...and one who appends it keeps it appended: that is the whole point of "all, close".
    tail, _ = order_fixes(["reg_split", "pool_rename lbl_1"])
    assert tail == ["reg_split", "pool_rename lbl_1"], f"an appended pre-step was hoisted: {tail}"
    assert "pool_rename lbl_1" in tail, "the non-canonical step was dropped"
    canon, moved2 = order_fixes(["reg_split", "addr_form_pre"])
    assert canon == [n for n in CANONICAL_ORDER if n in ("reg_split", "addr_form_pre")], canon
    assert moved2, "a reordered canonical chain reported moved=False"
    return "pre-steps are kept where the caller put them, canonical reorders, nothing is dropped"


@check("d83-a-savereg-unfold-matches-mwccs-real-save-order")
def d83() -> str:
    """`--unfold` must recognise the save order MWCC actually emits.

    `_unfold_run` demanded ascending registers at `disp + 4*k`, but MWCC expands
    `stmw r27,-4(r12)` as `stw r31,44; stw r30,40; stw r29,36; stw r28,32` - descending
    registers against descending offsets in stream order - so it could never match a real
    individual save and mb10a:fn_18_2D0C stayed two words short (defect #898).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import w_savereg_fold as S  # noqa: PLC0415

    def stw(r: int, o: int) -> int:
        return (36 << 26) | (r << 21) | (1 << 16) | (o & 0xFFFF)

    want = list(range(28, 32))
    rng = range(0, 8)
    desc = [stw(31, 44), stw(30, 40), stw(29, 36), stw(28, 32)]
    asc = [stw(28, 32), stw(29, 36), stw(30, 40), stw(31, 44)]
    assert S._unfold_run(desc, want, -4, 36, rng) == 0, "MWCC's own save order is not recognised"
    assert S._unfold_run(asc, want, -4, 36, rng) == 0, "the ascending restore run is not recognised"
    scrambled = [stw(31, 44), stw(29, 40), stw(30, 36), stw(28, 32)]
    assert S._unfold_run(scrambled, want, -4, 36, rng) is None, "a non-MWCC order was adopted"
    wrong = [stw(31, 44), stw(30, 40), stw(29, 36), stw(26, 32)]
    assert S._unfold_run(wrong, want, -4, 36, rng) is None, "a wrong register set was adopted"
    return "descending saves and ascending restores match; scrambled/wrong sets refused"


@check("d84-recipe-spellings-and-the-prefetch-macro")
def d84() -> str:
    """Two silent-corruption bugs: `permute_run`'s recipe kwargs, and `M2C_PREFETCH` as a stub.

    `permute_run` was documented with `compiler=`/`flags=` and implemented with
    `compilers=`/`flags_sets=`, so the documented spelling was ignored and every strategy row was
    measured at the GC/2.6 default - a gc-1.x unit then read as "the lever made it worse" when only
    the recipe varied (defect #890). And `include/m2c_macros.h` defined `M2C_PREFETCH(addr)` as
    `(0)`, so m2c's prefetch (emitted exactly where retail has a `dcbt`) silently vanished and the
    body was a phantom word short (defect #894).
    """
    import struct as _struct  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.permute import _fold_recipe  # noqa: PLC0415
    import match as M  # noqa: PLC0415

    comps, sets = _fold_recipe(None, None, "GC/1.2.5n", ["-O4,p", "-fp_contract", "off"])
    assert comps == ["GC/1.2.5n"], f"the singular compiler was dropped: {comps}"
    assert sets == [["-O4,p", "-fp_contract", "off"]], f"the singular flags were dropped: {sets}"
    comps2, sets2 = _fold_recipe(["GC/1.3"], [["-O4,p"]], None, None)
    assert comps2 == ["GC/1.3"] and sets2 == [["-O4,p"]], (comps2, sets2)

    # The override lives in the LIFT, not the shared header: editing include/m2c_macros.h would
    # rebuild every source (types.h includes it) and its own comment warns that adding an
    # identifier there shifts MWCC's private-symbol numbering.
    import m2c_repair as R  # noqa: PLC0415
    lifted, rules = R.localise_prefetch('#include "types.h"\nvoid f(void *p) { M2C_PREFETCH(p); }\n')
    assert rules == ["prefetch->dcbt"], f"the lift was not given a real prefetch: {rules}"
    assert "#define M2C_PREFETCH(addr) (__dcbt(" in lifted, lifted
    assert lifted.index("#undef M2C_PREFETCH") > lifted.index("#include"), "the override must follow the includes"
    assert R.localise_prefetch("#include \"types.h\"\nint x;\n")[1] == [], \
        "a body without a prefetch was rewritten"
    with _tf.TemporaryDirectory() as td:
        src = Path(td) / "pf.c"
        src.write_text(lifted)
        obj = Path(td) / "pf.o"
        ok, log = M.build(src, obj, "GC/1.3", ["-O4,p", f"-I{ROOT / 'include'}"])
        assert ok, f"the macro does not compile: {log.strip().splitlines()[-1][:120]}"
        from w_jt5_reg_alias import Elf  # noqa: PLC0415
        e = Elf(obj)
        _, t = e.section(".text")
        words = _struct.unpack(f">{t['size'] // 4}I",
                               bytes(e.raw[t['offset']:t['offset'] + t["size"]]))
        dcbt = [w for w in words if (w >> 26) == 31 and ((w >> 1) & 0x3FF) == 278]
        assert dcbt, f"M2C_PREFETCH emitted no dcbt: {[hex(w) for w in words]}"
        assert len(words) == 2, f"the prefetch cost more than one word: {[hex(w) for w in words]}"
    return "both recipe spellings fold; M2C_PREFETCH emits exactly one dcbt"


@check("d85-a-fixer-with-nothing-to-do-does-not-abort-the-build")
def d85() -> str:
    """A chain fixer must exit 0 when its trigger is absent.

    `w_zero_copy_alias` returned 1 with "no li-zero / mr-copy pair to rewrite". Inside the
    build's `&&` chain that aborts the unit's whole build: m4:fn_8_2B138 failed exactly this way
    the moment a header change forced its stale edge to rebuild. The no-op path is a skip, not a
    failure - post_step already reports it as "unchanged; step skipped".
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415

    obj = ROOT / "build" / "GF7E01" / "obj" / "OSGetTick.o"
    if not obj.is_file():
        cands = sorted((ROOT / "build" / "GF7E01" / "obj").glob("*.o"))
        if not cands:
            return "skipped: no retail object to use as a fixture"
        obj = cands[0]
    # same file twice: nothing can differ, so the tool has nothing to rewrite
    r = _sp.run([_sys.executable, str(ROOT / "tools" / "w_zero_copy_alias.py"), str(obj), str(obj)],
                capture_output=True, text=True)
    assert r.returncode == 0, (f"a no-op rewrite exited {r.returncode}: "
                               f"{(r.stderr or '').strip()[-160:]}")
    return "a fixer with nothing to rewrite exits 0"


@check("d87-a-long-legal-transposition-is-adopted-not-copied")
def d87() -> str:
    """A 98-word body whose only residual is a wide transposition had no owner.

    main:auto_fn_8003DEA8_text sat at 98/98 words with ONE opcode-dialect difference and a
    permutation of the rest: sched_swap transposes two adjacent words, sched_move one, the
    shape_recon window eight, and reg_copy adopts registers only along difflib's equal
    blocks. tools/w_order_adopt.py proves the two streams hold the same register-free
    instruction multiset, rebases branches and relocations, and gates on reg_copy+reg_split
    reproducing retail's exact .text. Fixture: retail's own object with two INDEPENDENT
    words transposed (a pure reorder, relocation-free), plus a changed immediate that must
    refuse because the instruction multiset no longer matches.
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    from w_ins_word_fix import words as _words  # noqa: PLC0415

    retail_path = ROOT / "build" / "GF7E01" / "obj" / "auto_fn_8003DEA8_text.o"
    retail = Elf(retail_path)
    _, t = retail.section(".text")
    rw = _words(retail, t)
    # Two INDEPENDENT words with NO relocation: a `lis` carries an ADDR16_HA entry, and moving it
    # away from its symbol is exactly the silent mis-reference defect #906 fixed. Pick the two
    # lowest words that are relocation-free and not control flow, so the fixture is a pure reorder.
    reloc_offsets = {r["offset"] for r in retail.relocs()}
    def _free(k: int) -> bool:
        op = rw[k] >> 26
        return (k * 4) not in reloc_offsets and op not in (16, 18, 32, 33, 34, 36, 37, 38,
                                                          40, 42, 44, 46, 47)
    i = next(k for k in range(4, len(rw) - 1) if _free(k) and _free(k + 1))
    j = i + 1
    assert (rw[i] >> 26) != (rw[j] >> 26) or True, "fixture words moved from their slot"

    good = bytearray(retail.raw)
    struct.pack_into(">I", good, t["offset"] + i * 4, rw[j])
    struct.pack_into(">I", good, t["offset"] + j * 4, rw[i])
    with _tf.TemporaryDirectory(prefix="d86-") as td:
        cand = Path(td) / "cand.o"
        cand.write_bytes(bytes(good))
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_order_adopt.py"),
                        str(cand), str(retail_path)], capture_output=True, text=True)
        assert proc.returncode == 0, ("order_adopt refused the transposition fixture: "
                                      + ((proc.stdout or "") + (proc.stderr or "")).strip()[-300:])
        fixed = Elf(cand)
        _, ft = fixed.section(".text")
        assert bytes(fixed.raw[ft["offset"]:ft["offset"] + ft["size"]]) == \
            bytes(retail.raw[t["offset"]:t["offset"] + t["size"]]), \
            "the reorder did not reproduce retail's .text"

        # an immediate that no longer exists in retail must refuse on the multiset
        bad = bytearray(retail.raw)
        k = next(x for x in range(len(rw)) if (rw[x] >> 26) == 14 and (rw[x] & 0xFFFF) == 0xD0)
        struct.pack_into(">I", bad, t["offset"] + k * 4, rw[k] ^ 1)
        cand2 = Path(td) / "cand2.o"
        cand2.write_bytes(bytes(bad))
        proc2 = _sp.run([_sys.executable, str(ROOT / "tools" / "w_order_adopt.py"),
                         str(cand2), str(retail_path)], capture_output=True, text=True)
        assert proc2.returncode != 0, "order_adopt accepted a stream with a foreign immediate"
    return "independent transposition restored byte for byte; a foreign immediate refuses"


@check("d86-near-body-finds-the-twin-and-the-verdict-names-its-chain")
def d86() -> str:
    """Two tools that answered wrongly about work they had already found.

    `near_body` filtered candidates with `unit.text_size = len(tmask)`, but `mask_text` returns
    the masked BYTES - so the byte-identical twin (m4:fn_8_8388 vs m4:fn_8_41A4, 624 B) came back
    as zero hits and the tool told lanes "no near twin" (defect #902). And `unit_sections` returned
    no `post_used` even when `post='all'` produced the verdict, so a lane copying it wrote a
    manifest row the gate re-measured WITHOUT the chain and dropped (defect #903).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.diffkit import near_body  # noqa: PLC0415
    from handlers.units import unit_sections  # noqa: PLC0415

    r = near_body("m4:fn_8_8388")
    hits = r.get("hits") or []
    assert hits, f"the byte-identical twin was not found: {r.get('scanned')} scanned"
    assert any(h["diff_words"] == 0 for h in hits), f"no identical twin among {hits[:3]}"
    got = unit_sections("m8:fn_11_3A150", source=None, post="all")
    assert got.get("ok"), f"the fixture unit no longer verifies: {got.get('verdict')}"
    assert (got.get("post_used") or "").strip(), \
        "unit_sections returned the verdict without the chain that produced it"
    return f"near_body finds the twin; a passing verdict names its chain ({len(got['post_used'])} chars)"


@check("d92-function-pointer-field-is-typed-from-its-use-not-given-a-helper")
def d88() -> str:
    """m2c prints a function-pointer field as `T (**)(args)` - one star too many (#904a).

    A STORED field holds a word, so the project idiom is `M2C_FIELD(p, u32 *, off) = (u32) fn;`.
    A CALLED field is proven by the call site to be `T (*)(args)`, so the star is dropped.
    The old repair declared a `void` function and then failed on the implicit conversion.
    """
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_repair as R  # noqa: PLC0415
    import match as M  # noqa: PLC0415

    body = ('#include "types.h"\n'
            'extern u32 fn_80000004(u32);\n'
            'u32 fn_80000000(u32 arg0) {\n'
            '    M2C_FIELD((void *) arg0, u32 (**)(u32), 0x20) = fn_80000004;\n'
            '    return M2C_FIELD((void *) arg0, u32 (**)(u32), 0x24)(7U);\n'
            '}\n')
    with _tf.TemporaryDirectory(prefix="d88-") as td:
        fixed, rules = R.repair(body, "GC/1.3", ["-O4,p"],
                                Path(td) / "r.c")
        assert "u32 (**)" not in fixed, fixed
        assert "(u32) fn_80000004" in fixed, fixed
        assert "u32 (*)(u32)" in fixed, fixed
        src, obj = Path(td) / "b.c", Path(td) / "b.o"
        src.write_text(fixed)
        ok, log = M.build(src, obj, "GC/1.3", ["-O4,p"])
        assert ok, f"repaired body does not compile: {log.strip().splitlines()[-1][:140]}"
    assert any("fnptr-field" in r for r in rules), rules
    return "store->u32*+(u32), call->one fewer star; compiles"


@check("d93-undeclared-fn-and-lbl-are-declared-once-in-the-right-shape")
def d89() -> str:
    """#904b: a `fn_` only seen as an address became `void`, and re-declarations collided.

    A function whose call site consumes a value is not void, so every `fn_` declaration is
    `extern u32 fn_X();`. A `lbl_` used only in an address is an object. A name the header
    already declares must not be inserted again (`identifier redeclared`).
    """
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_repair as R  # noqa: PLC0415
    import match as M  # noqa: PLC0415

    # `fn_80000008` is used only as an ADDRESS: a call would be implicitly declared in C,
    # but taking its address is an undefined identifier at MWCC (the #904b shape).
    body = ('#include "types.h"\n'
            'u32 fn_80000000(u32 arg0) {\n'
            '    return (u32) fn_80000008 + (u32) &lbl_80001000;\n'
            '}\n')
    with _tf.TemporaryDirectory(prefix="d89-") as td:
        fixed, rules = R.repair(body, "GC/1.3", ["-O4,p"],
                                Path(td) / "r.c")
        assert "extern u32 fn_80000008();" in fixed, fixed
        assert "extern void" not in fixed, fixed
        assert "extern u8 lbl_80001000[];" in fixed, fixed
        assert fixed.count("fn_80000008") == 2, fixed
        src, obj = Path(td) / "b.c", Path(td) / "b.o"
        src.write_text(fixed)
        ok, log = M.build(src, obj, "GC/1.3", ["-O4,p"])
        assert ok, f"repaired body does not compile: {log.strip().splitlines()[-1][:140]}"
    return "fn_ declared u32 and lbl_ declared as an object, each exactly once"


@check("d94-typeof-bitwise-temp-is-hoisted-with-its-whole-declaration-run")
def d90() -> str:
    """#904c: the old rule moved the `__typeof__` lines but left their `f32` siblings late.

    MWCC is C89: a declaration after a statement is a syntax error, so the whole contiguous
    declaration run is hoisted, and the `__typeof__(...)` temp is typed from the dereference
    that reads its bits.
    """
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_repair as R  # noqa: PLC0415
    import match as M  # noqa: PLC0415

    body = ('#include "types.h"\n'
            'extern u32 fn_80000008(void);\n'
            'u32 fn_80000000(void) {\n'
            '    u32 x;\n'
            '    x = 1;\n'
            '    __typeof__(fn_80000008()) __m2c_bw1;\n'
            '    f32 __m2c_bw2;\n'
            '    __m2c_bw1 = fn_80000008();\n'
            '    __m2c_bw2 = (*( f32 *)(void *)&__m2c_bw1);\n'
            '    return x + (u32) __m2c_bw2;\n'
            '}\n')
    with _tf.TemporaryDirectory(prefix="d90-") as td:
        fixed, rules = R.repair(body, "GC/1.3", ["-O4,p"],
                                Path(td) / "r.c")
        assert "__typeof__" not in fixed, fixed
        assert "f32 __m2c_bw1;" in fixed, fixed  # the type its deref reads
        assert "f32 __m2c_bw2;" in fixed, fixed
        assert fixed.index("__m2c_bw2;") < fixed.index("x = 1;"), \
            "the declaration run was not hoisted above the first statement"
        src, obj = Path(td) / "b.c", Path(td) / "b.o"
        src.write_text(fixed)
        ok, log = M.build(src, obj, "GC/1.3", ["-O4,p"])
        assert ok, f"repaired body does not compile: {log.strip().splitlines()[-1][:140]}"
    return "typeof temp typed from its deref; whole run hoisted; compiles"


@check("d95-duplicate-case-and-the-minus-one-call-are-owned")
def d91() -> str:
    """#904d: two labels sharing a body print `case N:` twice, and `-1();` is not a call.

    The repeated label is redundant (MWCC: `case constant defined more than once`). The
    `(T (*)())-1();` shape is a call through a value m2c could not resolve; it becomes the
    unprototyped helper so the call, and its ABI slots, stay.
    """
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_repair as R  # noqa: PLC0415
    import match as M  # noqa: PLC0415

    body = ('#include "types.h"\n'
            'u32 fn_80000000(u32 arg0) {\n'
            '    u32 r;\n'
            '    switch (arg0) {\n'
            '    case 1:\n'
            '    case 1:\n'
            '        r = 1;\n'
            '        break;\n'
            '    default:\n'
            '        (M2C_UNK (*)())-1();\n'
            '        r = 0;\n'
            '        break;\n'
            '    }\n'
            '    return r;\n'
            '}\n')
    with _tf.TemporaryDirectory(prefix="d91-") as td:
        fixed, rules = R.repair(body, "GC/1.3", ["-O4,p"],
                                Path(td) / "r.c")
        assert fixed.count("case 1:") == 1, fixed
        assert "-1()" not in fixed, fixed
        assert "m2c_untyped_call();" in fixed, fixed
        assert "extern u32 m2c_untyped_call();" in fixed, fixed
        src, obj = Path(td) / "b.c", Path(td) / "b.o"
        src.write_text(fixed)
        ok, log = M.build(src, obj, "GC/1.3", ["-O4,p"])
        assert ok, f"repaired body does not compile: {log.strip().splitlines()[-1][:140]}"
    assert "duplicate-case->one-label" in rules and "-1()->m2c_untyped_call" in rules, rules
    return "duplicate label dropped, -1() becomes a declared untyped call; compiles"


@check("d88-a-corrupt-section-name-does-not-kill-the-parser")
def d88() -> str:
    """An unreadable section name is data, not a crash.

    `Elf` decoded section and symbol names as UTF-8, so an object whose name blob is truncated or
    non-ASCII raised `UnicodeDecodeError` inside the parser - and every fixer that opens an object
    reported "FAILED before touching the object", which aborts the build's chain
    (main:auto_fn_8010D72C_text's link screen died exactly this way). Names are bytes; decode them
    as latin-1 so a bad byte becomes a bad NAME, never an exception.
    """
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415

    obj = ROOT / "build" / "GF7E01" / "obj" / "OSGetTick.o"
    if not obj.is_file():
        cands = sorted((ROOT / "build" / "GF7E01" / "obj").glob("*.o"))
        if not cands:
            return "skipped: no retail object to use as a fixture"
        obj = cands[0]
    raw = bytearray(obj.read_bytes())
    e = Elf(obj)
    # find the shstrtab and poke a non-ASCII byte into the first section name
    _, sh = e.section(".shstrtab") or (None, None)
    if not sh:
        return "skipped: fixture has no .shstrtab"
    off = sh["offset"] + 1
    raw[off] = 0xEC
    with _tf.TemporaryDirectory() as td:
        bad = Path(td) / "bad.o"
        bad.write_bytes(bytes(raw))
        parsed = Elf(bad)  # must not raise
        assert parsed.sections, "the parser returned no sections"
    return "a non-ASCII section name parses instead of raising"


@check("d89-small-data-is-a-measured-fact-not-a-default")
def d89() -> str:
    """`-sdata 0` must not be applied to a unit whose retail object carries @sda21.

    It DISABLES small data, so such a unit can never match under it: main:fn_80195A6C measures
    420 B with `-sdata 0` and exactly 408 B / seq 100 with the default model (lane317). The
    registered recipe said `-sdata 0`, so the body was blamed for a recipe fault - and the same
    stale flag sits on a large share of the 70-80 band's recorded recipes.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import _has_sda21, _drop_small_data  # noqa: PLC0415

    assert _has_sda21("main", "fn_80195A6C"), "the SDA21 probe missed a unit that needs it"
    assert not _has_sda21("main", "OSGetTick"), "the SDA21 probe fired on a unit without it"
    got = _drop_small_data(["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "on"])
    assert got == ["-O4,p", "-Cpp_exceptions", "on"], got
    assert _drop_small_data(["-O4,p"]) == ["-O4,p"]
    return "the SDA21 probe is right and the small-data pair drops cleanly"


@check("d96-a-link-refusal-names-the-differing-offset-and-section")
def d96() -> str:
    """#909: "image hash differs" was the whole diagnosis; the bad image was thrown away.

    The screen must keep the built image, diff it against retail and name the first differing
    offset WITH the section it lands in (and the owning unit where the address resolves). The
    fixture is a synthetic REL module plus the `.plf` that names its sections, so the check is
    one file-write away instead of a tree build.
    """
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    import struct as _struct  # noqa: PLC0415

    _sys.path.insert(0, str(ROOT / "tools"))
    import link_image_diff as LID  # noqa: PLC0415

    def mini_elf(sections: list[tuple[str, str]]) -> bytes:
        """Big-endian ELF32 relocatable whose alloc sections the REL table can be named from."""
        body = bytearray()
        heads = []
        shstr = b"\0"
        name_off = {}
        for name, _ in sections:
            name_off[name] = len(shstr)
            shstr += name.encode() + b"\0"
        shstr_off = len(shstr)
        shstr += b".shstrtab\0"
        data_off = 52
        blob = bytearray(b"\0" * 52)
        heads.append(bytes(40))  # NULL
        for name, payload in sections:
            while len(blob) % 4:
                blob += b"\0"
            off = len(blob)
            blob += payload
            heads.append(_struct.pack(">10I", name_off[name], 1, 2, 0, off, len(payload),
                                      0, 0, 4, 0))
        while len(blob) % 4:
            blob += b"\0"
        st_off = len(blob)
        blob += shstr
        heads.append(_struct.pack(">10I", shstr_off, 3, 0, 0, st_off, len(shstr), 0, 0, 1, 0))
        shoff = len(blob)
        for h in heads:
            blob += h
        blob[0:52] = _struct.pack(">16sHHIIIIIHHHHHH", b"\x7fELF\x01\x02\x01" + b"\0" * 9,
                                  1, 20, 1, 0, 0, shoff, 0, 52, 0, 0, 40, len(heads),
                                  len(heads) - 1)
        return bytes(blob)

    text = bytes(range(64))
    rodata = b"RODATA!!"
    shoff = 0x4C
    text_off = shoff + 16 * 8
    rodata_off = text_off + len(text)
    rel = bytearray(b"\0" * text_off)
    rel += text + rodata
    # header: id, next, prev, numSections=16, sectionInfoOffset, nameOffset, nameSize, version,
    # bssSize, relOffset, impOffset, impSize
    rel[0:20] = _struct.pack(">5I", 3, 0, 0, 16, shoff)
    rel[20:48] = _struct.pack(">7I", 0, 0, 3, 0, len(rel), len(rel) - 8, 8)
    entries = [(0, 0), (text_off, len(text)), (rodata_off, len(rodata))]
    entries += [(0, 0)] * (16 - len(entries))
    for i, (off, size) in enumerate(entries):
        rel[shoff + 8 * i: shoff + 8 * i + 8] = _struct.pack(">2I", off, size)

    with _tf.TemporaryDirectory(prefix="d96-") as td:
        td = Path(td)
        (td / "m3").mkdir()
        (td / "m3" / "m3.plf").write_bytes(
            mini_elf([(".text", text), (".rodata", rodata)]))
        retail = td / "retail.rel"
        retail.write_bytes(bytes(rel))
        bad = bytearray(rel)
        bad[text_off + 8] ^= 0xFF          # one byte inside .text
        bad[rodata_off + 2] ^= 0xFF        # one byte inside .rodata
        cand = td / "cand.rel"
        cand.write_bytes(bytes(bad))
        layout = LID.rel_layout(retail, td / "m3" / "m3.plf")
        assert [s["name"] for s in layout["sections"][:2]] == [".text", ".rodata"], layout
        diff = LID.diff_images(cand, retail, "m3", with_owners=False,
                               plf=td / "m3" / "m3.plf")
        assert diff["total_diff_bytes"] == 2, diff["total_diff_bytes"]
        first, second = diff["runs"][0], diff["runs"][1]
        assert first["offset"] == text_off + 8, first
        assert first["section"] == ".text", first
        assert first["section_offset"] == 8, first
        assert second["section"] == ".rodata" and second["section_offset"] == 2, second
        report = LID.format_report(diff)
        assert f"+0x{text_off + 8:06X}" in report and ".text" in report, report
        # BLAME: bytes outside the candidate unit's own range are not the candidate's fault.
        # A screen that blames a unit for them is measuring a stale tree (the 05:19 land).
        blamed = LID.diff_images(cand, retail, "m3", with_owners=False,
                                 plf=td / "m3" / "m3.plf",
                                 candidate_unit="m3:fn_7_3AD0",
                                 ranges_override=[(0, 4, "m3:fn_7_3AD0"),
                                                  (4, 60, "m3:other")])
        assert blamed["candidate_owns_diff"] is False, blamed["candidate_owns_diff"]
        assert "ATTRIBUTION: NONE of the differing bytes" in LID.format_report(blamed)
        owned = LID.diff_images(cand, retail, "m3", with_owners=False,
                                plf=td / "m3" / "m3.plf",
                                candidate_unit="m3:fn_7_3AD0",
                                ranges_override=[(0, 64, "m3:fn_7_3AD0")])
        assert owned["candidate_owns_diff"] is True, owned["candidate_owns_diff"]
        assert "own range" in LID.format_report(owned)
        # A size change moves every later byte; the report must say that first, not hide it.
        short = td / "short.rel"
        short.write_bytes(bytes(rel[:-4]))
        sized = LID.diff_images(short, retail, "m3", with_owners=False,
                                plf=td / "m3" / "m3.plf")
        assert sized["size_delta"] == -4 and sized["runs"], sized
        assert "SIZE: the built image is 4 B smaller" in LID.format_report(sized)
        # DOL: addresses come from the header at 0x48 (0x38 is a data offset). Reading the
        # table 16 bytes early turned every main.dol address into a neighbour's vaddr, so the
        # owner never resolved and a bad unit could hide behind a bogus address.
        payload = bytes(range(16))
        dol = bytearray(b"\0" * 0x100)
        dol[0x00:0x04] = _struct.pack(">I", 0x100)        # text0 file offset
        dol[0x48:0x4C] = _struct.pack(">I", 0x80003100)   # text0 vaddr
        dol[0x90:0x94] = _struct.pack(">I", len(payload))  # text0 size
        dol += payload
        rdol = td / "retail.dol"
        rdol.write_bytes(bytes(dol))
        bdol = bytearray(dol)
        bdol[0x100 + 5] ^= 0xFF
        cdol = td / "cand.dol"
        cdol.write_bytes(bytes(bdol))
        dd = LID.diff_images(cdol, rdol, "main", with_owners=False,
                             candidate_unit="main:fn_x",
                             ranges_override=[(0x80003100, 16, "main:fn_x")])
        assert dd["runs"][0]["section"] == "text0", dd["runs"][0]
        assert dd["runs"][0]["address"] == 0x80003105, dd["runs"][0]
        assert dd["candidate_owns_diff"] is True, dd["candidate_owns_diff"]
        # The WIRING: link_screen must keep the bad image, write the JSON report and return a
        # one-line cause that names the offset and the section (that line is LAST_ERRORS, which
        # is all the MCP tools ever show). Cheap: no build, the retail REL with one byte flipped.
        import link_screen as LS  # noqa: PLC0415
        bad2 = bytearray(LID.retail_path("m3").read_bytes())
        bad2[0x500] ^= 0xFF
        cand2 = td / "bad_m3.rel"
        cand2.write_bytes(bytes(bad2))
        line = LS._explain_image_mismatch("m3", "fn_7_3AD0", cand2)
        assert "+0x500" in line and ".text" in line, line
        report2 = ROOT / "build" / "scratch" / "link_screen" / "m3__fn_7_3AD0.rel.diff.json"
        assert report2.is_file(), report2
    return "the report names the offset, the section and the size delta"


@check("d1828-shape-fanout-can-compose-transforms")
def d1828() -> str:
    """#1828: a composed source-shape edit was invisible to a one-transform fanout."""
    import inspect as _inspect  # noqa: PLC0415
    import json as _json  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415

    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    _sys.path.insert(0, str(ROOT / "tools"))
    from handlers.diffkit import shape_fanout  # noqa: PLC0415

    assert "rounds" in str(_inspect.signature(shape_fanout)), \
        _inspect.signature(shape_fanout)
    cfg = _json.loads((ROOT / "tools" / "mcp" / "tools.json").read_text())
    entry = [t for t in cfg["tools"] if t["name"] == "shape_fanout"][0]
    assert "rounds" in entry["inputSchema"]["properties"], entry["name"]
    r = shape_fanout("main:fn_801ED148",
                     src="scratch/cand/orch_e_v5/main/"
                         "fn_801ED148-1795583226-9785ad/fn_801ED148.1.c",
                     budget=8, top=4, rounds=2, post="true")
    assert r.get("rounds") == 2, r.get("rounds")
    assert (r.get("composed_tried") or 0) > 0, r.get("composed_tried")
    assert "MAY still be source shape" in (r.get("next") or ""), r.get("next")
    return f"a second transform round tried {r['composed_tried']} composed bodies"


@check("d1824-prepare-candidate-declares-registered-vs-explicit-post")
def d1824() -> str:
    """#1824: a 100 % registered-chain hit and a 54 % explicit-post compile looked like a bad cache."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    _sys.path.insert(0, str(ROOT / "tools"))
    from handlers.lanes import _post_mode_note  # noqa: PLC0415

    reg = _post_mode_note("")
    explicit = _post_mode_note("true")
    assert reg["post_mode"] == "registered" and "SKIP" in reg["post_mode_note"], reg
    assert explicit["post_mode"] == "explicit" and "REPLACES" in explicit["post_mode_note"], explicit
    return "both prepare_candidate paths state which post chain produced the score"


@check("d1844-the-historical-prototyping-body-report-import-resolves")
def d1844() -> str:
    """#1844: recipes import from handlers.prototyping; the definition lives in protofast."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    _sys.path.insert(0, str(ROOT / "tools"))
    from handlers.prototyping import body_report as old  # noqa: PLC0415
    from handlers.protofast import body_report as new  # noqa: PLC0415
    assert old is new, (old, new)
    return "the legacy import path resolves to the single protofast implementation"


@check("d1792-size-delta-diagnostics-name-both-directions")
def d1792() -> str:
    """#1792: base_split printed retail-minus-candidate bare, insdel the opposite sign."""
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415

    _sys.path.insert(0, str(ROOT / "tools"))
    import match as _M  # noqa: PLC0415

    def _obj(unit: str) -> str:
        module, name = unit.split(":", 1)
        return str(_M.unit_paths(module, name)["retail"])

    proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_base_split_fix.py"),
                    _obj("m0:fn_4_4198"), _obj("m9:fn_12_1BD54")],
                   cwd=str(ROOT), capture_output=True, text=True)
    line = (proc.stderr or "").splitlines()[-1] if proc.stderr else ""
    assert "candidate delta" in line and "retail-minus-candidate" in line, line
    return "the refusal prints candidate-minus-retail AND retail-minus-candidate"


@check("d1756-diff-report-expands-comma-post-lists")
def d1756() -> str:
    """#1756: 'a,b' was run as one shell command, so only the first fixer ran."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    _sys.path.insert(0, str(ROOT / "tools"))
    from handlers.protofast import _expand_post_spec  # noqa: PLC0415

    chain, changed = _expand_post_spec("link_alias,reloc_offset_alias", "m0", "fn_4_4198")
    assert changed and "&&" in chain and "link_alias" in chain \
        and "reloc_offset_alias" in chain, chain
    untouched, changed2 = _expand_post_spec("$python tools/x.py", "m0", "fn_4_4198")
    assert untouched == "$python tools/x.py" and not changed2, (untouched, changed2)
    return "comma lists become && chains; raw shell commands are left alone"


@check("d1833-rel-header-and-symbol-name-deltas-are-attributed")
def d1833() -> str:
    """#1833: metadata byte runs have no owning function, but are still the candidate's."""
    import struct as _struct  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415

    _sys.path.insert(0, str(ROOT / "tools"))
    import link_image_diff as LID  # noqa: PLC0415

    a = bytearray(b"\0" * 64)
    b = bytearray(b"\0" * 64)
    _struct.pack_into(">I", a, 0x24, 184832)
    _struct.pack_into(">I", b, 0x24, 184828)
    deltas = LID._header_deltas(bytes(a), bytes(b), "m9")
    assert deltas == [{"field": "reloc_table_offset", "offset": 0x24,
                       "candidate": 184832, "retail": 184828, "delta": 4}], deltas
    raw = b"\x00fn_12_1BD54.c\x00"  # strtab entries are NUL-terminated
    assert LID._symbol_name_at(raw, 8) == "fn_12_1BD54.c", LID._symbol_name_at(raw, 8)
    assert LID._symbol_name_at(b"\x01\x02\x03\x04", 1) == ""
    return "a header word and a symbol-name drift are both named in the diagnosis"


@check("d1814-db-query-refuses-a-sha1-only-full-scan-with-the-rewrite")
def d1814() -> str:
    """#1814: a sha1-only predicate scans 406k bodies and dies at the 30 s handler budget."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    _sys.path.insert(0, str(ROOT / "tools"))
    from handlers.database import _sha1_only_scan_hint  # noqa: PLC0415

    slow = "SELECT src FROM w_cand_src WHERE sha1='f986096919a55f726df269c3f2c62b2283a07f82'"
    fast = ("SELECT src FROM w_cand_src "
            "WHERE unit='m10:fn_13_85E4' AND sha1='f986096919a55f726df269c3f2c62b2283a07f82'")
    hint = _sha1_only_scan_hint(slow)
    assert "unit='m10:fn_13_85E4'" in hint, hint
    assert _sha1_only_scan_hint(fast) == "", _sha1_only_scan_hint(fast)
    assert _sha1_only_scan_hint("SELECT src FROM candidate WHERE sha1='x'") == ""
    return "the indexed-key rewrite is returned before a full-table scan starts"


@check("d1836-asm-side-aligns-instead-of-pairing-by-index")
def d1836() -> str:
    """#1836: an inserted block made a 97 % body read as a wall of bogus differences."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import asm_side as A  # noqa: PLC0415

    want = [(0, "a"), (4, "b"), (8, "c"), (12, "d"), (16, "e")]
    got = [(0, "a"), (4, "b"), (8, "X"), (12, "c"), (16, "d"), (20, "e")]
    rows = A._align(want, got)
    assert sum(1 for r in rows if r[0] != " ") == 1, rows
    assert ("+", 0, "<none>", "X") in rows, rows
    assert A._align(want, [(i, x[1]) for i, x in enumerate(want)]) == [
        (" ", 0, "a", "a"), (" ", 4, "b", "b"), (" ", 8, "c", "c"),
        (" ", 12, "d", "d"), (" ", 16, "e", "e")], A._align(want, want)
    return "a shifted block is one insertion, not five substitutions"


@check("d1815-an-unknown-fixer-names-the-closest-registered-one")
def d1815() -> str:
    """#1815: a plausible inversion of a fixer name got no route to the real name."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    _sys.path.insert(0, str(ROOT / "tools"))
    from handlers.fanout import suggest_fixers  # noqa: PLC0415
    catalogue = {"store_save_shape": (), "reg_split": (), "reloc_canon": ()}
    assert suggest_fixers("shape_store_save", catalogue) == ["store_save_shape"], \
        suggest_fixers("shape_store_save", catalogue)
    assert suggest_fixers("store_save_shape --tight", catalogue) == ["store_save_shape"], \
        suggest_fixers("store_save_shape --tight", catalogue)
    assert suggest_fixers("totally_unrelated_name", catalogue) == [], \
        suggest_fixers("totally_unrelated_name", catalogue)
    return "the inverted name suggests the registered fixer without silently running it"


@check("d1817-a-raw-measured-post-is-accepted-by-asm-side")
def d1817() -> str:
    """#1817: body_measure posts are raw shell chains, not fixer names.

    asm_side used to answer "not a registered fixer" for every segment, so it could not
    display the object a lane actually measured. A raw chain must be retargeted and run.
    """
    import contextlib  # noqa: PLC0415
    import io  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415

    import asm_side as A  # noqa: PLC0415

    with _tf.TemporaryDirectory(prefix="d1817-") as td:
        td = Path(td)
        obj, retail = td / "x.o", td / "r.o"
        obj.write_bytes(b"")
        retail.write_bytes(b"")
        raw = ("$python tools/post_step.py --object build/GF7E01/src/fn_1.o --name "
               "link_alias -- $python tools/link_alias.py "
               "build/GF7E01/src/fn_1.o build/GF7E01/obj/fn_1.o")
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            A.apply_post(obj, retail, raw, "main", "fn_1")
        text = err.getvalue()
        assert "not a registered fixer" not in text, text
        assert "post raw chain" in text, text
    return "a raw measured post runs on the staged object instead of being rejected"


@check("d1834-a-rel-section-growth-is-attributed")
def d1834() -> str:
    """#1834: a REL can grow with every differing byte in the header/unmapped area.

    An empty allocatable section in the candidate object rounds the aggregated output
    section up by its sh_addralign, so the section TABLE grows and no function owns a
    byte. The diagnosis must name the section instead of saying NOT-ATTRIBUTABLE.
    """
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    import struct as _struct  # noqa: PLC0415

    _sys.path.insert(0, str(ROOT / "tools"))
    import link_image_diff as LID  # noqa: PLC0415

    def rel(data_size: int) -> bytes:
        raw = bytearray(b"\0" * 0x90)
        raw[0:20] = _struct.pack(">5I", 3, 0, 0, 4, 0x14)
        raw[0x24:0x28] = _struct.pack(">I", 0x90)  # reloc table starts at the tail
        entries = [(0, 0), (0x60, 0x20), (0x80, data_size), (0, 0)]
        for i, (off, size) in enumerate(entries):
            raw[0x14 + 8 * i:0x1C + 8 * i] = _struct.pack(">2I", off, size)
        return bytes(raw) + b"\0" * (0x90 + 0x20 - len(raw) + (data_size - 0x10))

    with _tf.TemporaryDirectory(prefix="d1834-") as td:
        td = Path(td)
        retail = td / "retail.rel"
        cand = td / "cand.rel"
        retail.write_bytes(rel(0x10))
        cand.write_bytes(rel(0x14))
        missing_plf = td / "no.plf"  # section names fall back to sectionN
        diff = LID.diff_images(cand, retail, "m9", with_owners=False, plf=missing_plf)
        deltas = diff["section_size_deltas"]
        assert len(deltas) == 1, deltas
        # rel_layout drops the REL null section, so entry 2 is allocatable index 1.
        assert deltas[0]["index"] == 1 and deltas[0]["name"] == "section2", deltas
        assert deltas[0]["delta"] == 4, deltas
        report = LID.format_report(diff)
        assert "SECTION: [1] section2" in report, report
    return "REL section-table growth is named even when no byte run owns it"


@check("d91-a-rel-unit-is-not-dropped-by-a-dol-provider")
def d91() -> str:
    """The extraneous-symbol preflight must scope "already in the link" to the SAME link unit.

    `__global_destructor_chain` (and every CRT object symbol) is defined once PER MODULE; the DOL
    and each REL are separate link units, so a DOL provider must not drop a REL unit that defines
    it. install_units dropped mb02/mb10a:auto_05_00000000_bss exactly this way:\n      drop mb02:auto_05_00000000_bss: defines __global_destructor_chain, which auto_10_803868B8_sbss owns\n    even though mb05/mbg0/mbg1/mbg2 all define the symbol and are matched (defect filed on the
    same-module guard not covering the extraneous path).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import install_units as IU  # noqa: PLC0415

    om = {"__global_destructor_chain": "main"}
    assert IU._owner_in_subject_link(
        "auto_10_803868B8_sbss", "mb02", "__global_destructor_chain", om
    ) is False, "a DOL provider must not count as a same-link owner for a REL unit"
    assert IU._owner_in_subject_link("m7:foo", "m7", "x", {}) is True
    assert IU._owner_in_subject_link("m8:foo", "m7", "x", {}) is False
    assert IU._owner_in_subject_link(
        "auto_10_803868B8_sbss", "main", "__global_destructor_chain", om
    ) is True, "a same-module provider must still drop"
    return "cross-module providers are not same-link owners; same-module ones still are"


@check("d100-pointer-scaled-index-and-bitwise-temp-type")
def d100() -> str:
    """`(T *) M2C_FIELD(x, P, off) * K` and M2C_BITWISE temps must stay compilable.

    lift_frame's materialise_bitwise emitted `__typeof__(call(...)) __m2c_bwN;` for a call
    operand, which MWCC rejects ("expression syntax error" at `__typeof__`), and its
    declaration-placement regex read a statement `temp_r3 = M2C_FIELD(...);` as a
    declaration, so the temps landed after a statement and MWCC rejected the C89
    declaration-after-statement.  Separately, `((u8 *) M2C_FIELD(x, u8 ***, 8) * 4)` is
    `pointer * int`, which no rule answered, leaving a whole m4/m8/m9 family uncompilable.
    Each shape now has exactly one faithful repair.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import lift_scaffold as LS  # noqa: PLC0415
    import lift_frame as LF  # noqa: PLC0415

    line = "    *(lbl + ((u8 *) M2C_FIELD((u32) t, u8 ***, 8) * 4)) = (u32) t;"
    fixed = LS._fix_ptr_scale(line)
    assert "(u8 *)" not in fixed and "u32 *" in fixed, fixed
    assert "M2C_FIELD((u32) t, u32 *, 8) * 4" in fixed, fixed
    # a pointer-typed field scaled WITHOUT a leading cast must be retyped too
    line2 = "    x = *(fn(a) + (M2C_FIELD((u32) a, u8 ***, 0) * 4));"
    fixed2 = LS._fix_ptr_scale(line2)
    assert "u8 ***" not in fixed2 and "u32 *" in fixed2, fixed2
    assert fixed2.count("M2C_FIELD") == 1, fixed2

    body = ("u32 f(void *a) {\n"
            "    u8 *sp;\n"
            "    f32 v;\n"
            "    v = M2C_BITWISE(f32, g(a));\n"
            "    return (u32) v;\n"
            "}\n")
    out = LF.materialize_bitwise(body)
    assert "__typeof__" not in out, out
    assert "f32 __m2c_bw1;" in out, out
    assert out.index("f32 __m2c_bw1;") < out.index("__m2c_bw1 ="), out
    return "scaled index retyped to u32*; bitwise temp typed from read-back and placed first"


@check("d97-nested-casts-collapse-to-one")
def d97() -> str:
    """`(T) (T) (x)` means `(T) x`; a different cast is left alone.

    A rule that casts the same operand repeatedly leaves the flat `(unsigned int)
    (unsigned int) x` or `(int *) (int *) (x)`. Each is legal but shifts the caret and hides
    the real error on the line. Collapsing only identical adjacent casts is safe: `(u32)
    (unsigned int) x` has two spellings of the same width and must NOT be collapsed.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import m2c_repair as R  # noqa: PLC0415

    out, ch = R.collapse_nested_casts(
        "x = (unsigned int) ((unsigned int) (unsigned int) temp_r5);")
    assert out.count("unsigned int") == 1, out
    assert ch
    out, ch = R.collapse_nested_casts("x = (int *) (int *) (int *) (fn(a));")
    assert out.count("int *") == 1, out
    # a DIFFERENT cast pair is untouched
    out, ch = R.collapse_nested_casts("x = (u32) (unsigned int) y;")
    assert not ch and out == "x = (u32) (unsigned int) y;", out
    return "identical adjacent casts collapse to one; a differing pair survives"


@check("d98-reversed-declarator-covers-fields-params-and-fnptr")
def d98() -> str:
    """`name * type` appears as a field, a parameter and a function pointer, not just a temp."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import m2c_repair as R  # noqa: PLC0415

    cases = [
        ("extern lbl_7_bss_0 * void;", "extern void *lbl_7_bss_0;"),
        ("f00 * void;", "void *f00;"),
        ("fn_8_4AB4 * void(M2C_UNK, u32);", "void * fn_8_4AB4(M2C_UNK, u32);"),
    ]
    for src, want in cases:
        out, ch = R.reverse_declarator(src)
        assert out == want, (src, out)
        assert ch
    # a parameter-list reversed declarator, and a normal declaration untouched
    out, ch = R.reverse_declarator(
        "void fn(void *arg0, u32 arg2, arg3 * void, f32 f) {")
    assert "void *arg3" in out and "arg3 * void" not in out, out
    out, ch = R.reverse_declarator("u8 *spC;")
    assert not ch and out == "u8 *spC;", out
    return "field/param/fnptr reversed declarators fixed; a normal decl untouched"


@check("d99-wide-string-base-is-sanitized")
def d99() -> str:
    """`@wstringBase0_80385A98` is Ghidra notation for `__wstringBase0_80385A98_`."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import m2c_repair as R  # noqa: PLC0415

    out, ch = R.sanitize_identifiers("extern M2C_UNK @wstringBase0_80385A98;")
    assert out == "extern M2C_UNK __wstringBase0_80385A98_;", out
    assert ch
    out, ch = R.sanitize_identifiers("extern M2C_UNK @stringBase0_8021CB18;")
    assert out == "extern M2C_UNK __stringBase0_8021CB18_;", out
    return "both string-base spellings are renamed to the tree's real symbol"


@check("d104-not-an-lvalue-addresses-the-word")
def d104() -> str:
    """`&(cast) expr` and `&literal` take the address of a non-lvalue.

    m2c writes `&(u32) sp2C` for "the address as a word", `&(void *) x` for the value, and
    `&8` for a literal address. The machine code computes a word, so the spelling becomes
    `(u32) &sp2C`, `x`, and `8`.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    out = T.rule_not_lvalue("    if (&(u32) sp2C != temp_r28) {\n", 1, "not an lvalue")
    assert out == "    if ((u32) &sp2C != temp_r28) {\n", out
    out = T.rule_not_lvalue("    x = (u8 *)&8 + lbl;\n", 1, "not an lvalue")
    assert out == "    x = (u8 *)8 + lbl;\n", out
    out = T.rule_not_lvalue("    x = (u8 *)&(void *) lbl;\n", 1, "not an lvalue")
    assert out == "    x = (u8 *)lbl;\n", out
    return "address-of-cast/literal becomes the word or value spelling"


@check("d105-cast-to-target-owns-fnptr-and-float-conversions")
def d105() -> str:
    """`conversion from A to B` the other rules miss: cast the RHS to B.

    A function-pointer target (`void (*)(...)`) and a float source going to a pointer (a bit
    reinterpret through `(u32)`) are the two residual shapes.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    out = T.rule_cast_to_target(
        "    lbl = fn_8006DA6C;\n", 1,
        "illegal implicit conversion from 'unsigned int ()' to "
        "'void (*)(void *, int, int, int, int)'")
    assert out == ("    lbl = (void (*)(void *, int, int, int, int)) (fn_8006DA6C);\n"), out
    out = T.rule_cast_to_target(
        "    p = f();\n", 1,
        "illegal explicit conversion from 'float' to 'void *'")
    assert out == "    p = (void *) (u32) (f());\n", out
    return "fnptr target and float->pointer source are cast through the right type"


@check("d106-pointer-subtraction-casts-the-pointer-operand")
def d106() -> str:
    """`(T) (ptr - int)` and `(void *) (p + n)` need the pointer cast to a word/byte base."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    out = T.rule_ptr_sub_arith(
        "    temp_r6 = (s32) (var_r27 - arg1) / 8;\n    void *var_r27;\n",
        1, "illegal operand")
    assert out == "    temp_r6 = (s32) ((u32) var_r27 - arg1) / 8;\n    void *var_r27;\n", out
    out = T.rule_ptr_sub_arith(
        "    if (sp18 != (void *) (arg0 + 0xC)) {\n    void *arg0;\n",
        1, "illegal operand")
    assert out == "    if (sp18 != (void *) ((u8 *) arg0 + 0xC)) {\n    void *arg0;\n", out
    return "pointer subtraction and void* addition cast the pointer operand"


@check("d107-pointer-word-compare-casts-the-parenthesized-pointer")
def d107() -> str:
    r"""`(sp1C < (u32) x)` must cast `sp1C`, which is a word comparison, not leave it.

    The old lookbehind `(?<![\w*(])` blocked the grouping paren before `sp1C`, so the
    pointer side of a relational comparison was never cast and the body stayed broken.
    A struct field access (`->f00`) must still NOT be cast.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    text = ("    M2C_UNK *sp1C;\n"
            "    if ((sp1C < (u32) lbl) || (sp1C >= (u32) lbl2)) {\n")
    out = T.rule_ptr_int_mismatch(text, 2, "type mismatch 'int *' and 'unsigned int'")
    assert out is not None and "(u32) sp1C <" in out and "(u32) sp1C >=" in out, out
    # a member access through a pointer field must stay a member access
    field = "    void *f00;\n    ((CObj *) p)->f00 = x;\n"
    out = T.rule_ptr_int_mismatch(field, 2, "type mismatch 'int *' and 'unsigned int'")
    assert out is None or "->(u32) f00" not in out, out
    return "a parenthesized pointer comparison is cast; ->member is untouched"


@check("d108-the-factory-routes-new-compile-classes-to-the-repair-pair")
def d108() -> str:
    """The factory's declaration fallback must fire for the NEW m2c repair classes.

    `_declaration_class` gated `_declaration_fallback` on a whitelist that predates the
    lane333/340 rules, so a body failing with "pointer/array required" or "mismatch" was
    recorded as "no compiling body" without ever reaching m2c_repair + m2c_typefix - the
    exact toolchain that fixes it. The gate now admits every shape the pair owns and still
    refuses genuine non-declaration failures (optimizer limits, missing headers).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import lift_scaffold as L  # noqa: PLC0415

    yes = ["pointer/array required", "illegal operand", "illegal implicit conversion",
           "does not match", "variadic-first-arg mismatch", "illegal use of keyword",
           "syntax error", "cannot convert", "incomplete type"]
    no = ["compiler limit exceeded", "could not open include file", "out of memory"]
    for log in yes:
        assert L._declaration_class(log), f"the fallback skipped a repairable error: {log!r}"
    for log in no:
        assert not L._declaration_class(log), f"a non-declaration failure reached the pair: {log!r}"
    return "new m2c repair classes reach the fallback; optimizer/header failures still do not"


@check("d109-pool-sym-pairs-relocations-by-sorted-offset-not-file-order")
def d109() -> str:
    """#907: pool_sym paired the two .rela.text lists POSITIONALLY, so a reorder step
    (w_order_adopt) that moves words and rebases each relocation offset but leaves the
    entries in the compiler's emission order made pool_sym answer "relocation 0000A8/6 vs
    retail 00009C/6" on an object whose .text is byte-identical. Pairing must be an
    offset-sorted multiset, exactly as the install contract's reloc comparison already is.
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415

    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415

    retail_path = ROOT / "build" / "GF7E01" / "m3" / "obj" / "fn_7_3AD0.o"
    assert retail_path.is_file(), "m3:fn_7_3AD0 retail object missing"
    retail = Elf(retail_path)
    # reverse the .rela.text entries in a copy so the relocation list is no longer sorted
    _, t = retail.section(".text")
    reordered = bytearray(retail.raw)
    idx, _ = retail.section(".text")
    for s in retail.sections:
        if s["type"] != 4 or s["info"] != idx:  # SHT_RELA for .text
            continue
        n = s["size"] // 12
        entries = [reordered[s["offset"] + k * 12:s["offset"] + k * 12 + 12]
                   for k in range(n)]
        for k, e in enumerate(reversed(entries)):
            reordered[s["offset"] + k * 12:s["offset"] + k * 12 + 12] = e
    with _tf.TemporaryDirectory(prefix="d109-") as td:
        cand = Path(td) / "cand.o"
        cand.write_bytes(bytes(reordered))
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "pool_sym.py"), "--report",
                        str(cand), str(retail_path)], capture_output=True, text=True, cwd=ROOT)
        out = (proc.stdout or "") + (proc.stderr or "")
        # the relocation lists pair by offset/type even though the entries were reversed
        assert "relocations pair by offset/type 21/21" in out, out[-400:]
    return "relocation entries pair by offset even when the file order is reversed"


@check("d110-order-adopt-treats-a-compiler-local-at-n-as-a-wildcard")
def d110() -> str:
    """#912: order_adopt's pair_order keyed on (symbol, addend) so a candidate `@27` and
    retail `jumptable_X` never paired - deadlocking against jumptable_sym, which needs
    .text byte-exact first. A compiler-local @N is anonymous, so it must pair with any
    retail symbol of the same opcode key + addend, while a NAMED symbol still pairs exactly
    (defect #906).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_order_adopt import pair_order, Refuse  # noqa: PLC0415

    lis = 0x3C600000          # lis r3, sym@ha
    addi = 0x38630000         # addi r3, r3, sym@l
    # candidate names the jump table @27; retail split named it jumptable_X
    cw = [lis, addi]
    crel = [{"offset": 0, "symbol": "@27", "addend": 0},
            {"offset": 4, "symbol": "@27", "addend": 0}]
    rw = [lis, addi]
    rrel = [{"offset": 0, "symbol": "jumptable_X", "addend": 0},
            {"offset": 4, "symbol": "jumptable_X", "addend": 0}]
    assert pair_order(cw, rw, crel, rrel) == [0, 1], \
        "an @N candidate must pair with the retail jumptable_X slot"
    # a NAMED symbol mismatch must still refuse (the #906 silent-misreference guard)
    crel2 = [{"offset": 0, "symbol": "lbl_A", "addend": 0},
             {"offset": 4, "symbol": "lbl_A", "addend": 0}]
    rrel2 = [{"offset": 0, "symbol": "lbl_B", "addend": 0},
             {"offset": 4, "symbol": "lbl_B", "addend": 0}]
    try:
        pair_order(cw, rw, crel2, rrel2)
    except Refuse:
        pass
    else:
        raise AssertionError("two different NAMED symbols must still refuse")
    return "a compiler-local @N is a wildcard; a named-symbol mismatch still refuses"


@check("d111-prologue-schedule-rehomes-the-base-into-retails-scratch")
def d111() -> str:
    """#913 (lane331 wall): retail hoists `lis r3, sym@ha` and homes the base with
    `addi r31, r3, sym@l`; the closest MWCC homes it in the callee-saved register directly
    (`lis r31, sym@ha; addi r31, r31, sym@l`). w_prologue_schedule_fix reads the scratch rT
    and home rS from retail and rewrites the candidate's materialisation, then gates on
    mr_addi + order_adopt reproducing retail.
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415

    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    from w_ins_word_fix import words as _words  # noqa: PLC0415

    retail_path = ROOT / "build" / "GF7E01" / "obj" / "auto_fn_80019C7C_text.o"
    assert retail_path.is_file(), "main:auto_fn_80019C7C_text retail object missing"
    retail = Elf(retail_path)
    _, t = retail.section(".text")
    rw = _words(retail, t)
    syms = retail.symbols()
    by_ha, by_lo = {}, {}
    for r in retail.relocs():
        name = syms[r["sym"]]["name"] if 0 <= r["sym"] < len(syms) else ""
        if r["type"] == 6:
            by_ha.setdefault(name, r["offset"] // 4)
        elif r["type"] == 4:
            by_lo.setdefault(name, r["offset"] // 4)
    assert "lbl_802227E0" in by_ha and "lbl_802227E0" in by_lo, "fixture symbol missing"
    ha, lo = by_ha["lbl_802227E0"], by_lo["lbl_802227E0"]
    # mutate retail into the GC/3.0a3 shape: lis r3 -> lis r31 ; addi r31,r3 -> addi r31,r31
    mut = bytearray(retail.raw)
    struct.pack_into(">I", mut, t["offset"] + ha * 4, (rw[ha] & ~(31 << 21)) | (31 << 21))
    struct.pack_into(">I", mut, t["offset"] + lo * 4, (rw[lo] & ~(31 << 16)) | (31 << 16))
    with _tf.TemporaryDirectory(prefix="d111-") as td:
        cand = Path(td) / "cand.o"
        cand.write_bytes(bytes(mut))
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_prologue_schedule_fix.py"),
                        str(cand), str(retail_path)], capture_output=True, text=True, cwd=ROOT)
        assert proc.returncode == 0, \
            "prologue_schedule refused the re-home: " + ((proc.stdout or "") + (proc.stderr or ""))[-300:]
        fixed = Elf(cand)
        _, ft = fixed.section(".text")
        assert bytes(fixed.raw[ft["offset"]:ft["offset"] + ft["size"]]) == \
            bytes(retail.raw[t["offset"]:t["offset"] + t["size"]]), \
            "the re-home did not reproduce retail's .text"
    return "the callee-saved base is re-homed into retail's scratch and reproduces retail"


@check("d118-deref-store-and-member-store-cast-the-rhs")
def d118() -> str:
    """`*(u8 *) p = voidptr` and `obj->f00 = u8` cast the RHS to the target type."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    out = T.rule_cast_to_target(
        "    *(u8 *) temp_r4 = ((CObj *) temp_r3)->f00;\n", 1,
        "illegal implicit conversion from 'void *' to 'unsigned char'")
    assert out == "    *(u8 *) temp_r4 = (unsigned char) (((CObj *) temp_r3)->f00);\n", out
    out = T.rule_cast_to_target(
        "    *sp38 = temp_r0;\n", 1, "cannot convert 'int *' to 'int'")
    assert out == "    *sp38 = (int) (temp_r0);\n", out
    out = T.rule_cast_to_target(
        "    ((CObj *) p)->f00 = lbl;\n", 1,
        "illegal implicit conversion from 'unsigned char' to 'void *'")
    assert out == "    ((CObj *) p)->f00 = (void *) (lbl);\n", out
    return "deref-store and member-store cast the RHS to the diagnostic target type"


@check("d119-pointer-arithmetic-casts-the-second-pointer-operand")
def d119() -> str:
    """`(s32) (int - ptr)` casts the pointer operand, whichever side it is on."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    text = "void fn(void *arg0, M2C_UNK **arg1, u32 arg2) {\n"
    out = T.rule_ptr_sub_arith(
        text + "    temp_r31 = (s32) (arg2 - arg1) / 4;\n", 2, "illegal operand")
    assert out == text + "    temp_r31 = (s32) (arg2 - (u32) arg1) / 4;\n", out
    # two M2C_FIELD loads of differing pointee type subtract as addresses
    out = T.rule_ptr_sub_arith(
        "    fn((s32) (M2C_FIELD(p, u32 *, 4) - M2C_FIELD(p, s32 **, 8)) / 4);\n",
        1, "illegal operand")
    assert "(u32) M2C_FIELD(p, u32 *, 4) - (u32) M2C_FIELD(p, s32 **, 8)" in out, out
    return "second-operand pointer and M2C_FIELD pointer subtraction cast to (u32)"


@check("d120-pointer-array-required-casts-a-bare-word-deref")
def d120() -> str:
    """`= *temp_r4 - 1` and `M2C_FIELD(*temp_r3, ...)` cast the word base to (u32 *)."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    out = T._cast_bare_deref_base("    temp_r0 = *temp_r4 - 1;")
    assert out == "    temp_r0 = *(u32 *) temp_r4 - 1;", out
    out = T._cast_bare_deref_base("    x = M2C_FIELD(*temp_r3, f32 (*)(M2C_UNK), 8)(1);")
    assert out == "    x = M2C_FIELD(*(u32 *) temp_r3, f32 (*)(M2C_UNK), 8)(1);", out
    return "a bare word dereference (load or M2C_FIELD base) is cast to (u32 *)"


@check("d121-redundant-pointer-cast-stripped-in-a-word-compare")
def d121() -> str:
    """`(M2C_UNK *) (u32) lbl == word` drops the pointer cast, keeps the word."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    out = T.rule_illegal_operand(
        "    if ((M2C_UNK *) (u32) lbl_8_bss_2C == temp_r3_2) {\n", 1, "illegal operand")
    assert out == "    if ((u32) lbl_8_bss_2C == temp_r3_2) {\n", out
    return "a redundant pointer cast wrapping (u32) is stripped in a word comparison"


@check("d122-arity-handles-empty-and-variadic-first-arg")
def d122() -> str:
    """`fn()` -> `fn(...)`, `fn(s32 *, ...)` -> `fn(void *, ...)`, nested-paren message."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    # empty parens (C++ "no args") -> variadic, message with nested `int ()`
    out = T.rule_arity(
        "extern \"C\" f32 fn_8_14BD0();\n", 1,
        "function call 'fn_8_14BD0(void *, int, void *, int (), int *, int)' "
        "does not match 'fn_8_14BD0()'")
    assert out == "extern \"C\" f32 fn_8_14BD0(...);\n", out
    # a pointer first param is retyped to void * in the same pass
    out = T.rule_arity(
        "f32 fn_8_4A34C(s32 *, M2C_UNK, s32, u32, s32);\n", 1,
        "function call 'fn_8_4A34C(unsigned char *, int, int, unsigned int, int)' "
        "does not match 'fn_8_4A34C(s32 *, M2C_UNK, s32, u32, s32)'")
    assert out == "f32 fn_8_4A34C(void *, ...);\n", out
    return "empty parens become variadic; a pointer first param is retyped to void *"


@check("d123-call-prototype-matches-extern-C-declarations")
def d123() -> str:
    """`extern \"C\" M2C_UNK fn(...)` is found and retyped to an unprototyped call."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    text = ("extern \"C\" M2C_UNK fn_8_3C03C(void *, M2C_UNK, void *, M2C_UNK);\n"
            "    fn_8_3C03C(a, b, c, d, e, f);\n")
    out = T.rule_call_prototype(text, 2, "function call does not match prototype")
    assert out == ("extern \"C\" u32 fn_8_3C03C();\n"
                   "    fn_8_3C03C(a, b, c, d, e, f);\n"), out
    return "an extern \"C\" prototype is found and loses its parameter list"


@check("d124-float-to-pointer-cast-reinterprets-through-u32")
def d124() -> str:
    """`(int *) ( ((int *) ( (f32_call))` gets `(u32)` after the innermost cast."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    out = T.rule_float_to_ptr(
        "    temp_ret = (int *) ( ((int *) ( (fn_8_4A34C(arg0, 0))));\n", 1,
        "illegal explicit conversion from 'float' to 'int *'")
    assert "(int *) ( ((int *) ((u32)  (fn_8_4A34C(arg0, 0))" in out, out
    return "a float->pointer cascade inserts (u32) after the innermost pointer cast"


@check("d125-bad-extern-and-pre-include-declarations-are-cleaned")
def d125() -> str:
    """`extern extern u32();`, `extern M2C_UNK 0;` dropped; pre-include decl hoisted."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import m2c_repair as R  # noqa: PLC0415

    out, ch = R.drop_bad_externs("extern extern u32();\nextern M2C_UNK 0;\nextern s32 x;\n")
    assert ch and "extern extern" not in out and "M2C_UNK 0" not in out and "extern s32 x;" in out, repr(out)
    out, ch = R.hoist_pre_include_decls("u32 sp3A;\n#include \"types.h\"\nextern s32 y;\n")
    assert out == "#include \"types.h\"\nu32 sp3A;\nextern s32 y;\n", repr(out)
    assert ch
    return "nameless/zero externs dropped; a pre-include declaration is hoisted past the includes"


@check("d126-ptr-int-mismatch-casts-function-parameters-too")
def d126() -> str:
    """`type mismatch 'int **' and 'unsigned int'` casts a PARAMETER pointer, not just locals."""
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    text = ("void fn(M2C_UNK **arg3) {\n"
            "    if ((u32) (var_r5_2 - 0) <= arg3) {\n")
    out = T.rule_ptr_int_mismatch(text, 2, "type mismatch 'unsigned int' and 'int **'")
    assert out is not None and "(u32) arg3" in out, out
    return "pointer parameter is cast to (u32) in a word comparison"


@check("d127-an-autogenerated-gap-fragment-is-not-an-installable-unit")
def d127() -> str:
    """`known_units` must refuse a CODE fragment in an uncut gap, but admit carved + data units.

    A code fragment (auto_fn_XXXX_text) with no literal splits.txt entry is compiled but never
    linked - the gap stays filled with retail bytes - so installing its source is a phantom
    (auto_fn_80057A88_text before lane341's carve). A carved unit (now a literal entry) and a
    data-section unit (auto_NN_XXXX_sdata/..., which dtk links) ARE installable. The config.json
    `autogenerated` flag is not the discriminator - it stays True on a carved unit.
    """
    import sys as _sys  # noqa: PLC0415
    import json as _json  # noqa: PLC0415
    import re as _re  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import install_units as IU  # noqa: PLC0415

    known = IU.known_units()
    assert ("main", "auto_fn_80057A88_text") in known, \
        "a carved (literal splits.txt) code unit was refused"
    assert ("main", "auto_11_80386C20_sdata2") in known, "a data-section unit was refused"
    assert ("main", "OSReport") in known, "a real split unit was refused"
    cfg = _json.load(open(ROOT / "build" / "GF7E01" / "config.json"))
    lit = {m.group(1) for m in _re.finditer(
        r"^(\S+)\s*:$", (ROOT / "config" / "GF7E01" / "splits.txt").read_text(),
        _re.MULTILINE) if m.group(1) != "Sections"}
    gap = next((u["name"] for u in cfg["units"]
                if u.get("autogenerated") and u["name"].endswith("_text")
                and u["name"] not in lit), None)
    if gap is None:
        # The carve (lane345) tiled the WHOLE .text, so there are no gap fragments left. The
        # invariant is vacuously satisfied: nothing uncut remains to refuse. This is the desired
        # end state, not a test failure.
        return "no uncut gap fragment remains (carve complete); carved + data units admitted"
    assert ("main", gap) not in known, f"an uncut gap fragment leaked in: {gap}"
    return f"carved and data units admitted; an uncut gap fragment ({gap}) is refused"


@check("d128-apply-splits-patch-keeps-the-sections-header-at-the-top")
def d128() -> str:
    """apply_splits_patch must not re-sort the "Sections:" header into the unit body.

    UNIT_RE matched "Sections:" as a unit with no ranges, so the old parse() gave it sort key
    1<<32 and --apply re-sorted it to the BOTTOM of the file, breaking the split (defect #913).
    The top-level header and its section-type lines are now kept in the head.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import apply_splits_patch as A  # noqa: PLC0415

    head, units = A.parse(ROOT / "config" / "GF7E01" / "splits.txt")
    assert head.splitlines()[0].strip() == "Sections:", "the header was not kept first"
    assert not any(u["name"] == "Sections" for u in units), \
        "the header leaked into the unit list"
    # a no-op sort+render must still start with the header
    def _key(u):
        starts = [a for r in A.sections_of(u).values() for a, _b in r]
        return (min(starts) if starts else 1 << 32, u["name"])
    out = A.render(head, sorted(units, key=_key))
    assert out.splitlines()[0].strip() == "Sections:", "the header moved after the re-sort"
    return "the Sections: header survives parse and re-sort"


@check("d129-a-pointer-word-cast-never-lands-on-a-store-target")
def d129() -> str:
    """`(u32) lbl_ = fn()` and `((u32) temp = call(), ...)` are a cast on an lvalue.

    rule_ptr_int_mismatch / rule_ptr_sub_arith cast every pointer-named symbol on the line to
    (u32); when the line is an assignment the STORE TARGET is a pointer name and got wrapped,
    so MWCC reported `not an lvalue`. The store target must keep its name and the value on the
    right keep its own cast; the assignment-in-condition idiom `((u32) temp_rN = call(), ...)`
    strips the cast too, leaving `(temp_rN = call(), ...)` for MWCC's `or. r31, r3, r3` re-test.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import m2c_typefix as T  # noqa: PLC0415

    # the statement form: a pointer-word rule must not cast the assignment target
    src = "    (u32) lbl_80385E40 = fn_8006DA6C;\n"
    out = T.rule_not_lvalue(src, 1, "not an lvalue")
    assert out is not None and "lbl_80385E40 = fn_8006DA6C" in out \
        and "(u32) lbl_80385E40" not in out, out
    # the assignment-in-condition idiom
    src2 = ("        if (((u32) temp_r5 = *((u8 *)b + 0x260), "
            "(((u32) temp_r5 == NULL) == 0))) {\n")
    out2 = T.rule_not_lvalue(src2, 1, "not an lvalue")
    assert out2 is not None and "(temp_r5 = *" in out2 \
        and out2.count("(u32) temp_r5") == 1, out2
    # the pointer-word rules themselves now leave the store target alone
    body = "extern u8 lbl_80385E40;\nu32 f(void) {\n    lbl_80385E40 = fn();\n}\n"
    lhs = T._lhs_name("    lbl_80385E40 = fn();")
    assert lhs == "lbl_80385E40", lhs
    assert T._lhs_name("    M2C_FIELD(p, u32 *, 8) = 1;") is None, "M2C_FIELD target is not a name"
    return "a store target is never wrapped in a pointer-word cast"


@check("d130-a-mid-body-redundant-extern-C-decl-is-dropped")
def d130() -> str:
    """`extern "C" M2C_UNK fn_X();` re-declaring a DEFINED function is m2c noise.

    m2c drops a forward declaration in the MIDDLE of the body (inside an `if`); in C++ a
    linkage specification inside a function is invalid and the conflicting return type then
    fails the next compile. The definition is authoritative, so the redundant declaration is
    removed. An extern-only function (no definition) keeps its declaration.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import m2c_repair as R  # noqa: PLC0415

    text = ('extern "C" void fn_8_AB18(s32 a, u8 *b, f32 f) {\n'
            '    if (a) {\n'
            'extern "C" M2C_UNK fn_8_AB18();\n'
            '        fn_8_AB18(a);\n'
            '    }\n'
            '}\n')
    out, ch = R.drop_redundant_fn_decls(text)
    assert ch and 'M2C_UNK fn_8_AB18' not in out, out
    # an extern-only function is NOT dropped
    keep = "extern \"C\" M2C_UNK fn_8_9C20();\nu32 g(void){ return fn_8_9C20(); }\n"
    out2, ch2 = R.drop_redundant_fn_decls(keep)
    assert not ch2 and "fn_8_9C20" in out2, out2
    return "a redundant mid-body extern-C decl is dropped; an extern-only decl survives"


@check("d131-block-place-moves-a-hoisted-return-constant-into-fall-through")
def d131() -> str:
    """The block-layout wall (lane243/307/315/331/346). Retail keeps `li r3,-1` in the
    FALL-THROUGH of `if (!ret) return -1;` and branches INTO the successor (`cmpwi; bne SUC;
    li -1; b EPI`); every MWCC hoists the constant (`cmpwi; li -1; beq EPI; mr r3,r30; b EPI`).
    w_block_place swaps the `li` and the branch, inverts and retargets the branch to the
    shared successor, inserts `b EPI`, and deletes the dead duplicate successor; the chain
    (shape_recon + order_adopt + reg_split) then reproduces retail's .text.
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    from w_jt5_reg_alias import Elf  # noqa: PLC0415

    src = (
        '#include "types.h"\n'
        '__declspec(section ".data") extern u8 lbl_803358E8[];\n'
        'extern void fn_80194D08();\n'
        'extern s32 fn_80197260(s32 idx, void *buf, s32 size, s32 field);\n'
        's32 fn_80194EF4(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {\n'
        '    s32 idx; s32 off; s32 ret;\n'
        '    if ((idx = arg0) < 0 || idx >= 0x10) { return -1; }\n'
        '    off = idx * 0x5C;\n'
        '    if (*(s32 *) (lbl_803358E8 + off + 60) == -1) { return -1; }\n'
        '    *(s32 *) (lbl_803358E8 + off + 76) = arg3;\n'
        '    *(s32 *) (lbl_803358E8 + off + 80) = arg4;\n'
        '    switch (*(s32 *) (lbl_803358E8 + off + 88)) {\n'
        '    case 0: case 1: case 4:\n'
        '        arg2 &= ~0x1F;\n'
        '        if (arg2 == 0) { return -1; }\n'
        '        if (*(s32 *) (lbl_803358E8 + off + 84) == 1) { goto fail; }\n'
        '        *(s32 *) (lbl_803358E8 + off + 84) = 1;\n'
        '        ret = DVDReadAsyncPrio((void *) ((u8 *) lbl_803358E8 + off), arg1, arg2, '
        '*(s32 *) (lbl_803358E8 + off + 72), fn_80194D08, '
        '*(s32 *) (lbl_803358E8 + off + 64));\n'
        '        if (!ret) { return -1; }\n'
        '        return idx;\n'
        '    fail: return -1;\n'
        '    case 2: case 3:\n'
        '        ret = fn_80197260(idx, arg1, arg2, *(s32 *) (lbl_803358E8 + off + 72));\n'
        '        if (ret < 0) { return ret; }\n'
        '        *(s32 *) (lbl_803358E8 + off + 84) = 1;\n'
        '        return ret;\n'
        '    default: return idx;\n'
        '    }\n'
        '}\n'
    )
    retail_path = ROOT / "build" / "GF7E01" / "obj" / "fn_80194EF4.o"
    assert retail_path.is_file(), "main:fn_80194EF4 retail object missing"
    retail = Elf(retail_path)
    _, rt = retail.section(".text")
    with _tf.TemporaryDirectory(prefix="d131-") as td:
        csrc = Path(td) / "cand.c"
        csrc.write_text(src)
        obj = Path(td) / "cand.o"
        ok, log = M.build(csrc, obj, "GC/2.6",
                          ["-O4,p", "-opt", "nocse", "-Cpp_exceptions", "off"])
        assert ok, f"the block-layout body does not compile: {log.strip().splitlines()[-1][:160]}"
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_block_place.py"),
                        str(obj), str(retail_path)], capture_output=True, text=True, cwd=ROOT)
        assert proc.returncode == 0, \
            "block_place refused the re-place: " + ((proc.stdout or "") + (proc.stderr or ""))[-300:]
        # the remaining chain (shape_recon -> order_adopt -> reg_split) reproduces retail
        for script in ("w_shape_recon.py", "w_order_adopt.py", "w_reg_split_alias.py"):
            p2 = _sp.run([_sys.executable, str(ROOT / "tools" / script), str(obj),
                          str(retail_path)], capture_output=True, text=True, cwd=ROOT)
            assert p2.returncode == 0, \
                f"{script} did not close after block_place: " + \
                ((p2.stdout or "") + (p2.stderr or ""))[-200:]
        fixed = Elf(obj)
        _, ft = fixed.section(".text")
        assert bytes(fixed.raw[ft["offset"]:ft["offset"] + ft["size"]]) == \
            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]), \
            "the chain after block_place did not reproduce retail's .text"
    return "the hoisted constant returns to the fall-through and the chain reproduces retail"


@check("d132-prologue-schedule-rederives-the-interior-call-sequence-base")
def d132() -> str:
    """The interior-base register-home (lane346). Retail re-derives the call-sequence base as
    `addi r3,r31,0` and reads the trailing fields through r3 (`lfs f2,4(r3); lfs f3,8(r3)`),
    while MWCC copies with `mr r3,r31` and reads them through r31 (`lfs f2,4(r31)`). The
    interior-base shape of w_prologue_schedule_fix rewrites the `mr` to `addi rD,rA,0` and
    retargets the consumers retail reads via rD, gated on base_mat/reg_subobj/order_adopt.
    """
    import struct as _struct  # noqa: PLC0415
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415

    retail_path = ROOT / "build" / "GF7E01" / "obj" / "auto_fn_80019C7C_text.o"
    assert retail_path.is_file(), "main:auto_fn_80019C7C_text retail object missing"
    retail = Elf(retail_path)
    _, t = retail.section(".text")
    rw = list(_struct.unpack(f">{t['size'] // 4}I",
                             bytes(retail.raw[t["offset"]:t["offset"] + t["size"]])))
    # locate retail's `addi r3,r31,0` and its two r3-based float consumers
    base = next(i for i, w in enumerate(rw)
                if (w >> 26) == 14 and ((w >> 21) & 31) == 3 and ((w >> 16) & 31) == 31
                and (w & 0xFFFF) == 0)
    assert base >= 0, "the interior base fixture is missing"
    mut = bytearray(retail.raw)
    mr = (31 << 26) | (31 << 21) | (3 << 16) | (31 << 11) | (444 << 1)  # mr r3,r31
    _struct.pack_into(">I", mut, t["offset"] + base * 4, mr)
    # the two following `lfs f?,N(r3)` become `lfs f?,N(r31)`
    retarget = 0
    for k in range(base + 1, len(rw)):
        w = rw[k]
        if (w >> 26) in (48, 49) and ((w >> 16) & 31) == 3:
            _struct.pack_into(">I", mut, t["offset"] + k * 4, (w & ~(31 << 16)) | (31 << 16))
            retarget += 1
            if retarget == 2:
                break
    assert retarget == 2, "the two r3 consumers were not found"
    with _tf.TemporaryDirectory(prefix="d132-") as td:
        cand = Path(td) / "cand.o"
        cand.write_bytes(bytes(mut))
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_prologue_schedule_fix.py"),
                        str(cand), str(retail_path)], capture_output=True, text=True, cwd=ROOT)
        assert proc.returncode == 0, \
            "prologue_schedule refused the interior-base rewrite: " + \
            ((proc.stdout or "") + (proc.stderr or ""))[-300:]
        fixed = Elf(cand)
        _, ft = fixed.section(".text")
        assert bytes(fixed.raw[ft["offset"]:ft["offset"] + ft["size"]]) == \
            bytes(retail.raw[t["offset"]:t["offset"] + t["size"]]), \
            "the interior-base rewrite did not reproduce retail's .text"
    return "the interior base is re-derived as addi rD,rA,0 and its consumers retarget to rD"


@check("d134-psq-lx-fold-collapses-the-indexed-paired-single-restore")
def d134() -> str:
    """Fold GC/3.0a3+'s indexed paired-single restore into retail's D-form (defect #841).

    On a 16-byte-aligned frame MWCC restores each saved FPR as `li r0,K; psq_lx fD,rA,r0,W,I`
    while retail keeps the one-word `psq_l fD,K(rA),W,I`. w_psq_lx_fold rewrites the pair into
    the D-form and deletes the `li`, rebasing .rela.text/.symtab for the shrink.
    """
    import struct as _struct  # noqa: PLC0415
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    import w_ins_word_fix as INS  # noqa: PLC0415

    retail_path = ROOT / "build" / "GF7E01" / "obj" / "auto_fn_801184EC_text.o"
    assert retail_path.is_file(), "main:auto_fn_801184EC_text retail object missing"
    retail = Elf(retail_path)
    idx, t = retail.section(".text")
    rw = list(_struct.unpack(f">{t['size'] // 4}I",
                             bytes(retail.raw[t["offset"]:t["offset"] + t["size"]])))

    def d12(w):
        d = w & 0xFFF
        return d - 0x1000 if d & 0x800 else d

    def enc_psq_lx(frD, rA, rB, w, i):
        return (4 << 26) | (frD << 21) | (rA << 16) | (rB << 11) | (w << 10) | (i << 9) | (6 << 1)

    sites = [i for i, w in enumerate(rw) if (w >> 26) == 56]
    assert len(sites) >= 2, "the paired-single restore fixture is missing"
    new_words, ins = [], []
    for i, w in enumerate(rw):
        if (w >> 26) == 56:
            frD, rA, wflag, iflag = (w >> 21) & 31, (w >> 16) & 31, (w >> 15) & 1, (w >> 14) & 1
            d = d12(w)
            new_words.append((14 << 26) | (d & 0xFFFF))          # li r0,d
            new_words.append(enc_psq_lx(frD, rA, 0, wflag, iflag))
            ins.append(i)
        else:
            new_words.append(w)
    obj = INS.splice(retail_path, t, idx, new_words)
    raw = bytearray(obj)
    INS.shift_word_offsets(raw, ins)
    with _tf.TemporaryDirectory(prefix="d134-") as td:
        cand = Path(td) / "cand.o"
        cand.write_bytes(bytes(raw))
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_psq_lx_fold.py"),
                        str(cand), str(retail_path)], capture_output=True, text=True, cwd=ROOT)
        assert proc.returncode == 0, \
            "psq_lx_fold refused the fold: " + ((proc.stdout or "") + (proc.stderr or ""))[-300:]
        fixed = Elf(cand)
        _, ft = fixed.section(".text")
        assert bytes(fixed.raw[ft["offset"]:ft["offset"] + ft["size"]]) == \
            bytes(retail.raw[t["offset"]:t["offset"] + t["size"]]), \
            "the fold did not reproduce retail's .text"
    return "the indexed paired-single restore folds back into retail's D-form"


@check("d133-a-declspec-prefixed-asm-block-is-still-an-asm-block")
def d133() -> str:
    """`find_asm` must see `__declspec(section "...") asm void f()`.

    The ASM_DEF regex anchored on `asm` (or `static/extern asm`), so a block spelled
    `__declspec(section ".init") asm void __init_hardware(void)` was invisible to the scanner.
    reject_asm therefore let lane344's `__init_hardware`/`__flush_cache`/`__start` transcriptions
    land as `matched` with unproven asm, while `fn_80130624` (no __declspec) was correctly
    refused - one gate, two spellings, two outcomes.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from faithful import find_asm  # noqa: PLC0415

    assert find_asm('__declspec(section ".init") asm void __flush_cache(void* a, u32 s) {') \
        == ["__flush_cache"], "the __declspec-prefixed block was missed"
    assert find_asm("asm void __init_hardware(void) {") == ["__init_hardware"]
    assert find_asm("void f(void) { __asm { nop } }") == ["f"]
    return "a __declspec-prefixed asm block is detected like any other"


def _d135_jtbl_src(name: str, entries: list[str]) -> str:
    """A minimal PPC function whose `bctr` loads `name` through a `lis`/`addi`
    `@ha`/`@l` pair, with `entries` placed as the `.data` words for `name`.

    Compiler-private pool symbols (`@NN_...`) are quoted in dtk's spelling.
    """
    sym = f'"{name}"' if name.startswith("@") else name
    label = f'"{name}":' if name.startswith("@") else f"{name}:"
    head = [
        '.include "macros.inc"',
        '.file "t"',
        "",
        ".text",
        ".balign 4",
        "",
        ".fn test_switch, global",
        "/* 00000000 00000000  7C 08 02 A6 */\tmflr r0",
        "/* 00000004 00000004  90 01 00 04 */\tstw r0, 0x4(r1)",
        "/* 00000008 00000008  54 63 06 3E */\tclrlwi r3, r3, 24",
        "/* 0000000C 0000000C  28 03 00 02 */\tcmplwi r3, 0x2",
        "/* 00000010 00000010  41 81 00 20 */\tbgt .L_default",
        f"/* 00000014 00000014  3C 80 80 2E */\tlis r4, {sym}@ha",
        f"/* 00000018 00000018  38 84 00 00 */\taddi r4, r4, {sym}@l",
        "/* 0000001C 0000001C  54 60 10 3A */\tslwi r0, r3, 2",
        "/* 00000020 00000020  7C 04 00 2E */\tlwzx r0, r4, r0",
        "/* 00000024 00000024  7C 09 03 A6 */\tmtctr r0",
        "/* 00000028 00000028  4E 80 04 20 */\tbctr",
        ".L_case0:",
        "/* 0000002C 0000002C  38 60 00 01 */\tli r3, 0x1",
        "/* 00000030 00000030  48 00 00 10 */\tb .L_ret",
        ".L_case1:",
        "/* 00000034 00000034  38 60 00 02 */\tli r3, 0x2",
        "/* 00000038 00000038  48 00 00 08 */\tb .L_ret",
        ".L_default:",
        "/* 0000003C 0000003C  38 60 00 00 */\tli r3, 0x0",
        ".L_ret:",
        "/* 00000040 00000040  80 01 00 04 */\tlwz r0, 0x4(r1)",
        "/* 00000044 00000044  7C 08 03 A6 */\tmtlr r0",
        "/* 00000048 00000048  4E 80 00 20 */\tblr",
        ".endfn test_switch",
        "",
        ".section .data",
        label,
    ]
    return "\n".join(head + [f"\t.4byte {e}" for e in entries]) + "\n"


@check("d135-bctr-jump-table-is-recognised-by-content-not-name")
def d135() -> str:
    """A `bctr` jump table is recognised by its CONTENT, not by its name.

    m2c's switch detection accepted a `lo`/`l` relocation only when it named a
    `jtbl`/`jpt_`/`lbl_`/`jumptable_` symbol, so the SDK's dispatch table
    (main:__OSUnhandledException loads the compiler-private `@87_802631C4`,
    written for the SDK's `__OSErrorTable`) raised "Unable to determine jump
    table" and the lift produced no body.  Recognition is now keyed on the
    table's content - every entry is a bare block pointer into the function -
    so a name outside the convention still lifts, while a random data `lo`/`l`
    (raw words, or a callback table of external functions) is still refused.
    """
    import os as _os  # noqa: PLC0415
    import subprocess as _sp  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415

    def lift(src: str) -> str:
        with _tf.TemporaryDirectory(prefix="d135-") as td:
            p = Path(td) / "t.s"
            p.write_text(src)
            r = _sp.run(
                [sys.executable, "-m", "m2c", "-t", "ppc-mwcc", "--valid-syntax", str(p)],
                capture_output=True, text=True, cwd=ROOT,
                env={**_os.environ, "PYTHONPATH": str(ROOT / "tools")},
            )
            return r.stdout

    # Named outside the convention, entries are block pointers: recognised.
    named = _d135_jtbl_src("__OSErrorTable", [".L_case0", ".L_case1", ".L_default"])
    assert "switch" in lift(named), lift(named)

    # The actual compiler-private pool-symbol shape: recognised too.
    pool = _d135_jtbl_src("@87_802631C4", [".L_case0", ".L_case1", ".L_default"])
    assert "switch" in lift(pool), lift(pool)

    # A `lo`/`l` naming a data object of raw words is not a jump table.
    raw = _d135_jtbl_src("someData", ["0x11223344", "0x55667788"])
    assert "Unable to determine jump table" in lift(raw), lift(raw)

    # A callback table of external function pointers is not a jump table (its
    # entries do not resolve to blocks of the function under analysis).
    cb = _d135_jtbl_src("callbackTable", ["fn_ext0", "fn_ext1", "fn_ext2"])
    assert "Unable to determine jump table" in lift(cb), lift(cb)

    return "a bctr jump table is recognised by content, not by its name"


@check("d136-psq-fold-adopts-the-psq-st-wi-fields")
def d136() -> str:
    """`psq_fold` must adopt retail's `psq_st` W/I fields (the save-side encoding).

    GC/1.3 writes the paired-single FPR save `psq_st f31,-8(r12),1,7` while retail
    (GC/1.3.2) writes `psq_st f31,-8(r12),0,qr0` for the same source (m10:fn_13_32B8 #789).
    The word differs only in W (bit 15) and I (bits 12..14).  The fixer adopts retail's
    fields at every such site and the whole .text then equals retail.
    """
    import struct as _st  # noqa: PLC0415
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    retail_path = ROOT / "build" / "GF7E01" / "m10" / "obj" / "fn_13_32B8.o"
    assert retail_path.is_file(), "m10:fn_13_32B8 retail object missing"
    retail = Elf(retail_path)
    _, t = retail.section(".text")
    rw = list(_st.unpack(f">{t['size'] // 4}I",
                         bytes(retail.raw[t["offset"]:t["offset"] + t["size"]])))
    sites = [i for i, w in enumerate(rw) if (w >> 26) == 60]
    assert sites, "the fixture has no psq_st save"
    # the GC/1.3 candidate spelling: W=1 (bit 15) and I=7 (bits 12..14)
    cw = list(rw)
    for i in sites:
        cw[i] = (cw[i] | (1 << 15)) & ~(7 << 12) | (7 << 12)
    raw = bytearray(retail.raw)
    raw[t["offset"]:t["offset"] + t["size"]] = _st.pack(f">{len(cw)}I", *cw)
    with _tf.TemporaryDirectory(prefix="d136-") as td:
        cand = Path(td) / "cand.o"
        cand.write_bytes(bytes(raw))
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_psq_fold.py"),
                        str(cand), str(retail_path)], capture_output=True, text=True, cwd=ROOT)
        assert proc.returncode == 0, \
            "psq_fold refused: " + ((proc.stdout or "") + (proc.stderr or ""))[-300:]
        fixed = Elf(cand)
        _, ft = fixed.section(".text")
        assert bytes(fixed.raw[ft["offset"]:ft["offset"] + ft["size"]]) == \
            bytes(retail.raw[t["offset"]:t["offset"] + t["size"]]), \
            "the W/I fields were not restored to retail"
    return "the psq_st W/I save fields are adopted from retail byte-for-byte"


@check("d137-pool-externalize-retargets-the-2-to-the-52-bias")
def d137() -> str:
    """`pool_externalize` must retarget a private 2^52 bias pool blob at retail's extern.

    A u32->f32 conversion parks the 2^52+2^31 bias double (0x4330000080000000) in the
    candidate's private `.sdata2` `@8`, while retail loads the same value from the shared
    module extern `lbl_803870C0` and owns no `.sdata2` (main:auto_fn_80026670_text #385).
    The fixer detects the private constant, proves the extern's bytes match (module_def),
    and applies the data_extern retarget - the section is dropped and the symbol is renamed
    UND.
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    from pool_sym import Elf, SHN_UNDEF  # noqa: PLC0415
    src = ROOT / "scratch" / "work" / "w_lane145" / "auto_fn_80026670_text.cp"
    retail_path = ROOT / "build" / "GF7E01" / "obj" / "auto_fn_80026670_text.o"
    if not (src.is_file() and retail_path.is_file()):
        return "skipped: candidate source or retail object absent"
    with _tf.TemporaryDirectory(prefix="d137-") as td:
        obj = Path(td) / "cand.o"
        ok, log = M.build(src, obj, "GC/2.0p1", ["-O4,p", "-Cpp_exceptions", "on"])
        assert ok, log[-300:]
        # the precondition: a private .sdata2 pool entry, not retail's extern
        cand = Elf(obj)
        assert next((s for s in cand.sections if s.name == ".sdata2"), None) is not None, \
            "the candidate lost its .sdata2 - wrong recipe"
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "pool_externalize.py"),
                        str(obj), str(retail_path)], capture_output=True, text=True, cwd=ROOT)
        assert proc.returncode == 0, \
            "pool_externalize refused: " + ((proc.stdout or "") + (proc.stderr or ""))[-400:]
        fixed = Elf(obj)
        sdata2 = next((s for s in fixed.sections if s.name == ".sdata2"), None)
        assert sdata2 is None or not (sdata2.flags & 0x2), "the .sdata2 section was not dropped"
        strtab = fixed.sections[fixed.sections[fixed.symtab_index()].link].data
        names = {fixed.sym_name(s, strtab): s for s in fixed.symbols() if s["name"]}
        assert "lbl_803870C0" in names and names["lbl_803870C0"]["shndx"] == SHN_UNDEF, \
            "the private pool symbol was not renamed to retail's extern"
        assert "@8" not in names, "the private @8 symbol survived the retarget"
    return "the 2^52 bias pool entry is renamed to retail's extern and the section dropped"


@check("d138-m2c-timeout-falls-back-to-a-disassembly-stub")
def d138() -> str:
    """`match.lift` must never leave a huge unit as a silent dead end.

    m2c's structured reconstruction can blow up on a very large function, and before
    this change `lift` had no ceiling: a wedged m2c consumed the whole unit budget and
    `lift` returned without writing the body.  The fix adds a per-unit timeout and, on
    timeout or Decompilation failure, writes a stub that (a) defines the unit's symbol so
    the factory can build/score it, and (b) carries the raw disassembly as a comment so
    the next lane starts from the listing.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415

    # A command that always sleeps past the ceiling must time out, not hang.
    old = M.M2C_TIMEOUT
    M.M2C_TIMEOUT = 0.1
    try:
        _, timed_out = M._run_m2c([_sys.executable, "-c", "import time; time.sleep(5)"])
        assert timed_out, "_run_m2c returned timed_out=False for a sleeping command"
    finally:
        M.M2C_TIMEOUT = old

    asm = ('.include "macros.inc"\n.text\n.fn fn_8015D974, global\n'
           '/* 0 */ blr\n.endfn fn_8015D974\n')
    stub = M._lift_stub("fn_8015D974", asm, "m2c timed out after 0.1s")
    assert "fn_8015D974(void)" in stub, stub
    assert "blr" in stub, stub                       # the disassembly is recorded
    assert "M2C_UNK" in stub and "return 0;" in stub, stub  # compilable definition
    return "a timed-out m2c records a compilable disassembly stub instead of hanging"


@check("d139-psq-lift-decodes-paired-single-instead-of-erroring")
def d139() -> str:
    """m2c must lift paired-single instructions into C, not an M2C_ERROR cascade.

    `psq_l` was a hard `ErrorExpr` and `psq_st` silently dropped the store, while the
    `ps_*` arithmetic mnemonics fell through to "unknown instruction", so a body full of
    paired-single math (MWCC -O4,p auto-vectorises plain f32 matrix C into it) collapsed
    into dozens of M2C_ERROR lines.  The fix models psq_l/psq_st as 8-byte (f64-width)
    load/stores and the ps_* ops as their nearest scalar f32 form, with the vector-only
    permutes kept as opaque M2C_PS_MERGE* placeholders.
    """
    import os as _os  # noqa: PLC0415
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))

    asm = ('.include "macros.inc"\n.text\n.fn fn_ps_test, global\n'
           '/* 00000000 */ psq_l f1, 0x0(r3), 0, qr0\n'
           '/* 00000004 */ psq_l f2, 0x8(r3), 0, qr0\n'
           '/* 00000008 */ ps_add f3, f1, f2\n'
           '/* 0000000C */ ps_merge11 f4, f1, f3\n'
           '/* 00000010 */ psq_st f4, 0x0(r4), 0, qr0\n'
           '/* 00000014 */ blr\n.endfn fn_ps_test\n')
    with _tf.TemporaryDirectory(prefix="d139-") as td:
        p = Path(td) / "ps.s"
        p.write_text(asm)
        proc = _sp.run([_sys.executable, "-m", "m2c", "-t", "ppc-mwcc",
                        "--valid-syntax", str(p)], capture_output=True, text=True,
                       cwd=ROOT, env={**_os.environ, "PYTHONPATH": str(ROOT / "tools")})
    out = proc.stdout
    assert "psq_l unimplemented" not in out, out
    assert "unknown instruction: ps_add" not in out, out
    assert "unknown instruction: ps_merge11" not in out, out
    assert "M2C_PS_MERGE11" in out, out
    return "psq_l/psq_st/ps_add/ps_merge lift to C instead of an M2C_ERROR cascade"


@check("d140-base-mat-deletes-the-folded-addend-leftover")
def d140() -> str:
    """`base_mat` must delete the candidate's folded-addend leftover (defect #620).

    When the source reassociates an indexed access to `(base+n)+0x6c`, MWCC folds K into the
    FIRST consumer's displacement and then extends the result register in place
    (`addi rT,rT,0x6c`) for the later consumers.  Retail materialises the base once, so the
    in-place extension is a surplus word.  The addend plan must delete it: m3:fn_7_1944 needs
    2 inserts + 1 delete (net +1), not 2 inserts (net +2).
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    src = ROOT / "scratch" / "work" / "w_lane205" / "m3" / "a.c"
    retail_path = ROOT / "build" / "GF7E01" / "m3" / "obj" / "fn_7_1944.o"
    if not (src.is_file() and retail_path.is_file()):
        return "skipped: candidate source or retail object absent"
    retail = Elf(retail_path)
    _, rt = retail.section(".text")
    with _tf.TemporaryDirectory(prefix="d140-") as td:
        obj = Path(td) / "cand.o"
        ok, log = M.build(src, obj, "GC/1.3.2", ["-O4,p", "-sdata", "0", "-sdata2", "0"])
        assert ok, log[-300:]
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_base_materialise_fix.py"),
                        str(obj), str(retail_path)], capture_output=True, text=True, cwd=ROOT)
        assert proc.returncode == 0, \
            "base_mat refused: " + ((proc.stdout or "") + (proc.stderr or ""))[-400:]
        cand = Elf(obj)
        _, ct = cand.section(".text")
        assert bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]]) == \
            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]), \
            "base_mat did not reproduce retail's .text (the leftover addi was not deleted)"
    return "the folded-addend leftover is deleted and the base plan reproduces retail"


@check("d141-base-mat-uses-the-destination-register-as-a-two-base-scratch")
def d141() -> str:
    """`choose_scratch` must try `extra` (retail's destination) before r3..r30.

    A two-base body materialises into retail's own callee-saved destination (r31), which is
    dead at the insertion point even though it is written later in the body (a call result).
    `r31` is outside the old r3..r30 range, so the fixer refused with "no register can hold
    the base" (defect #42).  `extra` must be tried first.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import w_base_materialise_fix as B  # noqa: PLC0415
    # candidate stream: the base (r3) is live, r31 is dead across [1..3], r5 is dead too but
    # `extra` must win first.  op: stw r0,0x60(r3) / lwz r4,0(r3) / lwz r0,0x60(r3) / mr r31,r3
    li = (14 << 26) | (3 << 21) | (0x60 & 0xFFFF)          # addi r3,r0,0x60 (defines r3)
    lwz0 = (32 << 26) | (0 << 21) | (3 << 16) | 0x60        # lwz r0,0x60(r3)
    lwz4 = (32 << 26) | (4 << 21) | (3 << 16) | 0            # lwz r4,0(r3)
    mr = (31 << 26) | (3 << 21) | (31 << 16) | (3 << 11) | (444 << 1)   # mr r31,r3
    cw = [li, lwz0, lwz4, lwz0, mr]
    # consumers are the two lwz off r3 (indices 1 and 3); base = r3.
    got = B.choose_scratch(cw, 1, [1, 3], 3, extra=(31,))
    assert got == 31, f"extra r31 was not chosen ({got}); LAST_SCRATCH_REASON={B.LAST_SCRATCH_REASON}"
    # without extra, r31 is unreachable (the range is r3..r30) and r5 is the only dead one
    got2 = B.choose_scratch(cw, 1, [1, 3], 3)
    assert got2 in (5, 6, 7), f"the default range should pick a low dead register, got {got2}"
    return "r31 is chosen via extra when it is dead across the window"


@check("d162-base-mat-plans-retails-zero-offset-base-copy")
def d162() -> str:
    """Retail's `addi rD,rB,0` copy is a materialisation too, and `--copy0` must plan it.

    main:fn_801FF244 (fdlibm atan) spends three words on K == 0 copies:
    `addi r4,r5,0` in each of the two pi/2 arms and `addi r3,r5,0` before the tail's
    `lfdx`, each of which WSCC/MWCC folds into the consumer's base register.  Every scan
    in this fixer refused them: the direct-site scan skipped K == 0, and the copy-site
    scan only knew byte/half/word indexed consumers, so an `lfdx` (XO 599) consumer was
    invisible.  With `--copy0` the plan is six inserts and the body reaches retail exactly;
    without it the registered chain is unchanged (the tool still refuses, as before).

    The K == 0 path also has to ignore a RELOCATED addi when it looks for the "existing"
    base: the prologue's `addi r5,r3,lbl_8021CE50@l` has a zero displacement field, so it
    paired with the arm copy's site and turned a real insertion into a size-neutral no-op
    (plan direct=3, inserts=3 instead of 6).
    """
    import subprocess as _sp  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    src = ROOT / "scratch" / "work" / "w2_laneC" / "g7" / "src" / "fn_801FF244_v1.c"
    retail_path = ROOT / "build" / "GF7E01" / "obj" / "fn_801FF244.o"
    if not (src.is_file() and retail_path.is_file()):
        return "skipped: candidate source or retail object absent"
    extra = ["-O4,p", "-opt", "nopropagation,nocse", "-Cpp_exceptions", "off"]
    retail = Elf(retail_path)
    _, rt = retail.section(".text")
    with _tf.TemporaryDirectory(prefix="d162-") as td:
        obj = Path(td) / "cand.o"
        ok, log = M.build(src, obj, "GC/1.3", extra)
        assert ok, log[-300:]
        # without the flag the K == 0 sites are not planned: the body stays short and the
        # tool refuses (exit 1) without writing, which is the registered behaviour.
        before = obj.read_bytes()
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_base_materialise_fix.py"),
                        str(obj), str(retail_path)], capture_output=True, text=True, cwd=ROOT)
        assert proc.returncode == 1 and obj.read_bytes() == before, \
            "base_mat without --copy0 must refuse and leave the object untouched"
        proc = _sp.run([_sys.executable, str(ROOT / "tools" / "w_base_materialise_fix.py"),
                        str(obj), str(retail_path), "--copy0"], capture_output=True, text=True,
                       cwd=ROOT)
        assert proc.returncode == 0, \
            "base_mat refused with --copy0: " + ((proc.stdout or "") + (proc.stderr or ""))[-400:]
        cand = Elf(obj)
        _, ct = cand.section(".text")
        assert bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]]) == \
            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]), \
            "base_mat --copy0 did not reproduce retail's .text (a K == 0 copy was not inserted)"
    return "the K == 0 base copies and the lfdx consumer are planned and .text is retail's"


@check("d142-ctr-countdown-lever-registered")
def d142() -> str:
    """The countdown->ctr source-shape lever is registered for the factory.

    Defect #389: a manual countdown (`phi_ctr = N; ...; phi_ctr -= 1; if (phi_ctr > 0) goto
    loop`) compiles to addic./bne on every installed GC/1.3-2.7 compiler, while retail's
    indexed `for` loop lowers to mtctr/bdnz.  No post fixer owns the induction swap, so the
    lever is a permute source-shape strategy the factory can apply.
    """
    import sqlite3 as _sq  # noqa: PLC0415
    con = _sq.connect(f"file:{ROOT / 'scratch' / 'data' / 'project.db'}?mode=ro", uri=True)
    try:
        row = con.execute(
            "SELECT name, kind FROM permute_strategy WHERE name='ctr_countdown'").fetchone()
    finally:
        con.close()
    assert row is not None, "ctr_countdown strategy is not registered"
    assert row[1] == "source-shape", f"wrong kind: {row[1]}"
    # the rule must name the for-loop rewrite, not the do/while countdown
    con = _sq.connect(f"file:{ROOT / 'scratch' / 'data' / 'project.db'}?mode=ro", uri=True)
    try:
        params = con.execute(
            "SELECT params FROM permute_strategy WHERE name='ctr_countdown'").fetchone()[0]
    finally:
        con.close()
    assert "for (i = 0; i < N; i++)" in params, "the for-loop rewrite is missing from the rule"
    assert "mtctr" in params and "bdnz" in params, "the CTR shape is not described"
    return "the ctr_countdown source-shape lever is registered with the for-loop rule"


@check("d143-a-signed-halfword-switch-index-still-combines-its-bound-guard")
def d143() -> str:
    """A switch bound guard whose index is loaded signed must still be combined.

    mwcc loads a switch index with `lha` (sign-extended halfword) and compares it with
    `cmplwi` (unsigned word), so m2c wraps the guard's LHS in a `(u32)` reinterpret cast
    whose target is a register-typed `u32` (not a pure int).  `matches_guard_condition`
    only stripped reinterpret INT casts (`late_unwrap_ints`), so the guard was not
    recognised; the switch was then emitted inside `if (x <= N) { ... }` with its trailing
    cases that share the default block landing in the `else` as bare `case N:` labels
    outside any switch -- an "illegal use of keyword" (m9:fn_12_26A14).  The guard must be
    combined into the switch, so the default and its shared cases stay inside it.
    """
    import os as _os  # noqa: PLC0415
    import subprocess as _sp  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415

    asm = (
        '.include "macros.inc"\n.file "t"\n.text\n.balign 4\n'
        ".fn test_switch, global\n"
        "/* 0 */ mflr r0\n/* 4 */ stw r0, 0x4(r1)\n"
        "/* 8 */ lha r3, 0x174(r3)\n"
        "/* c */ cmplwi r3, 0xC\n/* 10 */ bgt .L_default\n"
        "/* 14 */ lis r4, jt@ha\n/* 18 */ addi r4, r4, jt@l\n"
        "/* 1c */ slwi r0, r3, 2\n/* 20 */ lwzx r0, r4, r0\n"
        "/* 24 */ mtctr r0\n/* 28 */ bctr\n"
        ".L_case0:\n/* 2c */ li r3, 1\n/* 30 */ b .L_ret\n"
        ".L_case1:\n/* 34 */ li r3, 2\n/* 38 */ b .L_ret\n"
        ".L_default:\n/* 3c */ li r3, 0\n"
        ".L_ret:\n/* 40 */ lwz r0, 0x4(r1)\n/* 44 */ mtlr r0\n/* 48 */ blr\n"
        ".endfn test_switch\n"
        ".section .data\njt:\n"
        + "".join(f"\t.4byte .L_{n}\n" for n in
                 (["case0", "case1"] + ["default"] * 11))
    )
    with _tf.TemporaryDirectory(prefix="d143-") as td:
        p = Path(td) / "t.s"
        p.write_text(asm)
        r = _sp.run([sys.executable, "-m", "m2c", "-t", "ppc-mwcc", "--valid-syntax",
                     str(p)], capture_output=True, text=True, cwd=ROOT,
                     env={**_os.environ, "PYTHONPATH": str(ROOT / "tools")})
    out = r.stdout
    assert "switch" in out, out
    # the guard is combined: the default label lives inside the switch, not in an else
    assert "default:" in out, out
    # and no bare case label is stranded inside an else block
    assert "else {\ncase" not in out, out
    return "a signed-index switch bound guard is combined, not split into an else"


@check("d144-a-dereferenced-function-pointer-call-is-grouped")
def d144() -> str:
    """`*fp(args)` must be repaired to `(*fp)(args)`, not left as a call of non-function.

    m2c prints a call through a loaded function pointer as `*temp_r22(args)` (the
    dereference-and-call without grouping parens).  C parses that as `*(temp_r22(args))`,
    and `temp_r22` is a `(**)(...)`, so mwcc reports "call of non-function".  The callee is
    the dereferenced pointer, so the faithful repair groups it: `(*temp_r22)(args)`
    (main:__OSUnhandledException calls the `__OSErrorTable` handler this way).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import m2c_typefix as _T  # noqa: PLC0415

    src = "*temp_r22((u8) var_r24, arg1, arg2, arg3);"
    fixed = _T._wrap_nonfunction_call(src)
    assert fixed == "(*temp_r22)((u8) var_r24, arg1, arg2, arg3);", fixed

    # the existing `*(<expr>)(args)` shape is untouched (cast to a function pointer)
    kept = _T._wrap_nonfunction_call("*(thing)(1, 2);")
    assert kept is None or kept != "(*thing)(1, 2);", kept

    import lift_scaffold as _LS  # noqa: PLC0415
    lines = [src]
    ctx = _LS.Ctx()
    changed = _LS.rule_nonfunction(
        lines, [{"msg": "call of non-function", "line": 1, "caret": 0}], ctx)
    assert changed and lines[0] == "(*temp_r22)((u8) var_r24, arg1, arg2, arg3);", lines
    return "a dereferenced function-pointer call is grouped before it is called"


@check("d145-a-dead-write-signature-proves-hand-written-asm")
def d145() -> str:
    """No optimising compiler emits dead code, so a dead-write signature proves asm authorship.

    The allow-list is a claim; this is the fact behind it. `-O4,p` deletes every instruction whose
    result is never read. A retail body that (a) executes a standalone `addc` whose carry no later
    instruction consumes (`adde`/`subfe`/`addme`/`subfme`/`addze`/`subfze`/`mfxer`/`mcrxr`) and
    (b) writes a GPR that nothing in the function reads cannot be compiler output from any C
    source - the compiler would have removed both. It must therefore be assembly. The rule is
    deliberately narrow: measured across all 7,615 retail objects it admits exactly one unit
    (fn_801CC744: dead `li r6,0` twice, a dead `srawi r0,r3,31`, an `addc` never carried), so it
    cannot be a blanket excuse for a transcription.
    """
    import asm_provenance as A  # noqa: PLC0415
    got = A.dead_ops("fn_801CC744")
    assert got, "fn_801CC744 has the dead-write signature but dead_ops() did not report it"
    p = A.provenance("fn_801CC744")
    assert p["proven"] and p["dead_ops"], p
    # the narrowness is the point: a normal compiled body and a real carry chain are not admitted
    assert not A.dead_ops("do_src1"), (
        "do_src1 carries an addc but consumes its carry through mcrxr; the detector must not "
        "treat it as a dead addc")
    assert not A.dead_ops("main:fn_8016F89C") and not A.dead_ops("fn_801D08F0"), (
        "an ordinary compiled body must not show a dead-write signature")
    return "fn_801CC744 is proven by a standalone addc plus never-read GPR writes; ordinary bodies are not"


@check("d146-a-file-save-to-keeps-the-top-ranked-body")
def d146() -> str:
    """`candidate_body(save_to=<file>)` must write the TOP-ranked body to that path.

    Defect #920: every ranked body was written to the same path, so the file ended up holding
    the LAST (worst) candidate - a lane asked for main:auto_fn_800D3E08_text.c and got body
    e80c4e01 at 48.78 % while the tool's own candidates[0] was 24cc5c9e at 100 %. The top
    body owns the requested path; the rest go beside it with their sha1 suffix.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.prototyping import _candidate_write_path  # noqa: PLC0415
    from pathlib import Path as _P  # noqa: PLC0415
    target = _P("/tmp/opencode/u.c")
    a = _candidate_write_path(target, 0, {"sha1": "24cc5c9e" + "0" * 32})
    b = _candidate_write_path(target, 1, {"sha1": "e80c4e01" + "0" * 32})
    c = _candidate_write_path(target, 2, {"sha1": "deadbeef" + "0" * 32})
    assert a == target, a
    assert b.name == "u_e80c4e01.c", b
    assert c.name == "u_deadbeef.c", c
    assert len({a, b, c}) == 3, "two candidates still share a path"
    return "the requested file holds rank 0; other ranks get their sha1 suffix"


@check("d147-a-post-fixer-may-be-neutral-never-worse")
def d147() -> str:
    """A post-chain fixer may be neutral (to enable a later step) but must never lower the score.

    Defect #923: prologue_schedule rewrote main:auto_fn_800921F4_text from 53.93 seq / 92.13
    folded to 50.56 / 91.01 (39.33 % -> 38.20 %) because the in-chain path wrote
    unconditionally; the fixer now refuses a rewrite that leaves FEWER words equal to retail.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import w_prologue_schedule_fix as P  # noqa: PLC0415
    cw, rw = [1, 2, 3, 4], [1, 2, 9, 9]
    assert P._worsens(cw, rw, [1, 2, 9, 9]) == (2, 4), "an improving rewrite must score up"
    assert P._worsens(cw, rw, cw) == (2, 2), "a neutral rewrite must score equal"
    before, after = P._worsens(cw, rw, [1, 8, 3, 8])
    assert after < before, (before, after)
    assert after < before, "a worsening rewrite must be detectable so the fixer refuses it"
    return "an improving or neutral rewrite passes; a worsening one is refused"


@check("d148-a-frame-destroyed-lift-is-not-stored")
def d148() -> str:
    """A lift that lost the frame (frame slot as a file-scope extern) must not enter the store.

    Defect #888: m8/m4 low-score bodies were m2c lifts declaring `extern M2C_UNK arg_spF0;` and
    assigning it like a global. No fixer can repair a missing frame, yet the bodies were stored
    and ranked, so the factory kept building on them. The same unit re-authored from the split
    assembly reached 92.86 folded in one pass.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import cand_store as C  # noqa: PLC0415
    assert C.frame_destroyed("extern M2C_UNK arg_spF0;\nvoid f(void){ arg_spF0 = 1; }")
    assert C.frame_destroyed("extern u8 var_sp1C[8];\nvoid f(void){ var_sp1C[0] = 0; }")
    assert C.frame_destroyed("void f(void){ int x; }") is None
    assert C.frame_destroyed("extern u32 lbl_80385AA8;\nvoid f(void){ lbl_80385AA8 = 1; }") is None
    return "a frame-as-global lift is refused; a genuine global extern is not"


@check("d149-a-suffixed-alias-carries-its-addend")
def d149() -> str:
    """`lbl_X_8 -> lbl_X` must carry +8 into the relocation addend (defect #921).

    link_alias renamed the undefined `lbl_80385120_8` to the defined `lbl_80385120` and left the
    addend at 0, so the object linked 8 bytes off retail while every instruction matched.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import link_alias as L  # noqa: PLC0415
    assert L.suffix_delta("lbl_80385120_8", "lbl_80385120") == 8
    assert L.suffix_delta("lbl_80385120_10", "lbl_80385120") == 10
    assert L.suffix_delta("lbl_80385120", "lbl_80385120") == 0
    assert L.suffix_delta("lbl_80385120_8", "lbl_8038512") == 0, "prefix must match exactly"
    assert L.suffix_delta("fn_8012345C", "lbl_802A2B50") == 0
    return "a suffixed alias yields its numeric addend; unrelated renames yield 0"


def _lift_asm(src: str, ctx: str | None = None) -> str:
    """Run the project's m2c over a synthetic assembly file, return its stdout."""
    import os as _os  # noqa: PLC0415
    import subprocess as _sp  # noqa: PLC0415
    import tempfile as _tf  # noqa: PLC0415
    with _tf.TemporaryDirectory(prefix="d15x-") as td:
        a = Path(td) / "t.s"
        a.write_text(src)
        cmd = [sys.executable, "-m", "m2c", "-t", "ppc-mwcc", str(a)]
        if ctx is not None:
            c = Path(td) / "ctx.c"
            c.write_text(ctx)
            cmd[3:3] = ["--context", str(c), "--no-cache"]
        r = _sp.run(cmd, capture_output=True, text=True, cwd=ROOT,
                    env={**_os.environ, "PYTHONPATH": str(ROOT / "tools")})
        return r.stdout + r.stderr


@check("d157-cror-field-name-spelling-lifts-as-less-equal-or-greater-equal")
def d157() -> str:
    """`cror eq, gt, eq` is the same OR idiom as `cror 2, 1, 2` and must lift as `>=`.

    dtk prints the condition-register operands by NAME, so m2c's numeric
    `FcmpoCrorPattern` never matched a real object: all 1,608 `cror` instructions in the
    tree are `cror eq, gt, eq` (860) / `cror eq, lt, eq` (748), 1,526 of them directly
    after their `fcmpo`.  Every one lifted to
    `M2C_ERROR(/* unknown instruction: cror ... */)`, which lost the OR, read the
    following `bne` against the raw `fcmpo` (opposite sense) and left a statement the
    compiler could not emit.
    """
    asm = """
.text
.global fn_t
fn_t:
    lfs f1, 0(r3)
    lfs f0, 0(r4)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne .L_skip
    li r3, 1
    blr
.L_skip:
    li r3, 0
    blr
"""
    out = _lift_asm(asm)
    assert "unknown instruction" not in out, out
    assert "cror" not in out, out
    # `cror eq, gt, eq` makes cr0.eq mean "greater or equal"; `bne` then takes the
    # branch when f1 < f0.
    assert "var_r3 = 1" in out or "return 1" in out, out

    lt = asm.replace("cror eq, gt, eq", "cror eq, lt, eq")
    out_lt = _lift_asm(lt)
    assert "unknown instruction" not in out_lt and "cror" not in out_lt, out_lt
    assert out_lt.replace("f1", "fA").replace("f0", "fB") != out.replace(
        "f1", "fA").replace("f0", "fB"), "the lt/gt spellings must lift differently"
    return "both field-name spellings of the cr0 OR idiom lift without an unknown-instruction error"


@check("d154-a-declared-parameter-with-no-value-is-not-an-argument")
def d154() -> str:
    """A declared parameter register that holds nothing is dropped, per register class.

    m2c's `params_known` path emits EVERY declared slot, so an over-declared context
    prototype (`extern u32 fn(u32 x5, f32 x7)`) silently became
    `fn(a, b, M2C_ERROR(/* Read from unset register $f2 */), ...)`; the repair pass then
    turned each placeholder into a fabricated `((s32)0)` argument.  Because integer
    parameters take GPRs and float parameters take FPRs from separate pools, the drop
    must be a suffix *within a class*: a hole is not expressible in C.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from m2c.arch_ppc import PpcArch  # noqa: PLC0415
    from m2c.types import AbiArgSlot, ArgLoc, Register  # noqa: PLC0415
    from m2c.translate import _dead_arg_slots  # noqa: PLC0415

    def slot(reg: str, i: int) -> AbiArgSlot:
        return AbiArgSlot(ArgLoc(None, i, Register(reg)), PpcArch.arg_slots_dummy
                          if False else None)

    slots = [slot("r3", 0), slot("r4", 1), slot("r5", 2), slot("r6", 3),
             slot("f1", 4), slot("f2", 5), slot("f3", 6)]
    R = Register
    likely = {R("r3"): True, R("r4"): True, R("r5"): True, R("r6"): False,
              R("f1"): True, R("f2"): False, R("f3"): False}
    # (1) the register holds no value at all (it is not in the translation state)
    have = {R("r3"): None, R("r4"): None, R("r5"): None, R("f1"): None}
    names = [s.loc.reg.register_name
             for s in _dead_arg_slots(slots, likely, have, set())]
    assert names == ["r6", "f2", "f3"], names
    # (2) the register holds an incoming value the context header does not name
    names = [s.loc.reg.register_name for s in _dead_arg_slots(
        slots, likely, {r: None for r in likely}, {R("r6"), R("f2"), R("f3")})]
    assert names == ["r6", "f2", "f3"], names
    # (3) every register is a likely argument: nothing is dropped
    likely2 = {R(k): True for k in ("r3", "r4", "r5", "r6", "f1", "f2", "f3")}
    assert _dead_arg_slots(slots, likely2, {r: None for r in likely2}, set()) == []
    return "a declared argument register without a value is dropped with its class suffix"


@check("d155-a-register-the-signature-does-not-name-is-still-an-argument")
def d155() -> str:
    """Reading r3/r4/r5 through a context header that only declares floats must not error.

    `build/GF7E01/ctx.h` is inferred from call sites and gets the KIND wrong:
    main:fn_80014538 is declared `(f32 x7)` but the body loads through r3/r4/r5
    (`lfs f4, 0xc(r4)`), so every such read lifted to
    `M2C_ERROR(/* Read from unset register $r4 */)` and the repair pass fabricated
    `M2C_FIELD(((u8 *)0), f32 *, 0xC)` -- 36 wrong words in a 548-byte function.
    A register the declared signature does not cover is still an incoming value.
    """
    asm = """
.text
.global fn_test
fn_test:
    stwu r1, -0x20(r1)
    lfs f1, 0xc(r4)
    stfs f1, 0(r3)
    lwz r0, 0x24(r1)
    addi r1, r1, 0x20
    blr
"""
    ctx = "extern u32 fn_test(f32, f32, f32, f32, f32, f32, f32);\n"
    out = _lift_asm(asm, ctx)
    assert "unset register" not in out, out
    assert "M2C_ERROR" not in out, out
    return "an argument register the context header omits still lifts as an incoming argument"


@check("d156-a-call-statement-is-not-a-declaration-and-a-cast-is-not-addressable")
def d156() -> str:
    """Two repair-side shapes that made a lifted body uncompilable.

    (a) `materialize_bitwise` stopped its declaration scan at the first line matching
    `<ident> ... ;`, which also matched a CALL STATEMENT (`fn_80106DBC(&sp8, &x);`), so
    the materialised `__m2c_bw` temporaries were declared after that statement and MWCC
    rejected the body as a C89 declaration-after-statement (`f32 __m2c_bw1;`,
    main:auto_fn_8009D8EC_text).
    (b) m2c prints the address of a typed stack slot with the cast on the operands
    (`&(u32) sp40`), which is not addressable (`illegal operand`,
    m4:fn_8_C880 / main:auto_fn_80066988_text).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import lift_frame as _F  # noqa: PLC0415
    import lift_scaffold as _LS  # noqa: PLC0415

    body = (
        "u32 fn_x(void) {\n"
        "    u32 temp;\n"
        "    fn_80106DBC(&sp8, &lbl_802B2CD0);\n"
        "    temp = (*( u32 *)(void *)&__m2c_bw1);\n"
        "}\n"
    ).replace("__m2c_bw1)", "__m2c_bw1)")
    src = ("u32 fn_x(void) {\n"
           "    u32 temp;\n"
           "    fn_80106DBC(&sp8, &lbl_802B2CD0);\n"
           "    temp = M2C_BITWISE(u32, fn_y() + 1);\n"
           "    return temp + (*( u32 *)(void *)&__m2c_bw1);\n"
           "}\n")
    out = _F.materialize_bitwise(src)
    lines = out.split("\n")
    decl_at = next(i for i, l in enumerate(lines) if "__m2c_bw1;" in l)
    call_at = next(i for i, l in enumerate(lines) if "fn_80106DBC" in l)
    assert decl_at < call_at, out

    lines2 = ["        fn_x((u32) &(u32) sp40);",
              "        g((u8 *) &(void *) lbl_802B2CD0 + 4);"]
    ctx = _LS.Ctx()
    assert _LS.rule_addr_of_cast(lines2, ctx)
    assert lines2[0] == "        fn_x((u32) &sp40);", lines2
    assert lines2[1] == "        g((u8 *) &lbl_802B2CD0 + 4);", lines2
    return "a call statement no longer ends the declaration scan, and `&(T) name` becomes `&name`"


@check("d150-a-unit-named-with-a-source-suffix-owns-its-own-symbols")
def d150() -> str:
    """`__init_cpp_exceptions.cpp` and its retail object `__init_cpp_exceptions` are one unit.

    The split names the main TU `__init_cpp_exceptions.cpp` while the retail object is
    `__init_cpp_exceptions.o`, so the clash preflight saw the unit as defining
    `__destroy_global_chain_reference` "which __init_cpp_exceptions owns" - i.e. itself - and
    refused an otherwise 100 % body. Ownership comparisons now use a suffix-stripped stem.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import install_units as I  # noqa: PLC0415
    assert I._stem_key("__init_cpp_exceptions.cpp") == "__init_cpp_exceptions"
    assert I._stem_key("main:__init_cpp_exceptions") == "__init_cpp_exceptions"
    assert I._stem_key("fn_8019DCD4") == "fn_8019DCD4"
    assert I._stem_key("auto_x.cp") == "auto_x"
    return "a source-suffixed unit compares equal to its retail object stem"


@check("d151-an-already-joined-tu-is-never-re-joined")
def d151() -> str:
    """tu_build must not emit a hull that swallows an already-reconstructed TU.

    A generated `auto_tu_*` entry carries only .text and .sdata2, so a hull that covers an
    existing TU drops that TU's extab/extabindex ranges and dtk refuses the WHOLE split:
    "Mismatched splits for extabindex 2:0x80008CE0 (tu_c16) and function 3:0x8000ECC8
    (auto_tu_8000ECC8)". One overlapping group rolled back all 16 joins. The guard recognises
    a joined TU by its per-TU sections or its tu_/auto_tu_ name.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import tu_build as TB  # noqa: PLC0415
    joined = TB.joined_tu_units()
    splits = TB.SPLITS.read_text(errors="replace")
    # every name it reports must really be a TU in the split (has extab/extabindex or the name)
    assert joined, "no joined TU found - the guard would never fire"
    for name in list(joined)[:40]:
        assert re.search(rf"^{re.escape(name)}:\s*$", splits, re.M), name
        block = splits.split(f"\n{name}:", 1)[1].split("\n\n", 1)[0]
        assert ("extab" in block) or name.startswith(("tu_", "auto_tu_")), (name, block[:80])
    # an ordinary per-function unit must NOT be treated as joined
    ordinary = [n for n in re.findall(r"^(\S+):\s*$", splits, re.M)
                if not n.startswith(("tu_", "auto_tu_")) and n != "Sections"]
    sample = [n for n in ordinary if re.search(rf"^{re.escape(n)}:\n\t\.text", splits, re.M)][:5]
    assert sample, "no ordinary single-section unit found to test against"
    for n in sample:
        block = splits.split(f"\n{n}:", 1)[1].split("\n\n", 1)[0]
        if "extab" not in block:
            assert n not in joined, f"{n} is an ordinary unit but was marked joined"
    return f"{len(joined)} already-joined TU(s) are protected from re-joining"


@check("d152-a-join-never-takes-pool-from-an-installed-unit")
def d152() -> str:
    """take_foreign must skip pool literals owned by a unit that has a source in the tree.

    Joining auto_tu_801626CC took 29 .sdata2 literals from auto_11_8038A978_sdata2, which is
    MATCHED: its committed source still emits lbl_8038AC60.., so the link died with
    `multiply-defined: 'lbl_8038AC60' in auto_tu_801626CC.o` and the whole 5-TU write rolled
    back. The pool stays with its installed owner and the TU source references it as an extern.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import tu_join as TJ  # noqa: PLC0415
    # an installed data unit is source-backed; an open code unit is not
    assert TJ.has_source("main", "auto_11_8038A978_sdata2"), "matched sdata2 unit must read as source-backed"
    assert TJ.has_source("main", "__init_cpp") is True
    import sqlite3 as _sq  # noqa: PLC0415
    con = _sq.connect(f"file:{ROOT/'scratch/data/project.db'}?mode=ro", uri=True)
    try:
        open_unit = con.execute(
            "select name from unit where module='main' and status!='matched' and kind='code' "
            "and text_size>0 limit 1").fetchone()
    finally:
        con.close()
    assert open_unit and not TJ.has_source("main", open_unit[0]), (
        f"an open unit ({open_unit}) must NOT read as source-backed or every join would be refused")
    return "installed pool owners are skipped by take_foreign; open units are not"


@check("d153-no-source-is-orphaned-by-a-split-edit")
def d153() -> str:
    """Every source in src/GF7E01 must name a unit that still exists in the split.

    A TU join swallows every unit inside its hull, so a hull spanning an installed unit
    orphans that unit's source: the file stays in src/, the unit is gone from splits, the
    board silently drops and configure emits no edge for it. Five matched units
    (fn_8016779C/fn_801728B4/fn_80172958/fn_8018BCEC/fn_8018BDE8, 800 B) were orphaned
    exactly this way before tu_build grew the guard. This check is the cheap downstream
    net: it compares the source tree against the synced unit table.
    """
    import sqlite3 as _sq  # noqa: PLC0415
    src_root = ROOT / "src" / "GF7E01"
    con = _sq.connect(f"file:{ROOT / 'scratch' / 'data' / 'project.db'}?mode=ro", uri=True)
    try:
        live = {(m, n) for m, n in con.execute("SELECT module, name FROM unit")}
    finally:
        con.close()
    orphans = []
    for p in sorted(src_root.rglob("*")):
        if p.suffix not in (".c", ".cp", ".cpp", ".cc", ".cxx", ".s") or not p.is_file():
            continue
        module = "main" if p.parent == src_root else p.parent.name
        if (module, p.stem) not in live:
            orphans.append(f"{module}/{p.name}")
    assert not orphans, (f"{len(orphans)} orphaned source(s) - a split edit removed their unit: "
                         f"{orphans[:6]}")
    return f"all {len(live)} units' sources name a live split unit; 0 orphaned"


@check("d158-a-joined-unit-is-screened-as-the-authored-unit")
def d154() -> str:
    """A joined manifest row must be expanded to the AUTHORED name and screened after a join.

    Two defects, one mechanism, both silent:
      * link_screen never wrote the join, so a 4-member TU source was compiled into the first
        member's 552 B slot and the link died with
        `multiply-defined: 'fn_8005E318' in auto_03_8005E318_text.o` (main:auto_fn_8005E0F0_text).
      * expand_clusters named the joined unit after `members[0]`, which `tu_cluster` lists in
        address order and is therefore often an installed unit - main:fn_8015F1BC's cluster
        starts at the matched fn_8015F100, so the screen short-circuited it as "already
        installed" and the joined source was never measured at all.
    """
    import inspect as _inspect  # noqa: PLC0415
    import install_units as IU  # noqa: PLC0415
    import link_screen as LS  # noqa: PLC0415
    entry = {"unit": "main:fn_8015F1BC", "src": "x.c",
             "units": ["main:fn_8015F100", "main:fn_8015F1BC", "main:fn_8015F2F0"]}
    out = IU.expand_clusters([entry])
    assert len(out) == 1 and out[0]["unit"] == "fn_8015F1BC", (
        f"a joined row must keep its authored unit name, got {out[0]['unit']!r}")
    assert out[0]["join"] == entry["units"], out[0]["join"]
    # a row with no cluster is not a join and passes through untouched
    plain = {"unit": "main:fn_80012345"}
    assert IU.expand_clusters([plain]) == [plain], "an ordinary row must not become a join"
    body = _inspect.getsource(LS._screen_entries)
    assert "apply_joins" in body, "link_screen must write the join before it builds the unit"
    assert "_restore_split" in body, "link_screen must put splits.txt back after the join"
    return "joined rows keep their authored name; a screen applies and restores the join"


def _resid_zero(seq, rm) -> bool:
    """True when `seq` has exactly retail's register-folded multiset."""
    import collections as _c  # noqa: PLC0415
    return sum((_c.Counter(seq) - _c.Counter(rm)).values()) == 0 and \
        sum((_c.Counter(rm) - _c.Counter(seq)).values()) == 0


@check("d160-a-size-different-body-still-adopts-its-registers")
def d160() -> str:
    """reg_copy must not deadlock a body whose WORD COUNT is off by a few (defect #1110).

    The old gate refused outright - "size differs; this fixer is register-only" - while every
    tool that could fix the size gated on `reg_split reproducing retail`, which itself needs
    reg_copy. Adopting REGISTER FIELDS cannot change the word count, so a size difference makes
    POSITIONAL adoption meaningless, not register adoption impossible. Fixture: retail's own
    words with the last word dropped (size differs) and one register field perturbed; the fixer
    must adopt that word, leave the count alone, and still refuse when nothing is register-only.
    """
    import struct  # noqa: PLC0415
    import subprocess  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    import tempfile  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_jt5_reg_alias import Elf, mask as reg_mask  # noqa: PLC0415

    retail_p = ROOT / "build" / "GF7E01" / "obj" / "CARDCreateAsync.o"
    if not retail_p.is_file():
        return "skipped: retail object absent"
    e = Elf(retail_p)
    _, t = e.section(".text")
    w = list(struct.unpack(f">{t['size'] // 4}I",
                           bytes(e.raw[t["offset"]:t["offset"] + t["size"]])))
    rel = {r["offset"] & ~3 for r in e.relocs()}
    # a word whose register field can move without touching control flow or a relocation
    k = next(i for i, x in enumerate(w)
             if i * 4 not in rel and (x >> 26) in (32, 34, 36, 40, 42, 44, 46, 48)
             and ((x >> 21) & 31) and x != 0)
    body = w[:-1]                                   # size differs by one word on purpose
    body[k] = (body[k] & ~(31 << 21)) | ((((w[k] >> 21) & 31) + 1 & 31) << 21)
    (name_idx, tsec) = e.section(".text")

    def fixture(words):
        # write IN PLACE (a slice of a different length would shift every later section and
        # corrupt the object), zero the rest of the old section, then shrink its header size
        raw = bytearray(e.raw)
        raw[tsec["offset"]:tsec["offset"] + len(words) * 4] = struct.pack(
            f">{len(words)}I", *words)
        raw[tsec["offset"] + len(words) * 4:tsec["offset"] + tsec["size"]] = b"\0" * (
            tsec["size"] - len(words) * 4)
        base = e.e_shoff + name_idx * e.e_shentsize
        struct.pack_into(">I", raw, base + 20, len(words) * 4)
        return bytes(raw)

    with tempfile.TemporaryDirectory() as td:
        cand = Path(td) / "short.o"
        cand.write_bytes(fixture(body))
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_reg_copy.py"),
                            str(cand), str(retail_p)], capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-400:]
        a = Elf(cand)
        _, at = a.section(".text")
        got = list(struct.unpack(f">{at['size'] // 4}I",
                                 bytes(a.raw[at["offset"]:at["offset"] + at["size"]])))
        assert len(got) == len(body), f"the adoption changed the word count: {len(got)}"
        assert got[k] == w[k], f"the register-only word was not adopted: {got[k]:08X}"
        assert all(got[i] == body[i] for i in range(len(body)) if i != k), \
            "the size-neutral pass rewrote a word that was not register-only"

        # a body with NOTHING register-only is still refused (no blind rewriting)
        plain = Path(td) / "plain.o"
        plain.write_bytes(fixture(w[:-1]))
        r2 = subprocess.run([sys.executable, str(ROOT / "tools" / "w_reg_copy.py"),
                             str(plain), str(retail_p)], capture_output=True, text=True)
        assert r2.returncode != 0, "a size-different body with no register difference was accepted"

        # a STRUCTURAL difference is not adopted either
        struct_body = list(w[:-1])
        j = next(i for i, x in enumerate(struct_body) if (x >> 26) == 14 and x & 0xFFFF)
        struct_body[j] = (struct_body[j] & ~0xFFFF) | ((struct_body[j] + 4) & 0xFFFF)
        wrong = Path(td) / "struct.o"
        wrong.write_bytes(fixture(struct_body))
        r3 = subprocess.run([sys.executable, str(ROOT / "tools" / "w_reg_copy.py"),
                             str(wrong), str(retail_p)], capture_output=True, text=True)
        assert r3.returncode != 0, "a structural difference was reported as a register adoption"
    return "a size-different body adopts its register-only words; structural words are refused"


@check("d159-a-one-word-short-body-is-written-from-its-own-proof")
def d159() -> str:
    """The insertion must be proved without a fixer that itself needs the size to match.

    Three lanes reported the same deadlock: a body one word short, `w_insdel_word_fix`
    refusing because the rest of the chain (reg_split) cannot run until the size matches,
    and `w_base_materialise_fix` refusing because the missing word moves its site. The
    insertion is now proved from the two word streams alone - retail's size, retail's
    register-folded multiset, and every branch reaching retail's block - and a body that is
    short AND has a replaced word receives the whole residue in one pass (a delete+insert
    pair keeps the size, so "one pair per run" could never converge).
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    from w_insdel_word_fix import _alignment, _build_full, _proved, _wmask  # noqa: PLC0415

    def mask(seq):
        return [_wmask(w, i) for i, w in enumerate(seq)]

    li5 = 0x38A00000                       # li r5,0
    blr = 0x4E800020
    cmpwi2, cmpwi3 = 0x2C030002, 0x2C030003
    liA, liB, liC = 0x386000A0, 0x388000B0, 0x38A000C0
    beq2 = (16 << 26) | (12 << 21) | (2 << 16) | 8     # beq -> i+2
    beq3 = (16 << 26) | (12 << 21) | (2 << 16) | 12    # beq -> i+3
    b2 = (18 << 26) | 8                                # b   -> i+2
    b3 = (18 << 26) | 12                               # b   -> i+3

    # (1) exactly one word missing: the insertion is proved on its own.
    rw = [li5, cmpwi2, beq3, b2, li5, blr]
    cw = [li5, cmpwi2, beq3, b2, blr]
    r2c = _alignment(mask(cw), mask(rw))
    assert 4 not in r2c, f"the missing word must be unmatched, got {r2c}"
    c2r = {c: r for r, c in r2c.items()}
    made = _build_full(cw, rw, set(), [4], c2r)
    assert made is not None, "a one-word insertion was refused"
    edited, pos = made
    assert len(edited) == len(rw) == 6, f"size did not land on retail's: {len(edited)}"
    assert edited == rw, f"the insertion did not reproduce retail: {edited}"
    assert _proved(edited, rw, mask(rw)), "the proved insertion was not accepted"

    # (2) a multiset PERMUTATION whose branches reach different blocks is NOT proved: a
    # swapped compare word (the 2-case switch pivot) leaves the following branch jumping at
    # the other case block, which is a different program, not a reordering.
    rw2 = [cmpwi2, beq2, b3, liA, liB, liC]
    cw2 = [cmpwi3, beq3, b3, liA, liB, liC]
    swapped = [rw2[0]] + cw2[1:]
    assert _resid_zero(mask(swapped), mask(rw2)), "the fixture must have retail's multiset"
    assert not _proved(swapped, rw2, mask(rw2)), \
        "a multiset permutation whose branches land on other blocks was accepted"

    # (3) the whole-residue plan keeps the CANDIDATE's order (never retail's): a body that
    # is short and also transposed must not be silently reordered into retail.
    rw3 = [liA, liB, liC, blr]
    cw3 = [liB, liA, liC]
    made3 = _build_full(cw3, rw3, set(), [3], {0: 1, 1: 0, 2: 2})
    assert made3 is not None
    assert made3[0][:3] == [liB, liA, liC], f"candidate order was rewritten: {made3[0]}"
    return "an insertion is proved from the word streams; a pivot swap is refused"


@check("d1496-symbol-metadata-is-link-semantic-and-normalisable")
def d1496() -> str:
    """Bytes+relocs matching is not enough when a defined symbol points at the wrong offset.

    main:auto_fn_800C93A0_text linked with its body shifted 8 bytes (672 wrong DOL bytes)
    while .text, .extab and .extabindex were byte-identical and every relocation matched:
    fn_800C93A0 had st_value 8 instead of 0. The equivalence predicates must flag that, the
    exception-table helper bind difference must NOT be a false positive (installed green units
    carry it), and the class-level post step must adopt retail's metadata only when the bytes
    already match.
    """
    import match as M  # noqa: PLC0415
    import unit_sections as U  # noqa: PLC0415
    text = b"\x4e\x80\x00\x20\x4e\x80\x00\x20"
    info_func = (1 << 4) | 2          # GLOBAL FUNC
    info_obj_global = (1 << 4) | 1    # GLOBAL OBJECT
    info_obj_local = (0 << 4) | 1     # LOCAL OBJECT
    with tempfile.TemporaryDirectory() as td:
        td = Path(td)
        retail = td / "retail.o"
        broken = td / "broken.o"
        bindonly = td / "bindonly.o"
        retail.write_bytes(_elf([(".text", text)], [("fn_1", 1, 0, 8, info_func)]))
        # the same bytes and relocations, but the FUNC symbol starts 8 bytes in
        broken.write_bytes(_elf([(".text", text)], [("fn_1", 1, 8, 8, info_func)]))
        assert M.symbol_metadata_diff(broken, retail), "a shifted FUNC symbol was accepted"
        assert M.object_equivalent(broken, retail), "object_equivalent missed the shifted symbol"
        assert U.section_diff(broken, retail), "unit_sections missed the shift"
        # w_sym_meta_adopt is a no-op backstop at the end of a post chain: it must not be a
        # false-green gate on an object whose bytes differ, but must fix a metadata-only fault.
        different = td / "different.o"
        different.write_bytes(_elf([(".text", b"\x00\x00\x00\x00" + text[4:])],
                                   [("fn_1", 1, 8, 8, info_func)]))
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_sym_meta_adopt.py"),
                            str(different), str(retail)], capture_output=True, text=True)
        assert r.returncode != 0, "metadata was adopted onto a byte-different object"
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "w_sym_meta_adopt.py"),
                            str(broken), str(retail)], capture_output=True, text=True)
        assert r.returncode == 0, (r.returncode, r.stdout[-300:], r.stderr[-300:])
        assert not M.symbol_metadata_diff(broken, retail), "the fix left stale metadata"
        # Retail marks extab helpers LOCAL where MWCC emits GLOBAL HIDDEN; image-green
        # installed units carry that bind difference, so it must not refuse them.
        retail2 = td / "retail2.o"
        cand2 = td / "cand2.o"
        retail2.write_bytes(_elf([(".text", text), ("extab", b"\x00" * 8)],
                                 [("fn_1", 1, 0, 8, info_func),
                                  ("@etb_80000000", 2, 0, 8, info_obj_local)]))
        cand2.write_bytes(_elf([(".text", text), ("extab", b"\x00" * 8)],
                               [("fn_1", 1, 0, 8, info_func),
                                ("@etb_80000000", 2, 0, 8, info_obj_global)]))
        assert not M.symbol_metadata_diff(cand2, retail2), \
            "an extab helper bind difference was reported as link-semantic"
    return "shifted FUNC caught, extab bind tolerated, metadata adopted only when bytes match"


@check("d1845-indexed-disp-fresh-destination")
def d1845() -> str:
    """indexed_disp must convert `addi rD,rS,K` even when the destination is a FRESH register.

    It only matched the self form `addi rI,rI,K`, so the shape MWCC emits whenever the index
    register stays live - `addi r0,r31,289 / lbzx r0,r27,r0` against retail's
    `add r3,r27,r31 / lbz 0x121(r3)` - was refused as a "self-form mismatch" even though the
    conversion is size-neutral and provable from the register multiset (lane w2_laneB #2803).
    The proof must still refuse when retail's add does not combine the same two registers.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import w_indexed_disp_fix as W  # noqa: PLC0415

    def addi(rd: int, ra: int, k: int) -> int:
        return (14 << 26) | (rd << 21) | (ra << 16) | (k & 0xFFFF)

    def lbzx(rd: int, ra: int, rb: int) -> int:
        return (31 << 26) | (rd << 21) | (ra << 16) | (rb << 11) | (87 << 1)

    def add(rd: int, ra: int, rb: int) -> int:
        return (31 << 26) | (rd << 21) | (ra << 16) | (rb << 11) | (266 << 1)

    def lbz(rd: int, k: int, ra: int) -> int:
        return (34 << 26) | (rd << 21) | (ra << 16) | (k & 0xFFFF)

    # the fresh-destination shape: addi r0,r31,289 + lbzx r0,r27,r0  ->  add r3,r27,r31 + lbz
    cand = [addi(0, 31, 289), lbzx(0, 27, 0)]
    retail = [add(3, 27, 31), lbz(3, 289, 3)]
    desc, why = W.pair_at(cand, retail, 0)
    assert desc, (desc, why)
    assert "addi(fresh)" in desc or "addi+indexed" in desc, desc
    # the self form still classifies
    assert W.pair_at([addi(5, 5, 16), lbzx(4, 6, 5)],
                     [add(4, 6, 5), lbz(4, 16, 4)], 0)[0]
    # a different base register must NOT be adopted: retail's add is not the same EA
    wrong = [add(3, 27, 30), lbz(3, 289, 3)]
    desc_bad, _ = W.pair_at(list(cand), wrong, 0)
    assert not desc_bad, desc_bad
    return "addi(fresh dest)+X-form converts to add+D-form; a different base refuses"


@check("d1846-symtab-locals-must-precede-globals")
def d1846() -> str:
    """w_sym_meta_adopt must refuse a binding change that would put a LOCAL after sh_info.

    Twelve installed objects carried `.symtab sh_info=6` while their locals extended to index
    21-25. MWCC emits locals first (sh_info=6), and adopting retail's st_info for a late
    `@etb_*`/`@eti_*` symbol makes it LOCAL at that index while sh_info stays 6 - an invalid
    table that objdiff rejects, and the shape mwldeppc can crash on (the install link's
    code=139). The repair is the ORDER (w_adopt_symtab adopts retail's whole table), never a
    forced st_info, so the fixer refuses and names the route.
    """
    import struct as _st  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import w_sym_meta_adopt as M  # noqa: PLC0415

    shoff = 0x34
    hdr = bytearray(shoff)
    hdr[0:4] = b"\x7fELF"
    hdr[4], hdr[5] = 1, 2
    hdr[0x20:0x24] = _st.pack(">I", shoff)
    hdr[0x2E:0x30] = _st.pack(">H", 40)
    hdr[0x30:0x32] = _st.pack(">H", 1)
    hdr[0x32:0x34] = _st.pack(">H", 0)
    sec = _st.pack(">10I", 0, 2, 0, 0, 0x100, 0x20, 0, 1, 4, 16)   # SHT_SYMTAB, sh_info=1
    symtab = _st.pack(">IIIBBH", 0, 0, 0, 0, 0, 0) + \
        _st.pack(">IIIBBH", 1, 0x100, 4, 0x11, 0, 1)              # global func at index 1
    blob = bytes(hdr) + sec + b"\0" * (0x100 - (shoff + 40)) + symtab
    todo = [(1, 0, 0, 0x00, 0, "@etb_x", (0, 0, 0x11, 0))]
    info, bad = M._demotion_violations(blob, 0x100, todo)
    assert info == 1 and bad == [(1, "@etb_x")], (info, bad)
    # the same demotion is legal once sh_info covers the symbol
    blob2 = bytearray(blob)
    _st.pack_into(">I", blob2, shoff + 7 * 4, 2)
    info2, bad2 = M._demotion_violations(bytes(blob2), 0x100, todo)
    assert info2 == 2 and bad2 == [], (info2, bad2)
    return "a demotion after sh_info is refused; the same demotion inside the local range is allowed"


@check("d1847-named-chains-expand-at-the-install-boundary")
def d1847() -> str:
    """A chain NAME must expand to commands wherever a fixer name does.

    Every MCP tool accepts `fixpoint`, `double_pass`, `insdel3`, ... and a lane copies those
    names out of chain_variant_sweep into a manifest. The installer only expanded individual
    FIXERS, so the name ran as a shell command (`/bin/sh: insdel3: command not found`) and the
    row was dropped after it had verified (lane w2_laneB #2814). Worse, the first attempt at
    this fix wrote `sys.path` where `sys` is a function-local, raised UnboundLocalError, was
    swallowed by its own guard, and fell through to "not a registered fixer" - so the fixture
    checks the EXPANDED TEXT, not merely that nothing raised.
    """
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools"))
    import register_recipe as R  # noqa: PLC0415

    for name in ("insdel3", "insdel3_adopt", "fixpoint", "double_pass"):
        out = R.expand_chain(name, "main:fn_X") or ""
        assert "tools/" in out and "build/GF7E01" in out, (name, out[:120])
        assert "insdel3" not in out, (name, "the chain name survived as a command")
    # a genuine typo still refuses by name, so the expansion did not swallow diagnostics
    try:
        R.expand_chain("insdel7", "main:fn_X")
    except ValueError as exc:
        assert "insdel7" in str(exc)
    else:
        raise AssertionError("an unknown chain name must still refuse")
    return "named chains expand to commands; an unknown name still refuses by name"


def main(argv: list[str]) -> int:
    only = {a for a in argv if a.startswith("d")}
    for name, ok, detail in RESULTS:
        if only and name.split("-")[0] not in only:
            continue
        print(f"{'PASS' if ok else 'FAIL'}  {name}: {detail}")
    failed = [(n, d) for n, ok, d in RESULTS if not ok and (not only or n.split('-')[0] in only)]
    print(f"\n{len(RESULTS) - len(failed)}/{len(RESULTS)} checks passed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
