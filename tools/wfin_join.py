#!/usr/bin/env python3
"""w_sdkfin: is a remaining unit exact in its reduced translation unit (a join)?"""
from __future__ import annotations
import argparse, json, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
import w_sdkcarve as W  # noqa: E402
from wsa_join import reduce_tu


def one(row: dict, an: dict) -> dict:
    unit = row["unit"]
    tu = an.get(unit, {})
    sdk = ROOT / tu.get("sdk_src", "")
    if not sdk.is_file():
        return {"unit": unit, "error": "no sdk"}
    fn = tu["func"]
    retail = M.unit_paths("main", unit)["retail"]
    rtext = M.section_bytes(retail).get(".text", b"")
    out = Path("/var/tmp/w_sdkfin/reduced")
    out.mkdir(parents=True, exist_ok=True)
    src = out / f"{unit}.c"
    src.write_text(reduce_tu(sdk, fn))
    obj = out / f"{unit}.o"
    for flags in (["-O4,p"], ["-O4,p", "-opt", "nopeephole"]):
        ok, log = M.build(src, obj, tu.get("compiler", "GC/1.2.5n"),
                          ["-i", f"src/sdk/{sdk.parent.name}"] + flags)
        if not ok:
            return {"unit": unit, "error": "build failed", "log": log[-300:]}
        data = M.section_bytes(obj).get(".text", b"")
        rng = None
        for line in M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only",
                           str(obj)]).stdout.splitlines():
            p = line.split()
            if len(p) == 3:
                p = [p[0], "0", p[1], p[2]]
            if len(p) == 4 and p[3] == fn:
                rng = (int(p[0], 16), int(p[1], 16))
        if rng is None:
            return {"unit": unit, "error": "function missing"}
        body = data[rng[0]:rng[0] + rng[1]]
        if body == rtext:
            return {"unit": unit, "join": True, "bytes": len(rtext), "flags": flags}
    return {"unit": unit, "join": False, "bytes": len(rtext)}


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--gen", default="/var/tmp/w_sdkfin/gen.json")
    ap.add_argument("--analyze", default="/var/tmp/w_sdkfin/analyze.json")
    ap.add_argument("--json", default="/var/tmp/w_sdkfin/join.json")
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    rows = [r for r in json.loads(Path(a.gen).read_text()) if not r.get("text_exact")]
    an = {r["unit"]: r for r in json.loads(Path(a.analyze).read_text())}
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        res = list(pool.map(lambda r: one(r, an), rows))
    Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
    j = [r for r in res if r.get("join")]
    print(f"{len(j)}/{len(res)} exact in a reduced TU (join), {sum(r.get('bytes', 0) for r in j)} B")
    for r in res:
        print(("JOIN " if r.get("join") else "no   "),
              f"{r['unit']:22} {r.get('bytes', 0):5} {r.get('error', '')}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
