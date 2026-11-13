#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802B25B0;
extern "C" f32 lbl_80385AA8;
extern "C" s32 lbl_80385AF4;
extern "C" const f32 lbl_80385AF8;
extern "C" M2C_UNK lbl_80385D04;
extern "C" const f32 lbl_8038736C;
extern "C" const f32 lbl_80387370;
extern "C" f32 lbl_80387380;
extern "C" f32 lbl_80387398;
extern "C" const f32 lbl_8038739C;
extern "C" const f64 lbl_803873F0;
extern "C" const f64 lbl_803873F8;
extern "C" const f32 lbl_80387400;

extern "C" void fn_80036568(void) {
    f32 sp8;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    f32 temp_f4;
    f32 var_f4;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s16 var_r0;
    s16 var_r5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r7;
    s32 temp_r8;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r6;
    u32 *temp_r5;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_r5_2;
    u8 temp_r5_3;
    u8 temp_r8_2;

    var_r3 = &lbl_80385D04;
    var_r4 = &lbl_802B25B0;
    M2C_FIELD(&lbl_80385D04, s8 *, 0) = 0;
    M2C_FIELD(&lbl_80385D04, s8 *, 1) = 0;
    M2C_FIELD(&lbl_80385D04, s8 *, 2) = 0;
    M2C_FIELD(&lbl_80385D04, s8 *, 3) = 0;
    var_ctr = 0x10;
loop_1:
    temp_r5 = M2C_FIELD(var_r4, u32 **, 0);
    if (temp_r5 == NULL) {
        goto block_29;
    }
    if ((u32) temp_r5[0] != (u32) M2C_FIELD(var_r4, u32 *, 8)) {
        goto block_4;
    }
    if ((u32) *M2C_FIELD(var_r4, u32 **, 4) == (u32) M2C_FIELD(var_r4, u32 *, 0xC)) {
        goto block_5;
    }
block_4:
    M2C_FIELD(var_r4, u32 **, 4) = (unsigned int *) (NULL);
    M2C_FIELD(var_r4, u32 **, 0) = (unsigned int *) (NULL);
    M2C_FIELD(var_r4, u32 *, 0xC) = 0U;
    M2C_FIELD(var_r4, u32 *, 8) = 0U;
    M2C_FIELD(var_r4, s16 *, 0x12) = (s16) (lbl_8038736C * -lbl_80385AF8);
    M2C_FIELD(var_r4, s16 *, 0x16) = 0;
    M2C_FIELD(var_r4, s16 *, 0x14) = 0;
    M2C_FIELD(var_r4, u8 *, 0x10) = 6U;
    M2C_FIELD(var_r4, u8 *, 0x11) = 6U;
    M2C_FIELD(var_r4, s8 *, 0x1C) = 0;
    goto block_29;
block_5:
    M2C_FIELD(var_r4, s16 *, 0x12) = (s16) (M2C_FIELD(var_r4, s16 *, 0x12) + 1);
    if ((s16) M2C_FIELD(var_r4, s16 *, 0x12) <= 0xFF) {
        goto block_7;
    }
    M2C_FIELD(var_r4, s16 *, 0x12) = (s16) ((lbl_80387398 * (f32) lbl_80385AF4 * lbl_8038739C) + lbl_80387380);
block_7:
    var_r0 = M2C_FIELD(var_r4, s16 *, 0x14) - M2C_FIELD(var_r4, s16 *, 0x18);
    var_r5 = M2C_FIELD(var_r4, s16 *, 0x16) - M2C_FIELD(var_r4, s16 *, 0x1A);
    temp_r8 = (var_r0 * var_r0) + (var_r5 * var_r5);
    if (!((f32) temp_r8 > lbl_80387370)) {
        goto block_9;
    }
    temp_f4 = (f32) temp_r8;
    temp_f1 = __frsqrte(temp_f4);
    temp_f1_2 = lbl_803873F0 * temp_f1 * -(((f64) temp_f4 * (temp_f1 * temp_f1)) - lbl_803873F8);
    temp_f1_3 = lbl_803873F0 * temp_f1_2 * -(((f64) temp_f4 * (temp_f1_2 * temp_f1_2)) - lbl_803873F8);
    var_f4 = (f32) ((f64) temp_f4 * (lbl_803873F0 * temp_f1_3 * -(((f64) temp_f4 * (temp_f1_3 * temp_f1_3)) - lbl_803873F8)));
    goto block_25;
block_9:
    if (!((f32) temp_r8 < lbl_80387370)) {
        goto block_11;
    }
    var_f4 = lbl_80385AA8;
    goto block_25;
block_11:
    sp8 = (f32) temp_r8;
    temp_r7 = (*( s32 *)(void *)&(sp8)) & 0x7F800000;
    if (temp_r7 == 0x7F800000) {
        goto block_15;
    }
    if (temp_r7 >= 0x7F800000) {
        goto block_21;
    }
    if (temp_r7 == 0) {
        goto block_18;
    }
    goto block_21;
block_15:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_17;
    }
    var_r6 = 1;
    goto block_22;
