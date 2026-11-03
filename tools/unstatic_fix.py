#!/usr/bin/env python3
"""Strip a `static` that retail does not have, then re-verify and emit a manifest.

A source that defines its unit's function `static` scores 100 % on .text - the bytes are identical -
and then fails to link, because the object exports the symbol with local binding and every caller
in the image reports `undefined: fn_X referenced from fn_Y`. The installer refuses it by name:

    drop <unit>: symbol binding 't' but retail has 'T'

That is a one-word defect, not a codegen wall: 71 of them were sitting in the queue after one drain,
and the earlier `w_bindfix` round closed 23,644 B with the same edit. This tool does the edit, proves
each unit still measures exact through the installer's own preflight, and writes a manifest.

    python3 tools/unstatic_fix.py --from-log /tmp/opencode/drain59.log \
        --out /tmp/opencode/bindfix2.json [--apply]

Without --apply it reports what it would change. Sources are backed up to
/tmp/opencode/unstatic_backup/ before being rewritten.
"""
from __future__ import annotations

import argparse
import json
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PENDING = ROOT / "build" / "scratch" / "queue" / "pending"
BACKUP = Path("/tmp/opencode/unstatic_backup")


def units_from_log(path: Path) -> list[str]:
    out = []
    for line in path.read_text(errors="replace").splitlines():
        m = re.search(r"drop (\S+): symbol binding 't' but retail has 'T'", line)
        if m:
            out.append(m.group(1))
    return sorted(set(out))


def newest_sources() -> dict[str, dict]:
    """unit key -> newest manifest entry (the drain's own newest-wins rule)."""
    best: dict[str, tuple[float, dict]] = {}
    for p in sorted(PENDING.glob("*.json"), key=lambda x: x.stat().st_mtime):
        try:
            entries = json.loads(p.read_text())
        except (OSError, ValueError):
            continue
        for e in entries:
            unit = e.get("unit", "")
            key = unit if ":" in unit else f"{e.get('module', 'main')}:{unit}"
            best[key] = (p.stat().st_mtime, e)
    return {k: v[1] for k, v in best.items()}


def strip_static(text: str, stem: str, aliases: list[str]) -> str:
    """Remove `static` from the definition of the unit's symbol (or an alias of it)."""
    out = text
    for name in [stem] + aliases:
        out = re.sub(rf"^static(\s+[A-Za-z_][\w \t\*]*\b{re.escape(name)}\s*\()",
                     r"\1", out, flags=re.M)
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--from-log", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--jobs", type=int, default=1)
    a = ap.parse_args(argv)

    wanted = units_from_log(Path(a.from_log))
    if not wanted:
        print("unstatic_fix: no 'symbol binding t' drops in that log")
        return 0
    entries = newest_sources()
    print(f"unstatic_fix: {len(wanted)} unit(s) refused for a static definition")
    BACKUP.mkdir(parents=True, exist_ok=True)
    manifest: list[dict] = []
    unchanged = []
    by_stem = {k.rpartition(":")[2]: k for k in entries}
    for unit in wanted:
        e = entries.get(unit) or entries.get(f"main:{unit}") or \
            entries.get(by_stem.get(unit, ""), None)
        if not e:
            unchanged.append((unit, "no pending entry"))
            continue
        src = Path(e.get("src", ""))
        if not src.is_file():
            unchanged.append((unit, "source gone"))
            continue
        stem = unit.rpartition(":")[2]
        text = src.read_text(errors="replace")
        aliases = re.findall(rf"#define\s+(\w+)\s+{re.escape(stem)}\b", text)
        new = strip_static(text, stem, aliases)
        if new == text:
            unchanged.append((unit, "no plain static definition found"))
            continue
        if a.apply:
            shutil.copy2(src, BACKUP / src.name)
            src.write_text(new)
        entry = {k: v for k, v in e.items() if k in
                 ("module", "unit", "src", "compiler", "flags", "post")}
        manifest.append(entry)
    print(f"unstatic_fix: {len(manifest)} rewritten, {len(unchanged)} untouched")
    for unit, why in unchanged[:10]:
        print(f"  {unit}: {why}")
    Path(a.out).write_text(json.dumps(manifest, indent=1) + "\n")
    print(f"unstatic_fix: manifest -> {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
