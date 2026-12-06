#!/usr/bin/env python3
"""Lift, compile and score a single dtk unit against its retail object.

    python3 tools/match.py lift  <module> <unit>   # m2c -> src/.../<unit>.c
    python3 tools/match.py build <module> <unit>   # mwcc -> build/scratch/match/
    python3 tools/match.py score <module> <unit>   # byte/reloc comparison
    python3 tools/match.py try   <module> <unit>   # lift+build+score, record attempt
    python3 tools/match.py best  <module> <unit>   # try each compiler version

<module> is "main" for the DOL or a REL name. A unit is the dtk unit name, e.g.
auto_03_8000DE20_text.

Scoring is deliberately byte-level: .text bytes must be identical, and every
other section present in the retail object must be identical too. A percentage
is reported as matched instruction words / total, which is what objdiff's
per-function percentage reduces to for straight-line code.
"""
from __future__ import annotations

import argparse
import fcntl
import json
import os
import re
import shutil
import subprocess
import sys
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

BUILD = ROOT / "build" / "GF7E01"
WORK = ROOT / "build" / "scratch" / "match"
TOOLS = ROOT / "build" / "tools"
WIBO = TOOLS / "bin" / "wibo"
BIN = TOOLS / "binutils"
COMPILERS = TOOLS / "compilers"
SRC = ROOT / "src"

CFLAGS = [
    "-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int",
    "-fp", "hardware", "-Cpp_exceptions", "off", "-O4,p", "-inline", "auto",
    "-pragma", "cats off", "-pragma", "warn_notinlined off", "-maxerrors", "1",
    "-nosyspath", "-RTTI", "off", "-fp_contract", "on", "-str", "reuse",
    "-multibyte", "-use_lmw_stmw", "on", "-DNDEBUG=1", "-i", str(ROOT / "include"),
    # The project's unit rule passes the same include set (libc for stdarg/stdio, src/sdk for
    # the reconstructed SDK headers, src for shared local headers). Without them a source that
    # the build compiles fails here on `#include <stdarg.h>` and the unit is dropped as
    # "does not compile" even though it is exact.
    "-i", str(ROOT / "include" / "libc"), "-i", str(ROOT / "src"),
    "-i", str(ROOT / "src" / "sdk"), "-i", str(ROOT / "src" / "sdk" / "gx"),
    "-i", str(ROOT / "build" / "GF7E01" / "include"),
]
# Each SDK library's sources include their private headers by bare name ("__card.h",
# "OSPrivate.h"), so a reconstructed unit needs that library's directory on the include path
# exactly as the shipped translation unit did.
for _d in sorted((ROOT / "src" / "sdk").iterdir()) if (ROOT / "src" / "sdk").is_dir() else []:
    if _d.is_dir():
        CFLAGS += ["-i", str(_d)]

MW_VERSIONS = ["GC/2.6", "GC/1.3.2", "GC/1.2.5n", "GC/2.0", "GC/1.3"]

# mwcc's real -opt grammar. It answers "Unknown option" and *exits 0* for anything else, so an
# invalid flag silently measures the default: a wave that believed it had tested -opt nofold /
# -opt noaddr / -opt nocopyprop was measuring the default three times. Validate instead of guessing.
# mwcc's own grammar, transcribed from the list the compiler prints when it is handed an
# unknown `-opt` word:
#   expected one of off|none, on, all|full, [no]space, [no]speed, l[evel],
#   [no]cse|[no]commonsubs, [no]deadcode, [no]deadstore, [no]lifetimes,
#   [no]loop[invariants], [no]prop[agation], [no]strength, [no]dead, [no]peep[hole],
#   [no]schedule, display|dump
# The hand-written list rejected the compiler's OWN abbreviations (`-opt none`, `full`,
# `prop`, `peep`, `noprop`) while claiming the compiler would ignore them (defect #453).
OPT_SUBOPTIONS = {
    "off", "none", "on", "all", "full", "space", "nospace", "speed", "nospeed", "display",
    "dump",
    "l", "level",
    "cse", "nocse", "commonsubs", "nocommonsubs",
    "deadcode", "nodeadcode", "deadstore", "nodeadstore",
    "lifetimes", "nolifetimes", "loop", "noloop",
    "loopinvariants", "noloopinvariants",
    "prop", "noprop", "propagation", "nopropagation",
    "strength", "nostrength",
    "dead", "nodead", "peep", "nopeep", "peephole", "nopeephole",
    "schedule", "noschedule",
}


OPT_LEVELS = {"0", "1", "2", "3", "4"}


def check_flags(extra: list[str]) -> list[str]:
    """Reject flags mwcc would silently ignore. Returns the same list for chaining.

    -opt takes a *comma-separated list*, so `-opt speed,level=3,nocommonsubs` is one
    valid argument and validating only its first word would pass an invalid tail:
    every word is checked, and a level outside 0-4 is rejected here rather than
    silently clamped.
    """
    problems = []
    for i, token in enumerate(extra):
        if token == "-opt" and i + 1 < len(extra):
            for word in extra[i + 1].split(","):
                sub, _, val = word.partition("=")
                if sub not in OPT_SUBOPTIONS:
                    # Naming the neighbours is the difference between a typo and a guess:
                    # lane29 tried "-opt noscheduling" and had no way to ask what the valid
                    # spellings are (the answer is noschedule).
                    near = sorted(x for x in OPT_SUBOPTIONS
                                  if x.startswith(sub[:4]) or sub.startswith(x[:4]))
                    problems.append(
                        f"-opt {extra[i + 1]}: {sub!r} is not a Metrowerks option "
                        f"(the compiler prints 'Unknown option' and exits 0)"
                        + (f"; did you mean {', '.join(near[:4])}?" if near else ""))
                elif sub in ("level", "l") and val and val not in OPT_LEVELS:
                    problems.append(f"-opt {extra[i + 1]}: level must be 0-4, not {val!r}")
    if problems:
        raise ValueError("; ".join(problems))
    return extra


def unit_paths(module: str, unit: str) -> dict[str, Path]:
    if module == "main":
        base = BUILD
        src = SRC / "GF7E01"
    else:
        base = BUILD / module
        src = SRC / "GF7E01" / module
    asm_path = base / "asm" / f"{unit}.s"
    retail = base / "obj" / f"{unit}.o"
    # A unit name may carry a SOURCE suffix (main:__init_cpp_exceptions.cpp comes from a
    # shipped `__init_cpp_exceptions.cpp`), while the split object and asm are named after the
    # stem. Without this fallback the unit had text_size 0, no retail object, and the factory
    # picked it first on every pass because it sorts by size.
    if not retail.exists():
        alt = base / "obj" / f"{unit.split('.')[0]}.o"
        if alt.exists():
            retail = alt
    if not asm_path.exists():
        alt = base / "asm" / f"{unit.split('.')[0]}.s"
        if alt.exists():
            asm_path = alt
    return {
        "asm": asm_path,
        "retail": retail,
        "src": src / f"{unit}.c",
        "obj": WORK / f"{module}__{unit}.o",
    }


#: Canonical spelling of a retail split object path. `build/GF7E01/obj/<unit>.o` is *main's*
#: layout only; a REL unit lives under its module. Tools that quote one path should quote this.
RETAIL_OBJ_DOC = "build/GF7E01/[<module>/]obj/<unit>.o"


def retail_obj(unit: str, module: str | None = None) -> Path:
    """The retail split object for `module:unit` or for a bare unit name.

    `build/GF7E01/obj/<unit>.o` exists only for main (5,160 objects); every REL module keeps
    its own at `build/GF7E01/<module>/obj/<unit>.o`.  A caller that was handed a bare stem
    (a manifest row, a ledger's `unit` column, a CLI argument) therefore cannot construct the
    path at all, which is how the mbg lane's first `dtk_run elf disasm` call named a file that
    does not exist.  A bare stem is resolved by searching the module directories, and an
    ambiguous stem is an error rather than a guess.
    """
    if module:
        return unit_paths(module, unit)["retail"]
    name, _, stem = unit.rpartition(":")
    if name and stem:
        return unit_paths(name, stem)["retail"]
    hits = sorted(BUILD.glob("*/obj/" + unit + ".o"))
    main = BUILD / "obj" / f"{unit}.o"
    if main.is_file():
        hits.insert(0, main)
    if len(hits) == 1:
        return hits[0]
    if not hits:
        raise FileNotFoundError(f"no split object for {unit!r} under {BUILD} "
                                f"({RETAIL_OBJ_DOC})")
    raise FileNotFoundError(
        f"{unit!r} is ambiguous: " + ", ".join(str(p.parent.parent.name) for p in hits)
        + " all define it; pass module:unit")


def source_suffix(module: str, unit: str, retail: Path | str | None = None) -> str:
    """The extension a candidate must be written with: `.cp` when retail owns exception tables.

    A unit that owns `.extab`/`.extabindex` cannot be measured from a plain C compile that
    never turns exceptions on; the language mode is the lever, and the extension is how
    `build` selects it. `w_small_lift` made this call inline and `lift_batch` did not, which
    is why one path could install extab units and the other could not.
    """
    target = Path(retail) if retail is not None else unit_paths(module, unit)["retail"]
    try:
        secs = section_bytes(target)
        owns = bool(secs.get("extab") or secs.get("extabindex"))
    except Exception:  # noqa: BLE001 - a missing object is "no extab", not a crash
        owns = False
    return ".cp" if owns else ".c"


CPP_SUFFIXES = (".cp", ".cpp", ".cc", ".cxx", ".c++")


def stage_suffix(module: str, unit: str, text: str = "",
                 suffix: str | None = None) -> str:
    """The extension to write a candidate body with, given the unit and its text.

    Precedence: an explicit suffix, C++-only syntax in the text, else `.c`.

    The extension does NOT select the exception tables: `-Cpp_exceptions` does, and
    `prepare_candidate` infers it from retail's extab/extabindex. Forcing `.cp` whenever
    retail owns extab wrote C-shaped bodies into C++ compilation, where an implicit
    declaration (which C accepts) is an error - an experiment's 3 of 4 trials and every
    block_diff regeneration on `main:auto_fn_80044E8C_text` aborted in mwcc with
    "undefined identifier" for a body that had measured fine as C (lane164 #437, #440, #459).
    """
    if suffix:
        s = str(suffix).strip()
        s = s if s.startswith(".") else "." + s
        return s if (s.lower() in CPP_SUFFIXES or s.lower() == ".c") else ".c"
    try:
        from handlers.lanes import _looks_cpp  # noqa: PLC0415 - avoids an import cycle
        if text and _looks_cpp(text):
            return ".cp"
    except Exception:  # noqa: BLE001
        pass
    return ".c"


def wrap_cpp_linkage(text: str) -> str:
    """Wrap a C body in `extern "C"` so a `.cp` compile keeps the retail symbol names.

    MWCC mangles every definition in a `.cp` file (`fn_80012900` becomes `fn_80012900__F...`),
    so the naive "write .cp for extab units" trick produces the right sections and the wrong
    symbol table, and `install_units` rejects it. `extern "C"` is the one-line fix; the
    leading include block stays outside so C headers are not parsed as C++ declarations.
    """
    if not text.strip() or 'extern "C"' in text:
        return text
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        s = lines[i].strip()
        if not s or s.startswith("#include") or s.startswith("//"):
            i += 1
            continue
        break
    head, body = lines[:i], lines[i:]
    if not any(line.strip() for line in body):
        return text
    return "\n".join(head + ['', 'extern "C" {'] + body + ["}"]) + "\n"


def run(cmd: list[str], **kw) -> subprocess.CompletedProcess:
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


# A Metrowerks invocation that has not finished in this long is wedged, not slow: a
# compile is 1-5 s and the slowest measured whole-image link under three concurrent
# spinners was 135 s. Without a ceiling the compile path is worse than slow - it is a
# project-wide stall, because every other lane queues on the same lock while one
# spinning mwcc holds it (measured: an install blocked in locks_lock_inode_wait for 17
# minutes). A timeout turns that into a named failure at the step that caused it.
TOOL_TIMEOUT = int(os.environ.get("SFA_TOOL_TIMEOUT", "600"))


def _run_tool(cmd: list[str], **kw) -> subprocess.CompletedProcess:
    """`run` with a ceiling: exit 124 and a reason instead of a stranded lock."""
    try:
        return subprocess.run(cmd, capture_output=True, text=True, timeout=TOOL_TIMEOUT, **kw)
    except subprocess.TimeoutExpired:
        return subprocess.CompletedProcess(
            cmd, 124, "", f"timed out after {TOOL_TIMEOUT}s: {' '.join(cmd[:3])} ... "
                          f"(a Metrowerks tool this slow has wedged; tools/comment_fix.py "
                          f"--check <obj> is the first thing to look at)")


# m2c's structural analysis (if/switch reconstruction) can blow up exponentially on a
# very large function, so a per-unit ceiling is the difference between a named fallback
# and a wedged worker that consumes the whole unit budget with nothing to show.  120 s
# is generous (a 12 KB function lifts in well under a second here) and still bounded;
# SFA_M2C_TIMEOUT overrides it (a float is accepted so tests can use sub-second values).
M2C_TIMEOUT = float(os.environ.get("SFA_M2C_TIMEOUT", "120"))


