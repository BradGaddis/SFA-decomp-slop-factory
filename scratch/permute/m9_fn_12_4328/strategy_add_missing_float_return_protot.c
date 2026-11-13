#include "types.h"

s32 *fn_12_58E4(u32, s16, f32 *, M2C_UNK, M2C_UNK, f32, f32, f32, f32); /* extern */
extern M2C_UNK memcpy();               /* extern */
extern void fn_12_45A8();
extern void fn_12_53A4();
extern void fn_12_5544();
extern void fn_12_55B0();
__declspec(section ".data") extern M2C_UNK lbl_12_data_190;
__declspec(section ".data") extern M2C_UNK lbl_12_data_1B0;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern f32 lbl_12_rodata_250;
extern M2C_UNK lbl_802B2900;

u32 fn_12_4328(s32 arg0, s32 arg1) {
    f32 sp10;
    f32 spC;
    M2C_UNK *phi_r27_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    s32 *temp_r3_3;
    u32 temp_r28;
    u32 temp_r3;
    M2C_UNK *phi_r26;
    u32 temp_ret;
    u32 temp_ret_2;
    s32 phi_r27;
    u8 *phi_r28;
    u32 temp_r3_2;
    f32 phi_f0;
    f32 phi_f0_2;
    f32 sp8;
    u8 *phi_r26_2;
    u32 phi_r28_2;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x380);
    temp_r3 = temp_ret;
    if (temp_r3) {
        fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_45A8);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_12_55B0);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_5544);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_53A4);
        M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        phi_r28 = (void *) temp_r3;
        if (arg1 != 0) {
            if (arg1 & 1) {
                M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x94) + 0x8000);
            }
            if (arg1 & 2) {
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x90) + 0x8000);
            }
            if (arg1 & 4) {
                M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x98) + 0x8000);
            }
        }
        M2C_FIELD(temp_r3, u32 *, 0x34) = -1U;
        M2C_FIELD(temp_r3, s32 *, 0x370) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x10) + 0x230);
        M2C_FIELD(temp_r3, u8 *, 0x378) = 2U;
        phi_r27 = 0;
        phi_r26 = &lbl_12_data_190;
loop_16:
        if (phi_r27 < (s8) M2C_FIELD(temp_r3, u8 *, 0x378)) {
            memcpy(phi_r28, temp_r3, 0xC0);
            M2C_FIELD(phi_r28, s32 *, 0xA8) = (s32) M2C_FIELD(phi_r26, s16 *, 0);
            if ((s32) (arg1 & 5) != 0) {
                phi_f0 = lbl_12_rodata_250;
            } else {
                phi_f0 = lbl_12_rodata_240;
            }
            M2C_FIELD(phi_r28, f32 *, 0x80) = (f32) (M2C_FIELD(phi_r26, f32 *, 4) * phi_f0);
            if ((s32) (arg1 & 4) != 0) {
                phi_f0_2 = lbl_12_rodata_250;
            } else {
                phi_f0_2 = lbl_12_rodata_240;
            }
            M2C_FIELD(phi_r28, f32 *, 0x84) = (f32) (M2C_FIELD(phi_r26, f32 *, 8) * phi_f0_2);
            M2C_FIELD(phi_r28, f32 *, 0x88) = (f32) M2C_FIELD(phi_r26, f32 *, 0xC);
            phi_r27 += 1;
            phi_r28 += 0xC0;
            phi_r26 += 0x10;
            goto loop_16;
        }
        /* add `extern f32 fn_80067D2C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_2 = fn_80067D2C(0x228U, temp_r3, 0U, temp_r3 + 0x40, 0x1801U);
        M2C_FIELD(temp_r3, u32 *, 0x34) = temp_ret_2;
        temp_r3_2 = M2C_FIELD(temp_r3, u32 *, 0x34);
        if ((s32) temp_r3_2 >= 0) {
            fn_80067A14(temp_r3_2, (u32) (u64) temp_ret_2, ((s32)0));
        }
        M2C_FIELD(temp_r3, s32 *, 0x368) = arg0;
        M2C_FIELD(temp_r3, u8 ***, 0x36C) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
        phi_r27_2 = &lbl_12_data_1B0;
        phi_r26_2 = (void *) temp_r3;
        phi_r28_2 = 0U;
        do {
            temp_f3 = M2C_FIELD(phi_r27_2, f32 *, 8);
            temp_f4 = M2C_FIELD(phi_r27_2, f32 *, 4) - M2C_FIELD(&lbl_12_data_190, f32 *, 4);
            temp_f1 = M2C_FIELD(phi_r27_2, f32 *, 0xC);
            temp_f2 = temp_f3 - M2C_FIELD(&lbl_12_data_190, f32 *, 8);
            sp8 = temp_f4;
            spC = temp_f2;
            sp10 = temp_f1 - M2C_FIELD(&lbl_12_data_190, f32 *, 0xC);
            M2C_FIELD(phi_r26_2, s32 **, 0x328) = fn_12_58E4(temp_r3, M2C_FIELD(phi_r27_2, s16 *, 0), &sp8, 0, 0, temp_f1, temp_f2, temp_f3, temp_f4);
            temp_r3_3 = M2C_FIELD(phi_r26_2, s32 **, 0x328);
            if (temp_r3_3 != NULL) {
                M2C_FIELD(phi_r26_2, s32 *, 0x32C) = (s32) *temp_r3_3;
            }
            temp_r28 = phi_r28_2 + 1;
            phi_r27_2 += 0x10;
            phi_r26_2 += 8;
            phi_r28_2 = temp_r28;
        } while (temp_r28 < 4U);
    }
    return temp_r3;
}
