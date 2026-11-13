#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern s32 lbl_803862B4;

u32 fn_800CA340(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0) {
    u32 sp14;
    u32 *sp10;                                      /* compiler-managed */
    u32 spC;
    u32 *sp8;
    s32 *temp_r24;
    s32 var_r0_3;
    u16 var_r25;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r26;
    u8 var_r3;
    u8 var_r4;

    sp10 = NULL;
    sp14 = -1U;
    if (&sp10 != NULL) {
        sp10 = NULL;
        sp14 = -1U;
    }
    temp_r24 = lbl_80386178;
    if (temp_r24 != NULL) {
        if (arg6 != 0) {
            var_r25 = *((u8 *)&lbl_802D3FE0 + (arg2 * 2));
        } else {
            var_r25 = (u16) arg2;
        }
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r24, -1, 0x400);
        temp_r3 = temp_ret;
        var_r26 = temp_r3;
        if (var_r26 == 0) {
            var_r26 = 0;
        } else {
            fn_800D664C(temp_r3, lbl_803862B4 + (var_r25 * 4), (u32) (temp_r24 + 0x58), (u32) (temp_r24 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret)));
            if ((u8) M2C_FIELD(var_r26, u8 *, 0x1D6) == 0) {
                if (var_r26 != 0) {
                    fn_800D65BC(var_r26);
                }
                var_r26 = 0;
            }
        }
        if (var_r26 != 0) {
            if (&sp10 != NULL) {
                sp10 = (unsigned int *) (var_r26);
                if (var_r26 != 0) {
                    var_r0 = M2C_FIELD(var_r26, u32 *, 0);
                } else {
                    var_r0 = -1U;
                }
                sp14 = var_r0;
            }
            fn_800D56C4(var_r26);
            if (arg1 != 0) {
                var_r0_2 = arg1;
            } else {
                var_r0_2 = (u32) lbl_80386178;
            }
            M2C_FIELD(var_r26, u32 *, 0x1AC) = var_r0_2;
            temp_r3_2 = M2C_FIELD(var_r26, u32 *, 0x1AC);
            if (temp_r3_2 != 0) {
                var_r0_3 = M2C_FIELD(temp_r3_2, M2C_UNK *, 0);
            } else {
                var_r0_3 = -1;
            }
            M2C_FIELD(var_r26, s32 *, 0x1B0) = var_r0_3;
            fn_800D637C((void *) var_r26, (void *) arg3);
            fn_800D631C((void *) var_r26, (s32) arg4, (s32) arg5);
            fn_800D624C((void *) var_r26, ((s32)0));
            if ((u32) lbl_8038617C != 0U) {
                M2C_FIELD(var_r26, u8 *, 0x46) = (u8) (M2C_FIELD(var_r26, u8 *, 0x46) | 1);
            }
            if ((u32) lbl_80386180 != 0U) {
                fn_800D5B34((void *) var_r26, 0);
            }
            fn_800D59A0((void *) var_r26, 1, ((s32)0), ((s32)0));
            M2C_FIELD(var_r26, u16 *, 0x44) = (u16) (M2C_FIELD(var_r26, u16 *, 0x44) | 0x100);
        }
    }
    var_r3 = 0;
    sp8 = (u32 *) sp10;
    *((s32 *) &spC) = sp14;
    if (sp10 != 0) {
        if ((u32) *sp10 == sp14) {
            var_r3 = 1;
        }
    }
    if (var_r3 != 0) {
        var_r4 = 0;
        if (sp8 != NULL) {
            if ((u32) *sp8 == spC) {
                var_r4 = 1;
            }
        }
        if (var_r4 != 0) {
            var_r3 = (u8) sp8;
        } else {
            var_r3 = 0;
        }
        M2C_FIELD(var_r3, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3, u16 *, 0x44) | 0x38);
    }
    if (arg0 != 0) {
        var_r3 = (u8) sp10;
        M2C_FIELD(arg0, s32 *, 0) = (s32) var_r3;
        M2C_FIELD(arg0, u32 *, 4) = sp14;
    }
    return (u32) var_r3;
}
