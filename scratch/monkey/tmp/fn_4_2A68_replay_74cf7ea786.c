#include "types.h"

extern M2C_UNK memset();       /* extern */
__declspec(section ".data") extern f32 lbl_4_rodata_118;
__declspec(section ".data") extern f32 lbl_4_rodata_120;
extern f32 lbl_80385B08;

void fn_4_2A68(u8 *arg0) {
    s32 **var_r29;
    s32 **var_r30;
    s32 **var_r3_2;
    s32 *temp_r4;
    s32 *var_r26;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r28;
    s32 var_r29_2;
    s32 var_r31;
    s32 var_r4;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;
    u16 temp_r25;
    u32 *var_r25;
    u32 *var_r3;
    void *temp_r5;
    u8 *var_r31_2;
    u8 *var_r3_3;

    var_r28 = 0;
    memset((s32 *(*)[]) &sp8[0], 0, 0x30);
    var_r30 = &sp8[0];
    var_r26 = M2C_FIELD(arg0, s32 **, 0x18);
    temp_r25 = M2C_FIELD(arg0, u16 *, 8);
    var_r29 = var_r30;
    var_r31 = 0;
    goto loop_5;
block_1:
    if (!(M2C_FIELD(var_r26, u8 *, 5) & 0x10)) {
        goto block_4;
    }
    if (fn_8003AE70(var_r26) == 0) {
        goto block_4;
    }
    var_r28 += 1;
    *var_r29 = var_r26;
    var_r29 += 4;
    if (var_r28 >= 0xC) {
        goto block_6;
    }
block_4:
    fn_8003C9F8(var_r26);
    var_r26 = M2C_ERROR(/* Read from unset register $r3 */);
    var_r31 += 1;
loop_5:
    if (var_r31 < (s32) temp_r25) {
        goto block_1;
    }
block_6:
    var_r29_2 = 0;
    var_r31_2 = arg0;
loop_7:
    var_r3 = M2C_FIELD(var_r31_2, u32 **, 0x38);
    if (var_r3 == NULL) {
        goto block_10;
    }
    if ((u32) *var_r3 != (u32) M2C_FIELD(var_r31_2, u32 *, 0x3C)) {
        goto block_10;
    }
    goto block_11;
block_10:
    var_r3 = NULL;
block_11:
    var_r25 = var_r3;
    if (var_r3 == NULL) {
        goto block_20;
    }
    if (fn_8003AE70(var_r3) == 0) {
        goto block_19;
    }
    var_r3_2 = var_r30;
    var_r4 = 0;
    var_ctr = var_r28;
    if (var_r28 <= 0) {
        goto block_17;
    }
loop_14:
    if ((s32 *) *var_r3_2 != var_r25) {
        goto block_16;
    }
    (&sp8[0])[var_r4] = NULL;
    goto block_17;
block_16:
    var_r3_2 += 4;
    var_r4 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_14;
    }
block_17:
    M2C_FIELD(var_r31_2, f32 *, 0x40) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0x40) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(var_r31_2, f32 *, 0x40) != lbl_4_rodata_118) {
        goto block_20;
    }
    M2C_FIELD(var_r25, s8 *, 0xF9) = 1;
    var_r25 = NULL;
    goto block_20;
block_19:
    var_r25 = NULL;
block_20:
    if (var_r25 != NULL) {
        goto block_23;
    }
    M2C_FIELD(var_r31_2, u32 **, 0x38) = NULL;
block_23:
    var_r29_2 += 1;
    var_r31_2 += 0xC;
    if (var_r29_2 < 8) {
        goto loop_7;
    }
    var_r7 = 0;
    var_r6 = 0;
    goto loop_33;
block_25:
    temp_r4 = *var_r30;
    if (temp_r4 == NULL) {
        goto block_32;
    }
    var_r8 = var_r7;
    var_r3_3 = arg0 + (var_r7 * 0xC);
    var_ctr_2 = 8 - var_r7;
    if (var_r7 >= 8) {
        goto block_32;
    }
loop_27:
    if ((u32) M2C_FIELD(var_r3_3, u32 *, 0x38) != 0U) {
        goto block_31;
    }
    temp_r5 = arg0 + (var_r8 * 0xC);
    M2C_FIELD(temp_r5, s32 **, 0x38) = temp_r4;
    if (temp_r4 == NULL) {
        goto block_30;
    }
    M2C_FIELD(temp_r5, s32 *, 0x3C) = (s32) *temp_r4;
block_30:
    var_r7 = var_r8 + 1;
    M2C_FIELD(temp_r5, f32 *, 0x40) = (f32) lbl_4_rodata_120;
    goto block_32;
block_31:
    var_r3_3 += 0xC;
    var_r8 += 1;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_27;
    }
block_32:
    var_r30 += 4;
    var_r6 += 1;
loop_33:
    if (var_r6 < var_r28) {
        goto block_25;
    }
    return;
}