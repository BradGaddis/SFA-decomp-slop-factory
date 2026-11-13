#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213AC4;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern s32 lbl_803862B4;

void fn_800CC16C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    M2C_UNK sp20;
    s16 phi_r4_2;
    u32 temp_r3;
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    s16 temp_r4;
    s32 *temp_r27;
    s32 *temp_r3_2;
    u16 temp_r29;
    u32 *sp18;
    u32 temp_ret;
    u32 phi_r4;
    u32 sp1C;
    u32 *phi_r28;
    u32 phi_r0;
    s32 phi_r0_2;
    u8 phi_r3;
    u8 phi_r4_3;
    u32 *phi_r3_2;
    u8 phi_r3_3;
    u8 phi_r4_4;
    u32 *phi_r3_4;
    s16 phi_r0_3;

    phi_r4 = arg1;
    if (((s32) arg1 < 0) || ((s32) arg1 >= 0x14)) {
        phi_r4 = 0U;
    }
    M2C_STRUCT_COPY((s32) &sp1C + 4, (s32) (&lbl_80213AC4 - 4) + 4, 0xA0);
    temp_r4 = M2C_FIELD((&sp20 + ((arg3 * 0x50) + (phi_r4 * 4))), s16 *, 0);
    phi_r4_2 = temp_r4;
    if (temp_r4 != 0x1E6) {

    } else {
        phi_r0_3 = 0x1E6;
        if (arg2 != 0) {
            phi_r0_3 = 0x1E7;
        }
        phi_r4_2 = phi_r0_3;
    }
    sp18 = NULL;
    sp1C = -1U;
    if (&sp18 != NULL) {
        sp18 = NULL;
        sp1C = -1U;
    }
    temp_r27 = lbl_80386178;
    if (temp_r27 != NULL) {
        temp_r29 = *((u8 *)&lbl_802D3FE0 + (phi_r4_2 * 2));
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r27, -1, 0x400);
        temp_r3 = temp_ret;
        phi_r28 = (u32 *) temp_r3;
        if (temp_r3 == 0) {
            phi_r28 = NULL;
        } else {
            fn_800D664C(temp_r3, lbl_803862B4 + (temp_r29 * 4), temp_r27 + 0x58, temp_r27 + 0x38, 1U, (*( f32 *)(void *)&(temp_ret)));
            if ((u8) M2C_FIELD(temp_r3, u8 *, 0x1D6) == 0) {
                if (temp_r3 != 0) {
                    fn_800D65BC(temp_r3);
                }
                phi_r28 = NULL;
            }
        }
        if (phi_r28 != NULL) {
            if (&sp18 != NULL) {
                sp18 = phi_r28;
                if (phi_r28 != NULL) {
                    phi_r0 = M2C_FIELD(phi_r28, u32 *, 0);
                } else {
                    phi_r0 = -1U;
                }
                sp1C = phi_r0;
            }
            fn_800D56C4((u32) phi_r28);
            M2C_FIELD(phi_r28, s32 **, 0x1AC) = (s32 *) lbl_80386178;
            temp_r3_2 = M2C_FIELD(phi_r28, s32 **, 0x1AC);
            if (temp_r3_2 != NULL) {
                phi_r0_2 = *temp_r3_2;
            } else {
                phi_r0_2 = -1;
            }
            M2C_FIELD(phi_r28, s32 *, 0x1B0) = phi_r0_2;
            fn_800D637C(phi_r28, (void *) arg0);
            fn_800D631C(phi_r28, 0, 0);
            fn_800D624C(phi_r28, M2C_ERROR(/* Read from unset register $r4 */));
            if ((u32) lbl_8038617C != 0U) {
                M2C_FIELD(phi_r28, u8 *, 0x46) = (u8) (M2C_FIELD(phi_r28, u8 *, 0x46) | 1);
            }
            if ((u32) lbl_80386180 != 0U) {
                fn_800D5B34(phi_r28, 0);
            }
            fn_800D59A0(phi_r28, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(phi_r28, u16 *, 0x44) = (u16) (M2C_FIELD(phi_r28, u16 *, 0x44) | 0x100);
        }
    }
    sp10 = sp18;
    sp14 = sp1C;
    phi_r3 = 0U;
    if ((sp18 != NULL) && ((u32) *sp18 == sp1C)) {
        phi_r3 = 1U;
    }
    if (phi_r3 != 0) {
        phi_r4_3 = 0U;
        if ((sp10 != NULL) && ((u32) *sp10 == sp14)) {
            phi_r4_3 = 1U;
        }
        if (phi_r4_3 != 0) {
            phi_r3_2 = sp10;
        } else {
            phi_r3_2 = NULL;
        }
        fn_800D5810(phi_r3_2, -1, (s32) sp18);
    }
    if ((u32) lbl_8038617C == 0U) {
        sp8 = sp18;
        spC = sp1C;
        phi_r3_3 = 0U;
        if ((sp18 != NULL) && ((u32) *sp18 == sp1C)) {
            phi_r3_3 = 1U;
        }
        if (phi_r3_3 != 0) {
            phi_r4_4 = 0U;
            if ((sp8 != NULL) && ((u32) *sp8 == spC)) {
                phi_r4_4 = 1U;
            }
            if (phi_r4_4 != 0) {
                phi_r3_4 = sp8;
            } else {
                phi_r3_4 = NULL;
            }
            M2C_FIELD(phi_r3_4, s16 *, 0x4A) = 4;
        }
    }
}
