#include "types.h"

__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern s32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;

extern void *memcpy(...);
void fn_8_4131C(M2C_UNK * __restrict *arg0, s32 * __restrict arg1, M2C_UNK * __restrict **arg2, s32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *self = arg0;
    M2C_UNK *spC;
    s32 sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_5;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r5_2;
    M2C_UNK *var_r4;
    M2C_UNK *var_r6;
    M2C_UNK *var_r7;
    s32 *temp_r4_4;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_r3;
    s32 var_r6_2;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r5;
    u32 temp_r7;

    temp_r0 = 0xFU >> lbl_8_bss_30;
    if (temp_r0 == 0) {
        var_r3 = 0;
    } else {
        var_r3 = 0x1F - CLZ(temp_r0);
        if (var_r3 >= (s32) lbl_8_bss_34) {
            var_r3 = -1;
        }
    }
    if (var_r3 != -1) {
        temp_r6 = var_r3 * 4;
        var_r4 = (int *) (M2C_FIELD(lbl_8_bss_24 + temp_r6, M2C_UNK *, 0));
        if (var_r4 != NULL) {
            if ((u32) var_r4 >= (u32) (unsigned int) lbl_8_bss_10) {
                if ((u32) var_r4 >= (u32) ((unsigned int) lbl_8_bss_10 + lbl_8_bss_14)) {
                    goto block_8;
                }
                *(lbl_8_bss_24 + temp_r6) = M2C_FIELD(var_r4, M2C_UNK *, 0);
                goto block_30;
            }
block_8:
            fn_801F75F0((u32) &lbl_8_rodata_2A0, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            var_r6 = NULL;
        } else {
            goto block_10;
        }
    } else {
block_10:
        var_r6_2 = 0x10;
        var_r4 = lbl_8_bss_18;
        if (var_r3 != -1) {
            var_r6_2 = 1 << (lbl_8_bss_30 + (var_r3 + 1));
        }
        temp_r0_2 = var_r6_2 + 0x10;
        if (temp_r0_2 > (u32) lbl_8_bss_1C) {
            var_r7 = lbl_8_bss_28;
loop_25:
            if (var_r7 != NULL) {
  temp_r5 = (((temp_r6_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_2;
                 temp_r6_2 = M2C_FIELD(var_r7, s32 *, 8);
                if (temp_r5 == 0U) {
                    temp_r4 = M2C_FIELD(var_r7, M2C_UNK ***, 4);
                    if (temp_r4 != NULL) {
                        *temp_r4 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    }
                    temp_r4_2 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    if (temp_r4_2 != NULL) {
                        M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_28 == var_r7) {
                        lbl_8_bss_28 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    }
                    var_r4 = var_r7;
                } else if (temp_r5 > 0x10U) {
                    var_r4 = var_r7 + temp_r5;
                    M2C_FIELD(var_r7, s32 *, 8) = (s32) (temp_r6_2 - temp_r0_2);
                } else {
                    var_r7 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    goto loop_25;
                }
            }
            if (var_r7 == NULL) {
                fn_801F75F0((u32) &lbl_8_rodata_2D0, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
                var_r6 = NULL;
            } else {
                goto block_30;
            }
        } else {
  lbl_8_bss_1C = temp_r7;
             temp_r7 = lbl_8_bss_1C - temp_r0_2;
            lbl_8_bss_18 += temp_r0_2;
            if (temp_r7 < (u32) lbl_8_bss_20) {
                lbl_8_bss_20 = temp_r7;
            }
block_30:
            if (var_r3 == -1) {
                M2C_FIELD(var_r4, s32 *, 8) = 0x10;
            } else {
                M2C_FIELD(var_r4, s32 *, 8) = var_r3;
            }
            M2C_FIELD(var_r4, s32 *, 4) = 0;
            if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
            }
            var_r6 = var_r4 + 0x10;
            M2C_FIELD(var_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
            lbl_8_bss_2C = var_r4;
            M2C_FIELD(var_r4, s32 *, 0xC) = 0;
        }
    }
    temp_r4_3 = var_r6 + 8;
    sp8 = (int) (arg1 + 4);
    spC = var_r6;
    if (temp_r4_3 != NULL) {
        M2C_STRUCT_COPY(temp_r4_3, arg3, 8);
        temp_r4_4 = M2C_FIELD(temp_r4_3, s32 **, 4);
        if (temp_r4_4 != NULL) {
            *temp_r4_4 += 1;
        }
    }
    temp_r4_5 = *arg2;
    temp_r5_2 = spC;
    spC = NULL;
    M2C_FIELD(*temp_r4_5, M2C_UNK **, 4) = temp_r5_2;
    M2C_FIELD(temp_r5_2, M2C_UNK **, 0) = *temp_r4_5;
    *temp_r4_5 = temp_r5_2;
    M2C_FIELD(temp_r5_2, M2C_UNK ***, 4) = temp_r4_5;
    *arg1 += 1;
    *self = temp_r5_2;
}
