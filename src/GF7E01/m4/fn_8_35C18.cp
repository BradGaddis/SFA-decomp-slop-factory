#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1900[];

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);
extern "C" f64 fn_801FFCC0(f32, f32);

class Inner {
public:
    virtual f32 v00();
    virtual f32 v01();
    virtual f32 v02();
    virtual f32 v03();
    virtual f32 v04();
    virtual f32 v05();
    virtual f32 v06();
    virtual f32 v07();
    virtual f32 v08();
    virtual f32 v09();
    virtual f32 v10();
    virtual f32 v11();
    virtual f32 v12();
    virtual f32 v13();
    virtual f32 v14();
    virtual f32 v15();
    virtual f32 v16();
    virtual f32 v17();
    virtual f32 v18();
    virtual f32 v19();
    virtual f32 v20();
    virtual f32 v21();
    virtual f32 v22();
    virtual f32 v23();
};

struct Wrap {
    Inner *f0;
    u8 pad[4];
    Inner *f8;
};

struct Src {
    u8 pad[0x34];
    Wrap *f34;
};

struct Res {
    void *vt;
    u32 f4;
    f64 d;
};

extern "C" void fn_8_35C18(void *dst, Src *s) {
    Res *p = (Res *)fn_8_4AB4(0x10);
    if (p != 0) {
        Wrap *w = s->f34;
        Inner *a = w->f0;
        Inner *b = w->f8;
        f64 v = fn_801FFCC0(a->v23(), b->v23());
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_1900;
        p->d = v;
    }
    fn_8_7634(dst, p);
}
