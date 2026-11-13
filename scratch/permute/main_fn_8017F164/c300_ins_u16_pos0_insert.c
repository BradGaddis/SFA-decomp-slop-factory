#include "types.h"

u32 fn_8017F164(u32 arg0) {
    u16 s0;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_7;
    M2C_UNK *var_r5;
    M2C_UNK *var_r6;
    s32 temp_r4;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r4;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *temp_r5_6;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x84);
    var_r6 = (int *)(arg0 + 4);
    var_r5 = M2C_FIELD(arg0, M2C_UNK **, 0);
    var_r4 = temp_r0;
    if (temp_r0 != 0) {
        temp_r0_2 = temp_r0 >> 3U;
        var_ctr = temp_r0_2;
        if (temp_r0_2 != 0) {
            do {
                *var_r6 = (int)(var_r5);
                M2C_FIELD(var_r5, M2C_UNK **, 4) = var_r6;
                temp_r5 = var_r5 + 0x40;
                M2C_FIELD(var_r5, M2C_UNK **, 0) = temp_r5;
                M2C_FIELD(temp_r5, M2C_UNK **, 4) = var_r5;
                temp_r5_2 = (unsigned char *)(temp_r5 + 0x40);
                M2C_FIELD(var_r5, void **, 0x40) = temp_r5_2;
                M2C_FIELD(temp_r5_2, M2C_UNK **, 4) = temp_r5;
                temp_r5_3 = temp_r5_2 + 0x40;
                M2C_FIELD(temp_r5, void **, 0x40) = temp_r5_3;
                M2C_FIELD(temp_r5_3, void **, 4) = temp_r5_2;
                temp_r5_4 = temp_r5_3 + 0x40;
                M2C_FIELD(temp_r5_2, void **, 0x40) = temp_r5_4;
                M2C_FIELD(temp_r5_4, void **, 4) = temp_r5_3;
                temp_r5_5 = temp_r5_4 + 0x40;
                M2C_FIELD(temp_r5_3, void **, 0x40) = temp_r5_5;
                M2C_FIELD(temp_r5_5, void **, 4) = temp_r5_4;
                temp_r5_6 = temp_r5_5 + 0x40;
                M2C_FIELD(temp_r5_4, void **, 0x40) = temp_r5_6;
                M2C_FIELD(temp_r5_6, void **, 4) = temp_r5_5;
                temp_r5_7 = (int *)(temp_r5_6 + 0x40);
                M2C_FIELD(temp_r5_5, M2C_UNK **, 0x40) = temp_r5_7;
                M2C_FIELD(temp_r5_7, void **, 4) = temp_r5_6;
                var_r6 = temp_r5_7;
                var_r5 = temp_r5_7 + 0x40;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_4;
            }
        } else {
block_4:
            var_ctr_2 = var_r4;
            do {
                *var_r6 = (int)(var_r5);
                M2C_FIELD(var_r5, M2C_UNK **, 4) = var_r6;
                var_r6 = var_r5;
                var_r5 += 0x40;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    temp_r4 = arg0 + 0x44;
    *var_r6 = arg0 + 4;
    M2C_FIELD(arg0, M2C_UNK **, 8) = var_r6;
    M2C_FIELD(arg0, s32 *, 0x44) = temp_r4;
    M2C_FIELD(arg0, s32 *, 0x48) = temp_r4;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    return arg0;
}
