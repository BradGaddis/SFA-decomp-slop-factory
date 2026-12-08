#!/usr/bin/env python3
"""Install a batch of finished units through the full gate, in one command.

Every promotion must pass the same chain, in this order, and stop at the first
failure with a one-line reason:

    sources copied  ->  instruments set  ->  dtk split  ->  configure  ->  ninja
    ->  23-file hash gate  ->  faithfulness gate

Doing that by hand is where discipline leaks: a per-unit score can be green while
the linked bytes move, and a source that compiles can silently shift hundreds of
symbols. This is the only path a unit should take into the tree.

A manifest is a JSON list of unit descriptors:

    [
      {"unit": "fn_8014DD04", "src": "/var/tmp/dsp/fn_8014DD04.c",
       "compiler": "GC/1.2.5n", "flags": ["-Iinclude", "-Iinclude/libc", "-Isrc"],
       "post": "$python tools/strpool_extern.py build/.../x.o lbl_80269C70"}
    ]

    python3 tools/install_units.py --manifest m.json --check     # no writes
    python3 tools/install_units.py --manifest m.json --apply     # install + gate
"""
from __future__ import annotations

import argparse
import copy
import json
import os
import re
import shutil
import signal
import subprocess
import threading
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01"
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import config_gate as _GATE  # noqa: E402
VERSION = "GF7E01"


def run(cmd: list[str] | str, check: bool = True) -> subprocess.CompletedProcess:
    p = subprocess.run(cmd, cwd=ROOT, shell=isinstance(cmd, str),
                       capture_output=True, text=True)
    if check and p.returncode != 0:
        raise SystemExit(f"FAILED: {cmd if isinstance(cmd, str) else ' '.join(cmd)}\n"
                         f"{p.stdout[-2000:]}{p.stderr[-2000:]}")
    return p


def load_manifest(path: Path) -> list[dict]:
    """A manifest as a LIST of rows, from either shape the tree actually writes.

    DEFECT #1008: `install_units.py --check` on `{"rows": [...]}` - the shape
    tools/factory emits in scratch/work/factory_installable/manifest.json - died with
    `AttributeError: 'str' object has no attribute 'get'` inside expand_clusters, because the
    dict was iterated as if it were the list. The two shapes are both ours; accept both and
    refuse anything else with a message that says what was found.
    """
    data = json.loads(path.read_text())
    if isinstance(data, list):
        rows = data
    elif isinstance(data, dict):
        for key in ("rows", "entries", "manifests"):
            if isinstance(data.get(key), list):
                rows = data[key]
                break
        else:
            # A single row, or a wrapper we do not know. A row is recognisable by the keys a
            # manifest entry has to carry.
            if {"unit", "src", "cluster"} & set(data):
                rows = [data]
            else:
                raise ValueError(
                    f"manifest {path}: a JSON dict with keys {sorted(data)[:8]} is not a "
                    f"manifest; expected a list of rows, or {{'rows': [...]}}, where each row "
                    f"is {{'unit': 'module:name', 'src': path, 'compiler': ..., 'flags': [...]}}")
    else:
        raise ValueError(f"manifest {path}: expected a JSON list of rows, got "
                         f"{type(data).__name__}")
    bad = [i for i, r in enumerate(rows) if not isinstance(r, dict)]
    if bad:
        raise ValueError(f"manifest {path}: rows {bad[:5]} are not objects; each row must be "
                         f"{{'unit': ..., 'src': ...}} (a bare string is not a row)")
    return rows


def load(path: Path) -> dict:
    return json.loads(path.read_text()) if path.is_file() else {}


def write_if_changed(path: Path, text: str) -> bool:
    """Write only when the bytes differ.

    Every file this tool rewrites (the three config manifests, every snapshotted source) is
    an input of the build: a write that reproduces the same bytes still moves the mtime, and
    an mtime is a rebuild. restore() used to rewrite all of them unconditionally, so a
    rollback recompiled the whole batch it had just rolled back, and stage() did the same
    for a source a bisect re-staged with identical bytes - which is every bisect round.
    """
    if path.is_file():
        try:
            if path.read_text(errors="surrogateescape") == text:
                return False
        except OSError:
            pass
    path.write_text(text)
    return True


def save(path: Path, data: dict) -> None:
    write_if_changed(path, json.dumps(data, indent=1, sort_keys=True) + "\n")


def _merge_config(path: Path, loaded: dict, now: dict) -> None:
    """Write OUR changes onto the file as it is NOW (defect #1234).

    `stage()` reads the four config files once and used to `save()` the whole dict, so every key
    another process changed after that read was silently reverted. Only the keys THIS process
    changed (relative to the snapshot it loaded) are applied, onto a fresh read of the file.
    """
    try:
        fresh = load(path)
    except Exception:  # noqa: BLE001 - an unreadable file is replaced by our own view
        fresh = {}
    changed = {k: v for k, v in now.items() if loaded.get(k) != v}
    removed = [k for k in loaded if k not in now]
    if not changed and not removed:
        return
    for k, v in changed.items():
        fresh[k] = v
    for k in removed:
        fresh.pop(k, None)
    save(path, fresh)


def _with_module_flags(module: str, flags) -> list[str]:
    """Add the module's addressing model when the manifest did not choose one.

    `flags` must be a LIST OF TOKENS. Manifests are written by every wave and two spellings
    arrive: `["-O4,p"]` and `"-O4,p"`. `list("-O4,p")` is `['-','O','4',',','p']`, which is not
    five flags - it is five single-character arguments, and MWCC rejects every one of them. Five
    w_inl units were registered that way by a rejected install and could never compile:

        auto_fn_8001D968_text, auto_fn_800ACDE8_text, fn_80194D08, fn_801952E4, fn_801A1B3C
        -> ['-', 'O', '4', ',', 'p']

    The whole batch then failed with `does not compile`, which reads like a body defect and was
    actually a manifest serialisation difference. Split a string into whitespace-separated
    tokens here, once, so no caller has to know which spelling a wave chose.
    """
    import match as _M  # noqa: PLC0415
    if isinstance(flags, str):
        flags = flags.split()
    out = []
    for f in (flags or []):
        if not isinstance(f, str):
            raise TypeError(f"flag {f!r} is not a string")
        out.extend(f.split())
    # A pragma is a SINGLE quoted argument in the build (`-pragma "cats off"`). Splitting a
    # manifest's flag string on whitespace turns it into `-pragma`, `cats`, `off`, and MWCC
    # then reads the bare `off` as an input file:
    #   Specified file 'off' not found  -> "does not compile"
    # Measured on m4:fn_8_2B138, whose body measured 100% in the MCP path (which keeps the
    # token intact) and could never install. Re-glue exactly one on/off value.
    glued: list[str] = []
    k = 0
    while k < len(out):
        if out[k] == "-pragma" and k + 2 < len(out) and out[k + 2] in ("on", "off"):
            # The pragma VALUE is one argv element (`-pragma`, `cats off`), not three and not
            # one merged "-pragma cats off" (MWCC: "Unknown option 'pragma cats off'").
            glued.append("-pragma")
            glued.append(f"{out[k + 1]} {out[k + 2]}")
            k += 3
            continue
        glued.append(out[k])
        k += 1
    out = glued
    # One rule, one place: `match.with_module_flags` decides which of the module's build
    # facts the caller already stated. The copy here used to return early on `-sdata` and
    # therefore dropped `-use_lmw_stmw off` for mbg0/1/2 - the same trap that made a lane
    # measure a phantom improvement on a body whose shipped form uses `bl _savegpr_N`.
    return _M.with_module_flags(module, out)



def stage(units: list[dict], check: bool) -> list[str]:
    problems = []
    src_root = ROOT / "src" / VERSION
    mw, flags, post = load(CONF / "unit_mw.json"), load(CONF / "unit_flags.json"), load(CONF / "unit_post.json")
    # DEFECT #1234: stage() loaded these four files once and wrote the WHOLE dict back at the
    # end, so a concurrent landing (or a lane repairing a recipe) had its edit silently
    # reverted by a process that started before it. Remember the snapshot and merge only our
    # own keys onto whatever is on disk at write time.
    _snapshot = {"unit_mw.json": copy.deepcopy(mw),
                 "unit_flags.json": copy.deepcopy(flags),
                 "unit_post.json": copy.deepcopy(post)}
    post_after = load(CONF / "unit_post_after.json")
    for u in units:
        src = Path(u["src"])
        if not src.is_file():
            problems.append(f"{u['unit']}: source missing {src}")
            continue
        # A unit named "m4:fn_8_16C" belongs to REL module m4 and lives in that
        # module's source directory; the extension is kept so C++ units stay .cp.
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "", u["unit"]
        # The SDK lane (config/<ver>/sdk_units.json) already provides the sdk_* units;
        # a second source with the same name is a duplicate object.
        if stem.startswith("sdk_"):
            # Not a problem, just not ours to install.
            continue
        # A manifest may key a main-executable unit as "main:fn_X" (tools/manifest_resolve.py
        # strips the prefix, but a wave writing its own manifest often does not). stage()
        # copied such a source into src/GF7E01/main/ while verify() looked for src/GF7E01/,
        # so every unit of that batch failed as "does not compile" with the file present.
        dest = (src_root / module if module not in ("", "main") else src_root) / f"{stem}{unit_ext(src)}"
        # configure.py reads a main unit's compiler and flags by *stem*
        # (`UNIT_MW.get(cfile.stem)`) and a module unit's by `module:stem`. Recording
        # `main:fn_X` therefore sets a key nothing reads: verify() compiles with the
        # manifest's compiler while the build compiles with the default (GC/2.6 and no
        # extra flags), and the two disagree only in the linked image. One unit in a
        # measured batch (fn_801A7298) verified at 100% and then failed the link with
        # "Small data relocation (109) ... be in a small data section but is in .bss",
        # because the build object was GC/2.6 without its `-sdata 0` recipe. Write both
        # spellings for a main unit so the recipe cannot be lost between the two readers.
        keys = {u["unit"]}
        if module in ("", "main"):
            keys.add(stem)
        if u.get("compiler"):
            for key in keys:
                mw[key] = u["compiler"]
        if u.get("flags"):
            # A manifest's flags REPLACE the registered recipe, so a REL unit that names any flag
            # loses the module's memory model and the link dies with
            #   Small data relocation (109) in function 'fn_7_6150' ... requires that symbol
            #   'lbl_7_data_954' be in a small data section but is in .data
            # preflight measures through handlers.lanes, which re-adds them; the build does not,
            # which is why the unit verified and then failed the link. Apply the same rule here.
            staged_flags = _with_module_flags(module if module not in ("", "main") else "main",
                                              u["flags"])
            # The BUILD's flags must carry the same -Cpp_exceptions inference as
            # prepare_candidate/unit_sections. A .cp/.cpp row without an exceptions flag is
            # otherwise compiled by build_like_install's default retry with `-Cpp_exceptions on`,
            # which CREATES 8 B .extab + 12 B .extabindex when retail owns neither - the drain
            # then drops a byte-exact unit as "extra=['extab','extabindex']" (lane73b's
            # fn_8_3258C, after unit_sections had called it 100 %).
            _owns = False
            try:
                import match as _M  # noqa: PLC0415
                _retail = _M.unit_paths(module if module not in ("", "main") else "main",
                                        stem)["retail"]
                _have = _M.section_bytes(_retail) if _retail.is_file() else {}
                _owns = "extab" in _have or "extabindex" in _have
            except Exception:  # noqa: BLE001 - no retail object is not a reason to skip staging
                _owns = False
            if _owns and any(str(f).strip() == "off" for f in staged_flags):
                # DEFECT #1023: verification retries a row with `-Cpp_exceptions on` whenever
                # retail owns the tables (match.build_like_install), but the build used the
                # manifest's EXPLICIT `off`, so the object lost its 8 B .extab + 12 B
                # .extabindex and the image moved - `main:auto_fn_80029178_text` measured
                # ok:true/pct 100 and then failed the link on a byte-exact body. A row may not
                # ask the build for a flag that deletes sections the retail object owns; the
                # verification measurement would be describing a different object.
                # ...and remove the flag TOGETHER WITH ITS ARGUMENT, positionally. The old
                # line dropped every token equal to "off", which for `-use_lmw_stmw off`
                # deleted the flag's argument and left a bare `-use_lmw_stmw`:
                #   ### mwcceppc.exe Usage Error: Argument(s) expected
                #   #   while parsing option '-use_lmw_stmw'
                # main:auto_fn_800110F0_text was dropped as "does not compile" for exactly that,
                # after verifying object-exact with the same flags in the manifest (defect: the
                # same class as #1029, which was fixed in prepare_candidate only).
                _clean: list[str] = []
                _skip = 0
                for _i, _f in enumerate(staged_flags):
                    if _skip:
                        _skip -= 1
                        continue
                    if str(_f).strip() == "-Cpp_exceptions":
                        if (_i + 1 < len(staged_flags)
                                and str(staged_flags[_i + 1]).strip() in ("on", "off")):
                            _skip = 1
                        continue
                    _clean.append(_f)
                staged_flags = [*_clean, "-Cpp_exceptions", "on"]
            if not any("Cpp_exceptions" in str(f) for f in staged_flags):
                try:
                    # Retail OWNS the tables: the build must compile C++ bodies with
                    # exceptions on whatever the source SUFFIX is. Gating this on `.cp`
                    # left 18 registered units recording only `-O4,p` while
                    # unit_flags.derive() (retail's own extab) says they need the flag -
                    # defect_regress d7 "unit_flags.json stale". `off` is only added for a
                    # C++ suffix, where MWCC would otherwise emit a private pair retail
                    # does not have.
                    if _owns or str(src.suffix).lower() in (".cp", ".cpp", ".cc", ".cxx",
                                                            ".c++"):
                        staged_flags = [*staged_flags, "-Cpp_exceptions",
                                        "on" if _owns else "off"]
                except Exception:  # noqa: BLE001 - inference must never block a stage
                    pass
            for key in keys:
                flags[key] = staged_flags
            # ...and back into the manifest entry. `verify()` builds from `u["flags"]`, and a
            # manifest that spells flags as a string ("-O4,p") was normalised only for the
            # config: verify then did list("-O4,p") = ['-','O','4',',','p'] and MWCC rejected
            # it with `Unexpected additional argument 'p'`, reported as `does not compile`. That
            # is why every w_inl unit measured `sections match (100.00%)` and still failed the
            # install. One normalisation, applied to both consumers.
            u["flags"] = staged_flags
        if u.get("post"):
            try:
                sys.path.insert(0, str(Path(__file__).resolve().parent))
                import register_recipe as _RR  # noqa: PLC0415
                # expand_CHAIN, not expand_fixer: a post spelled as bare names joined by `&&`
                # ("addr_form_pre && drop_extab") is exactly how the registry lists them, and
                # expand_fixer returns such a string VERBATIM. It was then written into
                # unit_post.json and the ninja rule ran `/bin/sh: addr_form_pre: command not
                # found` (rc=127); link_screen reported only "image hash differs", so a
                # text-exact unit looked like it moved the image (lane104 #196, fn_801E94B4).
                _post = _expand_post(u["post"], u["unit"])
            except Exception:  # noqa: BLE001
                _post = u["post"]
            fixed = _post_paths(_post, module if module not in ("", "main") else "", stem)
            # ALIGNMENT, IN THE BUILD. A manifest post replaces the unit's registered chain, so a
            # row whose recipe needs `-func_align 8` builds an object with `.text` align 8 against
            # retail's 4; the linker then pads before the section and the image gate refuses a
            # byte-exact unit. Appending the correction HERE means the built object is aligned
            # before the link, and the verification (which runs this same chain) cannot disagree
            # with it. w_text_align rewrites only the section header and refuses if data changes.
            _mod_dir = "" if module in ("", "main") else f"{module}/"
            fixed = (fixed + f" && $python tools/w_text_align.py "
                     f"build/{VERSION}/{_mod_dir}src/{stem}.o "
                     f"build/{VERSION}/{_mod_dir}obj/{stem}.o")
            for key in keys:
                post[key] = fixed
        if u.get("post_after"):
            # An explicit "run this AFTER the registered chain" step. Some object repairs
            # can only be the last write: folding retail's extab pair into a unit whose body
            # is an asm block is undone by any later symbol-table pass (autopost). Declaring
            # the stage instead of relying on list order makes the intent checkable.
            fixed = _post_paths(u["post_after"], module if module not in ("", "main") else "", stem)
            for key in keys:
                post_after[key] = fixed
        if check:
            continue
        dest.parent.mkdir(parents=True, exist_ok=True)
        # A source staged by an earlier manifest can carry a C++ suffix the tree does not use
        # (`.cpp` before this tool normalised it to `.cp`). The build only reads `.c`/`.cp`, so a
        # leftover spelling is invisible to the gate but sits in src/ for ever. Only tidy the C++
        # spellings of the same stem - a `.c` next to a `.cp` is someone else's source and is not
        # ours to delete.
        if unit_ext(src) == ".cp":
            for suffix in (".cpp", ".cc", ".cxx", ".c++"):
                stale = dest.with_suffix(suffix)
                if stale.is_file() and not (src.exists() and stale.resolve() == src.resolve()):
                    stale.unlink()
        # A wave that already wrote the source into src/ hands us that path; copying a file onto
        # itself raises SameFileError and takes the whole batch down.
        try:
            if src.resolve() != dest.resolve():
                # A bisect re-stages the same bytes over and over. copyfile always writes,
                # so the source looked modified and every round recompiled the batch.
                same = dest.is_file() and dest.stat().st_size == src.stat().st_size and \
                    dest.read_bytes() == src.read_bytes()
                if not same:
                    shutil.copyfile(src, dest)
        except OSError as exc:
            problems.append(f"{stem}: cannot stage: {exc}")
    if check:
        return problems
    _merge_config(CONF / "unit_mw.json", _snapshot["unit_mw.json"], mw)
    _merge_config(CONF / "unit_flags.json", _snapshot["unit_flags.json"], flags)
    _merge_config(CONF / "unit_post.json", _snapshot["unit_post.json"], post)
    save(CONF / "unit_post_after.json", post_after)

    # Fail fast on a staging/config mismatch, before the build can misattribute it.
    # configure.py resolves every unit against the object list it builds by globbing src/;
    # when the lookup misses it prints "Missing configuration for <name>" and silently skips
    # the object. The install then fails much later as "skipped <unit>: breaks the build",
    # which reads like a bad body and costs a full rebuild to diagnose.
    # But that line is printed for EVERY unit with no source, which is the unmatched queue,
    # not a defect (966 of 1646 open units on 2026-11-11). Only a unit whose source is on
    # disk where configure reads it and which STILL misses is a breaker; a source staged in
    # the wrong directory is named as such. _config_problems applies that predicate and is
    # the only writer of _TRUSTED_SKIPS.
    _skips = _configure_missing()
    # Keep the ONLY trustworthy snapshot: this one is measured while the staged sources are
    # still in the tree. A later "configure skips it" answer means nothing, because the bisect
    # unstages a failed unit first (see install_recursive).
    _TRUSTED_SKIPS.clear()
    problems.extend(_config_problems(units, _skips))
    return problems


_MISSING_CONFIG = re.compile(r"^Missing configuration for (.+?)\s*$", re.M)


_CONFIG_SKIPPED: set[str] | None = None
# Configure skips measured while the sources were staged. A unit in here genuinely has no build
# configuration; anything measured after unstaging does not.
_TRUSTED_SKIPS: set[str] = set()


def config_skipped(refresh: bool = False) -> set[str]:
    """Memoised `_configure_missing()`; refresh after the staged set changes."""
    global _CONFIG_SKIPPED
    if refresh or _CONFIG_SKIPPED is None:
        _CONFIG_SKIPPED = _configure_missing()
    return _CONFIG_SKIPPED


