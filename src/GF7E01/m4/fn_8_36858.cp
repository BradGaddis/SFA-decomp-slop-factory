#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1900[];
extern "C" const f64 lbl_8_rodata_A18;

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);

struct Res {
    void *vt;
    u32 f4;
    f64 d;
};

extern "C" void fn_8_36858(void *dst) {
    Res *p = (Res *)fn_8_4AB4(0x10);
    if (p != 0) {
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_1900;
        p->d = lbl_8_rodata_A18;
    }
    fn_8_7634(dst, p);
}
