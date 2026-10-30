#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1E2C[];

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);

struct Elem { u32 a, b; };

struct Obj {
    u8 pad[0x28];
    Elem *f28;
    Elem *f2c;
};

class Inner {
public:
    virtual Obj * v00();
    virtual Obj * v01();
    virtual Obj * v02();
    virtual Obj * v03();
    virtual Obj * v04();
    virtual Obj * v05();
    virtual Obj * v06();
    virtual Obj * v07();
    virtual Obj * v08();
};

struct Src {
    u8 pad[0x2C];
    Inner *f2c;
};

struct Res {
    void *vt;
    u32 f4;
    u32 f8;
};

extern "C" void fn_8_34414(void *dst, Src *s) {
    Obj *o = s->f2c->v08();
    Res *p = (Res *)fn_8_4AB4(0xC);
    if (p != 0) {
        s32 n = o->f2c - o->f28;
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_1E2C;
        p->f8 = n;
    }
    fn_8_7634(dst, p);
}
