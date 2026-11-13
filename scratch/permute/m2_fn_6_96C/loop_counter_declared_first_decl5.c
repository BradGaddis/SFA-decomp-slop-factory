#include "types.h"

extern void fn_8001A598(s32, void *);
extern u32 fn_8009F818(u32, s32);
extern u32 fn_8009F84C(u32);
extern void fn_8017AF20(u32, u32, u32, u32);
extern void *fn_8015FFD4(u32);
extern u8 *lbl_6_bss_260;

s32 fn_6_96C(s32 arg0) {
    u8 sp[0x3C];
    s32 ret = 0;
    s32 i;
    s32 off;
    s32 k;
    s32 m;
    u8 *base;
    u8 *row;
    u8 *p;
    u32 h0;
    u32 h1;
    u32 n2;
    u32 n1;
    u32 h2;

    fn_8001A598(arg0, sp);
    if (*(s16 *) (sp + 0x38) == 3) {
        if (arg0 == 1) {
            goto done;
        }
        if (arg0 >= 1) {
            goto done;
        }
        if (arg0 >= 0) {
            base = lbl_6_bss_260;
            i = off = 0;
            *(u32 *) (base + 0x12C) = 0x10010000;
            row = base + 0x1D8;
            *(u32 *) (base + 0x130) = 0x10020000;
            do {
                fn_8009F818(*(u32 *) (base + 0x48), i);
                if (i == 0) {
                    fn_8017AF20(fn_8009F818(*(u32 *) (base + 0x48), 0), 0, 0, 0xFA);
                } else {
                    h0 = fn_8009F818(*(u32 *) (base + 0x48), i);
                    h1 = fn_8009F818(h0, 0);
                    h2 = fn_8009F818(h0, 1);
                    n1 = fn_8009F84C(h1);
                    n2 = fn_8009F84C(h2);
                    p = row + off;
                    *(u32 *) (p + 8) = (u32) fn_8015FFD4(n1 * 4);
                    k = m = 0;
                    while (k < n1) {
                        *(u32 *) (*(u8 **) (p + 8) + m) = *(u32 *) (base + 0x12C);
                        fn_8017AF20(fn_8009F818(h1, k), *(u32 *) (base + 0x12C), 1, 0xFA);
                        m += 4;
                        k++;
                        (*(u32 *) (base + 0x12C))++;
                    }
                    m = 0;
                    while (m < n2) {
                        fn_8017AF20(fn_8009F818(h2, m), *(u32 *) (base + 0x130), 1, 0xFA);
                        m++;
                        (*(u32 *) (base + 0x130))++;
                    }
                }
                i++;
                off += 0x14;
            } while (i < 10);
        }
    } else {
        ret = -1;
    }
done:
    return ret;
}
