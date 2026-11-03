#!/usr/bin/env python3
"""w_hosts_band2.py - host sources for the 600-1000 B members of the family.

Same generator contract as w_hosts_band1: (externs, prelude, body) per unit, the
solved free blob appended, `.cp` out with one `extern "C"` block.

    python3 tools/w_hosts_band2.py /var/tmp/w_hosts/cand2 [unit ...]
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))
from w_hosts_lib import BASE_EXTERNS, write_cpp, with_free  # noqa: E402

ROWS = {}


def add(unit, externs="", prelude="", body=""):
    ROWS[unit] = (externs, prelude, body)


SP = """class Del%(tag)s {
public:
    virtual ~Del%(tag)s();
};

typedef struct R%(tag)s R%(tag)s;
struct R%(tag)s { s32 cnt; };

typedef struct Sp%(tag)s Sp%(tag)s;
struct Sp%(tag)s { Del%(tag)s *ptr; R%(tag)s *ref; };
"""

# ------------------------------------------------- 600 B: copy assignment ----
add("fn_8_242C8", "",
    SP % {"tag": "242C8"} + """
struct O242C8 {
    Sp242C8 sp;
};

struct O242C8_2 {
    Sp242C8 sp;
};
""",
    """void *fn_8_242C8(O242C8 *arg0, O242C8 *arg1)
{
    if (arg0 != arg1) {
        if (arg0->sp.ref != NULL) {
            if (--arg0->sp.ref->cnt == 0) {
                lwfree(arg0->sp.ref);
                delete arg0->sp.ptr;
            }
            arg0->sp.ref = (R242C8 *)NULL;
            arg0->sp.ptr = (Del242C8 *)NULL;
        }
        arg0->sp.ptr = arg1->sp.ptr;
        arg0->sp.ref = arg1->sp.ref;
        if (arg0->sp.ref != NULL) {
            arg0->sp.ref->cnt++;
        }
    }
    return arg0;
}
""")


# ------------------------------------- 3316 B: destructor with 11 members ----
add("fn_8_5884",
    """extern u32 lbl_8_data_C00;
extern u32 lbl_8_data_D38;
extern void fn_801EF1DC(void *self, void *dtor, s32 a, s32 b);
extern void fn_8_8C24(void *out, void *self, void *v, void *w);
extern void fn_8_AB18(void *self, void *p);
extern void fn_8_A390(void *self, void *p);
extern void fn_8_6578(void *self, s16 flag);
""",
    """class Del5884 {
public:
    virtual ~Del5884();
};

typedef struct R5884 R5884;
struct R5884 { s32 cnt; };

typedef struct Sp5884 Sp5884;
struct Sp5884 { Del5884 *ptr; R5884 *ref; };

typedef struct M5884 M5884;
struct M5884 { u32 f0; void *f4; u32 f8; };

typedef struct L16 L16;
struct L16 { u32 f0; void *f4; u32 f8; u32 fC; };

typedef struct M8 M8;
struct M8 { u32 f0; void *f4; };

typedef struct B5884 B5884;
struct B5884 {
    u32 vt;
    u32 pad4;
    M5884 m8;
    u8 pad0[0xE0];
    Sp5884 mF4;
    Sp5884 mFC;
    Sp5884 m104;
    Sp5884 m10C;
    u8 pad1[0x20];
    L16 m134;
    M5884 m144;
    M8 m150;
    u8 pad2[8];
    M5884 m160;
    Sp5884 m16C;
};
""",
    """static inline void fn_8_5884_spF4(B5884 *o)
{
    if (&o->mF4 != NULL) {
        if (o->mF4.ref != NULL) {
            if (--o->mF4.ref->cnt == 0) {
                lwfree(o->mF4.ref);
                delete o->mF4.ptr;
            }
            o->mF4.ref = (R5884 *)NULL;
            o->mF4.ptr = (Del5884 *)NULL;
        }
    }
}

static inline void fn_8_5884_spFC(B5884 *o)
{
    if (&o->mFC != NULL) {
        if (o->mFC.ref != NULL) {
            if (--o->mFC.ref->cnt == 0) {
                lwfree(o->mFC.ref);
                delete o->mFC.ptr;
            }
            o->mFC.ref = (R5884 *)NULL;
            o->mFC.ptr = (Del5884 *)NULL;
        }
    }
}

static inline void fn_8_5884_sp104(B5884 *o)
{
    if (&o->m104 != NULL) {
        if (o->m104.ref != NULL) {
            if (--o->m104.ref->cnt == 0) {
                lwfree(o->m104.ref);
                delete o->m104.ptr;
            }
            o->m104.ref = (R5884 *)NULL;
            o->m104.ptr = (Del5884 *)NULL;
        }
    }
}

