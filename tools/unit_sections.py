#!/usr/bin/env python3
"""Does a candidate object match retail in EVERY section, or only in .text?

`unit_score` compares .text bytes and relocations. It says nothing about the other allocatable
sections, and that gap cost this project a green image: 115 units passed their own score while
differing from their retail object in `.text` length, extab/extabindex, .sdata2 or .bss, and one
.bss difference moved every symbol after it, so all 23 hash targets failed at once.

A unit is only installable if its object's section *set, sizes and contents* equal the
split object's - NOBITS sections (.bss/.sbss) included, where the symbol layout is the
content - its relocations and defined symbols match, AND the four divided-ownership
preflights pass: no symbol another object in the link already defines, no OBJECT the split
gives to another installed unit, no reference nothing in the tree defines, and no
compiler-local symbol retail's object provided that this object dropped. This is the
*measurement* bar, and it is now the installer's bar too: a verdict from this tool that the
drain would reverse is a defect in this tool, not a difference of opinion.

    python3 tools/unit_sections.py main:fn_801595B8 /path/to/candidate.c [--compiler GC/1.3]
                                [--flags -O4,p,-Cpp_exceptions,off] [--post "..."]
    python3 tools/unit_sections.py --staged [--module m4]   # re-check every staged source

Exit 0 when the unit is installable, 1 when any check fails (and it prints which).
"""
from __future__ import annotations

import argparse
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402


def _defined_text(path: Path) -> list[str]:
    """Global function symbols the object defines, sorted."""
    nm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
    if not nm.is_file() or not Path(path).is_file():
        return []
    import subprocess  # noqa: PLC0415
    out = subprocess.run([str(nm), "--defined-only", str(path)],
                         capture_output=True, text=True).stdout
    names = [line.split()[2] for line in out.splitlines()
             if len(line.split()) >= 3 and line.split()[1] in ("T", "W")]
    return sorted(names)


def section_diff(cand: Path, retail: Path) -> list[str]:
    """Every allocatable section by (name, size, contents), NOBITS included.

    `section_bytes` maps a NOBITS section to `b""`, so `char tail[64]` and `char tail[16]`
    compared equal and this tool printed `sections match (100.00%)` for a unit the installer
    refuses on `section_map`. That is a false install verdict, not a message: the installer's
    bar is section_map (name, size, bytes) plus the NOBITS symbol layout, so this compares the
    same two things. A `.bss` has no bytes, so its *layout* is its content.
    """
    a = M.section_map(cand)
    b = M.section_map(retail)
    diff: list[str] = []
    for key in sorted(set(a) | set(b)):
        if key not in b:
            if a[key][1]:
                hint = ""
                if key.startswith((".debug", ".line", ".gnu.debuglto_")):
                    # A -g compile owns .debug/.line and 80+ debug relocations; the split
                    # owns neither. The old message named the sections but not the flag, so a
                    # lane chased an ownership problem that is one compile flag (defect #1762).
                    hint = (" (the candidate was compiled with -g; remove it - the split owns "
                            "no debug sections)")
                diff.append(f"{key}: candidate {a[key][1]} B, not in retail{hint}")
            continue
        if key not in a:
            diff.append(f"{key}: missing (retail {b[key][1]} B)")
            continue
        if a[key][1] != b[key][1]:
            diff.append(f"{key}: candidate {a[key][1]} B, retail {b[key][1]} B")
        elif a[key][2] != b[key][2]:
            diff.append(f"{key}: contents differ")
    na = M.nobits_symbols(cand)
    nb = M.nobits_symbols(retail)
    for name in sorted(set(na) | set(nb)):
        if na.get(name) == nb.get(name):
            continue
        if any(d.startswith(f"{name}:") for d in diff):
            continue          # the size difference already names it
        diff.append(f"{name}: symbol layout differs "
                    f"(candidate {len(na.get(name) or [])}, retail {len(nb.get(name) or [])})")
    # defect #1496: section bytes, relocations and NOBITS layout can all match while a defined
    # symbol's st_value/bind makes the LINK place the body at the wrong offset. Measured on
    # main:auto_fn_800C93A0_text: fn_800C93A0 @8 instead of @0, .text equal, 672 DOL bytes wrong.
    diff.extend(M.symbol_metadata_diff(cand, retail))
    return diff


def compare(module: str, stem: str, cand: Path, retail: Path) -> list[str]:
    """Kept as the name every caller already uses; one implementation, one bar."""
    return section_diff(cand, retail)


