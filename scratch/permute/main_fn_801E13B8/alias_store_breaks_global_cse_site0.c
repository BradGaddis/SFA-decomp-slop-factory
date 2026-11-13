#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021B150;

void fn_801E13B8(u32 arg0) {
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    s32 *temp_r3_4;
    s32 *temp_r3_5;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r3;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 var_r30;
    s32 var_r30_2;
    u32 temp_r29;
    u32 temp_r29_2;
    u32 temp_r4;
    u32 var_r3;
    u32 var_r3_2;

    temp_ret = fn_801E11B8();
    *((s32 *) &temp_r3) = temp_ret;
    temp_r4 = (u32) (u64) temp_ret;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), (s32) temp_r4);
        var_r3 = 0U;
    } else if (0 > temp_r3) {
        var_r3 = 0U;
    } else {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
            if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r3) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                var_r3 = 0U;
            } else {
                var_r3 = M2C_FIELD(arg0, u32 *, 0x208);
                M2C_FIELD(arg0, u32 *, 0x208) = (u32) (temp_r3 + var_r3);
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r3);
            }
        } else {
            temp_r3_2 = (int *) (fn_801E420C());
            var_r3 = M2C_FIELD(temp_r3_2, u32 (**)(s32, s32), 0x28)(M2C_FIELD(temp_r3_2, s32 *, 0x30), temp_r3);
        }
        if (var_r3 != 0U) {
            M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x210) * 4)), u32 *, 0x214) = var_r3;
            M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
        }
    }
    if (var_r3 == 0U) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x11C), ((s32)0));
        var_r30 = 0;
        do {
            temp_r27 = ((0x1F - var_r30) * 4) + 0x214;
            temp_r29 = M2C_FIELD(temp_r27 + arg0, M2C_UNK *, 0);
            if (temp_r29 != 0U) {
                if ((u32) M2C_FIELD(arg0, u32 *, 0x200) == 0U) {
                    temp_r3_3 = (int *) (fn_801E420C());
                    M2C_FIELD(temp_r3_3, M2C_UNK (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_3, s32 *, 0x30), temp_r29);
                }
                M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) - 1);
                M2C_FIELD(arg0 + temp_r27, M2C_UNK *, 0) = 0;
            }
            var_r30 += 1;
        } while (var_r30 < 0x20);
        return;
    }
    M2C_FIELD(arg0, u32 *, 0xB0) = var_r3;
    M2C_FIELD(arg0, s32 *, 0xB4) = temp_r3;
    temp_ret_2 = fn_801E0DD0(arg0 + 0xC);
    if (temp_ret_2 == 1) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), (s32) (u32) (u64) temp_ret_2);
            var_r3_2 = 0U;
        } else {
            if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
                if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x20000) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                    var_r3_2 = 0U;
                } else {
                    var_r3_2 = M2C_FIELD(arg0, u32 *, 0x208);
                    M2C_FIELD(arg0, u32 *, 0x208) = (u32) (var_r3_2 + 0x20000);
                    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x20000);
                }
            } else {
                temp_r3_4 = (int *) (fn_801E420C());
                var_r3_2 = M2C_FIELD(temp_r3_4, u32 (**)(s32, M2C_UNK), 0x28)(M2C_FIELD(temp_r3_4, s32 *, 0x30), 0x20000);
            }
            if (var_r3_2 != 0U) {
                M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x210) * 4)), u32 *, 0x214) = var_r3_2;
                M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
            }
        }
        if (var_r3_2 == 0U) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x140), ((s32)0));
            var_r30_2 = 0;
            do {
                temp_r27_2 = ((0x1F - var_r30_2) * 4) + 0x214;
                temp_r29_2 = M2C_FIELD(arg0 + temp_r27_2, M2C_UNK *, 0);
                if (temp_r29_2 != 0U) {
                    if ((u32) M2C_FIELD(arg0, u32 *, 0x200) == 0U) {
                        temp_r3_5 = (int *) (fn_801E420C());
                        M2C_FIELD(temp_r3_5, M2C_UNK (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_5, s32 *, 0x30), temp_r29_2);
                    }
                    M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) - 1);
                    M2C_FIELD(arg0 + temp_r27_2, M2C_UNK *, 0) = 0;
                }
                var_r30_2 += 1;
            } while (var_r30_2 < 0x20);
            return;
        }
        M2C_FIELD(arg0, u32 *, 0x194) = var_r3_2;
        M2C_FIELD(arg0, s32 *, 0x198) = 0x20000;
    } else {
        M2C_FIELD(arg0, u32 *, 0x194) = 0U;
        M2C_FIELD(arg0, s32 *, 0x198) = 0;
    }
}
