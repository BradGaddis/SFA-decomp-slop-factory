#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import os
import re
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GF7E01",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.4"
config.objdiff_tag = "v3.8.2"
config.wibo_tag = "1.2.0"

# Toolchain installed under build/tools by tools/bootstrap.py.
config.dtk_path = Path("build/tools/bin/dtk")
config.objdiff_path = Path("build/tools/bin/objdiff-cli")
config.wrapper = Path("build/tools/bin/wibo")
config.compilers_path = Path("build/tools/compilers")
config.binutils_path = Path("build/tools/binutils")
# GC titles build with -multibyte, so sjiswrap is never invoked. The path is a
# documented placeholder to satisfy the template's build-graph contract.
config.sjiswrap_path = Path("build/tools/sjiswrap.exe")
# GC sources use -multibyte, so the Shift-JIS conversion rule is never needed.
config.shift_jis = False

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")
if args.map:
    config.ldflags.append("-mapunused")

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",
    "-use_lmw_stmw on",
    "-i include",
    f"-i build/{config.version}/include",
    # The shipped translation units were compiled against the SDK's own headers: the libc
    # directory for <stdarg.h>/<stdio.h> and each library directory for the private headers
    # those sources include by bare name ("__card.h", "OSPrivate.h"). Without them a
    # reconstructed SDK unit fails to compile in the real build while match.build (which now
    # passes the same set) reports it byte-exact.
    "-i include/libc",
    "-i src",
    "-i src/sdk",
    "-i src/sdk/gx",
    # ... and every other SDK library directory: AXFX's __axfx.h, MetroTRK's nube.h and the
    # rest are included by bare name from the reconstructed library sources.
    *(f"-i {d.as_posix()}" for d in sorted(Path("src/sdk").glob("*"))
      if d.is_dir() and any(d.glob("*.h"))),
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks runtime library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

# Compiler used for the main executable and the game's REL modules.
config.linker_version = "GC/2.6"


def _module_cflags(module: str, flags: list[str] | None) -> list[str] | None:
    """Flags every unit of a module needs, measured from that module's own objects.

    20-21 of mbg0/1/2's 104 files save registers with `bl _savegpr_N` and none use
    `stmw`/`lmw`, so the library was built with the stmw idiom off; every other module
    (including main, 795 stmw files) uses it. A per-unit override still wins, because a
    unit's own name in unit_flags.json is the more specific fact.
    """
    if flags and any(f.startswith("-use_lmw_stmw") for f in flags):
        return flags
    if module in ("mbg0", "mbg1", "mbg2"):
        return list(flags or []) + ["-use_lmw_stmw off"]
    return flags


def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


config.warn_missing_config = True
config.warn_missing_source = False

# Decompiled units are discovered from the source tree: a C file at
# src/GF7E01/<unit>.c takes the place of that unit's split assembly in the
# link. The file stem must be the dtk unit name (see build/GF7E01/asm).
def load_unit_flags() -> Dict[str, List[str]]:
    """Per-unit extra_cflags implied by the retail objects (tools/unit_flags.py)."""
    import json
    path = Path("config") / config.version / "unit_flags.json"
    if not path.is_file():
        return {}
    raw = json.loads(path.read_text())
    # Flags that take an argument must carry it: a bare -use_lmw_stmw/-schedule
    # is a hard compiler error. Normalize here so every producer of this file is
    # safe.
    out: Dict[str, List[str]] = {}
    for unit, flags in raw.items():
        # A manifest may carry a whole command line; repeating the defaults is a hard
        # compiler error and those units were verified against the defaults anyway.
        if "-nodefaults" in flags:
            # A manifest may record a whole command line. The defaults are already applied by
            # the build, so repeating them is a compiler error - but the *extra* include
            # paths and defines in that line are essential (SDK sources need include/libc).
            keep: list[str] = []
            i = 0
            while i < len(flags):
                tok = flags[i]
                if tok == "-i" and i + 1 < len(flags):
                    keep += [tok, flags[i + 1]]
                    i += 2
                    continue
                if tok.startswith("-D") or tok.startswith("-O"):
                    keep.append(tok)
                elif tok in ("-opt", "-sdata", "-sdata2", "-schedule", "-fp_contract",
                             "-inline", "-Cpp_exceptions", "-RTTI", "-enum", "-align") \
                        and i + 1 < len(flags):
                    # A full command line was recorded for this unit; these carry meaning the
                    # reduction must not drop (an SDK unit is byte-exact only with its -opt, and
                    # -sdata/-sdata2 decide the addressing mode).
                    keep += [tok, flags[i + 1]]
                    i += 2
                    continue
                i += 1
            out[unit] = keep
            continue
        normalized: List[str] = []
        i = 0
        while i < len(flags):
            flag = str(flags[i])
            normalized.append(flag)
            if flag in ("-use_lmw_stmw", "-use_lm_stmw", "-schedule") and (
                    i + 1 >= len(flags) or str(flags[i + 1]).startswith("-")):
                normalized.append("off" if flag == "-schedule" else "on")
            i += 1
        out[unit] = normalized
    return out


