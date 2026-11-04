#!/usr/bin/env python3
"""w_blobB_pre.py - the family's shared preamble: Sp, sp_dtor, virtual-table classes.

The refcounted-shared-pointer idiom (`Sp`, `sp_dtor`, `fn_8_7634`) is solved and
repeated in 55 of this wave's units; keeping it in one place stops each candidate
from re-deriving it.
"""
from __future__ import annotations

SP = '''class Del {
public:
    virtual void d0(int a);
};

class R {
public:
    s32 cnt;
};

typedef struct Sp Sp;
struct Sp { void *ptr; R *ref; };

static inline void sp_dtor(Sp *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            ((Del *)p->ptr)->d0(1);
        }
        p->ref = (R *)NULL;
        p->ptr = (void *)NULL;
    }
}
'''

def vtclass(name: str, n: int, args: str = "", ret: str = "void") -> str:
    lines = [f"class {name} {{", "public:"]
    for i in range(n):
        lines.append(f"    virtual {ret} v{i}({args});" if args else
                     f"    virtual {ret} v{i}();")
    lines.append("};")
    return "\n".join(lines)
