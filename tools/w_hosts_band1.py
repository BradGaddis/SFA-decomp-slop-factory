#!/usr/bin/env python3
"""w_hosts_band1.py - host sources for the 400-600 B members of the family.

Each row is (extra externs, prelude/classes, body).  Two shapes cover the band:

  scalar-delete  vtable store, inlined base/member destructors, free(this-4)
  sp-release     refcount to zero frees the control block (and, in some units,
                 deletes the owned object), then nulls both slots

The family is C++, so the owned object is destroyed with `delete`, which is what
makes Metrowerks emit the retail `lwz r12,0(r3) / li r4,1 / lwz r12,8(r12)`
scalar-deleting-destructor call.  Member destructors are written as static
inline functions taking the member's own address: the inlined `if (this)` is
what produces retail's `addic. r0,<base>,<off>` guards.

    python3 tools/w_hosts_band1.py /var/tmp/w_hosts/cand [unit ...]
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))
from w_hosts_lib import BASE_EXTERNS, write_cpp, with_free  # noqa: E402

ROWS = {}


def add(unit, externs="", prelude="", body=""):
    ROWS[unit] = (externs, prelude, body)


# ---------------------------------------------------------------- 444 B: dtor --
add("fn_8_4414",
    """extern u32 lbl_8_data_1124;
extern void fn_8_C300(void *self, void *p);
extern void fn_8_4638(void *self, void *p);
""",
    """typedef struct M4414 M4414;
struct M4414 { u32 f0; void *f4; };
typedef struct P4414 P4414;
struct P4414 { u32 pad[6]; M4414 m; };
""",
    """static inline void fn_8_4414_dtor2(void *o)
{
    if (&((P4414 *)o)->m != NULL) {
        if (((P4414 *)o)->m.f4 != NULL) {
            fn_8_C300((u8 *)o + 0x18, ((P4414 *)o)->m.f4);
        }
    }
}

static inline void fn_8_4414_dtor1(P4414 *o)
{
    if (&o->m != NULL) {
        fn_8_4414_dtor2((void *)o);
    }
}

void *fn_8_4414(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_1124;
        fn_8_4414_dtor1((P4414 *)arg0);
        fn_8_4638(arg0, NULL);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
""")

# ---------------------------------------------------------------- 508 B: dtor --
add("fn_8_4638",
    """extern u32 lbl_8_data_11E4;
extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_1334;
extern void fn_8_B728(void *self, void *p);
""",
    """typedef struct M4638 M4638;
struct M4638 { u32 f0; void *f4; };
typedef struct P4638 P4638;
struct P4638 { u32 pad[2]; M4638 m; };
""",
    """static inline void fn_8_4638_dtor2(void *o)
{
    if (&((P4638 *)o)->m != NULL) {
        if (((P4638 *)o)->m.f4 != NULL) {
            fn_8_B728((u8 *)o + 0x08, ((P4638 *)o)->m.f4);
        }
    }
}

static inline void fn_8_4638_dtor1(P4638 *o)
{
    if (&o->m != NULL) {
        fn_8_4638_dtor2((void *)o);
    }
}

static inline void fn_8_4638_base2(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_1334;
    }
}

static inline void fn_8_4638_base1(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_128C;
        fn_8_4638_base2(p);
    }
}

void *fn_8_4638(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_11E4;
        fn_8_4638_dtor1((P4638 *)arg0);
        fn_8_4638_base1(arg0);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
""")

# ---------------------------------------------------------------- 540 B: dtor --
add("fn_8_37148",
    """extern u32 lbl_8_data_1CA4;
extern void fn_8_4638(void *self, void *p);
extern void fn_8_40CCC(void *self, s32 p);
""",
    """typedef struct M37148 M37148;
struct M37148 { u32 f0; };
typedef struct P37148 P37148;
struct P37148 { u32 pad[6]; M37148 m; };
""",
    """static inline void fn_8_37148_dtor2(void *o)
{
    if (&((P37148 *)o)->m != NULL) {
        fn_8_40CCC((u8 *)o + 0x18, 0);
    }
}

static inline void fn_8_37148_dtor1(P37148 *o)
{
    if (&o->m != NULL) {
        fn_8_37148_dtor2((void *)o);
    }
}

void *fn_8_37148(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_1CA4;
        fn_8_37148_dtor1((P37148 *)arg0);
        fn_8_4638(arg0, NULL);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
""")

# ---------------------------------------------------------------- 548 B: dtor --
add("fn_8_37880",
    """extern u32 lbl_8_data_1D68;
extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_1334;
extern void fn_8_39BB0(void *self, s32 p);
""",
    "",
    """static inline void fn_8_37880_base2(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_1334;
    }
}

static inline void fn_8_37880_base1(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_128C;
        fn_8_37880_base2(p);
    }
}

