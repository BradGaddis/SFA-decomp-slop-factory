#!/usr/bin/env python3
"""Name a compiled unit's exception-table symbols the way the retail object does.

THE BLOCKER
-----------
MWCC names the two blocks a unit owns in `extab`/`extabindex` as plain local `@N` labels.
Retail names the same blocks by address: `@etb_80005E28` (extab) and `@eti_800098BC`
(extabindex).  Nothing refers to the index symbol, so the relocation lists are equal and
`local_sym_alias` (which is gated on a relocation difference) returns without touching it -
while `mwldeppc` DOES read the name: it emits a 4-byte gap after an extabindex block whose
symbol it does not recognise as an entry, shifting every later exception-table entry and the
whole image.  Measured on main:auto_fn_80029620_text: sections, bytes and relocations were
retail's to the byte, and the linked main.dol still differed (extabindex 0x5120 -> 0x5128,
then ALIGN(0x20) moved .text by 0x20 and 16,845 symbols with it).  Renaming `@30` to
retail's `@eti_800098BC` clears it (proven: link_screen SAFE).

USAGE
    python3 tools/w_extab_sym_name.py <candidate.o> [<retail.o>]

The name is derived from retail, never guessed: each candidate local symbol in `extab` or
`extabindex` is paired with the single retail symbol at the same (section, value, size), and
only a retail name of the `@etb_`/`@eti_` form is adopted.

HARD GATES
  * every allocatable section's bytes are equal to retail's;
  * only a UNIQUE (section, value, size) retail match is renamed - never a guess;
  * the renamed symbol must actually exist in the candidate table;
  * after the write every retail exception-table symbol must exist in the candidate.

Exit codes: 0 = renamed (or nothing to rename), 1 = refused.
"""
from __future__ import annotations

import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import mwcomment  # noqa: E402
import match as M  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"
SECTIONS = ("extab", "extabindex")
RETAIL_RX = re.compile(r"^@et[bip]_[0-9A-Fa-f]{8}$")
LOCAL_RX = re.compile(r"^@\d+$")


def _table(obj: Path) -> tuple[list[dict], dict[int, str]]:
    """(defined symbols, section-index -> section name) for one ELF32 object."""
    hdr = subprocess.run([str(READELF), "-SW", str(obj)], capture_output=True,
                         text=True).stdout
    names: dict[int, str] = {}
    for line in hdr.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            names[int(m.group(1))] = m.group(2)
    out = subprocess.run([str(READELF), "-sW", str(obj)], capture_output=True,
                         text=True).stdout
    syms: list[dict] = []
    for line in out.splitlines():
        # Num: Value Size Type Bind Vis Ndx Name
        m = re.match(r"\s*\d+:\s+([0-9A-Fa-f]+)\s+(\d+)\s+(\S+)\s+(\S+)\s+(\S+)"
                     r"\s+(\S+)\s*(\S*)\s*$", line)
        if not m:
            continue
        value, size, typ, bind, vis, ndx, name = m.groups()
        if not ndx.isdigit() or not name:
            continue
        syms.append({"section": names.get(int(ndx), ""), "value": int(value, 16),
                     "size": int(size), "type": typ, "bind": bind, "vis": vis,
                     "name": name})
    return syms, names


def main(argv: list[str]) -> int:
    if not argv:
        sys.exit("usage: w_extab_sym_name.py <candidate.o> [<retail.o>]")
    cand = Path(argv[0])
    if not cand.is_file():
        sys.exit(f"w_extab_sym_name: no such object: {cand}")
    if len(argv) > 1:
        retail = Path(argv[1])
    else:
        s = str(cand.resolve())
        retail = Path(s.replace("/src/", "/obj/")) if "/build/GF7E01/src/" in s else None
        if retail is None or not retail.is_file():
            sys.exit("w_extab_sym_name: cannot derive the retail object; pass it as argv[2]")
    if not OBJCOPY.is_file() or not READELF.is_file():
        sys.exit("w_extab_sym_name: missing binutils")

    cb, rb = M.section_bytes(cand), M.section_bytes(retail)
    for name in sorted(set(cb) | set(rb)):
        if cb.get(name) != rb.get(name):
            print(f"w_extab_sym_name: {name} differs from retail - not a naming problem")
            return 1

    mine, _ = _table(cand)
    theirs, _ = _table(retail)
    rename: dict[str, str] = {}
    for sym in mine:
        if sym["section"] not in SECTIONS or sym["type"] != "OBJECT":
            continue
        if not LOCAL_RX.match(sym["name"]):
            continue
        at = [t for t in theirs
              if t["section"] == sym["section"] and t["value"] == sym["value"]
              and t["size"] == sym["size"] and RETAIL_RX.match(t["name"])]
        names = {t["name"] for t in at}
        if not names:
            continue
        if len(names) > 1:
            print(f"w_extab_sym_name: {sym['name']} at {sym['section']}+{sym['value']:#x} "
                  f"matches several retail symbols {sorted(names)} - refusing to guess")
            return 1
        target = names.pop()
        if target != sym["name"]:
            rename[sym["name"]] = target

    if not rename:
        print("w_extab_sym_name: exception-table symbol names already match retail")
        return 0

    args: list[str] = []
    for old, new in sorted(rename.items()):
        args += ["--redefine-sym", f"{old}={new}"]
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / cand.name
        snap = mwcomment.snapshot(cand)
        proc = subprocess.run([str(OBJCOPY), *args, str(cand), str(out)],
                              capture_output=True, text=True)
        if proc.returncode != 0 or not out.is_file():
            sys.exit(f"w_extab_sym_name: objcopy failed for {cand.name}: "
                     f"{proc.stdout}{proc.stderr}")
        mwcomment.resync(snap, out)
        after, _ = _table(out)
        have = {s["name"] for s in after}
        missing = sorted({t["name"] for t in theirs if t["section"] in SECTIONS
                          and RETAIL_RX.match(t["name"])} - have)
        if missing:
            print(f"w_extab_sym_name: retail symbol(s) still missing: {missing}")
            return 1
        cand.write_bytes(out.read_bytes())
    pairs = ", ".join(f"{a}->{b}" for a, b in sorted(rename.items()))
    print(f"w_extab_sym_name: {cand.name}: renamed {pairs}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
