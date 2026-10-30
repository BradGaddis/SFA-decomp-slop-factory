#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1900[];

extern "C" void *fn_8_4AB4(u32);
extern "C" double fn_801FF5C8(void);
extern "C" void fn_8_7634(void *, void *);

class Base {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
};

struct Src {
    u8 pad[0x34];
    Base **unk34;
};

struct Res {
    void *vt;    /* 0x0 */
    u32 f4;      /* 0x4 */
    f64 d;       /* 0x8 */
};

extern "C" void fn_8_35D88(void *dst, Src *s) {
    Res *p = (Res *)fn_8_4AB4(0x10);
    if (p != 0) {
        (*s->unk34)->v23();
        double f = fn_801FF5C8();
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_1900;
        p->d = f;
    }
    fn_8_7634(dst, p);
}
