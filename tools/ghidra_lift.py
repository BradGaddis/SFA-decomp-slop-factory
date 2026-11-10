#!/usr/bin/env python3
"""Turn Ghidra's exported C into per-unit candidate bodies and score them.

m2c reconstructs expressions well and structure badly: no types, no struct layouts, and
control flow flattened into gotos. Ghidra's decompiler is the other way round — it infers
types and recovers `if`/`for`/`switch` — so its output is a genuinely different attempt at
the same function rather than another spelling of m2c's guess. This takes the file that
`ghidra_export.java` writes (`/* ==== name @ addr ==== */` followed by a function body),
cuts it per function, matches each function to a project unit by symbol name or address,
repairs it to compile (`lift_scaffold`), and scores it against the retail object.

    tools/ghidra_12.1.4_PUBLIC/support/analyzeHeadless /tmp/g gc \\
        -import build/GF7E01/main.elf -processor PowerPC:BE:32:Gekko \\
        -scriptPath tools -postScript ghidra_export.java -deleteProject
    python3 tools/ghidra_lift.py --c /tmp/opencode/ghidra_main.c --module main

Nothing here installs or links; a hit is written to a manifest for the operator's drain.
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
BLOCK = re.compile(r"/\* ==== (\S+) @ ([0-9a-fA-Fx]+) ==== \*/")


def split_functions(text: str) -> list[dict]:
    """Ghidra's export markers -> [{name, addr, body}]."""
    out, pos = [], 0
    marks = list(BLOCK.finditer(text))
    for i, m in enumerate(marks):
        end = marks[i + 1].start() if i + 1 < len(marks) else len(text)
        body = text[m.end():end].strip()
        if body:
            out.append({"name": m.group(1), "addr": m.group(2), "body": body})
    return out


def address_index(module: str) -> dict[int, str]:
    """address -> unit, so a raw-binary import (all FUN_xxxx names) still matches.

    Importing the DOL rather than the linked ELF means Ghidra has no symbol names, but
    it does have exact addresses, and the project database knows which unit owns each
    function address. Matching by address is therefore both simpler and more reliable
    than matching by name.
    """
    conn = sqlite3.connect(DB)
    out = {}
    for unit, addr in conn.execute(
            "SELECT unit, MIN(address) FROM function WHERE module=? GROUP BY unit", (module,)):
        if addr:
            out[int(addr)] = unit
    return out


def unit_index(module: str, only_open: bool = False) -> dict[str, str]:
    """name -> unit, plus lowercased names, from the project database."""
    conn = sqlite3.connect(DB)
    names = {}
    sql = "SELECT name FROM unit WHERE module=?"
    if only_open:
        sql += " AND status != 'matched'"
    for name, in conn.execute(sql, (module,)):
        names[name] = name
        names[name.lower()] = name
    return names