# mwcc answers "Unknown option" and exits 0 for anything outside this grammar, so an invalid
# -opt silently measures the default build. Fail here, at configure time, instead of scoring a
# unit against flags that were never applied.
OPT_SUBOPTIONS = {
    "off", "on", "all", "space", "speed", "display",
    "level", "cse", "nocse", "commonsubs", "nocommonsubs",
    "deadcode", "nodeadcode", "deadstore", "nodeadstore",
    "lifetimes", "nolifetimes", "loop", "noloop",
    "propagation", "nopropagation", "strength", "nostrength",
    "dead", "nodead", "peephole", "nopeephole", "schedule", "noschedule",
}


def validate_unit_flags(flags: Dict[str, List[str]]) -> None:
    # -opt takes a comma-separated list, so one token can carry several suboptions
    # (`-opt speed,level=3,nocommonsubs`). Validate every word through the same
    # checker the scoring tools use, or a bad tail is accepted at configure time and
    # only surfaces as a silently-default build later.
    from tools.match import check_flags

    bad = []
    for unit, tokens in flags.items():
        try:
            check_flags([str(t) for t in tokens])
        except ValueError as exc:
            bad.append(f"{unit}: {exc}")
    if bad:
        raise SystemExit("invalid Metrowerks -opt suboption(s) (mwcc exits 0 on these and "
                         "measures the default):\n  " + "\n  ".join(bad))


UNIT_FLAGS = load_unit_flags()


def merge_exception_rule(flags: Dict[str, List[str]]) -> List[str]:
    """Apply the configure-time extab rule: retail owns the tables => compile with them.

    `tools/unit_flags.py` writes this from the retail objects, but a generated file that
    nobody regenerates is exactly how 1,057 units / 1,024,936 B ended up on the hash gate
    with a missing `-Cpp_exceptions on` (540 symbols shifted). The rule is therefore
    derived here, on every configure, from the same function the writer uses - so the file
    can be stale without the image moving. Existing per-unit recipes are preserved; the
    flag is only added when absent.
    """
    from tools.unit_flags import derive

    try:
        derived = derive(Path("build") / config.version)
    except OSError:
        return []
    added: List[str] = []
    for unit, want in derived.items():
        have = flags.get(unit)
        if have is None:
            flags[unit] = list(want)
            added.append(unit)
        elif "-Cpp_exceptions" not in have:
            flags[unit] = list(have) + [f for f in want if f not in have]
            added.append(unit)
    return added


_EXC_ADDED = merge_exception_rule(UNIT_FLAGS)
if _EXC_ADDED:
    # Loud, because the JSON is the record and this is the safety net firing.
    print(f"configure: {len(_EXC_ADDED)} unit(s) own extab/extabindex but unit_flags.json "
          f"lacks -Cpp_exceptions on; derived it from the retail objects "
          f"(e.g. {', '.join(_EXC_ADDED[:3])})")
validate_unit_flags(UNIT_FLAGS)


def _escape_ninja_dollars(command: str) -> str:
    """Make a literal `$` survive both ninja and the shell.

    Metrowerks mangles file-scope statics as `_half$localstatic0$sqrtf__Ff`, so a data_extern
    post that names one contains `$`. Two expanders eat it: ninja treats `$l...` as a variable
    reference, and the shell then treats `$localstatic0` as an (empty) variable, so the tool
    received `_half` and reported "named symbol(s) _half, _three that the object does not
    define". Ninja's escape is `$$` and the shell's is single quotes, so each token containing
    a literal `$` is quoted and doubled. The `$python` placeholder dtk substitutes later is
    left alone.
    """
    out = []
    for token in command.split(" "):
        if "$" in token and not token.startswith("$python") and "'" not in token:
            token = "'" + token.replace("$", "$$") + "'"
        out.append(token)
    return " ".join(out)