static inline void fn_8_5884_sp10C(B5884 *o)
{
    if (&o->m10C != NULL) {
        if (o->m10C.ref != NULL) {
            if (--o->m10C.ref->cnt == 0) {
                lwfree(o->m10C.ref);
                delete o->m10C.ptr;
            }
            o->m10C.ref = (R5884 *)NULL;
            o->m10C.ptr = (Del5884 *)NULL;
        }
    }
}

static inline void fn_8_5884_sp16C(B5884 *o)
{
    if (&o->m16C != NULL) {
        if (o->m16C.ref != NULL) {
            if (--o->m16C.ref->cnt == 0) {
                lwfree(o->m16C.ref);
                delete o->m16C.ptr;
            }
            o->m16C.ref = (R5884 *)NULL;
            o->m16C.ptr = (Del5884 *)NULL;
        }
    }
}

static inline void fn_8_5884_m8(B5884 *o)
{
    if (&o->m8 != NULL) {
        if (&((B5884 *)o)->m8 != NULL) {
            if (o->m8.f4 != NULL) {
                fn_8_A390(&o->m8, o->m8.f4);
            }
        }
    }
}

static inline void fn_8_5884_m150(B5884 *o)
{
    if (&o->m150 != NULL) {
        if (&((B5884 *)o)->m150 != NULL) {
            if (o->m150.f4 != NULL) {
                fn_8_AB18(&o->m150, o->m150.f4);
            }
        }
    }
}

static inline void fn_8_5884_l134_body(void *o)
{
    if ((u8 *)o + 0x134 != NULL) {
        u32 out;
        u32 v;
        void *w;
        w = (void *)&((B5884 *)o)->m134.f4;
        v = ((B5884 *)o)->m134.f8;
        fn_8_8C24(&out, (void *)&((B5884 *)o)->m134, &v, (void **)&w);
    }
}

static inline void fn_8_5884_l134_mid(B5884 *o)
{
    if (&((B5884 *)o)->m134 != NULL) {
        fn_8_5884_l134_body((void *)o);
    }
}

static inline void fn_8_5884_l134(B5884 *o)
{
    if (&o->m134 != NULL) {
        fn_8_5884_l134_mid(o);
    }
}

static inline void fn_8_5884_l144_body(void *o)
{
    if ((u8 *)o + 0x144 != NULL) {
        u32 out;
        u32 v;
        void *w;
        w = (void *)&((B5884 *)o)->m144.f4;
        v = ((B5884 *)o)->m144.f8;
        fn_8_8C24(&out, (void *)&((B5884 *)o)->m144, &v, (void **)&w);
    }
}

static inline void fn_8_5884_l144_mid(B5884 *o)
{
    if (&((B5884 *)o)->m144 != NULL) {
        fn_8_5884_l144_body((void *)o);
    }
}

static inline void fn_8_5884_l144(B5884 *o)
{
    if (&o->m144 != NULL) {
        fn_8_5884_l144_mid(o);
    }
}

static inline void fn_8_5884_l160_body(void *o)
{
    if ((u8 *)o + 0x160 != NULL) {
        u32 out;
        u32 v;
        void *w;
        w = (void *)&((B5884 *)o)->m160.f4;
        v = ((B5884 *)o)->m160.f8;
        fn_8_8C24(&out, (void *)&((B5884 *)o)->m160, &v, (void **)&w);
    }
}

static inline void fn_8_5884_l160_mid(B5884 *o)
{
    if (&((B5884 *)o)->m160 != NULL) {
        fn_8_5884_l160_body((void *)o);
    }
}

static inline void fn_8_5884_l160(B5884 *o)
{
    if (&o->m160 != NULL) {
        fn_8_5884_l160_mid(o);
    }
}

void *fn_8_5884(B5884 *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_D38;
        fn_8_5884_sp16C(arg0);
        fn_8_5884_l160(arg0);
        fn_8_5884_m150(arg0);
        fn_8_5884_l144(arg0);
        fn_8_5884_l134(arg0);
        fn_801EF1DC((u8 *)arg0 + 0x114, (void *)fn_8_6578, 8, 4);
        fn_8_5884_sp10C(arg0);
        fn_8_5884_sp104(arg0);
        fn_8_5884_spFC(arg0);
        fn_8_5884_spF4(arg0);
        fn_8_5884_m8(arg0);
        if (arg0 != NULL) {
            *(u32 **)arg0 = &lbl_8_data_C00;
        }
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
""")


add("fn_8_217DC", """extern u32 fn_8_39790(void *a, void *b, void *c);""",
    """class Del217DC {
public:
    virtual ~Del217DC();
};

typedef struct R217DC R217DC;
struct R217DC { s32 cnt; };

typedef struct Sp217DC Sp217DC;
struct Sp217DC { Del217DC *ptr; R217DC *ref; };

typedef struct Src217DC Src217DC;
struct Src217DC { u32 pad0; u32 pad4; Del217DC *ptr; R217DC *ref; };

typedef struct Vt217DC Vt217DC;
struct Vt217DC { void (*slot[64])(void *); };

struct B217DC {
    Vt217DC *vt;
    u8 pad[0x130];
    u32 m134;
    Src217DC *f138;
};
""",
    """static inline void sp_dtor(Sp217DC *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R217DC *)NULL;
        p->ptr = (Del217DC *)NULL;
    }
}

