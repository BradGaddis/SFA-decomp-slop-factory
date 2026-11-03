#!/usr/bin/env python3
"""w_sdkall: turn probe-exact SDK carves into installable manifest entries.

The probe proves the *bytes*.  What the installer needs on top of that is the split's
symbol spelling: the candidate is compiled, its relocations are paired with retail's by
(offset, type), and every identifier retail records under a split name (`lbl_803868B8`,
`fn_80156BAC`) is renamed in the source so the install does not export a symbol the link
never asked for.  A source that scores 100 % in a wave but exports `GXInitFogAdjTable`
where the split needs `fn_8015B61C` fails hours later at the link, so the rename is
verified with a rebuild rather than assumed, and the exported definition name is asserted
to be the unit's own symbol before an entry is emitted.

    python3 tools/wsa_finish.py --probe /var/tmp/w_sdkall/probe1.json \
        --out /var/tmp/w_sdkall/fin --manifest /var/tmp/w_sdkall/batch1.json
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_sdkcarve as W  # noqa: E402
from handlers import lanes  # noqa: E402


def func_range(obj: Path, name: str) -> tuple[int, int] | None:
    out = M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only", str(obj)]).stdout
    for line in out.splitlines():
        p = line.split()
        if len(p) == 4 and p[3] == name and p[2] in ("T", "t"):
            return int(p[0], 16), int(p[1], 16)
    return None


def body_bytes(obj: Path, name: str) -> bytes:
    """The unit function's own bytes: the object may also carry the helpers it inlined."""
    rng = func_range(obj, name)
    if not rng:
        return b""
    return M.section_bytes(obj).get(".text", b"")[rng[0]:rng[0] + rng[1]]


def defined_name(obj: Path) -> str:
    out = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", str(obj)]).stdout
    for line in out.splitlines():
        p = line.split()
        if len(p) == 3 and p[1] in ("T", "t"):
            return p[2]
    return ""


def finish(row: dict, out: Path, verify: bool = True) -> dict:
    unit = row["unit"]
    module, _, stem = unit.rpartition(":")
    module = module or "main"
    dest = out / f"{module}__{stem}.c"
    dest.write_text(Path(row["src"]).read_text())
    built = out / f"{module}__{stem}.o"
    extra = list(row.get("extra_flags") or [])
    comp, flags = row["compiler"], list(row["flags"])
    retail = M.unit_paths(module, stem)["retail"]
    rtext = M.section_bytes(retail).get(".text", b"")
    ok, log = M.build(dest, built, comp, extra + flags)
    if not ok:
        return {"unit": unit, "error": "build failed", "log": log[-300:]}
    if body_bytes(built, stem) != rtext:
        return {"unit": unit, "error": "text not exact after copy"}
    # The registered post chain (link_alias, reloc_offset_alias, autopost) rewrites a
    # relocation to the split's label by *address*, so renaming identifiers in the source
    # is not needed and is actively harmful: renaming a public call target to `fn_XXXX`
    # hides the header's prototype and the call becomes an implicit `int f()` (measured on
    # fn_80130DD4, where `OSGetFontTexel` -> `fn_80132350` turned a correct 988 B body
    # into `cannot convert 'int' to 'const char *'`).  Rename only as a fallback, when the
    # chain cannot prove the address.
    pairs, miss = W.reloc_map(built, retail)
    sc = lanes.unit_score(unit, str(dest), comp, flags)
    renamed = None
    if not (sc.get("ok") and sc.get("reloc_equal")) and pairs:
        text0 = dest.read_text()
        text = W.rename(text0, pairs)
        dest.write_text(text)
        ok2, _ = M.build(dest, built, comp, extra + flags)
        if ok2 and body_bytes(built, stem) == rtext:
            sc2 = lanes.unit_score(unit, str(dest), comp, flags)
            if sc2.get("ok") and sc2.get("reloc_equal"):
                renamed = pairs
                sc = sc2
            else:
                dest.write_text(text0)
                M.build(dest, built, comp, extra + flags)
        else:
            dest.write_text(text0)
            M.build(dest, built, comp, extra + flags)
    entry = {"unit": stem, "module": module, "src": str(dest),
             "compiler": comp, "flags": flags}
    rng = func_range(built, stem)
    if rng is None:
        return {"unit": unit, "error": f"does not define {stem}", "pairs": renamed}
    entry_post = ""
    if not (sc.get("ok") and sc.get("reloc_equal")):
        # a `$` in a retail symbol name is refused by link_alias; retarget_sym rewrites
        # the object's private symbols at the retail address instead.
        cmd = f"$python tools/retarget_sym.py build/GF7E01/src/{stem}.o {retail}"
        sc2 = lanes.unit_score(unit, str(dest), comp, flags, post=cmd)
        if sc2.get("ok") and sc2.get("reloc_equal"):
            entry_post = cmd
            sc = sc2
    if entry_post:
        entry["post"] = entry_post
    return {**entry, "bytes": len(rtext), "pct": sc.get("pct"),
            "reloc_equal": sc.get("reloc_equal"), "sections": sc.get("sections"),
            "renamed": renamed, "miss": miss[:6]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--probe", required=True)
    ap.add_argument("--out", default="/var/tmp/w_sdkall/fin")
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--json", default="")
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args(argv)
    rows = json.loads(Path(a.probe).read_text())
    rows = [r for r in rows if r.get("text_exact")]
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        res = list(pool.map(lambda r: finish(r, out), rows))
    good = [r for r in res if r.get("pct") == 100 and r.get("reloc_equal")
            and not {k: v for k, v in (r.get("sections") or {}).items() if v != "ok"}]
    for r in res:
        flag = "OK  " if r in good else "DROP"
        print(f"{flag} {r['unit']:38} {r.get('bytes', 0):5} B pct={r.get('pct')} "
              f"{r.get('error', '')} {r.get('miss') or ''}"[:250])
    manifest = [{k: r[k] for k in ("unit", "module", "src", "compiler", "flags")}
                | ({"post": r["post"]} if r.get("post") else {}) for r in good]
    Path(a.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    if a.json:
        Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
    print(f"{len(good)}/{len(res)} installable, {sum(r['bytes'] for r in good)} B "
          f"-> {a.manifest}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
