#!/usr/bin/env python3
"""Drop a private `.extab`/`.extabindex` pair ONLY when retail has neither.

WHY THIS EXISTS
---------------
MWCC emits an 8 B `.extab` + 12 B `.extabindex` pair for a C++ body under
`-Cpp_exceptions on`. Some retail objects own no extab at all (`main:fn_801E94B4` is a
252-byte `.text` with 7 sections and no unwind data), so the pair must go before the section
map can match. Registering the bare `w_repair2_drop_sections.py` for that was wrong the other
way round: an unconditional step in the canonical chain then removed the extab of units that
DO own one (`main:auto_fn_800AC854_text`), and the next `ninja` failed with
`local_sym_alias: section extab differs from retail`.

This wrapper takes the retail object and answers the only question that matters:

    retail has .extab / .extabindex  -> nothing to drop, exit 1 (post_step skips it)
    retail has neither               -> remove both from the candidate, exit 0

so `drop_extab` is safe in a shared chain: it can only ever move a unit towards retail.

    python3 tools/w_drop_extab.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"

sys.path.insert(0, str(ROOT / "tools"))
import mwcomment  # noqa: E402

SECTIONS = ("extab", "extabindex")


def _sections(obj: Path) -> set[str]:
    """Section names without the leading dot, read the way readelf prints them."""
    import re  # noqa: PLC0415

    readelf = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"
    hdr = subprocess.run([str(readelf), "-SW", str(obj)], capture_output=True,
                         text=True).stdout
    names = set()
    for line in hdr.splitlines():
        match = re.match(r"\s*\[\s*\d+\]\s+(\S+)", line)
        if match:
            names.add(match.group(1).lstrip("."))
    return names


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: w_drop_extab.py <candidate.o> <retail.o>", file=sys.stderr)
        return 1
    cand, retail = Path(argv[0]), Path(argv[1])
    retail_has = _sections(retail).intersection(SECTIONS)
    if retail_has:
        print(f"w_drop_extab: retail owns {', '.join(sorted(retail_has))}; nothing to drop",
              file=sys.stderr)
        return 1
    have = _sections(cand).intersection(SECTIONS)
    if not have:
        print("w_drop_extab: the candidate has no extab pair; nothing to drop", file=sys.stderr)
        # 'nothing to do' is SUCCESS: every build post chain joins its steps with `&&`, so
        # exiting 1 here aborts the chain and leaves the object unfinalised (defect #820/#842).
        return 0
    with tempfile.NamedTemporaryFile(delete=False, dir=str(cand.parent)) as tmp:
        out = tmp.name
    snap = mwcomment.snapshot(cand)
    args = [str(OBJCOPY)]
    for name in sorted(have):
        args += ["--remove-section", name]
    args += [str(cand), out]
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"w_drop_extab: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    Path(out).replace(cand)
    if mwcomment.realign(snap, cand):
        print(f"w_drop_extab: {cand.name}: .comment realigned to the "
              f"{len(mwcomment.symbols(cand))}-symbol table")
    print(f"w_drop_extab: {cand.name}: removed {', '.join(sorted(have))}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