def _config_problems(units: list[dict], skipped: set[str]) -> list[str]:
    """Turn a GENUINE configure skip into a named, pre-build problem for the exact unit.

    configure prints `Missing configuration` for every unit with no source - that is the whole
    unmatched queue, not a defect (lane260 #793 blamed it for a concurrent build). Only a unit
    whose source is on disk where the build reads it and STILL does not resolve has no build
    configuration; a source staged in the wrong directory is named as such here instead of
    surfacing later as "breaks the build".
    """
    global _TRUSTED_SKIPS
    out = []
    if not skipped:
        return out
    srcs = _GATE.staged_sources(refresh=True)  # stage() has just written these files
    for u in units:
        stem = u["unit"].rpartition(":")[2] or u["unit"]
        if stem not in skipped:
            continue
        module, _, tail = u["unit"].rpartition(":")
        if not tail:
            module = ""
        why = _GATE.reason(module, stem, srcs.get(stem, []))
        if why is None:
            continue  # nothing staged where the build reads it: the queue, not a defect
        _TRUSTED_SKIPS.add(stem)
        out.append(f"{u['unit']}: no build configuration - {why}")
    return out


def _configure_missing() -> set[str]:
    """Unit names configure.py would skip, measured by running it."""
    try:
        proc = subprocess.run([sys.executable, "configure.py"], cwd=ROOT,
                              capture_output=True, text=True, timeout=900)
    except (OSError, subprocess.SubprocessError) as exc:  # noqa: BLE001
        print(f"  config gate: configure did not run: {exc}", flush=True)
        return set()
    merged = (proc.stdout or "") + "\n" + (proc.stderr or "")
    if proc.returncode != 0 and "Missing configuration" not in merged:
        print(f"  config gate: configure failed rc={proc.returncode}; "
              f"staged units could not be checked", flush=True)
        return set()
    return set(_MISSING_CONFIG.findall(merged))


LOCAL_SYM = __import__("re").compile(r"^@\d+$")


def qualify_units(units: list[dict]) -> list[dict]:
    """Fold a manifest's separate `module` field into the unit key."""
    out = []
    for u in units:
        u = dict(u)
        module = (u.get("module") or "").strip()
        name = u.get("unit") or ""
        if module and module != "main" and ":" not in name:
            u["unit"] = f"{module}:{name}"
        out.append(u)
    return out


def _expand_post(cmd: str, unit: str) -> str:
    """Resolve bare chain/fixer names inside a post string, SEGMENT BY SEGMENT.

    A manifest post is a shell command, and lanes write it in every shape: a single fixer
    (`reg_split`), a named chain (`fixpoint`, `double_pass`, `reg_copy_split`), a spec list
    (`all,insdel_to_fixpoint,...`), or a MIXED command such as

        fixpoint && $python tools/post_step.py --object ... -- $python tools/w_extab_len_fix.py ...

    The old code guarded the whole string with `if "$python" not in cmd and "tools/" not in cmd`
    and so skipped expansion for every mixed command, leaving the bare head running in /bin/sh:
    `rc=127 /bin/sh: line 1: fixpoint: command not found`. That killed five rows at chunk 13 of
    the submit59 drain (auto_fn_80028884_text, auto_fn_8002A2FC_text, auto_fn_8004BA4C_text,
    auto_fn_8004E73C_text, auto_fn_8006F414_text), each re-verified and re-dropped every pass.

    Expanding per segment fixes the mixed shape without touching the already-expanded ones:
    a segment that mentions `$python` or `tools/` is already a command and is left alone.
    `expand_fixer` is tried first because it is the only one that knows NAMED chains; a spec
    list falls through to `expand_chain`.
    """
    try:
        sys.path.insert(0, str(Path(__file__).resolve().parent))
        import register_recipe as _RR  # noqa: PLC0415
    except Exception:  # noqa: BLE001 - no registry means no expansion
        return cmd
    out: list[str] = []
    for seg in cmd.split("&&"):
        text = seg.strip()
        if not text or "$python" in text or "tools/" in text:
            out.append(seg)
            continue
        try:
            expanded = _RR.expand_fixer(text, unit) or _RR.expand_chain(text, unit)
        except Exception:  # noqa: BLE001 - leave an unknown name for the shell to report
            expanded = None
        out.append(f" {expanded} " if expanded else seg)
    return "&&".join(out)


def _post_paths(cmd: str, module: str, stem: str) -> str:
    """Point a manifest's post command at the object the build actually produces.

    A wave verifies its candidate at build/scratch/verify/<module>__<stem>.o and then writes a
    post that names the *installed* object path (build/GF7E01/m7/_prolog.o). The builder emits
    build/GF7E01/m7/src/_prolog.o, so reloc_target_alias.py ran during the gate and reported
    "missing object" - a full rebuild to learn that a string was wrong.
    """
    sub = f"{module}/src" if module else "src"
    correct = f"build/{VERSION}/{sub}/{stem}.o"
    wrong = ([f"build/{VERSION}/{module}/{stem}.o"] if module else []) + [f"build/{VERSION}/{stem}.o"]
    for w in wrong:
        if w != correct:
            cmd = cmd.replace(w, correct)
    return cmd


def _needs_cpp(src: Path) -> bool:
    """Does this body contain syntax only a C++ compile accepts?

    Measured failure: `m4:fn_8_1D8FC` verified 100% through the MCP measurement path (which
    compiles a `.cp` copy when it sees C++-only syntax) but could never install - the staged
    file kept its `.c` name, the build compiled it as C, and `extern "C"` is a syntax error
    there. The drain reported "does not compile" on a body that was byte-exact. The language
    decision has to be made once, here, for both stage() and verify().
    """
    try:
        text = src.read_text(errors="replace")[:400_000]
    except OSError:
        return False
    return bool(re.search(r'extern\s*"C"|\bclass\s+\w+\s*[:{]|\btemplate\s*<|'
                          r'^\s*(?:public|private|protected)\s*:|\bnew\s+[A-Za-z_]\w*\s*[({]',
                          text, re.MULTILINE))


def unit_ext(src: Path) -> str:
    """The extension a unit's source has to carry once it is in the tree.

    configure.py globs `*.c` and `*.cp` (the Metrowerks C++ suffix this tree uses) and
    nothing else, so a source staged as `.cpp` is copied, verified, reported installed - and
    never compiled: the split's assembly unit stays in the link, every section still matches
    retail, the hash gate stays green, and the wave believes the unit landed.  Normalise on
    the way in instead, so an install that cannot be built is impossible.

    The suffix is not enough: a `.c` file can hold C++-only syntax (the MCP measurement path
    auto-converts such bodies to `.cp`), and staging it as `.c` makes the build fail on a
    body that measured byte-exact. Ask the content when the name says C.
    """
    suffix = src.suffix.lower()
    if suffix in (".cp", ".cpp", ".cc", ".cxx", ".c++"):
        return ".cp"
    if src.is_file() and _needs_cpp(src):
        return ".cp"
    return src.suffix or ".c"


def derive_extab_pairs(obj: Path, retail: Path) -> list[str] | None:
    """Map a candidate's local @N extab symbols onto retail's @etb_/@eti_ names.

    MWCC names the exception-table symbols a unit owns @N; retail names them by address.
    The bytes are identical, so a positional mapping per section is all that is missing.
    Returning it lets verify finish the way the build will.
    """
    tr, cr = M.relocations(retail), M.relocations(obj)
    pairs: list[str] = []
    for section in ("extab", "extabindex"):
        # relocation lines are '<off> <type> <sym>[+<addend>]'
        a = [line.split()[-1].split('+')[0] for line in tr.get(section, [])]
        b = [line.split()[-1].split('+')[0] for line in cr.get(section, [])]
        if len(a) != len(b):
            return None
        for want, have in zip(a, b):
            if want == have:
                continue
            if LOCAL_SYM.match(have) and want.startswith("@et"):
                pairs.append(f"{have}={want}")
            else:
                return None
    return pairs or None


def remember_extab(stem: str, pairs: list[str]) -> None:
    path = CONF / "extab_rename.json"
    data = json.loads(path.read_text()) if path.is_file() else {}
    if data.get(stem) == pairs:
        return
    data[stem] = pairs
    path.write_text(json.dumps(data, indent=1, sort_keys=True) + "\n")


ASM_RE = __import__("re").compile(r"\basm\s+(?:static\s+)?(?:void|u32|s32)\s+(\w+)\s*\(")


def asm_names(text: str) -> list[str]:
    """Every asm block in a source, with the fidelity gate's definition of one.

    The installer used its own pattern, which matched only a *named* `asm void f(`; a
    `__asm { ... }` brace block (the same evasion with another spelling) passed through,
    verify then scored the transcription byte-exact, and `faithful --strict` could not fail.
    One reader, one definition: `faithful.find_asm`.
    """
    from faithful import find_asm  # noqa: PLC0415 - one directory, one rule
    return find_asm(text)


def reject_asm(units: list[dict]) -> list[dict]:
    """Refuse transposed disassembly before anything is staged.

    A reconstruction may only use an asm block where the shipped source really was
    assembly. Validity is DECIDED BY PROVENANCE, block by block (`asm_provenance.asm_gate`),
    not by the curated allow-list: the list is a claim, and it once held 73 compiler-stamped
    units. A block is accepted when the retail object was assembled, the block executes an
    instruction no C compiler can emit, the vendor SDK defines it as asm, it is an MSL runtime
    helper, or it is the dead tail of a vendor asm block. Anything else is dropped here.
    """
    from asm_provenance import gate_text, provenance  # noqa: PLC0415 - one rule, not two
    keep, rejected = [], []
    for u in units:
        path = Path(u["src"])
        try:
            text = path.read_text(errors="replace")
        except OSError:
            continue
        # A `.s` body is the same question in another spelling: the unit must be proven
        # assembly. Without this, a hand transcription of a COMPILED unit could ship as an
        # assembly source and never pass through the inline-asm check at all.
        if path.suffix.lower() in (".s", ".asm"):
            proof = provenance(u["unit"])
            if not proof["proven"]:
                print(f"  reject {u['unit']}: assembly source has no provenance "
                      f"({proof['why']})")
                rejected.append(u)
                continue
            keep.append(u)
            continue
        gate = gate_text(u["unit"], text)
        if gate["has_asm"] and not gate["valid"]:
            print(f"  reject {u['unit']}: asm block(s) {gate['unproven']} have no provenance "
                  f"(retail object is compiler output; a transcription is not a reconstruction)")
            rejected.append(u)
            continue
        keep.append(u)
    # stage() already copied these sources, so a rejection that is not unstaged leaves an
    # unapproved asm block in the tree, where the faithfulness gate fails every later batch
    # (not just this one) and the cause is a whole bisection away.
    if rejected:
        unstage(rejected)
        # stage() also registered the unit's compiler/flags/post step; those entries would
        # outlive the rejected source and be read back by audit_tree as if the unit existed.
        for name in ("unit_mw.json", "unit_flags.json", "unit_post.json",
                     "unit_post_after.json"):
            path = CONF / name
            if not path.is_file():
                continue
            data = json.loads(path.read_text())
            stems = {u["unit"] for u in rejected}
            for key in [k for k in data if k in stems or k.rpartition(":")[2] in stems]:
                del data[key]
            write_if_changed(path, json.dumps(data, indent=1, sort_keys=True) + "\n")
    return keep


_PREEXISTING: dict[Path, str] = {}


def _keep_pre_existing(path: Path, module: str, stem: str) -> bool:
    """Is this source someone else's installed work, rather than this run's leftover?

    The first version restored every source that existed before the run, which is right for a
    unit the database calls matched and wrong for a leftover from a killed drain: configure
    globs src/, so the leftover is compiled and linked for a unit no manifest claims. A source
    that git tracks is committed work; a matched unit's source is installed work; anything else
    was staged by a run that never gated it and is this run's to remove.
    """
    import sqlite3
    # A unit staged by an EARLIER CHUNK of this drain is installed work, whoever the database
    # thinks owns it: chunk 1 installs 299 units, chunk 2 re-stages one of them, drops it, and
    # unstage deleted the source chunk 1 had just installed. The gate then rebuilt without it and
    # the drain's total never moved. The ledger is the record of what a chunk installed.
    ledger = staged_symbols()
    key = f"{(module or 'main')}:{stem}"
    if key in ledger or stem in ledger:
        return True
    db = ROOT / "scratch" / "data" / "project.db"
    if db.is_file():
        conn = sqlite3.connect(db, timeout=120)
        try:
            row = conn.execute("SELECT status FROM unit WHERE module=? AND name=?",
                               (module or "main", stem)).fetchone()
            if row and row[0] == "matched":
                return True
        finally:
            conn.close()
    try:
        rel = path.resolve().relative_to(ROOT)
        out = subprocess.run(["git", "ls-files", "--error-unmatch", str(rel)],
                             cwd=ROOT, capture_output=True, text=True)
        return out.returncode == 0
    except Exception:
        return False


_TRACKED_CACHE: set[str] | None = None


def source_is_tracked(path: Path) -> bool:
    """Is this source COMMITTED? Fail closed: if git cannot answer, treat it as tracked.

    unstage() is meant to remove the source THIS RUN copied for a unit that failed verify. A
    matched unit can still arrive in a queue entry (queue rot), be dropped in preflight and be
    unstaged - and the drain then deleted its committed source. Measured: four matched units
    (fn_801A894C, fn_801DA040, fn_801FA628, mbg2:fn_21_7E80) lost their sources and only the
    drain's SOURCES-RESTORED guard put them back.
    """
    global _TRACKED_CACHE
    if _TRACKED_CACHE is None:
        try:
            proc = subprocess.run(["git", "ls-files", "src"], cwd=ROOT, capture_output=True,
                                  text=True, timeout=120)
            _TRACKED_CACHE = ({line.strip() for line in proc.stdout.splitlines()
                               if line.strip()} if proc.returncode == 0 else set())
        except (OSError, subprocess.SubprocessError):
            _TRACKED_CACHE = None
    if _TRACKED_CACHE is None:
        return True
    try:
        return path.relative_to(ROOT).as_posix() in _TRACKED_CACHE
    except ValueError:
        return True


def unstage(units: list[dict]) -> None:
    """Remove sources copied for a unit that failed verification.

    stage() copies before verify() runs, so a dropped unit would otherwise leave a source
    in the tree that configure compiles but nothing links - which shows up much later as an
    undefined extab label or a module whose .text is a few bytes short. Dropping the file
    here keeps the failure local.
    """
    src_root = ROOT / "src" / VERSION
    # Only a source this run created may be deleted. Queue rot puts already-matched units in
    # manifests, and the old code unlinked their source on any drop - one failing batch
    # removed src/GF7E01/mbg0/fn_19_3478.c, which scores 100%. A path that existed before
    # stage() is restored to its snapshot bytes instead of being removed.
    for u in units:
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        elif not module:
            module = "main"
        d = src_root / module if module not in ("", "main") else src_root
        for ext in (".c", ".cp", ".cpp", ".cc", ".cxx", ".c++"):
            p = d / f"{stem}{ext}"
            if not p.exists():
                continue
            if source_is_tracked(p):
                # Committed work is never a leftover from this run.
                continue
            if p in _PREEXISTING and _keep_pre_existing(p, module, stem):
                # write-if-changed: this source belongs to work that is already green, and a
                # rewrite with the same bytes would recompile it for nothing.
                if write_if_changed(p, _PREEXISTING[p]):
                    print(f"  keep {u['unit']}: pre-existing source restored", flush=True)
                else:
                    print(f"  keep {u['unit']}: pre-existing source untouched", flush=True)
            else:
                p.unlink()


def known_units() -> set[tuple[str, str]]:
    """(module, unit) pairs that are actually INSTALLABLE.

    Installable = the unit owns a tiled range. A literal splits.txt entry is installable. A
    data-section unit (auto_NN_XXXX_data/sdata/sdata2/sbss/sbss2/bss/rodata) is installable too:
    dtk synthesises and LINKS those blobs regardless of splits.txt. The one thing that must be
    refused is a CODE fragment inside an UNCUT gap - an auto_fn_XXXX_text with no literal
    splits.txt entry: its object is compiled but never linked (the gap stays filled with retail
    bytes), so installing a source for it is a phantom (auto_fn_80057A88_text, before lane341's
    carve). dtk's config.json `autogenerated` flag is NOT the discriminator: it stays True on a
    carved unit (keyed on the auto-named symbol) and False never on a data blob, so it refuses
    both the carve's own unit and every data unit.
    """
    _data_section = re.compile(
        r"auto_\d+_[0-9A-Fa-f]+_(data|sdata|sdata2|sbss|sbss2|bss|rodata)$")
    out: set[tuple[str, str]] = set()
    for splits in [CONF / "splits.txt"] + sorted(CONF.glob("*/splits.txt")):
        if not splits.is_file():
            continue
        module = splits.parent.name if splits.parent != CONF else "main"
        text = splits.read_text(errors="replace")
        for m in re.finditer(r"^(\S+)\s*:$", text, re.MULTILINE):
            if m.group(1) != "Sections":
                out.add((module, m.group(1)))
    # data-section units that dtk links without a literal splits.txt entry
    cfg = ROOT / "build" / VERSION / "config.json"
    if cfg.is_file():
        try:
            data = json.loads(cfg.read_text())
        except (OSError, ValueError):
            data = None
        if data:
            out |= {("main", u["name"]) for u in data["units"]
                    if _data_section.match(u["name"])}
            for mod in data["modules"]:
                out |= {(mod["name"], u["name"]) for u in mod["units"]
                        if _data_section.match(u["name"])}
    return out


def snapshot(units: list[dict]) -> tuple[dict, dict, dict]:
    """Record every source and config file an install may touch, before it touches them."""
    snap_config: dict[str, str] = {}
    for name in ("unit_mw.json", "unit_flags.json", "unit_post.json",
                 "unit_post_after.json", "extab_rename.json"):
        path = CONF / name
        if path.is_file():
            snap_config[name] = path.read_text()
    snap_sources: dict[Path, str | None] = {}
    _PREEXISTING.clear()
    for u in units:
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        elif not module:
            module = "main"
        d = ROOT / "src" / VERSION / ("" if module == "main" else module)
        for ext in (".c", ".cp", ".cpp", ".cc", ".cxx", ".c++"):
            path = d / f"{stem}{ext}"
            snap_sources[path] = path.read_text() if path.is_file() else None
            if snap_sources[path] is not None:
                _PREEXISTING[path] = snap_sources[path]
    # A joined unit is installed by editing splits.txt: the members' blocks become one
    # block covering their ranges. The edit is byte-neutral, but it is still an edit, so
    # it must be in the snapshot or a failed gate leaves the split claiming a unit that
    # has no source.
    snap_splits: dict[Path, str] = {}
    for path in [CONF / "splits.txt", *sorted(CONF.glob("*/splits.txt"))]:
        if path.is_file():
            snap_splits[path] = path.read_text()
    # A joined install replaces its members' sources: they are inside the joined
    # object now. They are only deleted after the gate passes, but they must be in
    # the snapshot so a rollback can put them back.
    for path in superseded_sources(units):
        snap_sources.setdefault(path, path.read_text())
    return snap_config, snap_sources, snap_splits


def restore(snap: tuple[dict, dict, dict]) -> None:
    snap_config, snap_sources, snap_splits = snap
    for name, text in snap_config.items():
        write_if_changed(CONF / name, text)
    for path, text in snap_sources.items():
        if text is None:
            path.unlink(missing_ok=True)
        else:
            write_if_changed(path, text)
    for path, text in snap_splits.items():
        write_if_changed(path, text)


def cluster_members(spec: str) -> list[str]:
    """The `tu_cluster` members of a cluster name, or [] when it is not one."""
    try:
        import tu_join
        return tu_join.cluster_members(spec)
    except Exception:
        return []