block_17:
    var_r6 = 2;
    goto block_22;
block_18:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_20;
    }
    var_r6 = 5;
    goto block_22;
block_20:
    var_r6 = 3;
    goto block_22;
block_21:
    var_r6 = 4;
block_22:
    if (var_r6 != 1) {
        goto block_24;
    }
    var_f4 = lbl_80385AA8;
    goto block_25;
block_24:
    var_f4 = (f32) temp_r8;
block_25:
    if (!(var_f4 > lbl_80387400)) {
        goto block_27;
    }
    var_r0 = (s16) ((lbl_80387400 * (f32) var_r0) / var_f4);
    var_r5 = (s16) ((lbl_80387400 * (f32) var_r5) / var_f4);
    goto block_28;
block_27:
    M2C_FIELD(var_r4, s8 *, 0x1C) = 1;
block_28:
    M2C_FIELD(var_r4, s16 *, 0x18) = (s16) (M2C_FIELD(var_r4, s16 *, 0x18) + var_r0);
    M2C_FIELD(var_r4, s16 *, 0x1A) = (s16) (M2C_FIELD(var_r4, s16 *, 0x1A) + var_r5);
    temp_r8_2 = M2C_FIELD(var_r4, u8 *, 0x10);
    *((u8 *)&lbl_80385D04 + temp_r8_2) = *((u8 *)&lbl_80385D04 + temp_r8_2) | (1 << M2C_FIELD(var_r4, u8 *, 0x11));
block_29:
    var_r4 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
    var_ctr_2 = 2;
loop_31:
    temp_r5_2 = M2C_FIELD(var_r3, u8 *, 0);
    if (temp_r5_2 == 0) {
        goto block_33;
    }
    temp_r4 = (u8) ((u8) ((temp_r5_2 & 1) + ((temp_r5_2 >> 1U) & 1)) + ((temp_r5_2 >> 2U) & 1)) + ((temp_r5_2 >> 3U) & 1);
    temp_r0 = 1 - temp_r4;
    M2C_FIELD(var_r3, u8 *, 0) = (u8) (temp_r4 & ((temp_r0 - temp_r0) - (M2C_CARRY == 0)));
block_33:
    temp_r5_3 = M2C_FIELD(var_r3, u8 *, 1);
    if (!temp_r5_3) {
        goto block_35;
    }
    temp_r4_2 = (u8) ((u8) ((temp_r5_3 & 1) + ((temp_r5_3 >> 1U) & 1)) + ((temp_r5_3 >> 2U) & 1)) + ((temp_r5_3 >> 3U) & 1);
    temp_r0_2 = 1 - temp_r4_2;
    M2C_FIELD(var_r3, u8 *, 1) = (u8) (temp_r4_2 & ((temp_r0_2 - temp_r0_2) - !M2C_CARRY));
block_35:
    var_r3 = var_r3 + 1 + 1;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_31;
    }
    return;
}
