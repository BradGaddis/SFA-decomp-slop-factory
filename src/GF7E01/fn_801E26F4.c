#include "types.h"

__declspec(section ".data") extern u8 lbl_8021B150[];

extern s32 fn_801D7034(void *);
extern void fn_801E0538(u8 *, ...);
extern s32 fn_801CEA70(void *, void *, void *);
extern void fn_801E3E14(s32);
extern s32 fn_801E3EE8(void);
extern void fn_801D5984(void *, u32, s32, u32);
extern void fn_801E3C5C(void);

s32 fn_801E26F4(u8 *arg0) {
    u8 *m;
    s32 n;
    u32 step;
    u32 lim;
    u32 base;
    u32 a;

    m = lbl_8021B150;
    a = *(u32 *) (arg0 + 0x40);
    if (fn_801D7034((void *) a) != 0) {
        fn_801E0538(m + 0x378);
        return -1;
    }
    if (fn_801CEA70((void *) a, (void *) fn_801E3C5C, arg0) != 0) {
        fn_801E3E14(-0x12F);
        fn_801E0538(m + 0x3AC);
        return -1;
    }
    {
        u8 *r4 = *(u8 **) (arg0 + 0x17C);

        if (r4 == NULL) {
            fn_801E0538(m + 0x268);
        } else {
            n = *(s32 *) (arg0 + 0x1C);
            step = *(u32 *) (r4 + 8);
            lim = *(u32 *) (r4 + 4);
            base = *(u32 *) (r4 + 0);

            if ((s32) lim < (n + 3) * (s32) step) {
                fn_801E0538(m + 0x2A0);
            } else if (fn_801E3EE8() == 1) {
                fn_801D5984((void *) *(u32 *) (arg0 + 0x40), base, n + 3, step);
            }
        }
    }
    return 0;
}
