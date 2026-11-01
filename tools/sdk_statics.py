#!/usr/bin/env python3
"""Close SDK-scan hits whose only blocker is a file-scope static of their own TU.

`tools/sdk_emit.py` reproduces an SDK function byte-exactly, but a split unit is one
function lifted out of a translation unit, so every file-scope object, typedef and
same-file callee it touched is gone.  The functions that sdk_emit leaves as
"does not compile" are exactly those, and the information needed to put them back is
still in `src/sdk`:

  1. the object's own declaration (`static u32 __AXOutDspReady;` -> `extern u32
     __AXOutDspReady;`) for every identifier the compiler reports as undefined;
  2. the retail label it must be bound to, which is free: sdk_match already proved the
     retail .text is byte-identical, so the candidate's relocation at an offset and
     retail's relocation at the same offset are the same reference.  Pairing the two
     tables by offset yields name -> retail symbol with no disassembly reading.

Anything the pairing cannot settle (an offset that has a reloc on one side only) is
reported rather than guessed at.

    python3 tools/sdk_statics.py --runs /var/tmp/w_code3/sdk_asm.json --out /var/tmp/w_code3/st
    python3 tools/sdk_statics.py --runs ... --manifest /var/tmp/w_code3/st_manifest.json
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sdk_emit  # noqa: E402

def decl_for(text: str, name: str) -> str | None:
    """A plain `extern` declaration for `name`, taken from the TU's own definition.

    The split object references an object or function that the retail translation unit
    defined itself (`static u32 __CARDEncode;`, `const char* __CARDVersion = "...";`,
    `static void UnlockedCallback(...)`), so the declaration only has to be reachable:
    drop `static`, keep the type verbatim, drop any initialiser - the storage lives in the
    linked image, never in this object.
    """
    lines = text.splitlines()
    pat = re.compile(r"^[ \t]*((?:static[ \t]+|const[ \t]+|volatile[ \t]+|extern[ \t]+)*)" 
                     r"([A-Za-z_][\w \t]*?[ \t\*]+)(\**)[ \t]*\b" + re.escape(name) + r"\b")
    for i, line in enumerate(lines):
        m = pat.match(line)
        if not m:
            continue
        tail = line[m.end():]
        if not (tail.startswith(";") or tail.startswith("=") or tail.startswith("[")
                or tail.startswith(",") or tail.startswith(")")):
            continue
        stmt = line.strip()
        # a function definition continues onto the next lines; just take its signature
        if "(" in tail and ")" in tail:
            stmt = stmt.split("{")[0].strip()
        stmt = re.sub(r"=\s*\{.*$", "", stmt).rstrip()
        stmt = re.sub(r"=.*$", "", stmt).rstrip()
        stmt = stmt.replace("static ", "").replace(" static", "").strip()
        if not stmt.endswith(";") and not stmt.endswith(")"):
            stmt = stmt.rstrip(",") + ";"
        if stmt.startswith("extern "):
            return stmt
        return "extern " + stmt
    return None


def reloc_pairs(obj: Path, retail: Path) -> tuple[dict[str, str], list[str]]:
    """Candidate reloc name -> retail reloc name, paired by (section, offset)."""
    def table(p: Path) -> dict[tuple[str, int], str]:
        res: dict[tuple[str, int], str] = {}
        cur = ""
        proc = subprocess.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(p)],
                              capture_output=True, text=True)
        for line in proc.stdout.splitlines():
            m = re.match(r"Relocation section '\.rela?(\S+)'", line)
            if m:
                cur = m.group(1)
                continue
            m = re.match(r"([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+(\S+)", line.strip())
            if m and cur:
                res[(cur, int(m.group(1), 16) & ~3)] = m.group(5)
        return res
    cand, ret = table(obj), table(retail)
    mapping: dict[str, str] = {}
    problems: list[str] = []
    for key, name in cand.items():
        if name.startswith("@"):
            continue
        other = ret.get(key)
        if other is None:
            problems.append(f"{key[0]}+{key[1]:X}: candidate {name} has no retail reloc")
            continue
        if name != other:
            mapping[name] = other
    return mapping, problems


def try_unit(run: dict, out_dir: Path, flags: str, max_rounds: int = 4) -> dict | None:
    unit = run["units"][0]
    module = run.get("module") or "main"
    sdk = ROOT / run["file"]
    func = run["funcs"][0]
    compiler = run["compiler"]
    retail = M.unit_paths(module, unit)["retail"]

    recipe: dict = {"extern": [], "alias": {}, "proto": []}
    src = out_dir / f"{unit}.c"
    obj = out_dir / f"{unit}.o"
    declared: set[str] = set()
    for _ in range(max_rounds):
        src.write_text(sdk_emit.emit(sdk, func, unit, recipe))
        ok, log = M.build(src, obj, compiler, [flags])
        if not ok:
            undef = sorted(set(re.findall(r"undefined identifier '(\w+)'", log)))
            missing = sorted(set(re.findall(r"'([^']+)' cannot be opened", log)))
            if missing:
                return {"unit": unit, "why": f"missing include {missing}"}
            todo = [u for u in undef if u not in declared]
            if not todo:
                return {"unit": unit, "why": "does not compile", "log": log[-500:]}
            for name in todo:
                decl = decl_for(sdk.read_text(errors="replace"), name)
                if decl:
                    recipe["extern"].append(decl)
                elif f"{name}(" in sdk.read_text(errors="replace"):
                    recipe["proto"].append(f"extern void {name}();")
                else:
                    return {"unit": unit, "why": f"no declaration for {name}", "log": log[-300:]}
                declared.add(name)
            continue
        mapping, problems = reloc_pairs(obj, retail)
        score = M.score(module, unit, obj)
        if score.get("pct", 0) < 100.0:
            return {"unit": unit, "why": f"text {score.get('pct'):.1f}%", "problems": problems}
        if not mapping:
            if score.get("reloc_equal") and not score.get("extra_sections"):
                return {"unit": unit, "src": str(src), "compiler": compiler, "flags": [flags],
                        "recipe": recipe, "done": True}
            return {"unit": unit, "why": "relocations differ with no name delta", "problems": problems}
        if any(old in recipe["alias"] for old in mapping):
            return {"unit": unit, "why": "alias fixpoint not reached", "problems": problems}
        recipe["alias"].update(mapping)
    return {"unit": unit, "why": "round limit"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--runs", required=True)
    ap.add_argument("--out", default="/var/tmp/sdk_statics")
    ap.add_argument("--manifest", default="")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--module")
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)
    runs = json.loads(Path(args.runs).read_text())["runs"]
    singles = [r for r in runs if len(r["units"]) == 1]
    if args.module:
        singles = [r for r in singles if (r.get("module") or "main") == args.module]
    if args.limit:
        singles = singles[: args.limit]
    out_dir = Path(args.out)
    out_dir.mkdir(parents=True, exist_ok=True)
    hits, fails = [], []
    for r in sorted(singles, key=lambda r: r["size"]):
        res = try_unit(r, out_dir, args.flags)
        if res and res.get("done"):
            hits.append(res)
            print(f"  ready {res['unit']:16s} {r['size']:5d}B")
        else:
            fails.append(res or {})
            print(f"  miss  {res['unit'] if res else '?':16s} {r['size']:5d}B  "
                  f"{(res or {}).get('why', '')} {(res or {}).get('problems', '')}")
    if args.manifest:
        Path(args.manifest).write_text(json.dumps(
            [{"unit": h["unit"], "src": h["src"], "compiler": h["compiler"],
              "flags": h["flags"], "recipe": h["recipe"]} for h in hits], indent=1) + "\n")
    print(json.dumps({"ready": len(hits), "failed": len(fails),
                      "bytes_ready": sum(r["size"] for r in runs
                                         if r["units"][0] in {h["unit"] for h in hits})}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
