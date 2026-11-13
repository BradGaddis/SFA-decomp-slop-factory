#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021A960;
__declspec(section ".data") extern M2C_UNK lbl_8037EF08;

u32 fn_801DF340(u32 arg0, u32 arg1) {
    s32 temp_r5;
    s32 var_ctr_2;
    s32 var_r6;
    u32 var_ctr;
    u32 var_r8;
    void *__restrict temp_r5_2;
    u8 *var_r8_2;

    if ((s32) M2C_FIELD(&lbl_8037EF08, s32 *, 0) <= 0) {
        M2C_FIELD(&lbl_8037EF08, s32 *, 0) = (s32) (M2C_FIELD(&lbl_8037EF08, s32 *, 0) + 1);
        var_r6 = 0;
        M2C_FIELD(&lbl_8037EF08, M2C_UNK **, 0x10) = &lbl_8021A960;
        if ((s32) arg0 > 0) {
            temp_r5 = arg0 - 8;
            if ((s32) arg0 > 8) {
                var_r8 = arg1;
                var_ctr = (u32) (temp_r5 + 7) >> 3U;
                if ((temp_r5 > 0) != 0) {
                    do {
                        var_r6 += 8;
                        M2C_FIELD(var_r8, s32 *, 0) = 0;
                        M2C_FIELD(var_r8, s32 *, 4) = 0;
                        M2C_FIELD(var_r8, s32 *, 8) = 0;
                        M2C_FIELD(var_r8, s32 *, 0xC) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x10) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x14) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x18) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x1C) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x20) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x24) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x28) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x2C) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x30) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x34) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x38) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x3C) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x40) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x44) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x48) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x4C) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x50) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x54) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x58) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x5C) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x60) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x64) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x68) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x6C) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x70) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x74) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x78) = 0;
                        M2C_FIELD(var_r8, s32 *, 0x7C) = 0;
                        var_r8 += 0x80;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
            }
            var_r8_2 = (unsigned char *)(arg1 + (var_r6 * 0x10));
            var_ctr_2 = arg0 - var_r6;
            if (var_r6 < (s32) arg0) {
                do {
                    M2C_FIELD(var_r8_2, s32 *, 0) = 0;
                    M2C_FIELD(var_r8_2, s32 *, 4) = 0;
                    M2C_FIELD(var_r8_2, s32 *, 8) = 0;
                    M2C_FIELD(var_r8_2, s32 *, 0xC) = 0;
                    var_r8_2 += 0x10;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        temp_r5_2 = (u8 *)&lbl_8037EF08 + 4;
        M2C_FIELD(&lbl_8037EF08, u32 *, 4) = arg0;
        M2C_FIELD(temp_r5_2, s32 *, 4) = 0;
        M2C_FIELD(temp_r5_2, u32 *, 8) = arg1;
        return arg0;
    }
    return arg0;
}
