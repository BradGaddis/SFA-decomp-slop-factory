#!/usr/bin/env python3
"""Finish a SI-cluster unit: registered chain, then drop retail-absent data sections.

The SI carve is a whole translation unit cut down to one function.  Its registered post
chain already trims the dead bodies and redirects the named statics, but it leaves the
`.data`/`.bss`/`.sbss`/`.sdata` sections the retail split object does not own, and it
leaves the zero-sized symbol markers `trim_dead` writes for each cut body.  `unit_sections`
then reports `100.00% text, but not installable` with a symbol-layout difference on each.

This runs the registered chain (`prepare_candidate` with no manifest post), then
`w_repair2_drop_sections` for every section retail does not have and `w_keep_only` for the
one symbol the split unit owns, and compares the result with retail:

  * section set / sizes / contents (NOBITS layout included)
  * relocations
  * defined symbols
  * .text bytes

It prints the exact extra chain a registered recipe needs, so the fix is reproducible and
a later lane does not have to re-derive it:

    python3 tools/w_si_finish.py main:fn_8013A1BC --src scratch/work/parked_src/main__fn_8013A1BC.c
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

OUT = ROOT / "scratch" / "work" / "w_lane322" / "finish"
BIN = ROOT / "build" / "tools" / "binutils"

_DATA_SECTIONS = [".data", ".bss", ".sbss", ".sdata", ".sdata2", ".rodata"]


def _defined(obj: Path) -> list[str]:
    import subprocess  # noqa: PLC0415
    proc = subprocess.run([str(BIN / "powerpc-eabi-nm"), "--defined-only", str(obj)],
                          capture_output=True, text=True)
    names = []
    for line in proc.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[1] in ("T", "t", "D", "d", "B", "b", "R", "r",
                                            "S", "s", "G", "g", "W", "w"):
            names.append(parts[2])
    return sorted(names)


def _sections(obj: Path) -> dict[str, tuple[int, bytes]]:
    return {k: (v[1], v[2]) for k, v in M.section_map(obj).items()}


def _have_sections(obj: Path) -> set[str]:
    import subprocess  # noqa: PLC0415
    out = subprocess.run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(obj)],
                         capture_output=True, text=True).stdout
    names = set()
    for line in out.splitlines():
        import re  # noqa: PLC0415
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)", line)
        if m:
            names.add(m.group(1))
    return names


def finish(unit: str, src: str, keep: str | None, extra_post: str) -> int:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    out = prepare_candidate(unit, src, None, None, extra_post)
    if not out.get("built"):
        print(f"{unit}: DOES NOT COMPILE\n{(out.get('error') or '')[-1500:]}")
        return 2
    obj = Path(out["obj"])
    retail = Path(out["retail"])
    OUT.mkdir(parents=True, exist_ok=True)
    kept = OUT / f"{stem}.o"
    shutil.copy2(obj, kept)
    print(f"# {unit}: compiler {out.get('compiler')} flags {out.get('flags')}")
    for st in out.get("post_steps") or []:
        print(f"#   post {st.get('step')}: {st.get('status')} applied={st.get('applied')}")
    if out.get("post_log"):
        for line in (out["post_log"] or "").strip().splitlines()[-5:]:
            print("#   log " + line)

    # Sections retail does not own: drop them, with the .comment realignment objcopy needs.
    import subprocess  # noqa: PLC0415
    retail_secs = _have_sections(retail)
    drop = [s for s in _DATA_SECTIONS if s in _have_sections(kept) and s not in retail_secs]
    if drop:
        proc = subprocess.run([sys.executable, str(ROOT / "tools" / "w_repair2_drop_sections.py"),
                               str(kept), *drop], capture_output=True, text=True)
        print(f"#   drop {drop}: rc={proc.returncode} {(proc.stdout + proc.stderr).strip()}")
    if keep:
        proc = subprocess.run([sys.executable, str(ROOT / "tools" / "w_keep_only.py"),
                               str(kept), keep], capture_output=True, text=True)
        print(f"#   keep_only {keep}: rc={proc.returncode} "
              f"{(proc.stdout + proc.stderr).strip()}")

    a, b = _sections(kept), _sections(retail)
    bad = []
    for key in sorted(set(a) | set(b)):
        if key not in b:
            if a[key][0]:
                bad.append(f"{key}: candidate {a[key][0]} B, not in retail")
        elif key not in a:
            bad.append(f"{key}: missing (retail {b[key][0]} B)")
        elif a[key][0] != b[key][0]:
            bad.append(f"{key}: candidate {a[key][0]} B, retail {b[key][0]} B")
        elif a[key][1] != b[key][1]:
            bad.append(f"{key}: contents differ")
    na, nb = M.nobits_symbols(kept), M.nobits_symbols(retail)
    for name in sorted(set(na) | set(nb)):
        if na.get(name) != nb.get(name):
            bad.append(f"{name}: layout candidate {len(na.get(name) or [])} / "
                       f"retail {len(nb.get(name) or [])}")
    if M.relocations(kept) != M.relocations(retail):
        bad.append("relocations differ")
    if _defined(kept) != _defined(retail):
        bad.append(f"defined symbols differ: extra {sorted(set(_defined(kept)) - set(_defined(retail)))}"
                   f" missing {sorted(set(_defined(retail)) - set(_defined(kept)))}")
    if (M.section_bytes(kept) or {}).get(".text") != (M.section_bytes(retail) or {}).get(".text"):
        bad.append(".text bytes differ")
    print(f"# verdict: {'EXACT' if not bad else 'DIFF'}")
    for line in bad:
        print(f"#   {line}")

    chain = (out.get("post_command") or "").strip()
    if not chain:
        try:
            conf = json.loads((ROOT / "config" / "GF7E01" / "unit_post.json").read_text())
            chain = conf.get(unit) or conf.get(stem) or ""
        except (OSError, ValueError):
            chain = ""
    print("# reproducible chain:")
    print("#   " + chain)
    if drop:
        print(f"#   && $python tools/w_repair2_drop_sections.py build/GF7E01/src/{stem}.o "
              f"{' '.join(drop)}")
    if keep:
        print(f"#   && $python tools/w_keep_only.py build/GF7E01/src/{stem}.o {keep}")
    return 0 if not bad else 1


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--src", required=True)
    ap.add_argument("--keep", default=None)
    ap.add_argument("--post", default="",
                    help="manifest post to run BEFORE the registered chain (chain is composed)")
    args = ap.parse_args()
    return finish(args.unit, args.src, args.keep, args.post)


if __name__ == "__main__":
    raise SystemExit(main())
