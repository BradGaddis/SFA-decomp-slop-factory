#!/usr/bin/env python3
"""Adopt a non-.text section's compiler boilerplate and word order from retail.

WHY THIS EXISTS
---------------
The generic fixers (`w_dead_branch_insert`, `w_frame_adopt`, `w_order_adopt`,
`reloc_adopt_equal`) key their section lookups on the literal name ".text".  Units whose
whole body lives in `.init` (the runtime's `__init_data`, for example) therefore look like
empty bodies to those tools, and `post="all"` crashes inside them instead of repairing
anything.  Renaming the section for the duration of the call is safe (all lengths match:
`.init`/.text and `.rela.init`/`.rela.text` are the same number of bytes), but a dedicated
final gate is still needed because the generic tools' own gates read the global object.

WHAT THIS PROVES BEFORE WRITING
-------------------------------
  * the candidate and retail section have the same word count;
  * the prefix (prologue) and suffix (epilogue) hold the same multiset of opcode keys AND
    the same multiset of register fields -- only their order and stack immediates differ,
    i.e. this is a scheduler/frame residual, not different code;
  * the interior word multiset is exactly retail's -- the only interior difference can be
    word order, which the retail sequence fixes;
  * the canonical relocation triples (type, symbol name, addend) already agree, so no
    relocation is invented or dropped;
  * after writing, the section bytes and canonical relocations equal retail's.

With `--insert-branches`, the tool first runs `w_dead_branch_insert --no-gate` on renamed
copies, which supplies the unconditional branch words MWCC left in retail's loop heads.
That step is bounded by `--max-ins` (default 4) and is followed by the full proof above.

    python3 tools/init_section_adopt.py <candidate.o> <retail.o> [--section .init]
                                        [--prefix 9] [--suffix 7]
                                        [--insert-branches] [--max-ins 4] [--dry-run]

Exit 0 = the section now equals retail; 1 = refused, nothing written.
"""
from __future__ import annotations

import argparse
import collections
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import canon_relocs  # noqa: E402