def repair(body: str, workdir: Path, label: str, module: str = "main") -> Path:
    """Write the body as a translation unit and let lift_scaffold fix what it can.

    Ghidra emits its own types (`undefined4`, `code *`, `uint3`) and calls to `FUN_xxxx`
    for unresolved callees, so a raw body only sometimes parses. lift_scaffold already
    knows the m2c corpus's error classes (undeclared identifiers, illegal conversions,
    unprototyped calls) and those are the same classes here.
    """
    src = workdir / f"{label}.c"
    text = ('#include "types.h"\n'
            "typedef unsigned char undefined1;\n"
            "typedef unsigned short undefined2;\n"
            "typedef unsigned int undefined3;\n"
            "typedef unsigned int undefined4;\n"
            "typedef unsigned int undefined5;\n"
            "typedef unsigned int undefined6;\n"
            "typedef unsigned int undefined7;\n"
            "typedef unsigned long long undefined8;\n"
            "typedef int int3;\n"
            "typedef unsigned int uint3;\n"
            "typedef int code();  /* unspecified args; int keeps cast-of-call legal */\n"
            "typedef unsigned char bool;\n"
            "typedef unsigned char byte;\n"
            "typedef unsigned long long u64;\n"
            "/* Ghidra emitter builtins: x is the high part, y the low part. */\n"
            "#ifndef CONCAT11  /* include/m2c_macros.h defines the same set */\n"
            "#define CONCAT11(x,y) ((u16)(((u16)(u8)(x) << 8) | (u8)(y)))\n"
            "#define CONCAT12(x,y) ((u32)(((u32)(u8)(x) << 16) | (u16)(y)))\n"
            "#define CONCAT13(x,y) ((u32)(((u32)(u8)(x) << 24) | (u32)(y)))\n"
            "#define CONCAT21(x,y) ((u32)(((u32)(u16)(x) << 8) | (u8)(y)))\n"
            "#define CONCAT22(x,y) ((u32)(((u32)(u16)(x) << 16) | (u16)(y)))\n"
            "#define CONCAT31(x,y) ((u32)(((u32)(x) << 8) | (u8)(y)))\n"
            "#define CONCAT44(x,y) ((u64)(((u64)(u32)(x) << 32) | (u32)(y)))\n"
            "#endif  /* CONCAT11 - types.h already defines them */\n"
            "#define SUB41(x,y) ((u8)((u8)(x) - (u8)(y)))\n"
            "#define SUB42(x,y) ((u16)((u16)(x) - (u16)(y)))\n"
            "#define SUB84(x,y) ((u32)((u64)(x) - (u32)(y)))\n"
            "#define CARRY4(x,y) ((u32)(((u64)(u32)(x) + (u32)(y)) >> 32) & 1)\n"
            "#define true 1\n"
            "#define false 0\n"
            f"{body}\n")
    src = workdir / f"{label}.c"
    tmp = workdir / f"{label}.pre.c"
    src.write_text(text)
    _autodeclare(src, tmp, module, label)
    return src


UNDEF = re.compile(r"undefined identifier '([^']+)'")


def _autodeclare(src: Path, tmp: Path, module: str, label: str = "", rounds: int = 20) -> None:
    """Add `extern` declarations until mwcc stops reporting undefined identifiers.

    Ghidra bodies call every callee and touch every global by name, but the body has no
    prototypes at all. The seed names are exactly the project's symbols, so a name used as
    `name(` is a function and anything else is an object; declaring them mechanically is
    what turns a body that scores 0 because it does not compile into one that can be
    measured. Without this loop only a handful of REL bodies ever built: the previous
    repair path invoked `lift_scaffold --repair`, a switch that does not exist.
    """
    flags = M.with_module_flags(module, ["-O4,p"])
    # Declare every Ghidra-named symbol the body mentions in one pass. mwcc reports one
    # undefined identifier per compile, so a compile loop alone costs one compiler run per
    # symbol and a medium body needs dozens; the prefix set below is exactly the names
    # Ghidra invents for code/data it could not resolve, and it covers the vast majority.
    body_text = src.read_text(errors="replace")
    body_part = body_text.split("/* Ghidra emitter builtins", 1)[-1]
    idents = set(re.findall(r"\b((?:fn_|FUN_|lbl_|DAT_|PTR_|UNK_|sub_|jumptable_|jpt_|"
                            r"caseD_|switchD_|LAB_|thunk_)[A-Za-z0-9_]*)\b", body_part))
    decls: list[str] = []
    seen: set[str] = set()
    for n in sorted(idents - {label}):
        seen.add(n)
        if re.search(rf"\b{re.escape(n)}\s*\(", body_part):
            decls.append(f"extern u32 {n}();")
        else:
            decls.append(f"extern u32 {n};")
    if decls:
        marker = "/* Ghidra emitter builtins"
        src.write_text(body_text.replace(marker, "\n".join(decls) + "\n" + marker, 1))
    obj = tmp.with_suffix(".o")
    for _ in range(rounds):
        ok, log = M.build(src, obj, "GC/1.3", flags)
        if ok:
            break
        names = [n for n in dict.fromkeys(UNDEF.findall(log)) if n not in seen]
        if not names:
            break
        add = []
        for n in names:
            seen.add(n)
            if re.search(rf"\b{re.escape(n)}\s*\(", src.read_text(errors="replace")):
                add.append(f"extern u32 {n}();")
            else:
                add.append(f"extern u32 {n};")
        if not add:
            break
        decls.extend(add)
        text = src.read_text(errors="replace")
        marker = "/* Ghidra emitter builtins"
        text = text.replace(marker, "\n".join(decls) + "\n" + marker, 1)
        src.write_text(text)
    # Anything left (casts, conversions, pointer arithmetic on the new externs) is the
    # diagnostic-class repair lift_scaffold already owns. Only keep its output when it is
    # still a translation unit: an empty repair result is worse than none.
    scaffold = ROOT / "tools" / "lift_scaffold.py"
    if scaffold.is_file():
        out = tmp.parent / (tmp.stem + "_scaffold")
        out.mkdir(parents=True, exist_ok=True)
        subprocess.run([sys.executable, str(scaffold), "--src", str(src), "--out", str(out),
                        "--compiler", "GC/1.3"] + [f"--flag={f}" for f in flags]
                       + ["--rounds", "4"], cwd=ROOT, capture_output=True, check=False)
        fixed = out / src.name
        if fixed.is_file():
            cand = fixed.read_text(errors="replace")
            if "{" in cand.split("/* Ghidra emitter builtins", 1)[-1] and len(cand) > 400:
                src.write_text(cand)


