#include "types.h"

extern u8 lbl_80365EC8[];
extern f64 lbl_80219F68;
extern f64 lbl_80219F70;
extern f64 lbl_80219F78;
extern f64 lbl_80219F80;
extern s32 fn_801B028C(void);
extern f64 fn_801FF5C8(f64);

typedef union {
    u32 w[6];
    f64 d;
} Conv;

void fn_801B018C(void) {
    f64 c0 = lbl_80219F68;
    f64 c1 = lbl_80219F70;
    f64 c2 = lbl_80219F80;
    f64 *p = (f64 *)lbl_80365EC8;
    f64 *q = (f64 *)(lbl_80365EC8 + 0x200);
    s32 i;
    s32 j;
    Conv cv;
    u32 b0;

    *(s32 *)(lbl_80365EC8 + 0x400) = fn_801B028C();

    for (i = 0; i < 8; i++) {
        f64 amp;
        f64 basev;
        f64 *pp = p;
        f64 *qq = q;

        amp = (i == 0) ? lbl_80219F78 : lbl_80219F68;
        cv.w[4] = 0x43300000;
        cv.w[1] = (u32)i ^ 0x80000000;
        basev = c2 * (cv.d - c1);
        for (j = 0; j < 8; j++) {
            f64 v;
            cv.w[0] = 0x43300000;
            cv.w[1] = (u32)j ^ 0x80000000;
            v = amp * fn_801FF5C8(basev * (c0 + (cv.d - c1)));
            *pp++ = v;
            *qq = v;
            qq += 8;
        }
        p += 8;
        q += 1;
    }
}
