#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1900[];

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);

class VObj;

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
    virtual void* v08();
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
    virtual void v21();
    virtual void v22();
    virtual f64 v23();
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
    u8 pad[0x50];
    f32 f50;
    f32 f54;
    f32 f58;
    u8 pad2[8];
    f32 f64;
    f32 f68;
    f32 f6c;
};

struct Res {
    void *vt;
    u32 f4;
    f64 d;
};

extern "C" void fn_8_34860(void *dst, Src *a2, s32 flag) {
    Obj *o = (Obj *)a2->f2c->v08();
    f32 a = o->f68 + o->f50;
    f32 b = o->f6c + o->f54;
    if (flag == 0) {
        Res *p = (Res *)fn_8_4AB4(0x10);
        if (p != 0) {
            p->vt = lbl_8_data_1334;
            p->vt = lbl_8_data_128C;
            p->f4 = 0;
            p->vt = lbl_8_data_1900;
            p->d = b;
        }
        fn_8_7634(dst, p);
    } else {
        f32 t = (f32)a2->f34->f0->v23();
        o->f50 = a - o->f68;
        o->f54 = t - o->f6c;
        fn_8_7634(dst, 0);
    }
}
