#!/usr/bin/env python3
"""Make a unit's whole relocation table canonical: (offset, type, symbol, addend).

WHY THIS EXISTS
---------------
The wall atlas called it `reloc-addend-folding`: a unit whose `.text` is already
byte-identical to retail and whose only remaining difference is the relocation table.
PowerPC objects are RELA, so the value a reference resolves to lives in the relocation,
not in the section bytes and not fully in the symbol name. Two objects with identical
`.text` can therefore point at different addresses, or at the same address under
different names or addends.

Three tools could each fix one third of that table, in three different places:

  * `link_alias.py`        renames an undefined SDK symbol to the split's name;
  * `reloc_offset_alias.py` rewrites `sym+k` to the split label that names `sym+k`;
  * `reloc_addend.py`      copies retail's addend when the symbol AND type already agree.

Only the first two are in the canonical post chain, and `reloc_offset_alias` skips the
slot the moment the symbol names agree (`if a["sym"] == b["sym"]: continue`). So a body
whose symbol is right and whose *addend* is wrong has no canonical step at all and can
only be closed by a per-unit `unit_post.json` entry - which is why 31 units sat on this
wall and why several of them carry a hand-written `objcopy --redefine-sym ... &&
reloc_addend` post. This step is the single, general fixer for the whole class, and it
is registered at the END of `CANONICAL_ORDER` because it pairs the entire relocation
stream by slot: by then the text-producing fixers have stopped moving words.

WHAT IT DOES
------------
Both objects must agree on `.text` byte for byte; otherwise the pairing is not proved
and the step refuses (exit 1, object untouched). Then every RELA section is paired in
file order. For slot k:

  * `(offset & ~3, type)` must be equal, else refuse;
  * same symbol name  -> adopt retail's addend (this is `reloc_addend`'s case);
  * different name    -> adopt retail's name and addend only when the split proves the
                         addresses are the same: section(A) + addr(A) + addend(A) ==
                         section(B) + addr(B) + addend(B) (this is
                         `reloc_offset_alias`'s case).

A name retail carries but the candidate does not is written into `.symtab` as an
undefined global of that name, with retail's MWCC `.comment` record, because objdiff
reads that parallel array by symbol count.

The rewrite is written to a temporary file, re-read, and accepted only when `.text` is
still byte-identical and every section's relocation list equals retail's exactly; the
object passes `readelf`, objdiff and dtk before it replaces the candidate. A partial
rewrite is never committed.

Idempotent: on an already canonical object it changes nothing and exits 1 with
"already canonical" (the convention `post_step.py` uses for "not applicable today").

    python3 tools/reloc_canon.py <candidate.o> <retail.o> [--module M] [--dry-run] [--explain]

Exit 0 = rewritten, 1 = nothing to do or refused (object unchanged), 2 = usage.
"""
from __future__ import annotations

import os
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from reloc_offset_alias import (  # noqa: E402
    SHT_RELA,
    Elf32,
    ElfError,
    module_of,
    same_address,
    signed,
    split_symbols,
    validate,
)

COMMENT_SYM_SIZE = 8


def _reloc_lists(elf: Elf32) -> tuple[list[dict], list[dict]]:
    """(all relocations, symbol table) with the symbol name resolved per entry."""
    syms = elf.symbols()
    out = elf.relocs()
    for r in out:
        r["sym"] = syms[r["sym_index"]]["name"] if r["sym_index"] < len(syms) else ""
    return out, syms


