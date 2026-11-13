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
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_E38;

void fn_8_4A4F0(void *arg0, M2C_UNK **arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK **var_r4_2;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r5;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5_2;
    M2C_UNK *var_r6_3;
    M2C_UNK *var_r8_2;
    s32 temp_cr0_eq;
    s32 temp_r0_3;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r5_2;
    s32 temp_r7_2;
    s32 var_r3_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7_2;
    s32 var_r8;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r11;
    u32 temp_r3_2;
    u32 temp_r6;
    u32 temp_r7;
    u32 temp_r7_3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_r3_3;

    temp_r31 = (s32) (arg2 - arg1) / 4;
    if ((u32) temp_r31 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
        goto block_72;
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
    if ((u32) temp_r31 <= (u32) (var_r6 + lbl_8_bss_1C)) {
        goto block_8;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_E38, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    abort();
block_8:
    M2C_FIELD(arg0, s32 *, 4) = 0;
    temp_r5 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_cr0_eq = temp_r5 == NULL;
    if (temp_cr0_eq != 0) {
        goto block_33;
    }
    if (temp_cr0_eq != 0) {
        goto block_32;
    }
    temp_r3_2 = temp_r5 - 0x10;
    if (!(temp_r3_2 & 0xF)) {
        goto block_12;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_32;
block_12:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_14;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_32;
block_14:
    if (temp_r5 < (u32) lbl_8_bss_10) {
        goto block_16;
    }
    if (temp_r5 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_17;
    }
block_16:
    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_32;
block_17:
    temp_r4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_19;
    }
    *temp_r4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_19:
    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_21;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
block_21:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_23;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_23:
    temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6_2 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_25;
    }
    var_r6_2 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_25:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_2 + var_r6_2)) {
        goto block_27;
    }
    lbl_8_bss_18 = temp_r3_2;
    lbl_8_bss_1C += var_r6_2;
    goto block_32;
block_27:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_31;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_30;
    }
    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_2;
block_30:
    M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (M2C_UNK *) temp_r3_2;
    goto block_32;
block_31:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_24[temp_r7];
    lbl_8_bss_24[M2C_FIELD(temp_r3_2, u32 *, 8)] = (M2C_UNK *) temp_r3_2;
block_32:
    M2C_FIELD(arg0, M2C_UNK **, 8) = NULL;
    M2C_FIELD(arg0, u32 *, 0) = 0U;
block_33:
    temp_r5_2 = temp_r31 * 4;
    if (temp_r5_2 != 0) {
        goto block_35;
    }
    fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_3 = NULL;
    goto block_71;
block_35:
    temp_r0 = (u32) (temp_r5_2 - 1) >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_37;
    }
    var_r3_2 = 0;
    goto block_39;
block_37:
    var_r3_2 = 0x1F - CLZ(temp_r0);
    if (var_r3_2 < (s32) lbl_8_bss_34) {
        goto block_39;
    }
    var_r3_2 = -1;
block_39:
    if (var_r3_2 == -1) {
        goto block_45;
    }
    var_r4 = lbl_8_bss_24[var_r3_2];
    if (var_r4 == NULL) {
        goto block_45;
    }
    if (var_r4 < (u32) lbl_8_bss_10) {
        goto block_43;
    }
    if (var_r4 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_44;
    }
block_43:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_3 = NULL;
    goto block_71;
block_44:
    lbl_8_bss_24[var_r3_2] = *var_r4;
    goto block_65;
block_45:
    var_r4 = (M2C_UNK *) lbl_8_bss_18;
    var_r7_2 = 1 << (lbl_8_bss_30 + (var_r3_2 + 1));
    if (var_r3_2 != -1) {
        goto block_47;
    }
    var_r7_2 = (temp_r5_2 + 0xF) & 0xFFFFFFF0;
block_47:
    temp_r11 = var_r7_2 + 0x10;
    if (temp_r11 <= (u32) lbl_8_bss_1C) {
        goto block_63;
    }
    var_r8_2 = lbl_8_bss_28;
    goto loop_60;
