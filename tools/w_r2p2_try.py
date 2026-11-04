#!/usr/bin/env python3
"""w_r2p2_try: measure candidate C for one unit across the recipe ladder, with a diff.

The r2 part2 slice is measured the way it is submitted: unit_flags/unit_mw when
registered, `-O4,p` + GC/2.6 otherwise (the registration for every src/GF7E01
unit), then GC/1.2.5n, GC/1.3 and GC/1.3.2 as the lower-propagation fallbacks.
Acceptance is the install contract, not object_equivalent(): every section equal,
relocations equal, and the same defined text symbols as retail.

    python3 tools/w_r2p2_try.py main:fn_801D11A8 body.c
    python3 tools/w_r2p2_try.py main:fn_801D11A8 --asm        # retail listing
    python3 tools/w_r2p2_try.py main:fn_801D11A8 body.c --diff
    python3 tools/w_r2p2_try.py main:fn_801D11A8 --inline <<'EOF' ... EOF

Exit 0 only when the object satisfies the install contract.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

FLAGS_JSON = ROOT / "config" / "GF7E01" / "unit_flags.json"
MW_JSON = ROOT / "config" / "GF7E01" / "unit_mw.json"
LADDER = ["GC/2.6", "GC/1.2.5n", "GC/1.3", "GC/1.3.2"]
_CACHE: dict[str, dict] = {}


def _json(path: Path) -> dict:
    key = str(path)
    if key not in _CACHE:
        _CACHE[key] = json.loads(path.read_text()) if path.is_file() else {}
    return _CACHE[key]


def recipe(unit: str) -> tuple[str | None, list[str]]:
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    flags = _json(FLAGS_JSON).get(f"{module}:{stem}") or _json(FLAGS_JSON).get(stem)
    mw = _json(MW_JSON).get(f"{module}:{stem}") or _json(MW_JSON).get(stem)
    if flags is None:
        retail = Path(M.unit_paths(module, stem)["retail"])
        secs = M.section_bytes(retail) if retail.is_file() else {}
        need_cpp = any(k.startswith((".extab", "extab")) for k in secs)
        flags = ["-O4,p"] + (["-Cpp_exceptions", "on"] if need_cpp else [])
    return mw, list(flags)


def _defined_text(path: Path) -> list[str]:
    nm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
    if not (nm.is_file() and Path(path).is_file()):
        return []
    import subprocess  # noqa: PLC0415
    out = subprocess.run([str(nm), "--defined-only", str(path)],
                         capture_output=True, text=True).stdout
    return sorted(line.split()[2] for line in out.splitlines()
                  if len(line.split()) >= 3 and line.split()[1] in ("T", "W"))


_TMP: list[str] = []


def fast_score(unit: str, src: str | Path, compiler: str, flags: list[str]) -> dict:
    """Score without the build's post chain.

    The post chain (link_alias / local_sym_alias / reloc_offset_alias) rewrites
    symbols and relocations; it never changes `.text`. Screening thousands of
    candidates through it costs four subprocesses per compile and, with several
    waves on one box, is what made a 700-unit sweep run at four units a minute.
    `.text` equality is screened here; anything that reaches 100 % is re-measured
    through the full `prepare_candidate` before it is called exact.
    """
    import tempfile  # noqa: PLC0415
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = Path(M.unit_paths(module, stem)["retail"])
    objdir = Path(tempfile.mkdtemp(prefix="fast-"))
    obj = objdir / f"{stem}.o"
    ok, log, used = M.build_like_install(Path(src), obj, compiler, list(flags), retail)
    if not ok:
        return {"built": False, "compiler": compiler, "flags": used,
                "error": (log or "").strip().splitlines()[-1:]}
    sc = dict(M.score(module, stem, obj))
    sc["built"] = True
    sc["obj"] = str(obj)
    sc["compiler"] = compiler
    sc["flags"] = used
    sc["sections_ok"] = bool(sc.get("ok"))
    sc["exact"] = (bool(sc.get("ok")) and bool(sc.get("reloc_equal"))
                   and (sc.get("pct") or 0) >= 100.0
                   and defined_text(obj) == defined_text(retail))
    _TMP.append(str(objdir))
    return sc


def defined_text(path: str | Path) -> list[str]:
    return _defined_text(Path(path))


def measure(unit: str, src: str | Path, compiler: str, flags: list[str]) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = prepare_candidate(unit, str(src), compiler, flags)
    if not out.get("built"):
        return {"built": False, "compiler": compiler, "flags": flags,
                "error": (out.get("error") or "").strip().splitlines()[-1:]}
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = Path(M.unit_paths(module, stem)["retail"])
    sc = dict(out.get("score") or {})
    sc["built"] = True
    sc["obj"] = out["obj"]
    sc["compiler"] = compiler
    sc["flags"] = out.get("flags") or flags
    sc["sections_ok"] = bool(sc.get("ok"))
    sc["symbols_ok"] = _defined_text(Path(out["obj"])) == _defined_text(retail)
    sc["exact"] = bool(sc["sections_ok"] and sc.get("reloc_equal") and sc["symbols_ok"]
                       and (sc.get("pct") or 0) >= 100.0)
    return sc


def disasm(obj: Path, limit: int = 400) -> list[str]:
    out = M.run([str(ROOT / "build/tools/binutils/powerpc-eabi-objdump"),
                 "-dr", "--section=.text", str(obj)]).stdout
    lines = []
    for ln in out.splitlines():
        if not ln.startswith(" ") or "\t" not in ln:
            continue
        lines.append(ln.split("\t", 1)[-1].strip())
    return lines[:limit]


def diff(unit: str, obj: Path) -> None:
    module, _, stem = unit.rpartition(":")
    retail = Path(M.unit_paths(module, stem)["retail"])
    a, b = disasm(retail), disasm(obj)
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else ""
        y = b[i] if i < len(b) else ""
        print(f"{i*4:4d} {' ' if x == y else '!'} {x:38s} | {y}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source", nargs="?")
    ap.add_argument("--compiler")
    ap.add_argument("--flags")
    ap.add_argument("--asm", action="store_true")
    ap.add_argument("--diff", action="store_true")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args(argv)
    unit = args.unit if ":" in args.unit else f"main:{args.unit}"
    module, _, stem = unit.rpartition(":")
    if args.asm:
        print(Path(M.unit_paths(module, stem)["asm"]).read_text())
        return 0
    if not args.source:
        print(Path(M.unit_paths(module, stem)["asm"]).read_text())
        return 0
    mw, flags = recipe(unit)
    if args.flags:
        import re  # noqa: PLC0415
        flags = re.split(r";|,(?=-)", args.flags)
    ladder = ([args.compiler] if args.compiler else
              ([mw] if mw else []) + [c for c in LADDER if c != mw])
    best = None
    for c in ladder:
        r = measure(unit, args.source, c, flags)
        if not r.get("built"):
            if not args.quiet:
                print(f"{unit} [{c}] no build: {r.get('error')}")
            continue
        if not args.quiet:
            print(f"{unit} [{c} {' '.join(r['flags'])}] pct {r['pct']:.2f}"
                  f"{' EXACT' if r['exact'] else ''}"
                  f"{'' if r['sections_ok'] else ' sections:' + str(sc_diff(r))[:160]}")
        if best is None or (r.get("pct") or 0) > (best.get("pct") or 0):
            best = r
        if r["exact"]:
            return 0
    if best and args.diff:
        diff(unit, Path(best["obj"]))
    return 1


def sc_diff(r: dict) -> list[str]:
    s = r.get("sections") or {}
    return [k for k, v in s.items() if v != "ok"]


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