void fn_8_217DC(B217DC *arg0)
{
    Src217DC *q;
    Sp217DC t;
    u32 qv;
    u32 out;
    arg0->vt->slot[0x68 / 4](arg0);
    q = arg0->f138;
    t.ptr = q->ptr;
    t.ref = q->ref;
    if (t.ref != NULL) {
        t.ref->cnt++;
    }
    qv = (u32)arg0->f138;
    fn_8_39790(&out, (void *)&arg0->m134, &qv);
    (*(void (**)(void *, void *))(*(u32 *)t.ptr + 0x50))(
        t.ptr, (void *)&arg0->m134);
    sp_dtor(&t);
}
""")

add("fn_8_21A58", """extern u32 fn_8_39790(void *a, void *b, void *c);""",
    """class Del21A58 {
public:
    virtual ~Del21A58();
};

typedef struct R21A58 R21A58;
struct R21A58 { s32 cnt; };

typedef struct Sp21A58 Sp21A58;
struct Sp21A58 { Del21A58 *ptr; R21A58 *ref; };

typedef struct Src21A58 Src21A58;
struct Src21A58 { u32 pad0; u32 pad4; Del21A58 *ptr; R21A58 *ref; };

typedef struct Vt21A58 Vt21A58;
struct Vt21A58 { void (*slot[64])(void *); };

struct B21A58 {
    Vt21A58 *vt;
    u8 pad[0x130];
    u32 m134;
    Src21A58 *f138;
};
""",
    """static inline void sp_dtor(Sp21A58 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R21A58 *)NULL;
        p->ptr = (Del21A58 *)NULL;
    }
}

void fn_8_21A58(B21A58 *arg0)
{
    Src21A58 *q;
    Sp21A58 t;
    u32 qv;
    u32 out;
    arg0->vt->slot[0x68 / 4](arg0);
    q = arg0->f138;
    t.ptr = q->ptr;
    t.ref = q->ref;
    if (t.ref != NULL) {
        t.ref->cnt++;
    }
    qv = (u32)arg0->f138;
    fn_8_39790(&out, (void *)&arg0->m134, &qv);
    (*(void (**)(void *, void *))(*(u32 *)t.ptr + 0x4c))(
        t.ptr, (void *)&arg0->m134);
    sp_dtor(&t);
}
""")

add("fn_8_25954", """extern void *fn_8_4AB4(s32 n);
extern void fn_8_7634(void *tmp, void *o);
extern void fn_8_4131C(void *out, void *a, void *b, void *c);
extern u32 lbl_8_data_1334;
extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_183C;""",
    """
class Del25954 {
public:
    virtual ~Del25954();
};

typedef struct R25954 R25954;
struct R25954 { s32 cnt; };

typedef struct Sp25954 Sp25954;
struct Sp25954 { Del25954 *ptr; R25954 *ref; };

typedef struct O25954 O25954;
struct O25954 { u32 vt; u32 f4; };

typedef struct B25954 B25954;
struct B25954 {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    u32 f138;
};
""",
    """static inline void sp_dtor(Sp25954 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R25954 *)NULL;
        p->ptr = (Del25954 *)NULL;
    }
}

void fn_8_25954(B25954 *arg0)
{
    O25954 *o;
    Sp25954 tmp;
    u32 q;
    u32 out;
    o = (O25954 *)fn_8_4AB4(8);
    if (o != NULL) {
        o->vt = (u32)&lbl_8_data_1334;
        o->vt = (u32)&lbl_8_data_128C;
        o->f4 = 0;
        o->vt = (u32)&lbl_8_data_183C;
    }
    fn_8_7634(&tmp, o);
    q = (u32)((u8 *)arg0 + 0x138);
    fn_8_4131C(&out, (void *)&arg0->m134, &q, (void *)&tmp);
    sp_dtor(&tmp);
}
""")

add("fn_8_2CED0", """extern void *fn_8_4AB4(s32 n);
extern void fn_8_7634(void *tmp, void *o);
extern void fn_8_4131C(void *out, void *a, void *b, void *c);
extern u32 lbl_8_data_1334;
extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_183C;""",
    """
class Del2CED0 {
public:
    virtual ~Del2CED0();
};

typedef struct R2CED0 R2CED0;
struct R2CED0 { s32 cnt; };