def inherit_recipe(entry: dict) -> None:
    """Give a joined entry the compiler/flags its members were built with.

    One translation unit had one command line, so the members of a verified cluster
    agree; when they do not (a member matched with a different compiler), say so
    instead of picking silently - a joined source scored with the wrong compiler
    fails for a reason that has nothing to do with the merge.
    """
    mw = load(CONF / "unit_mw.json")
    flags = load(CONF / "unit_flags.json")
    seen_c, seen_f = [], []
    for m in entry["join"]:
        module, _, stem = m.rpartition(":")
        keys = [f"{module}:{stem}", stem]
        comp = next((mw[k] for k in keys if k in mw), None)
        fl = next((flags[k] for k in keys if k in flags), None)
        if comp:
            seen_c.append(comp)
        if fl:
            seen_f.append(tuple(fl))
    if seen_c and not entry.get("compiler"):
        entry["compiler"] = max(set(seen_c), key=seen_c.count)
        if len(set(seen_c)) > 1:
            print(f"  note: {entry['unit']}: members disagree about the compiler "
                  f"{sorted(set(seen_c))}; using {entry['compiler']}")
    if seen_f and not entry.get("flags"):
        entry["flags"] = list(max(set(seen_f), key=seen_f.count))
        if len(set(seen_f)) > 1:
            print(f"  note: {entry['unit']}: members disagree about flags; "
                  f"using {entry['flags']}")


def expand_clusters(units: list[dict]) -> list[dict]:
    """Turn a manifest entry naming a whole translation unit into one joined unit.

    A joined entry is a normal entry plus `join`, the member units whose ranges it
    covers. `{"cluster": "main:auto_fn_80014EBC_text", "src": ...}` is the short form
    and resolves the members from `tu_cluster`; `{"units": [...]}` names them
    explicitly for a cluster that has not been indexed.
    """
    out: list[dict] = []
    for u in units:
        members = u.get("units") or (
            cluster_members(u["cluster"]) if u.get("cluster") else [])
        if not members:
            out.append(u)
            continue
        module = (members[0].rpartition(":")[0] or "main")
        # The joined unit is the one the manifest AUTHORED, not the cluster's first member.
        # `tu_cluster` lists members in address order, so members[0] is often a unit that
        # already exists and is installed (main:fn_8015F1BC's cluster starts at the matched
        # fn_8015F100). Naming the join after that member made the joined entry collide with
        # an installed unit: the screen short-circuits it as "already installed" and the
        # joined source is never measured or installed at all - a silent no-op install.
        name = (u.get("name") or u.get("unit") or u.get("cluster")
                or members[0]).rpartition(":")[2]
        entry = dict(u)
        entry["unit"] = name if module == "main" else f"{module}:{name}"
        entry["join"] = [m if ":" in m else f"{module}:{m}" for m in members]
        inherit_recipe(entry)
        out.append(entry)
    return out


def apply_joins(units: list[dict]) -> list[str]:
    """Write the merged splits block for every joined entry, then re-split.

    The split is what creates the joined unit's retail object, which is the only
    thing a joined source can honestly be scored against. Doing it here (rather
    than inside the gate) also means a join that dtk rejects fails before any
    source is compiled.
    """
    joined = [u for u in units if u.get("join")]
    if not joined:
        return []
    import tu_join
    problems: list[str] = []
    for u in joined:
        module = u["join"][0].rpartition(":")[0] or "main"
        name = u["unit"].rpartition(":")[2]
        rc = tu_join.join(u["join"], name, True, bool(u.get("foreign")))
        if rc != 0:
            problems.append(f"{u['unit']}: join refused")
    if problems:
        return problems
    dtk = ROOT / "build" / "tools" / "bin" / "dtk"
    p = subprocess.run([str(dtk), "dol", "split", "config/GF7E01/config.yml",
                        f"build/{VERSION}"], cwd=ROOT, capture_output=True, text=True)
    if p.returncode != 0:
        problems.append("dtk split failed after join: "
                        + (p.stderr or p.stdout).strip().splitlines()[-1:][0])
        return problems
    # The merged block must have taken over *every* member's range. If a member
    # still exists after the split, part of its range was covered by someone
    # else's block, and the joined source would emit code for a unit the link
    # still fills from assembly: a duplicate definition or a silent shift.
    known = {(m, u) for m, u in known_units()}
    for u in joined:
        for member in u["join"]:
            module, _, stem = member.rpartition(":")
            module = module or "main"
            if stem == u["unit"].rpartition(":")[2]:
                continue
            if (module, stem) in known:
                problems.append(f"{u['unit']}: {member} still exists after the join - "
                                f"its range was not fully claimed")
    return problems


def superseded_sources(units: list[dict]) -> list[Path]:
    """Member sources a joined install replaces (they are inside the joined object)."""
    out: list[Path] = []
    for u in units:
        if not u.get("join"):
            continue
        own = u["unit"].rpartition(":")[2]
        for member in u["join"]:
            module, _, stem = member.rpartition(":")
            module = module or "main"
            if stem == own:
                continue
            d = ROOT / "src" / VERSION / ("" if module == "main" else module)
            for ext in (".c", ".cp", ".cpp", ".cc", ".cxx", ".c++"):
                path = d / f"{stem}{ext}"
                if path.is_file():
                    out.append(path)
    return out


def resolve_unit_names(units: list[dict]) -> list[dict]:
    """Rename manifest units whose name no longer matches the split, using their address.

    The tree is re-split and renamed as it grows, so a wave's manifest can name a unit that the
    split now calls something else (`fn_8013D1E4` -> `cbForStateBusy`). The address in the old
    name is stable; resolve through the function table and rewrite the source's define so the
    object defines the symbol the link expects.
    """
    import sqlite3
    conn = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=120)
    names = {r[0] for r in conn.execute("SELECT name FROM unit WHERE module='main'")}
    at = {}
    for name, addr in conn.execute(
            "SELECT u.name, MIN(f.address) FROM unit u JOIN function f "
            "ON f.module=u.module AND f.unit=u.name "
            "WHERE u.module='main' GROUP BY u.name"):
        if addr:
            at[addr] = name
    out = []
    for u in units:
        unit = u.get("unit", "")
        module, _, stem = unit.rpartition(":")
        if not stem:
            module, stem = "main", unit
        if module != "main" or stem in names:
            out.append(u)
            continue
        m = re.match(r"(?:auto_)?fn_([0-9A-Fa-f]{8})$", stem)
        new = at.get(int(m.group(1), 16)) if m else None
        if not new:
            out.append(u)
            continue
        src = Path(u.get("src", ""))
        if src.is_file():
            body = src.read_text()
            body = re.sub(r"\b%s\b" % re.escape(stem), new, body)
            src.write_text(body)
        print(f"  resolved {unit} -> {new} by address", flush=True)
        u = dict(u)
        u["unit"] = new
        out.append(u)
    return out


def _available_gb() -> float:
    """MemAvailable in GB, or -1 when it cannot be read."""
    try:
        for line in Path("/proc/meminfo").read_text().splitlines():
            if line.startswith("MemAvailable:"):
                return int(line.split()[1]) / 1024 / 1024
    except OSError:
        pass
    return -1.0


def build_jobs(ceiling: int = 8) -> int:
    """How many parallel ninja jobs this machine can actually feed.

    An apparent linker hang was measured to be swap thrash, not a linker bug: with
    28 of 30 GB in use by an unrelated process and 23 GB of swap consumed, a whole-image
    mwldeppc link spins at ~97% CPU with a 0-byte output for over eight minutes, while
    single-object and 60-object links return in milliseconds. Scaling the job count to
    available memory makes the harness fail honestly instead of waiting on the kernel.
    """
    avail = _available_gb()
    if avail < 0:
        return min(4, ceiling)
    # 1.5 GB per job was pessimistic by an order of magnitude: one mwcc peaks well under
    # 200 MB, so with 2.2 GB available the old formula asked ninja for a single job, and a
    # 4,285-edge rebuild at one job is the difference between a four-minute gate and an hour.
    # Keep a desktop's worth of headroom (0.8 GB) and budget 0.35 GB per job.
    jobs = int((avail - 0.8) / 0.35)
    return max(1, min(ceiling, jobs))


def sweep_stale_sources(units: list[dict]) -> int:
    """Delete sources of unmatched units that this run does not claim.

    configure.py globs src/, so ANY leftover file is scheduled, compiled and linked - a source
    staged by a killed drain or left behind by a rejected unit replaces a split assembly unit and
    either fails the link or makes the fidelity gate red. The gate must therefore run on a tree
    whose unmatched sources are exactly the batch's. Matched sources are never touched.
    """
    import sqlite3
    db = ROOT / "scratch" / "data" / "project.db"
    matched: set[tuple[str, str]] = set()
    if db.is_file():
        conn = sqlite3.connect(db, timeout=120)
        try:
            matched = {(m, n) for m, n in conn.execute(
                "SELECT module, name FROM unit WHERE status='matched'")}
        finally:
            conn.close()
    keep = set()
    for u in units:
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        keep.add((module or "main", stem))
    src_root = ROOT / "src" / VERSION
    # COMMITTED SOURCES ARE NOT STALE. A failed drain rolls the tree back to a snapshot,
    # and a later sweep then sees the missing sources of units the DB no longer calls
    # matched and deletes them - measured: the 10-unit install committed as 0cf389e (gate
    # green) lost five of its sources after a later failed drain, the next build omitted
    # them, and the hash gate went red for reasons no unit could explain. A tracked file is
    # the tree's own record of an install; only untracked leftovers are swept.
    tracked: set[str] = set()
    trusted = False
    try:
        proc = subprocess.run(["git", "ls-files", "src"], cwd=ROOT, capture_output=True,
                              text=True, timeout=120)
        if proc.returncode == 0:
            tracked = {line.strip() for line in proc.stdout.splitlines() if line.strip()}
            trusted = True
    except (OSError, subprocess.SubprocessError):
        trusted = False
    if not trusted:
        # FAIL CLOSED. When the tracked set cannot be established the sweep used to treat
        # every source as an untracked leftover: five installed units (fn_801DF7C8,
        # fn_801753A0, fn_8019EA08, fn_801A56F0, mbg2:fn_21_7E80) lost their committed
        # sources in one run and the next db sync read them as unmatched. A stale source is
        # a build nuisance; deleting committed work is unrecoverable, so do nothing here.
        print("  sweep skipped: git ls-files src failed, refusing to delete anything",
              flush=True)
        return 0
    if not tracked and any(src_root.glob("*")):
        # Same rule from the other side: an empty tracked set in a repo that obviously has
        # sources means the git answer is wrong, not that nothing is committed.
        print("  sweep skipped: git reported no tracked sources under src/, refusing to delete",
              flush=True)
        return 0
    removed = 0
    kept_tracked = 0

    def _sweep(p):
        nonlocal removed, kept_tracked
        if p.relative_to(ROOT).as_posix() in tracked:
            kept_tracked += 1
            return
        # The `tracked` set is a snapshot taken when this sweep started. Two installs running
        # back to back (or a manual drain beside a queued one) meant the second sweep predated
        # the first's `git add`, and it deleted two freshly installed sources
        # (src/GF7E01/fn_80194BD4.c, fn_801BC1FC.c) that had just gone green. Ask git at the
        # moment of deletion; fail closed.
        if source_is_tracked(p):
            kept_tracked += 1
            return
        p.unlink()
        removed += 1

    for p in list(src_root.glob("*.c")) + list(src_root.glob("*.cp")):
        if ("main", p.stem) in keep or ("main", p.stem) in matched:
            continue
        _sweep(p)
    for sub in (d for d in src_root.iterdir() if d.is_dir()):
        if sub.name in ("sdk", "include", "__pycache__"):
            continue
        for p in list(sub.glob("*.c")) + list(sub.glob("*.cp")):
            if (sub.name, p.stem) in keep or (sub.name, p.stem) in matched:
                continue
            _sweep(p)
    if removed:
        print(f"  swept {removed} stale source(s) this run does not claim", flush=True)
    if kept_tracked:
        print(f"  kept {kept_tracked} committed source(s) the DB did not call matched",
              flush=True)
    return removed


def _retail_post_args(cmd: str, retail: Path) -> str:
    """Make sure a step that derives its retail object names it explicitly.

    `pool_sym` and `autopost` both derive the retail object from the candidate's location
    when no second path is given. That works in the build (`build/<ver>/<mod>/src/x.o` ->
    `.../obj/x.o`) and fails in verify, whose object lives in `build/scratch/verify/`. A
    manifest post ending in `autopost.py <obj>` therefore measured WITHOUT its structural
    retarget: m4:fn_8_44578 scored 86.11% in the drain and 100% through the measurement path,
    which passes retail explicitly. Append the retail path per segment, exactly like
    handlers.lanes._retarget_post does.
    """
    import re as _re
    pats = [_re.compile(r"(tools/pool_sym\.py[ \t]+(\S+))(?=[ \t]*(?:&&|$))"),
            _re.compile(r"(tools/autopost\.py[ \t]+(\S+))(?=[ \t]*(?:&&|$))")]

    def repl(m: _re.Match) -> str:
        if str(retail) in m.group(0):
            return m.group(1)
        return f"{m.group(1)} {retail}"

    for pat in pats:
        cmd = pat.sub(repl, cmd)
    return cmd


def post_stage_order(u: dict, module: str, stem: str, registered: dict,
                     registered_after: dict) -> list[str]:
    """The order verify() applies a unit's object post steps.

    `post_after` is LAST by contract: a step that folds retail's extab pair into an
    asm-only unit cannot survive any later symbol-table pass, so "run it after the chain"
    has to be a stage, not a hope about dict order. This function is the single readable
    statement of that order; the regression check asserts it and the tool docs reference it.
    """
    stages: list[str] = []
    if u.get("post"):
        stages.append("post")
    elif registered.get(stem) or registered.get(f"{module}:{stem}"):
        stages.append("registered_post")
    stages += ["link_alias", "reloc_offset_alias", "autopost"]
    if not u.get("post"):
        stages += ["jumptable_sym", "pool_sym"]
    stages.append("extab_rename")
    if (u.get("post_after") or registered_after.get(stem)
            or registered_after.get(f"{module}:{stem}")):
        stages.append("post_after")
    return stages


def _assemble(src: Path, obj: Path) -> tuple[bool, str]:
    """Assemble one `.s` source the way build.ninja's `rule as` does.

    `-mgekko` is required: without it the assembler rejects ordinary Gekko instructions with
    "unsupported relocation against rN". `dtk elf fixup` then converts the hashes the linker
    expects, exactly as the build does.
    """
    asm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-as"
    fix = ROOT / "build" / "tools" / "bin" / "dtk"
    proc = subprocess.run([str(asm), "-mgekko", "--strip-local-absolute", "-I", "include",
                           "-I", "src", "-o", str(obj), str(src)],
                          cwd=str(ROOT), capture_output=True, text=True)
    log = (proc.stdout or "") + (proc.stderr or "")
    if proc.returncode != 0 or not obj.is_file():
        return False, log
    if fix.is_file():
        subprocess.run([str(fix), "elf", "fixup", str(obj), str(obj)], cwd=str(ROOT),
                       capture_output=True, text=True)
    return True, log


