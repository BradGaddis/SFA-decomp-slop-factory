#include "types.h"

extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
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
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B70;

void fn_8_3C03C(void *arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_4;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r29;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_5;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5_2;
    M2C_UNK *var_r6_2;
    M2C_UNK *var_r6_3;
    M2C_UNK *var_r8_2;
    s32 temp_r0_3;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r7;
    s32 var_r3_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_4;
    s32 var_r7_2;
    s32 var_r8;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r11;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_r3_3;

    if (arg1 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
        goto block_77;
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
    if (arg1 <= (u32) (var_r6 + lbl_8_bss_1C)) {
        goto block_8;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B70, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    abort();
block_8:
    temp_r5 = arg1 * 4;
    temp_r29 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if (temp_r5 != 0) {
        goto block_10;
    }
    fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_2 = NULL;
    goto block_46;
block_10:
    temp_r0 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_12;
    }
    var_r3_2 = 0;
    goto block_14;
block_12:
    var_r3_2 = 0x1F - CLZ(temp_r0);
    if (var_r3_2 < (s32) lbl_8_bss_34) {
        goto block_14;
    }
    var_r3_2 = -1;
block_14:
    if (var_r3_2 == -1) {
        goto block_20;
    }
    var_r4 = lbl_8_bss_24[var_r3_2];
    if (var_r4 == NULL) {
        goto block_20;
    }
    if (var_r4 < (u32) lbl_8_bss_10) {
        goto block_18;
    }
    if (var_r4 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_19;
    }
block_18:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_2 = NULL;
    goto block_46;
block_19:
    lbl_8_bss_24[var_r3_2] = *var_r4;
    goto block_40;
block_20:
    var_r4 = (M2C_UNK *) lbl_8_bss_18;
    var_r7_2 = 1 << (lbl_8_bss_30 + (var_r3_2 + 1));
    if (var_r3_2 != -1) {
        goto block_22;
    }
    var_r7_2 = (temp_r5 + 0xF) & 0xFFFFFFF0;
block_22:
    temp_r11 = var_r7_2 + 0x10;
    if (temp_r11 <= (u32) lbl_8_bss_1C) {
        goto block_38;
    }
    var_r8_2 = lbl_8_bss_28;
    goto loop_35;
block_24:
    temp_r7 = M2C_FIELD(var_r8_2, s32 *, 8);
    temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r11;
    if (temp_r6 != 0U) {
        goto block_32;
    }
    temp_r4 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_27;
    }
    *temp_r4 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_27:
    temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_29;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
block_29:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r8_2) {
        goto block_31;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_31:
    var_r4 = (M2C_UNK *) var_r8_2;
    goto block_36;
block_32:
    if (temp_r6 <= 0x10U) {
        goto block_34;
    }
    var_r4 = var_r8_2 + temp_r6;
    M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7 - temp_r11);
    goto block_36;
block_34:
    var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
loop_35:
    if (var_r8_2 != NULL) {
        goto block_24;
    }
block_36:
    if (var_r8_2 != NULL) {
        goto block_40;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_2 = NULL;
    goto block_46;
block_38:
    temp_r7_2 = lbl_8_bss_1C - temp_r11;
    lbl_8_bss_1C = temp_r7_2;
    lbl_8_bss_18 += temp_r11;
    if (temp_r7_2 >= (u32) lbl_8_bss_20) {
        goto block_40;
    }
    lbl_8_bss_20 = temp_r7_2;
block_40:
    if (var_r3_2 != -1) {
        goto block_42;
    }
    M2C_FIELD(var_r4, s32 *, 8) = temp_r5;
    goto block_43;
block_42:
    M2C_FIELD(var_r4, s32 *, 8) = var_r3_2;
block_43:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_45;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
block_45:
    var_r6_2 = var_r4 + 0x10;
    M2C_FIELD(var_r4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
    lbl_8_bss_2C = (M2C_UNK *) var_r4;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_46:
    M2C_FIELD(arg0, M2C_UNK **, 8) = var_r6_2;
    if (temp_r29 == NULL) {
        goto block_76;
    }
    var_r5_2 = temp_r29;
    var_r6_3 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_r4_3 = &temp_r29[M2C_FIELD(arg0, s32 *, 4)];
    var_r3_3 = (u32) ((temp_r4_3 + 3) - temp_r29) >> 2U;
    if (temp_r29 >= temp_r4_3) {
        goto block_53;
    }
    temp_r0_2 = var_r3_3 >> 3U;
    var_ctr_2 = temp_r0_2;
    if (temp_r0_2 == 0) {
        goto block_51;
    }
loop_49:
    M2C_FIELD(var_r6_3, M2C_UNK **, 0) = M2C_FIELD(var_r5_2, M2C_UNK **, 0);
    M2C_FIELD(var_r6_3, s32 *, 4) = (s32) M2C_FIELD(var_r5_2, s32 *, 4);
    M2C_FIELD(var_r6_3, s32 *, 8) = (s32) M2C_FIELD(var_r5_2, s32 *, 8);
    M2C_FIELD(var_r6_3, s32 *, 0xC) = (s32) M2C_FIELD(var_r5_2, s32 *, 0xC);
    M2C_FIELD(var_r6_3, s32 *, 0x10) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x10);
    M2C_FIELD(var_r6_3, s32 *, 0x14) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x14);
    M2C_FIELD(var_r6_3, s32 *, 0x18) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x18);
    temp_r0_3 = M2C_FIELD(var_r5_2, s32 *, 0x1C);
    var_r5_2 += 0x20;
    M2C_FIELD(var_r6_3, s32 *, 0x1C) = temp_r0_3;
    var_r6_3 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_49;
    }
    var_r3_3 &= 7;
    if (var_r3_3 == 0) {
        goto block_53;
    }
block_51:
    var_ctr_3 = var_r3_3;
loop_52:
    temp_r0_4 = *var_r5_2;
    var_r5_2 += 4;
    *var_r6_3 = temp_r0_4;
    var_r6_3 += 4;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_52;
    }
block_53:
    if (temp_r29 == NULL) {
        goto block_76;
    }
    temp_r3_2 = temp_r29 - 0x10;
    if (!((s32) temp_r3_2 & 0xF)) {
        goto block_56;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_76;
block_56:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_58;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_76;
block_58:
    if (temp_r29 < (u32) lbl_8_bss_10) {
        goto block_60;
    }
    if (temp_r29 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_61;
    }
block_60:
    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_76;
block_61:
    temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
    if (temp_r4_4 == NULL) {
        goto block_63;
    }
    *temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_63:
    temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
    if (temp_r4_5 == NULL) {
        goto block_65;
    }
    M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
block_65:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_67;
    }
    lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_67:
    temp_r7_3 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6_4 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_69;
    }
    var_r6_4 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_69:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_2 + var_r6_4)) {
        goto block_71;
    }
    lbl_8_bss_18 = (u32) temp_r3_2;
    lbl_8_bss_1C += var_r6_4;
    goto block_76;
block_71:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_75;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_74;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
block_74:
    M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (M2C_UNK *) temp_r3_2;
    goto block_76;
block_75:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_3];
    lbl_8_bss_24[M2C_FIELD(temp_r3_2, u32 *, 8)] = temp_r3_2;
block_76:
    M2C_FIELD(arg0, u32 *, 0) = arg1;
block_77:
    return;
}