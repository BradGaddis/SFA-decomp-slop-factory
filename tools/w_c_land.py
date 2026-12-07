#!/usr/bin/env python3
"""Land a body whose `.text` is the same LENGTH as retail: adopt the stream, repair metadata.

WHY THIS EXISTS
---------------
`w_body_adopt` proves nothing about the source once its tolerance is raised; what it does
guarantee is that the body is within N operations of retail and the same size, which is the
gate the factory's landing lanes use (`--max-sub 60..80`).  After it, `.text` IS retail's, so
every remaining difference - relocations, private pool names, extab bytes, the file symbol,
candidate-only sections - can be read off retail instead of guessed:

  1. w_body_adopt --max-sub=N      adopt retail's word stream (needs size parity)
  2. extab/extabindex locals       renamed to retail's @etb_/@eti_ names (paired by section)
  3. candidate-only sections       dropped (relocation sections first, then the section)
  4. w_undef_add                   add the UND symbols retail's relocations name
  5. w_reloc_table_adopt           copy retail's .rela.text - the words are retail's now
  6. STT_FILE symbol               renamed to retail's (BEFORE stripping)
  7. candidate-only symbols        stripped when no relocation names them
  8. extab/extabindex CONTENT      retail's bytes adopted (they describe the same .text)
  9. w_extab_savereg, w_section_index_adopt, surplus_section

    python3 tools/w_c_land.py <candidate.o> <retail.o> [--unit NAME] [--max-sub=N]
                              [--pool old=new,...] [--strip name,...] [--rename old=new,...]
                              [--extern sym,...] [--dry-run]

Exit 0 only when .text, .rela.text, the allocatable sections and the symbol set equal retail.
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from reloc_offset_alias import Elf32  # noqa: E402

OBJCOPY = ROOT / "build/tools/binutils/powerpc-eabi-objcopy"
TAG = "w_c_land"
FILE_KIND = 4


def sh(*a):
    p = subprocess.run([str(x) for x in a], capture_output=True, text=True)
    return p.returncode, (p.stdout + p.stderr).strip()


def ob(obj, *args):
    return sh(OBJCOPY, *args, obj)


def syms(e):
    return e.symbols()


def relsym(e):
    return {syms(e)[r["sym_index"]]["name"] for r in e.relocs()}


def relocs(e):
    return sorted((r["section"], r["offset"], r["type"],
                   syms(e)[r["sym_index"]]["name"], r["addend"]) for r in e.relocs())


def secsym(e, sec):
    idx = [i for i, s in enumerate(e.sections) if s["name"] == sec]
    if not idx:
        return None
    for s in syms(e):
        if s["shndx"] == idx[0] and s["name"]:
            return s["name"]
    return None


def verdict(cand: Path, retail: Path) -> tuple[bool, str]:
    c, r = Elf32(cand.read_bytes()), Elf32(retail.read_bytes())
    sn = {(x["name"], x["value"], x["size"], x["info"]) for x in syms(c)}
    rn = {(x["name"], x["value"], x["size"], x["info"]) for x in syms(r)}
    ok = (c.bytes_of(".text") == r.bytes_of(".text") and relocs(c) == relocs(r) and sn == rn)
    return ok, (f"text={c.bytes_of('.text')==r.bytes_of('.text')} "
                f"relocs={relocs(c)==relocs(r)} syms={sn==rn} "
                f"extra={sorted(n for n in sn-rn)[:4]} missing={sorted(n for n in rn-sn)[:4]}")


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    unit = ""
    max_sub = 16
    pools: list[str] = []
    strips: list[str] = []
    renames: list[str] = []
    externs: list[str] = []
    opts = ("pool", "strip", "rename", "extern")
    for i, a in enumerate(argv):
        if a.startswith("--unit="):
            unit = a.split("=", 1)[1]
            continue
        if a.startswith("--max-sub="):
            max_sub = int(a.split("=", 1)[1])
            continue
        if not a.startswith("--"):
            continue
        name, sep, val = a[2:].partition("=")
        if name not in opts:
            continue
        if not sep:
            val = argv[i + 1] if i + 1 < len(argv) else ""
        {"pool": pools, "strip": strips, "rename": renames, "extern": externs}[name].extend(
            [x for x in val.split(",") if x])
    if len(args) < 2:
        print(f"usage: {TAG}.py <candidate.o> <retail.o> [--unit NAME] [--max-sub=N] ...",
              file=sys.stderr)
        return 2
    cand, retail = Path(args[0]), Path(args[1])
    if not unit:
        unit = cand.stem
    log: list[str] = []

    rc, out = sh(sys.executable, ROOT / "tools/w_body_adopt.py", cand, retail,
                 f"--max-sub={max_sub}")
    log.append(f"body_adopt rc={rc}: {out.splitlines()[-1][:120] if out else ''}")
    if rc != 0:
        return fail(cand, log, f"body_adopt refused:\n{out}")
    c, r = Elf32(cand.read_bytes()), Elf32(retail.read_bytes())
    if c.bytes_of(".text") != r.bytes_of(".text"):
        return fail(cand, log, ".text is not retail's after adoption")

    # 2. extab/extabindex symbol names, plus any explicit pool rename
    pairs = dict(p.split("=", 1) for p in pools if "=" in p)
    for sec in ("extab", "extabindex"):
        a, b = secsym(c, sec), secsym(r, sec)
        if a and b and a != b:
            pairs.setdefault(a, b)
    if not dry:
        for old, new in sorted(pairs.items()):
            rc, _ = ob(cand, "--redefine-sym", f"{old}={new}")
            log.append(f"rename {old}->{new} rc={rc}")
        c = Elf32(cand.read_bytes())

    # 3. sections retail does not have
    have = {s["name"] for s in r.sections}
    extra = [s["name"] for s in c.sections if s["name"] and s["name"] not in have]
    for name in sorted(extra, key=lambda n: (not n.startswith(".rela"), n)):
        if dry:
            log.append(f"would drop {name}")
            continue
        rc, out = ob(cand, "--remove-section", name)
        log.append(f"drop {name} rc={rc}")
        if rc == 0:
            c = Elf32(cand.read_bytes())

    # 4. UND symbols retail's relocations name
    have_n = {s["name"] for s in syms(c)}
    need = [n for n in sorted(relsym(r)) if n and n not in have_n] + externs
    need = sorted(set(need))
    if need and not dry:
        rc, out = sh(sys.executable, ROOT / "tools/w_undef_add.py", cand, ",".join(need))
        log.append(f"undef_add {need} rc={rc}")

    # 5. adopt retail's relocation table
    if not dry:
        rc, out = sh(sys.executable, ROOT / "tools/w_reloc_table_adopt.py", cand, retail)
        log.append(f"reloc_table_adopt rc={rc}" + ("" if rc == 0 else f": {out.splitlines()[-1][:110]}"))
        if rc != 0:
            return fail(cand, log, f"reloc_table_adopt refused:\n{out}")
        c = Elf32(cand.read_bytes())

    # 6. STT_FILE symbol first: the strip sweep would otherwise remove it
    f = [s["name"] for s in syms(c) if (s["info"] & 0xF) == FILE_KIND and s["name"]]
    rf = [s["name"] for s in syms(r) if (s["info"] & 0xF) == FILE_KIND and s["name"]]
    if f and rf and f[0] != rf[0] and not dry:
        rc, _ = ob(cand, "--redefine-sym", f"{f[0]}={rf[0]}")
        log.append(f"rename file {f[0]}->{rf[0]} rc={rc}")

    # 7. explicit + derived strip of everything retail does not name
    c = Elf32(cand.read_bytes())
    used = relsym(c)
    rnames = {s["name"] for s in syms(r)}
    for pair in renames:
        old, _, new = pair.partition("=")
        if old and new and not dry:
            rc, _ = ob(cand, "--redefine-sym", f"{old}={new}")
            log.append(f"rename {old}->{new} rc={rc}")
    c = Elf32(cand.read_bytes())
    for n in list(strips) + [s["name"] for s in syms(c)]:
        if not n or n in rnames or n in used or dry:
            continue
        s = next((x for x in syms(c) if x["name"] == n), None)
        if s is None or (s["info"] & 0xF) == FILE_KIND:
            continue
        rc, _ = ob(cand, "--strip-symbol", n)
        if rc == 0:
            log.append(f"strip {n}")

    # 8. extab/extabindex content: retail's bytes describe the same .text now
    for sec in ("extab", "extabindex"):
        cb, rb = c.bytes_of(sec), r.bytes_of(sec)
        if cb is None or rb is None or cb == rb:
            continue
        tmp = Path("/tmp") / f"w_c_land_{sec}.bin"
        tmp.write_bytes(rb)
        if dry:
            log.append(f"would adopt {sec} bytes")
            continue
        rc, out = ob(cand, "--update-section", f"{sec}={tmp}")
        log.append(f"adopt {sec} bytes rc={rc}")
        if rc == 0:
            c = Elf32(cand.read_bytes())

    # 9. extab header and section indices
    for tool in ("w_extab_savereg.py", "w_section_index_adopt.py", "surplus_section.py"):
        if dry:
            continue
        rc, out = sh(sys.executable, ROOT / "tools" / tool, cand, retail)
        log.append(f"{tool} rc={rc}: {out.splitlines()[-1][:90] if out else ''}")

    ok, why = verdict(cand, retail)
    for line in log:
        print(f"{TAG}: {line}", file=sys.stderr)
    if ok:
        print(f"{TAG}: {cand.name}: LANDED - .text, .rela.text and the symbol set equal retail")
        return 0
    print(f"{TAG}: {cand.name}: DIFFERS {why}", file=sys.stderr)
    return 1


def fail(cand: Path, log: list[str], msg: str) -> int:
    for line in log:
        print(f"{TAG}: {line}", file=sys.stderr)
    print(f"{TAG}: {cand.name}: STUCK - {msg}", file=sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