# The compiler-local shapes a unit's retail object can define and a C source cannot spell:
# a pool constant with its address suffix, a TU-local static retail exports under a decorated
# name, and the dtk fn_/sub_ and name_<8 hex> forms. Copied from install_units.install_batch,
# where it is the "replaces its split object but does not define" preflight; a unit that loses
# one of these scores 100% and the link dies with `undefined: ... Referenced from ...`.
_PARTIAL_DEF = __import__("re").compile(
    r"^(?:@\d+(?:_[0-9A-Fa-f]{8})?"
    r"|(?:(?:fn|sub)_[0-9A-Fa-f]+|[A-Za-z_]\w*(?:\$\w+)?_[0-9A-Fa-f]{8}))$")

_CROSS: dict[str, dict] = {}


def _cross_ctx(module: str) -> dict:
    """Per-module install context, built once per process: the install preflight, cheaply."""
    if module not in _CROSS:
        import install_units as IU  # noqa: PLC0415 - the installer owns these definitions
        owners, unit_syms = IU.split_symbol_owners()
        _CROSS[module] = {
            "installed": IU.installed_units(),
            "split": IU.split_owners(module or "main"),
            "declared": IU.declared_symbols(),
            "index": IU.linked_object_index(),
            "staged": IU.staged_symbols(),
            "unit_syms": unit_syms,
            "linked": None,
        }
    return _CROSS[module]


def cross_unit_diff(unit: str, obj: Path) -> list[str]:
    """The four divided-ownership preflights the installer runs AFTER verify().

    `verify()` judges one object against its own retail object; a batch then refuses units for
    reasons no single object can show, and each refusal is a wave's worth of work thrown away
    at the last step:

      * a symbol another object already in the link defines   ("multiply-defined: X in Y.o")
      * an OBJECT the split assigns to a different, installed unit
        (`drop m2:fn_6_3D84: defines lbl_6_rodata_570, which auto_03_00000000_rodata owns`)
      * a reference nothing in the tree defines                ("undefined: X Referenced from Y")
      * a unit that replaces its split object but no longer defines a compiler-local symbol it
        owned                                                  ("undefined: resetFuncRegistered$145_...")

    Every question is answered from install_units' own helpers - the split's symbol owners, the
    linked-object index, the staged ledger, the declared-symbol set - so this cannot drift from
    the drain that decides. Wording matches the drain's drop lines on purpose: `own_extern_fix.py`
    and the wave triage parse those strings.
    """
    obj = Path(obj)
    if not obj.is_file():
        return []
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    elif not module:
        module = "main"
    ctx = _cross_ctx(module)
    from install_units import _stem_key  # noqa: PLC0415 - one definition of "same unit"
    key = _stem_key(stem)
    # `unit_paths` returns a Path in the tree, but tests and a few callers hand a string;
    # `defined_symbols` stamps the object by stat, so coerce here instead of failing deep.
    retail = Path(M.unit_paths(module, stem)["retail"])
    own = {stem, key} | set(ctx["unit_syms"].get(unit) or ctx["unit_syms"].get(stem) or set())
    defined = M.defined_symbols(obj)
    out: list[str] = []

    # 1. duplicate definition against every object already in the link, plus the drain's own
    #    staged ledger (units staged by an earlier chunk that has not been built yet).
    owners_external: dict[str, str] = {}
    for sym, pairs in ctx["index"].items():
        for o_mod, o_stem in pairs:
            if _stem_key(o_stem) == key or o_mod != module:
                continue
            owners_external[sym] = o_stem
            break
    for prev_unit, syms in (ctx["staged"] or {}).items():
        prev_stem = prev_unit.rpartition(":")[2] or prev_unit
        if _stem_key(prev_stem) == key:
            continue
        for sym in syms:
            owners_external.setdefault(sym, prev_stem)
    for sym in sorted(defined - own):
        owner = owners_external.get(sym)
        if owner and _stem_key(owner) != key:
            out.append(f"defines {sym}, which {owner} owns")
            break

    # 2. an OBJECT the split gives to another unit that is already installed. This is the check
    #    that dropped fn_6_3D84 while `unit_sections` called it exact.
    if not out:
        for name in sorted(M.defined_global_objects(obj)):
            if name in own:
                continue
            twin = ctx["split"].get(name)
            if twin and _stem_key(twin) != key and (module, twin) in ctx["installed"]:
                out.append(f"defines {name}, which {twin} owns")
                break

    # 3. a reference nothing in the tree can resolve.
    missing = sorted(
        ref for ref in M.referenced_symbols(obj)
        if ref not in defined and ref not in ctx["declared"]
        and ref not in ctx["split"] and not ref.startswith("_"))
    if missing:
        out.append(f"needs {', '.join(missing[:4])}, which nothing in the tree defines")
    # 3b. a reference the split assigns to a unit that has NOT installed yet. Check 3 accepts it
    # because the split knows the owner, but at link time the symbol is undefined until that
    # unit lands: main:fn_8017A708 scored 100% object-level, passed the section/reloc/symtab
    # gates, and then failed the image with "undefined: 'jumptable_802959D4'" because
    # auto_07_802959D4_data was still unmatched. That is a dependency, not a bad body.
    if not missing:
        import re as _re  # noqa: PLC0415
        blocked = {}
        for ref in M.referenced_symbols(obj):
            if ref in defined or ref.startswith("_"):
                continue
            owner = ctx["split"].get(ref)
            if not owner or owner == stem:
                continue
            # Only a DATA unit is a real dependency for this check. A code symbol can be
            # satisfied by the SDK/libc (memcpy maps to an init unit in the split map but is
            # declared and linked), and flagging those made every body that calls a library
            # function "not installable" (measured on main:auto_fn_8009F654_text: "depends on
            # auto_00_80003100_init (memcpy)").
            if not _re.search(r"_(data|rodata|bss|sbss|sdata|sdata2|sbss2)$", owner):
                continue
            if (module, owner) in ctx["installed"] or ("main", owner) in ctx["installed"]:
                continue
            blocked.setdefault(owner, []).append(ref)
        if blocked:
            who = "; ".join(f"{o} ({', '.join(sorted(r)[:2])})"
                            for o, r in sorted(blocked.items())[:3])
            out.append(f"depends on uninstalled unit(s): {who} - the object is exact but the "
                       f"link stays undefined until they land")

    # 4. a compiler-local definition retail's object provided that this object no longer does.
    want = {sym for sym in M.defined_symbols(retail) if _PARTIAL_DEF.match(sym)}
    lost = sorted(want - defined)
    if lost:
        out.append(f"replaces its split object but does not define {', '.join(lost[:4])}")
    return out


