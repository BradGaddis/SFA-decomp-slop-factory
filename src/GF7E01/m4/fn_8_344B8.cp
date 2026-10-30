#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_19C4[];

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);

class Obj;

class Inner {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual Obj *v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual u8 v21();
};

struct Wrap {
    Inner *f0;
};

struct Src {
    u8 pad[0x2C];
    Inner *f2c;
    u8 pad2[4];
    Wrap *f34;
};

struct Obj {
    u8 pad[0x9B];
    u8 b9B;
};

struct Res {
    void *vt;
    u32 f4;
    u8 f8;
};

extern "C" void fn_8_344B8(void *dst, Src *a2, s32 flag) {
    Obj *o = a2->f2c->v08();
    if (flag == 0) {
        Res *p = (Res *)fn_8_4AB4(0xC);
        if (p != 0) {
            u8 v = o->b9B;
            p->vt = lbl_8_data_1334;
            p->vt = lbl_8_data_128C;
            p->f4 = 0;
            p->vt = lbl_8_data_19C4;
            p->f8 = v;
        }
        fn_8_7634(dst, p);
    } else {
        o->b9B = a2->f34->f0->v21();
        fn_8_7634(dst, 0);
    }
}
