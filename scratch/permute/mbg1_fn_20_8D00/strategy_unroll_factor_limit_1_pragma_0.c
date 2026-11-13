#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 lbl_20_bss_18[];

extern void fn_20_89A0(void);
extern void fn_20_8C40(void);
extern s32 fn_20_6B00(void);
extern s32 fn_20_71E0(void);
extern s32 fn_20_8340(void);
extern s32 fn_20_79C0(void);
extern s32 fn_20_7EA0(void);

s32 fn_20_8D00(s32 n, s16 *out) {
    u8 *p = lbl_20_bss_18;
    u8 *q;
    s32 i;
    s32 v;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 t;

    fn_20_89A0();
    for (i = 0; i < n; i++) {
        fn_20_8C40();
        a = fn_20_6B00();
        b = fn_20_71E0();
        c = fn_20_8340();
        d = fn_20_79C0();
        e = fn_20_7EA0();
        v = (s16) e + ((s16) a + (s16) b - (s16) c - (s16) d);
        if ((v >= 0x7FFF) != 0) {
            v = 0x7FFF;
        } else if ((v <= -0x7FFF) != 0) {
            v = -0x7FFF;
        }
        t = v - *(s32 *) (p + 0x44A4);
        t = t / 2;
        t = *(s32 *) (p + 0x44A4) + t;
        *(s32 *) (p + 0x44A4) = t;
        out[i] = (s16) t;
        *(u32 *) (p + 0x364) = 0;
        *(u32 *) (p + 0x368) = 0;
    }
    q = p + 0x358;
    *(u8 *) (p + 0x358) = 0;
    *(u8 *) (q + 1) = 0;
    *(u8 *) (q + 2) = 0;
    *(u8 *) (q + 3) = 0;
    *(u8 *) (q + 4) = 0;
    *(u8 *) (q + 5) = 0;
    *(u8 *) (q + 6) = 0;
    *(u8 *) (q + 7) = 0;
    *(u8 *) (q + 8) = 0;
    return 0;
}
