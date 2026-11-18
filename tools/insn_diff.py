#!/usr/bin/env python3
"""Instruction-level blame: show the candidate's and retail's instructions side by side.

A match percentage tells you *how much* is wrong; it never tells you *which line of C* to change.
Every wave was building its own disassembly differ to answer that, so it lives here now: align the
two `.text` sections word by word and print the first N places they diverge, with both sides'
instructions and the byte offset.

    python3 tools/insn_diff.py --unit main:fn_8015B408 --source src/GF7E01/fn_8015B408.c
    python3 tools/insn_diff.py --unit main:fn_8015B408 --source src/GF7E01/fn_8015B408.c
    python3 tools/insn_diff.py --candidate build/scratch/x.o --unit mbg0:fn_19_8580

Retail split objects live at `build/GF7E01/[<module>/]obj/<unit>.o` (match.RETAIL_OBJ_DOC):
`build/GF7E01/obj/` is main's layout only, so a REL unit needs its module in the path or
`--unit` (which resolves it through match.unit_paths).
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import args as _args  # noqa: E402

try:  # capstone gives readable operands; objdump is the fallback
    from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
except Exception:  # pragma: no cover - optional dependency
    Cs = None


def _text(obj: Path) -> bytes:
    # `instructions()` takes a path like the rest of the module, and half the callers pass a
    # `str` (they get it from a JSON tool result).  `diff()` was hardened for that in lane161
    # but the lower-level helper was not, so `instructions(str)` raised
    # `AttributeError: 'str' object has no attribute 'read_bytes'` - a harness defect.
    return M.section_bytes(Path(obj)).get(".text", b"")


def _capstone(code: bytes) -> list[str]:
    mode = CS_MODE_32 | CS_MODE_BIG_ENDIAN
    # Paired-single opcodes (psq_l/psq_st/ps_*) are only decoded with the PS extension;
    # without it capstone reports VMX128 mnemonics (xxsel/xvtstdcdp) for retail's psq_st,
    # which classified a real match as 'semantic' (mid35).
    mode |= getattr(__import__("capstone"), "CS_MODE_PS", 0)
    md = Cs(CS_ARCH_PPC, mode)
    md.detail = False
    md.skipdata = True
    return [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(code, 0)]


def _objdump(obj: Path) -> list[str]:
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        if ":\t" not in line:
            continue
        rows.append(line.split("\t", 1)[1].strip())
    return rows


def _reloc_symbols(obj: Path) -> dict[int, str]:
    """Word index -> the SYMBOL NAME a relocation rides there.

    DEFECT #1064: the instruction text deliberately shows `@reloc` instead of the symbol (a
    private pool `@N` and a split `lbl_...` can name the same address, so using names in the
    TEXT would make equal instructions look different everywhere). But then "which constant is
    this address?" - the question that decides whether retail materialises `lis+addi` for a
    POOL symbol or folds the displacement - needed a hand-written ELF reader. Keep the text
    neutral, and expose the names HERE, keyed by word index.
    """
    out: dict[int, str] = {}
    try:
        from w_del_word_fix import symtab  # noqa: PLC0415
        from w_jt5_reg_alias import Elf  # noqa: PLC0415
        elf = Elf(obj)
        names = symtab(elf)
        for r in elf.relocs():
            sym = names[r["sym"]] if r["sym"] < len(names) else ""
            if sym:
                add = r.get("addend") or 0
                out[r["offset"] // 4] = sym + (f"{add:+#x}" if add else "")
    except Exception:  # noqa: BLE001 - display only
        return {}
    return out


def _reloc_immediates(obj: Path) -> dict[int, str]:
    """Word index -> the symbol a relocation rides there (with its addend).

    A relocated displacement disassembles as `0` (`lis r3, 0`, `lwz r3, 0(r4)`), which hides the
    whole lis/addi-vs-lwz difference a lane is looking for (defect #329).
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
            # A PLACEHOLDER, not the symbol: candidate and retail often carry different names
            # for the same address (a private pool @N vs the split lbl_...), and using the name
            # would make two equal instructions differ everywhere. `@reloc` says "a relocation
            # rides here" so the `0` is not mistaken for a literal, and reloc_diff names it.
            add = r.get("addend") or 0
            out[r["offset"] // 4] = "@reloc" + (f"{add:+#x}" if add else "")
    except Exception:  # noqa: BLE001 - display only
        return {}
    return out


def _fold_flags(argv: list[str]) -> list[str]:
    """Collect every token after `--flags` into one value, up to the next known option.

    A flagset is a list of argv tokens whose VALUES also matter (`-sdata 0`), and argparse can
    take neither a leading `-` nor a bare `0` as the value of `--flags` (lane189 #573).
    """
    known = {"--unit", "--source", "--candidate", "--retail", "--compiler", "--flags",
             "--limit", "--align"}
    out: list[str] = []
    i = 0
    while i < len(argv):
        if argv[i] == "--flags":
            vals: list[str] = []
            j = i + 1
            while j < len(argv) and not (argv[j].startswith("--") and argv[j] in known):
                vals.append(argv[j])
                j += 1
            out.append("--flags=" + " ".join(vals) if vals else "--flags")
            i = j
            continue
        out.append(argv[i])
        i += 1
    return out


def instructions(obj: Path) -> list[str]:
    code = _text(obj)
    rows = _capstone(code) if Cs is not None else _objdump(obj)
    rel = _reloc_immediates(obj)
    if rel:
        import re as _re  # noqa: PLC0415
        for i, sym in rel.items():
            if not 0 <= i < len(rows):
                continue
            _mn = rows[i].split()[0] if rows[i].split() else ""
            if _mn in ("bl", "b", "ba", "bla"):
                # A relocated branch's displacement is 0, so capstone prints the instruction's
                # OWN address as the target: `bl 0x2ac` at 0x2ac reads as a recursive call and
                # sent a lane to diagnose one (lane185 #555). Name the relocation instead.
                rows[i] = f"{_mn} {sym}"
                continue
            # The relocated displacement is the `0` operand capstone prints.
            rows[i] = _re.sub(r"(?<=, )0(?=\(|$)", sym, rows[i], count=1)
    return rows


def measure_source(unit: str, source: str, compiler: str | None, flags: list[str] | None,
                   post: str = "") -> dict:
    """Compile a candidate the way an install would: registered recipe, post chain, score.

    `insn_diff` used to call `M.build` directly with its own flags. On
    `main:auto_fn_800A51E0_text` that reported 100.00 % while `unit_sections.py` reported
    86.96 % and relocations differed, because the two tools were measuring two different
    objects: no exceptions retry, no module flags, no build post chain.
    """
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    return prepare_candidate(unit, source, compiler, flags, post)


def diff(candidate: Path, retail: Path, limit: int = 25) -> dict:
    """Word-aligned comparison; returns every diverging index with both sides.

    Paths may be `str`: the CLI and every other tool pass strings, so `diff()` raising
    `AttributeError: 'str' object has no attribute 'read_bytes'` on the obvious call was a
    harness defect, not a refusal (lane161 #452).

    `text_pct` is a diagnostic, never a verdict. `installable` is the verdict: identical
    `.text`, same size, equal relocations and an identical section map (NOBITS size and
    layout included). A tool whose 100 % does not mean that is a tool that lies to a drain.
    """
    candidate, retail = Path(candidate), Path(retail)
    a, b = _text(candidate), _text(retail)
    ia, ib = instructions(candidate), instructions(retail)
    # The denominator is the LONGER side, and a word with no counterpart on the other side
    # counts as differing. Scoring over `min(len(a), len(b))` made a one-instruction stub
    # (`blr`, 4 bytes) score 100.00 % against a 164-byte function, because the single shared
    # word matched and the 40 retail words it never emitted were outside the comparison. A
    # percentage that is 100 for a body which cannot install is worse than no percentage: it
    # topped every "best body" ranking in the project for short units.
    words = max(len(a), len(b)) // 4

    def _missing(i: int) -> bool:
        return i * 4 + 4 > len(a) or i * 4 + 4 > len(b)

    _rsym = {"candidate": _reloc_symbols(candidate), "retail": _reloc_symbols(retail)}
    bad = [i for i in range(words)
           if _missing(i) or a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4]]
    rows = []
    pairing = "positional"
    if len(a) == len(b):
        for i in bad[:limit]:
            rows.append({
                "offset": f"0x{i * 4:03X}",
                "retail": ib[i] if i < len(ib) else "",
                "offset_space": "retail",
                "candidate_offset": f"0x{i * 4:03X}",
                "candidate": ia[i] if i < len(ia) else "",
                "retail_bytes": b[i * 4:i * 4 + 4].hex(),
                "candidate_bytes": a[i * 4:i * 4 + 4].hex(),
            })
    else:
        # Positional pairing is the SCORING rule, but it is a terrible listing: one inserted
        # word makes every later pair "differ" and a one-word delta printed ~90 rows (lane145
        # #384). Align the streams for the listing; difference_count/text_pct stay positional
        # so the score keeps meaning "can this install".
        import difflib as _dl  # noqa: PLC0415
        aw = [a[k:k + 4] for k in range(0, len(a), 4)]
        bw = [b[k:k + 4] for k in range(0, len(b), 4)]
        sm = _dl.SequenceMatcher(None, aw, bw, autojunk=False)
        pairing = "sequence-aligned (sizes differ; difference_count is positional)"
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                continue
            if tag == "replace":
                # A replace block can have DIFFERENT lengths on the two sides. Walking
                # `max(i2-i1, j2-j1)` therefore ran past the block's own retail range and
                # emitted offsets that belong to the NEXT opcode, so one retail offset named
                # two candidate words and a consumer keying rows by offset lost one (lane162
                # #456: 0x18C and 0x190 each appeared twice, with different candidates). Only
                # the paired part is a substitution; the leftovers are one-sided rows.
                paired = min(i2 - i1, j2 - j1)
                for k in range(paired):
                    ci, ri = i1 + k, j1 + k
                    rows.append({
                        "offset": f"0x{ri * 4:03X}",
                        "offset_space": "retail",
                        "candidate_offset": f"0x{ci * 4:03X}",
                        "retail": ib[ri] if ri < len(ib) else "",
                        "candidate": ia[ci] if ci < len(ia) else "",
                        "retail_bytes": bw[ri].hex() if ri < len(bw) else "",
                        "candidate_bytes": aw[ci].hex() if ci < len(aw) else "",
                        "kind": "substituted",
                    })
                    if len(rows) >= limit:
                        break
                for k in range(paired, i2 - i1):     # extra candidate words
                    ci = i1 + k
                    rows.append({"offset": f"0x{ci * 4:03X}", "offset_space": "candidate",
                                 "candidate_offset": f"0x{ci * 4:03X}", "retail": "",
                                 "candidate": ia[ci] if ci < len(ia) else "",
                                 "retail_bytes": "", "candidate_bytes": aw[ci].hex(),
                                 "kind": "candidate-only"})
                for k in range(paired, j2 - j1):     # extra retail words
                    ri = j1 + k
                    rows.append({"offset": f"0x{ri * 4:03X}", "offset_space": "retail",
                                 "candidate_offset": None,
                                 "retail": ib[ri] if ri < len(ib) else "",
                                 "candidate": "", "retail_bytes": bw[ri].hex(),
                                 "candidate_bytes": "", "kind": "retail-only"})
            elif tag == "delete":       # candidate-only words
                for k in range(i1, i2):
                    # The two listing passes use DIFFERENT coordinate spaces: a substituted
                    # word is named by its RETAIL offset, a candidate-only word by its
                    # CANDIDATE offset. Writing both into `offset` made one number name two
                    # instructions, so a consumer keying rows by offset silently lost one
                    # (lane162 #456: 0x18C and 0x190 each appeared twice). `offset_space`
                    # says which space an offset is in.
                    rows.append({"offset": f"0x{k * 4:03X}", "offset_space": "candidate",
                                 "candidate_offset": f"0x{k * 4:03X}", "retail": "",
                                 "candidate": ia[k] if k < len(ia) else "",
                                 "retail_bytes": "", "candidate_bytes": aw[k].hex(),
                                 "kind": "candidate-only"})
                    if len(rows) >= limit:
                        break
            else:                        # retail-only words (an insertion)
                for k in range(j1, j2):
                    rows.append({"offset": f"0x{k * 4:03X}", "offset_space": "retail",
                                 "candidate_offset": None,
                                 "retail": ib[k] if k < len(ib) else "",
                                 "candidate": "", "retail_bytes": bw[k].hex(),
                                 "candidate_bytes": "", "kind": "retail-only"})
                    if len(rows) >= limit:
                        break
            if len(rows) >= limit:
                break
    rel_a = M.relocations(candidate).get(".text", [])
    rel_b = M.relocations(retail).get(".text", [])
    rel_delta = [f"want {x} got {y}" for x, y in zip(sorted(rel_b), sorted(rel_a)) if x != y]
    try:
        sections_equal = M.section_map(candidate) == M.section_map(retail)
    except Exception:  # noqa: BLE001 - an unreadable object is not a match
        sections_equal = False
    size_match = len(a) == len(b)
    reloc_equal = rel_a == rel_b
    return {
        "retail_bytes": len(b),
        "candidate_bytes": len(a),
        "size_match": size_match,
        "difference_count": len(bad),
        "text_pct": round(100.0 * (words - len(bad)) / words, 2) if words else 0.0,
        "relocations_equal": reloc_equal,
        "sections_equal": sections_equal,
        "installable": bool(size_match and not bad and reloc_equal and sections_equal),
        "first_differences": rows,
        "pairing": pairing,
        "offsets_means": ("`offset` is in the space named by `offset_space`: retail for a "
                          "substituted/retail-only word, candidate for a candidate-only word "
                          "(they are different address spaces; the same number can name an "
                          "instruction in each, so key rows by (offset_space, offset))"),
        "row_key": "(offset_space, offset)",
        "relocation_deltas": rel_delta[:limit],
        # DEFECT #1064: the WORD -> SYMBOL map, limited to the differing words so the payload
        # stays small. Answers "which constant is this address" without a hand-written ELF
        # reader; the instruction text keeps its neutral `@reloc` placeholder.
        "reloc_symbols": {
            "candidate": {i * 4: _rsym["candidate"][i] for i in bad
                          if i in _rsym["candidate"]},
            "retail": {i * 4: _rsym["retail"][i] for i in bad if i in _rsym["retail"]},
        },
        "reloc_symbols_means": ("word byte offset -> the symbol name that relocation rides "
                                "there, for DIFFERING words only; the row text shows `@reloc` "
                                "because candidates and retail often give one address "
                                "different names"),
        "notes": [] if Cs is not None else ["capstone is not installed; operands come from objdump"],
    }


def align(candidate: Path, retail: Path, context: int = 3) -> str:
    """Sequence-align the two instruction streams and print the edits, in unified-diff form.

    `diff` compares word k with word k, which is the scoring rule but a terrible debugging
    rule: one missing instruction makes every later word "wrong" and a 96%-correct body
    measures 2%. Alignment answers the question a wave actually has — which instruction is
    missing, which is extra, which is substituted — without pretending the score changed.
    """
    import difflib  # noqa: PLC0415

    ia, ib = instructions(candidate), instructions(retail)
    sm = difflib.SequenceMatcher(a=ia, b=ib, autojunk=False)
    out: list[str] = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        lo_r, hi_r = max(0, j1 - context), min(len(ib), j2 + context)
        out.append(f"@@ retail[{j1}:{j2}] candidate[{i1}:{i2}] {tag}")
        for k in range(lo_r, j1):
            out.append(f"   {k * 4:04X}  R {ib[k]}")
        for k in range(j1, j2):
            out.append(f"   {k * 4:04X}  R {ib[k]}")
        for k in range(i1, i2):
            out.append(f"   {k * 4:04X}  C {ia[k]}")
        for k in range(j2, hi_r):
            out.append(f"   {k * 4:04X}  R {ib[k]}")
    return "\n".join(out) or "identical instruction streams"



def _take_positional(args, tok: str) -> None:
    """Route a bare path to --source or --candidate (defect #1131)."""
    low = tok.lower()
    if low.endswith((".c", ".cp", ".cpp", ".cc", ".cxx")):
        if not args.source:
            args.source = tok
            return
    elif not args.candidate:
        args.candidate = tok
        return
    if not args.source:
        args.source = tok
    elif not args.candidate:
        args.candidate = tok
    else:
        print(f"insn_diff: ignoring unexpected argument {tok!r}", file=sys.stderr)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", help="module:unit whose retail object is the reference")
    ap.add_argument("--source", help="C source to compile first (uses the unit's registered compiler)")
    ap.add_argument("--candidate", help="already-built candidate object")
    ap.add_argument("--retail", help="retail object (defaults to the unit's split object)")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", nargs="*")
    ap.add_argument("--limit", type=int, default=25)
    ap.add_argument("--align", action="store_true",
                    help="print a sequence alignment of the two instruction streams "
                         "instead of the word-index diff")
    # A flagset is a LIST of argv tokens, and every token after `--flags` starts with `-`, so
    # argparse hands them back as unknown options rather than as the value of `--flags`
    # (`--flags -O4,p -sdata 0 ...` mangled into `-O` and lost the rest - lane189 #573). Take
    # the unknown tokens as the rest of the flagset instead of pre-joining only the first one.
    # DEFECT #1131: the usage line advertises a positional source, but only --source was read,
    # so `insn_diff.py body.c --unit X` answered "ignoring unexpected argument" and then "need
    # --source or --candidate". A bare path is unambiguous: a source if it has a C/C++ suffix
    # (or --source is unset), otherwise a candidate object.
    ap.add_argument("paths", nargs="*", help="[source] [candidate.o]")
    args, unknown = ap.parse_known_args(_fold_flags(argv))
    if args.flags:
        args.flags = [tok for f in args.flags for tok in f.split()]
    for tok in unknown:
        if tok.startswith("-"):
            args.flags = [*(args.flags or []), tok]
        else:
            _take_positional(args, tok)
    for tok in list(args.paths or []):
        _take_positional(args, tok)

    retail = Path(args.retail) if args.retail else None
    if args.unit:
        module, _, stem = args.unit.rpartition(":")
        if not stem:
            module, stem = "main", args.unit
        retail = retail or M.unit_paths(module, stem)["retail"]
    if retail is None:
        raise SystemExit("need --retail or --unit")
    candidate = Path(args.candidate) if args.candidate else None
    score = None
    if args.source:
        if not args.unit:
            raise SystemExit("--source needs --unit: the installer recipe is per unit")
        out = measure_source(args.unit, args.source, args.compiler, args.flags)
        if not out.get("built"):
            print((out.get("error") or "candidate did not compile")[-1200:], file=sys.stderr)
            return 1
        candidate = Path(out["obj"])
        score = out.get("score") or {}
    if candidate is None:
        raise SystemExit("need --source or --candidate")
    if args.align:
        print(align(candidate, retail))
        return 0
    result = diff(candidate, retail, args.limit)
    if score is not None:
        # The installer's own verdict outranks this tool's text comparison: a source that
        # measures 100 % of the words but is refused on relocations or sections is not a match.
        result["installer_score_ok"] = bool(score.get("ok"))
        result["installer_sections"] = score.get("sections")
        result["installable"] = bool(result["installable"] and score.get("ok")
                                     and score.get("reloc_equal") is not False
                                     and not score.get("extra_sections"))
    print(json.dumps(result, indent=1))
    return 0 if result["installable"] else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
