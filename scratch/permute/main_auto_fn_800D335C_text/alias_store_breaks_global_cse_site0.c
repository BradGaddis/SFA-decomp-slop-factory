#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern s32 lbl_803862B4;

u32 fn_800D335C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0) {
    s32 *temp_r23;
    s32 *temp_r3;
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    s32 *temp_r3_4;
    s32 *temp_r3_6;
    s32 *temp_r3_7;
    u32 temp_r3_5;
    u32 temp_ret;
    s32 phi_r0;
    s32 phi_r0_2;
    u32 phi_r24;
    s32 *phi_r25;
    s32 phi_r0_3;
    s32 phi_r0_4;
    s32 *phi_r0_5;
    s32 phi_r0_7;
    s32 phi_r0_6;

    if (arg1 != 0) {
        M2C_FIELD(arg1, s32 **, 0) = NULL;
        temp_r3_4 = M2C_FIELD(arg1, s32 **, 0);
        if (temp_r3_4 != NULL) {
            phi_r0 = *temp_r3_4;
        } else {
            phi_r0 = -1;
        }
        M2C_FIELD(arg1, s32 *, 4) = phi_r0;
    }
    *((s32 *) &temp_r23) = lbl_80386178;
    if (temp_r23 == NULL) {
        M2C_FIELD(arg0, s32 **, 0) = NULL;
        temp_r3_3 = M2C_FIELD(arg0, s32 **, 0);
        if (temp_r3_3 != NULL) {
            phi_r0_2 = *temp_r3_3;
        } else {
            phi_r0_2 = -1;
        }
        M2C_FIELD(arg0, s32 *, 4) = phi_r0_2;
        return (u32) temp_r3_3;
    }
    if (arg7 != 0) {
        phi_r24 = (u32) *((u8 *)&lbl_802D3FE0 + (arg3 * 2));
    } else {
        phi_r24 = arg3;
    }
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r23, -1, 0x400);
    temp_r3_5 = temp_ret;
    phi_r25 = (s32 *) temp_r3_5;
    if (temp_r3_5 == 0) {
        phi_r25 = NULL;
    } else {
        fn_800D664C(temp_r3_5, lbl_803862B4 + (phi_r24 * 4), temp_r23 + 0x58, temp_r23 + 0x38, 1U, (*( f32 *)(void *)&(temp_ret)));
        if ((u8) M2C_FIELD(temp_r3_5, u8 *, 0x1D6) == 0) {
            if (temp_r3_5 != 0) {
                fn_800D65BC(temp_r3_5);
            }
            phi_r25 = NULL;
        }
    }
    if (phi_r25 == NULL) {
        M2C_FIELD(arg0, s32 **, 0) = NULL;
        temp_r3_2 = M2C_FIELD(arg0, s32 **, 0);
        if (temp_r3_2 != NULL) {
            phi_r0_3 = *temp_r3_2;
        } else {
            phi_r0_3 = -1;
        }
        M2C_FIELD(arg0, s32 *, 4) = phi_r0_3;
        return (u32) temp_r3_2;
    }
    if (arg1 != 0) {
        M2C_FIELD(arg1, s32 **, 0) = phi_r25;
        temp_r3_6 = M2C_FIELD(arg1, s32 **, 0);
        if (temp_r3_6 != NULL) {
            phi_r0_4 = *temp_r3_6;
        } else {
            phi_r0_4 = -1;
        }
        M2C_FIELD(arg1, s32 *, 4) = phi_r0_4;
    }
    fn_800D56C4((u32) phi_r25);
    if (arg2 != 0) {
        phi_r0_5 = (s32 *) arg2;
    } else {
        phi_r0_5 = lbl_80386178;
    }
    M2C_FIELD(phi_r25, s32 **, 0x1AC) = phi_r0_5;
    temp_r3_7 = M2C_FIELD(phi_r25, s32 **, 0x1AC);
    if (temp_r3_7 != NULL) {
        phi_r0_6 = *temp_r3_7;
    } else {
        phi_r0_6 = -1;
    }
    M2C_FIELD(phi_r25, s32 *, 0x1B0) = phi_r0_6;
    fn_800D637C(phi_r25, (void *) arg4);
    fn_800D631C(phi_r25, (s32) arg5, (s32) arg6);
    fn_800D624C(phi_r25, M2C_ERROR(/* Read from unset register $r4 */));
    if ((u32) lbl_8038617C != 0U) {
        M2C_FIELD(phi_r25, u8 *, 0x46) = (u8) (M2C_FIELD(phi_r25, u8 *, 0x46) | 1);
    }
    if ((u32) lbl_80386180 != 0U) {
        fn_800D5B34(phi_r25, 0);
    }
    fn_800D59A0(phi_r25, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    M2C_FIELD(phi_r25, u16 *, 0x44) = (u16) (M2C_FIELD(phi_r25, u16 *, 0x44) | 0x100);
    M2C_FIELD(arg0, s32 **, 0) = phi_r25;
    temp_r3 = M2C_FIELD(arg0, s32 **, 0);
    if (temp_r3 != NULL) {
        phi_r0_7 = *temp_r3;
    } else {
        phi_r0_7 = -1;
    }
    M2C_FIELD(arg0, s32 *, 4) = phi_r0_7;
    return (u32) temp_r3;
}
