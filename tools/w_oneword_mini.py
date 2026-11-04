#!/usr/bin/env python3
"""w_oneword_mini: compile tiny functions and report which ones emit the
`li rD,0` + `mr rA,rD` idiom (a copied zero) instead of two `li`s.
"""
from __future__ import annotations
import json, struct, sys
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

WORK = Path("/var/tmp/w_oneword/mini")
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]


def scan(text: bytes) -> list[str]:
    w = list(struct.unpack(f">{len(text)//4}I", text[: len(text)//4*4]))
    out = []
    for i in range(len(w) - 1):
        a, b = w[i], w[i+1]
        if (a & 0xFC1F0000) == 0x38000000 and (a & 0xFFFF) == 0:
            rd = (a >> 21) & 31
            if (b & 0xFC0007FE) == 0x7C000378:
                ra, rs = (b >> 16) & 31, (b >> 21) & 31
                if rs == rd and ra != rs and ((b >> 11) & 31) == rs:
                    out.append(f"li r{rd},0; mr r{ra},r{rd} @0x{i*4:x}")
    return out


def main() -> int:
    cases = json.loads(Path(sys.argv[1]).read_text())
    WORK.mkdir(parents=True, exist_ok=True)
    res = []
    for name, src in cases.items():
        p = WORK / f"{name}.c"
        o = WORK / f"{name}.o"
        p.write_text(src)
        ok, log = M.build(p, o, "GC/1.3", FLAGS)
        if not ok:
            res.append({"name": name, "error": log[-200:]})
            continue
        t = M.section_bytes(o).get(".text") or b""
        res.append({"name": name, "idiom": scan(t), "size": len(t)})
        print(name, "->", res[-1].get("idiom") or "none", f"({len(t)}B)")
    Path("/var/tmp/w_oneword/mini_result.json").write_text(json.dumps(res, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
