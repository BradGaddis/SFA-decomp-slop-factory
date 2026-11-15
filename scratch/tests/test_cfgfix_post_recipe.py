#!/usr/bin/env python3
"""A registered post recipe must be able to run; that is build configuration, not a body.

The defect this pins
--------------------
Two recipes registered for `auto_fn_8003BF68_text` / `auto_fn_80124E20_text` are

    tools/data_extern.py build/GF7E01/src/<unit>.o --sym NAME=NAME

`data_extern` refused every `--sym`-only call with exit 2 (`no --section given`) since
4e2bb24, so *any* rebuild of those two main-DOL objects failed. A drain staged 11 verified
units, the gate died in the first two edges of the image, `install_recursive` bisected the
batch to a single unit and reported

    skipped main:fn_801A48D4: breaks the build

which names the one unit that was not at fault. The "172 units" in the same log were the
tail of configure's ordinary `Missing configuration` output - source-less split units, one
line each on every configure - not a staging failure at all. `check_a_staged_module_unit_is_
registered` pins that: a source in `src/<ver>/<module>/` is registered, always was.

Evidence that a recipe is configuration and not a body
------------------------------------------------------
`post_recipe_check.check_all()` judges every registered recipe against the object it names
in ~0.1 s. It reported 52 unrunnable recipes before this fix and 0 after; the two that were
not already-externed objects were these. `data_extern` also had to stop failing when it is
re-run on an object it already processed: ninja reruns the whole post chain on every
recompile, and a check that can only see post-processed objects would otherwise report
every recipe that ever worked.
"""
from __future__ import annotations

import importlib.util
import shutil
import sys
import tempfile
from pathlib import Path

import data_extern
import post_recipe_check

ROOT = post_recipe_check.ROOT

SYM_ONLY_RECIPES = (
    ("auto_fn_8003BF68_text", "auto_07_802268EC_data=auto_07_802268EC_data"),
    ("auto_fn_80124E20_text", "auto_11_80386C20_sdata2=auto_11_80386C20_sdata2"),
)


def _object_for(unit: str) -> Path:
    """The object a recipe names, or the retail object if the tree has no source object.

    The failure is in target resolution, so either object exercises it - but prefer the one
    the build actually compiles when it is present.
    """
    src = ROOT / "build" / "GF7E01" / "src" / f"{unit}.o"
    if src.is_file():
        return src
    retail = ROOT / "build" / "GF7E01" / "obj" / f"{unit}.o"
    assert retail.is_file(), f"neither src/ nor obj/ object for {unit}"
    return retail


def check_a_sym_only_recipe_is_not_refused():
    """The exact call in unit_post.json: exit 2 before the fix, 0 after."""
    for unit, pair in SYM_ONLY_RECIPES:
        obj = _object_for(unit)
        rc = data_extern.main([str(obj), "--sym", pair, "--dry-run"])
        assert rc == 0, f"{unit}: data_extern refused --sym-only recipe (rc={rc})"


def check_the_registered_recipes_of_the_two_poisoned_units_are_runnable():
    problems = post_recipe_check.check_units(
        [{"unit": f"main:{u}", "post": f"$python tools/data_extern.py "
          f"build/GF7E01/src/{u}.o --sym {p}"} for u, p in SYM_ONLY_RECIPES])
    assert problems == [], problems


def check_every_registered_recipe_in_the_tree_is_runnable():
    """2577 recipes, ~0.1 s: the check that makes a broken recipe a configure-time fact.

    Every problem names its unit, and every one is printed: truncating the list to 20 hid the
    unit a later fix was about (a recipe that cannot run is usually one of the last rows).
    """
    problems = post_recipe_check.check_all()
    assert problems == [], "\n".join(problems)


def check_rerunning_a_recipe_on_an_already_processed_object_is_not_an_error():
    """ninja reruns the whole post chain on every recompile; the second run must be a no-op."""
    src = ROOT / "build" / "GF7E01" / "obj" / "auto_07_802268EC_data.o"
    assert src.is_file(), src
    work = Path(tempfile.mkdtemp(prefix="cfgfix_"))
    try:
        obj = work / "d.o"
        shutil.copyfile(src, obj)
        argv = [str(obj), "--section", ".data=lbl_99", "--sym", "jumptable_802268EC=lbl_99"]
        assert data_extern.main(argv) == 0, "first run refused the retarget"
        before = obj.read_bytes()
        assert data_extern.main(argv) == 0, "second run is not idempotent"
        assert obj.read_bytes() == before, "second run rewrote an already-retargeted object"
    finally:
        shutil.rmtree(work, ignore_errors=True)


def check_a_recipe_that_can_do_nothing_still_fails_loudly():
    """The idempotence rule must not swallow a genuinely wrong section argument."""
    obj = ROOT / "build" / "GF7E01" / "obj" / "auto_fn_8003BF68_text.o"
    assert obj.is_file(), obj
    work = Path(tempfile.mkdtemp(prefix="cfgfix_"))
    try:
        copy = work / "t.o"
        shutil.copyfile(obj, copy)
        # .text still holds allocated bytes and nothing in it is named by --sym.
        rc = data_extern.main([str(copy), "--section", ".text=lbl_99", "--sym",
                               "lbl_absent=lbl_99", "--dry-run"])
        assert rc == 2, f"a wrong --section must fail loudly, got rc={rc}"
    finally:
        shutil.rmtree(work, ignore_errors=True)


