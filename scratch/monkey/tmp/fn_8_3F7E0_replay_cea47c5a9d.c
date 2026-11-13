#include "types.h"

extern f32 fn_8_49C7C();                              /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
extern M2C_UNK **lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B50;

void fn_8_3F7E0(void *arg0, u8 *arg1, u32 arg2, void *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *sp10;
    u32 spC;
    u32 sp8;
    M2C_UNK **temp_r4_10;
    M2C_UNK **temp_r4_13;
    M2C_UNK **temp_r4_15;
    M2C_UNK **temp_r4_6;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r3_11;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_9;
    M2C_UNK *temp_r4_11;
    M2C_UNK *temp_r4_14;
    M2C_UNK *temp_r4_16;
    M2C_UNK *temp_r4_7;
    M2C_UNK *var_r3;
    M2C_UNK *var_r3_3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r6_5;
    M2C_UNK *var_r8_3;
    f32 temp_f1;
    s32 *temp_r4_12;
    s32 *temp_r4_2;
    s32 *temp_r4_3;
    s32 *temp_r4_4;
    s32 *temp_r4_5;
    s32 *temp_r4_8;
    s32 *temp_r4_9;
    s32 *temp_r5_3;
    s32 *temp_r5_4;
    s32 *temp_r6_4;
    s32 *temp_r7_4;
    s32 *temp_r7_5;
    s32 temp_cr0_eq;
    s32 temp_cr0_gt;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r5_2;
    s32 temp_r5_5;
    s32 temp_r6;
    s32 temp_r7_3;
    s32 var_ctr_2;
    s32 var_r3_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_6;
    s32 var_r7_3;
    s32 var_r8;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r26;
    u32 temp_r3_10;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r6_2;
    u32 temp_r6_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_6;
    u32 temp_r8;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_ctr_6;
    u32 var_ctr_7;
    u32 var_r0;
    u32 var_r27_2;
    u32 var_r30;
    void **temp_r3_4;
    void **temp_r3_6;
    u8 *var_r27;
    u8 *var_r28;
    u8 *var_r28_2;
    u8 *var_r31;
    u8 *var_r5_2;
    u8 *var_r6_2;
    u8 *var_r7_2;
    u8 *var_r8_2;

    var_r30 = arg2;
    var_r31 = arg3;
    if (var_r30 == 0) {
        goto block_184;
    }
    var_r8 = lbl_8_bss_30;
    var_r6 = 0;
    var_r7 = lbl_8_bss_24;
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 <= 0U) {
        goto block_6;
    }
loop_2:
    var_r3 = *var_r7;
    var_r5 = 0;
    goto loop_4;
block_3:
    var_r3 = *var_r3;
    var_r5 += 1;
loop_4:
    if (var_r3 != NULL) {
        goto block_3;
    }
    var_r7 += 4;
    temp_r3 = 1 << (var_r8 + 1);
    var_r8 += 1;
    var_r6 += (temp_r3 + 0x10) * var_r5;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_2;
    }
block_6:
    temp_r26 = var_r6 + lbl_8_bss_1C;
    if (var_r30 > temp_r26) {
        goto block_8;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 4) <= (u32) (temp_r26 - var_r30)) {
        goto block_9;
    }
block_8:
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    abort();
block_9:
    temp_r5 = M2C_FIELD(arg0, u32 *, 4);
    temp_r4 = temp_r5 + var_r30;
    if (temp_r4 > (u32) M2C_FIELD(arg0, u32 *, 0)) {
        goto block_98;
    }
    var_r27 = M2C_FIELD(arg0, M2C_UNK **, 8) + (temp_r5 * 8);
    temp_r6 = (s32) (var_r27 - arg1) / 8;
    temp_cr0_gt = var_r30 > (u32) temp_r6;
    if (temp_cr0_gt == 0) {
        goto block_22;
    }
    var_r5_2 = var_r27;
    var_ctr_2 = var_r30 - temp_r6;
    if (temp_cr0_gt == 0) {
        goto block_16;
    }
