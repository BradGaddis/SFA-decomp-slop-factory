#include "types.h"

extern M2C_UNK fn_8_87C0();                  /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B70;

void fn_8_3E9E0(void *arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *sp10;
    s32 spC;
    u32 sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r4_2;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5_2;
    M2C_UNK *var_r6_2;
    M2C_UNK *var_r8_2;
    s32 temp_r3;
    s32 temp_r3_4;
    s32 temp_r7;
    s32 var_r3_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7_2;
    s32 var_r8;
    u32 temp_r0;
    u32 temp_r11;
    u32 temp_r3_2;
    u32 temp_r4_3;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 var_ctr;
    u32 var_ctr_2;

    if (arg1 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
        goto block_53;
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
    temp_r5 = arg1 * 0x38;
    var_r3_2 = 0;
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
    M2C_FIELD(var_r4, u32 *, 8) = temp_r5;
    goto block_43;
block_42:
    M2C_FIELD(var_r4, u32 *, 8) = (u32) var_r3_2;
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
    sp8 = arg1;
    var_r5_2 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_r4_3 = (unsigned int) (var_r5_2 + (M2C_FIELD(arg0, s32 *, 4) * 0x38));
    var_ctr_2 = (u32) ((temp_r4_3 + 0x37) - (u32) var_r5_2) / 56U;
    if ((u32) var_r5_2 >= (unsigned int) temp_r4_3) {
        goto block_50;
    }
loop_47:
    if (var_r6_2 == NULL) {
        goto block_49;
    }
    M2C_FIELD(var_r6_2, M2C_UNK **, 0) = M2C_FIELD(var_r5_2, M2C_UNK **, 0);
    M2C_FIELD(var_r6_2, s32 *, 4) = (s32) M2C_FIELD(var_r5_2, s32 *, 4);
    M2C_FIELD(var_r6_2, s32 *, 8) = (s32) M2C_FIELD(var_r5_2, s32 *, 8);
    M2C_FIELD(var_r6_2, s32 *, 0xC) = (s32) M2C_FIELD(var_r5_2, s32 *, 0xC);
    M2C_FIELD(var_r6_2, s32 *, 0x10) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x10);
    M2C_FIELD(var_r6_2, s32 *, 0x14) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x14);
    M2C_FIELD(var_r6_2, s32 *, 0x18) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x18);
    M2C_FIELD(var_r6_2, s32 *, 0x1C) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x1C);
    M2C_FIELD(var_r6_2, s32 *, 0x20) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x20);
    M2C_FIELD(var_r6_2, s32 *, 0x24) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x24);
    M2C_FIELD(var_r6_2, s32 *, 0x28) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x28);
    M2C_FIELD(var_r6_2, s32 *, 0x2C) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x2C);
    M2C_FIELD(var_r6_2, s32 *, 0x30) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x30);
    M2C_FIELD(var_r6_2, s32 *, 0x34) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x34);
block_49:
    var_r5_2 += 0x38;
    var_r6_2 += 0x38;
    spC += 1;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_47;
    }
block_50:
    if (&sp8 == arg0) {
        goto block_52;
    }
    temp_r3_2 = sp8;
    sp8 = M2C_FIELD(arg0, u32 *, 0);
    M2C_FIELD(arg0, u32 *, 0) = temp_r3_2;
    temp_r3_3 = sp10;
    sp10 = M2C_FIELD(arg0, M2C_UNK **, 8);
    M2C_FIELD(arg0, M2C_UNK **, 8) = temp_r3_3;
    temp_r3_4 = spC;
    spC = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = temp_r3_4;
block_52:
    fn_8_87C0(&sp8, -1);
block_53:
    return;
}
