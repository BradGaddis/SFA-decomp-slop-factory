#!/usr/bin/env python3
"""w_repair: replicate install_units.verify for a batch before submitting it.

`w_repair_triage` answers "does this object reproduce retail's sections". That is
necessary but not sufficient: the install preflight also rejects a candidate whose
own symbol has the wrong binding, whose object defines a global another object in
the link already defines, or whose undefined references nothing in the link
provides (the `link-undefined` revert reason).

    python3 tools/w_repair_verify.py --manifest /var/tmp/w_repair/man.json
    python3 tools/w_repair_verify.py --units u1,u2 --src-dir /var/tmp/w_repair/cands

Writes one JSON verdict per unit to /var/tmp/w_repair/verify/ and a cleaned
manifest next to the input. Read-only with respect to the tree.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WORK = Path("/var/tmp/w_repair")
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
VERSION = "GF7E01"


def link_objects(module: str) -> list[str]:
    text = (ROOT / "build.ninja").read_text(errors="replace").splitlines()
    target = "build build/GF7E01/main.elf: link" if module == "main" \
        else f"build build/GF7E01/{module}/{module}.plf: link"
    start = next((i for i, l in enumerate(text) if l.startswith(target)), None)
    if start is None:
        return []
    out: list[str] = []
    for line in text[start:]:
        if not line.strip():
            break
        out += re.findall(r"(build/GF7E01/[\w/]+\.o)", line)
    return out


def nm_table(paths: list[str]) -> tuple[dict[str, set[str]], dict[str, set[str]]]:
    """(defined symbol -> objects, undefined symbol -> objects)."""
    defined: dict[str, set[str]] = {}
    undefined: dict[str, set[str]] = {}
    for i in range(0, len(paths), 300):
        out = subprocess.run([str(NM), "--extern-only", *paths[i:i + 300]],
                             capture_output=True, text=True, cwd=ROOT).stdout
        cur = ""
        for line in out.splitlines():
            if line.endswith(":") and ".o" in line:
                cur = Path(line[:-1]).stem
                continue
            parts = line.split()
            if len(parts) < 3:
                continue
            name, typ = parts[2], parts[1]
            if typ == "U":
                undefined.setdefault(name, set()).add(cur)
            else:
                defined.setdefault(name, set()).add(cur)
    return defined, undefined


def nm_one(obj: Path) -> tuple[dict[str, str], dict[str, str]]:
    out = subprocess.run([str(NM), "--extern-only", str(obj)],
                         capture_output=True, text=True, cwd=ROOT).stdout
    d: dict[str, str] = {}
    u: dict[str, str] = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) < 3:
            continue
        if parts[1] == "U":
            u[parts[2]] = "U"
        else:
            d[parts[2]] = parts[1]
    return d, u


def run_chain(obj: Path, retail: Path, stem: str, module: str, has_manifest_post: bool) -> None:
    """The rest of install_units.verify's post chain, after prepare_candidate.

    prepare_candidate stops after the *registered* post and does not run the aliases the
    build appends to every unit (link_alias/reloc_offset_alias/autopost), nor the pool and
    jump-table retargets. The install preflight does, so a unit that references an SDK name
    the split spells `fn_...` measures "relocations differ" here and installs cleanly.
    This reproduces the missing steps on the already-post-processed object.
    """
    env = dict(os.environ)
    env.setdefault("MWCC_TMP", str(WORK / "tmp"))
    tools = ["link_alias.py", "reloc_offset_alias.py", "autopost.py"]
    if not has_manifest_post:
        tools += ["jumptable_sym.py", "pool_sym.py"]
    for tool in tools:
        p = ROOT / "tools" / tool
        if p.is_file():
            subprocess.run([sys.executable, str(p), str(obj), str(retail)],
                           capture_output=True, check=False, cwd=ROOT, env=env)
    try:
        renames = json.loads((ROOT / "config" / "GF7E01" / "extab_rename.json").read_text()).get(stem)
    except Exception:  # noqa: BLE001
        renames = None
    if renames:
        p = ROOT / "tools" / "extab_rename.py"
        if p.is_file():
            subprocess.run([sys.executable, str(p), str(obj), *renames],
                           capture_output=True, check=False, cwd=ROOT, env=env)


def check(batch: list[dict], jobs: int = 4) -> list[dict]:
    from concurrent.futures import ThreadPoolExecutor  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import match as M  # noqa: PLC0415

    WORK.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    outdir = WORK / "verify"
    outdir.mkdir(exist_ok=True)

    def build(entry: dict) -> dict:
        unit, src = entry["unit"], entry["src"]
        rec = {"unit": unit, "src": src, "ok": False, "problems": []}
        try:
            out = prepare_candidate(unit, src, entry.get("compiler"), entry.get("flags"),
                                    entry.get("post") or "")
        except Exception as exc:  # noqa: BLE001
            rec["problems"].append(f"prepare: {type(exc).__name__}: {exc}"[:400])
            return rec
        if not out.get("built"):
            rec["problems"].append("compile: " + (out.get("error") or "")[-400:])
            return rec
        zero = outdir / (unit.replace(":", "__") + ".o")
        subprocess.run(["cp", out["obj"], str(zero)], check=False)
        has_manifest_post = bool(entry.get("post"))
        run_chain(zero, Path(out["retail"]), out["unit"], out["module"], has_manifest_post)
        score = M.score(out["module"], out["unit"], zero)
        out["score"] = score
        rec.update(module=out["module"], stem=out["unit"], obj=str(zero),
                   retail=out["retail"], pct=(out["score"] or {}).get("pct"),
                   reloc_equal=bool((out["score"] or {}).get("reloc_equal")),
                   post=list(out.get("post") or []), post_ok=out.get("post_ok", True))
        if not rec["reloc_equal"] or rec["pct"] != 100.0:
            rec["problems"].append(f"score {rec['pct']}% reloc_equal={rec['reloc_equal']}")
        if not out.get("post_ok", True):
            rec["problems"].append("post failed: " + (out.get("post_log") or "")[-300:])
        # full section map, NOBITS sizes included
        try:
            rs = M.section_map(Path(rec["retail"]))
            cs = M.section_map(Path(rec["obj"]))
            for name in sorted(rs):
                if name not in cs:
                    rec["problems"].append(f"{name} missing (retail {rs[name][1]} B)")
                elif cs[name][1] != rs[name][1]:
                    rec["problems"].append(f"{name} {cs[name][1]} B vs retail {rs[name][1]} B")
                elif cs[name][2] != rs[name][2]:
                    rec["problems"].append(f"{name} contents differ")
            for name in sorted(set(cs) - set(rs)):
                if cs[name][1]:
                    rec["problems"].append(f"{name} not in retail ({cs[name][1]} B)")
        except Exception as exc:  # noqa: BLE001
            rec["problems"].append(f"section_map: {exc}"[:300])
        # binding of the unit symbol
        rd, _ru = nm_one(Path(rec["retail"]))
        cd, cu = nm_one(Path(rec["obj"]))
        stem = rec["stem"]
        want, got = rd.get(stem, ""), cd.get(stem, "")
        rec["binding"] = [want, got]
        if want and got and want.isupper() != got.isupper():
            rec["problems"].append(f"binding {got!r} vs retail {want!r}")
        if want and not got:
            rec["problems"].append(f"does not define {stem}")
        rec["defined"] = sorted(cd)
        rec["undefined"] = sorted(cu)
        return rec

    with ThreadPoolExecutor(max_workers=jobs) as pool:
        recs = list(pool.map(build, batch))

    # link-wide symbol tables, excluding every object whose stem is in this batch (the
    # candidate replaces that object when installed)
    stems = {r.get("stem") or r["unit"].split(":")[-1] for r in recs}
    mods = sorted({r.get("module", "main") for r in recs})
    for rec in recs:
        if rec["problems"] and not rec.get("obj"):
            continue
    link_def: dict[str, set[str]] = {}
    link_undef: dict[str, set[str]] = {}
    for module in mods:
        paths = [p for p in link_objects(module)
                 if Path(p).stem not in stems]
        if not paths:
            for rec in recs:
                rec["problems"].append(f"no link object list for module {module}")
            continue
        d, u = nm_table(paths)
        for k, v in d.items():
            link_def.setdefault(k, set()).update(v)
        for k, v in u.items():
            link_undef.setdefault(k, set()).update(v)

    batch_def: dict[str, list[str]] = {}
    for rec in recs:
        if not rec.get("obj"):
            continue
        for s in rec.get("defined", []):
            batch_def.setdefault(s, []).append(rec["unit"])
    for rec in recs:
        if not rec.get("obj"):
            continue
        unit = rec["unit"]
        for s in rec.get("defined", []):
            owners = [o for o in batch_def.get(s, []) if o != unit]
            if s in link_def:
                rec["problems"].append(
                    f"multiply-defined: {s} also in {sorted(link_def[s])[:3]}")
            elif owners:
                rec["problems"].append(f"multiply-defined in batch: {s} also {owners}")
        missing = [s for s in rec.get("undefined", [])
                   if s not in link_def and s not in batch_def]
        if missing:
            rec["problems"].append("undefined: " + ", ".join(missing[:8]))
        rec["ok"] = not rec["problems"]
    return recs


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--out", default="")
    a = ap.parse_args(argv)
    batch = json.loads(Path(a.manifest).read_text())
    recs = check(batch, a.jobs)
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / "verify").mkdir(exist_ok=True)
    stem = Path(a.manifest).stem
    (WORK / f"verdict-{stem}.json").write_text(json.dumps(recs, indent=1))
    clean = []
    by_unit = {e["unit"]: e for e in batch}
    for r in recs:
        if not r["ok"]:
            continue
        src = by_unit.get(r["unit"], {})
        e = {"unit": r["unit"], "src": r["src"]}
        if ":" in r["unit"]:
            e["module"] = r["unit"].split(":", 1)[0]
        for key in ("compiler", "flags", "post"):
            if src.get(key):
                e[key] = src[key]
        clean.append(e)
    good = WORK / (a.out or f"clean-{stem}.json")
    good.write_text(json.dumps(clean, indent=1) + "\n")
    for r in recs:
        if r["ok"]:
            print(f"  OK   {r['unit']}")
        else:
            print(f"  FAIL {r['unit']}: " + "; ".join(r["problems"])[:400])
    print(f"verify: {len(clean)}/{len(recs)} clean -> {good}")
    return 0 if len(clean) == len(recs) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