block_49:
    temp_r7_2 = M2C_FIELD(var_r8_2, s32 *, 8);
    temp_r6 = (((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r11;
    if (temp_r6 != 0U) {
        goto block_57;
    }
    temp_r4_3 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_52;
    }
    *temp_r4_3 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_52:
    temp_r4_4 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
    if (temp_r4_4 == NULL) {
        goto block_54;
    }
    M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
block_54:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r8_2) {
        goto block_56;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_56:
    var_r4 = (M2C_UNK *) var_r8_2;
    goto block_61;
block_57:
    if (temp_r6 <= 0x10U) {
        goto block_59;
    }
    var_r4 = var_r8_2 + temp_r6;
    M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7_2 - temp_r11);
    goto block_61;
block_59:
    var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
loop_60:
    if (var_r8_2 != NULL) {
        goto block_49;
    }
block_61:
    if (var_r8_2 != NULL) {
        goto block_65;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_3 = NULL;
    goto block_71;
block_63:
    temp_r7_3 = lbl_8_bss_1C - temp_r11;
    lbl_8_bss_1C = temp_r7_3;
    lbl_8_bss_18 += temp_r11;
    if (temp_r7_3 >= (u32) lbl_8_bss_20) {
        goto block_65;
    }
    lbl_8_bss_20 = temp_r7_3;
block_65:
    if (var_r3_2 != -1) {
        goto block_67;
    }
    M2C_FIELD(var_r4, s32 *, 8) = temp_r5_2;
    goto block_68;
block_67:
    M2C_FIELD(var_r4, s32 *, 8) = var_r3_2;
block_68:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_70;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
block_70:
    var_r6_3 = var_r4 + 0x10;
    M2C_FIELD(var_r4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
    lbl_8_bss_2C = (M2C_UNK *) var_r4;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_71:
    M2C_FIELD(arg0, M2C_UNK **, 8) = var_r6_3;
    M2C_FIELD(arg0, u32 *, 0) = (u32) temp_r31;
block_72:
    var_r5_2 = M2C_FIELD(arg0, M2C_UNK **, 8);
    var_r4_2 = arg1;
    var_r3_3 = (u32) ((arg2 + 3) - arg1) >> 2U;
    if (arg1 >= arg2) {
        goto block_78;
    }
    temp_r0_2 = var_r3_3 >> 3U;
    var_ctr_2 = temp_r0_2;
    if (temp_r0_2 == 0) {
        goto block_76;
    }
loop_74:
    M2C_FIELD(var_r5_2, M2C_UNK **, 0) = M2C_FIELD(var_r4_2, M2C_UNK **, 0);
    M2C_FIELD(var_r5_2, s32 *, 4) = (s32) M2C_FIELD(var_r4_2, s32 *, 4);
    M2C_FIELD(var_r5_2, s32 *, 8) = (s32) M2C_FIELD(var_r4_2, s32 *, 8);
    M2C_FIELD(var_r5_2, s32 *, 0xC) = (s32) M2C_FIELD(var_r4_2, s32 *, 0xC);
    M2C_FIELD(var_r5_2, s32 *, 0x10) = (s32) M2C_FIELD(var_r4_2, s32 *, 0x10);
    M2C_FIELD(var_r5_2, s32 *, 0x14) = (s32) M2C_FIELD(var_r4_2, s32 *, 0x14);
    M2C_FIELD(var_r5_2, s32 *, 0x18) = (s32) M2C_FIELD(var_r4_2, s32 *, 0x18);
    temp_r0_3 = M2C_FIELD(var_r4_2, s32 *, 0x1C);
    var_r4_2 += 0x20;
    M2C_FIELD(var_r5_2, s32 *, 0x1C) = temp_r0_3;
    var_r5_2 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_74;
    }
    var_r3_3 &= 7;
    if (var_r3_3 == 0) {
        goto block_78;
    }
block_76:
    var_ctr_3 = var_r3_3;
loop_77:
    temp_r0_4 = *var_r4_2;
    var_r4_2 += 4;
    *var_r5_2 = temp_r0_4;
    var_r5_2 += 4;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_77;
    }
block_78:
    M2C_FIELD(arg0, s32 *, 4) = temp_r31;
    return;
}