def _run_m2c(cmd: list[str]) -> tuple[str, bool]:
    """Run one m2c invocation with the per-unit ceiling.

    Returns `(stdout, timed_out)`.  A timeout is a named failure at this step, not a
    silent hang; the caller falls back to a cheaper reconstruction and, failing that,
    records the disassembly instead of returning an empty body.
    """
    try:
        proc = subprocess.run(cmd, capture_output=True, text=True,
                              timeout=M2C_TIMEOUT, cwd=str(ROOT),
                              env={**os.environ, "PYTHONPATH": str(ROOT / "tools")})
        return proc.stdout, False
    except subprocess.TimeoutExpired:
        return "", True



TABLE_DATA_CACHE: dict[str, str] = {}


def _load_data_asm(module: str) -> str:
    """Concatenated .data/.rodata asm for a module (jump tables live there)."""
    if module in TABLE_DATA_CACHE:
        return TABLE_DATA_CACHE[module]
    base = BUILD if module == "main" else BUILD / module
    chunks = []
    for asm in sorted(base.glob("asm/*.s")):
        try:
            text = asm.read_text(errors="replace")
        except OSError:
            continue
        if ".obj " in text:
            chunks.append(text)
    TABLE_DATA_CACHE[module] = "\n".join(chunks)
    return TABLE_DATA_CACHE[module]


def _function_base_map(asm_text: str) -> dict[str, int]:
    """Map each `.fn NAME` to its start address, from dtk's per-function header.

    dtk precedes every function with `# .text:0x0 | 0xADDR | size: 0xNN` and the
    `.fn NAME, global` line.  The address is what `augment_with_jump_tables`
    needs to turn a `NAME+0xNN` jump-table entry into a `.L_<absolute address>`
    label even when the name does not embed its own address (e.g.
    `__OSUnhandledException`, unlike `fn_8000ECC8`).
    """
    out: dict[str, int] = {}
    lines = asm_text.splitlines()
    for i, line in enumerate(lines):
        m = re.match(r"#\s+\S+:\S+\s*\|\s*0x([0-9A-Fa-f]+)\s*\|\s*size:", line)
        if not m:
            continue
        addr = int(m.group(1), 16)
        for j in range(i + 1, min(i + 3, len(lines))):
            fn = re.match(r"\.fn\s+(\S+)\s*,", lines[j].strip())
            if fn:
                out[fn.group(1)] = addr
                break
    return out


def _is_jump_table_block(block: list[str]) -> bool:
    """True when a dtk `.obj` block is a clean run of `sym+offset` pointers.

    A switch jump table is a list of `.4byte NAME+0xNN` entries; a string/float
    pool is `.4byte 0x...` literals (or `.ascii`).  `augment_with_jump_tables`
    uses this to only inject compiler-private (`@N_...`) data that is a table.
    """
    entries = 0
    for line in block[1:]:  # skip the `.obj "name", global` header
        s = line.strip()
        if not s:
            continue
        if re.match(r"\.4byte\s+\S+\+0x[0-9A-Fa-f]+$", s):
            entries += 1
        else:
            return False
    return entries >= 1


def augment_with_jump_tables(asm_text: str, module: str) -> str:
    """Append the jumptable_* data blocks this unit references.

    m2c needs the table contents in the same input file as the bctr. dtk keeps
    them in a separate data unit, so they are copied in and the entries are
    rewritten from `sym+0xNN` to the `.L_<address>` labels m2c understands.
    Compiler-private pool symbols (`@87_802631C4`) that hold a switch table are
    carried too; a string/float pool is left alone.
    """
    # main names are jumptable_<addr>; REL modules are jumptable_<sec>_data_<off>;
    # compiler-private pool symbols are @N_<addr>.
    names = set(re.findall(r"jumptable_[0-9A-Za-z_]+", asm_text))
    names |= set(re.findall(r"@\d+_[0-9A-Fa-f]+", asm_text))
    if not names:
        return asm_text
    fn_addrs = _function_base_map(asm_text)
    data = _load_data_asm(module)
    lines = data.splitlines()
    blocks = []
    for name in sorted(names):
        start = None
        for i, line in enumerate(lines):
            if line.startswith(f".obj {name}") or line.startswith(f'.obj "{name}"'):
                start = i
                break
        if start is None:
            continue
        block = []
        for line in lines[start:]:
            if line.startswith(".endobj"):
                break
            block.append(line)
        # Only carry a compiler-private table when it is a clean run of
        # `sym+offset` pointers; a string/float pool must not be injected as
        # data or m2c could mistake it for a jump table.
        if name.startswith("@") and not _is_jump_table_block(block):
            continue
        # Pool symbols carry a `@` that the assembler quotes, so the injected
        # label must be quoted too (`"@87_802631C4":`).
        label_tok = f'"{name}"' if name.startswith("@") else name
        rendered = [f"{label_tok}:"]
        for line in block[1:]:
            m = re.match(r"\s*\.4byte\s+(\S+)\+0x([0-9A-Fa-f]+)", line)
            if m:
                base_sym, off = m.group(1), int(m.group(2), 16)
                addr = None
                sym_m = re.match(r"fn_(?:[0-9A-Za-z]+_)?([0-9A-Fa-f]+)$", base_sym)
                if sym_m:
                    addr = int(sym_m.group(1), 16) + off
                elif base_sym in fn_addrs:
                    addr = fn_addrs[base_sym] + off
                if addr is not None:
                    rendered.append(f"\t.4byte .L_{addr:08X}")
                    continue
            rendered.append(line)
        blocks.append("\n".join(rendered))
    if not blocks:
        return asm_text
    appended = asm_text + "\n.section .data\n" + "\n".join(blocks) + "\n"
    # A jump-table target may not have a branch pointing at it, so dtk never
    # emitted its label. Add the label on the instruction line it addresses.
    used = set(re.findall(r"\.L_([0-9A-Fa-f]{8})", "\n".join(blocks)))
    defined = set(re.findall(r"^\.L_([0-9A-Fa-f]{8}):", appended, flags=re.M))
    missing = used - defined
    if missing:
        out_lines = []
        for line in appended.splitlines():
            if line.startswith("/* "):
                addr = line[3:11]
                if addr in missing:
                    out_lines.append(f".L_{addr}:")
            out_lines.append(line)
        appended = "\n".join(out_lines) + "\n"
    return appended


_SYMBOL_CACHE: dict[str, dict[str, tuple[str, int, str]]] = {}


def symbol_table(module: str) -> dict[str, tuple[str, int, str]]:
    """name -> (section, size, kind) from the module's symbols.txt."""
    if module in _SYMBOL_CACHE:
        return _SYMBOL_CACHE[module]
    path = ROOT / "config" / "GF7E01" / ("symbols.txt" if module == "main"
                                        else f"{module}/symbols.txt")
    table: dict[str, tuple[str, int, str]] = {}
    if path.is_file():
        for line in path.read_text().splitlines():
            m = re.match(r"^(\S+)\s*=\s*\.(\w+):0x[0-9A-Fa-f]+;\s*//(.*)$", line.strip())
            if not m:
                continue
            attrs = m.group(3)
            size = re.search(r"size:0x([0-9A-Fa-f]+)", attrs)
            kind = "function" if "type:function" in attrs else "object"
            table[m.group(1)] = (m.group(2), int(size.group(1), 16) if size else 0, kind)
    _SYMBOL_CACHE[module] = table
    return table


# Sections the compiler addresses through r13/r2. Everything else must be
# reached with lis/addi, which requires a declaration the compiler cannot treat
# as a small-data scalar.
SMALL_DATA = {"sdata", "sbss", "sdata2", "sbss2"}


def sanitize_source(text: str, module: str = "main") -> str:
    """Make m2c output compile under CodeWarrior C without changing semantics.

    m2c types an unknown pointer as `void *` and then performs pointer
    arithmetic on it, which CodeWarrior rejects (`illegal type`). Any such
    variable is really a byte pointer, so the declaration is widened to `u8 *`;
    the addressing mode and the generated code are unchanged.
    """
    names = set(re.findall(r"\bvoid \*(\w+)", text))
    for name in names:
        if re.search(rf"\b{name}\s*(?:\+=|-=|\+|\-|\[)", text):
            text = re.sub(rf"\bvoid \*(\s*\*?\s*){re.escape(name)}\b",
                          rf"u8 *\1{name}", text)

    # m2c emits `&sym + byte_offset` for unknown structs. If the declaration is
    # a 4-byte scalar the compiler scales the offset by 4 and the instruction
    # differs (retail `addi r3,r6,0x2c`, compiled `addi r3,r6,0xb0`). Cast the
    # base to a byte pointer so the offset stays a byte offset.
    for sym in set(re.findall(r"&(\w+)\s*\+", text)):
        info = symbol_table(module).get(sym)
        if info is None or info[2] == "function":
            continue
        text = re.sub(rf"&{re.escape(sym)}\s*\+", f"(u8 *)&{sym} +", text)

    # Retarget extern declarations to the section the shipped symbol lives in.
    # CodeWarrior picks SDA21 addressing from the *declaration*: a scalar it
    # believes is <=8 bytes is addressed through r13/r2, and the linker then
    # rejects it when the real symbol sits in .data/.bss ("Small data
    # relocation (109)"). `__declspec(section ...)` pins the addressing without
    # changing the C type.
    table = symbol_table(module)
    # A C++ body spells the same declaration `extern "C" f32 lbl_x;`, which the
    # plain `extern <type> <name>;` pattern did not see: every `.cp` candidate kept
    # its .sdata2 floats non-const, so the scheduler could not hoist the load over
    # the intervening stores and the unit stayed one displaced `lfs` short of exact
    # (main:auto_fn_800921F4_text closed on exactly that). The linkage prefix is
    # carried through the rewrite so the symbol still has C linkage.
    EXTERN_DECL = re.compile(
        r'extern\s+((?:"C"|"C\+\+")\s+)?([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*;')
    for m in list(EXTERN_DECL.finditer(text)):
        linkage, typ, name = m.group(1) or "", m.group(2), m.group(3)
        info = table.get(name)
        if info is None:
            continue
        section, size, kind = info
        if kind == "function" or name.startswith("fn_"):
            text = text.replace(m.group(0), f'extern {linkage}void {name}();')
            continue
        if section in SMALL_DATA:
            if section == "sdata2" and "const" not in text[max(0, m.start()-24):m.start()]:
                # .sdata2 is read-only constant data; marking it const lets the
                # scheduler hoist the load the way the retail code does.
                text = text.replace(m.group(0), f'extern {linkage}const {typ} {name};')
            continue
        text = text.replace(
            m.group(0),
            f'__declspec(section ".data") extern {linkage}{typ} {name};',
        )
    return text


ERROR_RE = re.compile(r"#\s+(\d+):\s(.*)")
CONV_RE = re.compile(r"illegal implicit conversion from '[^']*' to '([^']*)'")


#: m2c leaves a stack slot as a FILE-SCOPE extern when its frame model gives up:
#: `extern M2C_UNK arg_sp0;`, `extern u8 var_sp1C[8];`.  `cand_store.frame_destroyed`
#: refuses to publish such a body (correctly - it would install a slot nobody owns), so
#: every unit whose lift produced one ended with NO body at all: 6 of the 50 lowest-scoring
#: open units in wave low50_proof were refused this way, and their score stayed at 0.
#: The slot is a local of the function that uses it, so declare it there instead of
#: refusing. This is a move, not an invention: same name, same type, same size.
_FRAME_GLOBAL = re.compile(
    r"(?m)^[ \t]*extern[ \t]+(?P<type>[A-Za-z_][\w \t\*]*?)[ \t]+"
    r"(?P<name>(?:arg|var)_sp[0-9A-Fa-f]+)[ \t]*(?P<size>\[[^\]]*\])?[ \t]*;[ \t]*$")


def localise_frame_globals(text: str) -> tuple[str, list[str]]:
    """Move each frame-slot extern into the function that uses it. Returns (text, moved)."""
    moved: list[str] = []
    for m in list(_FRAME_GLOBAL.finditer(text or "")):
        name = m.group("name")
        decl = f"{m.group('type').strip()} {name}{m.group('size') or ''};"
        out = text[:m.start()] + text[m.end():]
        inserted = False
        for fm in list(re.finditer(r"(?m)^([A-Za-z_][\w \t\*]*\b([A-Za-z_]\w*)\s*\([^;{]*\)\s*\{)\s*$",
                                   out)):
            body_start = fm.end()
            nxt = re.search(r"(?m)^\}", out[body_start:])
            body = out[body_start:body_start + (nxt.start() if nxt else len(out))]
            if not re.search(rf"\b{re.escape(name)}\b", body):
                continue
            out = out[:body_start] + "\n    " + decl + out[body_start:]
            inserted = True
        if inserted:
            text = out
            moved.append(decl)
    return text, moved


