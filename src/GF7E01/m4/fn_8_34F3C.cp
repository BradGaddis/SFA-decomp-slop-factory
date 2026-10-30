#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1E2C[];

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);

struct Res {
    void *vt;    /* 0x0 */
    u32 f4;      /* 0x4 */
    u32 f8;      /* 0x8 */
};

extern "C" void fn_8_34F3C(void *dst) {
    Res *p = (Res *)fn_8_4AB4(0xC);
    if (p != 0) {
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_1E2C;
        p->f8 = 0x28;
    }
    fn_8_7634(dst, p);
}
