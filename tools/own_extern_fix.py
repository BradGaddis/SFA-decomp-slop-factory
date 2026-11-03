#!/usr/bin/env python3
"""Externalise the data symbols a candidate defines but the split gives to another unit.

The installer refuses such a unit by name - `defines lbl_8038AA78, which tu_gxframebuf owns` - and
the repair is one per-symbol `data_extern`, never a section-wide one: externalising a whole section
leaves real symbols DEFINED and produced `undefined: resetFuncRegistered$145_...` on GXInit.

This tool takes units that were refused for that reason, works out which section each owned symbol
lives in, builds the exact post, verifies the unit through `handlers.lanes.prepare_candidate`
(+ section equality), and writes a submit-ready manifest.

    python3 tools/own_extern_fix.py --from-log /tmp/opencode/drain63.log \
        --out /tmp/opencode/ownfix.json [--apply]
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

PENDING = ROOT / "build" / "scratch" / "queue" / "pending"


def owned_units(log: Path) -> dict[str, list[str]]:
    """unit -> [symbol] from 'defines X, which Y owns' drop lines."""
    out: dict[str, list[str]] = {}
    for line in log.read_text(errors="replace").splitlines():
        m = re.search(r"drop (\S+): defines (\S+), which (\S+) owns", line)
        if m:
            out.setdefault(m.group(1), []).append(m.group(2))
    return out


def newest_sources() -> dict[str, dict]:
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


def section_of(obj: Path, symbol: str) -> str | None:
    import match as M
    for name in M.section_map(obj):
        # the symbol's own name is not enough: check the symbol table
        pass
    import subprocess
    out = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-readelf"), "-sW", str(obj)],
                         capture_output=True, text=True).stdout
    secno = None
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 8 and parts[7] == symbol and parts[6] != "UND":
            secno = parts[6]
            break
    if secno is None:
        return None
    # map section index -> name
    hdr = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-readelf"), "-SW", str(obj)],
                         capture_output=True, text=True).stdout
    for line in hdr.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m and m.group(1) == secno:
            return m.group(2)
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--from-log", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args(argv)
    import match as M
    from handlers.lanes import prepare_candidate

    wanted = owned_units(Path(a.from_log))
    if not wanted:
        print("own_extern_fix: no ownership drops in that log")
        return 0
    entries = newest_sources()
    print(f"own_extern_fix: {len(wanted)} unit(s) refused for owning another unit's symbol")
    manifest: list[dict] = []
    failed: list[str] = []
    for unit, symbols in wanted.items():
        e = entries.get(unit) or entries.get(f"main:{unit}")
        if not e:
            failed.append(f"{unit}: no pending entry")
            continue
        src = Path(e.get("src", ""))
        if not src.is_file():
            failed.append(f"{unit}: source gone")
            continue
        module, _, stem = unit.rpartition(":")
        # build once without a post, to find each symbol's section and to have an object to fix
        base = prepare_candidate(unit, str(src), e.get("compiler"), e.get("flags"),
                                 e.get("post") or "")
        if not base.get("built"):
            failed.append(f"{unit}: does not compile")
            continue
        obj = Path(base["obj"])
        args = []
        ok = True
        for sym in symbols:
            sec = section_of(obj, sym)
            if not sec:
                ok = False
                break
            args += [f'--section {sec}={sym}', f'--sym {sym}={sym}']
        if not ok:
            failed.append(f"{unit}: cannot locate {symbols}")
            continue
        # data_extern alone leaves the (now empty) section in place, and the section comparison
        # still refuses the unit - `w_repair2` measured exactly this. Drop the sections we just
        # externalised, after the extern.
        secs = sorted({a.split("=")[0].split()[-1] for a in args if a.startswith("--section")})
        drop = ""
        if (ROOT / "tools/w_repair2_drop_sections.py").is_file() and secs:
            drop = (" && $python tools/w_repair2_drop_sections.py build/GF7E01/src/"
                    + stem + ".o " + " ".join(secs))
        post = (e.get("post") + " && " if e.get("post") else "") + \
            "$python tools/data_extern.py build/GF7E01/src/" + stem + ".o " + " ".join(args) + drop
        out = prepare_candidate(unit, str(src), e.get("compiler"), e.get("flags"), post)
        sc = out.get("score") or {}
        good = out.get("built") and sc.get("pct") == 100 and sc.get("ok") and sc.get("reloc_equal")
        if good:
            retail = M.unit_paths(module or "main", stem)["retail"]
            am, bm = M.section_map(Path(out["obj"])), M.section_map(retail)
            good = all(am.get(k, ("", 0, b""))[1:3] == bm[k][1:3] for k in bm) and \
                all(not am[k][1] for k in am if k not in bm)
        if not good:
            failed.append(f"{unit}: still {sc.get('pct')}% after extern")
            continue
        entry = {k: v for k, v in e.items() if k in
                 ("module", "unit", "src", "compiler", "flags")}
        entry["post"] = post
        manifest.append(entry)
        print(f"  {unit}: {', '.join(symbols)} -> external, {sc.get('pct')}%")
    Path(a.out).write_text(json.dumps(manifest, indent=1) + "\n")
    print(f"own_extern_fix: {len(manifest)} ready, {len(failed)} not")
    for f in failed[:12]:
        print("  ", f)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
