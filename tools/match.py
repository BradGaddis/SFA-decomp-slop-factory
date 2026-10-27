#!/usr/bin/env python3
"""Lift, compile and score a single dtk unit against its retail object.

    python3 tools/match.py lift  <module> <unit>   # m2c -> src/.../<unit>.c
    python3 tools/match.py build <module> <unit>   # mwcc -> build/scratch/match/
    python3 tools/match.py score <module> <unit>   # byte/reloc comparison
    python3 tools/match.py try   <module> <unit>   # lift+build+score, record attempt
    python3 tools/match.py best  <module> <unit>   # try each compiler version

<module> is "main" for the DOL or a REL name. A unit is the dtk unit name, e.g.
auto_03_8000DE20_text.

Scoring is deliberately byte-level: .text bytes must be identical, and every
other section present in the retail object must be identical too. A percentage
is reported as matched instruction words / total, which is what objdiff's
per-function percentage reduces to for straight-line code.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

BUILD = ROOT / "build" / "GF7E01"
WORK = ROOT / "build" / "scratch" / "match"
TOOLS = ROOT / "build" / "tools"
WIBO = TOOLS / "bin" / "wibo"
BIN = TOOLS / "binutils"
COMPILERS = TOOLS / "compilers"
SRC = ROOT / "src"

CFLAGS = [
    "-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int",
    "-fp", "hardware", "-Cpp_exceptions", "off", "-O4,p", "-inline", "auto",
    "-pragma", "cats off", "-pragma", "warn_notinlined off", "-maxerrors", "1",
    "-nosyspath", "-RTTI", "off", "-fp_contract", "on", "-str", "reuse",
    "-multibyte", "-DNDEBUG=1", "-i", str(ROOT / "include"),
]

MW_VERSIONS = ["GC/2.6", "GC/1.3.2", "GC/1.2.5n", "GC/2.0", "GC/1.3"]


def unit_paths(module: str, unit: str) -> dict[str, Path]:
    if module == "main":
        base = BUILD
        src = SRC / "GF7E01"
    else:
        base = BUILD / module
        src = SRC / "GF7E01" / module
    return {
        "asm": base / "asm" / f"{unit}.s",
        "retail": base / "obj" / f"{unit}.o",
        "src": src / f"{unit}.c",
        "obj": WORK / f"{module}__{unit}.o",
    }


def run(cmd: list[str], **kw) -> subprocess.CompletedProcess:
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


def lift(module: str, unit: str, out: Path | None = None) -> Path:
    paths = unit_paths(module, unit)
    if not paths["asm"].is_file():
        sys.exit(f"missing asm {paths['asm']}")
    out = out or paths["src"]
    out.parent.mkdir(parents=True, exist_ok=True)
    proc = run(
        [sys.executable, "-m", "m2c", "-t", "ppc-mwcc", "--valid-syntax", str(paths["asm"])],
        cwd=str(ROOT), env={**os.environ, "PYTHONPATH": str(ROOT / "tools")},
    )
    text = proc.stdout
    if "Decompilation failure" in text or not text.strip():
        # Keep the failure visible: a unit that m2c cannot lift is a finding.
        print(text[:2000], file=sys.stderr)
        return out
    if "#include" not in text:
        text = '#include "types.h"\n\n' + text
    out.write_text(text)
    return out


def build(cpath: Path, obj: Path, mw_version: str = "GC/2.6",
          extra: list[str] | None = None) -> tuple[bool, str]:
    exe = COMPILERS / mw_version / "mwcceppc.exe"
    if not exe.is_file():
        return False, f"missing compiler {exe}"
    obj.parent.mkdir(parents=True, exist_ok=True)
    cmd = [str(WIBO), str(exe), *CFLAGS, *(extra or []), "-c", "-o", str(obj), str(cpath)]
    proc = run(cmd)
    ok = proc.returncode == 0 and obj.is_file()
    return ok, (proc.stdout + proc.stderr)[-2000:]


def section_bytes(obj: Path) -> dict[str, bytes]:
    """name -> bytes for every allocatable section with file contents."""
    out: dict[str, bytes] = {}
    hdr = run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(obj)])
    for line in hdr.stdout.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(\S*)", line)
        if not m:
            continue
        name, typ, addr, off, size, flags = m.groups()
        if "A" not in flags:
            continue
        if typ == "NOBITS":
            out[name] = b""
            continue
        data = obj.read_bytes()[int(off, 16):int(off, 16) + int(size, 16)]
        out[name] = data
    return out


def relocations(obj: Path) -> dict[str, list[str]]:
    """section -> normalized relocation lines (offset, type, target symbol)."""
    out: dict[str, list[str]] = {}
    cur = ""
    proc = run([str(BIN / "powerpc-eabi-readelf"), "-rW", str(obj)])
    for line in proc.stdout.splitlines():
        m = re.match(r"Relocation section '\.rela?(\S+)'", line)
        if m:
            cur = m.group(1)
            out.setdefault(cur, [])
            continue
        m = re.match(r"([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+(\S+)\s+([0-9A-Fa-f]+)\s+(\S+)",
                     line.strip())
        if m and cur:
            off, info, rtype, symval, sym = m.groups()
            out[cur].append(f"{off} {rtype} {sym}")
    return out


def score(module: str, unit: str, obj: Path | None = None) -> dict:
    paths = unit_paths(module, unit)
    obj = obj or paths["obj"]
    target = paths["retail"]
    result = {"unit": unit, "module": module, "target": str(target),
              "candidate": str(obj), "ok": False, "pct": 0.0,
              "sections": {}, "why": ""}
    if not obj.is_file():
        result["why"] = "no candidate object"
        return result
    tb = section_bytes(target)
    cb = section_bytes(obj)
    words = 0
    matched_words = 0
    all_equal = True
    for name, tdata in tb.items():
        cdata = cb.get(name)
        if cdata is None:
            result["sections"][name] = "missing"
            all_equal = False
            continue
        equal = tdata == cdata
        result["sections"][name] = "ok" if equal else "diff"
        if not equal:
            all_equal = False
        if name == ".text":
            twords = len(tdata) // 4
            words = twords
            for i in range(twords):
                if tdata[i * 4:i * 4 + 4] == cdata[i * 4:i * 4 + 4]:
                    matched_words += 1
    tr = relocations(target)
    cr = relocations(obj)
    reloc_ok = tr == cr
    if not reloc_ok:
        all_equal = False
        result["sections"]["relocations"] = "diff"
    result["reloc_equal"] = reloc_ok
    result["pct"] = 100.0 * matched_words / words if words else (100.0 if all_equal else 0.0)
    result["ok"] = all_equal
    if not all_equal:
        # First differing text offset is the most useful diagnosis.
        ttext = tb.get(".text", b"")
        ctext = cb.get(".text", b"")
        for i in range(min(len(ttext), len(ctext)) // 4):
            if ttext[i * 4:i * 4 + 4] != ctext[i * 4:i * 4 + 4]:
                result["first_diff"] = i * 4
                break
    return result


def record(result: dict, approach: str, tool: str) -> None:
    from db import connect, init  # noqa: PLC0415
    conn = connect()
    init(conn)
    conn.execute(
        "INSERT INTO attempt(ts,unit,approach,tool,match_pct,bytes_equal,notes) "
        "VALUES (?,?,?,?,?,?,?)",
        (time.time(), result["unit"], approach, tool, result["pct"],
         1 if result["ok"] else 0, result.get("why") or ""),
    )
    if result["ok"]:
        conn.execute(
            "UPDATE unit SET status='matched', match_pct=100 WHERE module=? AND name=?",
            (result["module"], result["unit"]),
        )
    else:
        conn.execute(
            "UPDATE unit SET match_pct=? WHERE module=? AND name=?",
            (result["pct"], result["module"], result["unit"]),
        )
    conn.commit()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("command", choices=["lift", "build", "score", "try", "best"])
    ap.add_argument("module")
    ap.add_argument("unit")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    paths = unit_paths(args.module, args.unit)

    if args.command == "lift":
        p = lift(args.module, args.unit)
        print(p)
        return 0
    if args.command == "build":
        if not paths["src"].is_file():
            sys.exit(f"missing source {paths['src']}")
        ok, log = build(paths["src"], paths["obj"], args.compiler)
        if not ok:
            print(log, file=sys.stderr)
        print(f"{'ok' if ok else 'FAIL'} {paths['obj']}")
        return 0 if ok else 1
    if args.command == "score":
        r = score(args.module, args.unit)
        print(json.dumps(r, indent=2) if args.json else
              f"{r['unit']}: pct={r['pct']:.2f} ok={r['ok']} "
              f"reloc={'ok' if r.get('reloc_equal') else 'diff'} "
              f"sections={r['sections']}")
        record(r, "lift+compile", args.compiler)
        return 0 if r["ok"] else 1
    if args.command == "try":
        lift(args.module, args.unit)
        ok, log = build(paths["src"], paths["obj"], args.compiler)
        if not ok:
            print(log, file=sys.stderr)
            print(f"compile failed for {args.unit}")
            return 1
        r = score(args.module, args.unit)
        record(r, "lift+compile", args.compiler)
        print(f"{r['unit']}: pct={r['pct']:.2f} ok={r['ok']} "
              f"first_diff={r.get('first_diff')} sections={r['sections']}")
        return 0 if r["ok"] else 1
    if args.command == "best":
        lift(args.module, args.unit)
        best = None
        for ver in MW_VERSIONS:
            obj = WORK / f"{args.module}__{args.unit}.{ver.replace('/', '_')}.o"
            ok, _ = build(paths["src"], obj, ver)
            if not ok:
                continue
            r = score(args.module, args.unit, obj)
            print(f"{ver}: pct={r['pct']:.2f} ok={r['ok']}")
            if best is None or r["pct"] > best[0]["pct"]:
                best = (r, ver, obj)
        if best:
            shutil.copyfile(best[2], paths["obj"])
            record(best[0], "best-compiler", best[1])
            print(f"best {best[1]}: {best[0]['pct']:.2f} ok={best[0]['ok']}")
            return 0 if best[0]["ok"] else 1
        return 1
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
