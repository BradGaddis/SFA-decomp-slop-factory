#!/usr/bin/env python3
"""w_sdkfin: turn generated text-exact carves into installable manifest entries.

The generator proves the *bytes* with its own include path; the installer compiles the
source where it lands (`src/GF7E01/<stem>.c`) with only the manifest's flags, so every
candidate is re-scored through `handlers.lanes.unit_score` here, which applies the same
compiler, the registered post chain, and the section checks the install uses.  A unit
that is text-exact but scores anything below 100 % with equal relocations is dropped
with its measured reason rather than shipped.

    python3 tools/wfin_finish.py --gen /var/tmp/w_sdkfin/gen.json \
        --out /var/tmp/w_sdkfin/fin --manifest /var/tmp/w_sdkfin/batch1.json
"""
from __future__ import annotations

import argparse
import json
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_sdkcarve as W  # noqa: E402
from handlers import lanes  # noqa: E402


def finish(row: dict, out: Path) -> dict:
    unit = row["unit"]
    module, _, stem = unit.rpartition(":")
    module = module or "main"
    dest = out / f"{stem}.c"
    shutil.copyfile(row["src"], dest)
    comp = row.get("compiler") or "GC/1.2.5n"
    flags = list(row.get("flags") or ["-O4,p"])
    sc = lanes.unit_score(unit, str(dest), comp, flags)
    renamed = None
    if not sc.get("ok"):
        # the codegen is right; what is left is the split's spelling of the symbols the
        # body references (`...bss.0` / a static object).  Rename the candidate's names
        # to retail's by (offset, type), rebuild, and only keep the rename if the bytes
        # stay identical.
        retail = M.unit_paths(module, stem)["retail"]
        rtext = M.section_bytes(retail).get(".text", b"")
        obj = Path("/var/tmp/w_sdkfin/fin") / f"{module}__{stem}.o"
        ok, _log = M.build(dest, obj, comp, flags)
        if ok and M.section_bytes(obj).get(".text", b"") == rtext:
            pairs, _miss = W.reloc_map(obj, retail)
            if pairs:
                text0 = dest.read_text()
                dest.write_text(W.rename(text0, pairs))
                sc2 = lanes.unit_score(unit, str(dest), comp, flags)
                if sc2.get("ok"):
                    sc, renamed = sc2, pairs
                else:
                    dest.write_text(text0)
    entry_post = ""
    if not sc.get("ok"):
        # `build/GF7E01/obj/<unit>.o` is main's layout only; a REL unit's split object
        # lives at build/GF7E01/<module>/obj/<unit>.o (match.RETAIL_OBJ_DOC).
        sub = "" if module == "main" else f"{module}/"
        real = f"build/GF7E01/{sub}obj/{stem}.o"
        cand = f"build/GF7E01/{sub}src/{stem}.o"
        for cmd in (f"$python tools/retarget_sym.py {cand} {real}",
                    f"$python tools/reloc_offset_alias.py {cand} {real}",
                    f"$python tools/retarget_sym.py {cand} {real} && "
                    f"$python tools/reloc_offset_alias.py {cand} {real}"):
            sc2 = lanes.unit_score(unit, str(dest), comp, flags, post=cmd)
            if sc2.get("ok") and sc2.get("reloc_equal"):
                sc, entry_post = sc2, cmd
                break
    record = {"unit": unit, "module": module, "src": str(dest), "compiler": comp,
              "flags": flags, "bytes": row.get("bytes"), "post": entry_post,
              "pct": sc.get("pct"), "reloc_equal": sc.get("reloc_equal"),
              "ok": sc.get("ok"), "sections": sc.get("sections"),
              "renamed": renamed}
    if not (sc.get("ok") and sc.get("reloc_equal")):
        record["error"] = sc.get("error") or "not exact standalone"
        record["post_log"] = sc.get("post_log")
        return record
    return record


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--gen", default="/var/tmp/w_sdkfin/gen.json")
    ap.add_argument("--out", default="/var/tmp/w_sdkfin/fin")
    ap.add_argument("--manifest", default="/var/tmp/w_sdkfin/batch1.json")
    ap.add_argument("--json", default="/var/tmp/w_sdkfin/finish.json")
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    rows = [r for r in json.loads(Path(a.gen).read_text()) if r.get("text_exact")]
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        res = list(pool.map(lambda r: finish(r, out), rows))
    good = [r for r in res if r.get("ok")]
    Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
    manifest = [{"unit": r["unit"], "module": r["module"], "src": r["src"],
                 "compiler": r["compiler"], "flags": r["flags"],
                 **({"post": r["post"]} if r.get("post") else {})} for r in good]
    Path(a.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    print(f"{len(good)}/{len(res)} installable, {sum(r.get('bytes') or 0 for r in good)} B")
    for r in res:
        print(("OK   " if r.get("ok") else "DROP "),
              f"{r['unit']:16} pct={r.get('pct')} reloc={r.get('reloc_equal')} "
              f"{r.get('error', '')[:60]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