def score_one(job) -> dict:
    module, unit, src, workdir = job
    retail = M.unit_paths(module, unit.split(":")[-1])["retail"]
    obj = Path(workdir) / (unit.split(":")[-1] + ".o")
    flags = M.with_module_flags(module, ["-O4,p"])
    ok, log, used = M.build_like_install(src, obj, "GC/1.3", flags, retail)
    if not ok:
        return {"unit": unit, "built": False,
                "error": (log.strip().splitlines() or ["?"])[-1]}
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        script = ROOT / "tools" / tool
        if not script.is_file():
            continue
        argv = [sys.executable, str(script), str(obj)]
        if tool != "autopost.py":
            argv.append(str(retail))
        subprocess.run(argv, cwd=ROOT, capture_output=True, check=False)
    sc = M.score(module, unit.split(":")[-1], obj, retail)
    return {"unit": unit, "built": True, "pct": sc.get("pct"), "ok": bool(sc.get("ok")),
            "reloc_equal": sc.get("reloc_equal"), "extra": sc.get("extra_sections"),
            "flags": used}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--c", required=True, help="Ghidra export produced by ghidra_export.java")
    ap.add_argument("--module", default="main")
    ap.add_argument("--by-address", action="store_true",
                    help="match functions by entry address (for a raw DOL import, which "
                         "has no symbol names)")
    ap.add_argument("--out", default="/tmp/opencode/ghidra_lift")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--manifest", default="")
    ap.add_argument("--only-open", action="store_true",
                    help="skip units the database already has as matched")
    a = ap.parse_args(argv)
    text = Path(a.c).read_text(errors="replace")
    funcs = split_functions(text)
    index = unit_index(a.module, a.only_open)
    by_addr = address_index(a.module) if a.by_address else {}
    workdir = Path(a.out)
    workdir.mkdir(parents=True, exist_ok=True)
    jobs, matched = [], 0
    for f in funcs:
        unit = index.get(f["name"]) or index.get(f["name"].lower())
        if not unit and by_addr:
            try:
                unit = by_addr.get(int(f["addr"], 0))
            except (TypeError, ValueError):
                unit = None
        if not unit:
            continue
        matched += 1
        src = repair(f["body"], workdir, unit, a.module)
        jobs.append((a.module, f"{a.module}:{unit}", src, workdir))
    if a.limit:
        jobs = jobs[: a.limit]
    print(f"ghidra_lift: {len(funcs)} functions exported, {matched} matched a unit, "
          f"{len(jobs)} scored", flush=True)
    results = []
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for row in pool.map(score_one, jobs):
            results.append(row)
    built = [r for r in results if r.get("built")]
    hits = [r for r in built if r.get("ok")]
    built.sort(key=lambda r: -(r.get("pct") or 0))
    for r in built[:15]:
        print(f"  {r['pct']:6.2f}%  {r['unit']}  reloc={r['reloc_equal']}", flush=True)
    print(f"ghidra_lift: {len(built)} built, {len(hits)} exact of {len(jobs)}")
    if hits and a.manifest:
        Path(a.manifest).write_text(json.dumps(
            [{"unit": h["unit"], "src": str(workdir / (h["unit"].split(':')[-1] + ".c")),
              "compiler": "GC/1.3", "flags": h["flags"]} for h in hits], indent=1) + "\n")
        print(f"ghidra_lift: manifest -> {a.manifest}")
    return 0 if hits else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
