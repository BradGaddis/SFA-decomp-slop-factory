#!/usr/bin/env python3
"""asmlocalize.py <dtk.s> <retail.o> <out.s> [base_hex] [symprefix]

Rewrite a dtk-generated split .s so that GNU as reproduces the retail object's
relocation table exactly.

Measured problem: dtk writes a *global* label at every branch target the entry
table references, so GNU as emits an R_PPC_REL14/REL24 for each same-section
branch (145 vs retail's 26) and zeroes the displacement field of every forward
reference.  Two rules fix both symptoms at once:

  * a branch to a same-section global label becomes a branch to a *local* alias
    at the same address -> the assembler resolves it, no relocation, and the
    displacement bytes match retail;
  * a site that DOES carry a retail relocation keeps the global spelling, and a
    site whose retail relocation names the function itself plus an addend is
    spelled `bl fn_19_1DEC+0xNNN` (GNU as emits field 0 + that exact addend,
    which is what retail has).
"""
import re
import subprocess
import sys

LINE = re.compile(r'^/\*\s+([0-9A-F]{8})\s+([0-9A-F]{8})\s+([0-9A-F ]+?)\s*\*/\s*(.*)$')
SYM = re.compile(r'^\.sym\s+([A-Za-z_][A-Za-z0-9_]*),\s*(\w+)\s*$')
NAME_OFF = re.compile(r'^lbl_(\d+)_[A-Za-z]+_([0-9A-Fa-f]+)$')


def retail_relocs(obj):
    out = subprocess.run(
        ['build/tools/binutils/powerpc-eabi-readelf', '-rW', obj],
        capture_output=True, text=True, check=True).stdout
    rel = []
    for ln in out.splitlines():
        f = ln.split()
        if len(f) >= 5 and re.fullmatch(r'[0-9A-Fa-f]{8}', f[0]) and f[2].startswith('R_PPC'):
            off = int(f[0], 16)
            name = f[4]
            add = 0
            try:
                add = int(f[-1], 16)
            except ValueError:
                add = 0
            rel.append((off, f[2], name, add))
    return rel


def main():
    # DEFECT #1055: the paths were used verbatim, so the tool only worked from the repo root.
    # Resolve against the CWD first, then the repo root, so a lane can call it from anywhere.
    from pathlib import Path as _P  # noqa: PLC0415
    _root = _P(__file__).resolve().parents[1]

    def _resolve(p):
        cand = _P(p)
        if cand.is_file():
            return str(cand)
        alt = _root / p
        return str(alt if alt.exists() else cand)

    asm, obj, out = _resolve(sys.argv[1]), _resolve(sys.argv[2]), str(_P(sys.argv[3]))
    base = int(sys.argv[4], 16) if len(sys.argv) > 4 else None

    src = open(asm).read().splitlines()
    self_name = None
    for ln in src:
        mf = re.match(r'^\.fn\s+([A-Za-z_][A-Za-z0-9_]*),', ln.strip())
        if mf:
            self_name = mf.group(1)
            break

    rels = retail_relocs(obj)
    lowfix = {}
    for off, kind, name, add in rels:
        if kind == 'R_PPC_ADDR16_LO':
            lowfix[off - 2] = name
    # The first instruction comment's address is the unit's base: instruction 0
    # sits at .text offset 0, and every label name carries its own address.
    if base is None:
        for ln in src:
            m0 = LINE.match(ln)
            if m0:
                base = int(m0.group(1), 16)
                break
        else:
            raise SystemExit('no instructions in %s' % asm)
    keep_off = set()
    selfcall = {}
    for off, kind, name, add in rels:
        insn = off & ~3
        keep_off.add(insn)
        if name == self_name:
            selfcall[insn] = (name, add)
    labels = {}
    for ln in src:
        m = SYM.match(ln.strip())
        if m:
            mo = NAME_OFF.match(m.group(1))
            if mo:
                labels[m.group(1)] = int(mo.group(2), 16) - base

    order = sorted(labels.items(), key=lambda kv: -len(kv[0]))
    out_lines = []
    ninstr = 0
    for ln in src:
        m = LINE.match(ln)
        if m:
            off = int(m.group(1), 16) - base
            text = m.group(4)
            ninstr += 1
            if off in selfcall:
                nm, add = selfcall[off]
                out_lines.append('%s\t%s %s+0x%x' % (ln[:ln.index(text) - 1] if text in ln else '', text.split()[0], nm, add))
                continue
            if off in keep_off:
                if text.strip() == 'nop' and off in lowfix:
                    # retail encodes `ori r0, r0, sym@l` whose linked result is 0;
                    # dtk printed it as a bare nop and dropped the relocation.
                    out_lines.append('%s\tori r0, r0, %s@l'
                                     % (ln[:ln.index(text)], lowfix[off]))
                    continue
                out_lines.append(ln)
                continue
            new = text
            for name, loff in order:
                if name in new:
                    new = new.replace(name, '.Lb_%x' % loff)
            out_lines.append(ln[:ln.index(text)] + new)
            continue
        ms = SYM.match(ln.strip())
        if ms and ms.group(1) in labels:
            out_lines.append('.Lb_%x:' % labels[ms.group(1)])
        out_lines.append(ln)

    open(out, 'w').write('\n'.join(out_lines) + '\n')
    sys.stderr.write('instructions %d  reloc sites %d  labels %d  selfcalls %d\n'
                     % (ninstr, len(keep_off), len(labels), len(selfcall)))


main()