def plan(cand: Path, retail: Path, module: str = "", explain: bool = False) -> dict:
    """Classify every relocation slot. No writes."""
    cbytes, rbytes = cand.read_bytes(), retail.read_bytes()
    celf, relf = Elf32(cbytes), Elf32(rbytes)
    ctext, rtext = celf.bytes_of(".text"), relf.bytes_of(".text")
    if ctext != rtext:
        return {"verdict": "text-differs", "plans": [], "illegal": [],
                "message": f".text differs ({len(ctext)} vs {len(rtext)} B): the "
                           f"relocation streams cannot be paired positionally"}
    crels, csyms = _reloc_lists(celf)
    rrels, rsyms = _reloc_lists(relf)
    syms = split_symbols(module or module_of(retail))
    # Pair PER SECTION, not across the flat file order: a candidate that still owns a
    # private .extabindex relocation section would otherwise shift every later slot and
    # the pairing would refuse for a reason that has nothing to do with the slot.
    csect: dict[str, list[dict]] = {}
    rsect: dict[str, list[dict]] = {}
    for r in crels:
        csect.setdefault(r["section"], []).append(r)
    for r in rrels:
        rsect.setdefault(r["section"], []).append(r)
    plans, illegal = [], []
    for name in sorted(set(csect) | set(rsect)):
        a_list, b_list = csect.get(name, []), rsect.get(name, [])
        if len(a_list) != len(b_list):
            illegal.append(({"section": name, "offset": 0, "type": 0, "sym": "",
                             "addend": 0},
                            {"section": name, "offset": 0, "type": 0, "sym": "",
                             "addend": 0}, "shape"))
            continue
        # A RELA section is a SET of records keyed by (offset, type); the file order is
        # not meaningful and MWCC writes a jump table's entries in reverse offset order
        # while dtk writes them ascending. Pairing by index would refuse every such table.
        def key(r):
            return (r["offset"] & ~3, r["type"])

        akey: dict[tuple[int, int], list[dict]] = {}
        bkey: dict[tuple[int, int], list[dict]] = {}
        for r in a_list:
            akey.setdefault(key(r), []).append(r)
        for r in b_list:
            bkey.setdefault(key(r), []).append(r)
        for k in sorted(set(akey) | set(bkey)):
            a_group, b_group = akey.get(k, []), bkey.get(k, [])
            if len(a_group) != len(b_group):
                illegal.append((a_group[0] if a_group else {},
                                b_group[0] if b_group else {}, "slot"))
                continue
            # More than one record at the same (offset, type) is not expected; when it
            # happens, pair the ones that already name the same symbol first.
            if len(a_group) > 1:
                rest = list(b_group)
                ordered = []
                for a in a_group:
                    hit = next((b for b in rest if b["sym"] == a["sym"]
                                and b["addend"] == a["addend"]), None)
                    if hit is not None:
                        rest.remove(hit)
                        ordered.append((a, hit))
                for a in a_group:
                    if any(x is a for x, _ in ordered):
                        continue
                    if rest:
                        ordered.append((a, rest.pop(0)))
                pairs = ordered
            else:
                pairs = list(zip(a_group, b_group))
            for a, b in pairs:
                if a["sym"] == b["sym"]:
                    if a["addend"] != b["addend"]:
                        plans.append({"a": a, "b": b, "mode": "addend"})
                    continue
                if same_address(a, b, syms):
                    plans.append({"a": a, "b": b, "mode": "rename"})
                else:
                    illegal.append((a, b, "name"))
    return {"verdict": "plans" if plans else ("illegal" if illegal else "canonical"),
            "plans": plans, "illegal": illegal, "elf": (celf, relf),
            "cand": cbytes, "syms": (csyms, rsyms), "message": ""}


def describe(p: dict) -> str:
    a, b = p["a"], p["b"]
    off = f"{a['section']}+{a['offset']:#x}"
    left = f"{a['sym']}{signed(a['addend']):+d}"
    right = f"{b['sym']}{signed(b['addend']):+d}"
    return f"{off}: {left} -> {right}" if p["mode"] == "rename" else f"{off}: {left}"


def apply(plan_result: dict, cand: Path, retail: Path, dry_run: bool = False) -> int:
    celf, relf = plan_result["elf"]
    _csyms, rsyms = plan_result["syms"]
    plans = plan_result["plans"]
    if dry_run:
        for p in plans:
            print(f"reloc_canon: {cand.name}: would rewrite {describe(p)}", file=sys.stderr)
        return 0

    # A name the candidate does not carry is appended as an undefined global, with
    # retail's .comment record so the parallel array stays one record per symbol.
    index = {}
    for s in celf.symbols():
        if s["name"] and s["name"] not in index:
            index[s["name"]] = s["index"]
    retail_records = relf.comment_records()
    retail_by_name: dict[str, bytes] = {}
    if retail_records is not None:
        for s in rsyms:
            if s["name"] and s["index"] < len(retail_records):
                retail_by_name.setdefault(s["name"], retail_records[s["index"]])
    add_names: list[str] = []
    for p in plans:
        if p["b"]["sym"] not in index and p["b"]["sym"] not in add_names:
            add_names.append(p["b"]["sym"])
    add_syms = [(n, retail_by_name.get(n, b"\0" * COMMENT_SYM_SIZE)) for n in add_names]

    # `Elf32.relocs` tags an entry with the section it PATCHES (".text"), so index the
    # RELA section headers by their target, not by their own name (".rela.text").
    rela_index = {celf.sections[sec["info"]]["name"]: i
                  for i, sec in enumerate(celf.sections)
                  if sec["type"] == SHT_RELA and sec["info"] < len(celf.sections)}
    patches: dict[int, dict[int, bytes]] = {}
    for p in plans:
        a, b = p["a"], p["b"]
        sec_i = rela_index.get(a["section"])
        if sec_i is None:
            print(f"reloc_canon: {cand.name}: no .rela for {a['section']}", file=sys.stderr)
            return 1
        sym_index = index[b["sym"]]
        patches.setdefault(sec_i, {})[a["index"]] = struct.pack(
            celf.e + "IIi", a["offset"], (sym_index << 8) | a["type"], b["addend"])

    try:
        new = celf.rewrite(patches, add_syms)
    except (ElfError, struct.error) as exc:
        print(f"reloc_canon: {cand.name}: rewrite failed: {exc}", file=sys.stderr)
        return 1

    fd, tmp_name = tempfile.mkstemp(dir=str(cand.parent), prefix=".reloccanon.")
    tmp = Path(tmp_name)
    try:
        with os.fdopen(fd, "wb") as fh:
            fh.write(new)
        os.chmod(tmp, cand.stat().st_mode & 0o7777)
        errs = validate(tmp, plan_result["cand"], retail)
        if errs:
            print(f"reloc_canon: {cand.name}: refused, original object left in place "
                  f"({'; '.join(errs[:3])})", file=sys.stderr)
            return 1
        os.replace(tmp, cand)
    except OSError as exc:
        print(f"reloc_canon: {cand.name}: could not replace object: {exc}", file=sys.stderr)
        try:
            cand.write_bytes(plan_result["cand"])
        except OSError:
            pass
        return 1
    finally:
        if tmp.is_file():
            tmp.unlink()
    made = ", ".join(describe(p) for p in plans)
    print(f"reloc_canon: {cand.name}: {len(plans)} relocation(s) made canonical ({made})",
          file=sys.stderr)
    return 0


