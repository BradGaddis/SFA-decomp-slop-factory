#!/usr/bin/env python3
"""dtk as MCP tools: the toolkit the project already vendors, reachable in-process.

`dtk` lives at build/tools/bin/dtk and is the same binary the split/link gate runs. Every
wave that needed a mangled symbol decoded, a CodeWarrior map queried, or a DWARF dump read
was shelling out with an ad-hoc command line, and the failure mode was quiet: the bare
`dtk demangle` subcommand *fails* on valid Metrowerks symbols (`Failed to demangle symbol`)
because MWCC emits `__ct__`/`__vt__`/`__nw__` forms and often omits the void parameter.
`--mw-extensions` is the spelling that resolves them. A wave that tried the bare form first
concluded the symbol was unspellable and renamed around it.

So the default here is `--mw-extensions` on: it is the wider dialect and costs nothing when
it is not needed. The failure that actually wastes a wave's time is the *length prefix*:
`__ct__9CGXTextureFv` fails on a ten-character class, dtk answers only
`Failed: Failed to demangle symbol`, and the natural conclusion is "unspellable" rather than
"count the name". So a failure here carries a `hint` field that recomputes the prefix from
the name in the symbol, and a plain C name (`main`) is reported as "not mangled" instead of
as a defect.

Tools:
  dtk_help      the exact `--help` text for any subcommand, plus its command list.
  dtk_manual    the whole manual, generated from the binary and cached against its mtime.
  dtk_demangle  one symbol or a batch, with the MWCC dialect flag defaulted on.
  dtk_run       a read-only dtk invocation, allow-listed by subcommand.

`dtk_run` is allow-listed rather than general because half of dtk writes: `dol split`,
`rel split`, `elf2dol`, `map config`, `elf config`, `ar create|extract` and `extab clean`
all produce files, and the split is owned by install_units.py's gate. Those are refused
here with the list of what is allowed, so a wave cannot reach around the gate by accident.
"""
from __future__ import annotations

import shlex
import subprocess
from pathlib import Path

import paths

DTK = paths.ROOT / "build" / "tools" / "bin" / "dtk"

# Subcommand paths that only read and print. Longest prefix wins, so ("elf", "info") is
# matched before ("elf",). A path not in this list is a write path and is refused.
READ_ONLY: tuple[tuple[str, ...], ...] = (
    ("demangle",),
    ("dwarf", "dump"),
    ("elf", "info"),
    ("elf", "disasm"),
    ("elf", "sigs"),
    # NOTE: there is no `dtk elf symbol` subcommand - the binary answers "Unrecognized
    # argument: symbol" (lane59). `elf info` already prints every symbol AND the Metrowerks
    # compiler version, which is the real first move for the C/C++ decision and the recipe.
    ("map", "entries"),
    ("map", "symbol"),
)

# Flags that turn a read into a write, per subcommand path prefix.
WRITE_FLAGS = ("-o", "--output", "--out", "--dest")

MAX_SYMBOLS = 256
MAX_CHARS = 400_000


def _binary() -> str:
    if not DTK.is_file():
        raise ValueError(f"dtk is not built: {paths.relative(DTK)} is missing")
    return str(DTK)


def _run(argv: list[str], timeout: float) -> dict:
    """Run one dtk invocation. No shell, no cwd surprises, no color codes."""
    proc = subprocess.run(
        argv,
        cwd=str(paths.ROOT),
        capture_output=True,
        text=True,
        timeout=timeout,
        env={"PATH": "/usr/bin:/bin", "NO_COLOR": "1", "HOME": str(paths.ROOT / "build" / "scratch")},
    )
    out = (proc.stdout or "")[:MAX_CHARS]
    err = (proc.stderr or "")[:MAX_CHARS]
    return {"argv": argv[1:], "rc": proc.returncode, "stdout": out, "stderr": err}


def _help_commands(text: str) -> list[str]:
    """The indented command names under `Commands:` in a clap help screen."""
    names: list[str] = []
    inside = False
    for line in text.splitlines():
        if line.strip() == "Commands:":
            inside = True
            continue
        if inside:
            stripped = line.strip()
            if not stripped:
                if names:
                    break
                continue
            if line.startswith("  ") and not line.startswith("     "):
                token = stripped.split()[0]
                if token and token != "-":
                    names.append(token)
    return names


