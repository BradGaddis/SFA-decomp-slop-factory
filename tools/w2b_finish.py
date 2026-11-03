#!/usr/bin/env python3
"""Single-function unit from an SDK source, validated against the whole-TU build first.

Why the whole file comes first: the shipped object is one function of a whole SDK
translation unit, and the compiler's inlining of that file's `static` helpers happens in
that context.  Carving the body alone turns an inlined helper into an out-of-line call
(`__GXInitGX` measured 2320 B against retail's 2360 B), while copying every helper in
adds bodies retail does not have (2560 B).  The whole-TU object answers both questions in
one compile: if the function's bytes there do not equal retail's, the source revision
differs and no single-function recipe can close it; if they do, its relocation list says
exactly which helpers were inlined (no relocation) and which stayed calls.

    python3 tools/w2b_finish.py --unit main:__GXInitGX
    python3 tools/w2b_finish.py --units-file /var/tmp/w_sdk2b/open.json --jobs 2
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import w_sdkcarve as W  # noqa: E402
from w2b_typedef_fix import macro_snippets, typedef_snippets  # noqa: E402

OPTS = [
    ["-O4,p"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-DDEBUG"],
    ["-O4,p", "-DDEBUG", "-opt", "nopeephole"],
    ["-O4,s"],
    ["-O3,p"],
    ["-O3,p", "-opt", "nopeephole"],
    ["-O2,p"],
    ["-O4,p", "-schedule", "off"],
]


def static_defs(sdk: Path) -> set[str]:
    """Functions the SDK file defines `static` at column 0."""
    out = set()
    for line in sdk.read_text(errors="replace").splitlines():
        m = re.match(r"^static\s+[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;]*\)\s*\{?",
                     line)
        if m and ("{" in line or line.rstrip().endswith("{")):
            out.add(m.group(1))
    return out


def func_ranges(obj: Path) -> list[tuple[str, int, int]]:
    out = M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only", str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        p = line.split()
        if len(p) != 4 or p[2] not in ("T", "t"):
            continue
        rows.append((p[3], int(p[0], 16), int(p[1], 16)))
    return [r for r in rows if r[2]]


def whole_tu(sdk: Path, funcname: str, extra: list[str], rtext: bytes,
             prefer: tuple[str, list[str]] | None = None) -> dict | None:
    """Compile the whole SDK file; return the recipe whose `funcname` bytes match retail
    plus the set of symbols its relocations reference."""
    obj = Path("/var/tmp/w_sdk2b") / f"wtu_{sdk.stem}.o"
    last = None
    jobs = [(ver, opt) for ver in M.MW_VERSIONS for opt in OPTS]
    if prefer and (prefer[0], list(prefer[1])) in [(v, list(o)) for v, o in jobs]:
        want = (prefer[0], list(prefer[1]))
        jobs.remove(want)
        jobs.insert(0, want)
    for ver, opt in jobs:
            ok, log = M.build(sdk, obj, ver, extra + list(opt))
            if not ok:
                continue
            data = M.section_bytes(obj).get(".text", b"")
            ranges = func_ranges(obj)
            hit = next(((n, s, z) for n, s, z in ranges if n == funcname), None)
            if hit is None:
                return None
            _n, start, size = hit
            rels = M.relocations(obj).get(".text", [])
            refs = set()
            for line in rels:
                parts = line.split()
                off = int(parts[0], 16)
                if start <= off < start + size:
                    refs.add(parts[2].split("+")[0])
            if data[start:start + size] != rtext:
                last = {"compiler": ver, "flags": list(opt),
                        "len": len(data[start:start + size])}
                continue
            return {"compiler": ver, "flags": list(opt), "body": data[start:start + size],
                    "refs": refs, "obj": obj}
    return {"mismatch": last if "last" in dir() else None}


def assemble(unit: str, sdk: Path, dest: Path, inlined_helpers: set[str],
             keep_calls: set[str], funcname: str = "",
             include_helpers: bool = True) -> tuple[str, str]:
    stem = unit.split(":")[-1]
    funcname = funcname or stem
    if funcname not in W.defs_in(sdk):
        return "", ""
    body = W.extract(sdk, funcname)
    if body is None:
        return "", ""
    if funcname != stem:
        # the split's symbol for this unit is stripped (`fn_801443A4`); the shipped body is
        # the same code under its own name, so only the definition's spelling changes.
        body = re.sub(rf"\b{re.escape(funcname)}\b", stem, body)
    blocks = W.aggregate_blocks(sdk)
    macros = macro_snippets(sdk)
    inc = "".join(l + "\n" for l in W.includes(sdk))
    statics = static_defs(sdk)
    # helpers the whole-TU object shows no relocation to were inlined into the body: their
    # definitions must travel with it. Ones it *does* call stay extern declarations.
    helpers: list[str] = []
    helper_names: set[str] = set()
    pending = [] if not include_helpers else [n for n in statics
               if n in inlined_helpers and re.search(rf"\b{re.escape(n)}\b", body)]
    while pending:
        n = pending.pop()
        if n in helper_names or n in keep_calls:
            continue
        src_txt = W.extract(sdk, n)
        if src_txt is None:
            continue
        helper_names.add(n)
        helpers.append(src_txt)
    externs: dict[str, str] = {}
    for _ in range(6):
        # a helper body reads the file's own statics too (`issueCommand` in dvd.c uses
        # `autoInvalidation`, `executing`, `PauseFlag`), so it must be declared as well.
        W.autodeclare(body + "\n" + "\n".join(helpers), sdk, externs, blocks)
    for n in helper_names:
        externs.pop(n, None)
    head = [inc]
    used_macros = [s for n, s in macros
                   if re.search(rf"\b{re.escape(n[0])}\b", body + "\n" + "\n".join(helpers))]
    if used_macros:
        head.append("\n".join(used_macros))
    blob = (body + "\n" + "\n".join(externs.values()) + "\n" + "\n".join(helpers)
            + "\n".join(helper_names))
    chosen = []
    for _ in range(6):
        grew = False
        for names, snippet in typedef_snippets(sdk):
            if snippet in chosen or any(re.search(
                    rf"\b{re.escape(n)}\b\s*(?:\[[^\]]*\])?\s*[;,)]", blob) for n in names):
                continue
            if any(re.search(rf"\b{re.escape(n)}\b", blob) for n in names):
                chosen.append(snippet)
                blob += "\n" + snippet
                grew = True
        if not grew:
            break
    if chosen:
        head.append("\n".join(chosen))
    if externs:
        head.append("\n".join(externs[n] for n in sorted(externs)))
    if helpers:
        protos = []
        for h in helpers:
            close = h.find(")")
            proto = h[:close + 1]
            if not proto.lstrip().startswith("static"):
                proto = "static " + proto
            protos.append(proto + ";")
        head.append("\n".join(protos))
        head.append("\n\n".join(helpers))
    text = "\n\n".join(head) + "\n\n" + body + "\n"
    dest.write_text(text)
    return text, stem


def finish(unit: str, out: Path, sdk_hint: Path | None = None,
           funcname: str = "", prefer: tuple[str, list[str]] | None = None) -> dict:
    module, _, stem = unit.rpartition(":")
    module = module or "main"
    idx = W.sdk_index()
    funcname = funcname or stem
    if funcname not in idx and not sdk_hint:
        return {"unit": unit, "error": "unit name is not an SDK symbol"}
    sdk = sdk_hint or idx[funcname][0]
    retail = M.unit_paths(module, stem)["retail"]
    rtext = M.section_bytes(retail).get(".text", b"")
    if not rtext:
        return {"unit": unit, "error": "no retail text"}
    extra = ["-i", f"src/sdk/{sdk.parent.name}"]
    tu = whole_tu(sdk, funcname, extra, rtext, prefer)
    if tu is None:
        return {"unit": unit, "error": "whole-TU build failed"}
    if "body" not in tu:
        return {"unit": unit, "error": "source revision differs (whole-TU bytes != retail)",
                "sdk_src": str(sdk.relative_to(ROOT)), "retail_len": len(rtext),
                "closest": tu.get("mismatch")}
    dest = out / f"{module}__{stem}.c"
    built = dest.with_name(f"{module}__{stem}.f.o")
    best = None
    chosen = None
    for include_helpers in (True, False):
        text, _fn = assemble(unit, sdk, dest, set(static_defs(sdk)), tu["refs"],
                             funcname, include_helpers)
        if not text:
            continue
        ok, log = M.build(dest, built, tu["compiler"], extra + list(tu["flags"]))
        if not ok:
            best = best or {"unit": unit, "error": "candidate build failed",
                            "log": log[-400:]}
            continue
        got = M.section_bytes(built).get(".text", b"")
        if got == rtext:
            chosen = (text, include_helpers)
            break
        # keep whichever variant is closer; a helper that was inlined in the whole TU can
        # still refuse to inline in a one-function TU, and then including it only adds bytes.
        if best is None or (not best.get("len")) or \
                abs(len(got) - len(rtext)) < abs(best["len"][1] - best["len"][0]):
            best = {"unit": unit, "error": "text differs", "len": [len(rtext), len(got)],
                    "compiler": tu["compiler"], "flags": tu["flags"], "src": str(dest),
                    "helpers": include_helpers}
    if chosen is None:
        return best
    text = chosen[0]
    pairs, miss = W.reloc_map(built, retail)
    if pairs:
        dest.write_text(W.rename(text, pairs))
        ok2, _ = M.build(dest, built, tu["compiler"], extra + list(tu["flags"]))
        if M.section_bytes(built).get(".text", b"") != rtext if ok2 else True:
            dest.write_text(text)
            return {"unit": unit, "error": "rename broke text", "src": str(dest)}
    sc = M.score(module, stem, built)
    return {"unit": unit, "module": module, "sdk_src": str(sdk.relative_to(ROOT)),
            "src": str(dest), "compiler": tu["compiler"], "flags": tu["flags"],
            "extra_flags": extra, "bytes": len(rtext), "pct": sc.get("pct"),
            "reloc_equal": sc.get("reloc_equal"), "sections": sc.get("sections"),
            "renamed": pairs or None, "miss": miss[:6]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--units-file", default="")
    ap.add_argument("--from-search", default="",
                    help="w_sdkcarve_search.py JSON: units by bytes, with file/func")
    ap.add_argument("--jobs", type=int, default=1)
    ap.add_argument("--out", default="/var/tmp/w_sdk2b/fin")
    ap.add_argument("--json", default="/var/tmp/w_sdk2b/finish.json")
    a = ap.parse_args(argv)
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    units = list(a.unit)
    if a.units_file:
        units += [u if ":" in u else f"main:{u}"
                  for u in json.loads(Path(a.units_file).read_text())]
    jobspec: list[tuple[str, Path | None, str, tuple | None]] = \
        [(u, out, None, "", None) for u in units]
    if a.from_search:
        jobspec = []
        for h in json.loads(Path(a.from_search).read_text()):
            u = h["unit"] if ":" in h["unit"] else f"{h.get('module', 'main')}:{h['unit']}"
            jobspec.append((u, out, ROOT / h["file"], h["func"],
                            (h.get("compiler") or "", list(h.get("flags") or []))))
    rows = []
    if a.jobs > 1:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max_workers=a.jobs) as pool:
            for r in pool.map(lambda s: finish(*s), jobspec):
                rows.append(r)
                print(json.dumps(r)[:400], flush=True)
        Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
        good = [r for r in rows if r.get("reloc_equal") and r.get("pct") == 100]
        print(f"{len(good)}/{len(rows)} exact, {sum(r['bytes'] for r in good)} B",
              file=sys.stderr)
        return 0
    if False:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max_workers=a.jobs) as pool:
            for r in pool.map(lambda u: finish(u, out), units):
                rows.append(r)
                print(json.dumps(r)[:600], flush=True)
    else:
        for spec in jobspec:
            r = finish(*spec)
            rows.append(r)
            print(json.dumps(r)[:600], flush=True)
    Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
    good = [r for r in rows if r.get("reloc_equal") and r.get("pct") == 100]
    print(f"{len(good)}/{len(rows)} exact, {sum(r['bytes'] for r in good)} B", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
