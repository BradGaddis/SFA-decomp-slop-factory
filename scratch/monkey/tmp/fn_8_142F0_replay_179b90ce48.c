#include "types.h"

extern f32 fn_8_13034(); /* extern */
extern f32 fn_8_14BD0();        /* extern */
extern M2C_UNK fn_8_39790();     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1464;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FF0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

s32 fn_8_142F0(u8 *arg0, s32 arg1) {
    M2C_UNK sp30;
    M2C_UNK *sp2C;
    void **sp28;
    M2C_UNK *sp24;
    void **sp20;
    M2C_UNK *sp1C;
    void **sp18;
    M2C_UNK *sp14;
    void **sp10;
    void *spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_7;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_8;
    f32 temp_f1;
    f32 temp_ret;
    f32 var_f1;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    u32 temp_r5;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp2C = temp_r4;
    sp28 = M2C_FIELD(temp_r3, void ***, 8);
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw4;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw5;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw6;
    if (temp_r4 == NULL) {
        goto block_2;
    }
    *temp_r4 += 1;
block_2:
    spC = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp8, arg0 + 0x134, &spC);
    M2C_FIELD(*sp28, M2C_UNK (**)(M2C_UNK *, void **, void *), 0x54)(&sp30, sp28, arg0);
    temp_f1 = fn_8_14BD0(&sp18, arg0, &sp30);
    sp24 = sp1C;
    sp20 = sp18;
    if (sp1C == NULL) {
        goto block_4;
    }
    *sp1C += 1;
block_4:
    if (sp1C == NULL) {
        goto block_32;
    }
    temp_r0 = *sp1C - 1;
    *sp1C = temp_r0;
    if (temp_r0 != NULL) {
        goto block_31;
    }
    if (sp1C == NULL) {
        goto block_29;
    }
    temp_r3_2 = sp1C - 0x10;
    if (!((s32) temp_r3_2 & 0xF)) {
        goto block_9;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_29;
block_9:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_11;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_29;
block_11:
    if (sp1C < (u32) lbl_8_bss_10) {
        goto block_13;
    }
    if (sp1C < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_14;
    }
block_13:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_29;
block_14:
    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_16;
    }
    *temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_16:
    temp_r4_3 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
    if (temp_r4_3 == NULL) {
        goto block_18;
    }
    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
block_18:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_20;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_20:
    temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_22;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_22:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_2 + var_r6)) {
        goto block_24;
    }
    lbl_8_bss_18 = temp_r3_2;
    lbl_8_bss_1C += var_r6;
    goto block_29;
block_24:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_28;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_27;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
block_27:
    M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_2;
    goto block_29;
block_28:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
block_29:
    if (sp18 == NULL) {
        goto block_31;
    }
    M2C_FIELD(*sp18, M2C_UNK (**)(M2C_UNK), 8)(1);
block_31:
    sp1C = NULL;
    sp18 = NULL;
block_32:
    temp_r5 = fn_801EF850((u32) sp20, 0U, (u32) &lbl_8_data_1464, (u32) &lbl_8_data_FF0, 0U);
    sp10 = M2C_FIELD(arg0, void ***, 0x10C);
    temp_r4_4 = M2C_FIELD(arg0, M2C_UNK **, 0x110);
    sp14 = temp_r4_4;
    if (temp_r4_4 == NULL) {
        goto block_34;
    }
    *temp_r4_4 += 1;
block_34:
    temp_ret = fn_8_13034(arg0, &sp10, temp_r5, arg1, 0);
    var_f1 = temp_ret;
    if (sp14 == NULL) {
        goto block_62;
    }
    temp_r0_2 = *sp14 - 1;
    *sp14 = temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_61;
    }
    if (sp14 == NULL) {
        goto block_59;
    }
    temp_r3_3 = sp14 - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_39;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_59;
block_39:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_41;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_59;
block_41:
    if (sp14 < (u32) lbl_8_bss_10) {
        goto block_43;
    }
    if (sp14 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_44;
    }
block_43:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_59;
block_44:
    temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_46;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_46:
    temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
    if (temp_r4_6 == NULL) {
        goto block_48;
    }
    M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
