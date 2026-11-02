#!/usr/bin/env python3
"""Diagnostic probe for one carved SDK unit: write each header variant, print full logs."""
import sys
from pathlib import Path
sys.path.insert(0, 'tools')
import match as M
import w_sdkcarve as W

unit = sys.argv[1]
module, _, stem = unit.rpartition(':')
module = module or 'main'
idx = W.sdk_index()
src = idx[stem][0]
body = W.extract(src, stem)
inc = W.includes(src)
print("src:", src, "includes:", inc, "body bytes:", len(body))
retail = M.section_bytes(M.unit_paths(module, stem)['retail']).get('.text', b'')
print("retail text:", len(retail))
for v, hdrs in enumerate(W.header_variants(inc, src.parent.name)):
    p = Path(f'/var/tmp/w_sdkcarve/probe_{stem}_{v}.c')
    p.write_text("\n".join(hdrs) + "\n\n" + body + "\n")
    ok, log = M.build(p, p.with_suffix('.o'), 'GC/1.2.5n', ['-i', f'src/sdk/{src.parent.name}', '-O4,p'])
    got = M.section_bytes(p.with_suffix('.o')).get('.text', b'') if ok else b''
    print(f"--- variant {v} {hdrs} ok={ok} len={len(got)} equal={got == retail}")
    if not ok:
        print(log[-1500:])
    elif got != retail:
        n = min(len(got), len(retail)) // 4
        for i in range(n):
            if got[i*4:i*4+4] != retail[i*4:i*4+4]:
                print("first diff word", i, "retail", retail[i*4:i*4+4].hex(), "cand", got[i*4:i*4+4].hex())
                break
        else:
            print("prefix equal; length retail", len(retail), "cand", len(got))
