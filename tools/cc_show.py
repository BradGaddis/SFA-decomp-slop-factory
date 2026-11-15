#!/usr/bin/env python3
"""Compile ONE body and print its .text disassembly next to retail's.

Exists because every lane iterates the same loop: edit a body, compile it, read the
instruction stream, compare a word.  The MCP tools each compile once and return a
*score*; none of them returns the candidate's own disassembly, so the actual words the
compiler emitted have to be guessed from a diff.  This tool closes that loop in one
command and reuses tools/match.build (the same mwcc + wibo path the scorers use), so a
stream it prints is the stream a scorer measured.

    python3 tools/cc_show.py scratch/work/w_lane136/x.c --unit main:fn_80173C4C
    python3 tools/cc_show.py x.c --unit main:fn_80173C4C --compiler GC/2.6 --flags -O4,p \
        --range 0x60:0x90          # only that window
    python3 tools/cc_show.py x.c --unit main:fn_80173C4C --side-by-side

Exit codes: 0 printed, 2 compile failed (mwcc log on stderr), 3 unit unknown.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from buildflags import normalize  # noqa: E402


def _registered(module: str, name: str) -> dict:
    """The unit's registered recipe from config/GF7E01, if it has one."""
    import json
    cfg = ROOT / "config" / "GF7E01"
    out: dict = {}
    for fname, key in (("unit_mw.json", "compiler"), ("unit_flags.json", "flags")):
        f = cfg / fname
        if not f.is_file():
            continue
        try:
            data = json.loads(f.read_text())
        except ValueError:
            continue
        for table in (data, data.get("units", {}) if isinstance(data, dict) else {}):
            if not isinstance(table, dict):
                continue
            row = table.get(name) or table.get(f"{module}:{name}")
            if row is None:
                continue
            out[key] = row if key == "compiler" else row
            break
    return out


def unit_compiler(unit: str):
    """(compiler, flags) the scorers would use for this unit.

    This used to read config/GF7E01/unit_mw.json + unit_flags.json directly, which only carries
    entries for module `main`. A REL unit (m4:.., m0:..) therefore fell back to GC/2.6 -O4,p
    while every scorer uses the module's registered GC/1.3 with its memory model, so a lane's
    whole analysis ran on the wrong toolchain (lane179 #541). Delegate to the same resolver the
    scorers and `prepare_candidate` use.
    """
    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", unit
    try:
        _p = ROOT / "tools" / "mcp"
        if str(_p) not in sys.path:
            sys.path.insert(0, str(_p))
        from handlers.lanes import resolve_recipe  # noqa: PLC0415
        comp, flags = resolve_recipe(module, name, None, None)
        if comp:
            return comp, list(flags or [])
    except Exception:  # noqa: BLE001 - the local fallback below is still better than failing
        pass
    reg = _registered(module, name)
    compiler = reg.get("compiler") or "GC/2.6"
    if not isinstance(compiler, str):
        compiler = "GC/2.6"
    flags = normalize(reg.get("flags")) or ["-O4,p"]
    return compiler, flags


def disasm(obj: Path) -> list[str]:
    """objdump -d the .text of one object; [] when it is empty."""
    out = subprocess.run(
        # `-M gekko`: without it GNU objdump decodes the Gekko paired-single opcode 0xF3 as
        # AltiVec/VSX (`xxsel vs31,vs1,vs0,vs33` for `psq_st f31,120(r1),0,0`), so the FPR
        # save pairs every float-heavy prologue carries read as garbage (lane172 #514).
        [str(M.BIN / "powerpc-eabi-objdump"), "-d", "-j", ".text", "-M", "gekko",
         "-EB", "--adjust-vma=0", str(obj)],
        capture_output=True, text=True).stdout
    lines = []
    for line in out.splitlines():
        if not line.strip() or line.endswith(":") and "file format" in line:
            continue
        if line.lstrip().startswith("...") or "Disassembly of section" in line:
            continue
        lines.append(line.rstrip())
    return lines