loop_12:
    if (var_r5_2 == NULL) {
        goto block_15;
    }
    M2C_FIELD(var_r5_2, M2C_UNK **, 0) = (M2C_UNK *) M2C_FIELD(var_r31, M2C_UNK **, 0);
    M2C_FIELD(var_r5_2, s32 **, 4) = (s32 *) M2C_FIELD(var_r31, s32 **, 4);
    temp_r4_2 = M2C_FIELD(var_r5_2, s32 **, 4);
    if (temp_r4_2 == NULL) {
        goto block_15;
    }
    *temp_r4_2 += 1;
block_15:
    var_r5_2 += 8;
    var_r30 -= 1;
    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_12;
    }
block_16:
    var_r6_2 = arg1;
    var_ctr_3 = (u32) ((var_r27 + 7) - arg1) >> 3U;
    if (arg1 >= var_r27) {
        goto block_63;
    }
loop_17:
    if (var_r5_2 == NULL) {
        goto block_20;
    }
    M2C_FIELD(var_r5_2, s32 *, 0) = (s32) M2C_FIELD(var_r6_2, s32 *, 0);
    M2C_FIELD(var_r5_2, s32 **, 4) = (s32 *) M2C_FIELD(var_r6_2, s32 **, 4);
    temp_r4_3 = M2C_FIELD(var_r5_2, s32 **, 4);
    if (temp_r4_3 == NULL) {
        goto block_20;
    }
    *temp_r4_3 += 1;
block_20:
    var_r6_2 += 8;
    var_r5_2 += 8;
    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_17;
    }
    goto block_63;
block_22:
    temp_r5_2 = var_r30 * 8;
    var_r7_2 = var_r27 - temp_r5_2;
    var_r8_2 = var_r27;
    var_ctr_4 = (u32) ((var_r27 + 7) - var_r7_2) >> 3U;
    if (var_r7_2 >= var_r27) {
        goto block_27;
    }
loop_23:
    if (var_r8_2 == NULL) {
        goto block_26;
    }
    M2C_FIELD(var_r8_2, s32 *, 0) = (s32) M2C_FIELD(var_r7_2, s32 *, 0);
    M2C_FIELD(var_r8_2, s32 **, 4) = (s32 *) M2C_FIELD(var_r7_2, s32 **, 4);
    temp_r4_4 = M2C_FIELD(var_r8_2, s32 **, 4);
    if (temp_r4_4 == NULL) {
        goto block_26;
    }
    *temp_r4_4 += 1;
block_26:
    var_r7_2 += 8;
    var_r8_2 += 8;
    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_23;
    }
block_27:
    temp_r3_2 = (temp_r6 - var_r30) * 8;
    if ((u32) (var_r27 - temp_r3_2) > var_r31) {
        goto block_30;
    }
    if (var_r31 >= var_r27) {
        goto block_30;
    }
    var_r31 += temp_r5_2;
block_30:
    var_r28 = arg1 + temp_r3_2;
    goto loop_62;
block_31:
    var_r28 -= 8;
    var_r27 -= 8;
    if (var_r27 == var_r28) {
        goto loop_62;
    }
    temp_r4_5 = M2C_FIELD(var_r27, s32 **, 4);
    if (temp_r4_5 == NULL) {
        goto block_60;
    }
    temp_r0 = *temp_r4_5 - 1;
    *temp_r4_5 = temp_r0;
    if (temp_r0 != 0) {
        goto block_59;
    }
    temp_r5_3 = M2C_FIELD(var_r27, s32 **, 4);
    if (temp_r5_3 == NULL) {
        goto block_57;
    }
    temp_r3_3 = temp_r5_3 - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_37;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_57;
