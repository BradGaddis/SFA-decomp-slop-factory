#!/usr/bin/env python3
"""Build an install manifest for the units a carve (`tools/sdk_carve.py`) just cut out.

A carve proves a run of retail functions is a contiguous slice of one shipped SDK
translation unit, but "the bodies are byte-exact" is not "the object can replace the
split unit": the shipped sources are a later revision, so the object can carry extra
bodies (trim_dead), own storage retail keeps in another unit (data_extern), and call
symbols by the names this revision uses (a `#define` from rename_from). Each of those
is mechanical and each one, left undone, shows up as `reloc_equal=False`.

This runs that chain per carved unit against the unit's own retail object - which only
exists once the split has been written - and writes the manifest that
`tools/install_units.py` consumes. Units the chain cannot close stay in the tree as
their generated assembly unit; nothing here edits the split.

    python3 tools/sdk_carve_install.py --plan /var/tmp/w_carve2/carve_plan.json \\
        --out /var/tmp/w_carve2/inst --manifest /var/tmp/w_carve2/install.json
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sdk_carve as C  # noqa: E402
import sdk_emit  # noqa: E402
import sdk_statics as ST  # noqa: E402
import sdk_tu as T  # noqa: E402

DB = ROOT / "scratch" / "data" / "sdk_carve.db"
SCHEMA = """
create table if not exists candidate (
  unit text, src text, compiler text, flags text, pct real, reloc int, extra text,
  trim text, extern text, defines text, post text, verdict text, ts text,
  primary key (unit));
"""


def attempt(module: str, unit: str, run: dict, out: Path) -> dict:
    """Compile, trim, rename and de-own one carved run until it can replace its unit."""
    retail = M.unit_paths(module, unit)["retail"]
    syms = T.retail_symbols(module, unit)
    names = [n for n, _t in syms]
    if not names:
        return {"verdict": "no retail symbols"}
    glob = {n for n, t in syms if t == "T"}
    src = ROOT / "src" / "sdk" / run["file"]
    includes = sdk_emit.headers_for(str(src))
    res: dict = {"verdict": ""}
    for inline in (False, True):
        defines: dict[str, str] = {}
        for _round in range(6):
            cand = out / f"{unit}{'.inl' if inline else ''}.c"
            body = T.emit(src, run["sdk"], names, defines,
                          {s for r, s in zip(names, run["sdk"]) if r in glob}, inline)
            cand.write_text("\n".join(includes) + "\n\n" + body)
            obj = out / "obj" / f"{cand.stem}.o"
            ok, log = M.build(cand, obj, C.COMPILER, C.FLAGS)
            if not ok:
                res = {"verdict": "build: " + (log.strip().splitlines()[-1][:140] if log
                                               else "compile"), "src": str(cand)}
                break
            trim = T.extra_functions(obj, retail)
            if trim:
                import subprocess
                subprocess.run([sys.executable, str(ROOT / "tools" / "trim_dead.py"),
                                str(obj), *trim], capture_output=True, cwd=ROOT, check=False)
            sc = M.score(module, unit, obj)
            clean = (sc["pct"] == 100.0 and sc.get("reloc_equal") and not sc["extra_sections"])
            if clean:
                fix = T.rename_from(obj, retail, T.ours_defined(obj))
                if fix and not any(k in defines for k in fix):
                    defines.update(fix)
                    continue
                T.post_chain(obj, retail)
                sc = M.score(module, unit, obj)
                args = T.extern_args(obj, retail)
                if args:
                    import subprocess
                    subprocess.run([sys.executable, str(ROOT / "tools" / "data_extern.py"),
                                    str(obj), *args], capture_output=True, cwd=ROOT, check=False)
                    sc = M.score(module, unit, obj)
                if sc["pct"] == 100.0 and sc.get("reloc_equal") and not sc["extra_sections"]:
                    post = ST.post_command(module, unit, trim, args) if (trim or args) else ""
                    res = {"verdict": "clean", "src": str(cand), "pct": sc["pct"],
                           "trim": trim, "extern": args, "defines": defines,
                           "post": post, "extra": ""}
                    return res
                res = {"verdict": f"not clean after post: pct={sc['pct']:.2f} "
                                  f"reloc={sc.get('reloc_equal')} extra={sc['extra_sections']}",
                       "src": str(cand), "pct": sc["pct"]}
            else:
                res = {"verdict": f"pct={sc['pct']:.2f} reloc={sc.get('reloc_equal')} "
                                  f"extra={sc['extra_sections']}",
                       "src": str(cand), "pct": sc["pct"]}
            fix = T.rename_from(obj, retail, T.ours_defined(obj))
            if not fix or any(k in defines for k in fix):
                break
            defines.update(fix)
    return res


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--plan", required=True)
    ap.add_argument("--out", default="/var/tmp/w_carve2/inst")
    ap.add_argument("--manifest", default="")
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--db", default=str(DB))
    a = ap.parse_args(argv)

    out = Path(a.out)
    (out / "obj").mkdir(parents=True, exist_ok=True)
    plan = [e for e in json.loads(Path(a.plan).read_text()) if e["src"]]
    if a.unit:
        plan = [e for e in plan if e["unit"] in a.unit]
    conn = sqlite3.connect(a.db)
    conn.executescript(SCHEMA)
    manifest, clean, dirty = [], 0, 0
    for e in plan:
        res = attempt("main", e["unit"], {"file": e["file"], "sdk": e["sdk"],
                                         "names": e["names"]}, out)
        verdict = res["verdict"]
        print(f"  {e['unit']:16s} {e['end'] - e['start']:6d}B {verdict}", flush=True)
        if verdict == "clean":
            clean += 1
            manifest.append({"unit": e["unit"], "src": res["src"],
                             "compiler": C.COMPILER, "flags": C.FLAGS,
                             "post": res["post"]})
        else:
            dirty += 1
        conn.execute("insert or replace into candidate values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                     (e["unit"], res.get("src", ""), C.COMPILER, " ".join(C.FLAGS),
                      res.get("pct"), 1 if res.get("verdict") == "clean" else 0,
                      json.dumps(res.get("extra", "")), json.dumps(res.get("trim", [])),
                      json.dumps(res.get("extern", [])), json.dumps(res.get("defines", {})),
                      res.get("post", ""), verdict, __import__("time").time()))
        conn.commit()
    if a.manifest:
        Path(a.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
        print(f"manifest -> {a.manifest}  ({len(manifest)} clean / {dirty} not)")
    return 0 if clean else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
