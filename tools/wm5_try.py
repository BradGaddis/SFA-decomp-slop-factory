#!/usr/bin/env python3
"""w_main5 authoring loop: measure every candidate in a directory, best first.

    python3 tools/wm5_try.py main:fn_8013A038 /var/tmp/w_main5/try/fn_8013A038
    python3 tools/wm5_try.py main:fn_8013A038 --blame

Prints one line per candidate: pct, word diff, candidate size / retail size, relocation
verdict, and the compiler/flag pair that produced the best result. With --blame it prints
the first differing instructions for the best candidate.
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import wm5_lib as L  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("dir")
    ap.add_argument("--blame", action="store_true")
    ap.add_argument("--compilers", nargs="*", default=None)
    ap.add_argument("--flagsets", type=int, default=0, help="limit to first N flagsets")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    module = module or "main"
    comps = a.compilers or L.COMPILERS
    flagsets = L.FLAGSETS[: a.flagsets] if a.flagsets else L.FLAGSETS
    best = None
    for src in sorted(Path(a.dir).glob("*.c")) + sorted(Path(a.dir).glob("*.cp")):
        r = L.measure(module, stem, src, compilers=comps, flagsets=flagsets)
        pct = r.get("pct", 0.0)
        if not a.quiet or r.get("ok"):
            print(f"{src.name:28s} pct={pct:6.2f} size={r.get('cand_size',0)}/{M.section_bytes(M.unit_paths(module, stem)['retail']).get('.text', b'') and len(M.section_bytes(M.unit_paths(module, stem)['retail'])['.text'])} reloc={'ok' if r.get('reloc_equal') else 'X'} {r.get('compiler')} {' '.join(r.get('flags') or [])} ok={bool(r.get('ok'))}")
        if best is None or pct > best[0]:
            best = (pct, src, r)
    if best is None:
        return 1
    pct, src, r = best
    print(f"BEST {src.name} pct={pct} ok={bool(r.get('ok'))} {r.get('compiler')} {' '.join(r.get('flags') or [])}")
    if a.blame:
        obj = L._obj_path(L.WORK, module, stem, L.sha_of(src.read_bytes()),
                          r.get("compiler", "GC/2.6"), r.get("flags", []))
        retail = M.unit_paths(module, stem)["retail"]
        tb = M.section_bytes(retail).get(".text", b"")
        cb = M.section_bytes(obj).get(".text", b"")
        import subprocess
        def dis(b):
            import tempfile
            p = Path("/var/tmp/w_main5/_b.bin")
            p.write_bytes(b)
            out = subprocess.run([str(M.BIN / "powerpc-eabi-objdump"), "-D", "-b", "binary",
                                  "-m", "powerpc", str(p)], capture_output=True, text=True).stdout
            return [l.split("\t")[-1].strip() for l in out.splitlines() if "\t" in l]
        td, cd = dis(tb), dis(cb)
        n = 0
        for i in range(max(len(td), len(cd))):
            t = td[i] if i < len(td) else "<none>"
            c = cd[i] if i < len(cd) else "<none>"
            if t != c:
                print(f"  {i*4:#06x}  R {t:38s} C {c}")
                n += 1
                if n >= 30:
                    break
    return 0 if best[2].get("ok") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