block_37:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_39;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_57;
block_39:
    if (temp_r5_3 < (u32) lbl_8_bss_10) {
        goto block_41;
    }
    if (temp_r5_3 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_42;
    }
block_41:
    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_57;
block_42:
    temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
    if (temp_r4_6 == NULL) {
        goto block_44;
    }
    *temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_44:
    temp_r4_7 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
    if (temp_r4_7 == NULL) {
        goto block_46;
    }
    M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
block_46:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_3) {
        goto block_48;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_48:
    temp_r7 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_3 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_50;
    }
    var_r6_3 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_50:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6_3)) {
        goto block_52;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_3;
    goto block_57;
block_52:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_56;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_55;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
block_55:
    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_57;
block_56:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_24[temp_r7];
    lbl_8_bss_24[M2C_FIELD(temp_r3_3, u32 *, 8)] = (M2C_UNK *) temp_r3_3;
block_57:
    temp_r3_4 = M2C_FIELD(var_r27, void ***, 0);
    if (temp_r3_4 == NULL) {
        goto block_59;
    }
    M2C_FIELD(*temp_r3_4, M2C_UNK (**)(M2C_UNK), 8)(1);
block_59:
    M2C_FIELD(var_r27, s32 **, 4) = NULL;
    M2C_FIELD(var_r27, void ***, 0) = NULL;
block_60:
    M2C_FIELD(var_r27, void ***, 0) = (void **) M2C_FIELD(var_r28, void ***, 0);
    M2C_FIELD(var_r27, s32 **, 4) = (s32 *) M2C_FIELD(var_r28, s32 **, 4);
    temp_r4_8 = M2C_FIELD(var_r27, s32 **, 4);
    if (temp_r4_8 == NULL) {
        goto loop_62;
    }
    *temp_r4_8 += 1;
loop_62:
    if (var_r28 > arg1) {
        goto block_31;
    }
block_63:
    var_r28_2 = arg1;
    goto loop_96;
block_64:
    if (var_r28_2 == var_r31) {
        goto block_95;
    }
    temp_r4_9 = M2C_FIELD(var_r28_2, s32 **, 4);
    if (temp_r4_9 == NULL) {
        goto block_93;
    }
    temp_r0_2 = *temp_r4_9 - 1;
    *temp_r4_9 = temp_r0_2;
    if (temp_r0_2 != 0) {
        goto block_92;
    }
    temp_r5_4 = M2C_FIELD(var_r28_2, s32 **, 4);
    if (temp_r5_4 == NULL) {
        goto block_90;
    }
    temp_r3_5 = temp_r5_4 - 0x10;
    if (!((s32) temp_r3_5 & 0xF)) {
        goto block_70;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_90;
block_70:
    if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) == 0) {
        goto block_72;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_90;
block_72:
    if (temp_r5_4 < (u32) lbl_8_bss_10) {
        goto block_74;
    }
    if (temp_r5_4 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_75;
    }
block_74:
    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_90;
block_75:
    temp_r4_10 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
    if (temp_r4_10 == NULL) {
        goto block_77;
    }
    *temp_r4_10 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_77:
    temp_r4_11 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
    if (temp_r4_11 == NULL) {
        goto block_79;
    }
    M2C_FIELD(temp_r4_11, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
block_79:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_5) {
        goto block_81;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_81:
    temp_r7_2 = M2C_FIELD(temp_r3_5, u32 *, 8);
    var_r6_4 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_83;
    }
    var_r6_4 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_83:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_5 + var_r6_4)) {
        goto block_85;
    }
    lbl_8_bss_18 = temp_r3_5;
    lbl_8_bss_1C += var_r6_4;
    goto block_90;
block_85:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_89;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_88;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
block_88:
    M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_5;
    goto block_90;
block_89:
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_24[temp_r7_2];
    lbl_8_bss_24[M2C_FIELD(temp_r3_5, u32 *, 8)] = (M2C_UNK *) temp_r3_5;