void *fn_8_37880(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_1D68;
        fn_8_39BB0((u8 *)arg0 + 0x1c, -1);
        fn_8_37880_base1(arg0);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
""")

# ------------------------------------------------------- 504 B: sp + delete ----
add("fn_8_6578",
    """extern void fn_801778A0(void *self);
""",
    """class Del6578 {
public:
    virtual ~Del6578();
};

typedef struct R6578 R6578;
struct R6578 { s32 cnt; };

typedef struct Sp6578 Sp6578;
struct Sp6578 { Del6578 *ptr; R6578 *ref; };

struct O6578 {
    Sp6578 sp;
};
""",
    """void *fn_8_6578(O6578 *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        if (arg0->sp.ref != NULL) {
            if (--arg0->sp.ref->cnt == 0) {
                lwfree(arg0->sp.ref);
                delete arg0->sp.ptr;
            }
            arg0->sp.ref = (R6578 *)NULL;
            arg0->sp.ptr = (Del6578 *)NULL;
        }
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
    return arg0;
}
""")

# ------------------------------------------------------- 508 B: sp + delete ----
add("fn_8_B0C8",
    """extern void fn_801778A0(void *self);
""",
    """class DelB0C8 {
public:
    virtual ~DelB0C8();
};

typedef struct RB0C8 RB0C8;
struct RB0C8 { s32 cnt; };

typedef struct SpB0C8 SpB0C8;
struct SpB0C8 { DelB0C8 *ptr; RB0C8 *ref; };

typedef struct M4B0C8 M4B0C8;
struct M4B0C8 { u32 d[4]; };

struct OB0C8 {
    u32 f0;
    M4B0C8 m4;
    SpB0C8 sp;
};
""",
    """static inline void fn_8_B0C8_sp(OB0C8 *o)
{
    if (&o->sp != NULL) {
        if (o->sp.ref != NULL) {
            if (--o->sp.ref->cnt == 0) {
                lwfree(o->sp.ref);
                delete o->sp.ptr;
            }
            o->sp.ref = (RB0C8 *)NULL;
            o->sp.ptr = (DelB0C8 *)NULL;
        }
    }
}

static inline void fn_8_B0C8_m4(OB0C8 *o)
{
    if (&o->m4 != NULL) {
        fn_8_B0C8_sp(o);
    }
}

void *fn_8_B0C8(OB0C8 *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        fn_8_B0C8_m4(arg0);
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
    return arg0;
}
""")

# ------------------------------------------------------- 548 B: sp, no delete --
add("fn_8_B4D8", "",
    """typedef struct RB4D8 RB4D8;
struct RB4D8 { s32 cnt; };

class DelB4D8 {
public:
    virtual ~DelB4D8();
};

typedef struct SpB4D8 SpB4D8;
struct SpB4D8 { DelB4D8 *ptr; RB4D8 *ref; };

typedef struct M4B4D8 M4B4D8;
struct M4B4D8 { u32 d[4]; };

struct OB4D8 {
    u32 f0;
    M4B4D8 m4;
    SpB4D8 sp;
};
""",
    """static inline void fn_8_B4D8_sp(OB4D8 *o)
{
    if (&o->sp != NULL) {
        if (o->sp.ref != NULL) {
            if (--o->sp.ref->cnt == 0) {
                lwfree(o->sp.ref);
                delete o->sp.ptr;
            }
            o->sp.ref = (RB4D8 *)NULL;
            o->sp.ptr = (DelB4D8 *)NULL;
        }
    }
}

static inline void fn_8_B4D8_m4(OB4D8 *o)
{
    if (&o->m4 != NULL) {
        fn_8_B4D8_sp(o);
    }
}

void fn_8_B4D8(void *arg0, OB4D8 *arg1)
{
    if (arg1 != NULL) {
        fn_8_B4D8_m4(arg1);
    }
}
""")

# ------------------------------------------------------- 508 B: sp + delete ----
add("fn_8_BCD0",
    """extern void fn_801778A0(void *self);
""",
    """class DelBCD0 {
public:
    virtual ~DelBCD0();
};

typedef struct RBCD0 RBCD0;
struct RBCD0 { s32 cnt; };

typedef struct SpBCD0 SpBCD0;
struct SpBCD0 { DelBCD0 *ptr; RBCD0 *ref; };

struct OBCD0 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    SpBCD0 sp;
};
""",
    """static inline void fn_8_BCD0_sp(SpBCD0 *p)
{
    if (p != NULL) {
        if (p->ref != NULL) {
            if (--p->ref->cnt == 0) {
                lwfree(p->ref);
                delete p->ptr;
            }
            p->ref = (RBCD0 *)NULL;
            p->ptr = (DelBCD0 *)NULL;
        }
    }
}

