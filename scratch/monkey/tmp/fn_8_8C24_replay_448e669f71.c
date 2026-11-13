#include "types.h"

__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_8C24(void ***arg0, s32 *arg1, void ***arg2, void ***arg3, f32 farg0) {
    f32 var_f1;
    s32 *temp_r4_2;
    s32 *temp_r5_2;
    s32 temp_r0;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r0_2;
    void **temp_r3;
    void **temp_r3_2;
    void **temp_r3_4;
    void **temp_r4_3;
    void **temp_r4_5;
    void **temp_r4_6;
    void **temp_r5;
    void *temp_r27;
    u8 *temp_r3_3;
    u8 *temp_r3_5;
    void *temp_r4;
    void *temp_r4_4;
    void *temp_r4_7;

    var_f1 = farg0;
    temp_r5 = *arg2;
    temp_r3 = *arg3;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw4;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw5;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw6;
    if (temp_r5 != temp_r3) {
        goto block_2;
    }
    *arg0 = temp_r3;
    return;
block_2:
    temp_r4 = *temp_r3;
    M2C_FIELD(*temp_r5, void ***, 4) = (void **) M2C_FIELD(temp_r4, void ***, 4);
    *M2C_FIELD(temp_r4, void ***, 4) = *temp_r5;
    goto loop_56;
block_3:
    temp_r27 = temp_r3_2 + 8;
    if (temp_r27 == NULL) {
        goto block_32;
    }
    temp_r4_2 = M2C_FIELD(temp_r27, s32 **, 4);
    if (temp_r4_2 == NULL) {
        goto block_32;
    }
    temp_r0 = *temp_r4_2 - 1;
    *temp_r4_2 = temp_r0;
    if (temp_r0 != 0) {
        goto block_31;
    }
    temp_r5_2 = M2C_FIELD(temp_r27, s32 **, 4);
    if (temp_r5_2 == NULL) {
        goto block_29;
    }
    temp_r3_3 = temp_r5_2 - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_9;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_29;
block_9:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_11;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_29;
block_11:
    if (temp_r5_2 < (u32) lbl_8_bss_10) {
        goto block_13;
    }
    if (temp_r5_2 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_14;
    }
block_13:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_29;
block_14:
    temp_r4_3 = M2C_FIELD(temp_r3_3, void ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_16;
    }
    *temp_r4_3 = M2C_FIELD(temp_r3_3, void **, 0);
block_16:
    temp_r4_4 = M2C_FIELD(temp_r3_3, void **, 0);
    if (temp_r4_4 == NULL) {
        goto block_18;
    }
    M2C_FIELD(temp_r4_4, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
block_18:
    if ((void *) lbl_8_bss_2C != temp_r3_3) {
        goto block_20;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
block_20:
    temp_r7 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_22;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_22:
    if ((void *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6)) {
        goto block_24;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6;
    goto block_29;
block_24:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_28;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_27;
    }
    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
block_27:
    M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_29;
block_28:
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_29:
    temp_r3_4 = M2C_FIELD(temp_r3_2, void ***, 8);
    if (temp_r3_4 == NULL) {
        goto block_31;
    }
    var_f1 = M2C_FIELD(*temp_r3_4, f32 (**)(M2C_UNK), 8)(1);
block_31:
    M2C_FIELD(temp_r27, s32 **, 4) = NULL;
    M2C_FIELD(temp_r3_2, void ***, 8) = NULL;
block_32:
    temp_r4_5 = *arg2;
    *arg2 = M2C_FIELD(temp_r4_5, void ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_55;
    }
    temp_r3_5 = temp_r4_5 - 0x10;
    if (!((s32) temp_r3_5 & 0xF)) {
        goto block_35;
    }
    __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
    goto block_55;
block_35:
    if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) == 0) {
        goto block_37;
    }
    __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw5);
    goto block_55;
block_37:
    if (temp_r4_5 < (u32) lbl_8_bss_10) {
        goto block_39;
    }
    if (temp_r4_5 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_40;
    }
block_39:
    __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw6);
    goto block_55;
block_40:
    temp_r4_6 = M2C_FIELD(temp_r3_5, void ***, 4);
    if (temp_r4_6 == NULL) {
        goto block_42;
    }
    *temp_r4_6 = M2C_FIELD(temp_r3_5, void **, 0);
block_42:
    temp_r4_7 = M2C_FIELD(temp_r3_5, void **, 0);
    if (temp_r4_7 == NULL) {
        goto block_44;
    }
    M2C_FIELD(temp_r4_7, void ***, 4) = (void **) M2C_FIELD(temp_r3_5, void ***, 4);
block_44:
    if ((void *) lbl_8_bss_2C != temp_r3_5) {
        goto block_46;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_5, void **, 0);
block_46:
    temp_r7_2 = M2C_FIELD(temp_r3_5, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_48;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_48:
    if ((void *) lbl_8_bss_18 != (void *) (temp_r3_5 + var_r6_2)) {
        goto block_50;
    }
    lbl_8_bss_18 = temp_r3_5;
    lbl_8_bss_1C += var_r6_2;
    goto block_55;
block_50:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_54;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_53;
    }
    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_5;
block_53:
    M2C_FIELD(temp_r3_5, void ***, 4) = NULL;
    M2C_FIELD(temp_r3_5, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_5;
    goto block_55;
block_54:
    M2C_FIELD(temp_r3_5, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = temp_r3_5;
block_55:
    *arg1 -= 1;
loop_56:
    temp_r3_2 = *arg2;
    temp_r0_2 = *arg3;
    if (temp_r3_2 != temp_r0_2) {
        goto block_3;
    }
    *arg0 = temp_r0_2;
    return;
}