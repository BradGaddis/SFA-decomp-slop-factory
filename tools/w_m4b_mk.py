#!/usr/bin/env python3
"""w_m4b_mk.py - materialise host candidates from a JSON host description.

Every m4 lwalloc-host reconstruction is the same 96 lines of free-inline
boilerplate plus a few dozen lines of host code.  This keeps the boilerplate in
one place and the per-unit work in JSON:

    /var/tmp/w_m4b/hosts.json  = {"fn_8_9114": {"decls": ["..."], "code": "..."}}

`decls` are extra extern/typedef lines, `code` is the whole host function text
(functions may be several; each is emitted verbatim).  The blob body is the
byte-exact one measured in finding m4-lwalloc-free-shape / w_hosts-cpp.

    python3 tools/w_m4b_mk.py fn_8_9114 [...]      # write candidates
    python3 tools/w_m4b_mk.py --all
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WORK = Path("/var/tmp/w_m4b")
HOSTS = WORK / "hosts.json"
OUT = WORK / "cand"

FREE = """\
static inline void lwfree(void *ptr)
{
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;
    if (ptr == NULL) {
        return;
    }
    b = (Blk *)((u8 *)ptr - 16);
    if (((u32)b & 0xf) != 0) {
        fn_801F75F0(lbl_8_rodata_304, ptr);
        return;
    }
    if (b->pool != 0) {
        fn_801F75F0(lbl_8_rodata_330, b->pool, 0);
        return;
    }
    end = lbl_8_bss_10[0] + lbl_8_bss_14;
    if ((u32)ptr < lbl_8_bss_10[0] || (u32)ptr >= end) {
        fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10[0], ptr, end);
        return;
    }
    if (b->next != NULL) {
        b->next->prev = b->prev;
    }
    if (b->prev != NULL) {
        b->prev->next = b->next;
    }
    if ((Blk *)lbl_8_bss_2C == b) {
        lbl_8_bss_2C = b->prev;
    }
    limit = lbl_8_bss_34;
    idx = b->idx;
    size = (1u << (b->idx + lbl_8_bss_30[0] + 1)) + 16;
    if (idx >= limit) {
        size = ((idx + 0xf) & ~0xfu) + 16;
    }
    if ((Blk *)lbl_8_bss_18[0] == (Blk *)((u8 *)b + size)) {
        lbl_8_bss_18[0] = (u32)b;
        lbl_8_bss_1C[0] += size;
        return;
    }
    if (idx >= limit) {
        if (lbl_8_bss_28[0] != NULL) {
            ((Blk *)lbl_8_bss_28[0])->next = b;
        }
        b->next = (Blk *)NULL;
        b->prev = (Blk *)lbl_8_bss_28[0];
        lbl_8_bss_28[0] = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24[0])[b->idx];
        ((Blk **)lbl_8_bss_24[0])[b->idx] = b;
    }
}
"""

HEAD = """\
#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern void fn_801F75F0(const char *fmt, ...);
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_24[];
extern void *lbl_8_bss_28[];
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
"""


def render(entry: dict, cpp: bool) -> str:
    decls = "\n".join(entry.get("decls") or [])
    head = HEAD
    if cpp:
        # the blob family is C++ source: `delete p` is the only spelling that loads the
        # vtable straight into r12 (finding w_hosts-cpp), so virtual-call hosts are .cp
        head = HEAD.replace("extern void fn_801F75F0", 'extern "C" void fn_801F75F0')
        head = head.replace("extern u32 lbl_8_bss_10[];", 'extern "C" u32 lbl_8_bss_10[];')
        for name in ("s32 lbl_8_bss_14", "u32 lbl_8_bss_18[]", "u32 lbl_8_bss_1C[]",
                     "u32 lbl_8_bss_24[]", "void *lbl_8_bss_28[]", "void *lbl_8_bss_2C"):
            head = head.replace("extern " + name, 'extern "C" ' + name)
        for name in ("char lbl_8_rodata_304[]", "char lbl_8_rodata_330[]",
                     "char lbl_8_rodata_364[]", "u32 lbl_8_bss_30[]", "u32 lbl_8_bss_34"):
            head = head.replace("extern " + name, 'extern "C" ' + name)
    parts = [head]
    if decls:
        parts.append(decls + "\n")
    if entry.get("free", True):
        parts.append(FREE)
    parts.append("\n" + entry["code"])
    return "".join(parts)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="*")
    ap.add_argument("--all", action="store_true")
    a = ap.parse_args()
    hosts = json.loads(HOSTS.read_text())
    units = list(hosts) if a.all else a.units
    if not units:
        ap.error("name units or pass --all")
    OUT.mkdir(parents=True, exist_ok=True)
    for u in units:
        if u not in hosts:
            print(f"{u}: not in {HOSTS}")
            continue
        cpp = bool(hosts[u].get("lang") == "cp")
        p = OUT / f"{u}.{'cp' if cpp else 'c'}"
        p.write_text(render(hosts[u], cpp))
        print(p)
    return 0


if __name__ == "__main__":
    sys.exit(main())
