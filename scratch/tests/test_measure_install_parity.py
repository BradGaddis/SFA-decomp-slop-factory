#!/usr/bin/env python3
"""The measure verdict must equal the installer's verdict, including the cross-unit bar.

Two defects from the `w_small2` wave, both proven by the drain log
(`build/scratch/queue/drain.log`):

  (a) `drop main:stateBusy: object differs from retail: .sbss not in retail (4 B)`
      while the measure path said `ok=True ... extra_sections=[]`. `match.score` tested
      `if data` (section *bytes*) and a NOBITS section has none, so a 4-byte `.sbss` was
      invisible to `ok`, `extra_sections` and `promotable`. A file-scope tentative
      definition (`void (*lbl_80386640)(...)` instead of `extern`) put it there.

  (b) `drop m2:fn_6_3D84: defines lbl_6_rodata_570, which auto_03_00000000_rodata owns`
      while `unit_sections` said `sections match; relocations equal; defined symbols equal`.
      No single-object tool can see divided ownership, so the ownership preflights now run
      here too - and the drop itself turned out to be a *false* drop: `pool_sym` had already
      made that symbol UND, and the preflight read `obj_symbol_table` (which does not record
      definedness) as a definition. Both halves are tested.
"""
from __future__ import annotations

import tempfile
from pathlib import Path

import match as M
import unit_sections

ROOT = Path(__file__).resolve().parents[2]
FIX = ROOT / "scratch" / "work" / "w_tool3" / "fixtures"


def _prepared(unit: str, src: Path, compiler: str, flags: list[str]) -> dict:
    from handlers.lanes import prepare_candidate
    return prepare_candidate(unit, str(src), compiler, flags, "")


def check_extra_nobits_section_is_not_exact():
    """A 4-byte `.sbss` retail does not own is a drop, not a 100%."""
    out = _prepared("main:stateBusy", FIX / "stateBusy_sbss.c", "GC/1.2.5n", ["-O4,p"])
    assert out.get("built"), out.get("error")
    score = out["score"]
    assert ".sbss" in M.section_map(Path(out["obj"])), \
        "fixture no longer produces the .sbss it exists to prove"
    assert score["extra_sections"] == [".sbss"], \
        f"extra NOBITS section still invisible: {score['extra_sections']}"
    assert score["ok"] is False, \
        "score.ok still says the installer would take a unit with an unowned .sbss"
    assert score["promotable"] is False, score["promotable"]


def check_clean_candidate_still_exact():
    """The control: the same body with `extern` must stay exact, or the check is a wall."""
    out = _prepared("main:stateBusy", FIX / "stateBusy_clean.c", "GC/1.2.5n", ["-O4,p"])
    assert out.get("built"), out.get("error")
    score = out["score"]
    assert score["ok"] is True, (score["extra_sections"], score["pct"])
    assert score["extra_sections"] == [], score["extra_sections"]


def check_unit_sections_fails_the_sbss_candidate():
    """The tool's own exit code, not just the score dict."""
    import contextlib
    import io
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rc = unit_sections.one("main:stateBusy", str(FIX / "stateBusy_sbss.c"),
                               "GC/1.2.5n", ["-O4,p"], "")
    out = buf.getvalue()
    assert rc == 1, out
    assert ".sbss" in out, f"the reason must name the section:\n{out}"


def check_undefined_object_is_not_a_definition():
    """`obj_symbol_table` cannot tell a definition from a reference; nm can.

    This is the drain-side half of (b): `pool_sym` retargets the unit's private table at the
    module symbol and leaves it UND with its old OBJECT type. Treating that as a definition
    dropped a byte-exact unit for a symbol it does not define.
    """
    out = _prepared("m2:fn_6_3D84", FIX / "fn_6_3D84_clean.c", "GC/1.3",
                    ["-O4,p", "-sdata", "0", "-sdata2", "0"])
    assert out.get("built"), out.get("error")
    obj = Path(out["obj"])
    table = {name for name, _b, kind, _s in M.obj_symbol_table(obj) if kind == "OBJECT"}
    assert "lbl_6_rodata_570" in table, \
        "fixture no longer references the module rodata symbol it exists to prove"
    assert "lbl_6_rodata_570" not in M.defined_global_objects(obj), \
        "an undefined OBJECT reference is being reported as a definition"
    assert "lbl_6_rodata_570" not in M.defined_symbols(obj)


