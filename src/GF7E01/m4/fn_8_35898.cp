#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1900[];
extern "C" u32 lbl_8_data_1E2C[];
extern "C" const f64 lbl_8_rodata_630;

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);
extern "C" s32 fn_801F6038(void *);

class VObj;

class Inner {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual s32 v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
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
    virtual void* v22();
    virtual f64 v23();
};

struct Wrap {
    Inner *f0;
};

struct Src {
    u8 pad[0x34];
    Wrap *f34;
};

struct ResD {
    void *vt;
    u32 f4;
    f64 d;
};

struct ResI {
    void *vt;
    u32 f4;
    s32 f8;
};

extern "C" void fn_8_35898(void *dst, Src *a2) {
    if (a2->f34->f0->v05() == 6) {
        f64 x = a2->f34->f0->v23();
        if (x < lbl_8_rodata_630) {
            ResD *p = (ResD *)fn_8_4AB4(0x10);
            if (p != 0) {
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_1900;
                p->d = -x;
            }
            fn_8_7634(dst, p);
        } else {
            ResD *p = (ResD *)fn_8_4AB4(0x10);
            if (p != 0) {
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_1900;
                p->d = x;
            }
            fn_8_7634(dst, p);
        }
    } else {
        ResI *p = (ResI *)fn_8_4AB4(0xC);
        if (p != 0) {
            s32 v = fn_801F6038(a2->f34->f0->v22());
            p->vt = lbl_8_data_1334;
            p->vt = lbl_8_data_128C;
            p->f4 = 0;
            p->vt = lbl_8_data_1E2C;
            p->f8 = v;
        }
        fn_8_7634(dst, p);
    }
}
