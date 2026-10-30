#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1900[];

extern "C" void *fn_8_4AB4(u32);

struct Args {
    u8 pad[0x8];
    f64 f8;
};

struct Res {
    void *vt;
    u32 f4;
    f64 d;
};

extern "C" void *fn_8_37DF0(void *a) {
    Args *s = (Args *)a;
    Res *p = (Res *)fn_8_4AB4(0x10);
    if (p != 0) {
        f64 v = s->f8;
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_1900;
        p->d = v;
    }
    return p;
}
