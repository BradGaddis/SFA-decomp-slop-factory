#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1E2C[];

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);

struct Inner {
    u8 pad[0x130];
    u8 f130;
};

struct Src {
    u8 pad[0x38];
    Inner *unk38;
};

struct Res {
    void *vt;
    u32 f4;
    u32 f8;
};

extern "C" void fn_8_35180(void *dst, Src *s) {
    Res *p = (Res *)fn_8_4AB4(0xC);
    if (p != 0) {
        s8 c = s->unk38->f130;
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_1E2C;
        p->f8 = c;
    }
    fn_8_7634(dst, p);
}
