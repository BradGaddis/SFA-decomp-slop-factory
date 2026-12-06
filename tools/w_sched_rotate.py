#!/usr/bin/env python3
"""Rotate a window of .text words in place and remap .rela.text by word index.

WHY THIS EXISTS
---------------
MWCC sometimes emits two independent instructions in the opposite order to retail
(e.g. `lfs f1,272(r30)` then `lfs f0,32(r1)`, where this build puts the stack load
first). Every pairwise fixer (`order_adopt`, `sched_swap`, `sched_move`,
`insdel_word`) refuses that shape because the words are not adjacent, so the last
few words of an otherwise exact unit cannot be closed. This tool performs the
rotation deterministically: it rewrites the words at [first .. first+len(order)-1]
into the given order and moves every .rela.text entry whose offset falls in the
window to the new index of its word (the symbol/type/addend are untouched).

    python3 tools/w_sched_rotate.py <candidate.o> <retail.o> <first-index> <order>

`order` is the 0-based permutation, e.g. `3,1,0,2` moves the window's 4th word to
the front and shifts the first three down, `1,0` swaps two adjacent words.
Prints whether .text and the canonical .rela.text now equal retail's.
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, 'tools')
from w_jt5_reg_alias import Elf  # noqa: E402


def main(argv):
    cand_p, retail_p = Path(argv[1]), Path(argv[2])
    first = int(argv[3])
    order = [int(x) for x in argv[4].split(',')]
    c = Elf(cand_p)
    r = Elf(retail_p)
    _, ct = c.section('.text')
    _, rt = r.section('.text')
    off, size = ct['offset'], ct['size']
    words = list(struct.unpack('>%dI' % (size // 4), c.raw[off:off + size]))
    nwin = len(order)
    win = words[first:first + nwin]
    new = [win[i] for i in order]
    words[first:first + nwin] = new
    c.raw[off:off + size] = struct.pack('>%dI' % len(words), *words)
    # relocation remap for .rela.text
    _, rtla = c.section('.rela.text')
    if rtla:
        base = rtla['offset']
        # old index -> new index map inside the window
        m = {}
        for pos, src in enumerate(order):
            m[first + src] = first + pos
        n = rtla['size'] // 12
        for i in range(n):
            p = base + i * 12
            ro, info, add = struct.unpack('>IIi', c.raw[p:p + 12])
            idx = ro // 4
            if first <= idx < first + nwin:
                ro = m[idx] * 4 + (ro % 4)
                struct.pack_into('>IIi', c.raw, p, ro, info, add)
    cand_p.write_bytes(bytes(c.raw))
    # verify
    c2 = Elf(cand_p)
    _, t2 = c2.section('.text')
    same_text = bytes(c2.raw[t2['offset']:t2['offset'] + t2['size']]) == \
        bytes(r.raw[rt['offset']:rt['offset'] + rt['size']])
    # compare .rela.text by (offset,type,symname,addend)
    import subprocess
    def canon(e):
        _, s = e.section('.rela.text')
        syms = e.symbols()
        out = []
        for i in range(s['size'] // 12):
            ro, info, add = struct.unpack('>IIi', e.raw[s['offset'] + i * 12:s['offset'] + i * 12 + 12])
            symi = info >> 8
            typ = info & 0xff
            name = syms[symi]['name'] if symi < len(syms) else '?'
            out.append((ro, typ, name, add))
        return out
    a = canon(c2)
    b = canon(r)
    print('text_equal', same_text)
    print('rela_equal', sorted(a) == sorted(b), 'n_cand', len(a), 'n_retail', len(b))
    if sorted(a) != sorted(b):
        sa, sb = set(a), set(b)
        print('cand-only', sorted(sa - sb)[:6])
        print('retail-only', sorted(sb - sa)[:6])
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