def verify(units: list[dict]) -> list[dict]:
    """Drop any unit that does not score 100% standalone, before it reaches the build.

    Agent manifests routinely carry near-misses alongside their verified units, and a
    near-miss that reaches configure/ninja fails somewhere far away (a module link, a hash
    check) where the cause is expensive to find. Scoring each object here keeps that
    failure local: a unit that is not byte-exact never enters the tree.
    """
    import match as M
    known = known_units()
    keep = []
    total = len(units)
    for index, u in enumerate(units, 1):
        # Live progress: the verifier compiles one unit at a time and used to say nothing
        # until the batch ended, so a drain could sit silent for minutes with no way to tell
        # slow from hung. A line per unit makes silence mean exactly one thing.
        print(f"  verify {index}/{total} {u['unit']}", flush=True)
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        elif not module:
            module = "main"
        src = (ROOT / "src" / VERSION / ("" if module == "main" else module)) / f"{stem}{unit_ext(Path(u['src']))}"
        obj = ROOT / "build" / "scratch" / "verify" / f"{module}__{stem}.o"
        obj.parent.mkdir(parents=True, exist_ok=True)
        # The REGISTERED recipe is what the build will use. A manifest that names neither a
        # compiler nor flags (a repair wave's entries look like that) used to be verified at
        # GC/1.3 with no flags while `handlers.lanes.prepare_candidate` measured it with the
        # registered recipe - so the same unit scored 100 % in the wave and 2 % here, and the
        # installer dropped 135 of 117 units that were in fact exact. Both paths now read the
        # same two maps for the same reason the build does.
        mw_map, fl_map, _post_map = load(CONF / "unit_mw.json"), load(CONF / "unit_flags.json"), None
        # The default must be the compiler the BUILD uses, or verify and the link disagree on
        # units with no registered recipe. configure.py registers GC/2.6 for the whole game lib
        # (every unit under src/GF7E01) and match.py defaults to it too, so GC/1.3 here was the
        # odd one out: a unit could verify at one compiler and link at another, and 2,749
        # unmatched units have no entry in unit_mw.json at all.
        comp = (u.get("compiler") or mw_map.get(f"{module}:{stem}") or mw_map.get(stem)
                or "GC/2.6")
        flags = list(u.get("flags") or fl_map.get(f"{module}:{stem}") or fl_map.get(stem) or [])
        # An ASSEMBLY source is not compilable: mwcceppc reports "All specified files were
        # ignored", and three proven-asm units (the fn_*_1DEC triple, 17,316 B) were dropped
        # here as "does not compile" after being proven object-exact. Assemble it with the
        # build's own rule instead (`rule as`: powerpc-eabi-as $asflags, then dtk elf fixup).
        if src.suffix.lower() in (".s", ".asm"):
            ok, _log = _assemble(src, obj)
        else:
            ok, _log = M.build(src, obj, comp, flags)
        if ok:
            # SDK-derived sources keep their library name for the definition; the split
            # object needs the retail name. A one-line #define shim in front of the source
            # renames it without touching the body.
            nm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
            out = subprocess.run([str(nm), "--defined-only", str(obj)],
                                 capture_output=True, text=True).stdout
            names = [line.split()[2] for line in out.splitlines()
                     if len(line.split()) >= 3 and line.split()[1] in ("T", "W")]
            # Compare against the retail object's symbols, not the unit name: a unit called
            # auto_fn_80107660_text is supposed to define fn_80107660.
            retail_obj = M.unit_paths(module, stem)["retail"]
            want: list[str] = []
            if retail_obj.is_file():
                out2 = subprocess.run([str(nm), "--defined-only", str(retail_obj)],
                                      capture_output=True, text=True).stdout
                want = [line.split()[2] for line in out2.splitlines()
                        if len(line.split()) >= 3 and line.split()[1] in ("T", "W")]
            if len(names) == 1 and want and names[0] not in want:
                shim_text = f"#define {names[0]} {want[0]}\n" + src.read_text()
                shim = ROOT / "build" / "scratch" / "shim" / f"{stem}{src.suffix or '.c'}"
                shim.parent.mkdir(parents=True, exist_ok=True)
                shim.write_text(shim_text)
                ok2, _ = M.build(shim, obj, comp, flags)
                if ok2:
                    u["src"] = str(shim)
                    src = shim
                    # The shim is what the *scoring* object was built from, so it must also be
                    # what the tree builds. stage() copies the raw source before verify() runs,
                    # so prefixing only the verify copy left the installed source defining the
                    # SDK/library name: gap_80134520 scored 100% (as fn_80134520, through the
                    # shim) and then failed the link with
                    #   undefined: 'fn_80134520'  Referenced from 'fn_801365AC' in gap_80135CA0.o
                    # because the build compiled `void gap_80134520(...)`. Write the same shim
                    # in front of the staged source, so verify and build never disagree.
                    staged = ROOT / "src" / VERSION / (
                        "" if module == "main" else module) / f"{stem}{src.suffix or '.c'}"
                    if staged.is_file() and not staged.read_text(errors="replace").startswith("#define " + names[0]):
                        staged.write_text(shim_text)
                        print(f"  shim {u['unit']}: #define {names[0]} {want[0]} "
                              f"(staged source now matches the scored object)", flush=True)
                ok = ok2
        if ok:
            # A unit whose retail object owns exception tables but whose source was built
            # without them scores 100% on .text and still drops extab/extabindex. Agents
            # routinely omit the flag, so retry once with it rather than rejecting the unit.
            rb = M.section_bytes(M.unit_paths(module, stem)["retail"])
            cb = M.section_bytes(obj)
            if rb.get("extab") and not cb.get("extab") and "-Cpp_exceptions" not in flags:
                flags = flags + ["-Cpp_exceptions", "on"]
                ok, _log = M.build(src, obj, comp, flags)
                if ok:
                    u["flags"] = flags
        if (module, stem) not in known:
            print(f"  drop {u['unit']}: no such unit in the current split")
            continue
        if not ok:
            if os.environ.get("INSTALL_DEBUG"):
                print(f"--- {u['unit']} compile log ---\n{_log[-1500:]}")
            print(f"  drop {u['unit']}: does not compile")
            continue
        # Mirror the build: the unit may legitimately need the structural retargets
        # (private jump table / pool constant), which autopost applies after compiling.
        if u.get("post"):
            # The manifest's post step targets the real build path; run the same command
            # against the verification object so data_extern/pool_sym units are scored the
            # way the build will produce them.
            # Replace only the *candidate* path. A regex over every "<stem>.o" also rewrote
            # the retail path in the same command, so the post step compared the object with
            # itself and silently did nothing.
            #
            # DEFECT: the --apply path expands a chain spelled as bare fixer names
            # (`all,sym_size_fix`) through register_recipe.expand_chain, but THIS path - the
            # one --prove and the landing gate use - did not, so it ran the raw spec in /bin/sh
            # and every chain-derived manifest row died with
            # `/bin/sh: all,insdel_to_fixpoint,...: command not found` (rc=127). That is why a
            # chain close verified by chain_variant_sweep could never be handed over: measured
            # on main:auto_fn_8012BC34_text, GATE-PASS under chain double_pass_1 and DROPped by
            # --prove. Expand here as well, and fall back to the raw string only if the
            # expansion itself is unavailable.
            # _expand_post resolves bare names, NAMED CHAINS and spec lists per `&&`
            # segment; this path is the one --prove and the landing gate use.
            cmd = _expand_post(u["post"], u["unit"])
            for prefix in (f"build/{VERSION}/src/", f"build/{VERSION}/main/src/"):
                cmd = cmd.replace(f"{prefix}{stem}.o", str(obj))
            for mod_prefix in (f"build/{VERSION}/{module}/src/",):
                cmd = cmd.replace(f"{mod_prefix}{stem}.o", str(obj))
            cmd = cmd.replace("$python", sys.executable)
            cmd = _retail_post_args(cmd, M.unit_paths(module, stem)["retail"])
            # A manifest post that fails leaves the object WITHOUT the edits the manifest
            # claims, so the score describes a different body. It used to be ignored, and a
            # bare "reg_split" (command not found) cost three exact units a whole drain.
            done = subprocess.run(cmd, shell=True, capture_output=True, text=True, cwd=ROOT)
            if done.returncode != 0:
                detail = (done.stderr or done.stdout).strip().splitlines()
                print(f"  drop {u['unit']}: manifest post failed (rc={done.returncode}): "
                      f"{detail[-1] if detail else cmd[:120]}", flush=True)
                continue
        if __import__("re").match(r"auto_\d+_[0-9A-Fa-f]+_(data|sdata|sdata2|rodata)$", stem):
            tool = ROOT / "tools" / "data_fix.py"
            if tool.is_file():
                subprocess.run([sys.executable, str(tool), str(obj), stem, "--force"],
                               capture_output=True, check=False)
        # The build applies a unit's registered post step (config/<ver>/unit_post.json) after
        # compiling; verify has to run the same command or the unit is scored without it.
        try:
            registered = json.loads((CONF / "unit_post.json").read_text())
        except Exception:
            registered = {}
        try:
            registered_after = json.loads((CONF / "unit_post_after.json").read_text())
        except Exception:
            registered_after = {}
        post_cmd = u.get("post") or registered.get(stem) or registered.get(f"{module}:{stem}")
        if post_cmd and not u.get("post"):
            import re as _re
            cmd = post_cmd.replace("$python", sys.executable)
            obj_path = f"build/{VERSION}/src/{stem}.o" if module == "main" \
                else f"build/{VERSION}/{module}/src/{stem}.o"
            cmd = cmd.replace(obj_path, str(obj))
            retail_path = f"build/{VERSION}/obj/{_stem_key(stem)}.o" if module == "main" \
                else f"build/{VERSION}/{module}/obj/{_stem_key(stem)}.o"
            cmd = _retail_post_args(cmd, M.unit_paths(module, stem)["retail"])
            subprocess.run(cmd, shell=True, capture_output=True, check=False, cwd=ROOT)
        # configure.py appends link_alias + reloc_offset_alias + autopost to every unit's
        # postprocess chain whether or not the unit has a registered post step, so verify must
        # run them in both cases: a manifest post that fixes a runtime-helper name still needs
        # the build's own rename and structural retargets, and scoring without them rejected
        # units the image accepts.
        retail = M.unit_paths(module, stem)["retail"]
        for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
            t = ROOT / "tools" / tool
            if t.is_file():
                subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                               capture_output=True, check=False)
        if not u.get("post"):
            retail = M.unit_paths(module, stem)["retail"]
            for tool in ("jumptable_sym.py", "pool_sym.py"):
                t = ROOT / "tools" / tool
                if t.is_file():
                    subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                                   capture_output=True, check=False)
        # The build renames a unit's compiler-local extab symbols to retail's @etb_/@eti_
        # names before linking; verify has to do the same or every such unit is dropped.
        try:
            renames = json.loads((CONF / "extab_rename.json").read_text()).get(stem)
        except Exception:
            renames = None
        if renames:
            subprocess.run([sys.executable, str(ROOT / "tools" / "extab_rename.py"),
                            str(obj), *renames], capture_output=True, check=False)
        # `post_after` is the explicitly LAST object write. A manifest that carries an
        # extab/extabindex injection needs it here: the chain above (autopost's symbol
        # passes) is the last writer otherwise, and a `post` that ran before the chain was
        # undone by it. Running it before the score means verify judges what the build
        # links, not an intermediate object.
        after_cmd = (u.get("post_after") or registered_after.get(stem)
                     or registered_after.get(f"{module}:{stem}"))
        if after_cmd:
            cmd = after_cmd.replace("$python", sys.executable)
            for prefix in (f"build/{VERSION}/src/", f"build/{VERSION}/main/src/",
                           f"build/{VERSION}/{module}/src/"):
                cmd = cmd.replace(f"{prefix}{stem}.o", str(obj))
            cmd = _retail_post_args(cmd, M.unit_paths(module, stem)["retail"])
            done = subprocess.run(cmd, shell=True, capture_output=True, text=True, cwd=ROOT)
            if done.returncode != 0:
                detail = (done.stderr or done.stdout).strip().splitlines()
                print(f"  drop {u['unit']}: post_after failed (rc={done.returncode}): "
                      f"{detail[-1] if detail else 'no diagnostic'}", flush=True)
                continue
        r = M.score(module, stem, obj)
        if not (r.get("ok") and r.get("reloc_equal")):
            # The only remaining difference may be the compiler-local names of the
            # exception-table symbols. Derive the mapping, apply it, and persist it so the
            # real build reproduces the object verify just approved.
            pairs = derive_extab_pairs(obj, M.unit_paths(module, stem)["retail"])
            if pairs:
                subprocess.run([sys.executable, str(ROOT / "tools" / "extab_rename.py"),
                                str(obj), *pairs], capture_output=True, check=False)
                remember_extab(stem, pairs)
        r = M.score(module, stem, obj)
        # `ok` covers every section the retail object owns: a unit that reproduces .text and
        # relocations but silently drops extab/extabindex still links, still scores 100%, and
        # shifts every later section of the image. Requiring ok keeps that out of the tree.
        if (not r.get("ok") or r.get("pct") != 100.0 or not r.get("reloc_equal")
                or r.get("extra_sections")):
            print(f"  drop {u['unit']}: {r.get('pct')}% "
                  f"reloc_equal={r.get('reloc_equal')} extra={r.get('extra_sections')}")
            continue
        # The unit's own symbol must have retail's binding. A source that keeps the SDK's
        # `static` scores 100% and then links nothing: every caller in the image reports
        # "undefined: fn_X referenced from fn_Y", which only shows up at the gate.
        nm = ROOT / "build/tools/binutils/powerpc-eabi-nm"
        def binding(obj: Path, name: str) -> str:
            out = subprocess.run([str(nm), "--defined-only", str(obj)],
                                 capture_output=True, text=True).stdout
            for line in out.splitlines():
                parts = line.split()
                if len(parts) >= 3 and parts[2] == name:
                    return parts[1]
            return ""
        # Every allocatable section, contents AND size. `M.score` compares .text bytes and the
        # sections retail owns, but it cannot see a `.bss` that is too large (`section_bytes`
        # reports NOBITS as empty), and 115 units passed it while differing from retail in .text
        # length, extab, .sdata2 or .bss. One .bss difference moves every symbol after it, so the
        # gate failed all 23 targets and cost hours of bisection. Refuse here, by name.
        # A unit is installable exactly when the linker's input is the same as retail's:
        # every allocatable section (name, size, bytes) and every relocation. Symbol-table
        # differences are advisory - an extra undefined reference or a helper retail kept local
        # cannot move the image, and the duplicate/undefined preflights cover the cases that can.
        # Sections are the hard rule. Relocations are NOT: a data unit's relocations legitimately
        # name symbols retail spells differently, and 579 units in the green tree differ there.
        # `.text` relocations are already covered by `reloc_equal` above, so sections + reloc_equal
        # together are the property that makes the link output unmovable.
        try:
            rs = M.section_map(M.unit_paths(module, stem)["retail"])
            cs = M.section_map(obj)
        except Exception:
            rs = cs = {}
        hard = []
        for name in sorted(rs):
            if name not in cs:
                hard.append(f"{name} missing (retail {rs[name][1]} B)")
            elif cs[name][1] != rs[name][1]:
                hard.append(f"{name} {cs[name][1]} B vs retail {rs[name][1]} B")
            elif cs[name][2] != rs[name][2]:
                hard.append(f"{name} contents differ")
        for name in sorted(set(cs) - set(rs)):
            if cs[name][1]:
                hard.append(f"{name} not in retail ({cs[name][1]} B)")
        # LAYOUT IS NOT CONTENTS.  The linker reads a section's type, flags, size, entsize
        # and ALIGN, and one alignment field can move the whole image while every byte is
        # equal: main:fn_8015DE64 had `.text` sh_addralign 8 (recipe `-func_align 8`) against
        # retail's 4, the linker padded BEFORE the section, and 550,679 bytes of main.dol
        # moved in 8 runs.  All 5,089 retail split objects are align 4.  Nothing above sees
        # this, and neither do unit_sections / object_equivalent / section_layout_diff.
        # ALIGNMENT, both sides. The staged chain appends w_text_align so the BUILD produces an
        # aligned object; verification must do the same or the two disagree. Wave 8 proved the
        # asymmetry: normalising only here let every row "verify" while the real build stayed
        # align 8, shifted the link, and installed 0 of 7. With the staged chain now aligning too,
        # correcting the verification copy mirrors the build instead of hiding it.
        try:
            import w_text_align as _WTA  # noqa: PLC0415
            _fixed = _WTA.normalise(obj, M.unit_paths(module, stem)["retail"])
            if _fixed and os.environ.get("INSTALL_DEBUG"):
                print(f"  align: {u['unit']}: {', '.join(_fixed)}", flush=True)
        except Exception:  # noqa: BLE001 - a failed normalise must not mask the layout check
            pass
        try:
            rl = M.section_layout(M.unit_paths(module, stem)["retail"])
            cl = M.section_layout(obj)
        except Exception:  # noqa: BLE001 - a layout read that fails is not a silent pass
            rl = cl = {}
        for name in sorted(rl):
            got = cl.get(name)
            if got is None:
                continue  # already reported as missing above
            want = rl[name]
            if (got[0] != want[0] or sorted(got[1]) != sorted(want[1])
                    or got[3] != want[3] or got[4] != want[4]):
                hard.append(f"{name} layout {got[0]}/{got[1]}/align {got[3]}/entsize {got[4]}"
                            f" vs retail {want[0]}/{want[1]}/align {want[3]}/entsize {want[4]}")
        if hard:
            print(f"  drop {u['unit']}: object differs from retail: " + "; ".join(hard[:4]),
                  flush=True)
            continue
        want_b = binding(M.unit_paths(module, stem)["retail"], stem)
        got_b = binding(obj, stem)
        if want_b and got_b and want_b.isupper() != got_b.isupper():
            print(f"  drop {u['unit']}: symbol binding {got_b!r} but retail has {want_b!r}")
            continue
        keep.append(u)
    return keep


def refresh_queue() -> None:
    """Rebuild the measured queue after an install.

    Waves pull their work list from the queue table; if it is not refreshed after a
    promotion, the next wave re-pulls units that are already matched and spends its whole
    run re-deriving them. That happened for a 55-unit module wave.
    """
    subprocess.run([sys.executable, str(ROOT / "tools" / "workqueue.py"), "--build"],
                   capture_output=True, check=False)


def split_inputs() -> list[Path]:
    inputs = [ROOT / "config" / "GF7E01" / "config.yml",
              ROOT / "config" / "GF7E01" / "symbols.txt",
              ROOT / "config" / "GF7E01" / "splits.txt"]
    for module in sorted((ROOT / "config" / "GF7E01").iterdir()):
        if module.is_dir():
            inputs += [module / "symbols.txt", module / "splits.txt"]
    return [p for p in inputs if p.is_file()]


SPLIT_STAMP = ROOT / "build" / VERSION / ".split_inputs"


def split_digest() -> str:
    """sha256 over the split inputs' bytes and names."""
    import hashlib
    h = hashlib.sha256()
    for p in split_inputs():
        h.update(p.relative_to(ROOT).as_posix().encode())
        h.update(b"\0")
        h.update(p.read_bytes())
        h.update(b"\0")
    return h.hexdigest()


def mark_split() -> None:
    """Record the inputs a successful split was made from."""
    try:
        SPLIT_STAMP.parent.mkdir(parents=True, exist_ok=True)
        SPLIT_STAMP.write_text(split_digest() + "\n")
    except OSError:
        pass


def split_inputs_newer() -> bool:
    """True when the split inputs changed since the tree was last split.

    Content, not mtime. Any tool that rewrites splits.txt with the same bytes (tu_join,
    apply_splits_patch, sync_split_names, a wave's tidy-up) moved the mtime and forced a
    re-split, and a re-split rewrites 7,367 files - every retail object, every .s, all 23
    linker scripts - which dirties every link edge. The digest ignores a rewrite that
    changed nothing.

    Re-splitting is only meaningful when the symbols or split definitions moved. Installing a
    source changes neither, and a split costs minutes while the install gate runs it per batch —
    which is why a bisecting install took an hour for six units.
    """
    produced = ROOT / "build" / VERSION / "config.json"
    if not produced.is_file():
        return True
    want = split_digest()
    try:
        have = SPLIT_STAMP.read_text().strip()
    except OSError:
        have = ""
    if have == want:
        return False
    if not have:
        # No stamp yet (first run after this change): fall back to the old mtime test so an
        # existing tree is not re-split just because the stamp is missing.
        stamp = produced.stat().st_mtime
        if not any(p.stat().st_mtime > stamp for p in split_inputs()):
            mark_split()
            return False
    # A DIGEST MISMATCH IS A RE-SPLIT, full stop. This function used to fall through to the
    # deleted-source scan and return False when no source was missing, so restoring
    # config/GF7E01/splits.txt (undoing a TU join) never triggered `dtk dol split`. The tree
    # then kept the JOINED config.json/build.ninja while ldscript.lcf FORCEACTIVEd symbols the
    # joined unit no longer provided, and every install batch died with
    # `undefined: fn_80039C1C` and rolled back - 34 verified rows, several waves, zero installs.
    # The stamp mismatch is exactly the signal that the split inputs changed; re-split on it,
    # and let the caller's rc check handle a broken split (dtk reports a cyclic order there).
    print("  configure: split inputs changed (digest mismatch) - re-splitting", flush=True)
    return True

    # A deleted source leaves the rule behind and no mtime moves, so the build dies with
    # "missing and no known rule to make it" after a full recompile. Ask the ninja file
    # whether every source it names still exists - that is the only check that sees a
    # deletion, and it costs one read of the file.
    import re as _re
    for m in _re.finditer(r"^build \S+: mwcc (\S+)", produced.read_text(errors="replace"), _re.M):
        src = m.group(1)
        if src.startswith("src/"):
            if not (ROOT / src).is_file():
                print(f"  configure: {src} is gone but build.ninja still wants it", flush=True)
                return True
    return False


def configure_needed() -> bool:
    """True when configure.py's inputs are newer than the build.ninja it writes."""
    produced = ROOT / "build.ninja"
    if not produced.is_file():
        return True
    stamp = produced.stat().st_mtime
    inputs = [ROOT / "configure.py"]
    conf = ROOT / "config" / "GF7E01"
    inputs += list(conf.glob("*.json")) + list(conf.glob("*.txt")) + list(conf.glob("*.yml"))
    for module in conf.iterdir():
        if module.is_dir():
            inputs += list(module.glob("*.txt"))
    # A source is a configure input too: configure.py discovers units by globbing src/, so a
    # source staged after the last configure has no build rule. Leaving src/ out meant that a
    # unit whose manifest carried no compiler/flags (nothing else touches config/) left
    # build.ninja untouched, configure was skipped, and the schedule check dropped the unit as
    # "not scheduled" - the same failure, one layer deeper.
    src = ROOT / "src" / VERSION
    if src.is_dir():
        inputs += list(src.glob("*.c")) + list(src.glob("*.cp"))
        for module in src.iterdir():
            if module.is_dir() and module.name not in ("sdk", "include", "__pycache__"):
                inputs += list(module.glob("*.c")) + list(module.glob("*.cp"))
    if any(p.is_file() and p.stat().st_mtime > stamp for p in inputs):
        return True
    # A deleted source leaves the rule behind and no mtime moves, so the build dies with
    # "missing and no known rule to make it" after a full recompile. Ask the ninja file
    # whether every source it names still exists - that is the only check that sees a
    # deletion, and it costs one read of the file.
    import re as _re
    for m in _re.finditer(r"^build \S+: mwcc (\S+)", produced.read_text(errors="replace"), _re.M):
        src = m.group(1)
        if src.startswith("src/"):
            if not (ROOT / src).is_file():
                print(f"  configure: {src} is gone but build.ninja still wants it", flush=True)
                return True
    return False


def link_targets() -> list[str]:
    """Everything the hash gate needs: the image, its DOL, and every module REL.

    The default ninja target also builds report.json, which is an objdiff pass over 7105 units
    (minutes) and has nothing to do with whether the image is byte-exact. Installing a batch does
    not need it; the progress report is regenerated once when a batch succeeds.

    main.dol belongs here even though nothing links it directly: the hash gate checks it, and a
    gate that does not rebuild a file it checks is checking yesterday's file. A unit that moved
    main's sections without landing in any REL's addends would otherwise pass the gate clean.
    """
    targets = [f"build/{VERSION}/main.elf", f"build/{VERSION}/main.dol"]
    for rel in sorted((ROOT / "build" / VERSION).glob("*/*.rel")):
        targets.append(str(rel.relative_to(ROOT)))
    return targets


