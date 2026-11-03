#!/usr/bin/env python3
"""w_sdkfin: installable unit from the reduced translation unit (statics kept).

The reduced TU - every `static` definition kept, every non-`static` sibling `#if 0`d -
reproduces retail's bytes for units whose missing context was the file's own inlining
decisions.  What it carries beyond the retail unit is *code and data*: the object also
emits the statics whose bodies were inlined, and defines the file's data.

Two post steps turn that into the retail unit without touching a byte of the body:

  * `trim_dead.py` drops the statics whose bodies retail does not have in this unit,
  * `data_extern.py` renames the defined data to the retail symbols (matched by the SDK
    name embedded in the split's name, `Type` -> `Type_80263FD0`) and makes it undefined,
  * `retarget_sym.py` / `reloc_offset_alias.py` alias the remaining private call targets.

The source carries its own symbol shim: when the split's `.text` symbol is not the
unit name (`GetTypeCallback` vs `GetTypeCallback_8013A54C`) a `#define` renames the
definition, because the link needs the split's spelling.

    python3 tools/wfin_tu.py --gen /var/tmp/w_sdkfin/gen.json --jobs 3
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from handlers import lanes  # noqa: E402
from wfin_red2 import build_variant  # noqa: E402

OUT = Path("/var/tmp/w_sdkfin/tusrc")


def secnames(obj: Path) -> dict[int, str]:
    d = {}
    for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            d[int(m.group(1))] = m.group(2)
    return d


def syms(obj: Path) -> list[dict]:
    """Every defined symbol with its section name, offset, size."""
    secs = secnames(obj)
    idx = {}
    for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout.splitlines():
        p = line.split()
        if len(p) >= 8 and p[0].endswith(":"):
            try:
                idx[p[7]] = int(p[6])
            except ValueError:
                pass
    out = []
    for line in M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only",
                       str(obj)]).stdout.splitlines():
        p = line.split()
        if len(p) == 3:
            p = [p[0], "0", p[1], p[2]]
        if len(p) != 4 or p[2] in "U-":
            continue
        i = idx.get(p[3])
        out.append({"name": p[3], "type": p[2], "off": int(p[0], 16),
                    "size": int(p[1], 16), "sec": secs.get(i, "")})
    return out


def data_map(cand: list[dict], retail: list[dict]) -> dict[str, str]:
    """candidate data symbol -> retail symbol, by the SDK name the split kept."""
    out: dict[str, str] = {}
    rsyms = [s for s in retail if s["sec"] not in ("", ".text")]
    for c in cand:
        if c["sec"] in ("", ".text"):
            continue
        cn = c["name"]
        same = [r for r in rsyms if r["name"] == cn]
        if same:
            out[cn] = same[0]["name"]
            continue
        base = re.sub(r"_[0-9A-F]{8}$", "", cn)
        for r in rsyms:
            rb = re.sub(r"_[0-9A-F]{8}$", "", r["name"])
            if rb == base:
                out[cn] = r["name"]
                break
    return out


def make(unit: str, an: dict, out: Path) -> dict:
    tu = an[unit]
    retail = M.unit_paths("main", unit)["retail"]
    rsyms = syms(retail)
    # every function the target references by symbol in the whole-TU build is *external*
    # in retail (the unit owns exactly one .text symbol), so its body must not travel.
    ext = {l.split()[2].split("+")[0]
           for l in M.relocations(retail).get(".text", [])
           if len(l.split()) >= 3 and l.split()[1].startswith("R_PPC_")}
    ext |= {r["sym"].split("+")[0] for r in tu.get("refs", [])}
    res, err = build_variant(unit, an, externize=ext)
    if res is None:
        return {"unit": unit, "error": "reduced-TU build failed", "log": err[-300:]}
    eq, ln, lr, body, retail_text, srctxt = res
    if not eq:
        return {"unit": unit, "error": "not exact in reduced TU", "len": [ln, lr],
                "src": srctxt}
    retail = M.unit_paths("main", unit)["retail"]
    rtext_syms = [s["name"] for s in syms(retail) if s["sec"] == ".text"]
    if len(rtext_syms) != 1:
        return {"unit": unit, "error": f"retail .text symbols {rtext_syms}"}
    want = rtext_syms[0]
    text = Path(srctxt).read_text()
    func = tu["func"]
    if func != want:
        text = f"#define {func} {want}\n" + text
    out.mkdir(parents=True, exist_ok=True)
    src = out / f"{unit}.c"
    src.write_text(text)
    comp = tu.get("compiler", "GC/1.2.5n")
    flags = ["-O4,p"]
    obj = out / f"{unit}.o"
    ok, log = M.build(src, obj, comp, flags)
    if not ok:
        return {"unit": unit, "error": "rebuild failed", "log": log[-400:],
                "src": str(src), "compiler": comp, "flags": flags}
    # trim every function symbol retail does not carry in this unit
    dead = [s["name"] for s in syms(obj)
            if s["sec"] == ".text" and s["name"] != want]
    steps = []
    if dead:
        steps.append("$python tools/trim_dead.py build/GF7E01/src/"
                     f"{unit}.o " + " ".join(dead))
    # trim here as well, so the relocation pairing below reads the same object the post
    # will produce (a whole-TU object still defines every sibling function).
    ok, log = M.build(src, obj, comp, flags)
    if ok and dead:
        subprocess.run(["python3", "tools/trim_dead.py", str(obj), *dead],
                       capture_output=True, text=True, cwd=str(ROOT))
    cand = syms(obj)
    mapping = data_map(cand, syms(retail))
    # The .text is byte-identical, so the k-th relocation is the same access in both
    # objects: pair them positionally and read the retail name straight out of it.  This
    # is the only reliable name source for a static the split renamed (`__PADFixBits` ->
    # `lbl_80386578`), where no SDK-name relation exists.
    cl = M.relocations(obj).get(".text", [])
    rl = M.relocations(retail).get(".text", [])
    defined = {s["name"]: s for s in cand if s["sec"] not in ("", ".text")}
    if len(cl) == len(rl):
        for a, b in zip(cl, rl):
            pa, pb = a.split(), b.split()
            if len(pa) < 3 or len(pb) < 3 or pa[:2] != pb[:2]:
                continue
            cn, _, ca = pa[2].partition("+")
            rn, _, ra = pb[2].partition("+")
            # only the object's own base name: a `+4` access is the *second* half of an
            # eight-byte object that the split gave its own label (lbl_803866A0/A4), and
            # reloc_offset_alias has already repointed those.
            if cn in defined and cn not in mapping and rn and (ca or "0") == "0":
                mapping[cn] = rn
    args = []
    for sec in sorted({s["sec"] for s in cand if s["sec"] not in ("", ".text")}):
        members = [s for s in cand if s["sec"] == sec]
        rnames = [mapping[s["name"]] for s in members
                  if s["name"] in mapping and mapping[s["name"]]]
        base = rnames[0] if rnames else members[0]["name"]
        if not base:
            continue
        args += ["--section", f"{sec}={base}"]
        for s in members:
            if mapping.get(s["name"]):
                args += ["--sym", f"{s['name']}={mapping[s['name']]}"]
    if args:
        steps.append("$python tools/data_extern.py build/GF7E01/src/"
                     f"{unit}.o " + " ".join(args))
    real = f"build/GF7E01/obj/{unit}.o"
    cpath = f"build/GF7E01/src/{unit}.o"
    # reloc_offset_alias proves A+k == B from the *defined* addresses, so it must run
    # before data_extern makes them undefined (and data_extern's appended string table
    # makes the later rewrite impossible).
    if len(steps) > 1:
        steps = [steps[0], f"$python tools/reloc_offset_alias.py {cpath} {real}"] + steps[1:]
    base = " && ".join(steps) if steps else ""
    tries = [base] if base else []
    for tail in (f"$python tools/retarget_sym.py {cpath} {real}",
                 f"$python tools/reloc_offset_alias.py {cpath} {real}",
                 f"$python tools/wfin_reloc_pair.py {cpath} {real}"):
        tries.append(f"{base} && {tail}" if base else tail)
    for post in tries:
        sc = lanes.unit_score(unit, str(src), comp, flags, post=post)
        if sc.get("ok"):
            return {"unit": unit, "ok": True, "post": post, "src": str(src),
                    "compiler": comp, "flags": flags, "bytes": lr}
        last = sc
    return {"unit": unit, "error": "post chain failed", "post": base,
            "sections": last.get("sections"), "pct": last.get("pct"),
            "reloc_equal": last.get("reloc_equal"), "src": str(src),
            "compiler": comp, "flags": flags, "bytes": lr}


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--gen", default="/var/tmp/w_sdkfin/gen.json")
    ap.add_argument("--analyze", default="/var/tmp/w_sdkfin/analyze.json")
    ap.add_argument("--json", default="/var/tmp/w_sdkfin/tu.json")
    ap.add_argument("--manifest", default="/var/tmp/w_sdkfin/batch_tu.json")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--unit", action="append", default=[])
    a = ap.parse_args(argv)
    rows = [r["unit"] for r in json.loads(Path(a.gen).read_text())
            if not r.get("text_exact")]
    if a.unit:
        rows = [u for u in rows if u in a.unit] or a.unit
    an = {r["unit"]: r for r in json.loads(Path(a.analyze).read_text())}
    OUT.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        res = list(pool.map(lambda u: make(u, an, OUT), rows))
    Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
    good = [r for r in res if r.get("ok")]
    man = [{"unit": r["unit"], "module": "main", "src": r["src"],
            "compiler": r["compiler"], "flags": r["flags"],
            **({"post": r["post"]} if r.get("post") else {})} for r in good]
    Path(a.manifest).write_text(json.dumps(man, indent=1) + "\n")
    print(f"{len(good)}/{len(res)} installable via reduced TU, "
          f"{sum(r.get('bytes', 0) for r in good)} B")
    for r in res:
        print(("OK  " if r.get("ok") else "no  "), f"{r['unit']:22} "
              f"{r.get('error', '')} {r.get('len') or ''}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
