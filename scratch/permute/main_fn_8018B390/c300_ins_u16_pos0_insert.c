#include "types.h"

extern M2C_UNK fn_801944B8();           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;
__declspec(section ".data") extern M2C_UNK lbl_80325948;

void fn_8018B390(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    M2C_UNK *var_r31;
    f32 temp_f31;
    s32 temp_cr0_lt;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r5;
    s32 var_r30;
    void *temp_r27;
    void *temp_r3_2;
    void *temp_r3_4;
    void *temp_r4;
    void *temp_r4_2;

    var_r31 = &lbl_80325948;
    var_r30 = 0;
    do {
        if ((s32) M2C_FIELD(var_r31, s32 *, 4) > 0) {
            temp_r27 = M2C_FIELD(var_r31, void **, 0xC);
            if (temp_r27 != NULL) {
                temp_r28 = M2C_FIELD(temp_r27, s32 *, 0);
                temp_f31 = ((f32) arg0 * M2C_FIELD(var_r31, f32 *, 0)) + M2C_FIELD(temp_r27, f32 *, 0x10);
                if ((temp_r28 >= 0) && (temp_r28 < 0x100) && ((u32) *((u8 *)&lbl_80301848 + (temp_r28 * 4)) != 0U) && (temp_r28 == fn_8018CCF4(M2C_FIELD(temp_r27, u32 *, 8)))) {
                    temp_r5 = temp_r28 * 0x48;
                    temp_r4 = (u8 *)&lbl_802FD048 + temp_r5;
                    M2C_FIELD(temp_r4, f32 *, 0x28) = temp_f31;
                    M2C_FIELD(temp_r27, f32 *, 0x10) = temp_f31;
                    fn_801944B8(temp_r27, temp_r4, temp_r5);
                    temp_r3 = fn_8018CE38((s32) M2C_FIELD(temp_r27, u32 *, 8), temp_r28 + 1);
                    if (temp_r3 >= 0) {
                        M2C_FIELD(((u8 *)&lbl_802FD048 + (temp_r3 * 0x48)), f32 *, 0x28) = temp_f31;
                    }
                }
                M2C_FIELD(var_r31, s32 *, 4) = (s32) (M2C_FIELD(var_r31, s32 *, 4) - arg0);
                if (((s32) M2C_FIELD(var_r31, s32 *, 4) <= 0) && ((s32) M2C_FIELD(var_r31, s32 *, 8) != 0)) {
                    temp_r3_2 = M2C_FIELD(var_r31, void **, 0xC);
                    temp_r28_2 = M2C_FIELD(temp_r3_2, s32 *, 0);
                    if ((temp_r28_2 >= 0) && (temp_r28_2 < 0x100) && ((u32) *((u8 *)&lbl_80301848 + (temp_r28_2 * 4)) != 0U)) {
                        temp_r4_2 = (u8 *)&lbl_802FD048 + (temp_r28_2 * 0x48);
                        M2C_FIELD(temp_r4_2, s8 *, 0) = 4;
                        M2C_FIELD(temp_r4_2, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r4_2, f32 *, 0x14);
                    }
                    fn_80194548((s32) temp_r3_2);
                    temp_r3_3 = fn_8018CE38(M2C_FIELD(((u8 *)&lbl_802FD048 + (temp_r28_2 * 0x48)), s32 *, 0x2C), temp_r28_2 + 1);
                    temp_cr0_lt = temp_r3_3 < 0;
                    if ((temp_cr0_lt == 0) && (temp_cr0_lt == 0) && (temp_r3_3 < 0x100) && ((u32) *((u8 *)&lbl_80301848 + (temp_r3_3 * 4)) != 0U)) {
                        temp_r3_4 = (u8 *)&lbl_802FD048 + (temp_r3_3 * 0x48);
                        M2C_FIELD(temp_r3_4, s8 *, 0) = 4;
                        M2C_FIELD(temp_r3_4, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r3_4, f32 *, 0x14);
                    }
                }
            }
        }
        var_r30 += 1;
        var_r31 += 0x10;
    } while (var_r30 < 0x100);
}
