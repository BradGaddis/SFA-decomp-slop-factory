#include "types.h"

typedef struct S_auto_fn_800CA340_text_0 {
    s32 f_000;
    s32 f_004;
    u8 pad_008[0x3C];
    u16 f_044;
} S_auto_fn_800CA340_text_0;
typedef struct S_auto_fn_800CA340_text_2 {
    s32 f_000;
} S_auto_fn_800CA340_text_2;
extern s32 fn_8003D1D4();
extern void fn_800D56C4();
extern void fn_800D59A0();
extern void fn_800D5B34();
extern void fn_800D624C();
extern void fn_800D631C();
extern void fn_800D637C();
extern void fn_800D65BC();
extern void fn_800D664C();
extern const f32 lbl_8038938C;
extern const f32 lbl_80389390;
extern s32 lbl_80386178;
extern s32 lbl_8038617C;
extern s32 lbl_80386180;
extern s32 lbl_803862B4;
extern u8 lbl_802B2900[];
extern u8 lbl_802D3FE0[];

s32 fn_800CA340(S_auto_fn_800CA340_text_0 *arg0, s32 arg1, S_auto_fn_800CA340_text_2 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    u32 sp14;
    u8 *sp10;                                       /* compiler-managed */
    u32 spC;
    u8 *sp8;
    s32 temp_r24;
    s32 temp_r3;
    u8 *temp_r3_2;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r26;
    u16 var_r25;
    u32 var_r0;
    u8 var_r3;
    u8 var_r4;

    sp10 = NULL;
    sp14 = -1U;
    if (&sp10 != NULL) {
        sp10 = NULL;
        sp14 = -1U;
    }
    temp_r24 = lbl_80386178;
    if ((u32) temp_r24 != 0U) {
        if ((u32) arg6 != 0U) {
            var_r25 = *(lbl_802D3FE0 + ((s32) arg2 * 2));
        } else {
            var_r25 = (u16) arg2;
        }
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_8003D1D4((u32) lbl_802B2900, (u32) temp_r24, -1, 0x400);
        var_r26 = temp_r3;
        if (var_r26 == 0) {
            var_r26 = 0;
        } else {
            fn_800D664C(temp_r3, lbl_803862B4 + (var_r25 * 4), temp_r24 + 0x58, temp_r24 + 0x38, 1);
            if ((u8) M2C_FIELD(var_r26, u8 *, 0x1D6) == 0) {
                if ((u32) var_r26 != 0U) {
                    fn_800D65BC(var_r26);
                }
                var_r26 = 0;
            }
        }
        if ((u32) var_r26 != 0U) {
            if (&sp10 != NULL) {
                sp10 = (unsigned char *)(var_r26);
                if ((u32) var_r26 != 0U) {
                    var_r0 = M2C_FIELD(var_r26, u32 *, 0);
                } else {
                    var_r0 = -1U;
                }
                sp14 = var_r0;
            }
            fn_800D56C4(var_r26);
            if ((u32) arg1 != 0U) {
                var_r0_2 = arg1;
            } else {
                var_r0_2 = lbl_80386178;
            }
            M2C_FIELD(var_r26, s32 *, 0x1AC) = var_r0_2;
            temp_r3_2 = (unsigned char *)(M2C_FIELD(var_r26, s32 *, 0x1AC));
            if ((u32) temp_r3_2 != 0U) {
                var_r0_3 = *temp_r3_2;
            } else {
                var_r0_3 = -1;
            }
            M2C_FIELD(var_r26, s32 *, 0x1B0) = var_r0_3;
            fn_800D637C((u8 *) var_r26, (void *) arg3);
            fn_800D631C((u8 *) var_r26, (u32) arg4, (u32) arg5);
            fn_800D624C((void *) var_r26, farg0);
            if ((u32) lbl_8038617C != 0U) {
                M2C_FIELD(var_r26, u8 *, 0x46) = (u8) (M2C_FIELD(var_r26, u8 *, 0x46) | 1);
            }
            if ((u32) lbl_80386180 != 0U) {
                fn_800D5B34((void *) var_r26, 0U);
            }
            fn_800D59A0((void *) var_r26, 1, lbl_8038938C, lbl_80389390);
            M2C_FIELD(var_r26, u16 *, 0x44) = (u16) (M2C_FIELD(var_r26, u16 *, 0x44) | 0x100);
        }
    }
    var_r3 = 0;
    sp8 = (u8 *) sp10;
    spC = sp14;
    if (((u32) sp10 != 0U) && ((u32) *sp10 == sp14)) {
        var_r3 = 1;
    }
    if (var_r3 != 0) {
        var_r4 = 0;
        if ((sp8 != NULL) && ((u32) *sp8 == spC)) {
            var_r4 = 1;
        }
        if (var_r4 != 0) {
            var_r3 = (u8) sp8;
        } else {
            var_r3 = 0;
        }
        M2C_FIELD(var_r3, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3, u16 *, 0x44) | 0x38);
    }
    if (arg0 != NULL) {
        var_r3 = (u8) sp10;
        arg0->f_000 = (s32) var_r3;
        arg0->f_004 = (s32) sp14;
    }
    return (s32) var_r3;
}
