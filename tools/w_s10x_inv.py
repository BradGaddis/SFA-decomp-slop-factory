#!/usr/bin/env python3
"""Build the w_slice10x inventory: size, recipe and prior evidence for every unit in the slice.

Writes /var/tmp/w_s10x/inv.json so the rest of the lane has one measured table instead
of re-reading config and re-running readelf per unit.
"""
import json
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = Path("/var/tmp/w_s10x")
SLICE = Path("/tmp/opencode/slice10_x.json")
READELF = ROOT / "build/tools/binutils/powerpc-eabi-readelf"


def main() -> int:
    units = json.loads(SLICE.read_text())["units"]
    mw = json.loads((ROOT / "config/GF7E01/unit_mw.json").read_text())
    fl = json.loads((ROOT / "config/GF7E01/unit_flags.json").read_text())
    rows = []
    for u in units:
        mod, _, stem = u.partition(":")
        base = ROOT / "build/GF7E01" if mod == "main" else ROOT / "build/GF7E01" / mod
        retail = base / "obj" / f"{stem}.o"
        sz = None
        if retail.is_file():
            txt = subprocess.run([str(READELF), "-SW", str(retail)],
                                 capture_output=True, text=True).stdout
            for line in txt.splitlines():
                m = re.match(r"\s*\[\s*\d+\]\s+\.text\s+\S+\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]+)", line)
                if m:
                    sz = int(m.group(1), 16)
        rows.append({
            "unit": u, "module": mod, "stem": stem, "text": sz,
            "compiler": mw.get(u) or mw.get(stem) or "GC/1.3",
            "flags": fl.get(u) or fl.get(stem) or ["-O4,p"],
            "asm": str(base / "asm" / f"{stem}.s"),
            "retail": str(retail),
        })
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "inv.json").write_text(json.dumps(rows, indent=0))
    missing = [r["unit"] for r in rows if r["text"] is None]
    print(f"units {len(rows)}  missing obj {len(missing)}  bytes {sum(r['text'] or 0 for r in rows)}")
    if missing:
        print("missing:", missing[:10])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