void *fn_8_BCD0(OBCD0 *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        fn_8_BCD0_sp(&arg0->sp);
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
    return arg0;
}
""")

# ------------------------------------------------------- 548 B: sp + delete ----
add("fn_8_C0D8", "",
    """class DelC0D8 {
public:
    virtual ~DelC0D8();
};

typedef struct RC0D8 RC0D8;
struct RC0D8 { s32 cnt; };

typedef struct SpC0D8 SpC0D8;
struct SpC0D8 { DelC0D8 *ptr; RC0D8 *ref; };

struct OC0D8 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    SpC0D8 sp;
};
""",
    """static inline void fn_8_C0D8_sp(SpC0D8 *p)
{
    if (p != NULL) {
        if (p->ref != NULL) {
            if (--p->ref->cnt == 0) {
                lwfree(p->ref);
                delete p->ptr;
            }
            p->ref = (RC0D8 *)NULL;
            p->ptr = (DelC0D8 *)NULL;
        }
    }
}

void fn_8_C0D8(void *arg0, OC0D8 *arg1)
{
    if (arg1 != NULL) {
        fn_8_C0D8_sp(&arg1->sp);
    }
}
""")


# ------------------------------------------------- 636 B: vector of index8 ----
add("fn_8_49C7C", "",
    """class Del49C7C {
public:
    virtual ~Del49C7C();
};

typedef struct R49C7C R49C7C;
struct R49C7C { s32 cnt; };

struct E49C7C {
    Del49C7C *obj;
    R49C7C *ref;
};

struct V49C7C {
    u32 n;
    u32 count;
    E49C7C *data;
};
""",
    """void fn_8_49C7C(V49C7C *arg0)
{
    E49C7C *base = arg0->data;
    E49C7C *p = base + arg0->count;
    while (p > base) {
        --p;
        if (p) {
            if (p->ref != NULL) {
                if (--p->ref->cnt == 0) {
                    lwfree(p->ref);
                    delete p->obj;
                }
                p->ref = (R49C7C *)NULL;
                p->obj = (Del49C7C *)NULL;
            }
        }
    }
    arg0->count = 0;
}
""")

# ------------------------------------------------- 528 B: vector of index12 ---
add("fn_8_49ED0", "",
    """struct E49ED0 {
    u32 f0;
    u32 f4;
    void *ref;
};

struct V49ED0 {
    u32 n;
    u32 count;
    E49ED0 *data;
};
""",
    """void fn_8_49ED0(V49ED0 *arg0)
{
    E49ED0 *base = arg0->data;
    E49ED0 *p = base + arg0->count;
    while (p > base) {
        --p;
        if (p) {
            if (p->ref != NULL) {
                lwfree(p->ref);
            }
        }
    }
    arg0->count = 0;
}
""")


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else "/var/tmp/w_hosts/cand"
    want = sys.argv[2:] or list(ROWS)
    for unit in want:
        externs, prelude, body = ROWS[unit]
        print(write_cpp(out, unit, BASE_EXTERNS + externs,
                        with_free(body), prelude))
    print(f"{len(want)} host sources in {out}")


if __name__ == "__main__":
    main()
