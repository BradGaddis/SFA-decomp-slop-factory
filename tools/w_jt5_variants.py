#!/usr/bin/env python3
"""w_jt5: try source variants of one block and report the .text delta against retail.

    python3 tools/w_jt5_variants.py <unit> <template.c> <variants.json> [--flags ...]

`template.c` contains the literal token `@BODY@` exactly once; each variant supplies the
replacement. The template is also tried verbatim (without substitution) as `--base`.

Prints, per variant: word count, differing word count, and the differing offsets, so a
variant that differs only in a known compiler-encoding artefact (see w_jt5_disp_hoist.py)
can be told from one whose register homes still differ.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402


def disasm(obj: Path) -> list[str]:
    p = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)])
    return [re.sub(r"\s+", " ", m.group(1)).strip()
            for m in (re.match(r"\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} )+\s*(.*)$", l)
                      for l in p.stdout.splitlines()) if m]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("template")
    ap.add_argument("variants")
    ap.add_argument("--flags", default="-O4,p -opt noloop")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--show", type=int, default=0, help="print N differing words per variant")
    a = ap.parse_args(argv)

    module, _, unit = a.unit.partition(":")
    if not unit:
        module, unit = "main", module
    retail = disasm(M.unit_paths(module, unit)["retail"])
    tpl = Path(a.template).read_text()
    variants = json.loads(Path(a.variants).read_text())
    out = ROOT / "build" / "scratch" / "w_jt5_variants"
    out.mkdir(parents=True, exist_ok=True)

    names = list(variants)
    if "@BODY@" in tpl:
        names = ["<base>"] + names
    for name in names:
        if name == "<base>":
            text = tpl
        else:
            body = variants[name]
            if isinstance(body, list):
                body = "\n".join(body)
            text = tpl.replace("@BODY@", body)
        src = out / f"{module}__{unit}__{re.sub(r'[^A-Za-z0-9_]', '_', name)}.c"
        src.write_text(text)
        try:
            res = prepare_candidate(f"{module}:{unit}", str(src), a.compiler,
                                    a.flags.split() if a.flags else None, "")
        except Exception as exc:  # noqa: BLE001
            print(f"{name:24s} EXC {exc}")
            continue
        if not res.get("built"):
            print(f"{name:24s} BUILD FAIL {(res.get('error') or '')[:120]}")
            continue
        cand = disasm(Path(res["obj"]))
        n = max(len(retail), len(cand))
        diffs = [i for i in range(n)
                 if (retail[i] if i < len(retail) else "<end>")
                 != (cand[i] if i < len(cand) else "<end>")]
        score = res.get("score") or {}
        print(f"{name:24s} words={len(cand):5d}/{len(retail):5d} "
              f"diff={len(diffs):4d} pct={score.get('pct')} reloc={score.get('reloc_equal')}")
        for i in diffs[:a.show]:
            print(f"        {i:4d} R {retail[i] if i < len(retail) else '':44s} "
                  f"| C {cand[i] if i < len(cand) else ''}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
