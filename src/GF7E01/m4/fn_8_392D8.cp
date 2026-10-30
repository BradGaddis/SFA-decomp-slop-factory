#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_183C[];

extern "C" void *fn_8_4AB4(u32);

struct Res {
    void *vt;
    u32 f4;
    u32 f8;
};

extern "C" void *fn_8_392D8(void) {
    Res *p = (Res *)fn_8_4AB4(0x8);
    if (p != 0) {
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_183C;
            }
    return p;
}
