#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern s32 lbl_803862B4;

u32 fn_800CA340(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0) {
    u16 s0;
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    s32 *temp_r24;
    s32 *temp_r3_2;
    u32 temp_r3;
    u32 temp_ret;
    u32 phi_r25;
    u32 *phi_r26;
    u32 phi_r0;
    s32 *phi_r0_2;
    s32 phi_r0_3;
    u8 phi_r3;
    u8 phi_r4;
    u32 phi_r3_3;
    u32 *phi_r3_2;

    sp10 = NULL;
    sp14 = -1U;
    if (&sp10 != NULL) {
        sp10 = NULL;
        sp14 = -1U;
    }
    temp_r24 = lbl_80386178;
    if (temp_r24 != NULL) {
        if (arg6 != 0) {
            phi_r25 = (u32) *((u8 *)&lbl_802D3FE0 + (arg2 * 2));
        } else {
            phi_r25 = arg2;
        }
        temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r24, -1, 0x400);
        temp_r3 = temp_ret;
        phi_r26 = (u32 *) temp_r3;
        if (!temp_r3) {
            phi_r26 = NULL;
        } else {
            fn_800D664C(temp_r3, lbl_803862B4 + (phi_r25 * 4), temp_r24 + 0x58, temp_r24 + 0x38, 1U, (*( f32 *)(void *)&(temp_ret)));
            if ((M2C_FIELD & 0xFF)(temp_r3, u8 *, 0x1D6) == 0) {
                if (temp_r3 != 0) {
                    fn_800D65BC(temp_r3);
                }
                phi_r26 = NULL;
            }
        }
        if (phi_r26 != NULL) {
            if (&sp10 != NULL) {
                sp10 = phi_r26;
                if (phi_r26 != NULL) {
                    phi_r0 = M2C_FIELD(phi_r26, u32 *, 0);
                } else {
                    phi_r0 = -1U;
                }
                sp14 = phi_r0;
            }
            fn_800D56C4((u32) phi_r26);
            if (arg1 != 0) {
                phi_r0_2 = (s32 *) arg1;
            } else {
                phi_r0_2 = lbl_80386178;
            }
            M2C_FIELD(phi_r26, s32 **, 0x1AC) = phi_r0_2;
            temp_r3_2 = M2C_FIELD(phi_r26, s32 **, 0x1AC);
            if (temp_r3_2 != NULL) {
                phi_r0_3 = *temp_r3_2;
            } else {
                phi_r0_3 = -1;
            }
            M2C_FIELD(phi_r26, s32 *, 0x1B0) = phi_r0_3;
            fn_800D637C(phi_r26, (void *) arg3);
            fn_800D631C(phi_r26, (s32) arg4, (s32) arg5);
            fn_800D624C(phi_r26, M2C_ERROR(/* Read from unset register $r4 */));
            if ((u32) lbl_8038617C != 0U) {
                M2C_FIELD(phi_r26, u8 *, 0x46) = (u8) (M2C_FIELD(phi_r26, u8 *, 0x46) | 1);
            }
            if ((u32) lbl_80386180 != 0U) {
                fn_800D5B34(phi_r26, 0);
            }
            fn_800D59A0(phi_r26, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(phi_r26, u16 *, 0x44) = (u16) (M2C_FIELD(phi_r26, u16 *, 0x44) | 0x100);
        }
    }
    sp8 = sp10;
    spC = sp14;
    phi_r3 = 0U;
    phi_r3_3 = 0U;
    if ((sp10 != NULL) && ((u32) *sp10 == sp14)) {
        phi_r3 = 1U;
        phi_r3_3 = 1U;
    }
    if (phi_r3 != 0) {
        phi_r4 = 0U;
        if ((sp8 != NULL) && ((u32) *sp8 == spC)) {
            phi_r4 = 1U;
        }
        if (phi_r4 != 0) {
            phi_r3_2 = sp8;
            phi_r3_3 = (u32) sp8;
        } else {
            phi_r3_2 = NULL;
            phi_r3_3 = 0U;
        }
        M2C_FIELD(phi_r3_2, u16 *, 0x44) = (u16) (M2C_FIELD(phi_r3_2, u16 *, 0x44) | 0x38);
    }
    if (arg0 != 0) {
        M2C_FIELD(arg0, u32 **, 0) = sp10;
        M2C_FIELD(arg0, u32 *, 4) = sp14;
        phi_r3_3 = (u32) sp10;
    }
    return phi_r3_3;
}
