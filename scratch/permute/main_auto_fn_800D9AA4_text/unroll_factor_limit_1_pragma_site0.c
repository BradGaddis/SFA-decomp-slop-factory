#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *lbl_803861D8;
extern void *lbl_803861DC;
extern void *lbl_803861E0;
extern M2C_UNK ********lbl_803861E4;

extern void *memcpy(...);
void fn_800D9AA4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp10;
    f32 spC;
    f32 *var_r6_2;
    M2C_UNK ********var_r6;
    M2C_UNK ********var_r7_3;
    f32 sp8;
    f32 temp_f3;
    f32 temp_f6;
    f32 temp_f7;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 var_ctr;
    s32 var_ctr_3;
    s32 var_r6_3;
    s32 var_r7;
    s32 var_r7_2;
    u32 var_ctr_2;
    u32 var_ctr_4;
    u32 var_r0_2;
    u32 var_r5_2;
    u32 var_r5_3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 var_r0;
    void **var_r8;
    void *var_r5;
    void *var_r8_2;

    temp_r0 = M2C_FIELD(lbl_803861E0, u8 *, 0x77);
    var_r0 = temp_r0 == 2;
    if ((u8) (temp_r0 == 2) != 0) {
        temp_r0_2 = M2C_FIELD(M2C_FIELD(arg1, void **, 8), u8 *, 4);
        if (temp_r0_2 != 0) {
            var_r7 = M2C_FIELD(arg1 + 8 + temp_r0_2, M2C_UNK *, 0);
        } else {
            var_r7 = 0;
        }
        var_r0 = var_r7 != 0;
    }
    var_r0_2 = (u32) (-(s32) var_r0 | var_r0) >> 0x1FU;
    if (var_r0_2 != 0) {
        var_r0_2 = M2C_FIELD(lbl_803861D8, u8 *, 0x1A8) == 0;
    }
    if ((u8) var_r0_2 != 0) {
        temp_r0_3 = M2C_FIELD(M2C_FIELD(arg1, void **, 8), u8 *, 4);
        if (temp_r0_3 != 0) {
            var_r8 = (void **) (M2C_FIELD(arg1 + 8 + temp_r0_3, M2C_UNK *, 0));
        } else {
            var_r8 = NULL;
        }
        temp_r0_4 = M2C_FIELD(*var_r8, u8 *, 7);
        if (temp_r0_4 != 0) {
            var_r8_2 = var_r8 + temp_r0_4;
        } else {
            var_r8_2 = NULL;
        }
        temp_r7 = M2C_FIELD(lbl_803861E0, u8 *, 0x70) + 1;
        var_r7_2 = (arg2 + *(arg1 + ((u8 *) M2C_FIELD((u32) lbl_803861DC, u8 ***, 0x55) + 8))) % temp_r7;
        if (temp_r7 <= 2) {
            var_r5 = (void *) (arg1 + (M2C_FIELD(lbl_803861DC, u8 *, 0x56) + (var_r7_2 * 0xC)));
        } else {
            var_r5_2 = (u32) var_r7_2 / 11U;
            var_r6 = lbl_803861E4;
            if (var_r7_2 >= 0xB) {
                temp_r4 = (u32) var_r7_2 / 88;
                temp_r0_5 = var_r5_2 * -0xB;
                var_ctr = temp_r4;
                if (temp_r4 != 0) {
                    do {
                        var_r6 = (int ********) (********var_r6);
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    var_r5_2 &= 7;
                    if (var_r5_2 != 0) {
                        goto block_20;
                    }
                } else {
block_20:
                    var_ctr_2 = var_r5_2;
                    do {
                        var_r6 = (M2C_UNK ********) *var_r6;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
                var_r7_2 += temp_r0_5;
            }
            var_r5 = var_r6 + ((var_r7_2 * 0xC) + 4);
        }
        temp_f3 = M2C_FIELD(var_r5, f32 *, 4);
        var_r6_2 = &sp8;
        temp_f6 = M2C_FIELD(var_r5, f32 *, 0);
        temp_f7 = M2C_FIELD(var_r5, f32 *, 8);
        sp10 = M2C_FIELD(var_r8_2, f32 *, 0x2C) + ((temp_f7 * M2C_FIELD(var_r8_2, f32 *, 0x20)) + ((temp_f6 * M2C_FIELD(var_r8_2, f32 *, 8)) + (temp_f3 * M2C_FIELD(var_r8_2, f32 *, 0x14))));
        sp8 = M2C_FIELD(var_r8_2, f32 *, 0x24) + ((temp_f7 * M2C_FIELD(var_r8_2, f32 *, 0x18)) + ((temp_f6 * M2C_FIELD(var_r8_2, f32 *, 0)) + (temp_f3 * M2C_FIELD(var_r8_2, f32 *, 0xC))));
        spC = M2C_FIELD(var_r8_2, f32 *, 0x28) + ((temp_f7 * M2C_FIELD(var_r8_2, f32 *, 0x1C)) + ((temp_f6 * M2C_FIELD(var_r8_2, f32 *, 4)) + (temp_f3 * M2C_FIELD(var_r8_2, f32 *, 0x10))));
    } else {
  var_r6_3 = (arg2 + *(arg1 + ((u8 *) M2C_FIELD((u32) lbl_803861DC, u8 ***, 0x55) + 8))) % temp_r7_2;
         temp_r7_2 = M2C_FIELD(lbl_803861E0, u8 *, 0x70) + 1;
        if (temp_r7_2 <= 2) {
            var_r6_2 = (float *) (arg1 + (M2C_FIELD(lbl_803861DC, u8 *, 0x56) + (var_r6_3 * 0xC)));
        } else {
            var_r5_3 = (u32) var_r6_3 / 11U;
            var_r7_3 = lbl_803861E4;
            if (var_r6_3 >= 0xB) {
                temp_r4_2 = (u32) var_r6_3 / 88;
                temp_r0_6 = var_r5_3 * -0xB;
                var_ctr_3 = temp_r4_2;
                if (temp_r4_2 != 0) {
                    do {
                        var_r7_3 = (int ********) (********var_r7_3);
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                    var_r5_3 &= 7;
                    if (var_r5_3 != 0) {
                        goto block_31;
                    }
                } else {
block_31:
                    var_ctr_4 = var_r5_3;
                    do {
                        var_r7_3 = (M2C_UNK ********) *var_r7_3;
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                }
                var_r6_3 += temp_r0_6;
            }
            var_r6_2 = (float *) (var_r7_3 + ((var_r6_3 * 0xC) + 4));
        }
    }
    M2C_STRUCT_COPY(arg0, var_r6_2, 0xC);
}