def dtk_help(command: str = "", argv: list[str] | None = None,
             subcommand: str = "") -> dict:
    """The real help screen for dtk or one of its subcommands, plus its command list.

    `command` is space separated, exactly as you would type it: "", "map", "map entries",
    "dwarf dump". The text is dtk's own, so it cannot drift from the binary in the tree.
    """
    # Callers used every spelling of this: command="elf disasm", argv=["elf","disasm"],
    # subcommand="elf disasm". Only the first was accepted, and the others silently returned
    # the top-level help because the argument did not bind.
    text_cmd = command or subcommand or ""
    tokens = [str(t) for t in (argv or [])] or shlex.split(text_cmd)
    for token in tokens:
        if token.startswith("-"):
            raise ValueError(f"dtk_help takes subcommand names, not flags: {token!r}")
    argv = [_binary(), *tokens, "--help"]
    result = _run(argv, timeout=20)
    text = result["stdout"] or result["stderr"]
    return {
        "command": " ".join(tokens),
        "rc": result["rc"],
        "help": text,
        "commands": _help_commands(text),
        "subcommands": [c for c in READ_ONLY if c[: len(tokens)] == tuple(tokens)] if tokens else [list(c) for c in READ_ONLY],
    }


def _repair(symbol: str) -> str | None:
    """The corrected symbol, when the failure is a length prefix that disagrees with its name.

    Guessing from the text is not enough - `__ct__9CGXTextureFv` has a ten-character class
    followed by a type suffix `Fv`, so a naive identifier scan counts twelve. dtk is the
    authority, so the neighbouring prefix lengths are tried and the first one that really
    demangles is the answer. Bounded at ten attempts and only ever run on a failure.
    """
    import re

    match = re.match(r"^(__[A-Za-z0-9_]+?__)(\d+)(.+)$", symbol)
    if not match:
        return None
    prefix, digits, rest = match.groups()
    want = int(digits)
    binary = _binary()
    for delta in (1, -1, 2, -2, 3, -3, 4, -4, 5, -5):
        n = want + delta
        if n < 1:
            continue
        candidate = f"{prefix}{n}{rest}"
        run = _run([binary, "demangle", "--mw-extensions", candidate], timeout=20)
        if run["rc"] == 0 and (run["stdout"] or "").strip():
            return candidate
    return None


def _hint(symbol: str) -> str | None:
    """Why a demangle failed, when the reason is mechanical.

    Two failures cover almost every case: the symbol is not mangled at all (a C name such
    as `main`), or its length prefix disagrees with the name it precedes. dtk reports both
    as `Failed to demangle symbol`, which reads as "impossible" rather than "recount".
    """
    import re

    if not re.match(r"^__\w+__", symbol):
        return "not a mangled CodeWarrior symbol (no __xxx__ prefix); a C symbol demangles to itself"
    fixed = _repair(symbol)
    if fixed:
        return f"length prefix does not match the name; try {fixed}"
    return None


def dtk_demangle(symbols: list[str], mw_extensions: bool = True, keep_void: bool = False) -> dict:
    """Demangle CodeWarrior C++ symbols, one dict per symbol.

    `mw_extensions` defaults to True because it is the wider Metrowerks dialect and costs
    nothing when it is not needed (`__ct__`/`__vt__`/`__nw__` forms resolve either way on
    this dtk; nested `Q` names and `__vtable` do too). A symbol that fails is reported as
    `ok: false` with dtk's own message plus a `hint` where the cause is mechanical, so a
    batch of a hundred symbols still tells you which ninety-nine are fine.
    """
    if not symbols:
        raise ValueError("dtk_demangle needs at least one symbol")
    if len(symbols) > MAX_SYMBOLS:
        raise ValueError(f"{len(symbols)} symbols is over the {MAX_SYMBOLS} cap; split the batch")
    flags: list[str] = []
    if keep_void:
        flags.append("--keep-void")
    if mw_extensions:
        flags.append("--mw-extensions")
    binary = _binary()
    results: list[dict] = []
    for symbol in symbols:
        if not isinstance(symbol, str):
            raise ValueError(f"symbols must be strings, got {type(symbol).__name__}")
        if not symbol.strip():
            raise ValueError("empty symbol")
        if "\x00" in symbol or "\n" in symbol:
            raise ValueError("symbol contains a control character")
        run = _run([binary, "demangle", *flags, symbol], timeout=20)
        text = (run["stdout"] or "").strip()
        ok = run["rc"] == 0 and bool(text)
        results.append({
            "symbol": symbol,
            "ok": ok,
            "demangled": text if ok else None,
            "error": None if ok else (run["stderr"] or run["stdout"] or "").strip() or f"rc {run['rc']}",
            "hint": None if ok else _hint(symbol),
        })
    ok_count = sum(1 for r in results if r["ok"])
    return {
        "results": results,
        "demangled": [r["demangled"] for r in results if r["ok"]],
        "ok": ok_count,
        "failed": len(results) - ok_count,
        "flags": flags,
    }


