#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FC100;
extern u32 lbl_80386AB8;
extern u32 lbl_80386ABC;
extern u32 lbl_80386AC0;

u32 fn_8017CBF0(u32 arg0, u32 arg1) {
    s32 *var_r31;
    s32 temp_r29;
    s32 temp_r4;
    u32 temp_r0;
    u32 temp_r30;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3;
    u8 *temp_r31;
    void *__restrict temp_r3;

    if ((u32) lbl_80386AB8 == 0) {
        return 0U;
    }
    if ((arg0 >= 0x100U) != 0) {
        return 0U;
    }
    if ((u32) lbl_80386ABC == (u32) lbl_80386AC0) {
        return 0U;
    }
    temp_r31 = (u8 *)&lbl_802FC100 + (arg0 * 8);
    temp_r4 = M2C_FIELD(temp_r31, s32 *, 0) + M2C_FIELD(temp_r31, s32 *, 4);
    temp_r29 = temp_r4 * 8;
    fn_8016018C(lbl_80386AB8 + ((temp_r4 + 1) * 8), lbl_80386AB8 + temp_r29, (lbl_80386ABC - temp_r4) * 8, lbl_80386AB8);
    temp_r3 = (void *)(lbl_80386AB8 + temp_r29);
    M2C_FIELD(temp_r3, u32 *, 0) = arg0;
    temp_r30 = 0xFF - arg0;
    M2C_FIELD(temp_r3, u32 *, 4) = arg1;
    var_r3 = temp_r30;
    M2C_FIELD(temp_r31, s32 *, 4) = (s32) (M2C_FIELD(temp_r31, s32 *, 4) + 1);
    var_r31 = (int *)(temp_r31 + 8);
    lbl_80386ABC += 1;
    if (temp_r30 != 0) {
        temp_r0 = temp_r30 >> 3U;
        var_ctr = temp_r0;
        if (temp_r0 != 0) {
            do {
                M2C_FIELD(var_r31, s32 *, 0) += 1;
                M2C_FIELD(var_r31, s32 *, 8) = (s32) (M2C_FIELD(var_r31, s32 *, 8) + 1);
                M2C_FIELD(var_r31, s32 *, 0x10) = (s32) (M2C_FIELD(var_r31, s32 *, 0x10) + 1);
                M2C_FIELD(var_r31, s32 *, 0x18) = (s32) (M2C_FIELD(var_r31, s32 *, 0x18) + 1);
                M2C_FIELD(var_r31, s32 *, 0x20) = (s32) (M2C_FIELD(var_r31, s32 *, 0x20) + 1);
                M2C_FIELD(var_r31, s32 *, 0x28) = (s32) (M2C_FIELD(var_r31, s32 *, 0x28) + 1);
                M2C_FIELD(var_r31, s32 *, 0x30) = (s32) (M2C_FIELD(var_r31, s32 *, 0x30) + 1);
                M2C_FIELD(var_r31, s32 *, 0x38) = (s32) (M2C_FIELD(var_r31, s32 *, 0x38) + 1);
                var_r31 += 0x40;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r3 &= 7;
            if (var_r3 != 0) {
                goto block_10;
            }
        } else {
block_10:
            var_ctr_2 = var_r3;
            do {
                var_r31[0] += 1;
                var_r31 += 8;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    return 1U;
}