typedef struct Sp2CED0 Sp2CED0;
struct Sp2CED0 { Del2CED0 *ptr; R2CED0 *ref; };

typedef struct O2CED0 O2CED0;
struct O2CED0 { u32 vt; u32 f4; };

typedef struct B2CED0 B2CED0;
struct B2CED0 {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    u32 f138;
};
""",
    """static inline void sp_dtor(Sp2CED0 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R2CED0 *)NULL;
        p->ptr = (Del2CED0 *)NULL;
    }
}

void fn_8_2CED0(void *arg0, B2CED0 *self)
{
    O2CED0 *o;
    Sp2CED0 tmp;
    u32 q;
    u32 out;
    o = (O2CED0 *)fn_8_4AB4(8);
    if (o != NULL) {
        o->vt = (u32)&lbl_8_data_1334;
        o->vt = (u32)&lbl_8_data_128C;
        o->f4 = 0;
        o->vt = (u32)&lbl_8_data_183C;
    }
    fn_8_7634(&tmp, o);
    q = (u32)((u8 *)self + 0x04);
    fn_8_4131C(&out, self, &q, (void *)&tmp);
    sp_dtor(&tmp);
}
""")

add("fn_8_2D14C", """extern void *fn_8_4AB4(s32 n);
extern void fn_8_7634(void *tmp, void *o);
extern void fn_8_4131C(void *out, void *a, void *b, void *c);
extern u32 lbl_8_data_1334;
extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_183C;""",
    """
class Del2D14C {
public:
    virtual ~Del2D14C();
};

typedef struct R2D14C R2D14C;
struct R2D14C { s32 cnt; };

typedef struct Sp2D14C Sp2D14C;
struct Sp2D14C { Del2D14C *ptr; R2D14C *ref; };

typedef struct O2D14C O2D14C;
struct O2D14C { u32 vt; u32 f4; };

typedef struct B2D14C B2D14C;
struct B2D14C {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    u32 f138;
};
""",
    """static inline void sp_dtor(Sp2D14C *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R2D14C *)NULL;
        p->ptr = (Del2D14C *)NULL;
    }
}

void fn_8_2D14C(void *arg0, B2D14C *self)
{
    O2D14C *o;
    Sp2D14C tmp;
    u32 q;
    u32 out;
    o = (O2D14C *)fn_8_4AB4(8);
    if (o != NULL) {
        o->vt = (u32)&lbl_8_data_1334;
        o->vt = (u32)&lbl_8_data_128C;
        o->f4 = 0;
        o->vt = (u32)&lbl_8_data_183C;
    }
    fn_8_7634(&tmp, o);
    q = (u32)((u8 *)self + 0x04);
    fn_8_4131C(&out, self, &q, (void *)&tmp);
    sp_dtor(&tmp);
}
""")

add("fn_8_256D8", """extern void *fn_8_4AB4(s32 n);
extern void fn_8_7634(void *tmp, void *o);
extern void fn_8_4131C(void *out, void *a, void *b, void *c);
extern u32 lbl_8_data_1334;
extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_1BD8;""",
    """
class Del256D8 {
public:
    virtual ~Del256D8();
};

typedef struct R256D8 R256D8;
struct R256D8 { s32 cnt; };

typedef struct Sp256D8 Sp256D8;
struct Sp256D8 { Del256D8 *ptr; R256D8 *ref; };

typedef struct O256D8 O256D8;
struct O256D8 { u32 vt; u32 f4; };

typedef struct B256D8 B256D8;
struct B256D8 {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    u32 f138;
};
""",
    """static inline void sp_dtor(Sp256D8 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R256D8 *)NULL;
        p->ptr = (Del256D8 *)NULL;
    }
}

void fn_8_256D8(B256D8 *arg0)
{
    O256D8 *o;
    Sp256D8 tmp;
    u32 q;
    u32 out;
    o = (O256D8 *)fn_8_4AB4(8);
    if (o != NULL) {
        o->vt = (u32)&lbl_8_data_1334;
        o->vt = (u32)&lbl_8_data_128C;
        o->f4 = 0;
        o->vt = (u32)&lbl_8_data_1BD8;
    }
    fn_8_7634(&tmp, o);
    q = (u32)((u8 *)arg0 + 0x138);
    fn_8_4131C(&out, (void *)&arg0->m134, &q, (void *)&tmp);
    sp_dtor(&tmp);
}
""")

def main():
    out = sys.argv[1] if len(sys.argv) > 1 else "/var/tmp/w_hosts/cand2"
    want = sys.argv[2:] or list(ROWS)
    for unit in want:
        externs, prelude, body = ROWS[unit]
        print(write_cpp(out, unit, BASE_EXTERNS + externs,
                        with_free(body), prelude))
    print(f"{len(want)} host sources in {out}")


if __name__ == "__main__":
    main()