def check_a_manifest_recipe_that_cannot_run_is_refused_before_the_build():
    """The install-time form: judge the object verify() produced, not the previous build."""
    obj = ROOT / "build" / "GF7E01" / "obj" / "auto_fn_8003BF68_text.o"
    assert obj.is_file(), obj
    work = Path(tempfile.mkdtemp(prefix="cfgfix_"))
    try:
        proxy = work / "main__fake.o"
        shutil.copyfile(obj, proxy)
        recipe = ("$python tools/data_extern.py build/GF7E01/src/fake.o "
                  "--section .text=lbl_9 --sym lbl_absent=lbl_9")
        problems = post_recipe_check.check_recipe("main:fake", recipe, proxy,
                                                 prefer_proxy=True)
        assert len(problems) == 1, problems
        assert problems[0].startswith("main:fake:"), problems[0]
        assert "cannot run" in problems[0], problems[0]
        # ... and the same recipe is fine when the proxy has nothing left to redirect.
        good = work / "main__good.o"
        shutil.copyfile(ROOT / "build" / "GF7E01" / "obj" / "auto_07_802268EC_data.o", good)
        assert post_recipe_check.check_recipe(
            "main:good", "$python tools/data_extern.py build/GF7E01/src/good.o "
            "--section .data=lbl_9 --sym jumptable_802268EC=lbl_9", good,
            prefer_proxy=True) == []
    finally:
        shutil.rmtree(work, ignore_errors=True)


def check_a_staged_module_unit_is_registered():
    """Registration is by path: `src/<ver>/<module>/<unit>.c` + that module's splits.txt.

    Run hermetically (a temp root with configure's relative layout), so it never touches the
    real src/ tree or build.ninja while a drain is building.
    """
    work = Path(tempfile.mkdtemp(prefix="cfgfix_reg_"))
    old = Path.cwd()
    try:
        (work / "src" / "GF7E01" / "mbg0").mkdir(parents=True)
        (work / "config" / "GF7E01" / "mbg0").mkdir(parents=True)
        # configure.py is imported from its real path but reads its roots relatively; give the
        # temp root the same `tools/` it would run post helpers from, so importing it cannot
        # report a missing helper as a side effect.
        (work / "tools").symlink_to(ROOT / "tools", target_is_directory=True)
        (work / "build" / "GF7E01").mkdir(parents=True)
        (work / "src" / "GF7E01" / "mbg0" / "fn_19_8580.c").write_text("int x;\n")
        (work / "config" / "GF7E01" / "mbg0" / "splits.txt").write_text("")
        os_chdir(work)
        units = _configure_module().discover_main_units()
        keys = {(u.options.get("module"), u.name) for u in units}
        assert ("mbg0", "fn_19_8580") in keys, keys
    finally:
        os_chdir(old)
        shutil.rmtree(work, ignore_errors=True)


def check_a_module_source_without_a_split_is_not_registered():
    """The only condition on registration: the module must have a splits.txt."""
    work = Path(tempfile.mkdtemp(prefix="cfgfix_reg2_"))
    old = Path.cwd()
    try:
        (work / "src" / "GF7E01" / "mbg0").mkdir(parents=True)
        (work / "tools").symlink_to(ROOT / "tools", target_is_directory=True)
        (work / "build" / "GF7E01").mkdir(parents=True)
        (work / "src" / "GF7E01" / "mbg0" / "fn_19_8580.c").write_text("int x;\n")
        os_chdir(work)
        units = _configure_module().discover_main_units()
        assert [u for u in units if u.name == "fn_19_8580"] == [], \
            "a module without splits.txt must not contribute objects"
    finally:
        os_chdir(old)
        shutil.rmtree(work, ignore_errors=True)


def os_chdir(path: Path) -> None:
    import os
    os.chdir(path)


def _configure_module():
    """Import configure.py without letting it configure anything.

    `configure.py` only writes in its `if args.mode == "configure"` branch, so importing it
    (with argv patched) exposes the same discovery function the build uses.
    """
    saved = sys.argv
    sys.argv = [str(ROOT / "configure.py")]
    added = str(ROOT) not in sys.path
    if added:
        sys.path.insert(0, str(ROOT))
    try:
        spec = importlib.util.spec_from_file_location("cfgfix_configure",
                                                      ROOT / "configure.py")
        mod = importlib.util.module_from_spec(spec)
        sys.modules["cfgfix_configure"] = mod
        spec.loader.exec_module(mod)
        return mod
    finally:
        sys.argv = saved
        sys.modules.pop("cfgfix_configure", None)
        if added and str(ROOT) in sys.path:
            sys.path.remove(str(ROOT))
