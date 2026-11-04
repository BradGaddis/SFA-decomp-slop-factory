#!/usr/bin/env python3
"""Re-measure a joined-TU manifest before it is submitted, entry by entry.

`tu_join --score` prices a cluster while a wave is exploring it; it does not
check the four facts the installer checks on the *joined* object, and it cannot
see that a join would move a byte. This is the gate that runs immediately before
`integrate.py --submit`, so a bad entry fails here (one line, one reason) instead
of in the operator's drain (a whole batch).

For each entry it verifies, against the concatenation of the members' retail
objects:

  * `.text` byte-exact per member, and the concatenation has the same length;
  * every other allocatable section equal in size and contents;
  * relocations equal, ignoring the compiler-local names of `extab`/`extabindex`
    symbols (`@N` vs `@etb_...`), which `extab_rename.py` rewrites at install;
  * the same global text symbols;
  * the join itself is byte-neutral: no unit outside the member set owns a byte
    inside the merged ranges (the same refusal `tu_join.join` applies).

    python3 tools/w_tujoin_verify.py /var/tmp/w_tujoin/manifest.json
    python3 tools/w_tujoin_verify.py --manifest ... --fix-flags   # report only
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
import tu_join  # noqa: E402

OUT = ROOT / "build" / "scratch" / "tujoin"
LOCAL = re.compile(r"^@\d+$")


def norm_relocs(pairs):
    """Relocation tuples with compiler-local extab names folded to one placeholder."""
    out = []
    for sec, off, typ, sym in pairs:
        if LOCAL.match(sym) or sym.startswith("@etb_") or sym.startswith("@eti_"):
            sym = "<extab-local>"
        out.append((sec, off, typ, sym))
    return sorted(out)


def check(entry: dict) -> list[str]:
    bad: list[str] = []
    unit = entry["unit"]
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    elif not module:
        module = "main"
    members = entry["join"]
    if any((m.rpartition(":")[0] or "main") != module for m in members):
        bad.append("members are not all in one module")
        return bad
    src = Path(entry["src"])
    if not src.is_file():
        return [f"source missing: {src}"]
    obj = OUT / f"{module}__{stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, obj, entry["compiler"], entry.get("flags") or [])
    if not ok:
        return ["compile failed: " + (log or "")[-300:].replace("\n", " ")]
    sect = M.section_bytes(obj)
    got = sect.get(".text", b"")
    want = b""
    ref_sections: dict[str, bytes] = {}
    ref_relocs = []
    cum: dict[str, int] = {}
    for m in members:
        retail = M.unit_paths(module, m.rpartition(":")[2])["retail"]
        rb = M.section_bytes(retail)
        want += rb.get(".text", b"")
        for name, body in rb.items():
            if name in (".text",):
                continue
            ref_sections[name] = ref_sections.get(name, b"") + body
        for sec, off, typ, sym in M.reloc_list(retail):
            target = sec[len(".rela"):] if sec.startswith(".rela") else sec
            ref_relocs.append((sec, f"{int(off, 16) + cum.get(target, 0):08x}", typ, sym))
        for name, body in rb.items():
            cum[name] = cum.get(name, 0) + len(body)
    if got != want:
        bad.append(f".text {len(got)}B vs {len(want)}B"
                   if len(got) != len(want) else ".text bytes differ")
    for name in sorted(set(sect) | set(ref_sections)):
        if name == ".text":
            continue
        mine, ref = sect.get(name, b""), ref_sections.get(name, b"")
        if name.startswith(".rela") or name in (".comment", ".note.split", ".symtab",
                                                ".strtab", ".shstrtab"):
            continue
        if len(mine) != len(ref):
            bad.append(f"{name} {len(mine)}B vs retail {len(ref)}B")
        elif mine != ref:
            bad.append(f"{name} contents differ")
    if norm_relocs(M.reloc_list(obj)) != norm_relocs(ref_relocs):
        a = norm_relocs(M.reloc_list(obj))
        b = norm_relocs(ref_relocs)
        only_a = [x for x in a if x not in b][:2]
        only_b = [x for x in b if x not in a][:2]
        bad.append(f"relocations differ (cand-only {only_a}, retail-only {only_b})")
    mine_syms = sorted(n for n, bnd, k, s in M.obj_symbol_table(obj)
                       if bnd != "LOCAL" and k == "FUNC")
    ref_syms = sorted({n for m in members for n, bnd, k, s in
                       M.obj_symbol_table(M.unit_paths(module, m.rpartition(":")[2])["retail"])
                       if bnd != "LOCAL" and k == "FUNC"})
    if mine_syms != ref_syms:
        bad.append(f"text symbols {mine_syms} vs {ref_syms}")
    # byte-neutral join: same refusal tu_join.join applies before --write
    import io
    import contextlib
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rc = tu_join.join(members, stem, False, bool(entry.get("foreign")))
    if rc != 0:
        bad.append("join refused: " + buf.getvalue().strip().splitlines()[0])
    return bad


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    a = ap.parse_args(argv)
    entries = json.loads(Path(a.manifest).read_text())
    fails = 0
    for e in entries:
        missing = [k for k in ("unit", "src", "compiler", "flags", "join") if k not in e]
        if missing:
            print(f"FAIL {e.get('unit', '?')}: missing {missing}")
            fails += 1
            continue
        bad = check(e)
        if bad:
            fails += 1
            print(f"FAIL {e['unit']}: " + "; ".join(bad))
        else:
            print(f"ok   {e['unit']}: {e['compiler']} {e['flags']} "
                  f"{len(e['join'])} member(s)")
    print(f"{len(entries) - fails}/{len(entries)} entries pass")
    return 0 if not fails else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
