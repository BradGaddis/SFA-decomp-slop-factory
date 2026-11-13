#include "types.h"

extern M2C_UNK fn_8_7634();                 /* extern */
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

void fn_8_2D3C8(void *arg0, void *arg1, s32 arg2, void *arg3) {
    M2C_UNK *sp14;
    void **sp10;
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_7;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_8;
    f32 var_f1;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    void **temp_r4;

    temp_r4 = M2C_FIELD(arg1, void ***, 4);
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if (temp_r4 == NULL) {
        goto block_90;
    }
    var_f1 = M2C_FIELD(*temp_r4, f32 (**)(void ***, void *, s32, s32, s32), 0xBC)(&sp8, arg1, arg2, M2C_FIELD(arg3, s32 *, 4), M2C_FIELD(arg3, s32 *, 8));
    sp14 = spC;
    sp10 = sp8;
    if (spC == NULL) {
        goto block_3;
    }
    *spC += 1;
block_3:
    if (spC == NULL) {
        goto block_31;
    }
    temp_r0 = *spC - 1;
    *spC = temp_r0;
    if (temp_r0 != NULL) {
        goto block_30;
    }
    if (spC == NULL) {
        goto block_28;
    }
    temp_r3 = spC - 0x10;
    if (!((s32) temp_r3 & 0xF)) {
        goto block_8;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_28;
block_8:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_10;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_28;
block_10:
    if (spC < (u32) lbl_8_bss_10) {
        goto block_12;
    }
    if (spC < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_13;
    }
block_12:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_28;
block_13:
    temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_15;
    }
    *temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_15:
    temp_r4_3 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
    if (temp_r4_3 == NULL) {
        goto block_17;
    }
    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
block_17:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3) {
        goto block_19;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_19:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_21;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_21:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3 + var_r6)) {
        goto block_23;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_28;
block_23:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_27;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_26;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
block_26:
    M2C_FIELD(temp_r3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    goto block_28;
block_27:
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
block_28:
    if (sp8 == NULL) {
        goto block_30;
    }
    var_f1 = M2C_FIELD(*sp8, f32 (**)(M2C_UNK), 8)(1);
block_30:
    spC = NULL;
    sp8 = NULL;
block_31:
    if (sp10 == NULL) {
        goto block_62;
    }
    M2C_FIELD(arg0, void ***, 0) = sp10;
    M2C_FIELD(arg0, M2C_UNK **, 4) = sp14;
    temp_r4_4 = M2C_FIELD(arg0, M2C_UNK **, 4);
    if (temp_r4_4 == NULL) {
        goto block_34;
    }
    *temp_r4_4 += 1;
block_34:
    if (sp14 == NULL) {
        goto block_91;
    }
    temp_r0_2 = *sp14 - 1;
    *sp14 = temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_61;
    }
    if (sp14 == NULL) {
        goto block_59;
    }
    temp_r3_2 = sp14 - 0x10;
    if (!((s32) temp_r3_2 & 0xF)) {
        goto block_39;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_59;
block_39:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_41;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_59;
block_41:
    if (sp14 < (u32) lbl_8_bss_10) {
        goto block_43;
    }
    if (sp14 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_44;
    }
block_43:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_59;
block_44:
    temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_46;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_46:
    temp_r4_6 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
    if (temp_r4_6 == NULL) {
        goto block_48;
    }
    M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
block_48:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_50;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_50:
    temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_52;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_52:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_2 + var_r6_2)) {
        goto block_54;
    }
    lbl_8_bss_18 = temp_r3_2;
    lbl_8_bss_1C += var_r6_2;
    goto block_59;
block_54:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_58;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_57;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
block_57:
    M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_2;
    goto block_59;
block_58:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
block_59:
    if (sp10 == NULL) {
        goto block_61;
    }
    M2C_FIELD(*sp10, M2C_UNK (**)(M2C_UNK), 8)(1);
block_61:
    sp14 = NULL;
    sp10 = NULL;
    return;
block_62:
    if (sp14 == NULL) {
        goto block_90;
    }
    temp_r0_3 = *sp14 - 1;
    *sp14 = temp_r0_3;
    if (temp_r0_3 != NULL) {
        goto block_89;
    }
    if (sp14 == NULL) {
        goto block_87;
    }
    temp_r3_3 = sp14 - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_67;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_87;
block_67:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_69;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_87;
block_69:
    if (sp14 < (u32) lbl_8_bss_10) {
        goto block_71;
    }
    if (sp14 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_72;
    }
block_71:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_87;
block_72:
    temp_r4_7 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
    if (temp_r4_7 == NULL) {
        goto block_74;
    }
    *temp_r4_7 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_74:
    temp_r4_8 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
    if (temp_r4_8 == NULL) {
        goto block_76;
    }
    M2C_FIELD(temp_r4_8, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
block_76:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_3) {
        goto block_78;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_78:
    temp_r7_3 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_80;
    }
    var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_80:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6_3)) {
        goto block_82;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_3;
    goto block_87;
block_82:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_86;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_85;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
block_85:
    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_87;
block_86:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_3 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_87:
    if (sp10 == NULL) {
        goto block_89;
    }
    M2C_FIELD(*sp10, M2C_UNK (**)(M2C_UNK), 8)(1);
block_89:
    sp14 = NULL;
    sp10 = NULL;
block_90:
    fn_8_7634(arg0, 0);
block_91:
    return;
}