def asm_blocks(source: str, unit: str) -> list[str]:
    """asm blocks in the candidate that PROVENANCE cannot certify.

    The installer refuses unproven blocks but this tool used to report `sections match`, so a
    drain measured units as installable and the install then rejected them for a reason the
    measurement never saw. `tu_c16` (8,860 B) and `OSContext` (2,076 B) both looked installable
    and both carried hand-written asm. Report it here, first, because it is a property of the
    source and outranks any section difference.

    The decision is `asm_provenance.asm_gate` - is the block the developers' assembly? - not
    the curated allow-list, which was a claim and could not prove a transcription wasn't one.
    """
    path = Path(source)
    if not path.is_file():
        return []
    from asm_provenance import asm_gate  # noqa: PLC0415 - one definition, every reader
    return asm_gate(unit, path)["unproven"]


_NAMED_SYMBOL = None


def _externs_named_in(source: str) -> set[str]:
    """Symbol-like identifiers the SOURCE names, whether or not the object still mentions them.

    A lane post step can rename an undefined reference to a similarly spelled symbol
    (`lbl_15_rodata_EC_arr` -> `lbl_15_rodata_EC`), so the prepared object looks linkable and
    the source names something that does not exist. The object cannot show that; the text can.
    Only the project's symbol spellings are collected, so locals are not swept in.
    """
    global _NAMED_SYMBOL
    import re as _re
    if _NAMED_SYMBOL is None:
        # `@ha`/`@l`/`@h`/`@sda21` are relocation SUFFIXES written on a reference
        # (`lbl_x@ha`), not symbols; only the local/auto spellings (`@21`, `@etb_...`) are.
        # A match must not be a STRUCT FIELD or a member access: `void (*fn_18)(...)` and
        # `obj->vtbl->fn_18(...)` name a vtable slot, not a symbol, and treating them as
        # unresolved symbols refused a byte-exact body ('the source names fn_18, fn_1C, fn_24,
        # which nothing in the tree defines'). Exclude a match preceded by a word character,
        # `.`, `>` (arrow) or `*` (field declarator).
        _NAMED_SYMBOL = _re.compile(
            r"(?<![\w.>*])(?:lbl_|fn_|sub_|gap_)\w+\b|\b\w+_arr\b"
            r"|@(?!ha\b|l\b|h\b|sda21\b|sda2\b)\w+\b")
    return set(_NAMED_SYMBOL.findall(source or ""))