def load_unit_post() -> Dict[str, str]:
    """Per-unit object post-processing commands (alignment, symbol renames)."""
    import json
    path = Path("config") / config.version / "unit_post.json"
    if not path.is_file():
        return {}
    raw = json.loads(path.read_text())
    # pool_sym requires the retail object; a registered entry written as
    # `pool_sym.py build/<ver>/src/<unit>.o` is expanded to name it explicitly instead of
    # failing the build (or, worse, silently skipping the retarget).
    from tools.pool_sym import augment_command

    return {key: _escape_ninja_dollars(augment_command(cmd)) for key, cmd in raw.items()}


def load_unit_post_after() -> Dict[str, str]:
    """Per-unit object post-processing that must run after the registered chain.

    Same shape as unit_post.json, different stage. See config/<ver>/unit_post_after.json
    and the `post_after` field of an install manifest.
    """
    import json
    path = Path("config") / config.version / "unit_post_after.json"
    if not path.is_file():
        return {}
    raw = json.loads(path.read_text())
    from tools.pool_sym import augment_command

    return {key: _escape_ninja_dollars(augment_command(cmd)) for key, cmd in raw.items()}


def load_extab_renames() -> Dict[str, List[str]]:
    import json
    path = Path("config") / config.version / "extab_rename.json"
    if not path.is_file():
        return {}
    raw = json.loads(path.read_text())
    # Flags that take an argument must carry it: a bare -use_lmw_stmw/-schedule
    # is a hard compiler error. Normalize here so every producer of this file is
    # safe.
    out: Dict[str, List[str]] = {}
    for unit, flags in raw.items():
        # A manifest may carry a whole command line; repeating the defaults is a hard
        # compiler error and those units were verified against the defaults anyway.
        if "-nodefaults" in flags:
            out[unit] = []
            continue
        normalized: List[str] = []
        i = 0
        while i < len(flags):
            flag = str(flags[i])
            normalized.append(flag)
            if flag in ("-use_lmw_stmw", "-use_lm_stmw", "-schedule") and (
                    i + 1 >= len(flags) or str(flags[i + 1]).startswith("-")):
                normalized.append("off" if flag == "-schedule" else "on")
            i += 1
        out[unit] = normalized
    return out


EXTAB_RENAMES = load_extab_renames()
UNIT_POST = load_unit_post()
UNIT_POST_AFTER = load_unit_post_after()


def load_unit_mw() -> Dict[str, str]:
    import json
    path = Path("config") / config.version / "unit_mw.json"
    if not path.is_file():
        return {}
    return json.loads(path.read_text())


UNIT_MW = load_unit_mw()


