#include "types.h"

extern M2C_UNK fn_8_3B174();           /* extern */
extern f32 fn_8_7634();                     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_30738(void *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    M2C_UNK *sp18;
    void **sp14;
    M2C_UNK *sp10;
    void **spC;
    void *sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_4;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f1;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;

    var_f1 = M2C_FIELD(M2C_FIELD(arg1, void **, 0), f32 (**)(void ***, s32), 0x38)(&spC, arg3);
    sp18 = sp10;
    sp14 = spC;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if (sp10 == NULL) {
        goto block_2;
    }
    *sp10 += 1;
block_2:
    if (sp10 == NULL) {
        goto block_30;
    }
    temp_r0 = *sp10 - 1;
    *sp10 = temp_r0;
    if (temp_r0 != NULL) {
        goto block_29;
    }
    if (sp10 == NULL) {
        goto block_27;
    }
    temp_r3 = sp10 - 0x10;
    if (!((s32) temp_r3 & 0xF)) {
        goto block_7;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_27;
block_7:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_9;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_27;
block_9:
    if (sp10 < (u32) lbl_8_bss_10) {
        goto block_11;
    }
    if (sp10 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_12;
    }
block_11:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_27;
block_12:
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_14;
    }
    *temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_14:
    temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_16;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
block_16:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3) {
        goto block_18;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_18:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_20;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_20:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3 + var_r6)) {
        goto block_22;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_27;
block_22:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_26;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_25;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
block_25:
    M2C_FIELD(temp_r3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    goto block_27;
block_26:
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
block_27:
    if (spC == NULL) {
        goto block_29;
    }
    var_f1 = M2C_FIELD(*spC, f32 (**)(M2C_UNK), 8)(1);
block_29:
    sp10 = NULL;
    spC = NULL;
block_30:
    if (sp14 == NULL) {
        goto block_61;
    }
    M2C_FIELD(arg0, void ***, 0) = sp14;
    M2C_FIELD(arg0, M2C_UNK **, 4) = sp18;
    temp_r4_3 = M2C_FIELD(arg0, M2C_UNK **, 4);
    if (temp_r4_3 == NULL) {
        goto block_33;
    }
    *temp_r4_3 += 1;
block_33:
    if (sp18 == NULL) {
        goto block_119;
    }
    temp_r0_2 = *sp18 - 1;
    *sp18 = temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_60;
    }
    if (sp18 == NULL) {
        goto block_58;
    }
    temp_r3_2 = sp18 - 0x10;
    if (!((s32) temp_r3_2 & 0xF)) {
        goto block_38;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_58;
block_38:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_40;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_58;
block_40:
    if (sp18 < (u32) lbl_8_bss_10) {
        goto block_42;
    }
    if (sp18 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_43;
    }
block_42:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_58;
block_43:
    temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
    if (temp_r4_4 == NULL) {
        goto block_45;
    }
    *temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_45:
    temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
    if (temp_r4_5 == NULL) {
        goto block_47;
    }
    M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
block_47:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_49;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_49:
    temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_51;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_51:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_2 + var_r6_2)) {
        goto block_53;
    }
    lbl_8_bss_18 = temp_r3_2;
    lbl_8_bss_1C += var_r6_2;
    goto block_58;
block_53:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_57;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_56;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
block_56:
    M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_2;
    goto block_58;
block_57:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
block_58:
    if (sp14 == NULL) {
        goto block_60;
    }
    M2C_FIELD(*sp14, M2C_UNK (**)(M2C_UNK), 8)(1);
block_60:
    sp18 = NULL;
    sp14 = NULL;
    return;
block_61:
    fn_8_3B174(&sp8, arg1 + 0x18, arg3);
    if (sp8 == (void *) (arg1 + 0x1C)) {
        goto block_91;
    }
    if ((s32) M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 4) == 2) {
        goto block_91;
    }
    M2C_FIELD(arg1, s32 *, 0x2C) = arg2;
    M2C_FIELD(arg1, s32 *, 0x30) = 0;
    temp_f1 = M2C_FIELD(M2C_FIELD(arg1, void **, 0), f32 (**)(void *, void *, M2C_UNK, void *), 0xB0)(arg0, arg1, 0, M2C_FIELD(sp8, void **, 0x1C));
    if (sp18 == NULL) {
        goto block_119;
    }
    temp_r0_3 = *sp18 - 1;
    *sp18 = temp_r0_3;
    if (temp_r0_3 != NULL) {
        goto block_90;
    }
    if (sp18 == NULL) {
        goto block_88;
    }
    temp_r3_3 = sp18 - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_68;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_88;
block_68:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_70;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_88;
block_70:
    if (sp18 < (u32) lbl_8_bss_10) {
        goto block_72;
    }
    if (sp18 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_73;
    }
block_72:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_88;
block_73:
    temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
    if (temp_r4_6 == NULL) {
        goto block_75;
    }
    *temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_75:
    temp_r4_7 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
    if (temp_r4_7 == NULL) {
        goto block_77;
    }
    M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
block_77:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_3) {
        goto block_79;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_79:
    temp_r7_3 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_81;
    }
    var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_81:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6_3)) {
        goto block_83;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_3;
    goto block_88;
block_83:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_87;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_86;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
block_86:
    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_88;
block_87:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_3 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_88:
    if (sp14 == NULL) {
        goto block_90;
    }
    M2C_FIELD(*sp14, M2C_UNK (**)(M2C_UNK), 8)(1);
block_90:
    sp18 = NULL;
    sp14 = NULL;
    return;
block_91:
    temp_f1_2 = fn_8_7634(arg0, 0);
    if (sp18 == NULL) {
        goto block_119;
    }
    temp_r0_4 = *sp18 - 1;
    *sp18 = temp_r0_4;
    if (temp_r0_4 != NULL) {
        goto block_118;
    }
    if (sp18 == NULL) {
        goto block_116;
    }
    temp_r3_4 = sp18 - 0x10;
    if (!((s32) temp_r3_4 & 0xF)) {
        goto block_96;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_116;
block_96:
    if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) == 0) {
        goto block_98;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_116;
block_98:
    if (sp18 < (u32) lbl_8_bss_10) {
        goto block_100;
    }
    if (sp18 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_101;
    }
block_100:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_116;
block_101:
    temp_r4_8 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
    if (temp_r4_8 == NULL) {
        goto block_103;
    }
    *temp_r4_8 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_103:
    temp_r4_9 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
    if (temp_r4_9 == NULL) {
        goto block_105;
    }
    M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
block_105:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_4) {
        goto block_107;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_107:
    temp_r7_4 = M2C_FIELD(temp_r3_4, u32 *, 8);
    var_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_109;
    }
    var_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
block_109:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_4 + var_r6_4)) {
        goto block_111;
    }
    lbl_8_bss_18 = temp_r3_4;
    lbl_8_bss_1C += var_r6_4;
    goto block_116;
block_111:
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_115;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_114;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
block_114:
    M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_4;
    goto block_116;
block_115:
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_4 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
block_116:
    if (sp14 == NULL) {
        goto block_118;
    }
    M2C_FIELD(*sp14, M2C_UNK (**)(M2C_UNK), 8)(1);
block_118:
    sp18 = NULL;
    sp14 = NULL;
block_119:
    return;
}