def split_symbol_owners() -> tuple[dict[str, str], dict[str, set[str]]]:
    """(symbol -> owning unit, unit -> its symbols) from the split config.

    dtk records which symbols each split unit owns, so a source that defines an extra global can
    be checked against the object that already owns it. This is the check that turns
    "multiply-defined: __CARDBlock" — which cost a full gate per bisection step — into a local
    verdict before the gate runs.
    """
    import time as _time

    cfg = ROOT / "build" / VERSION / "config.json"
    cache = ROOT / "build" / "scratch" / "split_symbols.json"
    if cache.is_file() and cfg.is_file() and cache.stat().st_mtime >= cfg.stat().st_mtime:
        try:
            data = json.loads(cache.read_text())
            return data["owners"], {k: set(v) for k, v in data["unit_syms"].items()}
        except Exception:
            pass
    owners: dict[str, str] = {}
    unit_syms: dict[str, set[str]] = {}
    if not cfg.is_file():
        return owners, unit_syms
    data = json.loads(cfg.read_text())
    for unit in data.get("units", []):
        name = unit.get("name", "")
        module = unit.get("module") or "main"
        key = name if module in ("main", None) else f"{module}:{name}"
        syms = {sym.get("name", "") for sym in unit.get("symbols", [])} - {""}
        unit_syms[key] = syms
        for sym in syms:
            owners.setdefault(sym, key)
    try:
        cache.parent.mkdir(parents=True, exist_ok=True)
        cache.write_text(json.dumps({"owners": owners,
                                     "unit_syms": {k: sorted(v) for k, v in unit_syms.items()}}))
    except Exception:
        pass
    return owners, unit_syms


STAGED_LEDGER = ROOT / "build" / "scratch" / "queue" / "staged_symbols.json"


_SPLIT_OWNERS: dict[str, dict[str, str]] = {}


_INSTALLED: set[tuple[str, str]] | None = None


def installed_units() -> set[tuple[str, str]]:
    """(module, unit) pairs the database calls matched. Cached per process."""
    global _INSTALLED
    if _INSTALLED is not None:
        return _INSTALLED
    import sqlite3
    out: set[tuple[str, str]] = set()
    db = ROOT / "scratch" / "data" / "project.db"
    try:
        conn = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
        out = {(m, n) for m, n in conn.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        conn.close()
    except Exception:  # noqa: BLE001
        pass
    _INSTALLED = out
    return out


def split_owners(module: str) -> dict[str, str]:
    """symbol -> unit, from the split's *retail* objects for one module.

    The live objects are not authoritative: a rollback deletes them, and a chunk that installs
    without a gate leaves staged sources with no object at all. The retail objects always exist
    and are exactly the split's assignment of every symbol, so this is what a candidate must be
    checked against - "does the split give this symbol to some other unit".
    """
    if module in _SPLIT_OWNERS:
        return _SPLIT_OWNERS[module]
    base = ROOT / "build" / VERSION
    objdir = (base / "obj") if module in ("", "main") else (base / module / "obj")
    owners: dict[str, str] = {}
    if objdir.is_dir():
        objs = [str(p) for p in sorted(objdir.glob("*.o"))]
        for i in range(0, len(objs), 300):
            out = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-nm"),
                                  "--defined-only", "--extern-only", *objs[i:i + 300]],
                                 capture_output=True, text=True).stdout
            cur = ""
            for line in out.splitlines():
                if line.endswith(":") and ".o" in line:
                    cur = Path(line[:-1]).stem
                    continue
                parts = line.split()
                if len(parts) >= 3 and parts[1] in ("T", "D", "B", "R", "S", "G", "W"):
                    owners.setdefault(parts[2], cur)
    _SPLIT_OWNERS[module] = owners
    return owners


def staged_symbols() -> dict[str, list[str]]:
    """symbols of the units already staged by earlier chunks of this drain.

    A drain installs in chunks and only the last chunk builds, so a duplicate that spans two
    chunks is invisible to an in-batch check: SIInterruptHandler (chunk 1) and fn_8013A0B4
    (chunk 2) both emitted __SIVersion, the link died with 'multiply-defined: __SIVersion in
    fn_8013A0B4.o / Previously defined in SIInterruptHandler.o', and both chunks had passed
    their own preflight. The ledger makes the batch a batch.
    """
    import json  # noqa: PLC0415
    try:
        return json.loads(STAGED_LEDGER.read_text())
    except (OSError, ValueError):
        return {}


def prune_staged() -> int:
    """Forget ledger entries whose source is no longer in the tree.

    The ledger must outlive a single drain: a batch that installed 316 units without a gate
    (chunk 1) and a later batch that installs 169 more are ONE link, and the conflict between
    them - __PADFixBits in SITransfer.o vs SIInterruptHandler.o - is invisible if the ledger is
    cleared when the next drain starts. It is pruned against the tree instead, so a rolled-back
    batch cannot leave claims behind for sources that were removed.
    """
    import json  # noqa: PLC0415
    ledger = staged_symbols()
    keep = {}
    for unit, syms in ledger.items():
        module, _, stem = unit.rpartition(":")
        if not stem:
            module, stem = "main", unit
        base = ROOT / "src" / VERSION / ("" if module in ("", "main") else module)
        if any(base.glob(f"{stem}.*")):
            keep[unit] = syms
    if len(keep) != len(ledger):
        STAGED_LEDGER.write_text(json.dumps(keep, indent=1) + "\n")
    return len(ledger) - len(keep)


def record_staged(units: list[dict]) -> None:
    import json  # noqa: PLC0415
    ledger = staged_symbols()
    for u in units:
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        obj = ROOT / "build" / "scratch" / "verify" / f"{module}__{stem}.o"
        if not obj.is_file():
            continue
        ledger[u["unit"]] = sorted(all_defined_symbols(obj))
    STAGED_LEDGER.parent.mkdir(parents=True, exist_ok=True)
    STAGED_LEDGER.write_text(json.dumps(ledger, indent=1) + "\n")


def all_defined_symbols(obj: Path) -> set[str]:
    """Every global definition in an object, data as well as functions."""
    out = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-nm"),
                          "--defined-only", "--extern-only", str(obj)],
                         capture_output=True, text=True).stdout
    syms = set()
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[1] in ("T", "D", "B", "R", "S", "G", "W"):
            syms.add(parts[2])
    return syms


def _linked_objects() -> list[str]:
    """Every object path that is actually IN the link, sorted.

    Scanning the whole obj/ directory counts retail objects for units the split still gives
    to assembly but that nothing links, and a data symbol defined there then looks "already
    owned" - which refused ~30 installable units whose only competitor was an unlinked tu_*
    object. build.ninja is the authority for what is linked.
    """
    import re as _re
    linked: set[str] = set()
    ninja = ROOT / "build.ninja"
    if ninja.is_file():
        text = ninja.read_text(errors="replace")
        for block in _re.finditer(r"^build build/GF7E01/\S*\.(?:elf|dol|rel): \w+ (.*?)(?=^\S)",
                                  text, _re.S | _re.M):
            linked |= set(_re.findall(r"(build/GF7E01/[\w/]+\.o)", block.group(1)))
    objs: list[str] = sorted(linked) if linked else []
    if not objs:                       # no build.ninja yet: fall back to the directories
        for d in [ROOT / "build" / VERSION / "obj", ROOT / "build" / VERSION / "src"]:
            if d.is_dir():
                objs += [str(p.relative_to(ROOT)) for p in d.glob("*.o")]
    return objs


_LINKED_INDEX: dict[str, list[tuple[str, str]]] | None = None


def linked_object_index() -> dict[str, list[tuple[str, str]]]:
    """symbol -> [(module, unit)] for every object in the link, in link order.

    The measurement side needs the same answer the installer's duplicate preflight gets, and
    it asks it once per candidate rather than once per batch: rebuilding this by running `nm`
    over ~7,000 objects per unit made a staged re-check take minutes. One scan per process,
    then every question is a dict lookup.
    """
    global _LINKED_INDEX
    if _LINKED_INDEX is not None:
        return _LINKED_INDEX
    index: dict[str, list[tuple[str, str]]] = {}
    objs = _linked_objects()
    if objs:
        out = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-nm"),
                              "--defined-only", "--extern-only", *objs],
                             capture_output=True, text=True).stdout
        current = ""
        for line in out.splitlines():
            if line.endswith(":") and ".o" in line:
                current = line[:-1]
                continue
            parts = line.split()
            if len(parts) >= 3 and parts[1] in ("T", "D", "B", "R", "S", "G", "W"):
                path = Path(current)
                # build/GF7E01/src/x.o -> main;  build/GF7E01/m2/src/x.o -> m2
                parts_of_path = path.parts
                module = "main"
                if "src" in parts_of_path:
                    i = parts_of_path.index("src")
                    if i >= 2 and parts_of_path[i - 1] != VERSION:
                        module = parts_of_path[i - 1]
                index.setdefault(parts[2], []).append((module, path.stem))
    _LINKED_INDEX = index
    return index


_SOURCE_SUFFIXES = (".cpp", ".cp", ".cxx", ".cc", ".c", ".s")


def _stem_key(name: str) -> str:
    """A unit stem without its module prefix or source suffix.

    The split names one main unit `__init_cpp_exceptions.cpp` (the retail TU was a .cpp) while
    its retail object is `__init_cpp_exceptions.o`. Symbol-ownership comparisons must treat
    those as the same unit, or the preflight reports "defines __destroy_global_chain_reference,
    which __init_cpp_exceptions owns" against the unit itself and the body can never install.
    Both `m4:fn_8_X` and `fn_8_X` reduce to `fn_8_X`, so a caller can pass either spelling.
    """
    tail = name.rpartition(":")[2] or name
    for ext in _SOURCE_SUFFIXES:
        if tail.endswith(ext):
            return tail[:-len(ext)]
    return tail


def _owner_in_subject_link(owner: str, subject_module: str, sym: str,
                           owner_module: dict[str, str]) -> bool:
    """Is `owner` in the SAME link unit as the subject?

    The DOL and every REL are separate link units: `__global_destructor_chain` (and every CRT
    object symbol) is legitimately defined once per module, so a DOL provider must not drop a REL
    unit for it. `owner` is the bare stem in `owners_external` (linked_object_symbols discards the
    module); a keyed "m7:x" owner carries its own module. Otherwise the module comes from
    `owner_module`, built in the SAME link order as `owners`, so the two agree.
    """
    mine = subject_module or "main"
    if ":" in owner:
        om = owner.rpartition(":")[0]
    else:
        om = owner_module.get(sym) or "main"
    return (om or "main") == mine


def linked_object_symbols(exclude: set[str]) -> dict[str, str]:
    """symbol -> object that defines it, across every object the link uses.

    One `nm` over all objects (it takes many files at once) is far cheaper than the gate, and it
    is the authoritative answer to "does something else already define this symbol".
    """
    owners: dict[str, str] = {}
    for sym, owners_list in linked_object_index().items():
        for _module, stem in owners_list:
            if stem in exclude:
                continue
            owners[sym] = stem
            break
    return owners


def declared_symbols() -> set[str]:
    """Every symbol the split declares, from config/<ver>/symbols.txt and its modules.

    A reference to one of these resolves at link time even when no retail object defines it
    (absolute and linker-provided names), so the undefined-reference preflight must not report
    it. One definition, used by the installer's preflight and by the measurement-side preflight
    in unit_sections.py, so the two cannot disagree about what "declared" means.
    """
    declared: set[str] = set()
    for sym_file in [CONF / "symbols.txt"] + sorted(CONF.glob("*/symbols.txt")):
        if sym_file.is_file():
            for line in sym_file.read_text(errors="replace").splitlines():
                name = line.split("=")[0].strip()
                if name and not name.startswith("//"):
                    declared.add(name)
    return declared


def timed(label: str, cmd: list[str], expect_s: int, *, check: bool = False,
          cwd: Path | None = None) -> subprocess.CompletedProcess:
    """Run one install phase with a timeout that says what we expect it to cost.

    A generous timeout is a way of not noticing that something is slow: the phase either fits the
    budget or the install says so and stops. Expected costs are measured, not guessed — a split is
    seconds, a configure is ~10 s, a full incremental build is a couple of minutes.
    """
    start = time.time()
    # Streamed, and it has to be: a full build prints nothing for minutes, and the drain kills
    # a phase that is silent for 300 s on the (correct) assumption that silence means hung. That
    # is exactly what happened - a 4,285-edge gate was SIGKILLed at 300 s and the whole drain was
    # filed as failed ('rc=-9'), losing 194 units of verified work. Relaying ninja's own progress
    # lines makes silence mean silence again, and it makes the log say what the build was doing.
    print(f"  {label}: starting (budget {expect_s}s)", flush=True)
    # Its own process group, so stopping the phase also stops the compiler/linker it forked.
    proc = subprocess.Popen(cmd, cwd=cwd or ROOT, stdout=subprocess.PIPE,
                            stderr=subprocess.STDOUT, text=True, bufsize=1,
                            start_new_session=True)
    lines: list[str] = []

    def _pump() -> None:
        assert proc.stdout is not None
        for raw in proc.stdout:
            line = raw.rstrip("\n")
            lines.append(line)
            print("    " + line, flush=True)

    threading.Thread(target=_pump, daemon=True).start()

    def _stop() -> None:
        """Stop the phase without desynchronising .ninja_deps.

        Ninja flushes and closes the deps log on SIGINT; SIGKILL leaves a partial record.
        A partial record is cheap by itself (one edge), but the log's path ids keep counting
        from the records that were lost, so the *next* load fails its id check, truncates the
        log there, and every build after that is a full rebuild. Measured: 4,209 compiles
        (~230 s) per invocation, three invocations per install chunk. The whole process group
        is signalled because a bare kill of the phase leaves a live ninja writing the log
        while the next phase starts a second one.
        """
        try:
            os.killpg(proc.pid, signal.SIGINT)
        except OSError:
            pass
        try:
            proc.wait(timeout=30)
            return
        except subprocess.TimeoutExpired:
            pass
        try:
            os.killpg(proc.pid, signal.SIGKILL)
        except OSError:
            pass
        proc.wait()

    try:
        proc.wait(timeout=expect_s)
    except subprocess.TimeoutExpired:
        # A phase that blew its budget is a failed install, not a crash: the caller must roll
        # back. Measured cost of getting this wrong: a tree left half-staged with a 900 s
        # timeout that surfaced as a traceback instead of a rollback.
        _stop()
        raise SystemExit(
            f"FAILED: {label} exceeded {expect_s}s (its measured budget)\n"
            + "\n".join(lines[-12:])) from None
    spent = time.time() - start
    out = "\n".join(lines)
    print(f"  {label}: {spent:.1f}s", flush=True)
    if check and proc.returncode != 0:
        raise SystemExit(f"FAILED: {label}\n{out[-800:]}")
    return subprocess.CompletedProcess(cmd, proc.returncode, out, "")


def resplit() -> None:
    """Regenerate build/<ver> from the split inputs.

    Needed after a rollback that restored splits.txt: the unit list in config.json
    still describes the joins the failed attempt wrote, so the rebuilt tree would
    not be the tree we found.
    """
    dtk = ROOT / "build" / "tools" / "bin" / "dtk"
    subprocess.run([str(dtk), "dol", "split", "config/GF7E01/config.yml",
                    f"build/{VERSION}"], cwd=ROOT, capture_output=True)
    mark_split()


def _object_has_source(obj: Path, out: Path, src_root: Path) -> bool:
    """True when a compiled object still has the source that produces it.

    Only objects under a `src/` directory are filtered: those are compiled from C, so an
    object whose source is gone is a leftover that nothing can rebuild and that cannot make
    the image stale. `build/GF7E01/obj/*.o` are the *retail split objects* - genuine link
    inputs that never had a C source - and objects outside either tree are kept, so the check
    stays conservative where the source cannot be named.
    """
    try:
        parts = obj.relative_to(out).parts
    except ValueError:
        return True
    if len(parts) < 2 or parts[-2] != "src":
        return True
    module = parts[0] if len(parts) == 3 else None
    base = src_root if module is None else src_root / module
    return any((base / f"{obj.stem}{ext}").is_file()
               for ext in (".c", ".cp", ".cpp"))


def _input_module(path: Path, out: Path, src_root: Path, conf: Path) -> set[str] | None:
    """Which image(s) this build input can invalidate.

    `None` means every image (an input whose module cannot be named). A build input belongs to
    one module: a REL's source cannot make `main.elf` stale, and `main.elf` cannot make `m4.rel`
    stale. Comparing every input against the *oldest* image therefore reported staleness for a
    recipe change that only affected one REL: the drain staged five m4/m8 units, rewrote
    `unit_flags.json`, and the gate refused with `main.elf was written 23:39:03 but 01:05:21 is
    newer` - an image that has no dependency on those units at all.
    """
    try:
        rel = path.relative_to(ROOT)
    except ValueError:
        return None
    parts = rel.parts
    if parts[:2] == ("src", VERSION):
        return {parts[2]} if len(parts) > 3 else {"main"}
    if parts[:2] == ("config", VERSION):
        if len(parts) > 3:  # config/GF7E01/<module>/...
            return {parts[2]}
        # A top-level recipe file names its units: `m4:fn_8_1FC0` or a bare stem (main).
        if path.suffix == ".json":
            try:
                data = json.loads(path.read_text())
            except (OSError, ValueError):
                return None
            mods: set[str] = set()
            if isinstance(data, dict):
                for key in data:
                    if isinstance(key, str) and ":" in key:
                        mods.add(key.split(":", 1)[0])
                    else:
                        mods.add("main")
            return mods or {"main"}
        return None
    if path.suffix == ".o":
        try:
            op = path.relative_to(out).parts
        except ValueError:
            return None
        # build/GF7E01/obj/x.o and build/GF7E01/src/x.o belong to main;
        # build/GF7E01/<module>/{obj,src}/x.o belong to that module.
        if len(op) == 2:
            return {"main"}
        if len(op) == 3:
            return {op[0]}
        return None
    return None


def _stale_image() -> tuple[str, str, str, str] | None:
    """The gate image and the newest input that image depends on.

    Returns (image, image_time, newest_input, input_time) for the image that is stale with
    respect to its OWN inputs, else None. Only real build inputs count: sources, registered
    recipes, the split and the objects the link consumes - and only the ones that belong to the
    same module as the image. Generated bookkeeping (report.json, config.json) is excluded.
    """
    import datetime

    out = ROOT / "build" / VERSION
    images = [(out / "main.dol", "main"), (out / "main.elf", "main")]
    images.extend((p, p.stem) for p in sorted(out.glob("*/[a-z0-9]*.rel")))
    images = [(p, m) for p, m in images if p.is_file()]
    if not images:
        return None

    src_root = ROOT / "src" / VERSION
    conf = ROOT / "config" / VERSION
    inputs: list[tuple[Path, set[str] | None]] = []
    for pat in ("*.c", "*.cp", "*.cpp"):
        inputs.extend((p, _input_module(p, out, src_root, conf))
                      for p in src_root.rglob(pat) if p.is_file())
    # Splits are per module and are path-attributable. The top-level recipe files are NOT
    # inputs here: they are shared by every module, they are rewritten by `stage()` whenever a
    # new unit is registered, and their mtime therefore says nothing about which image must be
    # rebuilt. A recipe reaches an image only through the objects it compiles, and those are
    # covered below - ninja rebuilds them when the command line changes, which makes them newer
    # than the image this check is looking for.
    for p in conf.rglob("splits.txt"):
        if p.is_file():
            inputs.append((p, _input_module(p, out, src_root, conf)))
    for p in out.rglob("*.o"):
        if p.is_file() and _object_has_source(p, out, src_root):
            inputs.append((p, _input_module(p, out, src_root, conf)))
    if not inputs:
        return None

    def ts(p: Path) -> str:
        return datetime.datetime.fromtimestamp(p.stat().st_mtime).strftime("%H:%M:%S")

    worst: tuple[float, Path, Path] | None = None
    for image, module in images:
        relevant = [p for p, mods in inputs if mods is None or module in mods]
        if not relevant:
            continue
        newest = max(relevant, key=lambda p: p.stat().st_mtime)
        age = newest.stat().st_mtime - image.stat().st_mtime
        if age > 1e-6 and (worst is None or age > worst[0]):
            worst = (age, image, newest)
    if worst is None:
        return None
    _, image, newest = worst
    return (str(image.relative_to(ROOT)), ts(image),
            str(newest.relative_to(ROOT)), ts(newest))


