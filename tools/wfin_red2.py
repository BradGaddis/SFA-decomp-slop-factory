#!/usr/bin/env python3
"""w_sdkfin: reduced TU keeping every `static` definition, disabling non-statictargets."""
import sys, json
from pathlib import Path
sys.path.insert(0, "/var/home/brad/Projects/starfox-decomp-v5/tools")
import match as M
from wsa_join import defs_with_spans
from capstone import *
ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN); md.skipdata = True


def build_variant(u, an, keep_statics=True, extra_flags=None, externize=None):
    tu = an[u]
    sdk = ROOT / tu["sdk_src"]
    text = sdk.read_text()
    spans = defs_with_spans(text)
    t = text
    ext = set(externize or ())
    protos = []
    for a, b, name, is_static in reversed(spans):
        if name == tu["func"]:
            continue
        if name in ext and is_static:
            # retail references this function from another unit, so the shipped object
            # resolved it externally: the body must not travel with this unit (an
            # address-taken static such as OSFatal.c's `Halt`).
            head = t[a:b].split("{", 1)[0].rstrip()
            t = t[:a] + head + ";\n#if 0\n" + t[a:b] + "\n#endif" + t[b:]
            continue
        if keep_statics and is_static:
            continue
        t = t[:a] + "#if 0\n" + t[a:b] + "\n#endif" + t[b:]
    p = Path("/var/tmp/w_sdkfin/red2") / f"{u}.c"
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(t)
    o = p.with_suffix(".o")
    ok, log = M.build(p, o, tu.get("compiler", "GC/1.2.5n"),
                      ["-i", f"src/sdk/{sdk.parent.name}"] + (extra_flags or ["-O4,p"]))
    if not ok:
        return None, log
    d = M.section_bytes(o)[".text"]
    rng = None
    for line in M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only",
                       str(o)]).stdout.splitlines():
        q = line.split()
        if len(q) == 3:
            q = [q[0], "0", q[1], q[2]]
        if len(q) == 4 and q[3] == tu["func"]:
            rng = (int(q[0], 16), int(q[1], 16))
    if rng is None:
        return None, "missing"
    body = d[rng[0]:rng[0] + rng[1]]
    retail = M.section_bytes(M.unit_paths("main", u)["retail"])[".text"]
    return (body == retail, len(body), len(retail), body, retail, str(p)), ""


if __name__ == "__main__":
    an = {r["unit"]: r for r in json.load(open("/var/tmp/w_sdkfin/analyze.json"))}
    for u in sys.argv[1:]:
        res, err = build_variant(u, an)
        if res is None:
            print(u, "FAIL", err[-200:]); continue
        eq, ln, lr, body, retail, p = res
        print(f"{u:22} {ln:5}/{lr:5} eq={eq} {p}")
        if not eq:
            ci = list(md.disasm(body, 0)); ri = list(md.disasm(retail, 0))
            n = 0
            for i in range(min(len(ci), len(ri))):
                a = f"{ri[i].mnemonic} {ri[i].op_str}"; b = f"{ci[i].mnemonic} {ci[i].op_str}"
                if a != b:
                    print(f"   @{i*4:04x} RD {a:32} | CD {b}"); n += 1
                    if n > 3:
                        break
