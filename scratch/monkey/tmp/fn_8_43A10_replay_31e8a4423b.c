#include "types.h"

extern M2C_UNK fn_8_271E0();                  /* extern */
extern s32 fn_8_4A34C();                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

s32 fn_8_43A10(u8 *arg0, void **arg1) {
    u32 sp20;
    u32 sp14;
    u32 sp8;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 temp_cr0_eq_3;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 var_r31;
    s32 var_r31_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    void **temp_r4;
    void **temp_r4_3;
    void **temp_r4_5;
    void *temp_r4_2;
    void *temp_r4_4;
    void *temp_r4_6;

    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) == 0) {
        goto block_29;
    }
    var_f1 = M2C_FIELD(*arg1, f32 (**)(u32 *), 0x58)(&sp20);
    var_r31 = 0;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x1C) != sp20) {
        goto block_4;
    }
    temp_ret = fn_8_4A34C(arg0 + 0x1C, 0, sp28);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    if (temp_ret != 0) {
        goto block_4;
    }
    var_r31 = 1;
block_4:
    temp_cr0_eq = sp28 == 0U;
    if (temp_cr0_eq != 0) {
        goto block_28;
    }
    if (temp_cr0_eq != 0) {
        goto block_28;
    }
    temp_r3 = sp28 - 0x10;
    if (!(temp_r3 & 0xF)) {
        goto block_8;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_28;
block_8:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_10;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_28;
block_10:
    if (sp28 < (u32) lbl_8_bss_10) {
        goto block_12;
    }
    if (sp28 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_13;
    }
block_12:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_28;
block_13:
    temp_r4 = M2C_FIELD(temp_r3, void ***, 4);
    if (temp_r4 == NULL) {
        goto block_15;
    }
    *temp_r4 = M2C_FIELD(temp_r3, void **, 0);
block_15:
    temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
    if (temp_r4_2 == NULL) {
        goto block_17;
    }
    M2C_FIELD(temp_r4_2, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
block_17:
    if ((void *) lbl_8_bss_2C != temp_r3) {
        goto block_19;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
block_19:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_21;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_21:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3 + var_r6)) {
        goto block_23;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_28;
block_23:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_27;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_26;
    }
    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3;
block_26:
    M2C_FIELD(temp_r3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = (void *) temp_r3;
    goto block_28;
block_27:
    M2C_FIELD(temp_r3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
block_28:
    return var_r31;
block_29:
    fn_8_271E0(&sp14, arg0 + 0xC);
    var_f1_2 = M2C_FIELD(*arg1, f32 (**)(u32 *, void **), 0x58)(&sp8, arg1);
    var_r31_2 = 0;
    if (sp14 != sp8) {
        goto block_32;
    }
    temp_ret_2 = fn_8_4A34C(&sp14, 0, sp10);
    var_f1_2 = (*( f32 *)(void *)&(temp_ret_2));
    if (temp_ret_2 != 0) {
        goto block_32;
    }
    var_r31_2 = 1;
block_32:
    temp_cr0_eq_2 = sp10 == 0U;
    if (temp_cr0_eq_2 != 0) {
        goto block_56;
    }
    if (temp_cr0_eq_2 != 0) {
        goto block_56;
    }
    temp_r3_2 = sp10 - 0x10;
    if (!(temp_r3_2 & 0xF)) {
        goto block_36;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_56;
block_36:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_38;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_56;
block_38:
    if (sp10 < (u32) lbl_8_bss_10) {
        goto block_40;
    }
    if (sp10 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_41;
    }
block_40:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1_2 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_56;
block_41:
    temp_r4_3 = M2C_FIELD(temp_r3_2, void ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_43;
    }
    *temp_r4_3 = M2C_FIELD(temp_r3_2, void **, 0);
block_43:
    temp_r4_4 = M2C_FIELD(temp_r3_2, void **, 0);
    if (temp_r4_4 == NULL) {
        goto block_45;
    }
    M2C_FIELD(temp_r4_4, void ***, 4) = (void **) M2C_FIELD(temp_r3_2, void ***, 4);
block_45:
    if ((void *) lbl_8_bss_2C != temp_r3_2) {
        goto block_47;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_2, void **, 0);
block_47:
    temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_49;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_49:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_2 + var_r6_2)) {
        goto block_51;
    }
    lbl_8_bss_18 = temp_r3_2;
    lbl_8_bss_1C += var_r6_2;
    goto block_56;
block_51:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_55;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_54;
    }
    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_2;
block_54:
    M2C_FIELD(temp_r3_2, void ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = (void *) temp_r3_2;
    goto block_56;
block_55:
    M2C_FIELD(temp_r3_2, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
block_56:
    temp_cr0_eq_3 = sp1C == 0U;
    if (temp_cr0_eq_3 != 0) {
        goto block_80;
    }
    if (temp_cr0_eq_3 != 0) {
        goto block_80;
    }
    temp_r3_3 = sp1C - 0x10;
    if (!(temp_r3_3 & 0xF)) {
        goto block_60;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_80;
block_60:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_62;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_80;
block_62:
    if (sp1C < (u32) lbl_8_bss_10) {
        goto block_64;
    }
    if (sp1C < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_65;
    }
block_64:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_80;
block_65:
    temp_r4_5 = M2C_FIELD(temp_r3_3, void ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_67;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_3, void **, 0);
block_67:
    temp_r4_6 = M2C_FIELD(temp_r3_3, void **, 0);
    if (temp_r4_6 == NULL) {
        goto block_69;
    }
    M2C_FIELD(temp_r4_6, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
block_69:
    if ((void *) lbl_8_bss_2C != temp_r3_3) {
        goto block_71;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
block_71:
    temp_r7_3 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_73;
    }
    var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_73:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_3 + var_r6_3)) {
        goto block_75;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_3;
    goto block_80;
block_75:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_79;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_78;
    }
    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_3;
block_78:
    M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = (void *) temp_r3_3;
    goto block_80;
block_79:
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_80:
    return var_r31_2;
}