#include "types.h"

extern s32 lbl_80386B30;
extern u8 lbl_80328460[];

s32 fn_8018D930(s32 arg0) {
    u16 s0;
    s32 temp_r4;
    s32 var_ctr_2;
    s32 var_r7;
    u32 var_ctr;
    u8 *var_r5;
    u8 *var_r5_2;

    if (arg0 > 8) {
        return 0x80000000;
    }
    lbl_80386B30 = arg0;
    var_r7 = 0;
    if (arg0 > 0) {
        temp_r4 = arg0 - 8;
        if (arg0 > 8) {
            var_r5 = lbl_80328460;
            var_ctr = (u32) (temp_r4 + 7) >> 3U;
            if (temp_r4 > 0) {
                do {
                    M2C_FIELD(var_r5, s16 *, 0x10) = 0;
                    var_r7 += 8;
                    M2C_FIELD(var_r5, s32 *, 0x94) = -1;
                    M2C_FIELD(var_r5, s16 *, 0x124) = 0;
                    M2C_FIELD(var_r5, s32 *, 0x1A8) = -1;
                    M2C_FIELD(var_r5, s16 *, 0x238) = 0;
                    M2C_FIELD(var_r5, s32 *, 0x2BC) = -1;
                    M2C_FIELD(var_r5, s16 *, 0x34C) = 0;
                    M2C_FIELD(var_r5, s32 *, 0x3D0) = -1;
                    M2C_FIELD(var_r5, s16 *, 0x460) = 0;
                    M2C_FIELD(var_r5, s32 *, 0x4E4) = -1;
                    M2C_FIELD(var_r5, s16 *, 0x574) = 0;
                    M2C_FIELD(var_r5, s32 *, 0x5F8) = -1;
                    M2C_FIELD(var_r5, s16 *, 0x688) = 0;
                    M2C_FIELD(var_r5, s32 *, 0x70C) = -1;
                    M2C_FIELD(var_r5, s16 *, 0x79C) = 0;
                    M2C_FIELD(var_r5, s32 *, 0x820) = -1;
                    var_r5 += 0x8A0;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
        }
        var_r5_2 = lbl_80328460 + (var_r7 * 0x114);
        var_ctr_2 = lbl_80386B30 - var_r7;
        if (var_r7 < (s32) lbl_80386B30) {
            do {
                M2C_FIELD(var_r5_2, s16 *, 0x10) = 0;
                M2C_FIELD(var_r5_2, s32 *, 0x94) = -1;
                var_r5_2 += 0x114;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    return 0;
}