block_90:
    temp_r3_6 = M2C_FIELD(var_r28_2, void ***, 0);
    if (temp_r3_6 == NULL) {
        goto block_92;
    }
    M2C_FIELD(*temp_r3_6, M2C_UNK (**)(M2C_UNK), 8)(1);
block_92:
    M2C_FIELD(var_r28_2, s32 **, 4) = NULL;
    M2C_FIELD(var_r28_2, void ***, 0) = NULL;
block_93:
    M2C_FIELD(var_r28_2, void ***, 0) = (void **) M2C_FIELD(var_r31, void ***, 0);
    M2C_FIELD(var_r28_2, s32 **, 4) = (s32 *) M2C_FIELD(var_r31, s32 **, 4);
    temp_r4_12 = M2C_FIELD(var_r28_2, s32 **, 4);
    if (temp_r4_12 == NULL) {
        goto block_95;
    }
    *temp_r4_12 += 1;
block_95:
    var_r28_2 += 8;
    var_r30 -= 1;
loop_96:
    if (var_r30 != 0) {
        goto block_64;
    }
    return;
block_98:
    var_r0 = 1;
    sp8 = 0;
    spC = 0;
    sp10 = NULL;
    temp_r3_7 = M2C_FIELD(arg0, u32 *, 0);
    if (temp_r3_7 == 0) {
        goto block_100;
    }
    var_r0 = temp_r3_7;
block_100:
    var_r27_2 = var_r0;
    goto loop_104;
block_101:
    if (var_r27_2 >= (u32) (temp_r26 >> 1U)) {
        goto block_103;
    }
    var_r27_2 *= 2;
    goto loop_104;
block_103:
    var_r27_2 = temp_r26;
loop_104:
    if (temp_r4 > var_r27_2) {
        goto block_101;
    }
    temp_r5_5 = var_r27_2 * 8;
    if (temp_r5_5 != 0) {
        goto block_107;
    }
    fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_5 = NULL;
    goto block_143;
block_107:
    temp_r0_3 = (u32) (temp_r5_5 - 1) >> lbl_8_bss_30;
    if (temp_r0_3 != 0) {
        goto block_109;
    }
    var_r3_2 = 0;
    goto block_111;
block_109:
    var_r3_2 = 0x1F - CLZ(temp_r0_3);
    if (var_r3_2 < (s32) lbl_8_bss_34) {
        goto block_111;
    }
    var_r3_2 = -1;
block_111:
    if (var_r3_2 == -1) {
        goto block_117;
    }
    var_r4 = lbl_8_bss_24[var_r3_2];
    if (var_r4 == NULL) {
        goto block_117;
    }
    if (var_r4 < (u32) lbl_8_bss_10) {
        goto block_115;
    }
    if (var_r4 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_116;
    }
block_115:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_5 = NULL;
    goto block_143;
block_116:
    lbl_8_bss_24[var_r3_2] = *var_r4;
    goto block_137;
block_117:
    var_r4 = (M2C_UNK *) lbl_8_bss_18;
    var_r7_3 = 1 << (lbl_8_bss_30 + (var_r3_2 + 1));
    if (var_r3_2 != -1) {
        goto block_119;
    }
    var_r7_3 = (temp_r5_5 + 0xF) & 0xFFFFFFF0;
block_119:
    temp_r0_4 = var_r7_3 + 0x10;
    if (temp_r0_4 <= (u32) lbl_8_bss_1C) {
        goto block_135;
    }
    var_r8_3 = lbl_8_bss_28;
    goto loop_132;