def _scratch_path(out: Path | str, tag: str, suffix: str) -> Path:
    """A scratch companion for a lift, kept OUT of the source tree.

    `lift()` defaults `out` to src/GF7E01/<unit>.c, and every probe in this module used to be
    a SIBLING of it: `str(out) + ".probe.o"`, `out.with_suffix(".autofix.c")`,
    `<out>.ctxdata.c`, `<out>.liftypes.c`. That wrote four build artefacts into src/ for one
    unit (auto_fn_8005AE7C_text: .o, .c.probe.o, .autofix.c, .autofix.o), and defect check
    d153 caught the .autofix.c as an ORPHANED SOURCE - a file in src/ whose stem is not a
    unit. Scratch belongs under WORK, where no source scan and no unit table can see it. The
    parent name is kept in the path so two modules' same-named units cannot collide.
    """
    out = Path(out)
    try:
        where = out.resolve().relative_to(ROOT).parent.as_posix().replace("/", "_")
    except (ValueError, OSError):
        where = out.parent.name or "flat"
    d = WORK / "scratch" / where
    d.mkdir(parents=True, exist_ok=True)
    clean = out.stem.replace(".", "_")
    return d / f"{clean}.{tag}{suffix}" if suffix else d / f"{clean}.{tag}"


def autofix_compile(text: str, compiler: str = "GC/2.6",
                    extra: list[str] | None = None, rounds: int = 24,
                    work: Path | str | None = None) -> str:
    """Patch compiler-reported implicit conversions with explicit casts.

    m2c types expressions from usage, so its output often assigns one pointer
    type to another. CodeWarrior reports the target type and the source line;
    inserting the cast it asks for is semantics-preserving and turns a compile
    failure into a scoreable candidate.

    `work` names the scratch source. The default is shared, which is only safe
    for one caller at a time: two parallel lanes overwriting the same
    `_autofix.c` hand each other's text back and "does not compile" is reported
    for a source that compiles on its own. Callers that run in a pool pass a
    per-unit path.
    """
    stem = Path(work) if work is not None else WORK / "_autofix"
    src = stem.with_suffix(".c")
    obj = stem.with_suffix(".o")
    src.parent.mkdir(parents=True, exist_ok=True)
    current = text
    for _ in range(rounds):
        src.write_text(current)
        ok, log = build(src, obj, compiler, extra)
        if ok:
            return current
        lines = log.splitlines()
        target = None
        lineno = None
        for i, line in enumerate(lines):
            m = ERROR_RE.match(line.replace("\t", " "))
            if m and i + 2 < len(lines) and "Error:" in lines[i + 1]:
                message = " ".join(l.lstrip("# ").strip()
                                   for l in lines[i + 2:i + 6])
                conv = CONV_RE.search(message)
                if conv:
                    lineno = int(m.group(1))
                    target = conv.group(1)
                    break
        if target is None or lineno is None:
            # Non-conversion diagnostics: relax prototypes / declare unknown
            # identifiers so the unit becomes scoreable. The link gate still
            # decides whether the result is faithful.
            joined = " ".join(l.lstrip("# ").strip() for l in lines)
            # `*arg2 = 0;` reported as "pointer/array required" is m2c dereferencing a
            # value parameter: the shipped function really takes a pointer there, so
            # the parameter's type is what is wrong. Retyping the parameter is the
            # smallest faithful edit (the ABI slot and the code are identical) and it
            # turns an unscoreable lift into a measured one.
            if "type mismatch" in joined and "int *" in joined:
                _patched = False
                # A local that m2c typed as a POINTER (it is dereferenced somewhere) is compared
                # with an integer: `sp38 < (u32) lbl_x`. retail compares addresses as integers, so
                # cast the pointer operand in the comparison. Only the identifier that sits
                # directly before the comparison operator is wrapped - a deref (`*sp38`) must stay
                # a deref.
                src4 = current.splitlines()
                for i, line in enumerate(lines):
                    m = ERROR_RE.match(line.replace("\t", " "))
                    if not (m and i + 2 < len(lines) and "Error:" in lines[i + 1]):
                        continue
                    msg = " ".join(l.lstrip("# ").strip() for l in lines[i + 2:i + 6])
                    if "type mismatch" not in msg:
                        continue
                    at = int(m.group(1)) - 1
                    if not (0 <= at < len(src4)):
                        continue
                    cm = re.match(r"^(\s*)(\w+)(\s*(?:<=|>=|==|!=|<|>)\s*.*)$", src4[at])
                    if not cm:
                        continue
                    src4[at] = f"{cm.group(1)}((u32) {cm.group(2)}){cm.group(3)}"
                    current = "\n".join(src4) + "\n"
                    _patched = True
                    break
                if _patched:
                    continue
            if "pointer/array required" in joined:
                # DEFECT (the 45-unit no-compiling-body class): m2c prints a raw
                # `*(<integer expression>)` for an address it computed arithmetically, and
                # mwcc refuses with "pointer/array required". The parameter-retyping path
                # below cannot help - there is no pointer name to retype - so cast the
                # dereferenced expression to the LHS variable's own type. That is
                # semantics-preserving (the address arithmetic is unchanged) and it turns an
                # unscoreable lift into a measured one; the score decides whether the body is
                # faithful.
                src3 = current.splitlines()
                deref = None
                _patched = False
                for i, line in enumerate(lines):
                    m = ERROR_RE.match(line.replace("\t", " "))
                    if not (m and i + 2 < len(lines) and "Error:" in lines[i + 1]):
                        continue
                    msg = " ".join(l.lstrip("# ").strip() for l in lines[i + 2:i + 6])
                    if "pointer/array required" not in msg:
                        continue
                    at = int(m.group(1)) - 1
                    if not (0 <= at < len(src3)):
                        continue
                    line2 = src3[at]
                    dm = re.match(r"^(\s*)(\w+)\s*=\s*\*\((.*)\)\s*;\s*$", line2)
                    if not dm:
                        continue
                    lhs = dm.group(2)
                    ty = "s32"
                    for j in range(at):
                        mm = re.match(rf"^\s*(u8|u16|u32|s8|s16|s32|f32|f64|char|int|short|long)"
                                      rf"\s+{re.escape(lhs)}\s*;", src3[j])
                        if mm:
                            ty = mm.group(1)
                            break
                    src3[at] = f"{dm.group(1)}{lhs} = *({ty} *)({dm.group(3)});"
                    current = "\n".join(src3) + "\n"
                    _patched = True
                    break
                if _patched:
                    continue
                for i, line in enumerate(lines):
                    m = ERROR_RE.match(line.replace("\t", " "))
                    if m and i + 2 < len(lines) and "Error:" in lines[i + 1]:
                        msg = " ".join(l.lstrip("# ").strip() for l in lines[i + 2:i + 6])
                        if "pointer/array required" in msg:
                            at = int(m.group(1)) - 1
                            src2 = current.splitlines()
                            if 0 <= at < len(src2):
                                names = re.findall(r"\*\s*(\w+)", src2[at])
                                deref = names
                            break
                if deref:
                    src2 = current.splitlines()
                    head = next((i for i, l in enumerate(src2)
                                 if re.match(r"^[\w\s\*]+\w+\s*\([^;]*\)\s*\{\s*$", l)),
                                None)
                    if head is not None:
                        sig = src2[head]
                        for name in deref:
                            before = sig
                            sig = re.sub(rf"(\b(?:u8|u16|u32|s8|s16|s32|f32|f64|char|int)\b"
                                         rf"(?:\s*\*)*)\s*\b{name}\b", rf"\1 *{name}", sig, count=1)
                            if sig == before:
                                # A body local, not a parameter: retype its declaration.
                                for j in range(head + 1, min(head + 40, len(src2))):
                                    decl = re.match(rf"^(\s+)([A-Za-z_][\w ]*?)\s+{name}\s*;",
                                                    src2[j])
                                    if decl:
                                        src2[j] = f"{decl.group(1)}{decl.group(2)} *{name};"
                                        break
                        src2[head] = sig
                        current = "\n".join(src2) + "\n"
                    continue
            m_call = re.search(r"function call '(\w+)\([^)]*\)' does not match", joined)
            m_nonfn = re.search(r"call of non-function", joined)
            m_ident = re.search(r"undefined identifier '(\w+)'", joined)
            if m_call:
                name = m_call.group(1)
                # m2c emits bare prototypes (`s32 fn_x(s32, f32);`) or extern
                # ones. Drop the parameter list so the call site compiles; the
                # link gate decides whether the codegen is faithful.
                current = re.sub(
                    rf"(?m)^((?:extern\s+)?[A-Za-z_][\w \*]*?\b){name}\s*\([^)]*\)\s*;",
                    rf"\1{name}();", current)
                continue
            if m_ident:
                name = m_ident.group(1)
                decl = None
                if name.startswith("fn_"):
                    decl = f"extern u32 {name}();"
                elif name.startswith("sp") or not re.search(
                        rf"\b{name}\b\s*[;=]", current):
                    # m2c's stack pseudo-variables; declaring them makes the
                    # unit scoreable even if the frame model is imperfect.
                    decl = f"extern u32 {name};"
                if decl:
                    # Insert after the include block: a declaration before the
                    # include has no typedefs in scope and is a syntax error.
                    lines2 = current.splitlines()
                    pos = 0
                    for idx, line in enumerate(lines2):
                        if line.startswith("#include"):
                            pos = idx + 1
                    lines2.insert(pos, decl)
                    current = "\n".join(lines2) + "\n"
                continue
            if m_nonfn:
                # Declare every data symbol that is used as a callee as a
                # function returning void with unspecified arguments.
                for m in list(re.finditer(r"extern\s+([\w \*]+)\b(\w+)\s*;", current)):
                    typ, name = m.group(1).strip(), m.group(2)
                    if re.search(rf"\b{name}\s*\(", current):
                        current = current.replace(m.group(0), f"extern void {name}();")
                continue
            return current
        src_lines = current.splitlines()
        if lineno - 1 >= len(src_lines):
            return current
        line = src_lines[lineno - 1]
        if "=" in line and not line.strip().startswith(("if", "for", "while")):
            lhs, rhs = line.split("=", 1)
            indent = line[:len(line) - len(line.lstrip())]
            src_lines[lineno - 1] = f"{lhs}= ({target})({rhs.strip().rstrip(';')});"
        else:
            return current
        current = "\n".join(src_lines) + "\n"
    return current


def restrict_source(text: str) -> str:
    """Mark every pointer parameter `__restrict`.

    MWCC's alias analysis hoists or sinks loads depending on whether a pointer
    may alias another object. The retail code was written against non-aliasing
    buffers; adding the qualifier reproduces its load placement. This is only
    used as a fallback variant: the unqualified source is always tried first.
    """
    return re.sub(r"void \*(\w+)", r"void *__restrict \1", text)


def normalize_dtk_sym_labels(asm_text: str) -> str:
    """Rewrite dtk's `.sym NAME, global` branch targets to plain `NAME:` labels.

    m2c parses a colon label as a code label but `.sym` as a global symbol reference, so
    a branch to a `.sym`-declared in-.text target fails with "Cannot find branch target".
    dtk spells every size-0 in-.text label this way; the rewrite changes only the directive
    line, so addresses and instruction stream are untouched.
    """
    out_lines: list[str] = []
    for line in asm_text.splitlines():
        m = re.match(r"^\s*\.sym\s+([A-Za-z0-9_.$]+)\s*,\s*(?:global|local)\s*$", line)
        if m:
            out_lines.append(f"{m.group(1)}:")
        else:
            out_lines.append(line)
    return "\n".join(out_lines) + "\n"


def _m2c_cmd(asm_path: Path, ctx: Path, extra: list[str] | None = None) -> list[str]:
    """The m2c argv for one reconstruction, with the context and target appended."""
    cmd = [sys.executable, "-m", "m2c", "-t", "ppc-mwcc", "--valid-syntax"]
    cmd += list(extra or [])
    if ctx.is_file():
        cmd += ["--context", str(ctx)]
    cmd.append(str(asm_path))
    return cmd


def _lift_stub(unit: str, asm_text: str, reason: str) -> str:
    """A compilable placeholder that records the raw disassembly when m2c fails.

    The body defines the unit's symbol (so the factory can build/score it at ~0%
    instead of dropping it) and carries the retail listing as a comment, so the
    next lane starts from the listing instead of a silent empty file.
    """
    symbol = unit
    m = re.search(r"^\.fn\s+([A-Za-z0-9_.$]+)", asm_text, flags=re.M)
    if m:
        symbol = m.group(1)
    lines = ['#include "types.h"', "",
             f"/* m2c lift failed: {reason}.", " * Raw disassembly follows for hand-authoring. */",
             "/*"]
    for line in asm_text.splitlines():
        lines.append(" * " + line.replace("*/", "*\\/"))
    lines += [" */", f"M2C_UNK {symbol}(void) {{", "    return 0;", "}", ""]
    return "\n".join(lines)