def resource_dtk() -> str:
    """Which dtk subcommands exist, which of them are reachable here, and how to call them."""
    lines = [
        f"dtk {_version()}  ({paths.relative(DTK)})",
        "",
        "The full manual is sfa://dtk/manual (tool: dtk_manual): every subcommand's real",
        "--help screen, generated from this binary and cached, not a README that can drift.",
        "",
        "Read-only through dtk_run (nothing here writes a file):",
    ]
    for path in READ_ONLY:
        lines.append(f"  {' '.join(path):18s} {_purpose(path)}")
    lines += [
        "",
        "Everything else in dtk writes and is refused by dtk_run:",
        "  dol split, rel split, elf2dol, rarc, rso, nlzss, alf, ar create|extract,",
        "  map config, elf config, elf fixup, extab clean.",
        "The split is owned by tools/install_units.py's gate; a wave may not reach around it.",
        "",
        "Demangling: dtk_demangle defaults --mw-extensions on, the wider Metrowerks dialect.",
        "A plain C name (main) is not mangled and demangles to itself; dtk reports both that",
        "and a wrong length prefix as 'Failed to demangle symbol', which reads as impossible",
        "rather than as a typo. dtk_demangle returns a `hint` that recounts the prefix",
        "(`__ct__9Foo` is wrong for a four-letter class; it is __ct__4Foo), so a failed",
        "demangle is a typo to fix, not a symbol to rename around.",
        "",
        "Help for any subcommand, flags included, is dtk_help(command): dtk_help('map').",
    ]
    return "\n".join(lines)


def _help_tree(path: tuple[str, ...], out: dict, depth: int, budget: list[int]) -> None:
    """Walk `dtk <path> --help`, descending into every listed subcommand.

    Depth and node budget are bounded because `alf`/`rarc`/`rso` reach into formats this
    project does not use; the point of the manual is the commands a wave can actually
    reach, and a runaway walk would spend a minute of the server's life on `alf`.
    """
    if depth > 2 or budget[0] <= 0:
        return
    run = _run([_binary(), *path, "--help"], timeout=20)
    text = run["stdout"] or run["stderr"]
    budget[0] -= 1
    out[path] = text.rstrip()
    for name in _help_commands(text):
        if name.startswith("-"):
            continue
        _help_tree((*path, name), out, depth + 1, budget)


def _manual() -> str:
    """The complete dtk manual, generated from the binary and cached against its mtime."""
    binary = Path(_binary())
    stamp = f"dtk {_version()} {binary.stat().st_mtime_ns} {binary.stat().st_size}"
    cache = paths.STATE / "dtk_manual.txt"
    header = f"# {stamp}"
    if cache.is_file():
        try:
            text = cache.read_text()
            if text.startswith(header):
                return text
        except OSError:
            pass
    tree: dict[tuple[str, ...], str] = {}
    _help_tree((), tree, 0, [120])
    parts: list[str] = [
        header,
        "",
        "dtk manual, generated from build/tools/bin/dtk itself (every subcommand's --help,",
        "depth 2). Regenerated automatically when the binary changes. `dtk_help <command>`",
        "prints one screen; `dtk_run` executes the read-only subset.",
        "",
        "=== What each command is for, in this project ===",
        "",
        "demangle      CodeWarrior C++ symbol -> source form. Pass --mw-extensions (the",
        "              dtk_demangle default). A failure is nearly always a length prefix that",
        "              does not match its name - count the characters; dtk_demangle hints it.",
        "map entries   Every symbol of one TU in a CodeWarrior .map, with addresses. Use it",
        "              to prove which split units were compiled together (a TU membership",
        "              question) instead of inferring from address adjacency.",
        "map symbol    Every reference to one symbol in a .map. Use it to find the callers",
        "              of a function when deciding whether an inlined body belongs here.",
        "map config    Writes symbols.txt/splits.txt from a map. WRITE: never from a wave.",
        "extab clean   Rewrites extab padding bytes in a DOL/ELF. WRITE: never from a wave.",
        "elf info      Sections, symbols, sizes of one object. The cheapest way to answer",
        "              'what does my candidate actually contain' before scoring it.",
        "elf disasm    Disassemble an object. Prefer tools/insn_diff.py for candidate-vs-",
        "              retail blame; this is for reading a single object cold.",
        "elf sigs      Function signatures from an object, for prototype reconciliation.",
        "elf config    Writes config from an ELF. WRITE: never from a wave.",
        "elf fixup     Fixes GNU-as object quirks. WRITE: never from a wave.",
        "dwarf dump    DWARF 1.1 info from an object or archive. If a retail object carries",
        "              debug info, this is the closest thing to original names and types.",
        "ar create/extract  Static library packing. WRITE: never from a wave.",
        "dol split / rel split  What tools/install_units.py gates. A wave never runs these;",
        "              install_manifest restores and re-splits, and a bad split fails there.",
        "elf2dol       ELF -> DOL. WRITE: never from a wave.",
        "rarc/rso/nlzss/alf  Archive and format helpers for other titles' artifacts. Present,",
        "              not used by this project's pipeline.",
        "",
    ]
    for path in sorted(tree, key=lambda p: (len(p), p)):
        title = " ".join(("dtk", *path)) or "dtk"
        parts.append(f"=== {title} ===")
        parts.append(tree[path])
        parts.append("")
    text = "\n".join(parts)
    try:
        cache.parent.mkdir(parents=True, exist_ok=True)
        cache.write_text(text)
    except OSError:
        pass
    return text