def discover_main_units() -> List[Object]:
    src_root = Path("src") / config.version
    if not src_root.is_dir():
        return []
    units = []
    # One source per unit: a stale .cp beside a .c would make the same stem appear twice.
    _cs = sorted(src_root.glob("*.c"))
    _have = {f.stem for f in _cs}
    sources = _cs + [f for f in sorted(src_root.glob("*.cp")) if f.stem not in _have]
    # A unit whose only faithful source is the ASSEMBLY the original developers wrote can carry a
    # `.s` next to the C sources: project.py already has an `as` rule and picks it by extension, but
    # discovery only globbed C/C++, so a hand-installed asm body was invisible to the build. That is
    # the install path for PROVEN asm (asm_allowed.json), where rewriting to C would be wrong.
    _have |= {f.stem for f in sources}
    sources += [f for f in sorted(src_root.glob("*.s")) if f.stem not in _have]
    # REL modules keep their sources beside the executable's, one directory per
    # module (src/GF7E01/m4/fn_8_16C.c). A REL source replaces that unit's split
    # assembly exactly as a main source does; the unit is resolved by name when
    # the module is linked, so the stem must be the module's split unit name.
    module_sources = []
    for sub in sorted(p for p in src_root.iterdir() if p.is_dir()):
        if sub.name in ("sdk", "include", "__pycache__"):
            continue
        if not (Path("config") / config.version / sub.name / "splits.txt").is_file():
            continue
        # One source per unit: if a unit has both, the .c wins.
        cs = sorted(sub.glob("*.c"))
        have = {f.stem for f in cs}
        module_sources += [(sub.name, f) for f in cs]
        module_sources += [(sub.name, f) for f in sorted(sub.glob("*.cp"))
                           if f.stem not in have]
        have |= {f.stem for f in cs}
        module_sources += [(sub.name, f) for f in sorted(sub.glob("*.s"))
                           if f.stem not in have]
    for cfile in sources:
        renames = EXTAB_RENAMES.get(cfile.stem)
        postprocess = None
        if renames:
            pairs = " ".join(renames)
            obj_path = f"build/{config.version}/src/{cfile.stem}.o"
            postprocess = f"&& $python tools/extab_rename.py {obj_path} {pairs}"
        if cfile.stem in UNIT_POST:
            postprocess = (postprocess or "") + f" && {UNIT_POST[cfile.stem]}"
        elif re.match(r"auto_\d+_[0-9A-Fa-f]+_(data|sdata|sdata2|rodata)$", cfile.stem):
            # A reconstructed data unit must lose mwcc's .comment (mwldeppc else
            # drops unreferenced symbols and repacks the section) and take the
            # retail alignment.
            obj_path = f"build/{config.version}/src/{cfile.stem}.o"
            postprocess = (postprocess or "") + (
                f" && $python tools/data_fix.py {obj_path} {cfile.stem}")
        # The structural retargets (private jump table, private pool constant) are
        # independent of the symbol renames above: a unit that needs an extab mapping can
        # also need its switch table retargeted, and appending autopost only ever keeps
        # the result when it does not make the object worse.
        if not re.match(r"auto_\d+_[0-9A-Fa-f]+_(data|sdata|sdata2|rodata)$", cfile.stem):
            obj_path = f"build/{config.version}/src/{cfile.stem}.o"
            # Undefined references an SDK source calls by their SDK names must become the names
            # the split defines; the retail object's relocations say what those are.
            retail_path = f"build/{config.version}/obj/{cfile.stem}.o"
            # WRAP the structural retargets in post_step. These tools exit non-zero when
            # there is nothing to do (link_alias: no alias to make; autopost: nothing to
            # retarget), and an UNWRAPPED `&&` step then fails the whole compile edge -
            # the object is already correct, but the build stops and the unit reads as
            # LINK-BAD. Measured: m4:fn_8_DE70 failed immediately after `autopost: 1
            # .comment record(s) taken`, with its object equal to retail. post_step treats
            # "unchanged object + non-zero" as "not applicable, continue", while still
            # stopping on a real partial edit.
            postprocess = (postprocess or "") + (
                f" && $python tools/post_step.py --object {obj_path} --name link_alias "
                f"-- $python tools/link_alias.py {obj_path} {retail_path}")
            # A reference to `A+4` where retail names the split label at that address
            # compares unequal to retail's relocation and cannot be expressed by a
            # symbol rename; the tool rewrites the entry, proves the address, keeps the
            # Metrowerks .comment symbol array in step with the symbol it appends, and
            # validates the result (text bytes, relocations, readelf, objdiff).
            postprocess = postprocess + (
                f" && $python tools/post_step.py --object {obj_path} "
                f"--name reloc_offset_alias -- "
                f"$python tools/reloc_offset_alias.py {obj_path} {retail_path}")
            postprocess = postprocess + (
                f" && $python tools/post_step.py --object {obj_path} --name autopost "
                f"-- $python tools/autopost.py {obj_path}")
            # THE POSTCONDITION. `post_step` skips a step that refuses an unchanged object, which
            # is what keeps a canonical chain alive - but it also let a REFUSED repair exit 0 and
            # record a wrong object as a clean build (auto_fn_800D6254_text .text 0xC0 vs 0xC8,
            # fn_801ACDB4 at 61% on 2026-12-07). Ninja then trusted those objects forever (source
            # mtime 2020 < object mtime), the green gate only looked green because the IMAGES were
            # leftovers, and the first forced relink shifted all 23 images because every REL is
            # built from main.elf. This step is cheap (two ELF reads) and fails the compile edge
            # the moment an object is not retail's, naming the section and the byte.
            postprocess = postprocess + (
                f" && $python tools/post_verify.py {obj_path} {retail_path} --quiet")
        if cfile.stem in UNIT_POST_AFTER:
            # `post_after` is the last writer by definition: a repair such as folding
            # retail's extab pair into an asm-only unit is undone by any later symtab pass.
            postprocess = (postprocess or "") + f" && {UNIT_POST_AFTER[cfile.stem]}"
        units.append(Object(
            Matching, cfile.stem, source=cfile.name,
            extra_cflags=UNIT_FLAGS.get(cfile.stem),
            mw_version=UNIT_MW.get(cfile.stem),
            postprocess=postprocess,
        ))
    # Units are namespaced per module (build/<node>/<module>/<unit>.o and the
    # "module:unit" object key), so _prolog/_epilog/_unresolved are only a
    # collision inside one module.
    seen = {u.name for u in units}
    module_seen: dict[str, set[str]] = {}
    for module, cfile in module_sources:
        stems = module_seen.setdefault(module, set())
        if cfile.stem in stems:
            sys.exit(f"duplicate object name {module}:{cfile.stem}")
        stems.add(cfile.stem)
        key = f"{module}:{cfile.stem}"
        units.append(Object(
            Matching, cfile.stem, source=cfile.name,
            src_dir=str(cfile.parent.relative_to(Path("."))),
            module=module,
            extra_cflags=_module_cflags(module, UNIT_FLAGS.get(key) or UNIT_FLAGS.get(cfile.stem)),
            mw_version=UNIT_MW.get(key) or UNIT_MW.get(cfile.stem),
            postprocess=(
                         (f" && $python tools/data_fix.py "
                          f"build/{config.version}/{module}/src/{cfile.stem}.o "
                          f"{cfile.stem}"
                          if re.match(r"auto_\d+_[0-9A-Fa-f]+_(data|sdata|sdata2|rodata)$",
                                      cfile.stem) else
                          (f" && {UNIT_POST[key]}" if key in UNIT_POST else ""))
                         # A registered data-unit post step (same-section relocation repoint,
                         # dtk symbol rename) still has to run after the automatic data_fix;
                         # the auto-unit branch above only supplies data_fix itself.
                         + (f" && {UNIT_POST[key]}"
                            if re.match(
                                r"auto_\d+_[0-9A-Fa-f]+_(data|sdata|sdata2|rodata)$",
                                cfile.stem)
                            and UNIT_POST.get(key) else "")
                         + ("" if re.match(
                             r"auto_\d+_[0-9A-Fa-f]+_(data|sdata|sdata2|rodata)$",
                             cfile.stem) else
                            f" && $python tools/link_alias.py "
                            f"build/{config.version}/{module}/src/{cfile.stem}.o "
                            f"build/{config.version}/{module}/obj/{cfile.stem}.o"
                            f" && $python tools/reloc_offset_alias.py "
                            f"build/{config.version}/{module}/src/{cfile.stem}.o "
                            f"build/{config.version}/{module}/obj/{cfile.stem}.o"
                            f" && $python tools/autopost.py "
                            f"build/{config.version}/{module}/src/{cfile.stem}.o")
                         + (f" && {UNIT_POST_AFTER[key]}" if key in UNIT_POST_AFTER else "")),
        ))
    return units


