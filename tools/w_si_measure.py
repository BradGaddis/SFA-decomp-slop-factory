#!/usr/bin/env python3
"""Measure a SI-cluster candidate through the registered recipe, keeping the object.

WHY THIS EXISTS
---------------
The SI cluster units are whole-TU carve fragments.  Their `.text` can be exact while the
object still carries file-scope statics retail's split object does not own, so every
diagnosis needs the candidate object itself: its data-section locals with offsets and
sizes, its defined/undefined symbols, and its relocations against retail's.

`prepare_candidate` already builds the object through the registered recipe and post chain,
but it lives in a per-run temp directory.  This tool copies it to a stable path
(`scratch/work/w_lane322/<stem>.o`) and prints the four views a data-layout fix needs:

  sections   candidate vs retail, per allocatable section (size / content / layout)
  locals     every defined symbol in .bss/.sbss/.sdata/.sdata2/.data with offset and size
  defined    defined symbols, candidate vs retail
  relocs     relocation sites by section (candidate and retail side by side)

    python3 tools/w_si_measure.py main:GetTypeCallback --src scratch/work/w_si/x.c
    python3 tools/w_si_measure.py main:GetTypeCallback --src ... --post "data_extern.py --section .bss=foo"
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

OUT = ROOT / "scratch" / "work" / "w_lane322"
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"

_DATA = (".bss", ".sbss", ".sdata", ".sdata2", ".data")


def _nm(obj: Path) -> list[tuple[str, str, int, int]]:
    """(section, name, value, size) for every defined symbol."""
    import subprocess  # noqa: PLC0415
    proc = subprocess.run([str(NM), "-S", "--defined-only", str(obj)],
                          capture_output=True, text=True)
    out = []
    for line in proc.stdout.splitlines():
        parts = line.split()
        if len(parts) == 4:
            value, size, typ, name = parts
        elif len(parts) == 3:
            value, typ, name = parts
            size = "0"
        else:
            continue
        try:
            out.append((typ, name, int(value, 16), int(size, 16)))
        except ValueError:
            continue
    return out


def _sections(obj: Path) -> dict[str, tuple[int, bytes]]:
    raw = M.section_map(obj)
    return {k: (v[1], v[2]) for k, v in raw.items()}


def _relocs(obj: Path) -> dict[str, list[str]]:
    return M.relocations(obj)


def report(unit: str, src: str, post: str, compiler: str | None, flags: str | None) -> int:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    fl = None
    if flags:
        from unit_sections import parse_flags  # noqa: PLC0415
        fl = parse_flags(flags)
    out = prepare_candidate(unit, src, compiler, fl, post)
    if not out.get("built"):
        print(f"{unit}: DOES NOT COMPILE\n{(out.get('error') or '')[-2000:]}")
        return 2
    obj = Path(out["obj"])
    retail = Path(out["retail"])
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    OUT.mkdir(parents=True, exist_ok=True)
    kept = OUT / f"{stem}.o"
    shutil.copy2(obj, kept)
    print(f"# unit {unit}  compiler {out.get('compiler')}  flags {out.get('flags')}")
    for st in out.get("post_steps") or []:
        print(f"# post {st.get('step')}: {st.get('status')} applied={st.get('applied')}")
    score = out.get("score") or {}
    print(f"# text pct {score.get('pct')}  reloc_equal {score.get('reloc_equal')}"
          f"  ok {score.get('ok')}")
    if out.get("post_log"):
        tail = (out["post_log"] or "").strip().splitlines()[-6:]
        for line in tail:
            print("# log " + line)
    print(f"# kept candidate at {kept.relative_to(ROOT)}")

    a, b = _sections(kept), _sections(retail)
    print("\n== sections (candidate | retail)")
    for key in sorted(set(a) | set(b)):
        ca = f"{a[key][0]:6d} B {'same' if key in b and a[key][1] == b[key][1] else 'DIFF'}" \
            if key in a else "-"
        cb = f"{b[key][0]:6d} B" if key in b else "-"
        flag = "" if (key in a and key in b and a[key][0] == b[key][0]
                      and a[key][1] == b[key][1]) else "  <-- differs"
        print(f"  {key:14s} {ca:22s} | {cb:12s}{flag}")

    print("\n== candidate data locals (.bss .sbss .sdata .sdata2 .data)")
    for typ, name, value, size in sorted(_nm(kept), key=lambda r: (r[0], r[2])):
        if typ.lower() in ("b", "d", "s", "g") and not name.startswith("."):
            sec = {"b": ".bss", "d": ".data", "s": ".sdata", "g": ".sbss"}[typ.lower()]
            print(f"  {sec:7s} {value:08X} size {size:4d}  {name}")
    print("\n== retail data locals")
    ret_locals = [(t, n, v, s) for t, n, v, s in _nm(retail)
                  if t.lower() in ("b", "d", "s", "g") and not n.startswith(".")]
    if not ret_locals:
        print("  (none)")
    for typ, name, value, size in sorted(ret_locals, key=lambda r: (r[0], r[2])):
        sec = {"b": ".bss", "d": ".data", "s": ".sdata", "g": ".sbss"}[typ.lower()]
        print(f"  {sec:7s} {value:08X} size {size:4d}  {name}")

    da = {n for _t, n, _v, _s in _nm(kept)}
    db = {n for _t, n, _v, _s in _nm(retail)}
    print("\n== defined symbols")
    for n in sorted(da - db):
        print(f"  candidate-only {n}")
    for n in sorted(db - da):
        print(f"  retail-only    {n}")

    ra, rb = _relocs(kept), _relocs(retail)
    print("\n== relocations")
    for sec in sorted(set(ra) | set(rb)):
        x, y = ra.get(sec, []), rb.get(sec, [])
        if x == y:
            print(f"  {sec}: {len(x)} identical")
            continue
        print(f"  {sec}: candidate {len(x)} / retail {len(y)}")
        for line in sorted(set(y) - set(x)):
            print(f"    retail    {line}")
        for line in sorted(set(x) - set(y)):
            print(f"    candidate {line}")

    print("\n== undefined (external) references")
    import subprocess  # noqa: PLC0415
    for label, path in (("candidate", kept), ("retail", retail)):
        proc = subprocess.run([str(NM), "-u", str(path)], capture_output=True, text=True)
        names = sorted(line.split()[-1] for line in proc.stdout.splitlines() if line.strip())
        print(f"  {label}: {', '.join(names)}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--src", required=True)
    ap.add_argument("--post", default="")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    args = ap.parse_args()
    return report(args.unit, args.src, args.post, args.compiler, args.flags)


if __name__ == "__main__":
    raise SystemExit(main())
