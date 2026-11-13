#include "types.h"

extern f32 fn_8_49C7C();                              /* extern */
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

void fn_8_40460(void *arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *sp10;
    s32 spC;
    u32 sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_5;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_6;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5_2;
    M2C_UNK *var_r6_2;
    M2C_UNK *var_r6_3;
    M2C_UNK *var_r8_2;
    f32 temp_f1;
    s32 *temp_r4_4;
    s32 temp_cr0_eq;
    s32 temp_r3;
    s32 temp_r3_5;
    s32 temp_r5;
    s32 temp_r7;
    s32 var_r3_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_4;
    s32 var_r7_2;
    s32 var_r8;
    u32 temp_r0;
    u32 temp_r11;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 var_ctr;
    u32 var_ctr_2;

    if (arg1 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
        goto block_77;
    }
    *((s32 *) &var_r8) = lbl_8_bss_30;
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
    var_r3 = (int *) (*var_r3);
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
    var_r3_2 = 0;
    temp_r5 = arg1 * 8;
    sp8 = 0;
    spC = 0;
    sp10 = NULL;
    if (temp_r5 != 0) {
        goto block_10;
    }
    fn_801F75F0((u32) &lbl_8_rodata_284, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r6_2 = NULL;
    goto block_46;
block_10:
    temp_r0 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_12;
    }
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
    if ((u32) var_r4 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_18;
    }
    if ((u32) var_r4 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_19;
    }
block_18:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r6_2 = NULL;
    goto block_46;
block_19:
    lbl_8_bss_24[var_r3_2] = (int *) (*var_r4);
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
    fn_801F75F0((u32) &lbl_8_rodata_2D0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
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
    sp10 = var_r6_2;
    var_r5_2 = var_r6_2;
    sp8 = arg1;
    temp_r4_3 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_r3_2 = (unsigned int) (temp_r4_3 + (M2C_FIELD(arg0, s32 *, 4) * 8));
    var_r6_3 = temp_r4_3;
    var_ctr_2 = (u32) ((temp_r3_2 + 7) - (u32) temp_r4_3) >> 3U;
    if ((u32) temp_r4_3 >= (unsigned int) temp_r3_2) {
        goto block_51;
    }
loop_47:
    if (var_r5_2 == NULL) {
        goto block_50;
    }
    M2C_FIELD(var_r5_2, M2C_UNK **, 0) = M2C_FIELD(var_r6_3, M2C_UNK **, 0);
    M2C_FIELD(var_r5_2, s32 **, 4) = (s32 *) M2C_FIELD(var_r6_3, s32 **, 4);
    temp_r4_4 = M2C_FIELD(var_r5_2, s32 **, 4);
    if (!temp_r4_4) {
        goto block_50;
    }
    *temp_r4_4 += 1;
block_50:
    var_r6_3 += 8;
    var_r5_2 += 8;
    spC += 1;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_47;
    }
block_51:
    if (&sp8 == arg0) {
        goto block_53;
    }
    temp_r3_3 = sp8;
    sp8 = M2C_FIELD(arg0, u32 *, 0);
    M2C_FIELD(arg0, u32 *, 0) = temp_r3_3;
    temp_r3_4 = sp10;
    sp10 = M2C_FIELD(arg0, M2C_UNK **, 8);
    M2C_FIELD(arg0, M2C_UNK **, 8) = temp_r3_4;
    temp_r3_5 = spC;
    spC = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = temp_r3_5;
block_53:
    /* add `extern f32 fn_8_49C7C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1 = fn_8_49C7C(&sp8);
    temp_cr0_eq = !sp10;
    if (temp_cr0_eq != 0) {
        goto block_77;
    }
    if (temp_cr0_eq != 0) {
        goto block_77;
    }
    temp_r3_6 = sp10 - 0x10;
    if (!((s32) temp_r3_6 & 0xF)) {
        goto block_57;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return;
block_57:
    if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) == 0) {
        goto block_59;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return;
block_59:
    if ((u32) sp10 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_61;
    }
    if ((u32) sp10 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_62;
    }
block_61:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return;
block_62:
    temp_r4_5 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_64;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_64:
    temp_r4_6 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
    if (temp_r4_6 == NULL) {
        goto block_66;
    }
    M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
block_66:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_6) {
        goto block_68;
    }
    lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_68:
  var_r6_4 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
     temp_r7_3 = M2C_FIELD(temp_r3_6, u32 *, 8);
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_70;
    }
    var_r6_4 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_70:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_6 + var_r6_4)) {
        goto block_72;
    }
    lbl_8_bss_18 = (u32) temp_r3_6;
    lbl_8_bss_1C += var_r6_4;
    return;
block_72:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_76;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_75;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
block_75:
    M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (M2C_UNK *) temp_r3_6;
    return;
block_76:
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_3];
    lbl_8_bss_24[M2C_FIELD(temp_r3_6, u32 *, 8)] = temp_r3_6;
block_77:
    return;
}
