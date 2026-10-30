#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_19C4[];

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);
extern "C" u8 fn_8_2A84(void *, s8);

class Inner {
public:
    virtual s32 v00();
    virtual s32 v01();
    virtual s32 v02();
    virtual s32 v03();
    virtual s32 v04();
    virtual s32 v05();
    virtual s32 v06();
    virtual s32 v07();
    virtual s32 v08();
    virtual s32 v09();
    virtual s32 v10();
    virtual s32 v11();
    virtual s32 v12();
    virtual s32 v13();
    virtual s32 v14();
    virtual s32 v15();
    virtual s32 v16();
    virtual s32 v17();
    virtual s32 v18();
    virtual s32 v19();
    virtual s32 v20();
    virtual s32 v21();
    virtual s32 v22();
};

struct Wrap {
    Inner *f0;
};

struct Src {
    u8 pad[0x34];
    Wrap *f34;
    void *f38;
};

struct Res {
    void *vt;
    u32 f4;
    u8 f8;
};

extern "C" void fn_8_35208(void *dst, Src *s) {
    Res *p = (Res *)fn_8_4AB4(0xC);
    if (p != 0) {
        u8 v = fn_8_2A84(s->f38, s->f34->f0->v22());
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_19C4;
        p->f8 = v;
    }
    fn_8_7634(dst, p);
}
