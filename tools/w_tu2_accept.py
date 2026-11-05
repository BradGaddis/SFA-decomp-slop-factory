#!/usr/bin/env python3
"""Judge a joined-TU candidate the way the installer will, without installing.

The joined retail object does not exist until dtk re-splits, and this lane is not
allowed to re-split. But the joined object is a *concatenation* of its members in
address order - that is exactly what the split produced it from - so the candidate
can be judged against the members directly:

  * `.text`, `.extab`, `.extabindex`: candidate bytes == members' bytes joined in
    address order (these are the sections the joined unit owns);
  * `.text` relocations: same offsets and same targets once each member's slice is
    shifted into the joined layout; a candidate-side symbol that lives in a private
    pool section is reported separately, because `pool_sym` retargets those to the
    retail `lbl_*` names;
  * defined text symbols: retail's set, unchanged.

    python3 tools/w_tu2_accept.py --units main:a,main:b --source tu.c \
        --compiler GC/2.6 --flags "-O4,p -Cpp_exceptions on"
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import tu_join  # noqa: E402

OUT = ROOT / "build" / "scratch" / "tujoin"


def retail(module: str, stem: str) -> Path:
    return M.unit_paths(module, stem)["retail"]


def relocs(obj: Path) -> list[tuple[int, str, str]]:
    """[(.text offset, type, symbol)] for an object's .text relocations."""
    import struct
    d, sh, secs = tu_join.elf(obj)
    sym = secs.get(".symtab")
    if not sym or not sym["entsize"]:
        return []
    tab = sh[sym["link"]][4]
    names = []
    for i in range(sym["size"] // sym["entsize"]):
        off, _v, _s, _i, _o, _x = struct.unpack_from(
            ">IIIBBH", d, sym["offset"] + i * sym["entsize"])
        names.append(d[tab + off:d.index(b"\0", tab + off)].decode("latin-1"))
    types = {1: "ADDR32", 4: "REL24", 6: "REL14", 109: "SDA21", 110: "EMB_SDA21",
             5: "REL32"}
    out = []
    for sname, s in secs.items():
        if sname != ".rela.text" or s["entsize"] != 12:
            continue
        for i in range(s["size"] // 12):
            o, info, _a = struct.unpack_from(">IIi", d, s["offset"] + i * 12)
            idx = info >> 8
            out.append((o, types.get(info & 0xFF, str(info & 0xFF)),
                        names[idx] if idx < len(names) else ""))
    return sorted(out)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p -Cpp_exceptions on")
    ap.add_argument("--obj", default="")
    ap.add_argument("--keep", action="store_true")
    a = ap.parse_args(argv)
    units = [u if ":" in u else f"main:{u}" for u in a.units.split(",")]
    module = units[0].rpartition(":")[0] or "main"
    stems = [u.rpartition(":")[2] for u in units]
    src = Path(a.source)
    obj = Path(a.obj) if a.obj else OUT / f"accept_{module}__{stems[0]}.o"
    # The joined unit owns `.extab` only if its members did: MWCC emits the tables
    # from `-Cpp_exceptions on` whether or not the source can throw, so the flag is
    # part of the recipe, not a preference - the wrong arm adds two sections retail
    # does not have and the unit cannot link.
    flags = a.flags.split()
    want_exc = any(M.section_bytes(retail(module, s)).get("extab") for s in stems)
    has_on = "-Cpp_exceptions" in flags and "on" in flags
    if want_exc and not has_on:
        flags += ["-Cpp_exceptions", "on"]
    elif not want_exc and has_on:
        i = flags.index("-Cpp_exceptions")
        del flags[i:i + 2]
    a.flags = " ".join(flags)
    ok, log = M.build(src, obj, a.compiler, flags)
    if not ok:
        print("COMPILE FAIL\n" + (log or "")[-2500:])
        return 1
    cand = M.section_bytes(obj)
    verdict = True
    for sec in (".text", "extab", "extabindex"):
        want = b"".join(M.section_bytes(retail(module, s)).get(sec, b"") for s in stems)
        got = cand.get(sec, b"")
        if want == got:
            print(f"{sec:11s} {len(got):5d}B  exact")
        else:
            verdict = False
            n = sum(1 for x, y in zip(got, want) if x == y)
            print(f"{sec:11s} {len(got):5d}B  DIFFERS from {len(want)}B "
                  f"({100.0 * n / max(1, len(want)):.1f}% bytes equal)")
    extra = [s for s in cand if s not in (".text", "extab", "extabindex")]
    if extra:
        print("candidate also emits:", {s: len(cand[s]) for s in extra})
    # relocations, member slice by member slice
    cr = relocs(obj)
    want = []
    off = 0
    for s in stems:
        r = retail(module, s)
        tlen = len(M.section_bytes(r).get(".text", b""))
        want.extend((o + off, ty, sym) for o, ty, sym in relocs(r))
        off += tlen
    want.sort()
    private = {s for s, b in cand.items() if s not in (".text", "extab", "extabindex")}
    lits = set()
    for s in private:
        for name, bind, typ, shndx, _v, _sz in tu_join.elf_symbols(obj):
            if bind == 0 and typ == 1 and name:
                lits.add(name)
    diffs = []
    for i in range(max(len(cr), len(want))):
        c = cr[i] if i < len(cr) else ("<none>", "", "")
        w = want[i] if i < len(want) else ("<none>", "", "")
        if c[:2] != w[:2] or (c[2] != w[2] and c[2] not in lits):
            diffs.append((c, w))
    if diffs:
        verdict = False
        print(f"relocations: {len(diffs)} of {len(want)} slots differ")
        for c, w in diffs[:10]:
            print(f"  retail {w} | cand {c}")
    else:
        print(f"relocations: {len(want)} slots, all match"
              + (f" ({len(lits)} candidate pool symbols are private, pool_sym retargets)"
                 if lits else ""))
    # defined text symbols
    nm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
    import subprocess
    def defined(p: Path):
        out = subprocess.run([str(nm), "--defined-only", str(p)],
                             capture_output=True, text=True).stdout
        return sorted(l.split()[2] for l in out.splitlines()
                      if len(l.split()) >= 3 and l.split()[1] in ("T", "W"))
    cdef = defined(obj)
    wdef: list[str] = []
    for s in stems:
        wdef += defined(retail(module, s))
    if sorted(cdef) != sorted(wdef):
        verdict = False
        print("defined text symbols differ:")
        print("  retail:", wdef)
        print("  cand  :", cdef)
    else:
        print("defined text symbols:", wdef)
    print("recipe:", a.compiler, " ".join(flags))
    print("VERDICT:", "ACCEPT" if verdict else "REJECT")
    return 0 if verdict else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