def dtk_manual(section: str = "") -> dict:
    """The full dtk manual: every subcommand's real --help, plus what each is for here.

    Generated from build/tools/bin/dtk and cached against the binary's mtime, so it cannot
    drift from the tool in the tree. `section` filters to the blocks whose title contains
    it (case-insensitive), e.g. "map", "demangle", "elf"; `sections` always reports the
    titles of the whole manual so a caller can see what is available before filtering.
    """
    text = _manual()
    titles = [line[4:-4].strip() for line in text.splitlines()
              if line.startswith("=== ") and line.endswith(" ===")]
    if section:
        needle = section.strip().lower()
        matched = [b for b in text.split("\n=== ") if needle in b.split("\n", 1)[0].lower()]
        if not matched:
            raise ValueError(f"no dtk manual section matches {section!r}; "
                             f"available: {', '.join(titles[:12])} ...")
        text = "=== " + "\n=== ".join(matched)
    return {
        "text": text,
        "chars": len(text),
        "bytes": len(text.encode("utf-8")),
        "sections": titles,
        "matched": [t for t in titles if not section or section.strip().lower() in t.lower()],
    }


def resource_dtk_manual() -> str:
    """The dtk manual as an MCP resource."""
    return _manual()



_PURPOSES = {
    ("demangle",): "CodeWarrior C++ symbol -> source form.",
    ("dwarf", "dump"): "DWARF 1.1 info from an object or archive.",
    ("elf", "info"): "sections, symbols and sizes of one ELF object.",
    ("elf", "disasm"): "disassemble an ELF object.",
    ("elf", "sigs"): "function signatures from an ELF object.",
    ("map", "entries"): "every entry of one TU in a CodeWarrior map.",
    ("map", "symbol"): "every reference to a symbol in a CodeWarrior map.",
}


def _purpose(path: tuple[str, ...]) -> str:
    return _PURPOSES.get(path, "")


def _version() -> str:
    try:
        return _run([_binary(), "--version"], timeout=20)["stdout"].strip() or "unknown version"
    except (ValueError, OSError, subprocess.SubprocessError):
        return "unavailable"


def _allowed(argv: list[str]) -> tuple[str, ...] | None:
    for path in sorted(READ_ONLY, key=len, reverse=True):
        if tuple(argv[: len(path)]) == path:
            return path
    return None


