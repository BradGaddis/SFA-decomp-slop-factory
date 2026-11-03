#!/usr/bin/env python3
"""w_sdk5: verify a candidate at its *install basename* through the install's whole chain.

`wfin_verify.py` compiles at the install name but runs only a manifest's own post step.
The installer (install_units.py, verify phase) additionally runs, in this order:

    manifest post            (only if the manifest carries one)
    registered unit_post     (config/GF7E01/unit_post.json, only if no manifest post)
    link_alias.py  reloc_offset_alias.py  autopost.py      (always)
    jumptable_sym.py  pool_sym.py                          (only if no manifest post)
    extab_rename.py                                        (if registered)

A candidate can therefore be exact in an install and look broken here, or the reverse. This
tool reproduces that order exactly against a candidate copied to `<stem>.c` (install name),
then requires `ok` AND `reloc_equal` AND every section retail owns to be present and equal.

    python3 tools/w5_verify.py <manifest.json> [--json out.json]
"""
from __future__ import annotations

import argparse
import json
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from wfin_tu import syms  # noqa: E402

CONF = ROOT / "config" / "GF7E01"
VERSION = "GF7E01"


def _chain(obj: Path, retail: Path, stem: str, module: str, post: str | None) -> list[str]:
    ran = []
    if post:
        cmd = post.replace("$python", sys.executable)
        for p in (f"build/{VERSION}/src/{stem}.o", f"build/{VERSION}/main/src/{stem}.o",
                  f"build/{VERSION}/{module}/src/{stem}.o"):
            cmd = cmd.replace(p, str(obj))
        subprocess.run(cmd, shell=True, capture_output=True, check=False, cwd=ROOT)
        ran.append("manifest_post")
    else:
        try:
            reg = json.loads((CONF / "unit_post.json").read_text())
        except Exception:
            reg = {}
        cmd = reg.get(f"{module}:{stem}") or reg.get(stem)
        if cmd:
            cmd = cmd.replace("$python", sys.executable)
            for p in (f"build/{VERSION}/src/{stem}.o", f"build/{VERSION}/main/src/{stem}.o",
                      f"build/{VERSION}/{module}/src/{stem}.o"):
                cmd = cmd.replace(p, str(obj))
            subprocess.run(cmd, shell=True, capture_output=True, check=False, cwd=ROOT)
            ran.append("unit_post")
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)
            ran.append(tool)
    if not post:
        for tool in ("jumptable_sym.py", "pool_sym.py"):
            t = ROOT / "tools" / tool
            if t.is_file():
                subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                               capture_output=True, check=False)
                ran.append(tool)
    try:
        renames = json.loads((CONF / "extab_rename.json").read_text()).get(stem)
    except Exception:
        renames = None
    if renames:
        subprocess.run([sys.executable, str(ROOT / "tools" / "extab_rename.py"),
                        str(obj), *renames], capture_output=True, check=False)
        ran.append("extab_rename.py")
    return ran


def one(entry: dict, work: Path) -> dict:
    unit = entry["unit"]
    module, _, stem = unit.rpartition(":")
    module = module or "main"
    d = Path(tempfile.mkdtemp(prefix=f"w5-{stem}-", dir=str(work)))
    src = d / f"{stem}.c"
    shutil.copyfile(entry["src"], src)
    comp = entry.get("compiler") or "GC/1.2.5n"
    flags = list(entry.get("flags") or ["-O4,p"])
    retail = M.unit_paths(module, stem)["retail"]
    obj = d / f"{stem}.o"
    ok, log = M.build(src, obj, comp, flags)
    if not ok:
        return {"unit": unit, "ok": False, "error": "compile", "log": log[-1200:]}
    cv = entry.get("compiler")
    if cv is None:
        cv = json.loads((CONF / "unit_mw.json").read_text()).get(stem)
        if cv and cv != comp:
            ok, log = M.build(src, obj, cv, json.loads(
                (CONF / "unit_flags.json").read_text()).get(stem) or flags)
            comp = cv
            if not ok:
                return {"unit": unit, "ok": False, "error": "compile", "log": log[-1200:]}
    ran = _chain(obj, retail, stem, module, entry.get("post"))
    sc = M.score(module, stem, obj)
    # the split .text symbol must be what this source defines
    want = [s["name"] for s in syms(retail) if s["sec"] == ".text"]
    txt = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", str(obj)]).stdout
    defined = [l.split()[-1] for l in txt.splitlines()
               if len(l.split()) >= 3 and l.split()[-2] in ("T", "t", "W", "w")]
    sections = sc.get("sections") or {}
    good = (bool(sc.get("ok")) and bool(sc.get("reloc_equal")) and bool(want)
            and all(w in defined for w in want)
            and not sc.get("extra_sections"))
    return {"unit": unit, "ok": good, "pct": sc.get("pct"),
            "reloc_equal": sc.get("reloc_equal"), "sections": sections,
            "want": want, "defined": defined, "chain": ran, "compiler": comp,
            "obj": str(obj), "src": str(src)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifests", nargs="+")
    ap.add_argument("--json", default="/var/tmp/w_sdk5/verify.json")
    ap.add_argument("--work", default="/var/tmp/w_sdk5/verify")
    a = ap.parse_args(argv)
    work = Path(a.work)
    work.mkdir(parents=True, exist_ok=True)
    entries = []
    for p in a.manifests:
        entries += json.loads(Path(p).read_text())
    res = [one(e, work) for e in entries]
    Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
    good = [r for r in res if r["ok"]]
    print(f"{len(good)}/{len(res)} verified at the install name")
    for r in res:
        if not r["ok"]:
            print("  FAIL", r["unit"], r.get("pct"), r.get("reloc_equal"),
                  r.get("sections"), r.get("error"))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