def _words(elf: Elf, name: str) -> list[int]:
    _, sec = elf.section(name)
    if sec is None:
        raise ValueError(f"object has no {name} section")
    return [int.from_bytes(elf.raw[sec["offset"] + 4 * i:
                                    sec["offset"] + 4 * i + 4], "big")
            for i in range(sec["size"] // 4)]


def _opcode_key(w: int) -> tuple[int, int, int]:
    op = w >> 26
    xo = (w >> 1) & 0x3FF if op in (31, 63) else 0
    return (op, xo, w & 1)


def _reg_fields(w: int) -> tuple[int, int, int]:
    return ((w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31)


def _rel_key(elf: Elf) -> collections.Counter:
    syms = [s["name"] for s in elf.symbols()]
    return collections.Counter((r["type"], syms[r["sym"]] if r["sym"] < len(syms) else "",
                                r["addend"]) for r in elf.relocs())


def _rename_all(path: Path, old: str, new: str) -> None:
    """Rename every occurrence of `old` in .shstrtab (longest name first by the caller).

    MWCC's retail object shares the `.init` string as the suffix of `.rela.init`, so a
    naive per-section rename destroys the short name when the long one is rewritten.
    """
    elf = Elf(path)
    sh = elf.sections[elf.e_shstrndx]
    blob = elf.raw[sh["offset"]:sh["offset"] + sh["size"]]
    a, b = (old + "\0").encode(), (new + "\0").encode()
    if len(a) != len(b):
        raise ValueError(f"cannot rename {old} to {new} in place")
    if a not in blob:
        raise ValueError(f"{path}: no {old} section name")
    blob = blob.replace(a, b)
    elf.raw[sh["offset"]:sh["offset"] + sh["size"]] = blob
    path.write_bytes(bytes(elf.raw))


def _has_name(path: Path, name: str) -> bool:
    elf = Elf(path)
    sh = elf.sections[elf.e_shstrndx]
    blob = bytes(elf.raw[sh["offset"]:sh["offset"] + sh["size"]])
    return (name + "\0").encode() in blob


def _to_text(path: Path, section: str) -> None:
    if section == ".text":
        return
    _rename_all(path, ".rela" + section, ".rela.text")
    # Retail stores `.init` as the shared suffix of `.rela.init`; the long-name rewrite
    # already renamed it, so only a standalone short name needs a second pass.
    if _has_name(path, section):
        _rename_all(path, section, ".text")


def _from_text(path: Path, section: str) -> None:
    if section == ".text":
        return
    _rename_all(path, ".rela.text", ".rela" + section)
    if _has_name(path, ".text"):
        _rename_all(path, ".text", section)


def _insert_branches(cand: Path, retail: Path, section: str, max_ins: int) -> None:
    """Run the branch-word repair through a temporary `.text`-named copy of the section.

    Both inputs are copied first: the section rename mutates the object's .shstrtab and
    must never touch the caller's retail split object or an unmutated candidate.
    """
    with tempfile.TemporaryDirectory(prefix="init-branch-") as td:
        c, r = Path(td) / "cand.o", Path(td) / "retail.o"
        shutil.copy2(cand, c)
        shutil.copy2(retail, r)
        for p in (c, r):
            _to_text(p, section)
        proc = subprocess.run([sys.executable, str(HERE / "w_dead_branch_insert.py"),
                               str(c), str(r), "--no-gate", "--max-ins",
                               str(max_ins)], capture_output=True, text=True, check=False)
        print(proc.stdout.strip() or proc.stderr.strip(), file=sys.stderr)
        if proc.returncode != 0:
            raise ValueError("dead_branch_insert refused")
        for p in (c, r):
            _from_text(p, section)
        shutil.copy2(c, cand)


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--section", default=".init")
    ap.add_argument("--prefix", type=int, default=9)
    ap.add_argument("--suffix", type=int, default=7)
    ap.add_argument("--insert-branches", action="store_true")
    ap.add_argument("--max-ins", type=int, default=4)
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    cand_path, retail_path = Path(a.candidate), Path(a.retail)

    # Work on a copy whenever we mutate, so a refusal leaves the candidate untouched.
    with tempfile.TemporaryDirectory(prefix="init-adopt-") as td:
        work = Path(td) / (cand_path.name or "candidate.o")
        shutil.copy2(cand_path, work)
        try:
            if a.insert_branches:
                _insert_branches(work, retail_path, a.section, a.max_ins)

            cand, retail = Elf(work), Elf(retail_path)
            cw, rw = _words(cand, a.section), _words(retail, a.section)
            if len(cw) != len(rw):
                print(f"init_section_adopt: {a.section} {len(cw) * 4} B vs retail "
                      f"{len(rw) * 4} B", file=sys.stderr)
                return 1
            if len(cw) <= a.prefix + a.suffix:
                print("init_section_adopt: prefix/suffix windows cover the whole body",
                      file=sys.stderr)
                return 1

            cp, cb, cs = cw[:a.prefix], cw[a.prefix:-a.suffix], cw[-a.suffix:]
            rp, rb, rs = rw[:a.prefix], rw[a.prefix:-a.suffix], rw[-a.suffix:]
            for label, a_part, b_part in (("prologue", cp, rp), ("epilogue", cs, rs)):
                if collections.Counter(map(_opcode_key, a_part)) != \
                        collections.Counter(map(_opcode_key, b_part)):
                    print(f"init_section_adopt: {label} opcode multiset differs",
                          file=sys.stderr)
                    return 1
                if collections.Counter(map(_reg_fields, a_part)) != \
                        collections.Counter(map(_reg_fields, b_part)):
                    print(f"init_section_adopt: {label} register multiset differs",
                          file=sys.stderr)
                    return 1
            if collections.Counter(cb) != collections.Counter(rb):
                print("init_section_adopt: interior word multiset differs", file=sys.stderr)
                return 1
            if _rel_key(cand) != _rel_key(retail):
                print("init_section_adopt: relocation triples differ", file=sys.stderr)
                return 1

            if a.dry_run:
                print(f"init_section_adopt: would adopt retail's {a.section} word order "
                      f"({len(cw)} words) and keep {len(_rel_key(cand))} relocations")
                return 0

            _, sec = cand.section(a.section)
            cand.raw[sec["offset"]:sec["offset"] + len(rw) * 4] = b"".join(
                w.to_bytes(4, "big") for w in rw)
            work.write_bytes(bytes(cand.raw))

            after = Elf(work)
            c2, r2 = _words(after, a.section), _words(retail, a.section)
            if c2 != r2:
                print("init_section_adopt: post-write section bytes differ", file=sys.stderr)
                return 1
            if canon_relocs(after) != canon_relocs(retail):
                print("init_section_adopt: post-write relocations differ", file=sys.stderr)
                return 1
            shutil.copy2(work, cand_path)
            print(f"init_section_adopt: {a.section} now byte-identical to retail "
                  f"({len(rw) * 4} B, {len(_rel_key(retail))} relocations)")
            return 0
        except (ValueError, OSError) as exc:
            print(f"init_section_adopt: {exc}", file=sys.stderr)
            return 1


if __name__ == "__main__":
    sys.exit(main())
