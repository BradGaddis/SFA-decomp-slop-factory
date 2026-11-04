#!/usr/bin/env python3
"""w_blob2_bench.py - score a directory of blob-host candidates in one pass.

Same measurement as tools/w_hosts_bench.py (score + section equality + alignment
aware edit groups) but with this wave's temp root, .cp support and a JSON dump so
bulk sweeps do not need a text ledger.

    python3 tools/w_blob2_bench.py /var/tmp/w_blob2/cand --jobs 3
    python3 tools/w_blob2_bench.py /var/tmp/w_blob2/cand --diff fn_8_89BC
"""
from __future__ import annotations

import argparse
import difflib
import json
import os
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

TMP = Path("/var/tmp/w_blob2/tmp")
TMP.mkdir(parents=True, exist_ok=True)
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"]
os.environ.setdefault("MWCC_TMP", str(TMP))
os.environ.setdefault("SFA_NO_RECORD", "1")


def insn_stream(path: Path) -> list[str]:
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(path)])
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


def build_one(src: Path) -> dict:
    stem = src.stem.split("@@")[0]
    module, _, name = stem.partition("__") if "__" in stem else ("m4", "", stem)
    if not name:
        module, name = "m4", stem
    retail = M.unit_paths(module, name)["retail"]
    d = Path(tempfile.mkdtemp(prefix="b2-", dir=TMP))
    obj = d / "c.o"
    ok, log, used = M.build_like_install(src, obj, "GC/1.3", FLAGS, retail)
    if not ok:
        return {"unit": f"{module}:{name}", "src": str(src),
                "err": log.strip()[-400:]}
    sc = M.score(module, name, obj)
    a, b = M.section_bytes(obj), M.section_bytes(retail)
    secdiff = sorted(k for k in set(a) | set(b) if a.get(k) != b.get(k))
    ca, cr = insn_stream(obj), insn_stream(retail)
    sm = difflib.SequenceMatcher(a=ca, b=cr, autojunk=False)
    gs = [(t, i1, i2, j1, j2) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal"]
    return {"unit": f"{module}:{name}", "src": str(src), "pct": sc["pct"],
            "reloc": bool(sc.get("reloc_equal")), "secdiff": secdiff,
            "ngroups": len(gs), "words": len(ca), "rwords": len(cr),
            "gs": gs, "ca": ca, "cr": cr}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("dir")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--diff", default=None)
    ap.add_argument("--only", default=None)
    ap.add_argument("--json", default=None)
    ap.add_argument("--quiet-exact", action="store_true")
    ap.add_argument("--maxedit", type=int, default=10**9)
    a = ap.parse_args()
    srcs = sorted(list(Path(a.dir).glob("*.c")) + list(Path(a.dir).glob("*.cp")))
    if a.only:
        srcs = [s for s in srcs if a.only in s.stem]
    if not srcs:
        print("no candidates")
        return 1
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(build_one, srcs))
    exact = 0
    rows = []
    for r in sorted(res, key=lambda r: (r.get("pct", -1), -r.get("ngroups", 0))):
        if "err" in r:
            print(f"{r['unit']:22s} FAIL {r['err'].splitlines()[-1][:110]}")
            rows.append(r)
            continue
        good = (r["pct"] >= 100.0 and not r["secdiff"] and r["ngroups"] == 0
                and r["reloc"])
        exact += bool(good)
        rows.append(r)
        if good and a.quiet_exact:
            continue
        if r["ngroups"] > a.maxedit and not good:
            continue
        sd = ",".join(r["secdiff"]) if r["secdiff"] else "-"
        print(f"{r['unit']:22s} {r['pct']:6.2f}% reloc={int(r['reloc'])} "
              f"sec={sd:4s} edit={r['ngroups']:3d} words={r['words']}/{r['rwords']}")
    print(f"-- {len(res)} candidates, {exact} exact")
    if a.json:
        Path(a.json).write_text(json.dumps(rows))
    if a.diff:
        for r in res:
            if "err" in r or a.diff not in r["unit"]:
                continue
            print(f"\n=== {r['unit']} ({r['words']} vs {r['rwords']} words)")
            for tag, i1, i2, j1, j2 in r["gs"]:
                print(f"  {tag}: cand[{i1}:{i2}] retail[{j1}:{j2}]")
                for x in r["ca"][i1:i2]:
                    print(f"     - {x}")
                for y in r["cr"][j1:j2]:
                    print(f"     + {y}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
