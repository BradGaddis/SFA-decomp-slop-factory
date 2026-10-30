#include "types.h"

typedef void (*Cb)(u32, u32);

extern u32 lbl_803657A0[];

void fn_801ADC44(u32 a, u32 b, u32 c)
{
    u32 n = lbl_803657A0[4];
    Cb cb = (Cb) lbl_803657A0[2];
    u32 arg = lbl_803657A0[3];

    lbl_803657A0[4] = n + 1;
    if (cb != 0) {
        cb(arg, c);
    }
}