def discover_sdk_units() -> List[Object]:
    import json
    path = Path("config") / config.version / "sdk_units.json"
    if not path.is_file():
        return []
    objects = []
    for unit in json.loads(path.read_text()):
        postprocess = unit.get("postprocess")
        objects.append(Object(
            Matching, unit["unit"], source=unit["source"],
            src_dir=unit["src_dir"], mw_version=unit["mw_version"],
            cflags=unit["cflags"], postprocess=postprocess,
        ))
    return objects


SDK_UNITS = discover_sdk_units()

config.libs = [
    {
        "lib": "sdk",
        "mw_version": "GC/1.2.5n",
        "cflags": [
            "-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int",
            "-fp", "hardware", "-Cpp_exceptions", "off", "-maxerrors", "1",
            "-nosyspath", "-fp_contract", "on", "-str", "reuse", "-multibyte",
            "-O4,p", "-inline", "auto", "-D__GEKKO__", "-DSDK_REVISION=1",
            "-I-", "-Iinclude", "-Iinclude/libc", "-Isrc", "-ir", "src",
            "-cwd", "source",
        ],
        "progress_category": "sdk",
        "src_dir": "src/sdk",
        "objects": SDK_UNITS,
    },
    {
        "lib": "game",
        "mw_version": "GC/2.6",
        "cflags": cflags_base,
        "progress_category": "game",
        "src_dir": str(Path("src") / config.version),
        "objects": discover_main_units(),
    },
]

