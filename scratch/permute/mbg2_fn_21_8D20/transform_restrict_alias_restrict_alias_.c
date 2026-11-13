#include "types.h"

extern u8 lbl_21_bss_18[];

extern void fn_21_89C0(void);
extern void fn_21_8C60(void);
extern s32 fn_21_6B20(void);
extern s32 fn_21_7200(void);
extern s32 fn_21_8360(void);
extern s32 fn_21_79E0(void);
extern s32 fn_21_7EC0(void);

s32 fn_21_8D20(s32 n, s16 * __restrict out) {
    s16 *self = out;
    u8 *p = lbl_21_bss_18;
    u8 *q;
    s32 i;
    s32 v;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 t;

    fn_21_89C0();
    for (i = 0; i < n; i++) {
        fn_21_8C60();
        a = fn_21_6B20();
        b = fn_21_7200();
        c = fn_21_8360();
        d = fn_21_79E0();
        e = fn_21_7EC0();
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
        self[i] = (s16) t;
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