def lift(module: str, unit: str, out: Path | str | None = None,
         switches: bool | None = None, frame: bool = True,
         m2c_args: list[str] | None = None) -> Path:
    """m2c -> a compilable per-unit body, with the measured defaults applied.

    `switches=None` (the default) decides from the retail object: when it has
    no `bctr`/`bcctr`/`mtctr`, any switch m2c detects was invented from an
    if-tree and `--no-switches` is passed.  Measured on m8:fn_11_13240 m2c
    invented a 19-case jump table for a straight if/else-if chain; the re-lift
    reproduces retail's compare order exactly.  A unit that *does* dispatch
    through the CTR keeps m2c's detection (main:tu_c15 went 11.48 -> 2.57 when
    it was forced off).  `switches=True`/`False` forces either behaviour;
    `M2C_SWITCHES=1` restores the old default.

    `frame=True` (the default) applies the declaration repairs and rewrites a
    dynamically-aligned m2c `sp<offset>` frame into one local array whose base
    and size are calibrated against retail (see lift_frame.py).
    `LIFT_NO_FRAME=1` restores the old body.

    `m2c_args` appends m2c reconstruction flags (`--gotos-only`, `--passes N`,
    `--void`, `--no-andor`, ...).  m2c's structured reconstruction is one guess
    among several and the wrong guess cannot be repaired by any text edit, so
    `lift_matrix` uses this to enumerate structurally different bodies from the
    SAME retail object.  The defaults are unchanged when it is omitted.
    """

    # A multi-function TRANSLATION UNIT cannot be lifted as one body: m2c reconstructs a single
    # function, so `tu_*`/`auto_tu_*` units produce a body that can never compile and the factory
    # spends a lift per pass rediscovering that. Say so in the stub instead - these units need the
    # TU path (tools/tu_join.py / tools/tu_batch.py), not a single-body lift.
    if unit.startswith(("tu_", "auto_tu_")):
        if out is None:
            out = WORK / f"{module}__{unit}.c"
        out = Path(out)
        out.parent.mkdir(parents=True, exist_ok=True)
        asm_path = unit_paths(module, unit)["asm"]
        asm_text = asm_path.read_text(errors="replace") if asm_path.is_file() else ""
        out.write_text(_lift_stub(unit, asm_text,
                                  "multi-function translation unit: a single-body lift cannot "
                                  "represent it (needs the TU path)"))
        return out
    paths = unit_paths(module, unit)
    if not paths["asm"].is_file():
        sys.exit(f"missing asm {paths['asm']}")
    out = Path(out) if out is not None else paths["src"]
    out.parent.mkdir(parents=True, exist_ok=True)
    raw = paths["asm"].read_text(errors="replace")
    asm_text = normalize_dtk_sym_labels(raw)
    augmented = augment_with_jump_tables(asm_text, module)
    if augmented != raw:
        tmp = WORK / f"{module}__{unit}.lift.s"
        tmp.parent.mkdir(parents=True, exist_ok=True)
        tmp.write_text(augmented)
        asm_path = tmp
    else:
        asm_path = paths["asm"]
    if switches is None:
        # A computed branch in retail is the only evidence a switch is real.
        switches = bool(re.search(r"\b(?:bctr|bcctr|mtctr)\b", asm_text))
    ctx = ROOT / "build" / "GF7E01" / "ctx.h"
    # OPT-IN, not default: `ctx.h` declares callee prototypes only and NO data symbol, so m2c
    # types every unknown address as `int *` and prints expressions MWCC rejects ("pointer/array
    # required", "type mismatch 'int *' and 'unsigned int'"). `tools/ctx_data.py --merge` writes a
    # context that also declares each data symbol with the type its SIZE in the split implies.
    # It is behind an environment variable so no lane's measurement changes under it until the
    # body difference has been measured (45 open units are blocked on exactly this).
    if os.environ.get("SFA_CTX_MERGED") == "1":
        _merged = ROOT / "build" / "GF7E01" / "ctx_merged.h"
        if _merged.is_file():
            ctx = _merged
    extra: list[str] = []
    if not switches and not os.environ.get("M2C_SWITCHES"):
        extra.append("--no-switches")
    if m2c_args:
        # Caller-chosen reconstruction.  Duplicates of --no-switches are harmless
        # (argparse keeps the last value), and the flag order is the caller's.
        extra += [str(a) for a in m2c_args]

    text, timed_out = _run_m2c(_m2c_cmd(asm_path, ctx, extra))
    if not m2c_args and (timed_out or "Decompilation failure" in text
                         or not text.strip()):
        # A goto-based body is uglier but compiles from the same machine code and
        # often succeeds where m2c's structured reconstruction gives up.  Only the
        # default path falls back: a caller that named its flags wants that cell.
        alt, alt_timeout = _run_m2c(_m2c_cmd(asm_path, ctx, ["--gotos-only"]))
        if not alt_timeout and alt.strip() and "Decompilation failure" not in alt:
            text = alt
            timed_out = False  # the fallback rescued the unit
        else:
            timed_out = timed_out or alt_timeout

    if timed_out or "Decompilation failure" in text or not text.strip():
        # Never a silent dead end: record the raw disassembly and a compilable stub
        # so the factory has SOMETHING to measure and the next lane has the listing.
        if timed_out:
            reason = f"m2c timed out after {M2C_TIMEOUT}s"
        else:
            # A unit m2c cannot lift is a finding; keep the traceback visible.
            reason = "m2c produced no body"
            print(text[:2000], file=sys.stderr)
        print(f"{module}:{unit}: {reason}", file=sys.stderr)
        out.write_text(_lift_stub(unit, asm_text, reason))
        return out
    text = sanitize_source(text, module)
    text = strip_m2c_error_args(text)
    text = plain_f32_cast(text)
    if frame and not os.environ.get("LIFT_NO_FRAME"):
        text = apply_lift_frame(module, unit, text, asm_text, out)
    if "#include" not in text:
        text = '#include "types.h"\n\n' + text
    # The body must carry the DATA declarations it uses: m2c types them from its context but
    # never prints them, and without the declaration the compile fails on an undefined
    # identifier (45 open units are blocked in exactly this family).
    try:
        _decls = data_declarations_for(text)
        if _DATA_TEXT[0]:
            text = _DATA_TEXT[0]
        if _decls:
            _lines = text.splitlines()
            _pos = 0
            for _i, _ln in enumerate(_lines):
                if _ln.startswith("#include"):
                    _pos = _i + 1
            _lines[_pos:_pos] = _decls.splitlines()
            text = "\n".join(_lines) + "\n"
    except Exception:  # noqa: BLE001 - declarations are a repair, never a gate
        pass
    # DEFECT #1078: relift_unit() runs autofix_compile on its own output, lift() did not - so a
    # re-lifted body could reference a fake `sp` or an implicit pointer conversion that mwcc
    # rejects, and the lane got `built:false` and no score. A body handed to a caller is a body
    # that compiles: run the same repair pass relift_unit does, and say when it still fails.
    try:
        text = autofix_compile(text, "GC/2.6", work=_scratch_path(out, "autofix", ""))
    except Exception as exc:  # noqa: BLE001 - a repair pass must never lose the body
        print(f"{module}:{unit}: autofix_compile failed ({type(exc).__name__}: {exc}); "
              f"the body may not compile", file=sys.stderr)
    # SECOND ATTEMPT, only for a body that does not compile: retry m2c with the DATA-typed
    # context (tools/ctx_data.py --merge). The plain context declares no data symbol at all, so
    # m2c types every unknown address as `int *`; the merged one types each symbol by its size in
    # the split. Measured: this is a multi-round repair, so the retry alone does not guarantee a
    # compiling body - but it moves the failure class forward, and it costs nothing for the ~1,300
    # units whose plain lift already compiles (checked before the retry, not after).
    text, _moved = localise_frame_globals(text)
    if _moved:
        print(f"{module}:{unit}: frame slots declared as file-scope externs moved into "
              f"their function(s): {', '.join(m if isinstance(m, str) else m for m in _moved)}",
              file=sys.stderr)
    out.write_text(text)
    _merged_ctx = ROOT / "build" / "GF7E01" / "ctx_merged.h"
    if ((unit, module) not in _MERGED_RETRY and _merged_ctx.is_file()
            and os.environ.get("SFA_CTX_MERGED") != "1"):
        try:
            ok_now, _log = build(out, _scratch_path(out, "probe", ".o"), "GC/2.6", ["-O4,p"])
        except Exception:  # noqa: BLE001 - a probe build must never lose the body
            ok_now = True
        if not ok_now:
            _MERGED_RETRY.add((unit, module))
            _prev = os.environ.get("SFA_CTX_MERGED")
            os.environ["SFA_CTX_MERGED"] = "1"
            try:
                # Write the retry BESIDE the first body: if it does not compile, the caller must
                # keep the body it already had, not the second attempt.
                _alt_path = _scratch_path(out, "ctxdata", out.suffix or ".c")
                alt = lift(module, unit, _alt_path, switches, frame, m2c_args)
                if alt.is_file():
                    _alt_ok, _ = build(alt, _scratch_path(out, "altprobe", ".o"), "GC/2.6", ["-O4,p"])
                    if _alt_ok:
                        out.write_text(alt.read_text(errors="replace"))
                        return out
            except Exception:  # noqa: BLE001 - the first body stands
                pass
            finally:
                if _prev is None:
                    os.environ.pop("SFA_CTX_MERGED", None)
                else:
                    os.environ["SFA_CTX_MERGED"] = _prev
            text = out.read_text(errors="replace")
    # THIRD PASS, and the one that actually converges: repair the body against ONE type model
    # (tools/w_liftypes.py). autofix_compile above patches one diagnostic per round because the
    # build is pinned at `-maxerrors 1`; a body in this class has 20-60, so the round budget
    # runs out with a different symptom every time. The type pass compiles with a raised error
    # ceiling and applies EVERY diagnostic of a round to the same declaration/typing model, so
    # it either reaches a compiling body or reports the residue it could not repair.
    # Only replaces a body that does not compile: units that already build keep their exact
    # text, so no existing measurement moves.
    try:
        ok_final, _ = build(out, _scratch_path(out, "probefinal", ".o"), "GC/2.6", ["-O4,p"])
    except Exception:  # noqa: BLE001
        ok_final = True
    if not ok_final:
        try:
            import w_liftypes as WL  # noqa: PLC0415
            fixed, _stats = WL.repair(
                text, WORK / f"liftypes_{module}_{unit}", "GC/2.6",
                with_module_flags(module, ["-O4,p"]))
            if fixed and fixed != text:
                _probe = _scratch_path(out, "liftypes", out.suffix or ".c")
                _probe.write_text(fixed)
                _ok2, _ = build(_probe, _scratch_path(out, "liftypesprobe", ".o"), "GC/2.6", ["-O4,p"])
                if _ok2:
                    out.write_text(fixed)
                    return out
        except Exception as exc:  # noqa: BLE001 - a repair pass must never lose the body
            print(f"{module}:{unit}: w_liftypes failed ({type(exc).__name__}: {exc})",
                  file=sys.stderr)
    return out


_DATA_DECL_CACHE: dict[str, str] = {}
_DATA_TEXT: list[str] = [""]
_MERGED_RETRY: set[tuple[str, str]] = set()


def _split_data_types() -> dict[str, str]:
    """name -> C type for every data symbol in the split objects (cached per process)."""
    if _DATA_DECL_CACHE:
        return _DATA_DECL_CACHE
    try:
        sys.path.insert(0, str(ROOT / "tools"))
        import ctx_data as CD  # noqa: PLC0415
        for name, size in CD.symbols().items():
            _DATA_DECL_CACHE[name] = CD.declaration(name, size)
    except Exception:  # noqa: BLE001 - a missing census is not a lift failure
        pass
    return _DATA_DECL_CACHE


def data_declarations_for(text: str) -> str:
    """Declarations for the DATA symbols this body names, typed from their size.

    m2c knows a symbol's TYPE from its context but does not emit the declaration, so a body that
    names `lbl_8_data_1334` compiled only if some later pass declared it - and `autofix_compile`
    declared it `extern u32` one identifier per round, aborting at 20 errors. The type comes from
    the split symbol's size instead: 1/2/4/8 bytes is u8/u16/u32/f64, larger is an array of the
    element size that divides it.
    """
    types = _split_data_types()
    if not types:
        return ""
    named = {m.group(0) for m in re.finditer(r"\b(?:lbl|jumptable)_\w+", text)}
    # m2c writes its OWN declarations for the symbols it knows as pointers: `extern M2C_UNK
    # *lbl_x;` (M2C_UNK is s32, so that is `s32 *`). Skipping those symbols because "the body
    # already declares it" is what kept the type mismatch alive: the declaration that survived was
    # m2c's pointer, not the size-derived scalar. A POINTER-shaped declaration for a symbol whose
    # storage is 1/2/4/8 bytes is replaced here (array form when the body indexes it).
    _ptr_decl = re.compile(r"^(?P<ind>\s*)extern\s+[A-Za-z_][\w ]*?\s*\*\s*"
                           r"(?P<name>(?:lbl|jumptable)_\w+)\s*;", re.MULTILINE)
    replacements: dict[str, str] = {}

    def _replace(m):
        n = m.group("name")
        base = types.get(n)
        if not base:
            return m.group(0)
        if re.search(rf"\b{re.escape(n)}\s*\[", text):
            ty = base.split()[1]
            replacements[n] = f"extern {ty} {n}[];"
        else:
            replacements[n] = base
        return m.group("ind") + replacements[n]

    text = _ptr_decl.sub(_replace, text)
    have = set(re.findall(r"\b(?:lbl|jumptable)_\w+", "\n".join(
        ln for ln in text.splitlines() if ln.strip().startswith(("extern", "__declspec")))))
    # Declare by USE where the use disagrees with the size's default shape: a body that INDEXES a
    # symbol (`lbl_x[i]`) needs an array declaration (an incomplete array is enough for indexing),
    # while a symbol only ever taken by address stays a scalar. Size alone cannot tell those apart
    # and the mismatch is one of the two ways a lifted body fails "pointer/array required".
    lines = []
    for n in sorted(named - have):
        base = types.get(n)
        if not base:
            continue
        indexed = re.search(rf"\b{re.escape(n)}\s*\[", text) is not None
        if indexed and "[" not in base:
            ty = base.split()[1]
            lines.append(f"extern {ty} {n}[];")
        else:
            lines.append(base)
    _DATA_TEXT[0] = text
    return ("\n".join(lines) + "\n") if lines else ""


