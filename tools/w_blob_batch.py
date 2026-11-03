#!/usr/bin/env python3
"""w_blob_batch.py - score a directory of candidate sources, one unit per file.

File naming:  <unit>.c  or  <module>__<unit>.c  (module defaults to m4).
Optional sidecar <file>.json: {"unit": "...", "compiler": "...", "flags": [...]}

usage: w_blob_batch.py <dir> [--compiler GC/1.3] [--jobs 4] [--min 90]
"""
import sys, json, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M

TMP = Path("/var/tmp/w_blob/tmp")
TMP.mkdir(parents=True, exist_ok=True)


def words(path):
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(path)])
    out = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                out.append(bytes.fromhex(p[1].replace(" ", "")))
            except ValueError:
                continue
    return out


def unit_of(src):
    side = src.with_suffix(".json")
    if side.is_file():
        return json.loads(side.read_text())
    stem = src.stem
    if "__" in stem:
        mod, _, name = stem.partition("__")
        return {"unit": f"{mod}:{name}"}
    return {"unit": f"m4:{stem}"}


def one(args):
    src, comp, flags = args
    meta = unit_of(src)
    unit = meta["unit"]
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    d = Path(tempfile.mkdtemp(prefix="bt-", dir=TMP))
    obj = d / "c.o"
    ok, log, used = M.build_like_install(src, obj, meta.get("compiler", comp),
                                         meta.get("flags", flags), retail)
    if not ok:
        return {"unit": unit, "src": str(src), "err": log.strip().splitlines()[-1][:100]}
    sc = M.score(module, name, obj)
    a, b = words(obj), words(retail)
    nd = sum(1 for i in range(max(len(a), len(b)))
             if i >= len(a) or i >= len(b) or a[i] != b[i])
    return {"unit": unit, "src": str(src), "pct": sc["pct"], "reloc": sc.get("reloc_equal"),
            "sections": sc.get("sections"), "ndiff": nd, "ok": sc["ok"]}


def main():
    d = Path(sys.argv[1])
    comp = "GC/1.3"
    flags = ["-O4,p", "-sdata", "0", "-sdata2", "0"]
    jobs = 4
    a = sys.argv[2:]
    if "--compiler" in a:
        comp = a[a.index("--compiler") + 1]
    if "--flags" in a:
        flags = a[a.index("--flags") + 1].split()
    if "--jobs" in a:
        jobs = int(a[a.index("--jobs") + 1])
    srcs = sorted(p for p in d.glob("*.c"))
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        res = list(ex.map(one, [(p, comp, flags) for p in srcs]))
    good = [r for r in res if r.get("ok")]
    res.sort(key=lambda r: (-(r.get("pct") or 0), r.get("ndiff", 999)))
    for r in res:
        if "err" in r:
            print(f"{r['unit']:22s} FAIL {r['err']}")
        else:
            print(f"{r['unit']:22s} {r['pct']:6.2f}% reloc={int(bool(r['reloc']))} "
                  f"sec={'ok' if r['sections'] and r['sections'].get('.text')=='ok' else r['sections']} "
                  f"diff={r['ndiff']}")
    print(f"-- {len(res)} candidates, {len(good)} exact")
    return 0


if __name__ == "__main__":
    sys.exit(main())