block_48:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_3) {
        goto block_50;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_50:
    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_52;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_52:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6_2)) {
        goto block_54;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_2;
    goto block_59;
block_54:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_58;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_57;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
block_57:
    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_59;
block_58:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_59:
    if (sp10 == NULL) {
        goto block_61;
    }
    var_f1 = M2C_FIELD(*sp10, f32 (**)(M2C_UNK), 8)(1);
block_61:
    sp14 = NULL;
    sp10 = NULL;
block_62:
    if (sp24 == NULL) {
        goto block_90;
    }
    temp_r0_3 = *sp24 - 1;
    *sp24 = temp_r0_3;
    if (temp_r0_3 != NULL) {
        goto block_89;
    }
    if (sp24 == NULL) {
        goto block_87;
    }
    temp_r3_4 = sp24 - 0x10;
    if (!((s32) temp_r3_4 & 0xF)) {
        goto block_67;
    }
    __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
    goto block_87;
block_67:
    if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) == 0) {
        goto block_69;
    }
    __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw5);
    goto block_87;
block_69:
    if (sp24 < (u32) lbl_8_bss_10) {
        goto block_71;
    }
    if (sp24 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_72;
    }
block_71:
    __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw6);
    goto block_87;
block_72:
    temp_r4_7 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
    if (temp_r4_7 == NULL) {
        goto block_74;
    }
    *temp_r4_7 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_74:
    temp_r4_8 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
    if (temp_r4_8 == NULL) {
        goto block_76;
    }
    M2C_FIELD(temp_r4_8, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
block_76:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_4) {
        goto block_78;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_78:
    temp_r7_3 = M2C_FIELD(temp_r3_4, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_80;
    }
    var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_80:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_4 + var_r6_3)) {
        goto block_82;
    }
    lbl_8_bss_18 = temp_r3_4;
    lbl_8_bss_1C += var_r6_3;
    goto block_87;
block_82:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_86;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_85;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
block_85:
    M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_4;
    goto block_87;
block_86:
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_3 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
block_87:
    if (sp20 == NULL) {
        goto block_89;
    }
    var_f1 = M2C_FIELD(*sp20, f32 (**)(M2C_UNK), 8)(1);
block_89:
    sp24 = NULL;
    sp20 = NULL;
block_90:
    if (sp2C == NULL) {
        goto block_118;
    }
    temp_r0_4 = *sp2C - 1;
    *sp2C = temp_r0_4;
    if (temp_r0_4 != NULL) {
        goto block_117;
    }
    if (sp2C == NULL) {
        goto block_115;
    }
    temp_r3_5 = sp2C - 0x10;
    if (!((s32) temp_r3_5 & 0xF)) {
        goto block_95;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_115;
block_95:
    if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) == 0) {
        goto block_97;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_115;
block_97:
    if (sp2C < (u32) lbl_8_bss_10) {
        goto block_99;
    }
    if (sp2C < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_100;
    }
block_99:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_115;
block_100:
    temp_r4_9 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
    if (temp_r4_9 == NULL) {
        goto block_102;
    }
    *temp_r4_9 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_102:
    temp_r4_10 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
    if (temp_r4_10 == NULL) {
        goto block_104;
    }
    M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
block_104:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_5) {
        goto block_106;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_106:
    temp_r7_4 = M2C_FIELD(temp_r3_5, u32 *, 8);
    var_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_108;
    }
    var_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
block_108:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_5 + var_r6_4)) {
        goto block_110;
    }
    lbl_8_bss_18 = temp_r3_5;
    lbl_8_bss_1C += var_r6_4;
    goto block_115;
block_110:
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_114;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_113;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
block_113:
    M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_5;
    goto block_115;
block_114:
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_4 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = temp_r3_5;
block_115:
    if (sp28 == NULL) {
        goto block_117;
    }
    M2C_FIELD(*sp28, M2C_UNK (**)(M2C_UNK), 8)(1);
block_117:
    sp2C = NULL;
    sp28 = NULL;
block_118:
    return (*( s32 *)(void *)&(temp_ret));
}