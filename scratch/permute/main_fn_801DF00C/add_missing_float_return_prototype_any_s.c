#include "types.h"

extern M2C_UNK memcpy();                 /* extern */
extern M2C_UNK memset();             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A994;
__declspec(section ".data") extern M2C_UNK lbl_8021A99C;

u32 fn_801DF00C(u32 arg0, u32 arg1) {
    s8 sp8;
    s32 temp_r0;
    s32 temp_r30;
    u32 temp_r3;
    u8 temp_r28;
    u8 temp_r29;
    u8 temp_r30_2;
    u8 temp_r31_2;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 *temp_r31;
    s32 phi_r3;
    s32 phi_r0;
    u8 *phi_r4;
    s32 phi_r0_2;
    u8 *phi_r4_2;
    s32 phi_r0_3;
    s32 phi_r0_4;
    u8 phi_r28;
    u8 phi_r29;
    s32 phi_r0_5;
    u8 phi_r26;
    u8 phi_r27;
    u8 phi_r28_2;
    u8 phi_r29_2;

    u32 saved_reg_r29;
    u32 saved_reg_r28;
    M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
    phi_r28 = saved_reg_r28;
    phi_r29 = saved_reg_r29;
    if ((s32) (M2C_FIELD(arg0, s32 *, 0) == 0) == 1) {
        return 0U;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 8) < 0x800U) {
        M2C_FIELD(arg0, s32 *, 0) = -1;
        return 0U;
    }
    if (memcmp(M2C_FIELD(arg0, u8 **, 4) + 0x20, &lbl_8021A99C, 0x18) != 0) {
        M2C_FIELD(arg0, s32 *, 0) = -1;
        return 0U;
    }
    M2C_FIELD(arg0, s32 *, 0) = 2;
    temp_r31 = M2C_FIELD(arg0, void **, 4);
    sp8 = 0;
    temp_r30 = (int) (temp_r31 + 0x60);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    phi_r3 = 0;
    phi_r26 = 0U;
    phi_r27 = 0U;
    if ((temp_r0 < 2) != 0) {
        if (temp_r0 < -1) {
            goto block_10;
        }
    } else {
block_10:
        phi_r3 = 1;
    }
    if (phi_r3 == 0) {
        phi_r0 = 0;
    } else {
        memset(&sp8, 0, 0x21);
        memcpy(&sp8, temp_r30, 0x20);
        phi_r0 = 1;
    }
    if (phi_r0 == 0) {
        phi_r0_5 = 0;
    } else {
  temp_r31_2 = M2C_FIELD(temp_r31, u8 *, 0x39);
         temp_r30_2 = M2C_FIELD(temp_r31, u8 *, 0x38);
        /* add `extern f32 fn_801FA628(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_801FA628((u32) &sp8, (u32) &lbl_8021A994, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        if (temp_r3 == 0) {
            phi_r0_4 = 0;
        } else {
            phi_r4 = (unsigned char *) (temp_r3 + 4);
            phi_r29 = 0U;
            phi_r29_2 = 0U;
loop_19:
            temp_r3_2 = *phi_r4;
            if (((s8) temp_r3_2 != 0x2E) && ((s8) temp_r3_2 != 0x20) && ((s8) temp_r3_2 != 0)) {
                phi_r0_2 = 0;
                if (((s8) temp_r3_2 >= 0x30) && ((s8) temp_r3_2 <= 0x39)) {
                    phi_r0_2 = 1;
                }
                if (phi_r0_2 != 0) {
                    temp_r29 = ((s8) temp_r3_2 + (phi_r29_2 * 0xA)) - 0x30;
                    phi_r4 += 1;
                    phi_r29 = temp_r29;
                    phi_r29_2 = temp_r29;
                    goto loop_19;
                }
            }
            phi_r4_2 = phi_r4 + 1;
            phi_r28 = 0U;
            phi_r28_2 = 0U;
loop_28:
            temp_r3_3 = *phi_r4_2;
            if (((s8) temp_r3_3 != 0x2E) && ((s8) temp_r3_3 != 0x20) && ((s8) temp_r3_3)) {
                phi_r0_3 = 0;
                if (((s8) temp_r3_3 >= 0x30) && ((s8) temp_r3_3 <= 0x39)) {
                    phi_r0_3 = 1;
                }
                if (phi_r0_3 != 0) {
                    temp_r28 = ((s8) temp_r3_3 + (phi_r28_2 * 0xA)) - 0x30;
                    phi_r4_2 += 1;
                    phi_r28 = temp_r28;
                    phi_r28_2 = temp_r28;
                    goto loop_28;
                }
            }
            phi_r0_4 = 1;
        }
        if (phi_r0_4 == 0) {
            phi_r0_5 = 0;
        } else {
            if ((s32) (temp_r31_2 + (temp_r30_2 * 0x64)) >= (s32) (phi_r28 + (phi_r29 * 0x64))) {
                phi_r26 = temp_r31_2;
                phi_r27 = temp_r30_2;
            } else {
                phi_r26 = phi_r28;
                phi_r27 = phi_r29;
            }
            phi_r0_5 = 1;
        }
    }
    if (phi_r0_5 == 0) {
        return 0U;
    }
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (phi_r26 + (phi_r27 * 0x64));
    M2C_FIELD(arg1, M2C_UNK *, 0) = 1;
    return 1U;
}
