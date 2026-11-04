#!/usr/bin/env python3
"""w_blobB_score.py - build and score candidates for the lwfree host family.

One line per candidate: percent, section verdict, and the number of alignment
edit groups against retail.  `--diff` prints those groups instruction by
instruction, which is the only view needed to converge a host body.

    MWCC_TMP=/var/tmp/w_blobB/tmp python3 tools/w_blobB_score.py /var/tmp/w_blobB/cand
    ... --diff fn_8_89BC
    ... --only fn_8_89BC

A file named `<unit>@@<tag>.c` scores as `<unit>`, so variants live side by side.
"""
from __future__ import annotations

import argparse
import difflib
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

TMP = Path("/var/tmp/w_blobB/tmp")
TMP.mkdir(parents=True, exist_ok=True)
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"]


def insn_stream(path: Path) -> list[str]:
    args = [str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text"]
    r = M.run(args + [str(path)])
    out: list[str] = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                bytes.fromhex(p[1].replace(" ", ""))
            except ValueError:
                continue
            out.append(re.sub(r"<[^>]*>", "", p[2].strip()).strip())
        elif len(p) >= 2 and p[0].strip().endswith(":") and "R_PPC" in p[-1]:
            if out:
                out[-1] = out[-1] + "   [" + p[-1].strip() + "]"
    return out


def build_one(src: Path):
    stem = src.stem.split("@@")[0]
    module, name = "m4", stem
    retail = M.unit_paths(module, name)["retail"]
    d = Path(tempfile.mkdtemp(prefix="bb-", dir=TMP))
    obj = d / "c.o"
    ok, log, used = M.build_like_install(src, obj, "GC/1.3", FLAGS, retail)
    if not ok:
        return {"unit": name, "src": src, "err": log.strip()[-600:]}
    sc = M.score(module, name, obj)
    a, b = M.section_bytes(obj), M.section_bytes(retail)
    secdiff = sorted(k for k in set(a) | set(b) if a.get(k) != b.get(k))
    ca, cr = insn_stream(obj), insn_stream(retail)
    sm = difflib.SequenceMatcher(a=ca, b=cr, autojunk=False)
    gs = [o for o in sm.get_opcodes() if o[0] != "equal"]
    tag = src.stem.split("@@")[1] if "@@" in src.stem else ""
    return {"unit": name, "tag": tag, "src": src, "pct": sc["pct"],
            "reloc": sc.get("reloc_equal"), "secdiff": secdiff,
            "ngroups": len(gs), "obj": obj, "ca": ca, "cr": cr, "gs": gs,
            "used": used}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("path")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--diff", default=None)
    ap.add_argument("--only", default=None)
    ap.add_argument("--quiet-exact", action="store_true")
    a = ap.parse_args()
    p = Path(a.path)
    srcs = [p] if p.is_file() else sorted(list(p.glob("*.c")) + list(p.glob("*.cp")))
    if a.only:
        srcs = [s for s in srcs if a.only in s.stem]
    if not srcs:
        print("no candidates")
        return 1
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(build_one, srcs))
    exact = 0
    for r in res:
        if "err" in r:
            print(f"{r['unit']:14s} FAIL {r['err'].splitlines()[-1][:130] if r['err'].strip() else '?'}")
            continue
        good = (r["pct"] >= 100.0 and not r["secdiff"] and r["ngroups"] == 0
                and r["reloc"])
        exact += bool(good)
        if good and a.quiet_exact:
            continue
        sd = ",".join(r["secdiff"]) if r["secdiff"] else "-"
        tag = f"@@{r['tag']}" if r.get("tag") else ""
        print(f"{r['unit']+tag:26s} {r['pct']:6.2f}% reloc={int(bool(r['reloc']))} "
              f"sec={sd:4s} edit={r['ngroups']:3d} words={len(r['ca'])}/{len(r['cr'])}")
    print(f"-- {len(res)} candidates, {exact} exact")
    if a.diff:
        for r in res:
            if "err" in r or a.diff not in r["unit"]:
                continue
            print(f"\n=== {r['unit']} ({len(r['ca'])} vs {len(r['cr'])} words)")
            for tag, i1, i2, j1, j2 in r["gs"]:
                print(f"  {tag}: cand[{i1}:{i2}] retail[{j1}:{j2}]")
                for x in r["ca"][i1:i2]:
                    print(f"     - {x}")
                for y in r["cr"][j1:j2]:
                    print(f"     + {y}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
