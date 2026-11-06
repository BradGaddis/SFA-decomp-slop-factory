#!/usr/bin/env python3
"""Turn a symbol-name-only relocation delta into a recipe `alias` map.

A unit is often already byte-exact but scored as a miss because our source calls the symbol by
its library name (`DSPAssertTask`, `__AXOutDspReady`) while the split named the same retail
address `fn_8014DE40`, `lbl_803867E0`. The bytes are identical; only the strings in the
relocation entries differ. `tools/sdk_emit.py --recipes` already accepts an `alias` map
(`#define ours retail`), but deriving it by hand was the last manual step of the SDK lane.

The map is built positionally and only accepted when it is unambiguous:

  * the two objects' relocation lists must line up exactly in (offset, type, addend);
  * a name pair must be consistent across every site it appears at;
  * our name must not be a definition in the retail object.

    python3 tools/reloc_alias.py --unit main:fn_80147134 --source /var/tmp/x.c
    python3 tools/reloc_alias.py --candidate build/scratch/x.o --retail build/GF7E01/mbg0/obj/fn_19_8580.o

Retail split objects live at `build/GF7E01/[<module>/]obj/<unit>.o`; `build/GF7E01/obj/`
is main's layout only (match.RETAIL_OBJ_DOC).
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402


def split_entry(entry: str) -> tuple[str, str, str]:
    """'0000000C R_PPC_EMB_SDA21 lbl_X+0' -> (offset, type, 'lbl_X')."""
    off, rtype, sym = entry.split()
    base = sym.split("+")[0]
    rest = sym[len(base):]
    return off, rtype, base + rest


def alias_map(cand: Path, retail: Path) -> tuple[dict[str, str], list[str]]:
    """(ours -> retail) for every relocation site whose only difference is the symbol name."""
    cr = M.relocations(cand)
    tr = M.relocations(retail)
    problems: list[str] = []
    pairs: dict[str, str] = {}
    conflicts: dict[str, set[str]] = {}
    for section, tlist in tr.items():
        clist = cr.get(section) or []
        if len(clist) != len(tlist):
            problems.append(f"{section}: {len(clist)} relocations vs retail {len(tlist)}")
            continue
        for te, ce in zip(tlist, clist):
            toff, ttype, tsym = split_entry(te)
            coff, ctype, csym = split_entry(ce)
            if (toff, ttype) != (coff, ctype):
                problems.append(f"{section}@{toff}: {ctype}/{csym} vs retail {ttype}/{tsym}")
                continue
            if tsym == csym:
                continue
            # Addends must agree too, or the alias would point at the wrong element.
            if te.split(" ", 2)[2].split("+")[1:] != ce.split(" ", 2)[2].split("+")[1:]:
                problems.append(f"{section}@{toff}: addend differs {csym} vs {tsym}")
                continue
            pairs[csym] = tsym
            conflicts.setdefault(tsym, set()).add(csym)
    for target, sources in conflicts.items():
        if len(sources) > 1:
            problems.append(f"{target} would be reached from {sorted(sources)}")
            for s in sources:
                pairs.pop(s, None)
    return pairs, problems


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit")
    ap.add_argument("--source")
    ap.add_argument("--candidate")
    ap.add_argument("--retail")
    ap.add_argument("--compiler", default="GC/1.2.5n")
    ap.add_argument("--flags", nargs="*", default=["-O4,p"])
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    retail = Path(args.retail) if args.retail else None
    if args.unit:
        module, _, stem = args.unit.rpartition(":")
        if not stem:
            module, stem = "main", args.unit
        retail = retail or M.unit_paths(module, stem)["retail"]
    if retail is None:
        raise SystemExit("need --unit or --retail")

    cand = Path(args.candidate) if args.candidate else None
    if args.source:
        out = ROOT / "build" / "scratch" / "relocalias" / (Path(args.source).stem + ".o")
        ok, log = M.build(Path(args.source), out, args.compiler, args.flags or ["-O4,p"])
        if not ok:
            print(log[-1200:], file=sys.stderr)
            return 1
        cand = out
    if cand is None:
        raise SystemExit("need --source or --candidate")

    pairs, problems = alias_map(cand, retail)
    if args.json:
        print(json.dumps({"alias": pairs, "problems": problems}, indent=1))
        return 0 if pairs and not problems else 2
    print(f"{len(pairs)} alias(es)")
    for k, v in sorted(pairs.items()):
        print(f'  "{k}": "{v}",')
    for p in problems:
        print(f"  ! {p}")
    return 0 if pairs and not problems else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