block_121:
    temp_r7_3 = M2C_FIELD(var_r8_3, s32 *, 8);
    temp_r6_2 = (((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_4;
    if (temp_r6_2 != 0U) {
        goto block_129;
    }
    temp_r4_13 = M2C_FIELD(var_r8_3, M2C_UNK ***, 4);
    if (temp_r4_13 == NULL) {
        goto block_124;
    }
    *temp_r4_13 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
block_124:
    temp_r4_14 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
    if (temp_r4_14 == NULL) {
        goto block_126;
    }
    M2C_FIELD(temp_r4_14, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_3, M2C_UNK ***, 4);
block_126:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r8_3) {
        goto block_128;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
block_128:
    var_r4 = (M2C_UNK *) var_r8_3;
    goto block_133;
block_129:
    if (temp_r6_2 <= 0x10U) {
        goto block_131;
    }
    var_r4 = var_r8_3 + temp_r6_2;
    M2C_FIELD(var_r8_3, s32 *, 8) = (s32) (temp_r7_3 - temp_r0_4);
    goto block_133;
block_131:
    var_r8_3 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
loop_132:
    if (var_r8_3 != NULL) {
        goto block_121;
    }
block_133:
    if (var_r8_3 != NULL) {
        goto block_137;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_5 = NULL;
    goto block_143;
block_135:
    temp_r8 = lbl_8_bss_1C - temp_r0_4;
    lbl_8_bss_1C = temp_r8;
    lbl_8_bss_18 += temp_r0_4;
    if (temp_r8 >= (u32) lbl_8_bss_20) {
        goto block_137;
    }
    lbl_8_bss_20 = temp_r8;
block_137:
    if (var_r3_2 != -1) {
        goto block_139;
    }
    M2C_FIELD(var_r4, s32 *, 8) = temp_r5_5;
    goto block_140;
block_139:
    M2C_FIELD(var_r4, s32 *, 8) = var_r3_2;
block_140:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_142;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
block_142:
    var_r6_5 = var_r4 + 0x10;
    M2C_FIELD(var_r4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
    lbl_8_bss_2C = (M2C_UNK *) var_r4;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_143:
    sp10 = var_r6_5;
    var_r3_3 = var_r6_5;
    sp8 = var_r27_2;
    var_r4_2 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_r6_3 = var_r4_2 + (M2C_FIELD(arg0, u32 *, 4) * 8);
    var_ctr_5 = (u32) ((arg1 + 7) - var_r4_2) >> 3U;
    if (var_r4_2 >= arg1) {
        goto block_148;
    }
loop_144:
    if (var_r3_3 == NULL) {
        goto block_147;
    }
    M2C_FIELD(var_r3_3, M2C_UNK **, 0) = M2C_FIELD(var_r4_2, M2C_UNK **, 0);
    M2C_FIELD(var_r3_3, s32 **, 4) = (s32 *) M2C_FIELD(var_r4_2, s32 **, 4);
    temp_r7_4 = M2C_FIELD(var_r3_3, s32 **, 4);
    if (temp_r7_4 == NULL) {
        goto block_147;
    }
    *temp_r7_4 += 1;
block_147:
    var_r4_2 += 8;
    var_r3_3 += 8;
    spC += 1;
    var_ctr_5 -= 1;
    if (var_ctr_5 != 0) {
        goto loop_144;
    }
block_148:
    var_ctr_6 = var_r30;
    if (var_r30 == 0) {
        goto block_153;
    }
loop_149:
    if (var_r3_3 == NULL) {
        goto block_152;
    }
    M2C_FIELD(var_r3_3, M2C_UNK **, 0) = M2C_FIELD(var_r31, M2C_UNK **, 0);
    M2C_FIELD(var_r3_3, s32 **, 4) = (s32 *) M2C_FIELD(var_r31, s32 **, 4);
    temp_r7_5 = M2C_FIELD(var_r3_3, s32 **, 4);
    if (temp_r7_5 == NULL) {
        goto block_152;
    }
    *temp_r7_5 += 1;
block_152:
    var_r3_3 += 8;
    spC += 1;
    var_ctr_6 -= 1;
    if (var_ctr_6 != 0) {
        goto loop_149;
    }
block_153:
    var_ctr_7 = (u32) ((temp_r6_3 + 7) - var_r4_2) >> 3U;
    if (var_r4_2 >= temp_r6_3) {
        goto block_158;
    }
loop_154:
    if (var_r3_3 == NULL) {
        goto block_157;
    }
    M2C_FIELD(var_r3_3, M2C_UNK **, 0) = M2C_FIELD(var_r4_2, M2C_UNK **, 0);
    M2C_FIELD(var_r3_3, s32 **, 4) = (s32 *) M2C_FIELD(var_r4_2, s32 **, 4);
    temp_r6_4 = M2C_FIELD(var_r3_3, s32 **, 4);
    if (temp_r6_4 == NULL) {
        goto block_157;
    }
    *temp_r6_4 += 1;
block_157:
    var_r4_2 += 8;
    var_r3_3 += 8;
    spC += 1;
    var_ctr_7 -= 1;
    if (var_ctr_7 != 0) {
        goto loop_154;
    }
block_158:
    if (&sp8 == arg0) {
        goto block_160;
    }
    temp_r3_8 = sp8;
    sp8 = M2C_FIELD(arg0, u32 *, 0);
    M2C_FIELD(arg0, u32 *, 0) = temp_r3_8;
    temp_r3_9 = sp10;
    sp10 = M2C_FIELD(arg0, M2C_UNK **, 8);
    M2C_FIELD(arg0, M2C_UNK **, 8) = temp_r3_9;
    temp_r3_10 = spC;
    spC = M2C_FIELD(arg0, u32 *, 4);
    M2C_FIELD(arg0, u32 *, 4) = temp_r3_10;
block_160:
    temp_f1 = fn_8_49C7C(&sp8);
    temp_cr0_eq = sp10 == NULL;
    if (temp_cr0_eq != 0) {
        goto block_184;
    }
    if (temp_cr0_eq != 0) {
        goto block_184;
    }
    temp_r3_11 = sp10 - 0x10;
    if (!((s32) temp_r3_11 & 0xF)) {
        goto block_164;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_164:
    if ((s32) M2C_FIELD(temp_r3_11, s32 *, 0xC) == 0) {
        goto block_166;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_166:
    if (sp10 < (u32) lbl_8_bss_10) {
        goto block_168;
    }
    if (sp10 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_169;
    }
block_168:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_169:
    temp_r4_15 = M2C_FIELD(temp_r3_11, M2C_UNK ***, 4);
    if (temp_r4_15 == NULL) {
        goto block_171;
    }
    *temp_r4_15 = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
block_171:
    temp_r4_16 = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
    if (temp_r4_16 == NULL) {
        goto block_173;
    }
    M2C_FIELD(temp_r4_16, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_11, M2C_UNK ***, 4);
block_173:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_11) {
        goto block_175;
    }
    lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
block_175:
    temp_r7_6 = M2C_FIELD(temp_r3_11, u32 *, 8);
    var_r6_6 = (1 << (temp_r7_6 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_6 < (u32) lbl_8_bss_34) {
        goto block_177;
    }
    var_r6_6 = ((temp_r7_6 + 0xF) & 0xFFFFFFF0) + 0x10;
block_177:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_11 + var_r6_6)) {
        goto block_179;
    }
    lbl_8_bss_18 = (M2C_UNK *) temp_r3_11;
    lbl_8_bss_1C += var_r6_6;
    return;
block_179:
    if (temp_r7_6 < (u32) lbl_8_bss_34) {
        goto block_183;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_182;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = (M2C_UNK *) temp_r3_11;
block_182:
    M2C_FIELD(temp_r3_11, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_11, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (M2C_UNK *) temp_r3_11;
    return;
block_183:
    M2C_FIELD(temp_r3_11, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_6];
    lbl_8_bss_24[M2C_FIELD(temp_r3_11, u32 *, 8)] = temp_r3_11;
block_184:
    return;
}