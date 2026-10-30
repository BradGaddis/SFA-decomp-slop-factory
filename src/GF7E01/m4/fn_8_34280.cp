#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1900[];
extern "C" const f32 lbl_8_rodata_27C;
extern "C" const f32 lbl_8_rodata_280;

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);
extern "C" f64 fn_801FF5C8(f32);
extern "C" f64 fn_801FFB30(f32);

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
    u8 pad[0x58];
    f32 f58;
    f32 f5c;
    f32 f60;
    f32 f64;
    u8 pad2[0x28];
    f32 f90;
};

struct Res {
    void *vt;
    u32 f4;
    f64 d;
};

extern "C" void fn_8_34280(void *dst, Src *a2, s32 flag) {
    Obj *o = (Obj *)a2->f2c->v08();
    if (flag == 0) {
        Res *p = (Res *)fn_8_4AB4(0x10);
        if (p != 0) {
            f32 q = o->f90;
            p->vt = lbl_8_data_1334;
            p->vt = lbl_8_data_128C;
            p->f4 = 0;
            p->vt = lbl_8_data_1900;
            p->d = q;
        }
        fn_8_7634(dst, p);
    } else {
        f32 v = (f32)a2->f34->f0->v23();
        o->f90 = v;
        f32 t = (lbl_8_rodata_27C * v) / lbl_8_rodata_280;
        f32 s = (f32)fn_801FF5C8(t);
        f32 c = (f32)fn_801FFB30(t);
        o->f58 = s;
        o->f5c = -c;
        o->f60 = c;
        o->f64 = s;
        fn_8_7634(dst, 0);
    }
}