def scan_tree(root: Path, explain: bool = False) -> int:
    """Census of every built object pair under `root` (the installed tree by default).

    This is the measurement the wall needed: it answers "does the object the build ships
    have retail's relocation table" without compiling anything, so it is cheap enough to
    run as a regression check.
    """
    pairs = []
    for src in sorted(root.glob("**/src/*.o")):
        rel = src.relative_to(root).parts
        if "src" not in rel:
            continue
        obj = src.with_name(src.name)
        obj = src.parent.parent / "obj" / src.name
        if obj.is_file():
            pairs.append((src, obj))
    counts = {"canonical": 0, "plans": 0, "illegal": 0, "shape": 0, "text-differs": 0,
              "error": 0}
    offenders = []
    for src, retail in pairs:
        try:
            res = plan(src, retail, "", explain)
            verdict = res["verdict"]
        except (ElfError, struct.error, OSError) as exc:
            verdict = "error"
            res = {"message": str(exc)}
        counts[verdict] = counts.get(verdict, 0) + 1
        if verdict in ("plans", "illegal", "shape", "error"):
            offenders.append((src, retail, res))
    print(f"reloc_canon: scanned {len(pairs)} object pair(s) under {root}")
    for k in ("canonical", "plans", "illegal", "shape", "text-differs", "error"):
        print(f"  {k:13s} {counts.get(k, 0)}")
    for src, _retail, res in offenders[:40]:
        unit = f"{src.parent.parent.name}:{src.stem}" if src.parent.parent != src.parent \
            else src.stem
        detail = res.get("message") if res.get("verdict") in ("shape", "error") else \
            ", ".join(describe(p) for p in res.get("plans", [])[:2])
        print(f"  {unit}: {res.get('verdict')} {detail}")
    return 0 if counts["plans"] == counts["illegal"] == counts["shape"] == 0 else 1


def main(argv: list[str]) -> int:
    module = ""
    dry_run = explain = scan = False
    positional = []
    i = 0
    while i < len(argv):
        if argv[i] in ("--dry-run", "-n"):
            dry_run = True
            i += 1
        elif argv[i] == "--explain":
            explain = True
            i += 1
        elif argv[i] == "--scan":
            scan = True
            positional.append(argv[i + 1])
            i += 2
        elif argv[i] == "--module" and i + 1 < len(argv):
            module = argv[i + 1]
            i += 2
        else:
            positional.append(argv[i])
            i += 1
    if scan:
        return scan_tree(Path(positional[0]), explain)
    if len(positional) < 2:
        print("usage: reloc_canon.py <candidate.o> <retail.o> [--module M] [--dry-run] "
              "[--explain]", file=sys.stderr)
        return 2
    cand, retail = Path(positional[0]), Path(positional[1])
    if not cand.is_file() or not retail.is_file():
        print(f"reloc_canon: missing object ({cand} / {retail})", file=sys.stderr)
        return 0
    try:
        result = plan(cand, retail, module, explain)
    except (ElfError, struct.error) as exc:
        print(f"reloc_canon: {cand.name}: {exc}", file=sys.stderr)
        return 1
    if result["verdict"] == "canonical":
        print(f"reloc_canon: {cand.name}: relocation table already canonical",
              file=sys.stderr)
        return 1
    if result["verdict"] == "illegal":
        if explain:
            a, b, why = result["illegal"][0]
            if why == "slot":
                print(f"reloc_canon: {cand.name}: slot mismatch at "
                      f"{a['section']}+{a['offset']:#x}/{a['type']} vs "
                      f"{b['section']}+{b['offset']:#x}/{b['type']}", file=sys.stderr)
            elif why == "shape":
                print(f"reloc_canon: {cand.name}: {a['section']} has a different "
                      f"relocation count", file=sys.stderr)
            else:
                print(f"reloc_canon: {cand.name}: {a['sym']}{signed(a['addend']):+d} and "
                      f"{b['sym']}{signed(b['addend']):+d} are not the same address",
                      file=sys.stderr)
        print(f"reloc_canon: {cand.name}: refused, {len(result['illegal'])} slot(s) are "
              f"not provably the same reference (object unchanged)", file=sys.stderr)
        return 1
    if result["verdict"] != "plans":
        print(f"reloc_canon: {cand.name}: {result['message']} (object unchanged)",
              file=sys.stderr)
        return 1
    return apply(result, cand, retail, dry_run)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
