#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

u32 fn_801D76D0(u32 arg0, u32 arg1) {
    s32 var_r31;
    u32 temp_r3;
    u32 var_r3;
    u8 *temp_r30;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_6;
    u8 *temp_r3_5;

    temp_r30 = (u8 *)&lbl_8036C3E8 + 0x204;
    if ((u32) M2C_FIELD(arg0, u32 *, 4) == 0U) {
        var_r3 = fn_801CEB3C(0, -0xFFFDFC);
    } else if ((u32) M2C_FIELD(arg0, u32 *, 0x40) < 0x35B8U) {
        var_r3 = fn_801CEB3C(0, -0xFFFDFB);
    } else {
        var_r3 = 0;
    }
    if ((s32) var_r3) {
        return 0U;
    }
    if ((u32) M2C_FIELD(&lbl_8036C3E8, u32 *, 0x204) == 0U) {
        var_r31 = 0;
    } else {
        temp_r3_2 = temp_r30 + 4;
        if ((u32) M2C_FIELD(temp_r30, u32 *, 4) == 0U) {
            var_r31 = 1;
        } else {
            temp_r3_3 = temp_r3_2 + 4;
            if ((u32) M2C_FIELD(temp_r3_2, u32 *, 4) == 0U) {
                var_r31 = 2;
            } else {
                temp_r3_4 = temp_r3_3 + 4;
                if ((u32) M2C_FIELD(temp_r3_3, u32 *, 4) == 0U) {
                    var_r31 = 3;
                } else {
                    temp_r3_5 = temp_r3_4 + 4;
                    if ((u32) M2C_FIELD(temp_r3_4, u32 *, 4) == 0U) {
                        var_r31 = 4;
                    } else {
                        temp_r3_6 = temp_r3_5 + 4;
                        if ((u32) M2C_FIELD(temp_r3_5, u32 *, 4) == 0U) {
                            var_r31 = 5;
                        } else if ((u32) M2C_FIELD(temp_r3_6, u32 *, 4) == 0U) {
                            var_r31 = 6;
                        } else if ((u32) M2C_FIELD((temp_r3_6 + 4), u32 *, 4) == 0U) {
                            var_r31 = 7;
                        } else {
                            var_r31 = -1;
                        }
                    }
                }
            }
        }
    }
    if (var_r31 == -1) {
        fn_801CEB3C(0, -0xFFFDFA);
        return 0U;
    }
    temp_r3 = fn_801D7408(arg0, arg1);
    *(temp_r30 + (var_r31 * 4)) = temp_r3;
    return temp_r3;
}