def parse_flags(raw: str) -> list[str] | None:
    """One flag list from every spelling a caller may use.

    `-O4,p` contains a comma, so splitting on commas turns it into `-O4` and a file named
    `p`, and mwcc then dies with an `-O` usage error that reads like a body defect. A
    comma-joined *list* (`-sdata,0`) still has to separate. Both rules are here, not in
    `main()`, so a reproducer can prove them without a compile.
    """
    import re as _re
    if not raw:
        return None
    out: list[str] = []
    # Split at a ",-" boundary so a flag that legally contains a comma keeps it.
    for chunk in _re.split(r",(?=-)", raw):
        for token in chunk.split():
            if "," not in token:
                out.append(token)
                continue
            # DEFECT: a comma-joined option VALUE was split. `-opt nocse,nocommonsubs` became
            # `-opt nocse nocommonsubs`, so mwcc read `nocommonsubs` as an input FILE and died
            # with "Errors caused tool to abort" - three units were reported as failing to
            # compile, and the same strings measured fine through the API path. The rule is
            # structural, not a whitelist: split ONLY when every part begins with `-` (a list of
            # flags); an option's argument list (`-O4,p`, `nocse,nocommonsubs`) stays whole.
            parts = [part for part in token.split(",") if part]
            if len(parts) > 1 and all(part.startswith("-") for part in parts):
                out.extend(parts)
                continue
            # A VALUE-TAKING flag joined to its value by a comma is a flag plus an argument
            # ('-sdata,0', '-Cpp_exceptions,on'), not one token - while '-O4,p' is one mwcc
            # token. The flag arity is the fact that decides it; argvutil already owns the
            # list, so a new flag is declared in one place.
            try:
                from argvutil import _VALUE_FLAGS as _VF  # noqa: PLC0415
            except Exception:  # noqa: BLE001 - no list means the old behaviour
                _VF = ()
            if parts and parts[0] in _VF and len(parts) > 1:
                out.append(parts[0])
                out.append(",".join(parts[1:]))
            else:
                out.append(token)
    return out or None


_C_SOURCE_SUFFIXES = {".c", ".cp", ".cpp", ".cc", ".cxx", ".c++"}


def _ignored_extension(source: str) -> str | None:
    """The suffix mwcc will not treat as a source, or None if it will.

    mwcc decides a file is "ignored" by its extension before it reads the body, so a
    `.draft` reports "All specified files were ignored" whatever is inside it. That is an
    input-path defect, not a body defect: name the extension as the cause.
    """
    suff = Path(source).suffix.lower()
    return None if suff in _C_SOURCE_SUFFIXES else (suff or None)


#: Units whose body passes every section check and which the drain still refuses for a
#: build-configuration reason ("breaks the build"). The install bar is the drain's, so a
#: measurement tool that reports these as installable is disagreeing with the gate that
#: decides - which is exactly how a lane was told "image_safe: true" and then had its row
#: dropped. Evidence is kept with the reason, not as a bare set.
def _load_deny() -> dict[str, str]:
    """The operator's deny list, read from config/GF7E01/unit_deny.json.

    This used to be a hand-kept dict here, and it drifted from the file the drain actually
    consults: `main:auto_03_801ED3EC_text` was measured image-safe by this tool while
    `integrate.preflight` refused it as "4-byte .text padding unit" (a duplicated copy of the
    deny file's own reason). One source of truth: whatever the drain refuses, this predicate
    refuses too, with the same text.
    """
    import json as _json  # noqa: PLC0415
    path = Path(__file__).resolve().parents[1] / "config" / "GF7E01" / "unit_deny.json"
    try:
        data = _json.loads(path.read_text())
    except (OSError, ValueError):
        return {}
    return {k: str(v) for k, v in data.items() if isinstance(v, str) and v.strip()}


KNOWN_BUILD_BREAKING: dict[str, str] = _load_deny()

#: A deny is a CACHE of a measurement, and it is only as good as the body it measured.
#: 41 of the 47 entries on 2026-11-11 say "its object's sections differ from retail ... source
#: reverted to asm": that is a verdict about a body that no longer exists, produced by a
#: measurement path that has since changed (extab folding, data units, section alignment, the
#: canonical reloc chain). A deny of that kind must not veto a body BEFORE it is measured -
#: verdict() would then report a unit as uninstallable whatever the source said, which is
#: exactly the "can score 100 % and still never install" class.
#:
#: Only these are structural: no C body can install the unit because the unit is not the link
#: object (split padding), or because the drain refuses it for a placement reason that needs a
#: joined TU instead of a single unit.
STRUCTURAL_DENY_MARKERS = (
    "4-byte .text padding unit",     # split padding, not a function
    "cannot be installed per-unit",  # needs the joined TU to place
)


def deny_class(reason: str) -> str:
    """'structural' when no single-unit body can install, 'measured' when only a past one failed."""
    low = (reason or "").lower()
    if any(m.lower() in low for m in STRUCTURAL_DENY_MARKERS):
        return "structural"
    return "measured"


