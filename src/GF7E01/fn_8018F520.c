#include "types.h"

extern M2C_UNK memset();                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80328460;

u32 fn_8018F520(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r4;
    u32 temp_r27;
    u32 temp_r31;
    u32 temp_r31_2;
    u32 temp_r3;
    u32 var_r30;
    void *temp_r29;

    temp_r29 = (u8 *)&lbl_80328460 + (arg0 * 0x114);
    M2C_FIELD(temp_r29, s32 *, 0xB4) = (s32) (M2C_FIELD(temp_r29, s32 *, 0xB4) == 0);
    if ((s32) M2C_FIELD(temp_r29, s32 *, 0xB4) == 1) {
  temp_r3 = M2C_FIELD(temp_r29, u32 *, 0x98);
   var_r30 = M2C_FIELD(temp_r29, u32 *, 0xA0) + ((s32) ((temp_r3 >> 0x1FU) + temp_r3) >> 1);
    } else {
        var_r30 = M2C_FIELD(temp_r29, u32 *, 0xA0);
    }
    temp_r4 = M2C_FIELD(temp_r29, s32 *, 0x20);
    if (temp_r4 == -1) {
        memset(var_r30, 0, (u32) M2C_FIELD(temp_r29, u32 *, 0x98) >> 1U);
    } else {
        temp_r31 = ((M2C_FIELD(temp_r29, u32 *, 0) - temp_r4) + 0x1F) & 0xFFFFFFE0;
        if (temp_r31 >= (u32) ((u32) M2C_FIELD(temp_r29, u32 *, 0x98) >> 1U)) {
            do {
                temp_r3_2 = fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), var_r30, (u32) M2C_FIELD(temp_r29, u32 *, 0x98) >> 1U);
            } while (temp_r3_2 < 0);
            M2C_FIELD(temp_r29, s32 *, 0x20) = (s32) (M2C_FIELD(temp_r29, s32 *, 0x20) + temp_r3_2);
        } else {
            temp_r27 = M2C_FIELD(temp_r29, u16 *, 0x32) * 2;
            if ((u32) (M2C_FIELD(temp_r29, s32 *, 0xC) + 0x10000) != 0xFFFF) {
                if ((s32) M2C_FIELD(temp_r29, u8 *, 0x47) == 2) {
                    temp_r31_2 = temp_r27 * ((u32) (temp_r31 + (temp_r27 - 1)) / temp_r27);
                    do {

                    } while (fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), var_r30, temp_r31_2) < 0);
                    M2C_FIELD(temp_r29, s32 *, 0x100) = (s32) (((M2C_FIELD(temp_r29, u32 *, 0) % ((s32) ((temp_r27 >> 0x1FU) + temp_r27) >> 1)) + (((u32) (temp_r31_2 - temp_r27) >> 1U) + 0x1F)) & 0xFFFFFFE0);
                    M2C_FIELD(temp_r29, s32 *, 0xFC) = (s32) M2C_FIELD(temp_r29, s32 *, 0x100);
                    fn_8018CE8C();
                    if ((s8) M2C_FIELD(temp_r29, u8 *, 0x48) == 0) {
                        do {

                        } while (fn_80194BD4(M2C_FIELD(temp_r29, u32 *, 0x94), M2C_FIELD(temp_r29, s32 *, 0xEC) + (M2C_FIELD(temp_r29, s32 *, 0xC) * 2) + 0xE0, 0U) < 0);
                    } else {
                        do {

                        } while (fn_80194BD4(M2C_FIELD(temp_r29, u32 *, 0x94), M2C_FIELD(temp_r29, s32 *, 0xEC) + (M2C_FIELD(temp_r29, s32 *, 0xC) * 2) + 0x20, 0U) < 0);
                    }
                    do {
                        temp_r3_3 = fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), var_r30 + temp_r31_2, ((u32) M2C_FIELD(temp_r29, u32 *, 0x98) >> 1U) - temp_r31_2);
                    } while (temp_r3_3 < 0);
                    M2C_FIELD(temp_r29, s32 *, 0x20) = (s32) (temp_r3_3 + (M2C_FIELD(temp_r29, s32 *, 0xC) * 2));
                } else {
                    do {

                    } while (fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), var_r30, temp_r31) < 0);
                    if ((s8) M2C_FIELD(temp_r29, u8 *, 0x48) == 0) {
                        do {

                        } while (fn_80194BD4(M2C_FIELD(temp_r29, u32 *, 0x94), M2C_FIELD(temp_r29, s32 *, 0xEC) + M2C_FIELD(temp_r29, s32 *, 0xC) + 0x80, 0U) < 0);
                    } else {
                        do {

                        } while (fn_80194BD4(M2C_FIELD(temp_r29, u32 *, 0x94), M2C_FIELD(temp_r29, s32 *, 0xEC) + M2C_FIELD(temp_r29, s32 *, 0xC) + 0x20, 0U) < 0);
                    }
                    do {
                        temp_r3_4 = fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), var_r30 + temp_r31, ((u32) M2C_FIELD(temp_r29, u32 *, 0x98) >> 1U) - temp_r31);
                    } while (temp_r3_4 < 0);
                    M2C_FIELD(temp_r29, s32 *, 0x20) = (s32) (temp_r3_4 + M2C_FIELD(temp_r29, s32 *, 0xC));
                }
            } else {
                if ((s32) M2C_FIELD(temp_r29, u8 *, 0x47) == 2) {
                    memset(var_r30, 0);
                    do {

                    } while (fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), var_r30, temp_r27 * ((u32) (temp_r31 + (temp_r27 - 1)) / temp_r27)) < 0);
                } else {
                    memset(var_r30, 0);
                    do {

                    } while (fn_801949DC(M2C_FIELD(temp_r29, u32 *, 0x94), var_r30, temp_r31) < 0);
                }
                M2C_FIELD(temp_r29, s32 *, 0x20) = -1;
            }
        }
    }
    return fn_8018CE8C();
}
