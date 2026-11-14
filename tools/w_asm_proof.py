#!/usr/bin/env python3
"""w_asm_proof.py <candidate.o> <retail.o>

Object-level proof for an ASSEMBLY unit, in the same terms unit_sections reports:
allocatable section bytes, the full relocation table (offset, type, symbol,
addend) and the symbol table (nm -n).  Exits non-zero on any difference.

Why this exists: unit_sections routes a `.s` source to mwcceppc, which refuses
it ("not compilable source"), so a proven-asm unit cannot be verified through the
MCP tool.  This is the gate that stands in for it.
"""
import subprocess
import sys

B = 'build/tools/binutils/powerpc-eabi-'


def run(*a):
    return subprocess.run([B + a[0]] + list(a[1:]), capture_output=True, check=False)


def sections(obj):
    out = run('readelf', '-SW', obj).stdout.decode()
    alloc = {}
    for ln in out.splitlines():
        f = ln.split()
        if len(f) > 8 and f[0] == '[' and 'A' in f[8] and f[2] != 'NULL':
            alloc[f[2]] = int(f[6], 16)
    return alloc


def sec_bytes(obj, name):
    p = subprocess.run([B + 'objcopy', '-O', 'binary', '--only-section', name,
                        obj, '/dev/stdout'], capture_output=True).stdout
    return p


def relocs(obj):
    out = run('readelf', '-rW', obj).stdout.decode()
    rows = []
    for ln in out.splitlines():
        f = ln.split()
        if len(f) >= 5 and len(f[0]) == 8 and f[2].startswith('R_PPC'):
            rows.append((f[0].lower(), f[2], f[4], f[-1]))
    return rows


def nm(obj):
    return run('nm', '-n', obj).stdout.decode()


def main():
    cand, retail = sys.argv[1], sys.argv[2]
    ok = True
    sa, sr = sections(cand), sections(retail)
    for name, size in sr.items():
        ba, br = sec_bytes(cand, name), sec_bytes(retail, name)
        same = ba == br
        ok &= same
        print('section %-10s retail %6d cand %6d bytes_equal %s'
              % (name, size, len(ba), same))
        if not same:
            for i in range(0, min(len(ba), len(br)), 4):
                if ba[i:i + 4] != br[i:i + 4]:
                    print('   @%05x cand %s retail %s' % (i, ba[i:i + 4].hex(), br[i:i + 4].hex()))
    # DEFECT #1056: GNU as emits EMPTY .data/.bss for a .s that declares neither, and the old
    # check failed any extra allocatable section - so a byte-exact transcription was reported as
    # a failure until `dtk elf fixup` was run. An extra section of size 0 contributes nothing to
    # the link, so it is not a difference; an extra section with bytes still is.
    extra = {n for n in set(sa) - set(sr) if sa.get(n)}
    if extra:
        print('candidate has extra allocatable sections: %s' % sorted(extra))
        ok = False
    empty = sorted(n for n in set(sa) - set(sr) if not sa.get(n))
    if empty:
        print('note: ignoring empty section(s) the assembler emitted: %s' % empty)
    ra, rr = relocs(cand), relocs(retail)
    rokeq = ra == rr
    ok &= rokeq
    print('relocs retail %d cand %d equal %s' % (len(rr), len(ra), rokeq))
    if not rokeq:
        for i in range(max(len(ra), len(rr))):
            a = ra[i] if i < len(ra) else None
            r = rr[i] if i < len(rr) else None
            if a != r:
                print('   %d cand %s retail %s' % (i, a, r))
    na, nr = nm(cand), nm(retail)
    nokeq = na == nr
    ok &= nokeq
    print('symtab_equal %s (retail %d lines)' % (nokeq, len(nr.splitlines())))
    if not nokeq:
        import difflib
        for ln in list(difflib.unified_diff(nr.splitlines(), na.splitlines(),
                                            'retail', 'cand', lineterm=''))[:40]:
            print('   ' + ln)
    print('PROOF', 'ok' if ok else 'FAIL')
    sys.exit(0 if ok else 1)


main()
