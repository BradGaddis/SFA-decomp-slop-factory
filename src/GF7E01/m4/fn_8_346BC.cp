#include "types.h"

extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1900[];

extern "C" void *fn_8_4AB4(u32);
extern "C" void fn_8_7634(void *, void *);

struct Inner {
    u8 pad[0x108];
    f32 f108;
};

struct Src {
    u8 pad[0x38];
    Inner *unk38;
};

struct Res {
    void *vt;    /* 0x0 */
    u32 f4;      /* 0x4 */
    f64 d;       /* 0x8 */
};

extern "C" void fn_8_346BC(void *dst, Src *s) {
    f64 v = s->unk38->f108;
    Res *p = (Res *)fn_8_4AB4(0x10);
    if (p != 0) {
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_1900;
        p->d = v;
    }
    fn_8_7634(dst, p);
}
