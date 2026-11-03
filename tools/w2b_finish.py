#!/usr/bin/env python3
"""Assemble a single-function unit from its SDK source and find the recipe that is exact.

`tools/w_sdkcarve.py` narrows the include set on the first compile error and drops every
preprocessor line, so a unit whose body uses a file-private macro ends up compiled against
the wrong headers (measured: `__GXInitRevisionBits`, 396 B of a 420 B body under
`<string.h>` alone).  This assembles the candidate the way the SDK file reads:

  * the file's own include list (not a narrowed variant),
  * the `#define` blocks the body uses,
  * the typedef / aggregate blocks the body's types need, in file order,
  * an `extern` for every file-scope name the body mentions,
  * the function body itself.

Then it sweeps compiler x optimisation recipes, and on a text hit it renames the
relocations to the symbols retail records and re-measures.

    python3 tools/w2b_finish.py --unit main:__GXInitRevisionBits --sdk src/sdk/gx/GXInit.c
    python3 tools/w2b_finish.py --from-db --jobs 2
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
    ["-O4,p", "-opt", "nopeephole", "-schedule", "off"],
]


def assemble(unit: str, sdk: Path, dest: Path) -> tuple[str, str]:
    """Write the candidate source; return (text, function name)."""
    stem = unit.split(":")[-1]
    idx_defs = W.defs_in(sdk)
    funcname = stem if stem in idx_defs else None
    if funcname is None:
        # the unit's symbol is stripped: recover the shipped function by order of size
        return "", ""
    body = W.extract(sdk, funcname)
    if body is None:
        return "", ""
    if funcname != stem:
        body = re.sub(rf"\b{re.escape(funcname)}\b", stem, body)
    data, funcs = W.file_scope(sdk)
    blocks = W.aggregate_blocks(sdk)
    macros = macro_snippets(sdk)
    inc = "".join(l + "\n" for l in W.includes(sdk))
    externs: dict[str, str] = {}
    for _ in range(6):
        W.autodeclare(body, sdk, externs, blocks)
    head = [inc]
    used_macros = [s for n, s in macros if re.search(rf"\b{re.escape(n[0])}\b", body)]
    if used_macros:
        head.append("\n".join(used_macros))
    # typedef closure over the body and the extern declarations
    blob = body + "\n" + "\n".join(externs.values())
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
    text = "\n\n".join(head) + "\n\n" + body + "\n"
    dest.write_text(text)
    return text, funcname


def finish(unit: str, sdk_hint: Path | None, out: Path) -> dict:
    module, _, stem = unit.rpartition(":")
    module = module or "main"
    sdk = sdk_hint
    if sdk is None:
        idx = W.sdk_index()
        if stem not in idx:
            return {"unit": unit, "error": "unit name is not an SDK symbol"}
        sdk = idx[stem][0]
    retail = M.unit_paths(module, stem)["retail"]
    rtext = M.section_bytes(retail).get(".text", b"")
    if not rtext:
        return {"unit": unit, "error": "no retail text"}
    dest = out / f"{module}__{stem}.c"
    text, funcname = assemble(unit, sdk, dest)
    if not text:
        return {"unit": unit, "error": f"cannot assemble from {sdk}"}
    extra = ["-i", f"src/sdk/{sdk.parent.name}"]
    built = dest.with_name(f"{module}__{stem}.f.o")
    logs = []
    for ver in M.MW_VERSIONS:
        for opt in OPTS:
            ok, log = M.build(dest, built, ver, extra + list(opt))
            if not ok:
                ids = re.findall(r"undefined identifier '([A-Za-z_]\w*)'", log)
                logs.append({"compiler": ver, "flags": opt, "ids": ids[:3],
                             "log": log[-160:]})
                continue
            got = M.section_bytes(built).get(".text", b"")
            if got != rtext:
                logs.append({"compiler": ver, "flags": opt, "error": "text differs",
                             "len": [len(rtext), len(got)]})
                continue
            pairs, miss = W.reloc_map(built, retail)
            if pairs:
                dest.write_text(W.rename(text, pairs))
                ok2, _ = M.build(dest, built, ver, extra + list(opt))
                got2 = M.section_bytes(built).get(".text", b"") if ok2 else b""
                if got2 != rtext:
                    dest.write_text(text)
                    logs.append({"compiler": ver, "flags": opt, "renamed": "text broke"})
                    continue
            sc = M.score(module, stem, built)
            return {"unit": unit, "module": module, "sdk_src": str(sdk.relative_to(ROOT)),
                    "src": str(dest), "compiler": ver, "flags": opt,
                    "extra_flags": extra, "bytes": len(rtext), "pct": sc.get("pct"),
                    "reloc_equal": sc.get("reloc_equal"), "sections": sc.get("sections"),
                    "renamed": pairs or None, "miss": miss[:6]}
    dest.write_text(text)
    return {"unit": unit, "error": "no exact recipe", "sdk_src": str(sdk.relative_to(ROOT)),
            "tried": logs[-6:]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--sdk", default="")
    ap.add_argument("--from-db", action="store_true")
    ap.add_argument("--jobs", type=int, default=1)
    ap.add_argument("--out", default="/var/tmp/w_sdk2b/fin")
    ap.add_argument("--json", default="/var/tmp/w_sdk2b/finish.json")
    a = ap.parse_args(argv)
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    units = list(a.unit)
    if a.from_db:
        import sqlite3
        idx = W.sdk_index()
        conn = sqlite3.connect(f"file:{ROOT/'scratch/data/project.db'}?mode=ro", uri=True)
        for (name,) in conn.execute(
                "select name from unit where status!='matched' and module='main'"):
            if name in idx:
                units.append(f"main:{name}")
        conn.close()
    rows = []
    if a.jobs > 1:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max_workers=a.jobs) as pool:
            futs = [pool.submit(finish, u, Path(a.sdk) if a.sdk else None, out) for u in units]
            for f in futs:
                r = f.result()
                rows.append(r)
                print(json.dumps(r)[:700], flush=True)
    else:
        for u in units:
            r = finish(u, Path(a.sdk) if a.sdk else None, out)
            rows.append(r)
            print(json.dumps(r)[:700], flush=True)
    Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
    good = [r for r in rows if r.get("reloc_equal") and r.get("pct") == 100]
    print(f"{len(good)}/{len(rows)} exact, {sum(r['bytes'] for r in good)} B", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