def dtk_run(argv: list[str] | None = None, timeout_s: float = 60,
            args: list[str] | str | None = None, command: str | None = None,
            subcommand: str | None = None) -> dict:
    """A read-only dtk invocation, e.g. ["map", "entries", "--map", "x.map", "tu"].

    Only these are allowed: demangle; dwarf dump; elf info|disasm|sigs; map entries|symbol.
    Everything else in dtk writes files, including the split itself, which belongs to
    install_units.py's gate. Any argument naming a file must resolve inside the project
    (or a declared wave exchange directory), so a typo cannot read elsewhere.
    """
    # `args` is the obvious spelling of "the argument vector" and a lane lost a call to it
    # (lane25): accept it as an alias rather than answering with a missing-key error.
    # `command` is the other natural shape ("command":"elf disasm", "args":[obj]) and two
    # lanes lost calls to it (lane62); prepend its words when it names the subcommand.
    command = command or subcommand
    if isinstance(args, str):
        args = args.split()
    if command:
        words = command.split()
        rest = argv if argv is not None else args
        argv = [*words, *(rest or [])]
        args = None
    argv = argv if argv is not None else args
    if not argv:
        raise ValueError("dtk_run needs argv (or args), for example ['elf', 'info', 'object.o']")
    if not all(isinstance(a, str) for a in argv):
        raise ValueError("every argv entry must be a string")
    if any("\x00" in a or "\n" in a for a in argv):
        raise ValueError("argv contains a control character")
    if argv[0].startswith("-"):
        raise ValueError("argv must start with a dtk subcommand, not a flag")
    path = _allowed(argv)
    if path is None:
        allowed = "; ".join(" ".join(p) for p in READ_ONLY)
        raise ValueError(f"dtk {' '.join(argv[:2])!r} is not read-only here; allowed: {allowed}")
    for token in argv:
        if token in WRITE_FLAGS:
            raise ValueError(f"{token} writes a file; dtk_run only reads")
    for token in argv:
        if token.startswith("-"):
            continue
        looks_like_file = "/" in token or "." in token
        if not looks_like_file:
            continue
        # A split object lives at build/<ver>/obj/<unit>.o with NO module subdirectory, even
        # for main; a lane that wrote .../obj/main/<unit>.o got "not found" with no hint
        # (lane41). If the literal path is missing, try the split tree by basename before
        # giving up, and say which path was used.
        candidate_path = Path(token)
        if not candidate_path.is_absolute():
            candidate_path = paths.ROOT / candidate_path
        if not candidate_path.exists() and token.endswith(".o"):
            if "/src/" in token.replace("\\", "/"):
                # A missing STAGED object must never be answered with the retail object: the
                # fallback handed a lane retail's own body and looked like a perfect match
                # (lane112 #273). Say the path is missing.
                raise ValueError(f"{token}: no such object (a missing build/.../src object is "
                                 f"not substituted with the retail obj/)")
            stem = Path(token).stem
            for guess in (paths.ROOT / "build" / "GF7E01" / "obj" / f"{stem}.o",
                          *(paths.ROOT / "build" / "GF7E01").glob(f"*/obj/{stem}.o")):
                if guess.is_file():
                    argv[argv.index(token)] = str(guess)
                    token = str(guess)
                    resolved_hint = paths.relative(guess)
                    break
        try:
            paths.input_path(token)
        except ValueError:
            # /tmp is the project's declared output area (`elf disasm <obj> /tmp/x.s` is a
            # natural call), and a lane lost the round trip to a gate that named no allowed
            # root (lane33). Disassembly output is read-only with respect to the tree.
            resolved = Path(token).expanduser()
            if not resolved.is_absolute():
                raise
            resolved = resolved.resolve()
            if str(resolved).startswith(("/tmp/", "/var/tmp/")):
                continue
            raise ValueError(
                f"dtk_run: {token!r} is neither in the project nor under /tmp; allowed roots: "
                f"the project tree and /tmp") from None
    # `dtk elf disasm <obj> <out>` REQUIRES an out path, so the natural one-shot call
    # ["elf","disasm",obj] failed with "Required positional arguments not provided: out"
    # (lane56, lane51). Supply a scratch out and return the text, so reading a disassembly is
    # one call instead of two.
    # `dtk elf disasm <obj> <dir>` is documented as valid, but the binary tries to CREATE the
    # directory as a file: "Failed to create file ... Is a directory" (lane67). Append the
    # object's stem when the caller passed an existing directory.
    if path[:2] == ("elf", "disasm") and len(argv) >= 4:
        last = Path(argv[-1])
        resolved_last = last if last.is_absolute() else paths.ROOT / last
        if resolved_last.is_dir():
            argv = [*argv[:-1], str(resolved_last / f"{Path(argv[2]).stem}.s")]
    one_shot: Path | None = None
    if path[:2] == ("elf", "disasm"):
        positional = [a for a in argv[2:] if not a.startswith("-")]
        if len(positional) == 1:
            one_shot = (paths.ROOT / "scratch" / "tmp"
                        / f"dtk_disasm_{Path(positional[0]).stem}.s")
            one_shot.parent.mkdir(parents=True, exist_ok=True)
            argv = [*argv, str(one_shot)]
    if not 1 <= timeout_s <= 600:
        raise ValueError("timeout_s must be 1..600")
    result = _run([_binary(), *argv], timeout=timeout_s)
    result["subcommand"] = " ".join(path)
    if one_shot is not None and one_shot.is_file():
        text = one_shot.read_text(errors="ignore")
        result["out"] = str(one_shot.relative_to(paths.ROOT))
        result["disasm"] = text[:MAX_CHARS]
        result["lines"] = text.count("\n")
    return result