def plain_f32_cast(text: str) -> str:
    """Rewrite m2c's union+magic int-to-float idiom as the plain cast retail was written with.

    m2c lifts every signed-int-to-float conversion as an explicit union plus the
    0x4330000000000000 magic, and MWCC compiles THAT to `fsub` followed by `frsp` where retail
    has a single `fsubs`. 57 lifted bodies in scratch/work still carried it, and ZERO of the
    5,900 installed bodies in src/ spell it that way - every one that compiles as retail uses
    `x = (f32) i;`. Applying it at lift time means no body is measured against a spelling the
    original source never had (main:auto_fn_800ECC2C_text: 93.31 -> 94.14 folded, the loop
    then matching retail instruction for instruction).
    """
    import re as _re  # noqa: PLC0415
    if "0x4330000000000000ULL" not in text:
        return text
    pair = _re.compile(
        r"[ \t]*[A-Za-z_]\w*\.u[ \t]*=[ \t]*0x4330000000000000ULL[ \t]*\|[ \t]*"
        r"\(u64\)[ \t]*\([ \t]*\([ \t]*u32[ \t]*\)[ \t]*(?P<v>[A-Za-z_]\w*)[ \t]*"
        r"\^[ \t]*0x80000000U[ \t]*\)[ \t]*;\s*\n"
        r"[ \t]*(?P<dst>[A-Za-z_]\w*)[ \t]*=[ \t]*\([ \t]*f32[ \t]*\)[ \t]*\([ \t]*"
        r"(?P<cvt>[A-Za-z_]\w*)\.d[ \t]*-[ \t]*(?:[A-Za-z_]\w*|[0-9.]+)[ \t]*\)[ \t]*;")

    def _fix(match) -> str:
        return f"    {match.group('dst')} = (f32) {match.group('v')};"

    return pair.sub(_fix, text)


def strip_m2c_error_args(text: str) -> str:
    """Remove m2c's invented call arguments (`M2C_ERROR(/* Read from unset register $rN */)`).

    The macro is `(0)`, so an invented argument is not inert: it materialises a `li rN,0` that
    retail never executes, and it also inflates the call's arity so a later `li` for a real
    argument lands in the wrong register. 3,567 such sites are censused in `phantom_arg`;
    until now the only repair was `tools/phantom_args.py --fix` run by hand, and one of these
    was the whole one-word deficit on auto_fn_80026CA0_text (the dropped argument was the
    callee's 5th, an f32). This is the same rule applied at LIFT time, so the body never
    carries one.
    """
    import re as _re  # noqa: PLC0415
    if "M2C_ERROR" not in text:
        return text

    def _fix(match) -> str:
        head, args, tail = match.group(1), match.group(2), match.group(3)
        depth, cur, parts = 0, [], []
        for ch in args:
            if ch in "([{":
                depth += 1
            elif ch in ")]}":
                depth -= 1
            elif ch == "," and depth == 0:
                parts.append("".join(cur))
                cur = []
                continue
            cur.append(ch)
        parts.append("".join(cur))
        kept = [p for p in parts if "M2C_ERROR" not in p]
        if len(kept) == len(parts):
            return match.group(0)
        if not kept:
            return match.group(0)
        return head + ",".join(kept) + tail

    return _re.sub(r"([A-Za-z_]\w*\s*\()([^()]*(?:\([^()]*\)[^()]*)*)(\))",
                   _fix, text)


def apply_lift_frame(module: str, unit: str, text: str, asm_text: str,
                     out: Path, compiler: str = "GC/1.3") -> str:
    """The default post-lift repairs, with the frame constants measured.

    The declaration-side normalisations are unconditional (they are the
    mechanical difference between an m2c print-out and a compilable body);
    the frame rewrite only fires on the dynamic-alignment prologue
    (`subfic rD,rS,-N; stwux`), which is the shape that forces m2c's fake `sp`
    argument.
    """
    import lift_frame  # noqa: PLC0415
    base_text = lift_frame.normalize_void_compare(
        lift_frame.normalize_wide_compare(text, asm_text))
    total = lift_frame.detect_frame_total(asm_text)
    if not total:
        body, _ = lift_frame.strip_protos(base_text)
        if "#include" not in body:
            body = '#include "types.h"\n\n' + body
        return lift_frame.materialize_bitwise(body)
    size = max(0x10, total - 0x60)
    work = WORK / "frame" / f"{module}__{unit}"
    work.mkdir(parents=True, exist_ok=True)
    probe = work / "probe.c"
    obj = work / "probe.o"
    retail_offsets = lift_frame._retail_offsets(asm_text)
    shift = -0x20
    # Two passes: the first measures the array placement and the frame total
    # mwcc produced from the guessed size; the second bakes both in.
    for attempt in range(3):
        body, _ = lift_frame.strip_protos(
            lift_frame.frameify(base_text, asm_text, size, shift))
        if "#include" not in body:
            body = '#include "types.h"\n\n' + body
        body = lift_frame.materialize_bitwise(body)
        probe.write_text(body)
        # `-opt nocse` is the recipe these dynamic frames want: without it mwcc
        # CSEs the hoisted array address and saves an extra GPR (measured:
        # m8:fn_11_13240 stmw r27 + f30 against retail's four stw + f31).  The
        # save set decides the frame overhead, so calibrating under any other
        # recipe measures the wrong total.
        ok, _log = build(probe, obj, compiler,
                         with_module_flags(module, ["-O4,p", "-opt", "nocse"]))
        if not ok:
            # The calibrated body may still be the right source; only the
            # measurement failed. Fall back to the standard placement.
            if shift != -0x20 or size != max(0x10, total - 0x60):
                shift, size = -0x20, max(0x10, total - 0x60)
                continue
            return body
        text = body
        candidate_total = lift_frame.detect_frame_total(_objdump_text(obj))
        new_size = lift_frame.calibrate_size(total, candidate_total, size)
        new_shift = shift + lift_frame.calibrate_shift(
            lift_frame.access_offsets(_objdump_text(obj)), retail_offsets)
        if new_size == size and new_shift == shift:
            break
        size, shift = new_size, new_shift
    return text


def _objdump_text(obj: Path) -> str:
    return run([str(BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                "-j", ".text", str(obj)]).stdout


_TMP_TLS = threading.local()


def _thread_tmp(root: str) -> str:
    d = getattr(_TMP_TLS, "dir", None)
    if d is None:
        d = os.path.join(root, f"t{os.getpid()}_{threading.get_ident()}")
        os.makedirs(d, exist_ok=True)
        _TMP_TLS.dir = d
    return d


def effective_flags(cpath: Path, extra: list[str] | None = None) -> list[str]:
    """The exact flag list `build()` passes for this source and extra flags.

    Tools reported the CALLER's flag list as "effective", hiding the project defaults merged
    from CFLAGS (-O4,p among them) and the -lang / -Cpp_exceptions rewrite. A lane then could
    not say which optimiser actually produced a 100% measurement.
    """
    extra = list(extra or [])
    flags = list(CFLAGS)
    if cpath.suffix.lower() == ".c":
        flags += ["-lang=c"]
    if cpath.suffix.lower() in (".cp", ".cpp", ".cc"):
        i = flags.index("-Cpp_exceptions")
        flags[i + 1] = "on"
        flags += ["-lang=c++"]
    return flags + extra


def build(cpath: Path, obj: Path, mw_version: str = "GC/2.6",
          extra: list[str] | None = None, tail: int = 2000) -> tuple[bool, str]:
    exe = COMPILERS / mw_version / "mwcceppc.exe"
    if not exe.is_file():
        # Name what IS installed: `missing compiler .../GC/2.3/mwcceppc.exe` sent a lane
        # looking for a toolchain that does not exist, when the answer was "use 2.0/2.5/2.6"
        # (defect #100).
        family, _, want = mw_version.partition("/")
        have = sorted(p.parent.name for p in (COMPILERS / family).glob("*/mwcceppc.exe")
                      ) if (COMPILERS / family).is_dir() else []
        # Say when a family IS present but this template cannot drive it. The tree ships
        # ProDG (SN Systems GCC: ngccc.exe/cc1.exe/NgcAs.exe) and `installed ProDG: none`
        # told a lane a toolchain was absent while its directory sat there (lane141 #366).
        present_other = sorted(p.parent.name for p in COMPILERS.glob(f"{family}/*")
                               if p.is_dir() and any((p / e).is_file() for e in
                                                     ("ngccc.exe", "cc1.exe", "mwcceppc.exe")))
        if not have and present_other:
            return False, (f"no compiler {mw_version}: {family} is present "
                           f"({', '.join(present_other)}) but match.py drives only MWCC "
                           f"(mwcceppc.exe) - the template's flags and the -lang switch are "
                           f"Metrowerks-specific, so a {family} hypothesis cannot be tested here")
        return False, (f"no compiler {mw_version} (the .comment version of an object is retail's "
                       f"history, not an installed toolchain); installed {family}: "
                       f"{', '.join(have) or 'none'}")
    obj.parent.mkdir(parents=True, exist_ok=True)
    extra = check_flags(list(extra or []))
    flags = list(CFLAGS)
    # The project build passes -lang=c explicitly; matching it here means a unit
    # that scores cannot still fail later at the project compile step.
    if cpath.suffix.lower() == ".c":
        flags += ["-lang=c"]
    if cpath.suffix.lower() in (".cp", ".cpp", ".cc"):
        # The game's translation units are C++: the shipped objects carry extab
        # and extabindex, which only a C++ compile with exceptions emits.
        i = flags.index("-Cpp_exceptions")
        flags[i + 1] = "on"
        flags += ["-lang=c++"]
    cmd = [str(WIBO), str(exe), *flags, *extra, "-c", "-o", str(obj), str(cpath)]
    # Measurement compiles are the background load, and they were starving the link:
    # a whole-image mwldeppc that takes ~40 s on an idle machine ran 45 minutes while ten
    # agents pegged every core, and the wrapper then reported it as "wedged". Dropping the
    # priority of the measurement path makes builds win the CPU instead of racing them.
    if os.name == "posix" and shutil.which("nice"):
        cmd = ["nice", "-n", "10", *cmd]
    # wibo is not safe to run concurrently *with a shared temp directory*: two compile
    # processes intermittently fail with an empty diagnostic, or - worse - one writes the
    # other's object, which shows up as "does not compile" (or a wrong score) for a unit that
    # compiles byte-exactly on its own. The failure mode is temp-file name collision inside
    # wibo's GetTempFileNameA, so giving each worker its own TMPDIR removes it: 240 concurrent
    # builds across 12 workers and 4 compiler/flag recipes came out byte-identical to the same
    # builds run serially, where a shared TMPDIR corrupted 2 of 16.
    #
    # MWCC_TMP=<dir> opts into that mode (free parallelism); without it the invocation is
    # serialised, which stays the safe default for every other lane.
    par_root = os.environ.get("MWCC_TMP", "")
    if par_root:
        os.makedirs(par_root, exist_ok=True)
        proc = _run_tool(cmd, env=dict(os.environ, TMPDIR=_thread_tmp(par_root)))
    else:
        lock_path = TOOLS / ".wibo.lock"
        with open(lock_path, "a+") as lock:
            fcntl.flock(lock, fcntl.LOCK_EX)
            proc = _run_tool(cmd)
            fcntl.flock(lock, fcntl.LOCK_UN)
    log = proc.stdout + proc.stderr
    ok = proc.returncode == 0 and obj.is_file()
    # mwcc exits 0 on an unknown option; that is a broken build, not a match to measure.
    if "Unknown option" in log:
        ok = False
    # DEFECT #1094: wibo's mwcceppc can fail with an EMPTY log when the output path is long
    # (~82 chars) - and an empty log reads as "the body does not compile" with no cause, which
    # is exactly the silent failure this project forbids. Name the invocation instead.
    if not ok and not log.strip():
        log = (f"mwcceppc produced no diagnostics (rc={proc.returncode}) for "
               f"{obj.name}: the object was {'written' if obj.is_file() else 'not written'}. "
               f"Long output paths (~82 chars) are a known wibo/mwcceppc failure; retry with a "
               f"shorter path. command: {' '.join(cmd[:6])} ... -o {obj}")
    return ok, (log[-tail:] if tail > 0 else log)


def default_flags(module: str = "main") -> list[str]:
    """The flags a module's shipped objects were built with.

    Measured from the retail objects' own relocations: EVERY REL module has zero
    SDA21/EMB_SDA21 relocations across its objects (m4 476/476, m8 468, m9 297, …),
    while main has them in 2,395 of 5,155. So a REL unit scored under main's default
    addressing mode is compiled with the wrong memory model, and its relocation list
    cannot equal retail's however right the body is. `configure.py` already builds REL
    sources with `-sdata 0 -sdata2 0`; the scoring paths did not, so a whole body of
    REL measurement has been made under the wrong arm.
    """
    out: list[str] = []
    if module and module != "main":
        out += ["-sdata", "0", "-sdata2", "0"]
    # Measured from the split asm: 20-21 of mbg0/mbg1/mbg2's 104 files use the shared-save
    # prologue (`bl _savegpr_N`) and NONE use `stmw`/`lmw`, while main has 795 stmw files
    # and exactly one _savegpr. The mbg library was therefore built with the stmw idiom
    # switched off; scoring it with the default emits `stmw r27,12(r1)` where retail has
    # `addi r11,r1,...; bl _savegpr_27` and the body cannot match.
    if module in ("mbg0", "mbg1", "mbg2"):
        out += ["-use_lmw_stmw", "off"]
    return out


def with_module_flags(module: str, flags: list[str] | None) -> list[str]:
    """Append the module's build flags the caller did not choose.

    The two facts are independent and used to be coupled: the old version returned the
    caller's flags verbatim as soon as any of them started with `-sdata`, which also threw
    away `-use_lmw_stmw off`. `seq_probe`'s default is `-O4,p -sdata 0 -sdata2 0`, so every
    mbg0/1/2 measurement taken through it was compiled with `stmw` enabled while the shipped
    objects use `bl _savegpr_N`. One lane briefly "improved" `3890` from 95.98 to 96.15 that
    way - a phantom, gone under the real recipe.

    Kept in lockstep with `default_flags()`, which remains the description of what a module
    was built with; this only decides which of those facts the caller has already stated.
    """
    out = list(flags or [])
    chooses_model = any(f.startswith("-sdata") for f in out)
    chooses_stmw = any(f.startswith("-use_lmw-stmw") or f.startswith("-use_lmw_stmw")
                       for f in out)
    if module and module != "main" and not chooses_model:
        out += ["-sdata", "0", "-sdata2", "0"]
    if module in ("mbg0", "mbg1", "mbg2") and not chooses_stmw:
        out += ["-use_lmw_stmw", "off"]
    return out


def _exceptions_on(flags: list[str]) -> list[str]:
    """`flags` with `-Cpp_exceptions` forced on, replacing an existing off/on value.

    The old helper returned early when *any* `-Cpp_exceptions` appeared in the caller's
    flags, so a registered recipe that says `off` could never be retried. 1,035 units have
    `-Cpp_exceptions on` in `unit_flags.json` but the flag can also arrive as `off` (the
    build's own default, and one unit's full recipe), and in that case the candidate kept
    dropping its exception tables while the tool called the compile final.
    """
    out = list(flags)
    for i, token in enumerate(out):
        if token == "-Cpp_exceptions" and i + 1 < len(out):
            out[i + 1] = "on"
            return out
    return out + ["-Cpp_exceptions", "on"]


def build_like_install(cpath: Path, obj: Path, mw_version: str,
                       extra: list[str] | None, retail: Path) -> tuple[bool, str, list[str]]:
    """Compile the way `install_units.verify` does: retry with exceptions on.

    A unit whose retail object owns `.extab` but whose source was built without
    C++ exceptions scores 100% on `.text` while silently dropping the exception
    tables, which is a *section* difference, not a relocation one. Measurement
    tools that skip the retry report that as a relocation problem and the class
    they measure is an artefact of the tool: 74 units were recorded as
    "text-exact, relocations differ" purely because their candidates were built
    without `-Cpp_exceptions on`; re-measuring with this helper leaves one.

    Returns (ok, log, flags actually used).
    """
    extra = list(extra or [])
    ok, log = build(cpath, obj, mw_version, extra)
    if not ok:
        return ok, log, extra
    rb = section_bytes(retail)
    if not (rb.get("extab") or rb.get("extabindex")):
        return ok, log, extra
    cb = section_bytes(obj)
    if cb.get("extab") or cb.get("extabindex"):
        return ok, log, extra
    retry = _exceptions_on(extra)
    if retry == extra:
        return ok, log, extra
    ok2, log2 = build(cpath, obj, mw_version, retry)
    if ok2:
        return True, log2, retry
    return ok, log, extra


def dol_read(addr: int, n: int) -> bytes | None:
    """Read `n` retail bytes at an ABSOLUTE address from the DOL that ships in this tree.

    A split unit object has NOBITS sections with sh_addr 0, so a symbol's absolute address
    (0x80386B48) can never be resolved inside it; the linked image can.  Addresses in the
    DOL's BSS range are zero-filled, which IS the retail file content.
    """
    import struct  # noqa: PLC0415
    cand = [ROOT / "build" / "GF7E01" / "main.dol", ROOT / "orig" / "GF7E01" / "sys" / "main.dol"]
    path = next((c for c in cand if c.exists()), None)
    if path is None:
        return None
    d = path.read_bytes()
    hdr = d[:0x100]
    if len(hdr) < 0x100:
        return None
    offs = struct.unpack_from(">7I", hdr, 0x00) + struct.unpack_from(">11I", hdr, 0x1C)
    addrs = struct.unpack_from(">7I", hdr, 0x48) + struct.unpack_from(">11I", hdr, 0x64)
    sizes = struct.unpack_from(">7I", hdr, 0x90) + struct.unpack_from(">11I", hdr, 0xAC)
    for off, base, size in zip(offs, addrs, sizes):
        if size and base <= addr and addr + n <= base + size:
            start = off + (addr - base)
            return d[start:start + n]
    bss_addr, bss_size = struct.unpack_from(">2I", hdr, 0xD8)
    if bss_size and bss_addr <= addr and addr + n <= bss_addr + bss_size:
        return b"\0" * n
    return None


def section_addrs(obj: Path) -> dict[str, int]:
    """name -> sh_addr for every allocatable section, NOBITS included.

    `data_peek` needs it to turn an absolute symbol address (DOL `symbols.txt` entries are
    absolute) into a section-relative offset.  REL sections all have sh_addr 0, so the same
    subtraction is a no-op there.
    """
    out: dict[str, int] = {}
    hdr = run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(obj)])
    for line in hdr.stdout.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(\S*)", line)
        if not m:
            continue
        name, _typ, addr, _off, _size, flags = m.groups()
        if "A" in flags:
            out[name] = int(addr, 16)
    return out


