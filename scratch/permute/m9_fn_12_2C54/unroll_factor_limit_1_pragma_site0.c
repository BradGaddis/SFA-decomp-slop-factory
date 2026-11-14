#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D1C4(void);
extern void fn_8015D2A4(s32);
extern void fn_8015D484(s32);
extern void fn_8015D660(s32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_801621B0(s32, f32);

extern f32 lbl_12_rodata_234;
extern f32 lbl_12_rodata_2A0;
extern f32 lbl_12_rodata_2A4;
extern f32 lbl_12_rodata_2A8;
extern f32 lbl_12_rodata_2AC;
extern f32 lbl_12_rodata_2B0;
extern f32 lbl_12_rodata_2B4;
extern f32 lbl_12_rodata_2B8;

void fn_12_2C54(u8 *arg0)
{
    s8 stk[2];
    s8 *sp;
    s8 *tp;
    s32 j;
    u8 *base;
    s32 i;
    u32 *p;
    f32 f;
    s32 k;
s8 zero = 0;
     s8 neg = -1;

    if ((s8) arg0[0x1F0] != 1 && (s8) arg0[0x1F0] != 9) {
        return;
    }
    stk[0] = neg;
    tp = stk;
    p = *(u32 **) (arg0 + 0x234);
    if (p != 0 && *p == *(u32 *) (arg0 + 0x238)) {
        stk[0] = zero;
    }
    stk[1] = neg;
    p = *(u32 **) (arg0 + 0x23C);
    if (p != 0 && *p == *(u32 *) (arg0 + 0x240)) {
        stk[1] = zero;
    }
    i = *(s8 *) (arg0 + 0x3A4);
    for (j = 0; j < 0x10; j++) {
        fn_8015D1C4();
        fn_8015D840(*(f32 *) (arg0 + i * 12 + 0x244), *(f32 *) (arg0 + i * 12 + 0x248),
                    *(f32 *) (arg0 + i * 12 + 0x24C));
        base = arg0 + i * 6;
        if (*(s16 *) (base + 0x308) != 0) {
            fn_8015D660(*(s16 *) (base + 0x308));
        }
        if (*(s16 *) (base + 0x304) != 0) {
            fn_8015D2A4(*(s16 *) (base + 0x304));
        }
        if (*(s16 *) (base + 0x306) != 0) {
            fn_8015D484(*(s16 *) (base + 0x306));
        }
        f = *(f32 *) (arg0 + i * 4 + 0x364);
        if (++i >= 0x10) {
            i = 0;
        }
        fn_801621B0(0x16B5, f);
        for (k = 0, sp = tp; k < 2; k++, sp++) {
            if (*sp < 0) {
                continue;
            }
            fn_8015CD34();
            if (k & 1) {
                fn_8015D660(0x8000);
            }
            fn_8015D840(lbl_12_rodata_2A0, lbl_12_rodata_2A4, lbl_12_rodata_2A8);
            fn_801621B0(0x16B9, f);
            fn_8015D840(lbl_12_rodata_2AC, lbl_12_rodata_2B0, lbl_12_rodata_2B4);
            fn_801621B0(0x16B7, f);
            fn_8015D840(lbl_12_rodata_234, lbl_12_rodata_2B8, lbl_12_rodata_234);
            fn_801621B0(0x16B6, f);
            fn_8015CD98();
        }
    }
}