def check_ownership_preflight_passes_the_real_candidate():
    """The wave's fn_6_3D84 candidate is installable; no ownership check may veto it."""
    out = _prepared("m2:fn_6_3D84", FIX / "fn_6_3D84_clean.c", "GC/1.3",
                    ["-O4,p", "-sdata", "0", "-sdata2", "0"])
    assert out.get("built"), out.get("error")
    diff = unit_sections.cross_unit_diff("m2:fn_6_3D84", Path(out["obj"]))
    assert diff == [], diff


def check_ownership_preflight_catches_a_real_duplicate():
    """An object that DOES define another unit's symbol is refused, with the drain's words."""
    d = Path(tempfile.mkdtemp(prefix="dup-"))
    src = d / "dup.c"
    src.write_text("const unsigned char lbl_6_rodata_570[4] = {1, 2, 3, 4};\n"
                   "int dup_probe(void) { return lbl_6_rodata_570[0]; }\n")
    obj = d / "dup.o"
    ok, log = M.build(src, obj, "GC/1.3", ["-O4,p", "-sdata", "0", "-sdata2", "0"])
    assert ok, log
    assert "lbl_6_rodata_570" in M.defined_global_objects(obj), \
        "the fixture must genuinely define the symbol"
    diff = unit_sections.cross_unit_diff("m2:fn_6_3D84", obj)
    assert any("defines lbl_6_rodata_570, which auto_03_00000000_rodata owns" in x
               for x in diff), diff


def check_undefined_reference_is_reported():
    """A reference nothing in the tree defines is a link failure; say it here."""
    d = Path(tempfile.mkdtemp(prefix="undef-"))
    src = d / "u.c"
    src.write_text("extern int nowhere_symbol_9z;\n"
                   "int probe(void) { return nowhere_symbol_9z; }\n")
    obj = d / "u.o"
    ok, log = M.build(src, obj, "GC/1.3", ["-O4,p"])
    assert ok, log
    diff = unit_sections.cross_unit_diff("m2:fn_6_3D84", obj)
    assert any("needs nowhere_symbol_9z" in x for x in diff), diff


def check_lost_compiler_local_definition_is_reported():
    """A replacement that drops a `@N_addr` label retail owned breaks the link; name it."""
    d = Path(tempfile.mkdtemp(prefix="lost-"))
    src = d / "l.c"
    src.write_text("int probe_lost(void) { return 7; }\n")
    obj = d / "l.o"
    ok, log = M.build(src, obj, "GC/2.6", ["-O4,p"])
    assert ok, log
    retail = M.unit_paths("main", "auto_06_80219CA0_rodata")["retail"]
    assert any(s.startswith("@") for s in M.defined_symbols(retail)), \
        "fixture unit no longer owns a compiler-local label"
    diff = unit_sections.cross_unit_diff("main:auto_06_80219CA0_rodata", obj)
    assert any("replaces its split object but does not define @" in x for x in diff), diff


def check_failing_registered_post_does_not_abort_the_chain():
    """The installer runs the chain even when the registered post exits non-zero.

    `m2:fn_6_17F1C` registers `jumptable_sym.py`, which refuses until `pool_sym` has
    retargeted the unit's pool: at that point in the chain it exits 1 and the object is still
    correct a moment later. `_apply_post` returned early on that rc, so the measurement scored
    an object the installer accepts and called the unit "not installable" - the same
    measure-vs-install gap, one post step wide.
    """
    from handlers.lanes import prepare_candidate
    src = ROOT / "src" / "GF7E01" / "m2" / "fn_6_17F1C.c"
    assert src.is_file(), src
    out = prepare_candidate("m2:fn_6_17F1C", str(src), None, None, "")
    assert out.get("built"), out.get("error")
    assert any(x.startswith("unit_post_failed") for x in out["post"]), out["post"]
    assert out["score"]["ok"] is True, out["score"]