def section_bytes(obj: Path) -> dict[str, bytes]:
    """name -> bytes for every allocatable section with file contents."""
    out: dict[str, bytes] = {}
    hdr = run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(obj)])
    for line in hdr.stdout.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(\S*)", line)
        if not m:
            continue
        name, typ, addr, off, size, flags = m.groups()
        if "A" not in flags:
            continue
        if typ == "NOBITS":
            out[name] = b""
            continue
        data = obj.read_bytes()[int(off, 16):int(off, 16) + int(size, 16)]
        out[name] = data
    return out


def section_map(obj: Path) -> dict[str, tuple[str, int, bytes]]:
    """name -> (type, size, contents) for every allocatable section, NOBITS included.

    `section_bytes` reports NOBITS sections as empty, so a `.bss` that is 4 bytes too large is
    invisible to it - and one such unit moved every symbol after it in the image and failed all 23
    hash targets at once. This is the comparison the gate actually makes.
    """
    out: dict[str, tuple[str, int, bytes]] = {}
    hdr = run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(obj)])
    raw = obj.read_bytes()
    for line in hdr.stdout.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(\S*)", line)
        if not m:
            continue
        name, typ, _addr, off, size, flags = m.groups()
        if "A" not in flags:
            continue
        size = int(size, 16)
        data = b"" if typ == "NOBITS" else raw[int(off, 16):int(off, 16) + size]
        out[name] = (typ, size, data)
    return out


def section_layout(obj: Path) -> dict[str, tuple[str, str, int, int, int]]:
    """name -> (type, flags, size, align, entsize) for every allocatable section.

    WHY THIS EXISTS
    ---------------
    `section_map` compares a section's contents and size, and that is not enough to make the
    link output unmovable: `.text` sh_addralign=8 where retail's split objects are all 4 makes
    the LINKER insert padding BEFORE the section, shifting the function and every address
    after it - 550,679 bytes of main.dol moved by one alignment field while every allocatable
    section was byte-equal (main:fn_8015DE64, whose recipe carried -func_align 8).  The same
    blindness hid a FUNC value/size pair 8 bytes off (main:auto_03_8001C51C_text) because the
    bytes and the sizes matched.  Type, flags, size, entsize and align together are the
    properties the linker actually reads.

    readelf -SW columns: Name Type Addr Off Size ES Flg Lk Inf Al.
    """
    out: dict[str, tuple[str, str, int, int, int]] = {}
    hdr = run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(obj)])
    pat = re.compile(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+(\S+)\s+"
                     r"([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s*$")
    for line in hdr.stdout.splitlines():
        m = pat.match(line)
        if not m:
            continue
        name, typ, _addr, _off, size, es, flags, _lk, _inf, align = m.groups()
        if "A" not in flags:
            continue
        out[name] = (typ, flags, int(size, 16), int(align, 16), int(es, 16))
    return out


def reloc_list(obj: Path) -> list[tuple[str, str, str, str]]:
    """[(section, offset, type, symbol)] in file order, ignoring addends that carry no name."""
    out: list[tuple[str, str, str, str]] = []
    text = run([str(BIN / "powerpc-eabi-readelf"), "-rW", str(obj)]).stdout
    cur = ""
    for line in text.splitlines():
        if line.startswith("Relocation section"):
            cur = line.split("'")[1] if "'" in line else ""
            continue
        parts = line.split()
        if len(parts) >= 5 and len(parts[0]) == 8:
            # MWCC <1.3 records R_PPC_EMB_SDA21 at instruction+2 while GNU as and MWCC >=1.3
            # record it at the instruction address; mask to 4 bytes so the same field lines up
            # (the same rule link_alias.py uses).
            off = f"{int(parts[0], 16) & ~3:08x}"
            out.append((cur, off, parts[2], parts[4].split("+")[0]))
    return out