def _reloc_names(obj: Path) -> dict[int, str]:
    """Word index -> the symbol its relocation names (with addend).

    objdump prints a relocated operand as `lis r3,0` / `lfs f0,0(r4)`, so two address chains that
    use the SAME register cannot be told apart and the symbol is invisible - distinguishing "the
    pool folded into the load" from "the pool materialised into r4" needed a separate `objdump -r`
    (lane142 #375). Annotate every relocated word instead.
    """
    out: dict[int, str] = {}
    try:
        from w_del_word_fix import symtab  # noqa: PLC0415
        from w_jt5_reg_alias import Elf  # noqa: PLC0415
        elf = Elf(obj)
        names = symtab(elf)
        for r in elf.relocs():
            sym = names[r["sym"]] if r["sym"] < len(names) else ""
            if not sym:
                continue
            add = r.get("addend") or 0
            out[r["offset"] // 4] = sym + (f"{add:+#x}" if add else "")
    except Exception:  # noqa: BLE001 - display only
        return {}
    return out


def annotate(lines: list[str], obj: Path) -> list[str]:
    """Rewrite each relocated operand's `0` into the symbol it points at."""
    names = _reloc_names(obj)
    if not names:
        return lines
    import re  # noqa: PLC0415
    out = []
    for line in lines:
        head = line.strip().split("\t")[0].strip().rstrip(":")
        try:
            idx = int(head, 16) // 4
        except ValueError:
            out.append(line)
            continue
        sym = names.get(idx)
        if not sym:
            # No relocation: still name r0 so `lfs f0,0(0)` is not misread as an address load.
            out.append(re.sub(r"\((0)\)", r"(r0)", line))
            continue
        # The relocated displacement is the `0` objdump printed (`, 0` or `0(`).
        # DEFECT #1188: this objdump writes base register r0 as a bare `0` (`lfs f0,0(0)`),
        # which reads like a zero displacement through nothing. Name the register too, and when
        # the load carries no relocation say so instead of leaving an opaque `0(0)`.
        rewritten = re.sub(r"(?<=,) ?0(?=\(|\t|$)", sym, line, count=1)
        rewritten = re.sub(r"\((0)\)", r"(r0)", rewritten)
        out.append(rewritten)
    return out


def words(obj: Path) -> bytes:
    return M.section_bytes(obj).get(".text", b"")



def _join_dash_flags(argv: list[str], names=("--flags", "--compiler")) -> list[str]:
    """Rewrite `--flags -O4,p` to `--flags=-O4,p` before argparse sees it.

    argparse reads a leading `-` as the next OPTION, so the documented invocation
    `cc_show.py x.c --unit U --flags -O4,p` died with "argument --flags: expected one argument"
    while every JSON-argument tool accepts the same text (lane168 #479).
    """
    out: list[str] = []
    i = 0
    while i < len(argv):
        tok = argv[i]
        if tok in names and i + 1 < len(argv):
            out.append(f"{tok}={argv[i + 1]}")
            i += 2
            continue
        out.append(tok)
        i += 1
    return out

def main(argv=None) -> int:
    argv = _join_dash_flags(list(sys.argv[1:] if argv is None else argv))
    ap = argparse.ArgumentParser()
    ap.add_argument("src", type=Path)
    ap.add_argument("--unit", required=True)
    ap.add_argument("--compiler")
    # DEFECT #1181: --flags took ONE shell-quoted string ('--flags "-O4,p -Cpp_exceptions on"');
    # passing the tokens the way ccdiff/insn_diff accept them ('--flags -O4,p -Cpp_exceptions
    # on') made argparse read '-Cpp_exceptions' as the next option. Collect everything after
    # --flags as its value.
    ap.add_argument("--flags", action="append", nargs="+")
    ap.add_argument("--range", help="byte window start:end (hex or decimal)")
    ap.add_argument("--side-by-side", action="store_true",
                    help="also print retail's stream for the same window")
    ap.add_argument("--retail", action="store_true",
                    help="print retail only (no compile)")
    ap.add_argument("--keep-object", action="store_true")
    # argparse treats a value that starts with '-' as the next option, so the tokens a lane
    # naturally passes after --flags ('--flags -O4,p -Cpp_exceptions on') come back unknown.
    # Collect them (defect #1181).
    args, _unknown = ap.parse_known_args(argv)
    if args.flags is not None and _unknown:
        args.flags = [*args.flags, *[t for t in _unknown if t not in ("",)]]

    module, _, name = args.unit.partition(":")
    if not name:
        module, name = "main", args.unit
    paths = M.unit_paths(module, name)
    retail = paths["retail"]

    if args.range:
        lo, _, hi = args.range.partition(":")
        lo_i, hi_i = int(lo, 0), int(hi, 0) if hi else None
    else:
        lo_i, hi_i = 0, None

    retail_words = words(retail)

    def window(stream, lo, hi):
        out = []
        for line in stream:
            head = line.strip().split("\t")[0].strip().rstrip(":")
            try:
                off = int(head, 16)
            except ValueError:
                continue
            if off < lo or (hi is not None and off >= hi):
                continue
            out.append(line)
        return out

    if args.retail:
        for line in annotate(window(disasm(retail), lo_i, hi_i), retail):
            print(line)
        return 0

    compiler, flags = unit_compiler(args.unit)
    if args.compiler:
        compiler = args.compiler
    if args.flags:
        # nargs="+" hands back a list of lists (one per --flags occurrence).
        flat = [tok for group in args.flags for tok in
                (group if isinstance(group, (list, tuple)) else [group])]
        flags = normalize([" ".join(flat)])
    print(f"# {args.unit}  compiler={compiler}  flags={' '.join(flags)}", file=sys.stderr)

    tmpdir = Path(tempfile.mkdtemp(prefix="ccshow-", dir=ROOT / "scratch" / "tmp"))
    obj = tmpdir / (args.src.stem + ".o")
    ok, log = M.build(args.src, obj, compiler, flags)
    if not ok:
        print(log, file=sys.stderr)
        return 2
    cand_words = words(obj)
    print(f"# candidate {len(cand_words)} B  retail {len(retail_words)} B  "
          f"delta {(len(cand_words) - len(retail_words)) // 4:+d} words", file=sys.stderr)

    cstream = annotate(window(disasm(obj), lo_i, hi_i), obj)
    if not args.side_by_side:
        for line in cstream:
            print(line)
    else:
        rstream = annotate(window(disasm(retail), lo_i, hi_i), retail)
        rmap = {}
        for line in rstream:
            head = line.strip().split("\t")[0].strip().rstrip(":")
            try:
                rmap[int(head, 16)] = line
            except ValueError:
                pass
        for line in cstream:
            head = line.strip().split("\t")[0].strip().rstrip(":")
            try:
                off = int(head, 16)
            except ValueError:
                continue
            r = rmap.pop(off, None)
            print(f"{line:<52} | {r.strip() if r else ''}")
        for off in sorted(rmap):
            print(f"{'':<52} | {rmap[off].strip()}")

    if args.keep_object:
        print(f"# object {obj}", file=sys.stderr)
    else:
        for p in tmpdir.glob("*"):
            p.unlink()
        tmpdir.rmdir()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
