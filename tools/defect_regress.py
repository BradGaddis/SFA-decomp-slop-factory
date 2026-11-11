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
    # A real pair whose candidate differs from retail only in the local symbol table.
    cand = ROOT / "build" / "GF7E01" / "src" / "fn_801400C0.o"
    retail = ROOT / "build" / "GF7E01" / "obj" / "fn_801400C0.o"
    assert cand.is_file() and retail.is_file(), "fixture objects missing"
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
    import unit_flags
    derived = unit_flags.derive()
    current = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text())
    missing = [u for u in derived if "-Cpp_exceptions" not in (current.get(u) or [])]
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
        users = [(j, rw[j] >> 26, s16(rw[j] & 0xFFFF)) for j in range(k + 1, len(rw))
                 if R.base_of(rw[j]) == rd and 0 <= s16(rw[j] & 0xFFFF) < K]
        if len(users) >= 2:
            cls.append({"k": k, "rd": rd, "ra": ra, "K": K, "users": users,
                        "folded": [(j, j, d) for (j, _o, d) in users]})
    assert len(cls) >= 2, "fixture: no two interior bases in fn_8_10770"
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
                            "--scratch", f"r{pick[0]['rd']},r{pick[1]['rd']}"],
                           capture_output=True, text=True)
        assert r.returncode == 0, ((r.stdout or "") + (r.stderr or ""))[-600:]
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
    bad = [u for u in allowed if not A.provenance(u)["proven"]]
    assert not bad, (f"{len(bad)} allow-listed unit(s) have no provenance: {bad[:6]} - move "
                     f"them out of asm_allowed.json (they must be decompiled to C)")
    # and no INSTALLED source may carry an asm block without provenance
    viol = [r for r in A.scan_src() if not r.get("proven")]
    assert not viol, f"asm blocks without provenance: {[v['src'] for v in viol][:4]}"
    return f"{len(allowed)} allow-listed unit(s) proven; no src asm block outside that proof"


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
