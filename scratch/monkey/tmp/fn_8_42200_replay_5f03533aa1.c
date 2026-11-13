#include "types.h"

extern f32 fn_8_4C4E4();                     /* extern */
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

void fn_8_42200(void *arg0, M2C_UNK **arg1) {
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r5;
    M2C_UNK *var_r3;
    f32 var_f1;
    s32 *temp_r4;
    s32 *temp_r5_2;
    s32 temp_r0_2;
    s32 temp_r3_2;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r3_5;

    temp_r3 = *arg1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if (temp_r3 != (M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 0xC)) {
        goto block_11;
    }
    var_r3 = M2C_FIELD(temp_r3, M2C_UNK **, 4);
    if (var_r3 == NULL) {
        goto loop_8;
    }
    goto loop_4;
block_3:
    var_r3 = temp_r0;
loop_4:
    temp_r0 = *var_r3;
    if (temp_r0 != NULL) {
        goto block_3;
    }
    *arg1 = var_r3;
    goto block_10;
block_7:
    *arg1 = (M2C_UNK *) temp_r3_2;
loop_8:
    temp_r5 = *arg1;
    temp_r3_2 = M2C_FIELD(temp_r5, s32 *, 8) & 0xFFFFFFFE;
    if (temp_r5 != (u32) *temp_r3_2) {
        goto block_7;
    }
    *arg1 = (M2C_UNK *) temp_r3_2;
block_10:
    M2C_FIELD(arg0, M2C_UNK **, 0xC) = (M2C_UNK *) *arg1;
block_11:
    var_f1 = fn_8_4C4E4(temp_r3, M2C_FIELD(arg0, s32 *, 4));
    if ((temp_r3 + 0xC) == NULL) {
        goto block_42;
    }
    temp_r3_3 = temp_r3 + 0x10;
    if (temp_r3_3 == NULL) {
        goto block_42;
    }
    if ((temp_r3_3 + 0x10) == NULL) {
        goto block_42;
    }
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0x24);
    if (temp_r4 == NULL) {
        goto block_42;
    }
    temp_r0_2 = *temp_r4 - 1;
    *temp_r4 = temp_r0_2;
    if (temp_r0_2 != 0) {
        goto block_41;
    }
    temp_r5_2 = M2C_FIELD(temp_r3, s32 **, 0x24);
    if (temp_r5_2 == NULL) {
        goto block_39;
    }
    temp_r3_4 = temp_r5_2 - 0x10;
    if (!((s32) temp_r3_4 & 0xF)) {
        goto block_19;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_39;
block_19:
    if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) == 0) {
        goto block_21;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_39;
block_21:
    if (temp_r5_2 < (u32) lbl_8_bss_10) {
        goto block_23;
    }
    if (temp_r5_2 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_24;
    }
block_23:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_39;
block_24:
    temp_r4_2 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_26;
    }
    *temp_r4_2 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_26:
    temp_r4_3 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
    if (temp_r4_3 == NULL) {
        goto block_28;
    }
    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
block_28:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_4) {
        goto block_30;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_30:
    temp_r7 = M2C_FIELD(temp_r3_4, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_32;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_32:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_4 + var_r6)) {
        goto block_34;
    }
    lbl_8_bss_18 = temp_r3_4;
    lbl_8_bss_1C += var_r6;
    goto block_39;
block_34:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_38;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_37;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
block_37:
    M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_4;
    goto block_39;
block_38:
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
block_39:
    temp_r3_5 = M2C_FIELD(temp_r3, void ***, 0x20);
    if (temp_r3_5 == NULL) {
        goto block_41;
    }
    var_f1 = M2C_FIELD(*temp_r3_5, f32 (**)(M2C_UNK), 8)(1);
block_41:
    M2C_FIELD(temp_r3, s32 **, 0x24) = NULL;
    M2C_FIELD(temp_r3, void ***, 0x20) = NULL;
block_42:
    if (temp_r3 == NULL) {
        goto block_65;
    }
    temp_r3_6 = temp_r3 - 0x10;
    if (!((s32) temp_r3_6 & 0xF)) {
        goto block_45;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_65;
block_45:
    if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) == 0) {
        goto block_47;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_65;
block_47:
    if (temp_r3 < (u32) lbl_8_bss_10) {
        goto block_49;
    }
    if (temp_r3 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_50;
    }
block_49:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_65;
block_50:
    temp_r4_4 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
    if (temp_r4_4 == NULL) {
        goto block_52;
    }
    *temp_r4_4 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_52:
    temp_r4_5 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
    if (temp_r4_5 == NULL) {
        goto block_54;
    }
    M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
block_54:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_6) {
        goto block_56;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_56:
    temp_r7_2 = M2C_FIELD(temp_r3_6, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_58;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_58:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_6 + var_r6_2)) {
        goto block_60;
    }
    lbl_8_bss_18 = temp_r3_6;
    lbl_8_bss_1C += var_r6_2;
    goto block_65;
block_60:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_64;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_63;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
block_63:
    M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_6;
    goto block_65;
block_64:
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = temp_r3_6;
block_65:
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) - 1);
    return;
}