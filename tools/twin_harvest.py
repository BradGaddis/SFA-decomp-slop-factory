#!/usr/bin/env python3
"""Close unmatched units that are the same source as a matched unit except for names.

`tools/dup_harvest.py` only finds units whose retail `.text` is byte-identical to a matched
one. That misses the far larger class where the two functions are the *same code* but the
instruction words differ in exactly the fields a relocation covers: a different global, a
different helper, a different string. Mask those words and the two `.text` blobs become
equal, which proves the same source produced both, so the source transfers with a rename.

    python3 tools/twin_harvest.py --check          # how many candidates exist
    python3 tools/twin_harvest.py --write          # rename + compile + score + manifest

The rename map comes from the relocation streams: the k-th .text relocation of the donor and
of the target name the same source-level object, so donor symbol -> target symbol. The donor's
own defined function is renamed too. Everything else (addends, extra sections, extab labels) is
left to the ordinary verify/post-step machinery that `install_units.py` runs.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "twin"
CONF = ROOT / "config" / "GF7E01"
COMPILERS = ["GC/1.3", "GC/1.3.2", "GC/1.2.5n", "GC/1.0", "GC/2.6", "GC/3.0a3"]
FLAGSETS = (["-O4,p"], ["-O3,p"], ["-O4,s"], ["-O2,p"])


def src_of(module: str, unit: str) -> Path | None:
    root = ROOT / "src" / "GF7E01"
    d = root if module == "main" else root / module
    for ext in (".c", ".cp"):
        p = d / f"{unit}{ext}"
        if p.is_file():
            return p
    return None


def load_conf(name: str) -> dict:
    p = CONF / name
    try:
        return json.loads(p.read_text())
    except Exception:
        return {}


def unit_flags(module: str, unit: str) -> tuple[str, list[str]]:
    def key(d):
        return d.get(unit) or d.get(f"{module}:{unit}") or d.get(f"{module}/{unit}")

    comp = key(load_conf("unit_mw.json")) or "GC/1.3"
    flags = key(load_conf("unit_flags.json")) or ["-O4,p"]
    return comp, list(flags)


def mask_text(obj: Path) -> tuple[bytes, list[str]] | None:
    """Zero every 4-byte field a relocation covers; return masked text + reloc map."""
    secs = M.section_bytes(obj)
    text = secs.get(".text")
    if not text:
        return None
    offs = [o for o, _t in M.reloc_types(obj).get(".text", [])]
    buf = bytearray(text)
    for o in offs:
        if 0 <= o <= len(buf) - 4:
            buf[o:o + 4] = b"\0\0\0\0"
    relocs = [r for r in M.relocations(obj).get(".text", [])]
    return bytes(buf), relocs


def split_reloc(line: str) -> tuple[str, str]:
    """'00000010 R_PPC_ADDR32 fn_1234+14' -> ('fn_1234', '+14')."""
    parts = line.split()
    sym = parts[2] if len(parts) >= 3 else ""
    add = ""
    if "+" in sym:
        sym, add = sym.split("+", 1)
        add = "+" + add
    return sym, add


def rename_map(donor: Path, target: Path, doctor: set[str]) -> dict[str, str]:
    """Donor symbol -> target symbol for the same relocation slot."""
    a = [split_reloc(r) for r in M.relocations(donor).get(".text", [])]
    b = [split_reloc(r) for r in M.relocations(target).get(".text", [])]
    if len(a) != len(b):
        return {}
    out: dict[str, str] = {}
    for (ds, _da), (ts, _ta) in zip(a, b):
        if ds and ts and ds != ts and ds in doctor:
            out[ds] = ts
        elif ds and ts and ds != ts and re.match(r"^(lbl_|fn_|@|jsr_|jumptable)", ds):
            out[ds] = ts
    return out


def defined_symbols(obj: Path) -> list[str]:
    out = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-nm"),
                          "--defined-only", str(obj)], capture_output=True, text=True).stdout
    syms = []
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] in ("T", "W"):
            syms.append(p[2])
    return syms


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--module", default="")
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    rows = conn.execute("SELECT module, name FROM unit WHERE text_size > 0").fetchall()
    if args.module:
        rows = [r for r in rows if r[0] == args.module]

    groups: dict[tuple[str, int], list[tuple[str, str]]] = defaultdict(list)
    for module, name in rows:
        obj = M.unit_paths(module, name)["retail"]
        if not obj.is_file():
            continue
        got = mask_text(obj)
        if not got:
            continue
        masked, _rel = got
        groups[(hashlib.md5(masked).hexdigest(), len(masked))].append((module, name))

    candidates = 0
    pairs: list[tuple[tuple[str, str], tuple[str, str]]] = []
    for _k, members in groups.items():
        donors = [(m, u) for m, u in members if src_of(m, u)]
        targets = [(m, u) for m, u in members if not src_of(m, u)]
        if not donors or not targets:
            continue
        for t in targets:
            for d in donors:
                candidates += 1
                pairs.append((d, t))
                break
    print(f"{candidates} masked-reloc twin candidate(s) in {len(groups)} group(s)", file=sys.stderr)
    if args.check:
        for _d, t in pairs[:40]:
            print(f"  {t[0]}:{t[1]}")
        return 0
    if not args.write:
        return 0
    if args.limit:
        pairs = pairs[: args.limit]

    OUT.mkdir(parents=True, exist_ok=True)
    wins: list[dict] = []
    for (dm, du), (tm, tu) in pairs:
        donor_src = src_of(dm, du)
        if donor_src is None:
            continue
        donor_obj = M.unit_paths(dm, du)["retail"]
        tgt_obj = M.unit_paths(tm, tu)["retail"]
        ddef = set(defined_symbols(donor_obj))
        tref = set(M.referenced_symbols(tgt_obj))
        dref = set(M.referenced_symbols(donor_obj))
        doctor = ddef | dref
        ren = rename_map(donor_obj, tgt_obj, doctor)
        # the defined function itself is the most important rename
        ddefs, tdefs = defined_symbols(donor_obj), defined_symbols(tgt_obj)
        if len(ddefs) == 1 and len(tdefs) == 1:
            ren[ddefs[0]] = tdefs[0]
        body = donor_src.read_text()
        for a, b in sorted(ren.items(), key=lambda kv: -len(kv[0])):
            if a == b:
                continue
            body = re.sub(r"\b%s\b" % re.escape(a), b, body)
        src = OUT / f"{tm}__{tu}{donor_src.suffix}"
        src.write_text(body)
        obj = OUT / f"{tm}__{tu}.o"
        comp, flags = unit_flags(tm, tu)
        tries = [(comp, flags)] + [(c, f) for c in COMPILERS for f in FLAGSETS]
        hit = None
        for c, f in tries:
            if not M.build(src, obj, c, f)[0]:
                continue
            for tool in ("jumptable_sym.py", "pool_sym.py"):
                t = ROOT / "tools" / tool
                if t.is_file():
                    subprocess.run([sys.executable, str(t), str(obj), str(tgt_obj)],
                                   capture_output=True, check=False)
            r = M.score(tm, tu, obj)
            if r.get("pct") == 100.0 and r.get("reloc_equal") and not r.get("extra_sections"):
                hit = {"unit": tu, "src": str(src), "compiler": c, "flags": list(f)}
                break
        if hit:
            # the target may define a differently named symbol; install_units adds the shim
            wins.append(hit)
            print(f"  hit {tm}:{tu} from {dm}:{du} ({hit['compiler']} {' '.join(hit['flags'])})")
        else:
            print(f"  miss {tm}:{tu} (renamed {len(ren)} symbol(s))")
    Path(args.manifest).write_text(json.dumps(wins, indent=1) + "\n")
    print(f"{len(wins)} twin(s) recovered -> {args.manifest}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