# Optional callback to adjust link order.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
config.progress_report_args = []
# Every per-function REL unit owns its own .text section. -strip_partial discards
# units that are only referenced from other modules, silently shrinking the module
# (m4 lost 0xFC and dependent RELs then failed to resolve those symbols).
config.rel_strip_partial = False

# The REL link runs with -sdata 0 -sdata2 0, which makes mwldeppc require the small-data
# output sections in the linker command file even when a module has none. Add them as
# zero-length sections; without this, every module whose ldscript dtk regenerates after a
# split fails to link.
try:
    import subprocess as _sp
    _sp.run([sys.executable, "tools/lcf_sdata.py", "--apply"], check=False,
            capture_output=True)
    # mwld aligns a section's start but not its end, so the linked image packed the
    # sections 4 or 8 bytes apart while retail's own link padded every section to 0x20
    # (every retail DOL section size and start is a multiple of 0x20). The ldscript dtk
    # generates from splits.txt cannot carry that: dtk needs the smaller `align:` to
    # accept splits that start mid-section. Raise the alignment in the generated DOL
    # linker script instead, which moves the sections to retail's addresses without
    # touching the split. Fails loudly: without it every section address after .init is
    # short and every REL's relocation addends are wrong.
    _align = _sp.run([sys.executable, "tools/lcf_align.py", "--apply"],
                     capture_output=True, text=True)
    if _align.returncode != 0:
        sys.exit("lcf_align failed: " + (_align.stderr.strip() or _align.stdout.strip()))
    # mwldeppc discards a section that is built from source, unreferenced inside its own
    # module, and absent from FORCEACTIVE. Retail objects are exempt because dtk marks
    # them, so a unit reconstructed as a leaf function silently disappears and the whole
    # image shifts - that is how four 8-byte stubs cost 0x20 bytes. Listing every global
    # text symbol a module's objects define is what the original link did implicitly.
    _sp.run([sys.executable, "tools/forceactive.py", "--apply"], check=False,
            capture_output=True)
except Exception:
    pass