def structural_denials() -> dict[str, str]:
    """The subset of the deny list that is a property of the UNIT, not of a reverted body."""
    return {k: v for k, v in KNOWN_BUILD_BREAKING.items() if deny_class(v) == "structural"}


def _post_text(post) -> str:
    """A manifest may carry `post` as a LIST; a regex/search needs a string.

    `verdict` handed the list to a regex and raised
    "TypeError: expected string or bytes-like object, got 'list'", which the caller reported as
    "verdict unavailable" - so a 100% unit was refused at the install dry run (lane46's
    auto_fn_8004EB70_text).
    """
    if isinstance(post, (list, tuple)):
        return " && ".join(str(x) for x in post if str(x).strip())
    return "" if post is None else str(post)


def verdict(unit: str, source: str, out: dict, post: str = "") -> tuple[bool, list[str]]:
    """THE installability predicate, for a body that has already been compiled.

    `one()` and every measurement tool that reports an "installable"/exact flag must agree,
    or a lane is handed a body the installer will refuse. Measured 2026-11-08: `close_kit`
    called 14 of 16 open units with a stored exact body "installable as-is" from size and
    sequence alone, and all 14 failed this predicate (relocations, symbol table, extra
    extab, or an asm transcription).

    Returns (ok, reasons). `out` is what handlers.lanes.prepare_candidate returned.
    """
    post = _post_text(post)
    import match as M  # noqa: PLC0415
    full = unit if ":" in unit else f"main:{unit}"
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    # A STALE deny must not veto the body before it is measured: judge the source the caller
    # handed us, and only refuse up front when the unit itself cannot be the link object.
    _deny = KNOWN_BUILD_BREAKING.get(full) or KNOWN_BUILD_BREAKING.get(stem)
    if _deny and deny_class(_deny) == "structural":
        return False, [f"known build-breaking unit: {_deny}"]
    _prior = (f"a previous body for this unit was refused ({_deny}); re-measured here"
              if _deny else "")
    retail = M.unit_paths(module, stem)["retail"]
    unlisted = asm_blocks(source, unit)
    reasons: list[str] = []
    if unlisted:
        # Still measure every section: a lane whose body is exact except for the allow-list
        # must be able to prove that, otherwise the only way to learn it is to read the tool.
        reasons.append(f"asm block(s) {unlisted} have no provenance - not installable whatever "
                       f"the sections say")
    diff = compare(module, stem, Path(out["obj"]), retail)
    # ELF STRUCTURE, BEFORE the linker sees it. Twelve installed objects carried a `.symtab`
    # whose sh_info said 6 while their locals ran to index 21-25 (a binding adopted onto a
    # symbol after the local range). objdiff rejects that table, and it is the shape mwldeppc
    # can crash on - the install link's code=139. Every per-section check passed, so the object
    # was installed and the failure surfaced later as a segfault with no unit attribution.
    # Getting this refusal here costs one small read and names the build-breaking property.
    try:
        import data_extern as _DE  # noqa: PLC0415
        for _why in _DE.selftest(Path(out["obj"])) or []:
            diff.append(f"malformed object: {_why}")
    except Exception:  # noqa: BLE001 - a structural probe must never mask the section verdict
        pass
    score = out.get("score") or {}
    if score.get("reloc_equal") is False:
        diff.append("relocations differ from retail")
    if score.get("extra_sections"):
        diff.append(f"extra section(s) {list(score['extra_sections'])}")
    if not score.get("ok"):
        for name, state in sorted((score.get("sections") or {}).items()):
            if state == "diff" and not any(name in d for d in diff):
                diff.append(f"{name}: differs from retail")
    got = _defined_text(Path(out["obj"]))
    want = _defined_text(retail)
    if want:
        ctx = _cross_ctx(module)
        own = {stem} | set(ctx["unit_syms"].get(unit) or ctx["unit_syms"].get(stem) or set())
        missing = [name for name in want if name in own and name not in got]
        if missing:
            # A body compiled as C++ without `extern "C"` DEFINES the function under a mangled
            # name, so "does not define fn_X" reads as if the source were wrong when the only
            # problem is the language (lane145 #382). Name the mangled symbol when it exists.
            mangled = {}
            try:
                all_defined = M.defined_symbols(Path(out["obj"]))
                for name in missing:
                    for sym in all_defined:
                        if sym != name and (name in sym or sym.endswith("__" + name)):
                            mangled[name] = sym
                            break
            except Exception:  # noqa: BLE001 - the hint is advisory
                mangled = {}
            extra = ("" if not mangled else
                     f"; defined under a MANGLED name ({', '.join(f'{k} as {v}' for k, v in
                                                              mangled.items())}) - the body is "
                     f"compiled as C++, so add extern \"C\" or save it as .c")
            diff.append(f"does not define {missing}, which the split gives this unit "
                        f"(retail: {want})" + extra)
    diff.extend(cross_unit_diff(unit, Path(out["obj"])))
    if diff and _prior:
        diff.append(_prior)
    try:
        src_text = Path(source).read_text(errors="replace")
        named = _externs_named_in(src_text)
        ctx = _cross_ctx(module)
        defined_here = M.defined_symbols(Path(out["obj"]))
        referenced_here = M.referenced_symbols(Path(out["obj"]))
        # The object's own reference set: a source name that is absent from it cannot reach
        # the linker, so it is not a missing reference. A post step may rename the reference
        # in the OBJECT rather than in the source (`surplus_section`/`link_alias` point
        # `lbl_80262EE8` at the split's `@13_80262EE8`, which no C identifier can spell).
        referenced_here = M.referenced_symbols(Path(out["obj"]))
        import re as _re  # noqa: PLC0415
        renamed = {m.group(1) for m in _re.finditer(r"--redefine-sym\s+(\w+)=\w+", post or "")}
        # A hand-written asm body names its own branch labels (`lbl_loop:`, `lbl_ret:`). They
        # match the project's `lbl_` spelling but are LOCAL labels in this source, not symbols
        # the tree must define: two allow-listed asm units were reported uninstallable for it.
        local_labels = set(_re.findall(r"(?m)^\s*([A-Za-z_]\w*)\s*:", src_text))
        # A lane may name a LOCAL after a project symbol (`lbl_802971A8p` for a pointer into
        # lbl_802971A8). Reporting that as "names X, which nothing defines" is a false
        # positive; if stripping one or two trailing letters yields a declared/split symbol,
        # treat it as an alias of that symbol, not a missing one.
        def _alias_of_known(n: str) -> bool:
            for cut in (1, 2, 3):
                if len(n) - cut >= 4 and n[:-cut] in (ctx["declared"] | set(ctx["split"])):
                    return True
            return False

        unknown = sorted(n for n in named
                         if n not in ctx["declared"] and n not in ctx["split"]
                         and n not in defined_here and n != stem and n not in renamed
                         and n not in local_labels and not _alias_of_known(n)
                         # A name the post chain retargeted is not a missing reference: the
                         # built object no longer mentions it (`surplus_section`/`link_alias`
                         # rename `lbl_80262EE8` to the split's `@13_80262EE8`, which no C
                         # identifier can spell). Ask the object, not the source text.
                         and n in referenced_here)
        if unknown:
            diff.append("the source names " + ", ".join(unknown[:4])
                        + ", which nothing in the tree defines")
    except OSError:
        pass
    # DEFECT #1097: with post='all' a folded body reports five reasons of which two are
    # mechanical consequences of .text not being exact yet, so a lane cannot tell which ones
    # it has to chase. Tag the downstream ones and say which reasons name the SOURCE.
    try:
        _ct = (M.section_bytes(Path(out["obj"])) or {}).get(".text", b"")
        _rt = (M.section_bytes(retail) or {}).get(".text", b"")
        text_exact = bool(_ct) and _ct == _rt
    except Exception:  # noqa: BLE001 - a tag must never change the verdict
        text_exact = True
    everything = reasons + diff
    if everything and not text_exact:
        downstream = (".text", ".extab", "relocations", "section", "symbol table",
                      "jumptable", "pool", "replaces its split object")
        source_side = []
        tagged = []
        for d in everything:
            if any(k in d for k in downstream):
                tagged.append(d + "  [DOWNSTREAM: resolves once .text is byte-exact]")
            else:
                tagged.append(d + "  [SOURCE: needs a source change whatever .text does]")
                source_side.append(d)
        everything = tagged
        if source_side:
            everything.append(f"{len(source_side)} reason(s) need source work now; the rest "
                              f"are downstream of .text")
        else:
            everything.append("every reason above is DOWNSTREAM of .text - fix the code and "
                              "re-measure before chasing sections or relocations")
    return (not reasons and not diff), everything


