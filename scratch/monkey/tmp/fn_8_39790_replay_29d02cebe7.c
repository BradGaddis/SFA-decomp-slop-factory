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

void fn_8_39790(void ***arg0, s32 *arg1, void ***arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 var_f1;
    s32 *temp_r4_2;
    s32 *temp_r5_2;
    s32 temp_r0;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r3_2;
    void **temp_r4;
    void **temp_r4_3;
    void **temp_r4_5;
    void **temp_r5;
    u8 *temp_r3;
    u8 *temp_r3_3;
    void *temp_r4_4;
    void *temp_r4_6;

    var_f1 = farg0;
    temp_r5 = *arg2;
    temp_r4 = M2C_FIELD(temp_r5, void ***, 4);
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7)) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7)) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7)) __m2c_bw3;
    *arg2 = temp_r4;
    M2C_FIELD(M2C_FIELD(temp_r5, void **, 0), void ***, 4) = temp_r4;
    *M2C_FIELD(temp_r5, void ***, 4) = M2C_FIELD(temp_r5, void **, 0);
    if ((temp_r5 + 8) == 0) {
        goto block_29;
    }
    temp_r4_2 = M2C_FIELD(temp_r5, s32 **, 0xC);
    if (temp_r4_2 == NULL) {
        goto block_29;
    }
    temp_r0 = *temp_r4_2 - 1;
    *temp_r4_2 = temp_r0;
    if (temp_r0 != 0) {
        goto block_28;
    }
    temp_r5_2 = M2C_FIELD(temp_r5, s32 **, 0xC);
    if (temp_r5_2 == NULL) {
        goto block_26;
    }
    temp_r3 = temp_r5_2 - 0x10;
    if (!((s32) temp_r3 & 0xF)) {
        goto block_6;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_26;
block_6:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_8;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_26;
block_8:
    if (temp_r5_2 < (u32) lbl_8_bss_10) {
        goto block_10;
    }
    if (temp_r5_2 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_11;
    }
block_10:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_26;
block_11:
    temp_r4_3 = M2C_FIELD(temp_r3, void ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_13;
    }
    *temp_r4_3 = M2C_FIELD(temp_r3, void **, 0);
block_13:
    temp_r4_4 = M2C_FIELD(temp_r3, void **, 0);
    if (temp_r4_4 == NULL) {
        goto block_15;
    }
    M2C_FIELD(temp_r4_4, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
block_15:
    if ((void *) lbl_8_bss_2C != temp_r3) {
        goto block_17;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
block_17:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_19;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_19:
    if ((void *) lbl_8_bss_18 != (void *) (temp_r3 + var_r6)) {
        goto block_21;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_26;
block_21:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_25;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_24;
    }
    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3;
block_24:
    M2C_FIELD(temp_r3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    goto block_26;
block_25:
    M2C_FIELD(temp_r3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
block_26:
    temp_r3_2 = M2C_FIELD(temp_r5, void ***, 8);
    if (temp_r3_2 == NULL) {
        goto block_28;
    }
    var_f1 = M2C_FIELD(*temp_r3_2, f32 (**)(M2C_UNK), 8)(1);
block_28:
    M2C_FIELD(temp_r5, s32 **, 0xC) = NULL;
    M2C_FIELD(temp_r5, void ***, 8) = NULL;
block_29:
    if (temp_r5 == NULL) {
        goto block_52;
    }
    temp_r3_3 = temp_r5 - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_32;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_52;
block_32:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_34;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_52;
block_34:
    if (temp_r5 < (u32) lbl_8_bss_10) {
        goto block_36;
    }
    if (temp_r5 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_37;
    }
block_36:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_52;
block_37:
    temp_r4_5 = M2C_FIELD(temp_r3_3, void ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_39;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_3, void **, 0);
block_39:
    temp_r4_6 = M2C_FIELD(temp_r3_3, void **, 0);
    if (temp_r4_6 == NULL) {
        goto block_41;
    }
    M2C_FIELD(temp_r4_6, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
block_41:
    if ((void *) lbl_8_bss_2C != temp_r3_3) {
        goto block_43;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
block_43:
    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_45;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_45:
    if ((void *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6_2)) {
        goto block_47;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_2;
    goto block_52;
block_47:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_51;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_50;
    }
    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
block_50:
    M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_52;
block_51:
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_52:
    *arg1 -= 1;
    *arg0 = *arg2;
    return;
}