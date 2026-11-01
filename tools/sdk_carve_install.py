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
import subprocess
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


def plan_from_db(db: str) -> list[dict]:
    """The carved units as the split and the run table agree on them.

    A unit is carved iff a 100% run's range is exactly a block the carve wrote into
    splits.txt and the unit is named after that run's source file. The join is by
    range, so a stale run row from an earlier layout cannot claim a unit it does not
    cover.
    """
    blocks = C.split_ranges()
    conn = sqlite3.connect(db)
    out: list[dict] = []
    for row in conn.execute(
            "select unit, file, start, end, names, names_sdk from run "
            "where pct >= 100.0 order by start"):
        _auto, file, start, end, names, sdk = row
        stem = Path(file).stem
        hit = next((n for n, (lo, hi) in blocks.items()
                    if lo == start and hi == end and n.startswith(stem)), None)
        if not hit:
            continue
        out.append({"unit": hit, "file": file, "start": start, "end": end,
                    "names": names.split(","), "sdk": sdk.split(","), "src": ""})
    return out


def retail_funcs(module: str, unit: str) -> list[tuple[str, str]]:
    """[(name, type)] for a carved unit's function symbols, in address order.

    `tools/sdk_tu.retail_symbols` accepts only T/t, which is right for a unit whose
    function table is the ground truth. A carved slice is not: dtk emits `.weak` for a
    function the retail object defines weakly (`PPCMtdec`, `PPCHalt` in PPCArch), so a
    T/t-only reader sees 20 of the 22 functions the run covers and every name after the
    first weak one pairs with the wrong body - which then compiles into a file full of
    bogus `#define`s. Weak definitions have addresses and bodies like any other.
    """
    retail = M.unit_paths(module, unit)["retail"]
    out = subprocess.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only",
                          str(retail)], capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in ("T", "t", "W", "w"):
            rows.append((int(p[0], 16), p[3], p[2]))
    return [(n, t) for _, n, t in sorted(rows)]


def attempt(module: str, unit: str, run: dict, out: Path) -> dict:
    """Compile, trim, rename and de-own one carved run until it can replace its unit."""
    retail = M.unit_paths(module, unit)["retail"]
    syms = retail_funcs(module, unit)
    names = [n for n, _t in syms]
    if not names:
        return {"verdict": "no retail symbols"}
    glob = {n for n, t in syms if t in ("T", "W")}
    src = ROOT / "src" / "sdk" / run["file"]
    includes = sdk_emit.headers_for(str(src))
    best: dict = {"verdict": "no candidate"}
    for inline in (False, True):
        defines: dict[str, str] = {}
        res: dict = {"verdict": "no round"}      # best scored round of this variant
        for _round in range(6):
            cand = out / f"{unit}{'.inl' if inline else ''}.c"
            body = T.emit(src, run["sdk"], names, defines,
                          {s for r, s in zip(names, run["sdk"]) if r in glob}, inline)
            cand.write_text("\n".join(includes) + "\n\n" + body)
            obj = out / "obj" / f"{cand.stem}.o"
            ok, log = M.build(cand, obj, C.COMPILER, C.FLAGS)
            if not ok:
                fail = {"verdict": "build: " + (log.strip().splitlines()[-1][:140] if log
                                                else "compile"), "src": str(cand)}
                res = fail if res.get("pct") is None else res
                break
            trim = T.extra_functions(obj, retail)
            if trim:
                subprocess.run([sys.executable, str(ROOT / "tools" / "trim_dead.py"),
                                str(obj), *trim], capture_output=True, cwd=ROOT, check=False)
            sc = M.score(module, unit, obj)
            if sc["pct"] == 100.0:
                # Storage first: `extern_args` gives up the sections retail's unit does not
                # own, and the alias tools need the two objects to have the same sections
                # before they will pair the relocation streams (link_alias refuses a
                # candidate with a private `.data`, so renaming before this step is a no-op).
                args = T.extern_args(obj, retail)
                if args:
                    subprocess.run([sys.executable, str(ROOT / "tools" / "data_extern.py"),
                                    str(obj), *args], capture_output=True, cwd=ROOT, check=False)
                T.post_chain(obj, retail)
                sc = M.score(module, unit, obj)
                if sc["pct"] == 100.0 and sc.get("reloc_equal") and not sc["extra_sections"]:
                    post = ST.post_command(module, unit, trim, args) if (trim or args) else ""
                    return {"verdict": "clean", "src": str(cand), "pct": sc["pct"],
                            "trim": trim, "extern": args, "defines": defines,
                            "post": post, "extra": ""}
            res = {"verdict": f"pct={sc['pct']:.2f} reloc={sc.get('reloc_equal')} "
                              f"extra={sc['extra_sections']}",
                   "src": str(cand), "pct": sc["pct"]}
            # A rename is only expressible as a `#define`, so a compiler-local name
            # (`@81`, `...data.0`) cannot be one: those belong to the object-level post
            # chain, which is what handles pools and pools' addresses. Emitting
            # `#define @81 ...` turns a name mismatch into a syntax error and throws
            # away an otherwise exact body.
            fix = {k: v for k, v in T.rename_from(obj, retail, T.ours_defined(obj)).items()
                   if re.match(r"^[A-Za-z_]\w*$", k) and re.match(r"^[A-Za-z_]\w*$", v)}
            if not fix or any(k in defines for k in fix):
                break
            defines.update(fix)
        if best.get("verdict") == "no candidate" or (res.get("pct") or 0) > (best.get("pct") or 0):
            best = res
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--plan", default="", help="carve_plan.json; default: join the run "
                                              "table against the carve's splits blocks")
    ap.add_argument("--out", default="/var/tmp/w_carve2/inst")
    ap.add_argument("--manifest", default="")
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--db", default=str(DB))
    a = ap.parse_args(argv)

    out = Path(a.out)
    (out / "obj").mkdir(parents=True, exist_ok=True)
    if a.plan:
        plan = [e for e in json.loads(Path(a.plan).read_text()) if e.get("src")
                or (e.get("sdk") and e.get("names"))]
    else:
        plan = plan_from_db(a.db)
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