def _elf_sections(path: Path) -> set[str]:
    """Section names of a 32-bit ELF, without spawning objdump."""
    import struct
    try:
        data = path.read_bytes()
    except OSError:
        return set()
    if data[:4] != b"\x7fELF" or data[4] != 1:
        return set()
    order = ">" if data[5] == 2 else "<"
    try:
        (shoff,) = struct.unpack_from(order + "I", data, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from(order + "HHH", data, 0x2E)
        heads = [struct.unpack_from(order + "IIIIIIIIII", data, shoff + i * shentsize)
                 for i in range(shnum)]
        name_off, _t, _f, _a, off, size = heads[shstrndx][:6]
    except struct.error:
        return set()
    strtab = data[off:off + size]
    out = set()
    for h in heads:
        end = strtab.find(b"\0", h[0])
        out.add(strtab[h[0]:end if end >= 0 else len(strtab)].decode("latin-1"))
    return out


def _strip_comment(config) -> None:
    """Drop `.comment` from the split objects named in config/GF7E01/strip_comment.json.

    MWCC's `.comment` is a parallel array to `.symtab` and mwldeppc reads it. One split
    object (OSSync.o) makes the linker spin forever at 99% CPU with a 0-byte output, and
    delta-debugging the real 4,919-entry response file showed it needs a second object
    (auto_00_80003100_init.o) present to trigger. The array matches its own symbol table,
    so this is a linker bug rather than a malformed object; `.comment` is not loaded, so
    dropping it cannot change the image.
    """
    import json as _json
    import subprocess as _sp
    conf = Path("config") / config.version / "strip_comment.json"
    if not conf.is_file():
        return
    try:
        units = _json.loads(conf.read_text()).get("strip") or []
    except Exception:
        return
    objcopy = Path("build") / "tools" / "binutils" / "powerpc-eabi-objcopy"
    for unit in units:
        obj = Path("build") / config.version / "obj" / f"{unit}.o"
        if not obj.is_file():
            continue
        # objcopy rewrites the file - new mtime, same bytes - whenever it is asked, and this
        # object is an input of the main.elf link. Running it on an object that no longer has
        # a .comment therefore relinked the whole image (5.5 s measured, minutes under swap)
        # on *every* configure, i.e. once per install chunk, with nothing to gain.
        if ".comment" not in _elf_sections(obj):
            continue
        if _sp.run([str(objcopy), "--remove-section", ".comment", str(obj)],
                   capture_output=True).returncode == 0:
            print(f"strip_comment: {unit}.o", flush=True)


def _private_wibo() -> None:
    """Point every generated wibo invocation at a per-process TMPDIR wrapper.

    wibo's GetTempFileNameA collides when concurrent processes share one TMPDIR. The
    compile path already got a per-worker directory; the link path did not, and four
    concurrent mwldeppc links were measured at 15-62 minutes for a ~1-minute step with
    main.dol never rewritten, so a wave that only wanted to read the gate waited behind
    orphaned linkers. patch build.ninja rather than config.wrapper: the wrapper script
    still needs the pinned artifact that `build tools` downloads.
    """
    ninja = Path("build.ninja")
    if not ninja.is_file():
        return
    text = ninja.read_text()
    if "tools/wibo_private.sh" in text:
        return
    patched = text.replace("build/tools/bin/wibo ", "tools/wibo_private.sh ")
    if patched == text:
        return
    # ninja re-runs this generator while it reads build.ninja. A truncating write made two
    # image proofs fail at different "build.ninja:<line>: lexing error" locations even though
    # the file parsed cleanly afterwards; publish the complete file in one rename.
    tmp = ninja.with_name(f"{ninja.name}.tmp.{os.getpid()}")
    tmp.write_text(patched)
    os.replace(tmp, ninja)


if args.mode == "configure":
    generate_build(config)
    _private_wibo()
    _strip_comment(config)
    # A registered post recipe is configuration. If it cannot run, the build fails on the
    # object it names - thousands of edges later, on a unit that is not the one the log
    # blames (`skipped main:fn_801A48D4: breaks the build` was really
    # auto_fn_8003BF68_text's recipe, and cost a session). Warn with the unit's name here;
    # the exact place to refuse is the install, which judges the object verify() just built.
    try:
        import post_recipe_check as _prc
        _recipe_bad = _prc.check_all()
        if _recipe_bad:
            print(f"configure: {len(_recipe_bad)} registered post recipe(s) cannot run on "
                  f"the object they name; a rebuild of those units will fail:")
            for _line in _recipe_bad[:8]:
                print("  " + _line)
            if len(_recipe_bad) > 8:
                print(f"  ... and {len(_recipe_bad) - 8} more")
    except Exception as _exc:  # noqa: BLE001 - a warning must never become the failure
        print(f"configure: post recipe check skipped ({_exc})")
elif args.mode == "progress":
    calculate_progress(config)
    # The dtk report above is generated by objdiff over build/<ver>/report.json, and that file can
    # go stale or fail to rebuild (a single unreadable object aborts the whole report), in which
    # case every module prints as 0 % and "All" understates the project by ~9 points. The database
    # is the record of what is installed, so print its numbers underneath as the authoritative
    # reading rather than letting a broken report be the only answer.
    try:
        import sqlite3 as _sq
        from pathlib import Path as _P
        _db = _P(__file__).resolve().parent / "scratch" / "data" / "project.db"
        _c = _sq.connect(f"file:{_db}?mode=ro", uri=True)
        _tot, _mat = _c.execute(
            "SELECT COALESCE(SUM(text_size),0), "
            "COALESCE(SUM(CASE WHEN status='matched' THEN text_size END),0) FROM unit").fetchone()
        _dol = _c.execute(
            "SELECT COALESCE(SUM(text_size),0), "
            "COALESCE(SUM(CASE WHEN status='matched' THEN text_size END),0) "
            "FROM unit WHERE module='main'").fetchone()
        _mod = (_tot - _dol[0], _mat - _dol[1])
        print()
        print("From the project database (authoritative):")
        print(f"  All:     {100.0 * _mat / _tot:6.2f}%  {_mat:,} / {_tot:,} code bytes")
        print(f"  DOL:     {100.0 * _dol[1] / _dol[0]:6.2f}%  {_dol[1]:,} / {_dol[0]:,}")
        print(f"  Modules: {100.0 * _mod[1] / _mod[0]:6.2f}%  {_mod[1]:,} / {_mod[0]:,}")
    except Exception as _exc:  # noqa: BLE001
        print(f"  (database summary unavailable: {_exc})")
else:
    sys.exit("Unknown mode: " + args.mode)
