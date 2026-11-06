#!/usr/bin/env python3
"""Turn one authored body into its identical siblings in other modules.

The mbg0/mbg1/mbg2 triplets are the same library built three times: the retail objects have
the same `.text` bytes and the same relocation *list*, and differ only in the names of the
symbols each module owns. So a body authored for `mbg0:fn_19_98A0` is also the body for
`mbg1:fn_20_98A0` and `mbg2:fn_21_98C0` once every owned name is renamed - which is a
mechanical, checkable transformation, not a guess.

    python3 tools/w_small2_sib.py mbg0:fn_19_98A0 scratch/work/w_small2/auth/fn_19_98A0.c

The mapping is taken from each retail object's own relocation list, in order: if the two
lists differ in length or in the set of symbols the *other* unit does not own, the tool says
so and writes nothing. Every generated sibling is measured with `unit_sections`.

    python3 tools/w_small2_sib.py mbg0:fn_19_98A0 <src> --pair mbg1:fn_20_98A0
"""
from __future__ import annotations

import argparse
import io
import re
import sqlite3
import sys
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from unit_sections import one  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_small2"


def relocs(unit: str) -> list[str]:
    module, _, stem = unit.rpartition(":")
    return [r[3] for r in M.reloc_list(M.unit_paths(module, stem)["retail"])]


def owned(unit: str) -> set[str]:
    module, _, stem = unit.rpartition(":")
    return M.defined_symbols(M.unit_paths(module, stem)["retail"])


def siblings(unit: str) -> list[str]:
    """Units in the *unit* table whose retail .text is byte-identical to this one."""
    module, _, stem = unit.rpartition(":")
    try:
        target = M.section_bytes(M.unit_paths(module, stem)["retail"]).get(".text", b"")
    except OSError:
        return []
    c = sqlite3.connect(DB)
    out = []
    for mod, name in c.execute("SELECT module,name FROM unit WHERE status!='matched' AND kind='code'"):
        other = f"{mod}:{name}"
        if other == unit:
            continue
        try:
            code = M.section_bytes(M.unit_paths(mod, name)["retail"]).get(".text", b"")
        except OSError:
            continue
        if code == target:
            out.append(other)
    return out


def rename_map(base: str, other: str) -> dict[str, str] | None:
    a, b = relocs(base), relocs(other)
    if len(a) != len(b):
        return None
    mine = owned(base)
    out: dict[str, str] = {}
    for x, y in zip(a, b):
        if x == y:
            continue
        if x in mine:
            # A name the base unit owns must be renamed to the sibling's own name.
            if x in out and out[x] != y:
                return None
            out[x] = y
        else:
            # A shared external keeps its name on both sides; if it does not, the two units
            # are not the same function and this transformation would be a fabrication.
            if x != y:
                return None
    return out


def apply(text: str, mapping: dict[str, str]) -> str:
    # Longest first so `fn_19_97E0` cannot be rewritten inside `fn_19_97E00`.
    for old in sorted(mapping, key=len, reverse=True):
        text = re.sub(rf"\b{re.escape(old)}\b", mapping[old], text)
    return text


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--pair", action="append", default=[],
                    help="restrict to these sibling units (default: every identical twin)")
    ap.add_argument("--autofix", action="store_true")
    a = ap.parse_args(argv)
    base = a.unit
    pairs = a.pair or siblings(base)
    if not pairs:
        print(f"no identical twin of {base} in the unmatched set")
        return 0
    text = Path(a.source).read_text()
    import w_small2_registry as R
    written = 0
    for other in pairs:
        mapping = rename_map(base, other)
        if mapping is None:
            print(f"SKIP {other}: relocation lists do not correspond - not the same function")
            continue
        module, _, stem = other.rpartition(":")
        d = WORK / "auth" / f"{module}__{stem}"
        d.mkdir(parents=True, exist_ok=True)
        ext = M.source_suffix(module, stem)
        body = apply(text, mapping)
        if ext == ".cp":
            body = M.wrap_cpp_linkage(body)
        path = d / f"{stem}{ext}"
        path.write_text(body)
        comp, extras = R.home(other)
        flags = M.with_module_flags(module, list(extras))
        buf = io.StringIO()
        with redirect_stdout(buf):
            rc = one(other, str(path), comp, flags, "")
        print(f"{'EXACT' if rc == 0 else 'near '} {other:22s} {comp} "
              f"{' '.join(flags)}  {path}")
        if rc != 0:
            print("   " + buf.getvalue().strip().replace("\n", "\n   ")[:300])
        else:
            written += 1
    print(f"\n{written} of {len(pairs)} sibling(s) exact")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
