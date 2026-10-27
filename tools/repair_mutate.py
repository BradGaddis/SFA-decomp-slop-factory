#!/usr/bin/env python3
"""Hill-climb a lifted unit's source toward a byte-exact match.

The scorer is the compiler: every candidate is compiled with the project's
exact flags and compared byte-for-byte with the retail split object. Mutations
are deliberately small and semantics-preserving on PowerPC, because the point
is to recover the original *expression* order and types, not to invent code:

  * swap two adjacent statements (register allocation / store order)
  * swap the operands of a commutative binary operator
  * flip a signed cast (s32 <-> u32) on a cast expression
  * move a temp assignment to its use (collapse temp)

Only strictly improving candidates are kept; the search stops at 100%.

    python3 tools/repair_mutate.py main <unit> [--rounds 3] [--json]
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

WORK = ROOT / "build" / "scratch" / "mutate"
BINOP = r"(?P<a>[A-Za-z_][\w\[\]\.\->]*|0x[0-9A-Fa-f]+|\d+)\s*(?P<op>[+\-*/&|^])\s*(?P<b>[A-Za-z_][\w\[\]\.\->]*|0x[0-9A-Fa-f]+|\d+)"


def variants(text: str) -> list[tuple[str, str]]:
    out: list[tuple[str, str]] = []
    lines = text.splitlines()

    # 1. swap adjacent simple statements inside a block
    for i in range(len(lines) - 1):
        a, b = lines[i], lines[i + 1]
        if (a.rstrip().endswith(";") and b.rstrip().endswith(";")
                and a.strip() and b.strip()
                and not a.strip().startswith(("if", "for", "while", "}"))
                and not b.strip().startswith(("if", "for", "while", "}"))
                and a.startswith("    ") and b.startswith("    ")):
            new = lines[:i] + [b, a] + lines[i + 2:]
            out.append(("swap", "\n".join(new) + "\n"))

    # 2. swap commutative operands
    seen = set()
    for m in re.finditer(BINOP, text):
        if m.group("op") not in ("+", "*", "&", "|", "^"):
            continue
        key = (m.start(), m.end())
        if key in seen:
            continue
        seen.add(key)
        swapped = f"{m.group('b')} {m.group('op')} {m.group('a')}"
        out.append(("commute", text[:m.start()] + swapped + text[m.end():]))

    # 3. signedness of a cast
    for m in re.finditer(r"\(s32\)", text):
        out.append(("cast-u32", text[:m.start()] + "(u32)" + text[m.end():]))
    for m in re.finditer(r"\(u32\)", text):
        out.append(("cast-s32", text[:m.start()] + "(s32)" + text[m.end():]))

    # 4. drop a temp initialisation line when the temp is used exactly once later
    for i, line in enumerate(lines):
        m = re.match(r"\s+(\w+) = (.+);$", line)
        if not m:
            continue
        name, expr = m.group(1), m.group(2)
        uses = sum(len(re.findall(rf"\b{name}\b", l)) for l in lines[i + 1:])
        if uses != 1:
            continue
        new = lines[:i] + lines[i + 1:]
        body = "\n".join(new)
        body = re.sub(rf"\b{name}\b", f"({expr})", body, count=1)
        out.append(("inline-temp", body + "\n"))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("module")
    ap.add_argument("unit")
    ap.add_argument("--rounds", type=int, default=2)
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    WORK.mkdir(parents=True, exist_ok=True)
    src = WORK / f"{args.unit}.c"
    text = M.lift(args.module, args.unit, src).read_text()
    extra = ["-Cpp_exceptions", "on"] if _has_extab(args.module, args.unit) else []
    obj = WORK / f"{args.unit}.o"

    def evaluate(candidate: str, tag: str) -> float:
        path = WORK / f"{args.unit}.{tag}.c"
        path.write_text(candidate)
        ok, _ = M.build(path, obj, "GC/2.6", extra)
        if not ok:
            return -1.0
        r = M.score(args.module, args.unit, obj)
        return r["pct"]

    best = evaluate(text, "base")
    history = [{"tag": "base", "pct": best}]
    for _ in range(args.rounds):
        improved = False
        for tag, candidate in variants(text):
            pct = evaluate(candidate, tag)
            history.append({"tag": tag, "pct": pct})
            if pct > best:
                best = pct
                text = candidate
                src.write_text(text)
                improved = True
        if not improved or best == 100.0:
            break
    result = {"unit": args.unit, "best_pct": best, "source": str(src),
              "history": sorted(history, key=lambda h: -h["pct"])[:10]}
    print(json.dumps(result, indent=2) if args.json else
          f"{args.unit}: best {best:.2f}% -> {src}")
    return 0


def _has_extab(module: str, unit: str) -> bool:
    retail = M.unit_paths(module, unit)["retail"]
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
    return " extab " in out


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
