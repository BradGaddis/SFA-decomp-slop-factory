#include "types.h"

extern M2C_UNK fn_8_271E0();                  /* extern */
extern f32 fn_8_4A34C();      /* extern */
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

u32 fn_8_43450(u8 *arg0, void **arg1) {
    s32 sp20;
    s32 sp14;
    s32 sp8;
    f32 temp_f1;
    f32 temp_ret;
    f32 temp_ret_2;
    f32 var_f1;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 temp_cr0_eq_3;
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

    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) == 0) {
        goto block_26;
    }
    M2C_FIELD(*arg1, M2C_UNK (**)(s32 *), 0x58)(&sp20);
    temp_ret = fn_8_4A34C(arg0 + 0x1C, 0, M2C_FIELD(arg0, s32 *, 0x1C), sp28, sp20);
    temp_f1 = temp_ret;
    temp_cr0_eq = sp28 == 0U;
    if (temp_cr0_eq != 0) {
        goto block_25;
    }
    if (temp_cr0_eq != 0) {
        goto block_25;
    }
    temp_r3 = sp28 - 0x10;
    if (!(temp_r3 & 0xF)) {
        goto block_5;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_25;
block_5:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_7;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_25;
block_7:
    if (sp28 < (u32) lbl_8_bss_10) {
        goto block_9;
    }
    if (sp28 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_10;
    }
block_9:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_25;
block_10:
    temp_r4 = M2C_FIELD(temp_r3, void ***, 4);
    if (temp_r4 == NULL) {
        goto block_12;
    }
    *temp_r4 = M2C_FIELD(temp_r3, void **, 0);
block_12:
    temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
    if (temp_r4_2 == NULL) {
        goto block_14;
    }
    M2C_FIELD(temp_r4_2, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
block_14:
    if ((void *) lbl_8_bss_2C != temp_r3) {
        goto block_16;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
block_16:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_18;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_18:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3 + var_r6)) {
        goto block_20;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_25;
block_20:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_24;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_23;
    }
    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3;
block_23:
    M2C_FIELD(temp_r3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = (void *) temp_r3;
    goto block_25;
block_24:
    M2C_FIELD(temp_r3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
block_25:
    return (*( u32 *)(void *)&(temp_ret)) >> 0x1FU;
block_26:
    fn_8_271E0(&sp14, arg0 + 0xC);
    M2C_FIELD(*arg1, M2C_UNK (**)(s32 *, void **), 0x58)(&sp8, arg1);
    temp_ret_2 = fn_8_4A34C(&sp14, 0, sp14, sp10, sp8);
    var_f1 = temp_ret_2;
    temp_cr0_eq_2 = sp10 == 0U;
    if (temp_cr0_eq_2 != 0) {
        goto block_50;
    }
    if (temp_cr0_eq_2 != 0) {
        goto block_50;
    }
    temp_r3_2 = sp10 - 0x10;
    if (!(temp_r3_2 & 0xF)) {
        goto block_30;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_50;
block_30:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_32;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_50;
block_32:
    if (sp10 < (u32) lbl_8_bss_10) {
        goto block_34;
    }
    if (sp10 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_35;
    }
block_34:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_50;
block_35:
    temp_r4_3 = M2C_FIELD(temp_r3_2, void ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_37;
    }
    *temp_r4_3 = M2C_FIELD(temp_r3_2, void **, 0);
block_37:
    temp_r4_4 = M2C_FIELD(temp_r3_2, void **, 0);
    if (temp_r4_4 == NULL) {
        goto block_39;
    }
    M2C_FIELD(temp_r4_4, void ***, 4) = (void **) M2C_FIELD(temp_r3_2, void ***, 4);
block_39:
    if ((void *) lbl_8_bss_2C != temp_r3_2) {
        goto block_41;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_2, void **, 0);
block_41:
    temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_43;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_43:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_2 + var_r6_2)) {
        goto block_45;
    }
    lbl_8_bss_18 = temp_r3_2;
    lbl_8_bss_1C += var_r6_2;
    goto block_50;
block_45:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_49;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_48;
    }
    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_2;
block_48:
    M2C_FIELD(temp_r3_2, void ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = (void *) temp_r3_2;
    goto block_50;
block_49:
    M2C_FIELD(temp_r3_2, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
block_50:
    temp_cr0_eq_3 = sp1C == 0U;
    if (temp_cr0_eq_3 != 0) {
        goto block_74;
    }
    if (temp_cr0_eq_3 != 0) {
        goto block_74;
    }
    temp_r3_3 = sp1C - 0x10;
    if (!(temp_r3_3 & 0xF)) {
        goto block_54;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_74;
block_54:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_56;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_74;
block_56:
    if (sp1C < (u32) lbl_8_bss_10) {
        goto block_58;
    }
    if (sp1C < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_59;
    }
block_58:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_74;
block_59:
    temp_r4_5 = M2C_FIELD(temp_r3_3, void ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_61;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_3, void **, 0);
block_61:
    temp_r4_6 = M2C_FIELD(temp_r3_3, void **, 0);
    if (temp_r4_6 == NULL) {
        goto block_63;
    }
    M2C_FIELD(temp_r4_6, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
block_63:
    if ((void *) lbl_8_bss_2C != temp_r3_3) {
        goto block_65;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
block_65:
    temp_r7_3 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_67;
    }
    var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_67:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_3 + var_r6_3)) {
        goto block_69;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_3;
    goto block_74;
block_69:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_73;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_72;
    }
    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_3;
block_72:
    M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = (void *) temp_r3_3;
    goto block_74;
block_73:
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_74:
    return (*( u32 *)(void *)&(temp_ret_2)) >> 0x1FU;
}