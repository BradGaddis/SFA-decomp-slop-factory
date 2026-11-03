#!/usr/bin/env python3
"""w_hosts_bench.py - score a directory of host candidates in one pass.

One line per unit: pct, whether every section equals retail, and the number of
real edit groups between the candidate and retail instruction streams (an
alignment-aware number, so one missing instruction reads as 1 and not as every
later word).  `--diff <unit>` then prints those groups.

    python3 tools/w_hosts_bench.py /var/tmp/w_hosts/cand --jobs 4
    python3 tools/w_hosts_bench.py /var/tmp/w_hosts/cand --diff fn_8_4638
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

TMP = Path("/var/tmp/w_hosts/tmp")
TMP.mkdir(parents=True, exist_ok=True)
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"]


def insn_stream(path: Path, retail: bool = False) -> list[str]:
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


def groups(a: list[str], b: list[str]):
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    return [(tag, i1, i2, j1, j2) for tag, i1, i2, j1, j2 in sm.get_opcodes()
            if tag != "equal"], a, b


def build_one(src: Path):
    stem = src.stem.split("@@")[0]          # <unit>@@<tag>.c scores as <unit>
    module, _, name = stem.partition("__") if "__" in stem else ("m4", "", stem)
    if not name:
        module, name = "m4", stem
    retail = M.unit_paths(module, name)["retail"]
    d = Path(tempfile.mkdtemp(prefix="hb-", dir=TMP))
    obj = d / "c.o"
    ok, log, used = M.build_like_install(src, obj, "GC/1.3", FLAGS, retail)
    if not ok:
        return {"unit": f"{module}:{name}", "src": src, "err": log.strip()[-300:]}
    sc = M.score(module, name, obj)
    a, b = M.section_bytes(obj), M.section_bytes(retail)
    secdiff = [k for k in set(a) | set(b) if a.get(k) != b.get(k)]
    gs, ca, cr = groups(insn_stream(obj), insn_stream(retail, True))
    return {"unit": f"{module}:{name}", "src": src, "pct": sc["pct"],
            "reloc": sc.get("reloc_equal"), "secdiff": secdiff,
            "ngroups": len(gs), "flags": used, "obj": obj, "ca": ca, "cr": cr,
            "gs": gs}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("dir")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--diff", default=None)
    ap.add_argument("--only", default=None)
    ap.add_argument("--quiet-exact", action="store_true")
    args = ap.parse_args()
    srcs = sorted(list(Path(args.dir).glob("*.c")) + list(Path(args.dir).glob("*.cp")))
    if args.only:
        srcs = [s for s in srcs if args.only in s.stem]
    if not srcs:
        print("no candidates")
        return 1
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        res = list(ex.map(build_one, srcs))
    exact = 0
    for r in res:
        if "err" in r:
            print(f"{r['unit']:22s} FAIL {r['err'].splitlines()[-1][:110]}")
            continue
        good = (r["pct"] >= 100.0 and not r["secdiff"] and r["ngroups"] == 0
                and r["reloc"])
        exact += bool(good)
        if good and args.quiet_exact:
            continue
        sd = ",".join(r["secdiff"]) if r["secdiff"] else "-"
        print(f"{r['unit']:22s} {r['pct']:6.2f}% reloc={int(bool(r['reloc']))} "
              f"sec={sd:4s} edit={r['ngroups']:3d} words={len(r['ca'])}")
    print(f"-- {len(res)} candidates, {exact} exact")
    if args.diff:
        for r in res:
            if "err" in r or args.diff not in r["unit"]:
                continue
            print(f"\n=== {r['unit']} ({len(r['ca'])} vs {len(r['cr'])} words, "
                  f"flags={r['flags']})")
            for tag, i1, i2, j1, j2 in r["gs"]:
                print(f"  {tag}: cand[{i1}:{i2}] retail[{j1}:{j2}]")
                for x in r["ca"][i1:i2]:
                    print(f"     - {x}")
                for y in r["cr"][j1:j2]:
                    print(f"     + {y}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
