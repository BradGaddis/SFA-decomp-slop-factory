#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FC100;
extern u32 lbl_80386AB8;
extern u32 lbl_80386ABC;

u32 fn_8017CF04(u32 arg0) {
    s32 *var_r31;
    s32 temp_r0_2;
    s32 temp_r3;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r30;
    u32 temp_r30_2;
    u32 temp_r4;
    u32 var_ctr;
    u32 var_ctr_2;
    u8 *temp_r31;
    u32 var_r3;
    u32 b0;

    var_r3 = arg0;
    temp_r30 = var_r3;
    if (((u32) lbl_80386AB8 != 0) && (temp_r30 < 0x100U) && ((u32) lbl_80386ABC != 0U)) {
        var_r3 = (u32) &lbl_802FC100;
        temp_r31 = (unsigned char *)((u32) (u8 *)&lbl_802FC100 + (temp_r30 * 8));
        temp_r0 = M2C_FIELD(temp_r31, u32 *, 4);
        if (temp_r0 != 0U) {
            temp_r3 = M2C_FIELD(temp_r31, s32 *, 0);
            temp_r0_2 = temp_r3 + temp_r0;
            fn_8016018C(lbl_80386AB8 + (temp_r3 * 8), lbl_80386AB8 + (temp_r0_2 * 8), (lbl_80386ABC - temp_r0_2) * 8, lbl_80386AB8);
            temp_r4 = M2C_FIELD(temp_r31, u32 *, 4);
            temp_r30_2 = 0xFF - temp_r30;
            M2C_FIELD(temp_r31, u32 *, 4) = 0U;
            var_r3 = temp_r30_2;
            lbl_80386ABC -= temp_r4;
            var_r31 = (int *)(temp_r31 + 8);
            if (temp_r30_2 != 0) {
                temp_r0_3 = temp_r30_2 >> 3U;
                var_ctr = temp_r0_3;
                if (temp_r0_3 != 0) {
                    do {
                        M2C_FIELD(var_r31, s32 *, 0) -= temp_r4;
                        M2C_FIELD(var_r31, s32 *, 8) = (s32) (M2C_FIELD(var_r31, s32 *, 8) - temp_r4);
                        M2C_FIELD(var_r31, s32 *, 0x10) = (s32) (M2C_FIELD(var_r31, s32 *, 0x10) - temp_r4);
                        M2C_FIELD(var_r31, s32 *, 0x18) = (s32) (M2C_FIELD(var_r31, s32 *, 0x18) - temp_r4);
                        M2C_FIELD(var_r31, s32 *, 0x20) = (s32) (M2C_FIELD(var_r31, s32 *, 0x20) - temp_r4);
                        M2C_FIELD(var_r31, s32 *, 0x28) = (s32) (M2C_FIELD(var_r31, s32 *, 0x28) - temp_r4);
                        M2C_FIELD(var_r31, s32 *, 0x30) = (s32) (M2C_FIELD(var_r31, s32 *, 0x30) - temp_r4);
                        M2C_FIELD(var_r31, s32 *, 0x38) = (s32) (M2C_FIELD(var_r31, s32 *, 0x38) - temp_r4);
                        var_r31 += 0x40;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    var_r3 &= 7;
                    if (var_r3 != 0) {
                        goto block_8;
                    }
                } else {
block_8:
                    *((s32 *) &var_ctr_2) = var_r3;
                    do {
                        *var_r31 -= temp_r4;
                        var_r31 += 8;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
        }
    }
    return var_r3;
}