def _registered_post(unit: str) -> str:
    """The post chain this unit's RECIPE registers in config/GF7E01/unit_post.json.

    DEFECT #2806: an installed unit's recipe carries its chain, and the measure path applies it
    automatically. Passing `post="all"` on top of it applies the canonical chain AND the
    registered one, so re-checking an installed unit reported a false regression
    (main:fn_801D30B0: 10.06 % with post="all", 100 % with post=""). Reading the registry back
    is what lets this function say which of the two numbers is the unit's own recipe.
    """
    import json  # noqa: PLC0415
    stem = unit.rpartition(":")[2] or unit
    path = Path(__file__).resolve().parent.parent / "config" / "GF7E01" / "unit_post.json"
    try:
        data = json.loads(path.read_text())
    except (OSError, ValueError):
        return ""
    value = data.get(stem) or data.get(unit) or ""
    return value if isinstance(value, str) else ""


def one(unit: str, source: str, compiler: str | None, flags: list[str] | None,
        post: str, built: list | None = None, seq: bool = False) -> int:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unlisted = asm_blocks(source, unit)
    if unlisted:
        print(f"{unit}: asm block(s) {unlisted} have no provenance - not installable whatever "
              f"the sections say")
        return 1
    bad_ext = _ignored_extension(source)
    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        if bad_ext:
            print(f"{unit}: does not compile - source {source!r} has extension {bad_ext!r}, "
                  f"which mwcc does not treat as a source file (it reports 'All specified "
                  f"files were ignored'); copy it to a .c file and retry.")
        else:
            print(f"{unit}: does not compile\n{(out.get('error') or '')[-800:]}")
        return 1
    if built is not None:
        built.append(out)
    score = out.get("score") or {}
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    registered = _registered_post(unit)
    if registered and post.strip():
        print(f"{unit}: note - this unit's recipe already registers a post chain "
              f"({registered.count('&&') + 1} step(s) in config/GF7E01/unit_post.json) and the "
              f"measure path applies it automatically, so --post \"\" is the correct re-check. "
              f"Measuring with an explicit chain ON TOP of it can report a false regression "
              f"(defect #2806); the registered recipe wins below.", file=sys.stderr)
    ok, diff = verdict(unit, source, out, post)
    if not ok and registered and post.strip():
        # Report BOTH numbers rather than a regression that is an artefact of double-applying a
        # chain. One extra compile only on the failing path, and it is the compile that decides
        # whether the unit is actually installable under its own recipe.
        reg_out = prepare_candidate(unit, source, compiler, flags, "")
        reg_ok, reg_diff = verdict(unit, source, reg_out, "")
        reg_pct = (reg_out.get("score") or {}).get("pct")
        print(f"{unit}: the registered recipe measures {reg_pct:.2f}% "
              f"({'installable' if reg_ok else 'not installable'}); the explicit chain measured "
              f"{((score or {}).get('pct') if score is not None else float('nan')):.2f}% - "
              f"reporting the registered recipe, which is the unit's own", file=sys.stderr)
        if reg_ok:
            out, score, ok, diff = reg_out, (reg_out.get("score") or {}), True, reg_diff
        else:
            out, score = reg_out, (reg_out.get("score") or {})
    pct = score.get("pct")
    # Opt-in diagnostic, never a verdict. `pct` is position-matched words, so one inserted
    # instruction zeroes a whole body and a body with one swapped independent load is
    # indistinguishable from a body that does not compile; `insn_seq` aligns the streams and
    # names the residual in one line.  The exit code below is untouched on purpose: the
    # install bar is the four facts, and a similarity ratio is not one of them.
    if seq:
        import insn_seq  # noqa: PLC0415
        info = insn_seq.report(unit, Path(out["obj"]), retail, pct)
        print(f"  sequence: pos {info['pos_words']} ({info['pos_pct']:.2f}%)  "
              f"seq {info['seq_ratio']:.2f}%  shape {info['shape_ratio']:.2f}%  "
              f"mnem-bag {info['mnemonic_bag_ratio']:.2f}%")
        print(f"  residual: {info['residual']}")
        # A pool unit that is not text-exact yet has no other intermediate signal: pool_sym
        # refuses (correctly), and the extra .rodata then reads as "extra section", which is
        # the same line a genuinely wrong object produces. Report the pool state here so one
        # call answers both "how far is the body" and "is the pool even retargetable".
        try:
            import pool_sym  # noqa: PLC0415
            diag = pool_sym.diagnose(Path(out["obj"]), retail)
            if diag.get("private_symbols"):
                print(f"  pool: {diag['pool_shape']}"
                      + (f" - {diag['reason']}" if diag.get("reason") else ""))
        except Exception as exc:  # noqa: BLE001 - a diagnostic must not mask the verdict
            print(f"  pool: report unavailable ({exc})")
    if ok:
        # DEFECT #1087: the verdict line never said whether an asm block is involved, so a brief
        # that gates on `arm.asm_block false` could not be evaluated from this output at all. Say
        # it explicitly; unit_sections already refuses an unallow-listed block earlier, so a
        # passing line here means "no block, or an allow-listed one".
        _blocks = asm_blocks(source, unit)
        _arm = "no asm block" if not _blocks else f"allow-listed asm block(s) {_blocks}"
        print(f"{unit}: sections match ({pct:.2f}%); relocations equal; "
              f"defined symbols equal; ownership preflights pass; arm.asm_block=false "
              f"({_arm})")
        return 0
    print(f"{unit}: {pct:.2f}% text, but not installable:")
    # A FAILED post chain is not a property of the body, and reporting only the section diff
    # hides it: a lane then edits source to fix a section that its chain was supposed to drop
    # (defect #864 - `drop_data` died inside objcopy while the measurement looked like a plain
    # "not installable"). Name the failing step and what it said.
    if not out.get("post_ok", True):
        failed = [st for st in (out.get("post_steps") or [])
                  if str(st.get("status", "")).startswith("failed")
                  or st.get("status") == "refused"]
        named = ", ".join(f"{st.get('step')}:{st.get('status')}" for st in failed) or "unknown step"
        print(f"  post chain FAILED ({named}) - the object was not transformed; "
              f"fix the chain before reading the diff")
        tail = [ln for ln in (out.get("post_log") or "").splitlines() if ln.strip()][-2:]
        for line in tail:
            print(f"  {line[:220]}")
    for line in diff:
        print(f"  {line}")
    return 1