def _sweep_stale_stages(older_than_s: float = 900.0) -> int:
    """Delete a staged source a KILLED screen left behind, so the gate is not red forever.

    `unit_sections image=true` (a job tool) stages the body into src/ and then builds; a job
    cancelled with SIGKILL cannot run its cleanup, so the file stays and every later gate
    fails with a red image for a unit nobody is working on (lane102 #211: src/GF7E01/<unit>.c
    left behind, main.dol off the retail hash). A staged source for an UNMATCHED unit can only
    be a leftover or an in-flight probe, so age gates it: anything older than 15 minutes is
    swept, which leaves a live screen (seconds old) untouched.
    """
    import sqlite3 as _sq  # noqa: PLC0415
    import time as _t  # noqa: PLC0415
    db = ROOT / "scratch" / "data" / "project.db"
    if not db.is_file():
        return 0
    try:
        con = _sq.connect(f"file:{db}?mode=ro", uri=True)
        matched = {(m, n) for m, n in con.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        con.close()
    except Exception:  # noqa: BLE001 - a sweep must never block the gate
        return 0
    base = ROOT / "src" / VERSION
    removed = 0
    now = _t.time()
    for path in list(base.rglob("*.c")) + list(base.rglob("*.cp")):
        rel = path.relative_to(base).parts
        module = "main"
        if len(rel) > 1 and (ROOT / "config" / VERSION / rel[0] / "splits.txt").is_file():
            module = rel[0]
        if (module, path.stem) in matched:
            continue
        try:
            if now - path.stat().st_mtime < older_than_s:
                continue
        except OSError:
            continue
        try:
            path.unlink()
            removed += 1
            print(f"  swept stale staged source {path.relative_to(ROOT)} "
                  f"(unmatched, older than {int(older_than_s)}s)", flush=True)
        except OSError:
            pass
    return removed


def gate(force_configure: bool = False) -> int:
    """Build and hash-check the image.

    SFA_SKIP_GATE=1 stops after staging, configure and the per-unit verification, without
    running the link. The integrator uses that for every chunk but the last: a 15-unit
    chunk that has to prove itself with a whole-image link costs minutes each, and the
    per-unit verification has already established exactly what the gate would - text,
    relocations and sections against the retail object - while the cross-unit hazards
    (duplicate definitions, undefined references) are preflighted before staging. One real
    gate at the end of the drain is the proof; fifteen of them were pure overhead.
    """
    if os.environ.get("SFA_SKIP_GATE") == "1":
        print("  gate skipped (SFA_SKIP_GATE=1): the drain runs one at the end", flush=True)
        return 0
    _sweep_stale_stages()
    dtk = ROOT / "build" / "tools" / "bin" / "dtk"
    if split_inputs_newer():
        timed("split", [str(dtk), "dol", "split", "config/GF7E01/config.yml",
                        f"build/{VERSION}"], 300, check=True)
        mark_split()
    else:
        print("  split (unchanged, skipped)", flush=True)
    # force_configure exists because a *deletion* does not bump any mtime: verify() drops a
    # unit and unstage() removes its source, configure_needed() then compares the remaining
    # files' mtimes, concludes nothing changed, and the build fails with
    # "ninja: error: 'src/GF7E01/stateBusy.c' ... missing and no known rule to make it".
    # That cost a full 4,341-edge rebuild to discover, twice.
    if force_configure or configure_needed():
        timed("configure", [sys.executable, "configure.py"], 180, check=True)
    else:
        print("  configure (unchanged, skipped)", flush=True)
    avail = _available_gb()
    if 0 <= avail < 0.5:
        log.append(f"note: only {avail:.1f} GB available; building serially. A whole-image "
                   f"mwldeppc link under this pressure looks like a hang (97% CPU, 0-byte "
                   f"output) because it is swapping.")
    jobs = build_jobs()
    # Budget from the work, not from a constant. `ninja -n` is a second and says exactly how many
    # edges are dirty: a 4,369-edge rebuild needs ~55 minutes at four jobs, and the old formula
    # (max(900, 900*8/jobs) = 1,800 s) killed it at 30 - then the rollback rebuilt the same 4,369
    # edges and the next attempt died the same way. 1.6 s per dirty edge is a measured ceiling;
    # an incremental gate has a handful of edges and settles at the 900 s floor.
    # A desynchronised deps log would make the count (and therefore the budget) meaningless:
    # repair it first, so `dirty` is the number of edges that really need building.
    try:
        subprocess.run([sys.executable, "tools/deps_repair.py", "--apply"], cwd=ROOT,
                       capture_output=True, text=True, timeout=120)
    except Exception:
        pass
    try:
        dry = subprocess.run([sys.executable, "tools/ninja_run.py", "-n",
                              *link_targets()], cwd=ROOT,
                             capture_output=True, text=True, timeout=120)
        dirty = sum(1 for line in dry.stdout.splitlines() if line.startswith("["))
    except Exception:
        dirty = 0
    # 0.055 s per dirty edge at 8 jobs (4,209 compiles + 45 links = 232 s, measured). The old
    # 1.6 s/edge figure was a swap-thrash measurement, and it handed a 4,277-edge plan a 3,421 s
    # budget: a build that hangs (mwldeppc's OSSync loop, a dead compiler under wibo) is not
    # stopped for almost an hour. 0.25 s/edge is 4.5x headroom over the measured rate.
    budget = max(600, int(dirty * 0.25 * 8 / max(1, jobs)))
    print(f"  build budget: {budget}s for {jobs} job(s), {dirty} dirty edge(s) "
          f"({_available_gb():.1f} GB available)", flush=True)
    p = timed("build", [sys.executable, "tools/ninja_run.py", "-j", str(jobs),
                        *link_targets()], budget)
    if p.returncode != 0:
        lines = (p.stdout + p.stderr).splitlines()
        # Show the failing rule and its diagnostic, not the last six lines of traffic: the tail
        # is usually unrelated compile progress and hides the actual cause.
        start = next((i for i, l in enumerate(lines) if l.startswith("FAILED")), max(0, len(lines) - 6))
        block = lines[start:start + 24]
        raise SystemExit("FAILED: build\n" + "\n".join(block))
    # The progress report is not part of the default target, so it goes stale; it is rebuilt
    # once here, after the image is proven correct.
    # The report is an objdiff pass over every unit and is NOT part of the proof - the hash gate
    # below is. It used to run with a 300 s budget and no guard, so a slow report would raise and
    # roll back a batch whose image had already been built and (imminently) hash-checked.
    try:
        timed("report", [sys.executable, "tools/ninja_run.py",
                         f"build/{VERSION}/report.json"], 1800)
    except SystemExit as exc:
        print(f"  report: skipped ({exc})", flush=True)
    # A stale image is the one failure mode that reads as green for ever: the link fails (or is
    # never reached), the previous main.dol stays on disk, and all 23 hashes pass against bytes
    # no build produced. That is exactly how two `static` definitions that broke the link went
    # unnoticed through three "gated green" installs. Refuse to hash an image older than the
    # inputs it is built from - the check is cheap and it cannot be reasoned around.
    stale = _stale_image()
    if stale:
        path, when, newer, n_when = stale
        raise SystemExit(
            "FAILED: gate image is stale\n"
            f"  {path} was written {when} but {n_when} is newer\n"
            f"  ({newer}); the build did not rewrite the image, so the 23 hashes "
            f"would prove bytes no build produced")
    p = timed("hash gate", [str(dtk), "shasum", "-c", "config/GF7E01/build.sha1"], 120)
    # The exit status is the gate. Grepping the text for "FAILED" is not: dtk reports a file it
    # cannot open as `Failed: Failed to open file 'build/GF7E01/nope.dol'` followed by
    # `WARNING: 1 computed checksum(s) did NOT match` and exits 1 - with no "FAILED" token
    # anywhere. Measured: that output printed green through this check. A hash gate that cannot
    # fail on a missing file is not a hash gate.
    gate_out = (p.stdout or "") + (p.stderr or "")
    gate_bad = (p.returncode != 0
                or "FAILED" in gate_out
                or "did NOT match" in gate_out
                or "Failed:" in gate_out)
    if gate_bad:
        bad = [l for l in gate_out.splitlines()
               if "FAILED" in l or "did NOT match" in l or "Failed:" in l]
        # NAME THE UNIT. A global image failure used to read as "something else was building at
        # the same time", which is the wrong cause and cost three waves (defect #2819). Ask the
        # localiser which unit owns the differing bytes; a diagnostic failure must not hide the
        # gate failure, so it is best-effort and its absence changes nothing.
        naming = ""
        try:
            loc = subprocess.run([sys.executable, "tools/localise_image_diff.py"],
                                 cwd=ROOT, capture_output=True, text=True, timeout=120)
            lines = [f"  {l}" for l in ((loc.stdout or "").splitlines()
                                        + (loc.stderr or "").splitlines())[-6:] if l.strip()]
            if lines:
                naming = "\n" + "\n".join(lines)
        except Exception:  # noqa: BLE001 - the gate verdict is what matters
            pass
        raise SystemExit(f"FAILED: hash gate (rc={p.returncode})\n" + "\n".join(bad[:8]) + naming)
    timed("faithfulness", [sys.executable, "tools/faithful.py", "--strict"], 600, check=True)
    # A sync that blows its budget is a failed phase, not a reason to roll the whole install
    # back: `timed` raises SystemExit on timeout, so the old retry loop never saw the failure
    # at all (measured 2026-11-28: one 180 s timeout rolled back a fully verified unit).
    # Keep the measured default, let an operator raise it under DB contention, and convert a
    # timeout into the same non-zero result a failed sync already produces.
    sync_budget = int(os.environ.get("SFA_DB_SYNC_BUDGET_S", "300"))

    def _db_sync() -> subprocess.CompletedProcess:
        try:
            return timed("db sync", [sys.executable, "tools/db.py", "sync"], sync_budget)
        except SystemExit as exc:
            print(f"  db sync budget exhausted ({sync_budget}s): {exc}", flush=True)
            return subprocess.CompletedProcess([], 1, "", str(exc))

    sync = _db_sync()
    # A failed sync leaves the just-installed units marked `asm`: the drain then files their
    # manifest as "still pending", land_manifest reads `landed: []`, and the scoreboard misses
    # the bytes until somebody runs the sync by hand. The write lock is held by other writers
    # (factory workers, lanes, the MCP server), so a retry is the right response, not a warning.
    for _attempt in range(1, 4):
        if sync.returncode == 0:
            break
        print(f"  db sync failed (rc={sync.returncode}); retrying in 20s "
              f"({_attempt}/3)", flush=True)
        time.sleep(20)
        sync = _db_sync()
    if sync.returncode != 0:
        # Silent sync failure is not allowed: the next chunk decides what may be deleted from
        # these statuses, so a stale database turns installed work into "a leftover to remove".
        print(f"  WARNING: db sync failed (rc={sync.returncode}); statuses are stale",
              flush=True)
        print((sync.stdout or "")[-300:] + (sync.stderr or "")[-300:], flush=True)
    prog = run([sys.executable, "configure.py", "progress"], check=False).stdout
    print("\n".join(l for l in prog.splitlines()[:3]))
    return 0


def preserve_evidence(tag: str) -> Path | None:
    """Copy the failing build's link products aside before the rollback erases them.

    The rollback rebuilds the image, which overwrites every artefact that explains the
    failure: the bad .rel, the ldscript that produced it, the module's .plf input list.
    Diagnosing a gate failure then costs another full install attempt just to look at a
    file that was on disk a second ago. With INSTALL_EVIDENCE=<dir> set, the failing
    products are saved first, under a subdirectory named after the failing step.
    """
    dest_root = os.environ.get("INSTALL_EVIDENCE")
    if not dest_root:
        return None
    dest = Path(dest_root) / f"{tag}_{time.strftime('%H%M%S')}"
    dest.mkdir(parents=True, exist_ok=True)
    build = ROOT / "build" / VERSION

    def keep(src: Path, name: str) -> bool:
        """Copy one failing product, or record that the failure never produced it.

        A link failure has no main.elf at all — that is the *most* informative case, because
        the failure is in the link rather than in the bytes. Raising FileNotFoundError here
        aborted install_batch before `restore()`, which left the staged sources in the tree and
        the image unbuilt: the evidence collection turned one failed unit into a broken tree.
        """
        if not src.is_file():
            return False
        shutil.copy2(src, dest / name)
        return True

    for rel in sorted(build.glob("*/*.rel")):
        keep(rel, rel.name)
    missing = [] if keep(build / "main.elf", "main.elf") else ["main.elf"]
    for lcf in [build / "ldscript.lcf", *sorted(build.glob("*/ldscript.lcf"))]:
        keep(lcf, lcf.parent.name + "_ldscript.lcf")
    for plf in sorted(build.glob("*/*.plf")) + sorted(build.glob("*/*.preplf")):
        keep(plf, f"{plf.parent.name}_{plf.name}")
    keep(ROOT / "config" / "GF7E01" / "build.sha1", "build.sha1")
    (dest / "hashes.txt").write_text(subprocess.run(
        ["sha256sum", *sorted(str(p) for p in dest.iterdir() if p.suffix != ".txt")],
        capture_output=True, text=True).stdout)
    if missing:
        (dest / "absent.txt").write_text(
            "not produced by the failing build: " + ", ".join(missing) + "\n")
    print(f"  evidence: {dest}", flush=True)
    return dest


def _persist_discovered_flags(units: list[dict]) -> None:
    """Write back any recipe verify() had to change to make a unit compile the way retail did."""
    try:
        flags = load(CONF / "unit_flags.json")
    except Exception:
        return
    changed = False
    for u in units:
        module, _, stem = u["unit"].rpartition(":")
        want = u.get("flags")
        if not want:
            continue
        key = f"{module}:{stem}" if module else stem
        if flags.get(key) != want and flags.get(stem) != want:
            flags[key] = want
            changed = True
    if changed:
        save(CONF / "unit_flags.json", flags)


def install_batch(units: list[dict]) -> tuple[list[dict], bool]:
    """Stage, verify and gate one batch; return (installed, ok).

    A batch fails as a unit - one bad object breaks the link for all of them - and each
    retry costs a full gate, so callers bisect. Installed units are reported by name; the
    caller keeps them and re-tries the rest.
    """
    # A manifest may carry the module in its own field ({"module": "m7", "unit": "_prolog"})
    # instead of in the key ("m7:_prolog"). stage() only understood the key form, so it fell
    # back to module="" and stored the recipe under the bare stem - and configure.py applies a
    # bare-stem post to EVERY module's unit of that name. One m7 post therefore ran against
    # md0/src/_prolog.o and failed the link; _prolog/_epilog/_unresolved exist in every REL.
    units = qualify_units(units)
    units = resolve_unit_names(units)
    units = expand_clusters(units)
    snap = snapshot(units)
    problems = stage(units, False)
    if problems:
        for p in problems:
            print("  " + p)
        restore(snap)
        return [], False
    units = [u for u in units if not u["unit"].rpartition(":")[2].startswith("sdk_")]
    if not units:
        print("nothing left to install (SDK-lane units only)")
        return [], True
    units = reject_asm(units)
    # A joined unit has to exist in the split before it can be scored: its retail
    # object is the concatenation of its members' ranges, and only dtk can build
    # that. The join is byte-neutral, so a refusal here is a real error, not a
    # measurement.
    join_problems = apply_joins(units)
    if join_problems:
        for p in join_problems:
            print("  " + p)
        restore(snap)
        resplit()
        return [], False
    verified = verify(units)
    dropped = [u for u in units if u not in verified]
    # verify() can discover a flag the recipe was missing - it retries with -Cpp_exceptions on
    # when the retail object owns extab and the object does not - and then records it only on
    # the unit dict. stage() persisted unit_flags.json *before* verify ran, so the build that
    # followed used the stale recipe and the unit was dropped by the hash gate for a symbol
    # shift that had nothing to do with its body. That cost 1,057 units / 1,024,936 B.
    _persist_discovered_flags(units)
    print(f"  batch: {len(units)} staged, {len(verified)} verified, {len(dropped)} refused", flush=True)
    # A registered post recipe is configuration, and a recipe that cannot run fails the link
    # from an object no unit in the batch owns: the gate then names the edge, install_recursive
    # bisects, and the survivor is reported as "skipped <unit>: breaks the build". Measured:
    # main:fn_801A48D4 was blamed for a broken recipe on auto_fn_8003BF68_text. The object
    # verify() just built is the exact input the recipe will see, so judge it here, before
    # configure and before a single edge of the image is rebuilt.
    try:
        import post_recipe_check
        recipe_problems = post_recipe_check.check_units(verified)
    except Exception as exc:  # noqa: BLE001 - the check must never be the reason a batch dies
        print(f"  post recipe check: could not run ({exc})", flush=True)
        recipe_problems = []
    if recipe_problems:
        for p in recipe_problems:
            print("  " + p, flush=True)
        print("  refusing: a registered post recipe cannot run on the object it names",
              flush=True)
        restore(snap)
        if any(u.get("join") for u in units):
            resplit()
        return [], False
    if dropped:
        unstage(dropped)
    if not verified:
        print("nothing verified; refusing to install")
        return [], False
    # The object used to be deleted here, on the theory that a rolled-back .ninja_log could
    # claim a file the rollback removed. That hazard is gone now that artifact_cache restores
    # .ninja_log and .ninja_deps with the image, and the delete cost far more than it saved:
    # a bisect re-stages half the batch per round, so it recompiled every unit of every half
    # even when the bytes were identical. stage() is write-if-changed, so an unchanged source
    # keeps its mtime and its object stays valid.
    # configure.py has to run before the per-object compile check: a source that was just staged
    # is unknown to the *previous* build.ninja, and ninja answers "no work to do" for a path it
    # has no rule for, so the check below would pass over an object that will never be built.
    # A staging chunk that is not going to gate itself does not need configure or a ninja
    # of its own objects: the final chunk configures once and the gate compiles everything
    # that was staged. Doing both per chunk cost ~8 minutes each on a 15-unit chunk, which is
    # the difference between a drain that takes an hour and one that takes minutes.
    staging_only = os.environ.get("SFA_SKIP_GATE") == "1"
    # A staging chunk still has to make the split current: the schedule check below asks
    # build.ninja whether the unit exists, and build.ninja is generated from config.json,
    # which dtk rewrites from splits.txt. With a stale config.json the check drops units that
    # exist ("configure.py did not schedule ... auto_fn_80114BF0_text.o"), which is exactly
    # how a 40-unit chunk installed nothing. A split is seconds.
    def _must(cmd: list[str], what: str) -> None:
        """A failed split or configure leaves build.ninja exactly as it was.

        Both used to be run with capture_output and the return code ignored, so a crash in
        either one looked like "configure.py did not schedule <unit>" for every unit in the
        chunk - the error was one line away and never printed. Fail here, with the tail of
        what the tool actually said, while the cause is still local.
        """
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
        if p.returncode != 0:
            tail = (p.stdout + p.stderr).strip().splitlines()[-8:]
            raise RuntimeError(f"{what} failed rc={p.returncode}: " + " | ".join(tail))

    if split_inputs_newer():
        _must([str(ROOT / "build" / "tools" / "bin" / "dtk"), "dol", "split",
               "config/GF7E01/config.yml", f"build/{VERSION}"], "dtk dol split")
        mark_split()
    # configure MUST still run per chunk: the schedule check below asks build.ninja whether
    # this source has a rule, and a source staged after the last configure has none - which
    # read as "configure.py did not schedule ..." and dropped every unit in the chunk. What a
    # staging chunk can skip is the ninja of its own objects, which is the expensive half.
    # Always: configure.py is ~20 s and it is the only thing that turns a staged source into a
    # build rule. `configure_needed()` is a mtime heuristic, and a heuristic that is wrong once
    # drops the whole chunk as "not scheduled" after the unit was verified - 269 of 363 units
    # in one drain. The cost of being sure is twenty seconds; the cost of guessing was a full
    # rebuild and a bisection.
    _must([sys.executable, "configure.py"], "configure.py")
    if staging_only:
        print("  stage: object build deferred to the final chunk", flush=True)
    # Compile the staged units before the gate. A source that does not compile under the real
    # build (a header conflict, a missing include the unit's flags do not carry) otherwise costs a
    # split, a configure, a full build and a bisection round to discover. This is seconds.
    obj_targets, by_target = [], {}
    for u in verified:
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        sub = "src" if module in ("main", "") else f"{module}/src"
        target = f"build/{VERSION}/{sub}/{stem}.o"
        obj_targets.append(target)
        by_target[target] = u
    if obj_targets and not staging_only:
        p_obj = subprocess.run([sys.executable, "tools/ninja_run.py", *obj_targets],
                               cwd=ROOT, capture_output=True, text=True, timeout=300)
        if p_obj.returncode != 0:
            broken = [line.split()[1] for line in p_obj.stdout.splitlines()
                      if line.startswith("FAILED:") and len(line.split()) > 1]
            dropped = [by_target[t].get("unit") or None for t in broken if t in by_target]
            dropped = [d for d in dropped if d]
            for name in dropped:
                hit = next((u for u in verified if u["unit"] == name), None)
                if hit:
                    print(f"  drop {name}: does not compile in the real build", flush=True)
                    verified = [v for v in verified if v is not hit]
                    unstage([hit])
            if not verified:
                print("nothing left after the compile check", flush=True)
                return [], False

    # A source configure.py never scheduled is the quietest failure this gate can produce: the
    # object is simply absent, the split's assembly unit stays in the link, every section still
    # matches retail, the hash gate stays green - and the unit is reported installed while the
    # image never contained it. (That is what a `.cpp` source did: configure.py globs `*.cp`.)
    # ninja answers "no work to do" for a path it has no rule for, so the compile check above
    # cannot see it; look at the filesystem instead.
    # In a staging chunk the object is deliberately not built yet ("object build deferred to
    # the final chunk"), so asking the filesystem whether it exists answers "not scheduled"
    # for every unit and the chunk installs nothing - which is exactly what 40-unit chunks did,
    # twice, while reporting rc=0. What the check actually wants is "does configure.py know
    # this source": build.ninja carries one `build <target>:` line per scheduled object.
    def _absent() -> list[str]:
        # Always the rule, in both modes. The question this check exists to answer is "does
        # configure.py know this source", and build.ninja carries one `build <target>:` line per
        # scheduled object. Asking the filesystem instead means the answer depends on whether
        # ninja has run yet - which is how a retry that had just re-staged and re-configured 329
        # units still reported all 329 as unscheduled and dropped them.
        ninja_text = (ROOT / "build.ninja").read_text(errors="replace")
        return [t for t in obj_targets if f"build {t}:" not in ninja_text]

    absent = _absent()
    if absent:
        # Self-healing: a target with no rule and no source cannot be a unit problem - the source
        # was staged a few lines above. Re-stage exactly those and configure once more, then judge.
        # This is not a guess about why a source vanished; it is the check making its own premise
        # true before it reports a 40-unit chunk as unschedulable.
        retry = [by_target[t] for t in absent if t in by_target]
        if retry:
            print(f"  schedule check: {len(absent)} target(s) unscheduled, re-staging "
                  f"{len(retry)} and configuring again", flush=True)
            problems = stage(retry, False)
            for p_ in problems:
                print("  " + p_, flush=True)
            _must([sys.executable, "configure.py"], "configure.py (retry)")
            # Build the retried objects too: the gate links the image, so a rule without an
            # object is a link error waiting to happen.
            if not staging_only:
                todo = [t for t in absent if t in by_target]
                try:
                    subprocess.run([sys.executable, "tools/ninja_run.py", "-j",
                                    str(build_jobs()), *todo], cwd=ROOT,
                                   capture_output=True, timeout=max(600, 60 * len(todo)))
                except subprocess.TimeoutExpired:
                    print("  schedule check: retry compile timed out", flush=True)
            absent = _absent()
    for target in absent:
        hit = by_target[target]
        print(f"  drop {hit['unit']}: configure.py did not schedule {target} - "
              f"the source would be staged and never linked", flush=True)
        verified = [v for v in verified if v is not hit]
        unstage([hit])
    if obj_targets and not verified:
        print("nothing left after the schedule check", flush=True)
        return [], False

    # Duplicate-definition preflight: a source that defines a global another object already
    # defines fails the link, and bisection rediscovers it one full gate at a time.
    batch_stems = set()
    for u in verified:
        _m, _, _stem = u["unit"].rpartition(":")
        batch_stems.add(_stem or u["unit"])
    # Exclude the batch's own stems: a unit's RETAIL object is in the link right now, so it counts
    # as a provider - but the batch is about to replace it, and if the replacement does not define
    # the same symbols the link fails from an already-installed caller:
    #   undefined: 'UnlockedHandler_80138A64' / 'Previously defined in auto_10_803865D8_sbss.o'
    # for 'lbl_80386640 in stateBusy.o'. Both were "defined" as far as this scan could see.
    _batch_stems = set()
    for _u in verified:
        _m, _, _s = _u["unit"].rpartition(":")
        _batch_stems.add(_stem_key(_s or _u["unit"]))
    owners = linked_object_symbols(_batch_stems | {"__none__"})
    # `owners` is read as "who defines this in the tree"; the batch's own stems are excluded so a
    # replaced unit's retail object cannot count as a provider, which also makes it the right
    # answer for "is this symbol already claimed by an installed object".
    owners_external = dict(owners)
    for prev_unit, syms in staged_symbols().items():
        if _stem_key(prev_unit.rpartition(":")[2] or prev_unit) in _batch_stems:
            continue
        for sym in syms:
            owners_external.setdefault(sym, prev_unit)
    # `owners` (and therefore `owners_external`) stores the BARE stem, dropping the module, so a
    # REL unit that defines `__global_destructor_chain` (which every CRT object defines) cannot
    # be told apart from the DOL's copy. The extraneous-symbol preflight below must scope its
    # "already in the link" test to the SAME link unit: a DOL provider can never collide with a
    # REL unit's definition. Keep the module alongside the stem.
    _owner_module: dict[str, str] = {}
    for _sym, _lst in linked_object_index().items():
        for _mod, _stemm in _lst:
            if _stemm in _batch_stems:
                continue
            _owner_module.setdefault(_sym, _mod)
            break
    unit_syms: dict[str, set[str]] = {}
    conflicts: list[tuple[dict, str, str]] = []
    for u in list(verified):
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        obj = ROOT / "build" / "scratch" / "verify" / f"{module}__{stem}.o"
        if not obj.is_file():
            continue
        own = unit_syms.get(u["unit"]) or unit_syms.get(stem) or {stem}
        # A symbol defined in two modules is not a duplicate: the DOL and every REL are
        # separate link units. Retail itself has __global_destructor_chain both in
        # main:auto_10_803868B8_sbss and in mbg0:auto_05_00000000_bss; the per-module
        # definition is what a REL picks up. Only a same-module second definition fails.
        mine = module if module else "main"
        for sym in all_defined_symbols(obj) - own:
            other = owners.get(sym)
            if not other or _stem_key(other) in (_stem_key(u["unit"]), _stem_key(stem)):
                continue
            if (other.rpartition(":")[0] or "main") != mine:
                continue
            conflicts.append((u, sym, other))
            break
    if conflicts:
        for u, sym, other in conflicts:
            print(f"  drop {u['unit']}: defines {sym}, which {other} owns", flush=True)
        bad = {id(u) for u, _s, _o in conflicts}
        verified = [v for v in verified if id(v) not in bad]
        unstage([u for u, _s, _o in conflicts])
        if not verified:
            print("nothing left after the duplicate check", flush=True)
            return [], False

    # Fail-fast preflight: a symbol a verified unit references but nothing in the tree defines
    # turns into a link error minutes later, after a split and a full build. Say it now.
    declared: set[str] = declared_symbols()
    batch_defs: set[str] = set()
    missing: list[str] = []
    for u in verified:
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        obj = ROOT / "build" / "scratch" / "verify" / f"{module}__{stem}.o"
        if not obj.is_file():
            continue
        batch_defs |= M.defined_symbols(obj)
    for u in verified:
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        obj = ROOT / "build" / "scratch" / "verify" / f"{module}__{stem}.o"
        if not obj.is_file():
            continue
        # A reference is resolvable if the batch defines it, or a split object does. The split's
        # retail objects are the truth and always exist, so this needs no build - and it catches
        # the defect that cost three drains: a post (data_extern/trim) drops a definition the
        # candidate still references, so the object references `resetFuncRegistered$145...` or
        # `@267_*` and defines neither. That only surfaced at link time after a full rebuild.
        split_defs = split_owners(module or "main")
        for ref in M.referenced_symbols(obj):
            if ref in batch_defs or ref in declared or ref in split_defs:
                continue
            if ref.startswith("_"):        # linker and runtime symbols (_SDA_BASE_, _ctors, ...)
                continue
            missing.append(f"{stem} -> {ref}")
    # A source that replaces a split object must still DEFINE what other installed objects
    # reference. The binding check above only proves the unit's own symbol, so a body that
    # reproduces the symbol the split names for the unit but drops a second function the same
    # retail object defined passes verify and then fails the link:
    #   undefined: 'fn_8015B61C'  Referenced from 'fn_800182F0' in auto_fn_800182F0_text.o
    # Those references come from units that are already installed, so the only local fix is to
    # refuse the replacement. Only the project's own fn_/sub_ names are checked: data labels and
    # compiler-generated @N tables are legitimately renamed or moved to their own data unit.
    # A replacement that drops a symbol its split object defined breaks the link from a unit that
    # is already installed, so it cannot be repaired locally. Match the project's fn_/sub_ names
    # AND the SDK's name_<8 hex digits> style: 'undefined: UnlockedHandler_80138A64, Referenced
    # from EXIGetID' was the SDK-shaped instance of exactly this.
    # `@267_8038AA4C` and `resetFuncRegistered$145_803868B4` are the two shapes the first version
    # missed, and they are exactly the ones a data-bearing code unit loses when its source keeps
    # the plain name: fn_801551DC's retail object defines both, the candidate defined neither, the
    # unit scored 100% on .text, and the link died with 'undefined: resetFuncRegistered$145_...'.
    # The mangled/pool shapes a data-bearing code unit drops: `@268_8038AA50` (a pool constant with
    # its address suffix), `resetFuncRegistered$145_803868B4` (a TU-local static that retail exports
    # under a decorated name), plus the fn_/sub_ and name_<8 hex> forms. Missing any of them means
    # the unit scores 100 % on .text and the link dies with `undefined: ... Referenced from ...`.
    partial = __import__("re").compile(
        r"^(?:@\d+(?:_[0-9A-Fa-f]{8})?"
        r"|(?:(?:fn|sub)_[0-9A-Fa-f]+|[A-Za-z_]\w*(?:\$\w+)?_[0-9A-Fa-f]{8}))$")
    lost_defs: list[tuple[dict, str]] = []
    for u in list(verified):
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        retail = M.unit_paths(module, stem).get("retail")
        cand = ROOT / "build" / "scratch" / "verify" / f"{module}__{stem}.o"
        if not retail or not retail.is_file() or not cand.is_file():
            continue
        want = {sym for sym in M.defined_symbols(retail) if partial.match(sym)}
        lost = want - M.defined_symbols(cand)
        if lost:
            lost_defs.append((u, ", ".join(sorted(lost)[:4])))
    for u, names in lost_defs:
        print(f"  drop {u['unit']}: replaces its split object but does not define {names}", flush=True)
        verified = [v for v in verified if v is not u]
        dropped = dropped + [u]
        unstage([u])
    if lost_defs and not verified:
        print("nothing left after the partial-unit preflight", flush=True)
        return [], False
    # Two units in the SAME batch can define the same data label: a code source that reproduces
    # `lbl_80386648` and the auto_*_sbss unit that owns it were both in one batch, so the
    # duplicate check - which compares against objects already in the link - saw neither and the
    # link died with 'multiply-defined: lbl_80386648 in fn_8013F8A8.o'. The data unit keeps the
    # symbol; the code unit is refused, because a code source that emits a label it does not own
    # is either stale or the wrong body.
    owners: dict[str, list[dict]] = {}
    for u in verified:
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        obj = ROOT / "build" / "scratch" / "verify" / f"{module}__{stem}.o"
        if not obj.is_file():
            continue
        for sym in M.defined_symbols(obj):
            owners.setdefault(sym, []).append(u)
    data_unit = __import__("re").compile(r"^auto_\d+_[0-9A-Fa-f]+_(?:data|sdata|sdata2|rodata|sbss|bss)$")

    def retail_defines(u: dict, sym: str) -> bool:
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        retail = M.unit_paths(module, stem).get("retail")
        if not retail or not retail.is_file():
            return False
        return sym in M.defined_symbols(retail)

    clash: dict[str, dict] = {}
    for sym, us in owners.items():
        if len(us) < 2:
            continue
        # The split is the authority on who owns a symbol. A name pattern cannot express this:
        # `__SIVersion` and `__PADFixBits` are ordinary globals that two SDK sources both emit,
        # and picking the "data-looking" unit first had nothing to say about them, so the gate
        # died with 'multiply-defined: __PADFixBits in SIInit.o / Previously defined in
        # SIInterruptHandler.o'. Prefer the unit whose retail object actually defines the
        # symbol; fall back to a dedicated data unit, then to the first.
        keep = next((x for x in us if retail_defines(x, sym)), None)
        if keep is None:
            keep = next((x for x in us
                         if data_unit.match((x["unit"].rpartition(":")[2] or x["unit"]))), None)
        # If no unit in the batch owns the symbol by the split, none of them may keep it: the
        # owner is elsewhere (an installed auto_*_data unit), and keeping "the first" only moves
        # the multiply-defined from one pair to another. Refuse all of them.
        for x in us:
            if x is not keep and x not in clash.values():
                clash[x["unit"]] = (x, sym, keep["unit"] if keep else "the tree")
    # A batch unit that defines a symbol its own split object does not own is either a stale
    # source or the wrong body - and it will collide with whoever does own it, in this batch or
    # already in the link. Refuse it by name rather than paying for a link to find out.
    extraneous: dict[str, tuple[dict, str, str]] = {}
    for u in list(verified):
        module, _, stem = u["unit"].rpartition(":")
        if not stem:
            module, stem = "main", u["unit"]
        obj = ROOT / "build" / "scratch" / "verify" / f"{module}__{stem}.o"
        retail = M.unit_paths(module, stem).get("retail")
        if not obj.is_file() or not retail or not retail.is_file():
            continue
        # EVERY defined symbol is checked against what the link already holds, not only the ones
        # retail's object does not have. dtk duplicates a data symbol into several per-function
        # objects, so both objects legitimately define it in the split - but only one may reach the
        # linker. `multiply-defined: __SIVersion in SITransfer.o` came from exactly that: retail's
        # SITransfer.o defines it, so it was never "extra", and the data unit that owns it was
        # already installed.
        # Data symbols only: a function symbol shared between split objects is the normal
        # auto_fn_*/gap_* arrangement and must not be refused here; a shared OBJECT is what
        # produces `multiply-defined`. `defined_global_objects` is definedness-aware: an
        # undefined reference to a module jumptable carries type OBJECT too, and treating it
        # as a definition dropped byte-exact units (`main:stateBusy`).
        extra = M.defined_global_objects(obj)
        # A unit never collides with its own symbol. This dropped mbg1:fn_20_3478 with the
        # message "defines fn_20_3478, which mbg1:fn_20_3478 owns", because the REL retail object
        # names the function differently and the ledger had the unit recorded under that name.
        own_names = {stem, _stem_key(stem)} | (unit_syms.get(u["unit"]) or set())
        by_split = split_owners(module or "main")
        for sym in sorted(extra):
            if sym in own_names:
                continue
            owner = owners_external.get(sym)
            if owner and (owner == u["unit"] or
                          _stem_key(owner.rpartition(":")[2] or owner) == _stem_key(stem)):
                continue
            # A symbol can be defined by more than one retail object: dtk duplicates a data
            # symbol into every per-function object whose range touches it (738 symbols across
            # 212 unmatched units). Refusing on that alone blocks units that are installable,
            # because the twin unit is not in the link. The question is not "does the split also
            # give this to someone" but "is that someone in the link or in this batch" - so the
            # split is consulted only when the twin is actually installed.
            if not owner:
                twin = by_split.get(sym)
                if twin and _stem_key(twin) != _stem_key(stem) and \
                        ((module or "main"), twin) in installed_units():
                    owner = twin
            if owner and _stem_key(owner.rpartition(":")[2] or owner) != _stem_key(stem) \
                    and _owner_in_subject_link(
                    owner, module, sym, _owner_module):
                extraneous.setdefault(u["unit"], (u, sym, owner))
                break
    for unit, (u, sym, keeper) in extraneous.items():
        if unit in clash:
            continue
        clash[unit] = (u, sym, keeper)
    for unit, (u, sym, keeper) in clash.items():
        print(f"  drop {unit}: defines {sym}, which {keeper} owns", flush=True)
        verified = [v for v in verified if v is not u]
        dropped = dropped + [u]
        unstage([u])
    if clash and not verified:
        print("nothing left after the in-batch duplicate preflight", flush=True)
        return [], False
    # A unit that references a symbol nothing in the batch and no retail object defines WILL
    # fail the link - and a link failure costs a full rebuild plus a bisection over the batch.
    # This used to print the list and carry on ("likely link failure"); it now drops exactly the
    # units responsible, which turns a twenty-minute failure into a local, named drop. Dropping
    # one unit can strand another, so the closure is recomputed until it is stable.
    for _round in range(4):
        if not missing:
            break
        bad = {line.split(" -> ")[0] for line in missing}
        culprits = [u for u in verified
                    if (u["unit"].rpartition(":")[2] or u["unit"]) in bad]
        if not culprits:
            print("  preflight: undefined after this batch (likely link failure):", flush=True)
            for m in missing[:10]:
                print(f"    {m}", flush=True)
            break
        for u in culprits:
            refs = sorted({line.split(" -> ")[1] for line in missing
                           if (line.split(" -> ")[0] == (u["unit"].rpartition(":")[2] or u["unit"]))})
            print(f"  drop {u['unit']}: needs {', '.join(refs[:4])}, which nothing in this batch or "
                  f"in a retail object defines", flush=True)
        verified = [u for u in verified if u not in culprits]
        dropped = dropped + culprits   # so gate() regenerates build.ninja without them
        unstage(culprits)
        batch_defs = set()
        for u in verified:
            module, _, stem = u["unit"].rpartition(":")
            if not stem:
                module, stem = "main", u["unit"]
            obj = ROOT / "build" / "scratch" / "verify" / f"{module}__{stem}.o"
            if obj.is_file():
                batch_defs |= M.defined_symbols(obj)
        missing = []
        for u in verified:
            module, _, stem = u["unit"].rpartition(":")
            if not stem:
                module, stem = "main", u["unit"]
            obj = ROOT / "build" / "scratch" / "verify" / f"{module}__{stem}.o"
            if not obj.is_file():
                continue
            for ref in M.referenced_symbols(obj):
                if ref not in declared and ref not in batch_defs:
                    missing.append(f"{stem} -> {ref}")
        if not verified:
            print("nothing left after the undefined-reference preflight", flush=True)
            return [], False
    print(f"installing {len(verified)} unit(s)", flush=True)
    try:
        rc = gate(force_configure=bool(dropped))
    except SystemExit as exc:
        # Collecting evidence must never block the rollback: a link failure leaves no
        # main.elf, and an exception here used to abort the rollback and leave the staged
        # sources in the tree with an unbuilt image.
        try:
            preserve_evidence("batch")
        except Exception as ev:  # noqa: BLE001
            print(f"  evidence collection failed: {ev}", flush=True)
        restore(snap)
        if any(u.get("join") for u in units):
            resplit()
        # Restoring the last green artifacts by hard link costs seconds; rebuilding every link
        # target to get back to the same bytes costs 217 s per failure, and a bisect does that
        # once per split. The cache is exactly the artifact set the last green gate proved.
        restored = subprocess.run([sys.executable, "tools/artifact_cache.py", "--restore"],
                                  cwd=ROOT, capture_output=True, text=True)
        print("  " + (restored.stdout or restored.stderr).strip(), flush=True)
        timed("configure (rollback)", [sys.executable, "configure.py"], 300, check=False)
        # Rebuild the same targets the gate checks. A plain `ninja` builds the default target,
        # which excludes the module RELs, so objects from rolled-back sources stay "up to date"
        # and the next gate compares a stale image to the pins.
        # Only edges the restore did not cover are dirty now; a handful of compiles at most.
        timed("rebuild (rollback)", [sys.executable, "tools/ninja_run.py", "-j",
                                     str(build_jobs()), *link_targets()], 900, check=False)
        print(f"  FAILED for this batch ({exc}); rolled back", flush=True)
        return [], False
    if rc == 0:
        # Staged units are in the tree now, so the next chunk's duplicate check has to know the
        # symbols they define: only the last chunk builds, and a duplicate spanning two chunks is
        # what killed the gate with 'multiply-defined: __SIVersion in fn_8013A0B4.o / Previously
        # defined in SIInterruptHandler.o' while both chunks passed their own preflight.
        record_staged(verified)
        # A joined unit's members are inside its object now: their own sources would
        # define the same functions and are never built again (configure.py finds no
        # unit for them). Leaving them is the "staged and never linked" failure the
        # compile check exists to prevent, so remove them only after the gate proved
        # the joined object correct.
        #
        # This MUST happen before the commit below. It used to happen after, and the commit
        # only stages what exists at that instant: `e6e705e` recorded tu_800464D8 and
        # tu_801D9CFC but left auto_fn_800464D8_text.c, fn_801D9CFC.c and fn_801D9D84.c
        # deleted-but-uncommitted, so HEAD held both the joined TU and its member sources and
        # would not build. The gate was green in the working tree and the recorded state was not.
        replaced = superseded_sources(units)
        for path in replaced:
            path.unlink(missing_ok=True)
        if replaced:
            print(f"  replaced {len(replaced)} member source(s) with the joined object",
                  flush=True)
        # Commit what the gate just proved. An install that only lives in the working tree is one
        # `git checkout` away from vanishing: killing a drain mid-pass and cleaning up afterwards
        # silently reverted three units earlier this session, and the scoreboard went DOWN. A green
        # gate is the only moment the tree is known-good, so that is when it is recorded.
        try:
            names = " ".join(sorted({u["unit"] for u in verified})[:6])
            more = "" if len(verified) <= 6 else f" (+{len(verified) - 6} more)"
            # Stage ONLY this batch's paths (plus the config maps). `git add -A src/ config/`
            # swept unrelated working-tree changes into install commits: 9428cbc recorded the
            # DELETION of two just-installed sources (mid2) and the addition of another lane's
            # in-flight candidate (fn_801BCC0C.c). A commit is the record of what the gate
            # proved; it must not contain anything else.
            batch_paths: set[str] = set()
            for u in verified:
                # A manifest row often carries no `module`: derive it from the unit key.
                # Defaulting to "main" computed src/GF7E01/<stem>.c for a REL unit, the path
                # did not exist, the source was never committed, and a later checkout dropped
                # it (mid2's two units were matched with no source on disk).
                key = u["unit"]
                mod = (key.partition(":")[0] if ":" in key else (u.get("module") or "main"))
                stem = key.rpartition(":")[2] or key
                rel = Path("src") / VERSION / ("" if mod == "main" else mod)
                for suffix in (".c", ".cp", ".cpp", ".cc"):
                    candidate = ROOT / rel / f"{stem}{suffix}"
                    if candidate.exists():
                        batch_paths.add(str((rel / f"{stem}{suffix}").as_posix()))
            for path in replaced:
                try:
                    batch_paths.add(str(Path(path).relative_to(ROOT).as_posix()))
                except ValueError:
                    pass
            for name in ("unit_mw.json", "unit_flags.json", "unit_post.json",
                         "unit_post_after.json"):
                batch_paths.add(f"config/{VERSION}/{name}")
            subprocess.run(["git", "add", "-A", "--", *sorted(batch_paths)],
                           cwd=ROOT, capture_output=True, check=False)
            subprocess.run(["git", "-c", "user.name=decomp", "-c", "user.email=decomp@local",
                            "commit", "-q", "-m",
                            f"install: {len(verified)} unit(s) gated green  {names}{more}"],
                           cwd=ROOT, capture_output=True, check=False)
            # A green gate plus a stale commit is the same lie as a green gate plus a stale
            # object: the next checkout rebuilds something else. Say it out loud rather than
            # leaving a silently uncommitted deletion behind.
            dirty = subprocess.run(
                ["git", "status", "--porcelain", "--", f"src/{VERSION}", f"config/{VERSION}"],
                cwd=ROOT, capture_output=True, text=True, check=False)
            left = [line for line in (dirty.stdout or "").splitlines() if line.strip()]
            if left:
                print(f"  WARNING: {len(left)} install path(s) still uncommitted after a green "
                      f"gate - HEAD does not reproduce this tree:", flush=True)
                for line in left[:8]:
                    print(f"    {line}", flush=True)
        except Exception as exc:  # noqa: BLE001 - a commit failure must not fail the gate
            print(f"  note: could not commit the gated patch set ({exc})", flush=True)
        # The image is green and every staged object is in it: snapshot both, so the next failure
        # can undo itself by copy instead of by rebuild.
        subprocess.run([sys.executable, "tools/artifact_cache.py", "--save"],
                       cwd=ROOT, capture_output=True, check=False)
        refresh_queue()
    return verified, rc == 0


def drop_reason(stem: str) -> str:
    """Why a single unit's chunk failed, in words that do not mislead the next lane."""
    if stem in _TRUSTED_SKIPS:
        return ("no build configuration (configure.py skipped this unit while its source was "
                "staged; not a body problem)")
    return ("the build or a gate failed (if the chunk reported a stale image or a red main.dol, "
            "something else was building at the same time or a matched unit regressed: re-run "
            "the drain with no concurrent build, then `python3 tools/build_check.py`)")


def install_recursive(units: list[dict], names: list[str] | None = None) -> tuple[int, int]:
    if not units:
        return 0, 0
    installed, ok = install_batch(units)
    if ok:
        # One line per unit, on purpose: this is the only record of *which* units a wave landed.
        # The count alone left integrate.py with nothing to attribute, so `integration.installed`
        # read 0 for every wave ever drained, and a batch that failed later could not tell which
        # submissions had actually gone in.
        for u in installed:
            print(f"  installed {u['unit']}", flush=True)
        if names is not None:
            names.extend(u["unit"] for u in installed)
        return len(installed), 0
    if len(units) == 1:
        # Attribute the drop before blaming the body. A unit whose source was unstaged by the
        # bisect stays listed in build/<ver>/config.json, so the next configure links an object
        # that is not built and the chunk fails; that is a configuration defect and no body can
        # fix it. Re-run configure here, at the moment of the drop, and say which one it is.
        u = units[0]
        stem = u["unit"].rpartition(":")[2] or u["unit"]
        # Only a skip recorded BEFORE staging is trustworthy: install_batch has already unstaged
        # the source, so configure asks about a tree in which every failed unit legitimately
        # looks unconfigured. Calling config_skipped() here measured it AT THAT MOMENT (whenever
        # the memo was still empty) and blamed configuration for a chunk that had actually failed
        # the image-staleness gate - the next lane was then told the unit could never install
        # (lane260, #793).
        print(f"  skipped {u['unit']}: {drop_reason(stem)}", flush=True)
        return 0, 1
    mid = len(units) // 2
    a, bad_a = install_recursive(units[:mid], names)
    b, bad_b = install_recursive(units[mid:], names)
    return a + b, bad_a + bad_b


OUTCOME_SCHEMA = """create table if not exists integration_outcome(
    ts real, wave text, manifest text, units int, installed int, rejected int,
    rc int, verdict text, head_commit text, primary key(wave, manifest))"""


def record_outcome(wave: str, manifest: str, units: list[str], installed: list[str],
                   rejected: list[str], rc: int, path=None) -> dict:
    """Record one install's outcome, per wave.

    `integration.installed` was written as a literal 0 at submit time and never updated, so
    2,303 of 2,303 rows said nothing landed and `drain_pending.py` wrote no row at all. An
    install is the event that knows the answer, so it writes it here, with the commit the
    tree landed on.
    """
    import sqlite3 as _sqlite3
    target = Path(path) if path else ROOT / "scratch" / "data" / "project.db"
    target.parent.mkdir(parents=True, exist_ok=True)
    n_units, n_ok, n_bad = len(units), len(installed), len(rejected)
    verdict = "installed" if n_ok and not n_bad else ("partial" if n_ok else "refused")
    if rc:
        verdict = "failed"
    commit = ""
    try:
        commit = subprocess.run(["git", "rev-parse", "HEAD"], cwd=ROOT, capture_output=True,
                                text=True, check=False).stdout.strip()
    except Exception:  # noqa: BLE001 - provenance is desirable, never load-bearing
        commit = ""
    row = {"ts": time.time(), "wave": wave or "unlabelled", "manifest": str(manifest),
           "units": n_units, "installed": n_ok, "rejected": n_bad, "rc": rc,
           "verdict": verdict, "commit": commit}
    # The drain's final bookkeeping raced lane writers (wave_findings/permute) and lost: an
    # install that had already landed was reported as a failed batch. Wait, and retry: a writer
    # holding the lock across a long transaction can outlast a single busy_timeout, and a
    # bookkeeping row must never turn a green install into a failure.
    last: Exception | None = None
    for attempt in range(4):
        conn = _sqlite3.connect(target, timeout=120)
        try:
            conn.execute("PRAGMA busy_timeout=120000")
            conn.execute(OUTCOME_SCHEMA)
            conn.execute("insert or replace into integration_outcome values "
                         "(:ts,:wave,:manifest,:units,:installed,:rejected,:rc,:verdict,:commit)",
                         row)
            conn.commit()
            return row
        except _sqlite3.OperationalError as exc:
            last = exc
            time.sleep(2 + 3 * attempt)
        finally:
            conn.close()
    raise last if last else RuntimeError("record_outcome failed")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--token", default="",
                    help="the per-drain token tools/integrate.py writes; proves the caller is "
                         "the integrator, which cannot be forged by exporting a variable")
    ap.add_argument("--wave", default="",
                    help="name of the wave this install is on behalf of; recorded in "
                         "integration_outcome so a drain's result is attributable")
    ap.add_argument("--prove", action="store_true",
                    help="join, split and score a cluster without installing it: the tree is "
                         "put back exactly as found, so a wave can price a joined TU cheaply")
    args = ap.parse_args(argv)
    # Installing from a wave is what made this project thrash: every install holds a
    # global lock and rebuilds the link, so N waves meant N serialised full links with
    # N-1 blocked (measured: five install processes queued on one lock, one of them 34
    # minutes in, every other wave idle behind it). A wave submits a manifest and
    # `tools/integrate.py --drain` installs the whole queue as one batch, so the cost is
    # per drain instead of per wave - and one place decides what is safe to install.
    token_file = ROOT / "build" / "scratch" / "queue" / "token"
    token_ok = bool(args.token) and token_file.is_file() and \
        token_file.read_text().strip() == args.token
    if args.apply and not token_ok:
        sys.stderr.write(
            "install_units: refusing a direct --apply.\n"
            "\n"
            "Submit the manifest to the queue instead, and let one drain install the batch:\n"
            "    python3 tools/integrate.py --submit <manifest.json> --wave <name>\n"
            "\n"
            "This is not a courtesy: each install rebuilds the whole link under one global\n"
            "lock, so concurrent installs serialise into hours of idle waves. There is no\n"
            "bypass: an agent that wants its work in the tree submits it, and the operator's\n"
            "drain installs the queue as one batch after a preflight.\n")
        return 2
    # Two installs must never run at once: they both rewrite the generated config files
    # (and objdiff.json), and interleaved writes corrupt them. Serialise on a lock file.
    lock_path = ROOT / "build" / "scratch" / "install.lock"
    lock_path.parent.mkdir(parents=True, exist_ok=True)
    lock = open(lock_path, "w")
    try:
        import fcntl
        fcntl.flock(lock, fcntl.LOCK_EX)
    except Exception:
        pass
    units = load_manifest(Path(args.manifest))
    check = not args.apply and not args.prove
    if args.prove:
        units = expand_clusters(units)
        snap = snapshot(units)
        problems = stage(units, False)
        if problems:
            for p in problems:
                print("  " + p)
            restore(snap)
            return 1
        units = reject_asm(units)
        joined = any(u.get("join") for u in units)
        try:
            problems = apply_joins(units)
            if problems:
                for p in problems:
                    print("  " + p)
                return 1
            verified = verify(units)
        finally:
            restore(snap)
            if joined:
                resplit()
            subprocess.run([sys.executable, "configure.py"], cwd=ROOT, capture_output=True)
            subprocess.run([sys.executable, "tools/ninja_run.py", "-j", str(build_jobs()),
                            *link_targets()], cwd=ROOT, capture_output=True)
        for u in units:
            mark = "OK  " if u in verified else "DROP"
            n = len(u.get("join") or [])
            print(f"{mark} {u['unit']}"
                  + (f"  ({n} member unit(s) in one object)" if n else ""))
        return 0 if verified else 1
    if not check:
        names: list[str] = []
        installed, bad = install_recursive(units, names)
        try:
            record_outcome(args.wave or "unlabelled", args.manifest,
                           [u["unit"] for u in units], names,
                           [u["unit"] for u in units if u["unit"] not in set(names)],
                           bad, path=None)
        except Exception as exc:  # noqa: BLE001 - bookkeeping must not fail a green install
            print(f"  WARNING: install outcome not recorded ({exc}); the units are in the tree "
                  f"and the gate is green", flush=True)
        print(f"\ninstalled {installed} unit(s), {bad} rejected by the gate")
        return 0 if bad == 0 else 0
    units = expand_clusters(units)
    snap = snapshot(units)
    problems = stage(units, check)
    if problems:
        print("cannot install:")
        for p in problems:
            print("  " + p)
        return 1
    if check:
        # A GREEN CHECK MUST MEAN THE MANIFEST CAN REPRODUCE THE BODY.  `--check` stages and
        # returns; it does not compile, so it cannot measure sections.  A close-tier body is
        # installable only because of its post chain (`main:__OSUnhandledException` needs
        # `surplus_section`; `main:auto_fn_8003B000_text` needs `extab_fpstate`), and a
        # producer that wrote unit/src/compiler/flags but dropped `post` still got "ready" -
        # then the install failed the section gate after a full link.  Ask the database the
        # question the build will ask: is this body's measured chain going to run?
        missing_chain = []
        try:
            import sqlite3 as _sq  # noqa: PLC0415
            import hashlib as _h  # noqa: PLC0415
            import json as _json  # noqa: PLC0415
            reg: dict = {}
            try:
                reg = _json.loads((CONF / "unit_post.json").read_text())
            except (OSError, _json.JSONDecodeError):
                reg = {}
            conn = _sq.connect(f"file:{ROOT / 'scratch' / 'data' / 'project.db'}?mode=ro",
                               uri=True, timeout=60)
            try:
                for u in units:
                    stem = str(u["unit"]).split(":", 1)[-1]
                    if u.get("post") or reg.get(stem) or reg.get(u["unit"]):
                        continue
                    try:
                        want = _h.sha1(Path(u["src"]).read_bytes()).hexdigest()
                    except OSError:
                        continue
                    rows = conn.execute(
                        "SELECT sha1 FROM candidate WHERE unit=? AND installable=1 "
                        "  AND coalesce(post,'')!=''", (u["unit"],)).fetchall()
                    if any(r[0] == want for r in rows):
                        missing_chain.append(u["unit"])
            finally:
                conn.close()
        except Exception as exc:  # noqa: BLE001 - never mask the staging result
            print(f"  WARNING: recipe check skipped ({exc})")
        if missing_chain:
            # One bad row must not block the batch (the same lesson land_handoff learned from
            # `main:__selftest__`), but it must not be reported ready either: drop it from
            # THIS batch and say why.  If it was the whole batch, the check fails.
            keep = {u["unit"] for u in units} - set(missing_chain)
            print(f"refused {len(missing_chain)} unit(s): measured installable only WITH a post "
                  f"chain, which neither the manifest nor unit_post.json carries:")
            for unit in missing_chain:
                print(f"  DROP {unit}: carry the `post` from its candidate row "
                      f"(tools/land_handoff does this)")
            units = [u for u in units if u["unit"] in keep]
            if not units:
                return 1
        print(f"{len(units)} unit(s) ready: "
              + " ".join(u["unit"] for u in units))
        # DEFECT #1432: "ready" was read as "installable" and 8 of 40 such units were then
        # refused by the landing gate (link-level classes: an emptied-but-aligned .data,
        # stale FUNC boundaries, an un-renamed @eti_ symbol, -func_align 8). --check does not
        # compile, so it cannot see any of them. Say which gate answered, every time, so the
        # number is never mistaken for the landing verdict again.
        print("  (staging + measured-chain check only; the landing verdict is "
              "`--prove`, which compiles and scores every section, relocation and symbol)")
        return 0
    # Units the SDK lane already provides are not ours to install; drop them before
    # verification so they do not surface as spurious compile failures.
    units = [u for u in units if not u["unit"].rpartition(":")[2].startswith("sdk_")]
    if not units:
        print("nothing left to install (SDK-lane units only)")
        return 0
    units = reject_asm(units)
    verified = verify(units)
    dropped = [u for u in units if u not in verified]
    print(f"  batch: {len(units)} staged, {len(verified)} verified, {len(dropped)} refused", flush=True)
    if dropped:
        unstage(dropped)
    units = verified
    if not units:
        print("nothing verified; refusing to install")
        return 1
    print(f"installing {len(units)} unit(s)")
    try:
        rc = gate(force_configure=bool(dropped))
    except SystemExit as exc:
        try:
            preserve_evidence("solo")
        except Exception as ev:  # noqa: BLE001
            print(f"  evidence collection failed: {ev}", flush=True)
        restore(snap)
        # The build artefacts still describe the rejected units; rebuild them so the tree
        # is left exactly as it was found.
        subprocess.run([sys.executable, "configure.py"], cwd=ROOT, capture_output=True)
        subprocess.run([sys.executable, "tools/ninja_run.py", "-j", str(build_jobs()),
                        *link_targets()], cwd=ROOT, capture_output=True)
        print("  rolled back the staged units after a failed gate", flush=True)
        raise exc
    if rc == 0:
        refresh_queue()
        # The atlas is a snapshot of the units that were unmatched when it was built; a green
        # install is exactly the event that makes its rows wrong. Close them here so the next
        # lane is not handed 28 finished units (lane266: every one of the 28 rows in
        # `text+reloc-exact` was already closed, 22 installed and 6 inside matched TUs).
        try:
            import wall_atlas_reconcile as _WAR  # noqa: PLC0415
            _WAR.main(["--apply"])
        except Exception as exc:  # noqa: BLE001 - bookkeeping must not fail a green install
            print(f"  WARNING: wall atlas not reconciled ({exc}); rows for these units may "
                  f"still read as open", flush=True)
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