def obj_symbol_table(obj: Path) -> set[tuple[str, str, str, int]]:
    """{(name, binding, type, size)} for every defined or undefined symbol with a name.

    The index and the order are compiler bookkeeping; the linker reads names, bindings and sizes.
    """
    out: set[tuple[str, str, str, int]] = set()
    text = run([str(BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
    for line in text.splitlines():
        parts = line.split()
        if len(parts) < 8 or not parts[0].endswith(":"):
            continue
        if parts[3] not in ("FUNC", "OBJECT", "NOTYPE", "SECTION"):
            continue
        name = parts[7] if len(parts) > 7 else ""
        if not name or name == "UND":
            continue
        try:
            size = int(parts[2])
        except ValueError:
            size = 0
        binding = parts[4]
        # a local symbol's name is the compiler's business, and mwcc renames pool constants per
        # object; the linker never sees them, so they are compared by presence, not by name
        if binding == "LOCAL":
            name = "<local>"
        out.add((name, binding, parts[3], size))
    return out


def defined_global_objects(obj: Path) -> set[str]:
    """Names of the global symbols an object genuinely DEFINES in a data section.

    `obj_symbol_table` cannot answer this: it records (name, binding, type, size) and not the
    section index, so an *undefined* reference to `jumptable_80264320` - which the post chain
    retargeted to the module symbol, keeping the OBJECT type it had as a table - reads exactly
    like a definition. The install preflight then dropped `main:stateBusy` with
    `defines jumptable_80264320, which auto_07_80263DA8_data owns` for a symbol the object does
    not define at all: a byte-exact unit refused for a name that only appears on the reference
    side. nm reports definedness, so nm is the authority here.
    """
    out = run([str(BIN / "powerpc-eabi-nm"), "--defined-only", "--extern-only",
               str(obj)]).stdout
    return {line.split()[2] for line in out.splitlines()
            if len(line.split()) >= 3 and line.split()[1] in ("D", "B", "R", "S", "G")}


def defined_global_text(obj: Path) -> list[str]:
    """The global function symbols an object defines, sorted (nm type T or W).

    This is the part of the symbol table the link actually resolves by name. A local symbol
    (`ctor_800073C8`, mwcc's `@N`, a static helper) cannot move the image and is not part of
    the install contract, so it must not be compared by `object_equivalent`.
    """
    out = run([str(BIN / "powerpc-eabi-nm"), "--defined-only", "--extern-only", str(obj)]).stdout
    names = [line.split()[2] for line in out.splitlines()
             if len(line.split()) >= 3 and line.split()[1] in ("T", "W")]
    return sorted(names)


def _section_name_by_index(obj: Path) -> dict[int, str]:
    hdr = run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout
    out: dict[int, str] = {}
    for line in hdr.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)\s+", line)
        if m:
            out[int(m.group(1))] = m.group(2)
    return out


def _defined_named_symbol_meta(obj: Path) -> dict[tuple[str, str], tuple[int, int, str, str, str]]:
    """(name, section) -> (value, size, type, bind, vis) for defined named symbols.

    A symbol's value/binding/visibility is link-semantic: a FUNC symbol shifted inside its
    section makes every relocation that targets it resolve to the wrong offset (the linker
    places the body at that value), even when section bytes and relocation entries are
    identical by name. Comparing only global-text names therefore accepted a text-equal
    object whose function was shifted in the DOL (measured: main:auto_fn_800C93A0_text,
    fn st_value 0->8, 672 DOL bytes wrong, body_sweep.object_equivalent/unit_sections
    reported installable). Local symbols with compiler-generated names differ legitimately,
    but any symbol with the SAME name in the same section must carry the same metadata.
    """
    sec = _section_name_by_index(obj)
    out: dict[tuple[str, str], tuple[int, int, str, str, str]] = {}
    text = run([str(BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
    for line in text.splitlines():
        parts = line.split()
        if len(parts) < 8 or not parts[0].endswith(":"):
            continue
        typ, bind, vis, ndx = parts[3], parts[4], parts[5], parts[6]
        if ndx in ("UND", "ABS", "COM") or typ in ("FILE",):
            continue
        name = parts[7] if len(parts) > 7 else ""
        if not name:
            continue
        try:
            value = int(parts[1], 16)
            size = int(parts[2])
        except ValueError:
            continue
        secname = sec.get(int(ndx), ndx) if ndx.isdigit() else ndx
        # Keep the first definition for a (name, section) key; duplicates are not expected
        # for named defined symbols and the caller treats any mismatch as a problem.
        out.setdefault((name, secname), (value, size, typ, bind, vis))
    return out


def symbol_metadata_diff(cand: Path, retail: Path) -> list[str]:
    """Defined symbols with the same name/section must carry link-semantic metadata.

    A FUNC symbol whose st_value is shifted while .text bytes and relocation entries match
    makes the linker place the body at the wrong address (measured: main:auto_fn_800C93A0_text,
    fn_800C93A0 @8 instead of @0, 672 DOL bytes wrong, yet score/object_equivalent/unit_sections
    all reported installable). Binding and visibility are compared too, except for retail's
    exception-table helper symbols: `@etb_*`/`@eti_*` are LOCAL in the split object but MWCC
    emits them GLOBAL HIDDEN, and multiple already-installed, image-green units carry exactly
    that bind difference, so only their value/size are link-semantic here.
    """
    try:
        ma, mb = _defined_named_symbol_meta(cand), _defined_named_symbol_meta(retail)
    except Exception:  # noqa: BLE001 - a parse hiccup must not become a false green
        return ["symbol metadata comparison failed"]
    out: list[str] = []
    for key in sorted(set(ma) & set(mb)):
        name, secname = key
        a, b = ma[key], mb[key]
        if name.startswith(("@etb_", "@eti_")):
            fields, label = (0, 1), "value/size"
        else:
            fields, label = (0, 1, 2, 3, 4), "metadata"
        if tuple(a[i] for i in fields) != tuple(b[i] for i in fields):
            out.append(f"symbol {name} in {secname} {label} differs")
    return out


def object_equivalent(cand: Path, retail: Path) -> list[str]:
    """Why two objects cannot be interchangeable at link time ([] means they are).

    This mirrors the install contract (`tools/unit_sections.py` + `install_units.verify`):
    every allocatable section (name, size, contents) and every .text relocation must match,
    and the candidate must define the same *global text* symbols retail does. Local symbols
    are compiler bookkeeping the linker never reads by name - comparing the whole local
    table rejected candidates (a ctor unit's local `ctor_<addr>`) that the installer accepts,
    which made agents mis-judge their own work.

    Use `object_equivalent_strict` when a caller genuinely needs the full symbol table (for
    example a byte-for-byte object audit). It is deliberately a different name so the two
    contracts cannot be confused again.
    """
    problems: list[str] = []
    a, b = section_map(cand), section_map(retail)
    for name in sorted(set(a) | set(b)):
        if name not in b:
            if a[name][1]:
                problems.append(f"{name} not in retail")
            continue
        if name not in a:
            problems.append(f"{name} missing")
            continue
        if a[name][1] != b[name][1]:
            problems.append(f"{name} {a[name][1]}B vs {b[name][1]}B")
        elif a[name][2] != b[name][2]:
            problems.append(f"{name} bytes differ")
    ra, rb = reloc_list(cand), reloc_list(retail)
    if len(ra) != len(rb):
        problems.append(f"{len(ra)} relocations vs {len(rb)}")
    else:
        # Compare the SET, not file order. readelf emits sections in file order, and retail's
        # objects interleave `.relaextabindex` before `.rela.text` while ours do not, so a
        # positional zip reported a phantom relocation diff for identical sets (lane102 #206).
        sa, sb = sorted(ra), sorted(rb)
        if sa != sb:
            x, y = next((p, q) for p, q in zip(sa, sb) if p != q)
            problems.append(f"reloc {x[1]} {x[3]} vs {y[3]}")
    ga, gb = defined_global_text(cand), defined_global_text(retail)
    if ga != gb:
        only_a = sorted(set(ga) - set(gb))
        only_b = sorted(set(gb) - set(ga))
        if only_a:
            problems.append("global text symbols only in candidate: " + ", ".join(only_a[:3]))
        elif only_b:
            problems.append("global text symbols only in retail: " + ", ".join(only_b[:3]))
        else:
            problems.append("global text symbol order differs")
    # Link-semantic symbol metadata (defect #1496): bytes and relocations matching by name is
    # not enough when a defined symbol's value/bind makes the link resolve to the wrong offset.
    problems.extend(symbol_metadata_diff(cand, retail))
    return problems


def object_equivalent_strict(cand: Path, retail: Path) -> list[str]:
    """`object_equivalent` plus the full symbol table. Not the install contract.

    Kept as a distinct name on purpose: only an object-level audit wants this, and every
    installer/candidate lane must use the contract-shaped `object_equivalent`.
    """
    problems = object_equivalent(cand, retail)
    sa, sb = obj_symbol_table(cand), obj_symbol_table(retail)
    if sa != sb:
        only_a = {x[0] for x in sa - sb} - {"<local>"}
        only_b = {x[0] for x in sb - sa} - {"<local>"}
        if only_a or only_b:
            problems.append("symbols only in candidate: " + ", ".join(sorted(only_a)[:3])
                            if only_a else "symbols only in retail: " + ", ".join(sorted(only_b)[:3]))
        else:
            problems.append("symbol binding/size differs")
    return problems


_DEF_CACHE: dict[str, set[str]] = {}
_REF_CACHE: dict[str, set[str]] = {}


def _stamp_key(obj: Path) -> str:
    """Cache key that changes when the object is rebuilt at the same path.

    The SDK lanes rewrite `<unit>.o` on every recipe round, so a path-only key hands back the
    symbol table of an earlier compile: a helper that the previous round had not emitted yet
    looks permanently absent, trim_dead never fires, and the unit measures 0% for a reason that
    has nothing to do with the C source.
    """
    try:
        st = obj.stat()
        return f"{obj}:{st.st_mtime_ns}:{st.st_size}"
    except OSError:
        return f"{obj}:missing"


def defined_symbols(obj: Path) -> set[str]:
    key = _stamp_key(obj)
    if key in _DEF_CACHE:
        return _DEF_CACHE[key]
    out: set[str] = set()
    for line in run([str(BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout.splitlines():
        parts = line.split()
        if len(parts) < 8 or not parts[0].endswith(":") or parts[6] == "UND":
            continue
        if parts[3] in ("FUNC", "OBJECT", "NOTYPE"):
            out.add(parts[7])
    _DEF_CACHE[key] = out
    return out


def referenced_symbols(obj: Path) -> set[str]:
    key = _stamp_key(obj)
    if key in _REF_CACHE:
        return _REF_CACHE[key]
    out: set[str] = set()
    for line in run([str(BIN / "powerpc-eabi-readelf"), "-rW", str(obj)]).stdout.splitlines():
        parts = line.split()
        if len(parts) >= 5 and parts[0] and parts[0][0] in "0123456789abcdefABCDEF":
            out.add(parts[4])
    _REF_CACHE[key] = out
    return out


def is_closed(module: str, unit: str) -> bool:
    """True when no other retail object references a symbol this unit defines.

    A promoted unit must keep every global symbol its split object provided
    (extab/extabindex labels, data, functions). If another object references
    one of them, replacing the unit with C would leave that reference dangling,
    so promotion is unsafe.
    """
    retail = unit_paths(module, unit)["retail"]
    if not retail.is_file():
        return False
    mine = defined_symbols(retail)
    if not mine:
        return True
    for other in retail.parent.glob("*.o"):
        if other == retail:
            continue
        if mine & referenced_symbols(other):
            return False
    return True


def missing_referenced_symbols(module: str, unit: str, candidate: Path) -> set[str]:
    """Symbols the retail unit provided, the candidate does not, and others use.

    A promoted unit may drop a symbol as long as nothing else references it.
    Functions and named globals are re-emitted by the C object; compiler-local
    extab/pool labels are not, so those are the ones that must be checked.
    """
    retail = unit_paths(module, unit)["retail"]
    if not retail.is_file() or not candidate.is_file():
        return set()
    missing = defined_symbols(retail) - defined_symbols(candidate)
    if not missing:
        return set()
    bad: set[str] = set()
    for other in retail.parent.glob("*.o"):
        if other == retail:
            continue
        bad |= missing & referenced_symbols(other)
        if bad:
            break
    return bad


def extab_rename_pairs(module: str, unit: str, candidate: Path) -> list[str] | None:
    """Map the compiler's local extab labels to the retail @etb_/@eti_ names.

    Returns None when the unit has missing symbols that are not extab labels
    (those cannot be fixed by renaming).
    """
    missing = missing_referenced_symbols(module, unit, candidate)
    if not missing:
        return []
    if not all(m.startswith(("@etb", "@eti")) for m in missing):
        return None
    secs: dict[int, str] = {}
    for line in run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(candidate)]).stdout.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            secs[int(m.group(1))] = m.group(2)
    local = {"extab": None, "extabindex": None}
    for line in run([str(BIN / "powerpc-eabi-readelf"), "-sW", str(candidate)]).stdout.splitlines():
        p = line.split()
        if len(p) >= 8 and p[3] == "OBJECT" and p[6].isdigit():
            sec = secs.get(int(p[6]), "")
            if sec == "extab" and not local["extab"]:
                local["extab"] = p[7]
            elif sec == "extabindex" and not local["extabindex"]:
                local["extabindex"] = p[7]
    pairs = []
    for sym in sorted(missing):
        key = "extab" if sym.startswith("@etb") else "extabindex"
        if not local[key]:
            return None
        pairs.append(f"{local[key]}={sym}")
    return pairs


def reloc_types(obj: Path) -> dict[str, list[tuple[int, str]]]:
    """section -> [(offset, type)], ignoring which symbol is referenced.

    Two objects whose relocation *kinds* line up produce the same linked bytes
    as long as the symbols resolve to the same addresses; a mismatch here means
    the C compiler chose a different addressing mode and the link will differ.

    The record order is not part of the meaning (the linker sorts by offset, and
    MWCC emits a declared array initialiser's relocations in reverse offset
    order), so each section's list is sorted before it is compared.
    """
    out: dict[str, list[tuple[int, str]]] = {}
    cur = ""
    proc = run([str(BIN / "powerpc-eabi-readelf"), "-rW", str(obj)])
    for line in proc.stdout.splitlines():
        m = re.match(r"Relocation section '\.rela?(\S+)'", line)
        if m:
            cur = m.group(1)
            out.setdefault(cur, [])
            continue
        m = re.match(r"([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+(\S+)", line.strip())
        if m and cur:
            # MWCC <1.3 records R_PPC_EMB_SDA21 at instruction+2 while GNU as and
            # MWCC >=1.3 record it at the instruction address. Both describe the
            # same field, so compare at instruction granularity.
            out[cur].append((int(m.group(1), 16) & ~3, m.group(3)))
    for name in out:
        out[name].sort()
    return out


def relocations(obj: Path) -> dict[str, list[str]]:
    """section -> normalized relocation lines (offset, type, target symbol)."""
    out: dict[str, list[str]] = {}
    cur = ""
    proc = run([str(BIN / "powerpc-eabi-readelf"), "-rW", str(obj)])
    for line in proc.stdout.splitlines():
        m = re.match(r"Relocation section '\.rela?(\S+)'", line)
        if m:
            cur = m.group(1)
            out.setdefault(cur, [])
            continue
        # Format: offset info type symvalue name [+ addend]. The addend is part of the
        # relocation's meaning (a table entry pointing at fn+0x13C is not the same entry as
        # one pointing at fn), so it is compared; the record order is not meaningful - the
        # linker sorts by offset - so each section's list is sorted.
        m = re.match(r"([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+(\S+)"
                     r"(?:\s*\+\s*([0-9A-Fa-fx]+))?", line.strip())
        if m and cur:
            off, info, rtype, symval, sym, addend = m.groups()
            add = f"+{int(addend, 16):X}" if addend else ""
            out[cur].append(f"{int(off, 16) & ~3:08X} {rtype} {sym}{add}")
    for name in out:
        out[name].sort()
    return out


def nobits_symbols(obj: Path) -> dict[str, list[str]]:
    """section -> sorted (offset, size, name) for NOBITS sections.

    A .bss comparison by bytes is vacuous: the section has no file contents, so any two
    objects "match" no matter where their symbols landed. What matters is the symbol
    layout, which is what the linker and every importing REL see.
    """
    secs: dict[str, str] = {}
    heads = run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout
    for line in heads.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)\s+(\S+)", line)
        if m and m.group(3) == "NOBITS":
            secs[m.group(1)] = m.group(2)
    if not secs:
        return {}
    out: dict[str, list[str]] = {}
    text = run([str(BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
    for line in text.splitlines():
        parts = line.split()
        if len(parts) < 8:
            continue
        try:
            value, size, ndx = int(parts[1], 16), int(parts[2], 0), int(parts[6])
        except ValueError:
            continue
        name = secs.get(parts[6]) if parts[6].isdigit() else None
        if name is None and parts[6] in secs:
            name = secs[parts[6]]
        if name:
            # dtk invents gap_*/pad_* symbols for the bytes between real objects. They are not
            # source-level objects and mwcc cannot declare one (it aligns every global to 4), so
            # comparing them makes a layout-exact unit look wrong: retail has 29 entries against
            # our 26 on a 40 KB .bss that is otherwise identical.
            if parts[7].startswith(("gap_", "pad_")):
                continue
            out.setdefault(name, []).append(f"{value:08X} {size:06X} {parts[7]}")
    for key in out:
        out[key].sort()
    return out


def score(module: str, unit: str, obj: Path | None = None,
          retail: Path | None = None) -> dict:
    """Score `obj` against the unit's retail object (or an explicit snapshot of it).

    The retail path is an argument because the tree is re-split by every install: a lane that
    measures against `build/<ver>/obj` while another wave installs scores a half-written tree
    and flips units between green and red for reasons that have nothing to do with the unit.
    """
    paths = unit_paths(module, unit)
    obj = obj or paths["obj"]
    target = Path(retail) if retail else paths["retail"]
    result = {"unit": unit, "module": module, "target": str(target),
              "candidate": str(obj), "ok": False, "pct": 0.0,
              "sections": {}, "why": ""}
    if not obj.is_file():
        result["why"] = "no candidate object"
        return result
    tb = section_bytes(target)
    cb = section_bytes(obj)
    words = 0
    matched_words = 0
    all_equal = True
    for name, tdata in tb.items():
        cdata = cb.get(name)
        if cdata is None:
            result["sections"][name] = "missing"
            all_equal = False
            continue
        equal = tdata == cdata
        result["sections"][name] = "ok" if equal else "diff"
        if not equal:
            all_equal = False
        if name == ".text":
            twords = len(tdata) // 4
            words = twords
            for i in range(twords):
                if tdata[i * 4:i * 4 + 4] == cdata[i * 4:i * 4 + 4]:
                    matched_words += 1
    # NOBITS sections (bss/sbss) have no bytes to compare; compare their symbol layout.
    tn = nobits_symbols(target)
    cn = nobits_symbols(obj)
    for name, layout in tn.items():
        if cn.get(name) != layout:
            result["sections"][name] = "diff"
            all_equal = False
        else:
            result["sections"][name] = "ok"
    tt = reloc_types(target)
    ct = reloc_types(obj)
    types_ok = tt == ct
    result["reloc_types_equal"] = types_ok
    tr = relocations(target)
    cr = relocations(obj)
    reloc_ok = tr == cr
    if not reloc_ok:
        all_equal = False
        result["sections"]["relocations"] = "diff"
    result["reloc_equal"] = reloc_ok
    # A unit can only replace its split object if it does not need data the
    # retail unit does not own: extra content sections change the link layout,
    # and local compiler-generated symbols (@9, @etb_...) are not in symbols.txt.
    #
    # A NOBITS section has no bytes, so `cb` cannot tell a 4-byte `.sbss` from a section
    # that does not exist: `if data` was False for exactly the sections this check exists
    # for. `stateBusy`'s candidate (a file-scope tentative definition of a pointer another
    # unit owns, so MWCC put 4 bytes in `.sbss`) reported `ok=True, extra_sections=[],
    # promotable=True` here and `drop ... .sbss not in retail (4 B)` at the install - the
    # measure-vs-install gap in one line. Size, not bytes, is what a NOBITS section
    # contributes to the link, so size is the test.
    cmap = section_map(obj)
    extra_sections = sorted(
        name for name in cmap
        if cmap[name][1] and name not in tb and name not in (".text",)
    )
    result["extra_sections"] = extra_sections
    local_refs = sorted({
        sym for rels in cr.values() for line in rels
        for sym in [line.split()[-1]] if sym.startswith("@")
    })
    result["local_refs"] = local_refs
    # Local `@N` pool symbols are normal: they resolve inside the same object.
    # What matters for the link is that no new data is introduced and that the
    # relocation kinds match the retail unit.
    result["promotable"] = (not extra_sections and types_ok)
    result["pct"] = 100.0 * matched_words / words if words else (100.0 if all_equal else 0.0)
    # `ok` is documented as the installer's verdict, and the installer refuses an object that
    # owns a section retail does not (`hard` in install_units.verify). An extra section is
    # therefore not "a different score", it is a drop: fold it into `ok` or every consumer of
    # this field (unit_score, prepare_candidate, the wave sweeps, the queue triage) keeps
    # submitting units the drain throws away.
    result["ok"] = all_equal and not extra_sections
    if not all_equal:
        # First differing text offset is the most useful diagnosis.
        ttext = tb.get(".text", b"")
        ctext = cb.get(".text", b"")
        for i in range(min(len(ttext), len(ctext)) // 4):
            if ttext[i * 4:i * 4 + 4] != ctext[i * 4:i * 4 + 4]:
                result["first_diff"] = i * 4
                break
    return result


def record(result: dict, approach: str, tool: str, source: Path | str | None = None,
           compiler: str = "", flags: list[str] | None = None) -> None:
    """Record a measurement. Never let the bookkeeping block the measurement.

    `connect()` asks sqlite to wait two minutes for a writer, and the preflight scores units on
    four threads while waves write to the same database. A held write lock therefore turned
    every preflight call into a 120 s stall (measured: `preflight(batch[:8])` was still inside
    `record()` after 25 s, with the whole drain idle). A measurement row is auxiliary: bound the
    wait, and if the row cannot be written say so in one line instead of stalling the installer.
    """
    # The body outlives the score: `SFA_NO_RECORD` exists because one attempt row per compile
    # costs ~1 s, but the source is what the next wave needs and it is written once per unit.
    # Keep it independent of the attempt-log switch, or a bulk lane still loses its near misses.
    if source is not None:
        try:
            import cand_store  # noqa: PLC0415
            cand_store.save(result["unit"], source, compiler,
                            flags, result.get("pct") or 0.0, module=result.get("module"))
        except Exception as exc:  # noqa: BLE001 - persistence must not block a measurement
            print(f"record: {result.get('unit')}: candidate not stored ({exc})",
                  file=sys.stderr)
    # A sweep that scores thousands of variants does not need a row for each one, and the write
    # itself takes sqlite's write lock: measured 0.15 s per compile with recording off against ~1 s
    # with it on. SFA_NO_RECORD=1 is the documented switch for bulk measurement.
    import os as _os  # noqa: PLC0415
    if _os.environ.get("SFA_NO_RECORD"):
        return
    from db import connect, init  # noqa: PLC0415
    try:
        conn = connect()
        # Five seconds is below the worst case with several lanes compiling at once; sqlite
        # then dropped rows with "database is locked" and a lane lost measurements it had
        # already paid for. Wait properly, retrying the write once.
        conn.execute("PRAGMA busy_timeout=60000")
        init(conn)
    except Exception as exc:  # noqa: BLE001
        print(f"record: {result.get('unit')}: not recorded ({exc}; see tools/db_guard.py)",
              file=sys.stderr)
        return
    for attempt in (1, 2):
        try:
            _record_rows(conn, result, approach, tool)
            break
        except Exception as exc:  # noqa: BLE001
            if attempt == 2:
                print(f"record: {result.get('unit')}: not recorded ({exc}; see "
                      f"tools/db_guard.py)", file=sys.stderr)
            else:
                try:
                    conn.execute("PRAGMA busy_timeout=60000")
                except Exception:  # noqa: BLE001
                    pass
    conn.close()


def _record_rows(conn, result: dict, approach: str, tool: str) -> None:
    conn.execute(
        "INSERT INTO attempt(ts,unit,approach,tool,match_pct,bytes_equal,notes) "
        "VALUES (?,?,?,?,?,?,?)",
        (time.time(), result["unit"], approach, tool, result["pct"],
         1 if result["ok"] else 0, result.get("why") or ""),
    )
    if result["ok"]:
        # A measurement is not an install. This used to flip status='matched' for any 100%
        # score, which left 28 units claiming to be matched with no source on disk and made
        # every lane that trusts `status` as install state read a lie. The status belongs to
        # the installer; a score only records that a body measured exact.
        row = conn.execute(
            "SELECT c_path FROM unit WHERE module=? AND name=?",
            (result["module"], result["unit"])).fetchone()
        installed = bool(row and row[0] and (ROOT / row[0]).is_file())
        if installed:
            conn.execute(
                "UPDATE unit SET status='matched', match_pct=100 WHERE module=? AND name=?",
                (result["module"], result["unit"]),
            )
        else:
            conn.execute(
                "UPDATE unit SET match_pct=100 WHERE module=? AND name=?",
                (result["module"], result["unit"]),
            )
    else:
        conn.execute(
            "UPDATE unit SET match_pct=? WHERE module=? AND name=?",
            (result["pct"], result["module"], result["unit"]),
        )
    conn.commit()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("command", choices=["lift", "build", "score", "try", "best"])
    ap.add_argument("module")
    ap.add_argument("unit")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--switches", action="store_true",
                    help="force m2c's irregular-switch detection (old default)")
    ap.add_argument("--no-switches", dest="force_no_switches", action="store_true",
                    help="force --no-switches even when retail has a CTR branch")
    ap.add_argument("--no-frame", action="store_true",
                    help="keep m2c's sp pseudo-arguments (old default)")
    ap.add_argument("--out", default=None, help="write the lift here, not src/")
    args = ap.parse_args(argv)

    paths = unit_paths(args.module, args.unit)

    if args.command == "lift":
        forced = True if args.switches else (False if args.force_no_switches else None)
        p = lift(args.module, args.unit, out=args.out,
                 switches=forced, frame=not args.no_frame)
        # DEFECT #1078: relift_unit() runs autofix_compile on the body it lifts and this CLI
        # path did not, so `match.py lift` wrote sources MWCC rejects ("pointer/array
        # required" / "illegal implicit conversion") for 4 of 6 sampled units. A lane that
        # measured such a body got built:false and blamed the unit instead of the body.
        try:
            text = Path(p).read_text()
            fixed = autofix_compile(text, args.compiler,
                                    work=_scratch_path(p, "autofix", ""))
            if fixed != text:
                Path(p).write_text(fixed)
                print(f"autofix: repaired the compiler-reported conversions in {p}",
                      file=sys.stderr)
        except Exception as exc:  # noqa: BLE001 - a repair attempt must not lose the lift
            print(f"autofix skipped: {type(exc).__name__}: {exc}", file=sys.stderr)
        print(p)
        return 0
    if args.command == "build":
        if not paths["src"].is_file():
            sys.exit(f"missing source {paths['src']}")
        ok, log = build(paths["src"], paths["obj"], args.compiler)
        if not ok:
            print(log, file=sys.stderr)
        print(f"{'ok' if ok else 'FAIL'} {paths['obj']}")
        return 0 if ok else 1
    if args.command == "score":
        r = score(args.module, args.unit)
        print(json.dumps(r, indent=2) if args.json else
              f"{r['unit']}: pct={r['pct']:.2f} ok={r['ok']} "
              f"reloc={'ok' if r.get('reloc_equal') else 'diff'} "
              f"sections={r['sections']}")
        record(r, "lift+compile", args.compiler)
        return 0 if r["ok"] else 1
    if args.command == "try":
        lift(args.module, args.unit)
        ok, log = build(paths["src"], paths["obj"], args.compiler)
        if not ok:
            print(log, file=sys.stderr)
            print(f"compile failed for {args.unit}")
            return 1
        r = score(args.module, args.unit)
        record(r, "lift+compile", args.compiler, source=paths["src"],
               compiler=args.compiler)
        print(f"{r['unit']}: pct={r['pct']:.2f} ok={r['ok']} "
              f"first_diff={r.get('first_diff')} sections={r['sections']}")
        return 0 if r["ok"] else 1
    if args.command == "best":
        lift(args.module, args.unit)
        best = None
        for ver in MW_VERSIONS:
            obj = WORK / f"{args.module}__{args.unit}.{ver.replace('/', '_')}.o"
            ok, _ = build(paths["src"], obj, ver)
            if not ok:
                continue
            r = score(args.module, args.unit, obj)
            print(f"{ver}: pct={r['pct']:.2f} ok={r['ok']}")
            if best is None or r["pct"] > best[0]["pct"]:
                best = (r, ver, obj)
        if best:
            shutil.copyfile(best[2], paths["obj"])
            record(best[0], "best-compiler", best[1], source=paths["src"],
                   compiler=best[1])
            print(f"best {best[1]}: {best[0]['pct']:.2f} ok={best[0]['ok']}")
            return 0 if best[0]["ok"] else 1
        return 1
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