def staged(src_root: Path | None = None, build_root: Path | None = None,
           runner=None, module_filter: str | None = None) -> int:
    """Check every source already staged in src/ the way one unit is checked.

    This used to call `compare()` only, on whatever `.o` happened to be on disk: no
    relocations, no NOBITS layout, no asm, no defined symbols, and no evidence the object
    came from the source at all. It reported `0 object(s) differ` for a tree the installer
    would refuse. Each staged unit now goes through `one()`, which compiles from the source
    with the registered recipe and applies every check a single-unit run applies.
    """
    src_root = Path(src_root or ROOT / "src" / "GF7E01")
    build_root = Path(build_root or ROOT / "build" / "GF7E01")
    runner = runner or one
    bad = stale = checked = 0
    for module, base in [("main", src_root)] + [(d.name, d) for d in src_root.iterdir()
                                                if d.is_dir()]:
        if module_filter and module != module_filter:
            continue
        built = build_root / ("" if module == "main" else module) / "src"
        if not built.is_dir():
            continue
        for obj in sorted(built.glob("*.o")):
            try:
                if obj.stat().st_size == 0:
                    continue      # staged but not built yet; not a section difference
            except OSError:
                continue          # vanished mid-rebuild (a concurrent gate is rewriting it)
            src = base / f"{obj.stem}.c"
            if not src.is_file():
                src = base / f"{obj.stem}.cp"
            if not src.is_file():
                continue          # object of a source that was reverted
            # A staged object older than its source is a tree that was not rebuilt after the
            # edit. The object on disk is not evidence for the source, and --staged is a gate
            # on the tree, so say that instead of silently judging the new source (or the old
            # object) as green.
            try:
                if obj.stat().st_mtime < src.stat().st_mtime:
                    stale += 1
                    print(f"{module}:{obj.stem}: stale object older than its source - rebuild "
                          f"before trusting --staged")
                    continue
            except OSError:
                continue
            checked += 1
            try:
                rc = runner(f"{module}:{obj.stem}", str(src), None, None, "")
            except Exception as exc:  # noqa: BLE001 - name it, do not hide it
                bad += 1
                print(f"{module}:{obj.stem}: measurement failed: {exc}")
                continue
            if rc:
                bad += 1
    print(f"staged: {bad} of {checked} object(s) differ from retail"
          + (f"; {stale} stale object(s) not measured" if stale else ""))
    return 1 if (bad or stale) else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("source", nargs="?")
    ap.add_argument("--staged", action="store_true")
    ap.add_argument("--module", default=None,
                    help="with --staged: only this module (main, m4, mb01a, ...)")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="")
    ap.add_argument("--post", default="")
    ap.add_argument("--seq", action="store_true",
                    help="print the instruction-sequence diagnostic (tools/insn_seq.py). "
                         "It never changes the verdict: the install bar stays the four facts")
    # `--flags -O4,p` is the natural spelling and argparse parses `-O4,p` as an option.
    # Normalise it here so the tool accepts the obvious form as well as `--flags=-O4,p`.
    import args as _args  # noqa: PLC0415

    a = ap.parse_args(_args.join_option_values(argv, _args.FLAG_OPTIONS))
    if a.staged:
        return staged(module_filter=a.module)
    if not a.unit or not a.source:
        ap.error("need <unit> <source>, or --staged")
    return one(a.unit, a.source, a.compiler, parse_flags(a.flags), a.post, seq=a.seq)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
