#!/usr/bin/env python3
"""w_hosts_var.py - stage spelling variants of one host and score them together.

Each variant is written as <unit>@@<tag>.c so w_hosts_bench reports them side by
side against the same retail object.  The point is to spend one compile round
trip on several ways of saying the same statement instead of one.

    python3 tools/w_hosts_var.py fn_8_C0D8 v1 v2 ...   (variants read from a
    python module or a json file of {tag: funcs})
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))
from w_hosts_lib import BASE_DECLS, emit  # noqa: E402

FN = "extern void fn_801F75F0(const char *fmt, ...);\n"


def stage(unit: str, variants: dict[str, tuple[str, str]], out="/var/tmp/w_hosts/v"):
    d = Path(out)
    d.mkdir(parents=True, exist_ok=True)
    for f in d.glob(f"{unit}@@*.c"):
        f.unlink()
    made = []
    for tag, (decls, funcs) in variants.items():
        p = d / f"{unit}@@{tag}.c"
        p.write_text(emit(FN + decls + BASE_DECLS, funcs))
        made.append(p)
    return made


if __name__ == "__main__":
    unit = sys.argv[1]
    spec = json.loads(Path(sys.argv[2]).read_text())
    made = stage(unit, {k: (v["decls"], v["funcs"]) for k, v in spec.items()})
    print("\n".join(str(m) for m in made))
