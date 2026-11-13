#include "types.h"

extern f32 fn_8_A744();                              /* extern */
extern M2C_UNK fn_8_BCD0();                 /* extern */
extern M2C_UNK fn_8_BF14();                 /* extern */
extern M2C_UNK fn_8_C0D0();                             /* extern */
extern M2C_UNK fn_8_C0D8();                          /* extern */
extern M2C_UNK fn_8_C2FC();                             /* extern */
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

void fn_8_B728(s32 arg0, u8 *arg1, f32 farg0) {
    f32 var_f1;
    s32 *temp_r4;
    s32 *temp_r5;
    s32 temp_r0;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r3_2;
    void **temp_r4_2;
    void **temp_r4_4;
    u8 *temp_r28;
    u8 *temp_r28_2;
    u8 *temp_r28_3;
    u8 *temp_r29;
    u8 *temp_r29_2;
    u8 *temp_r29_3;
    u8 *temp_r3;
    u8 *temp_r3_3;
    void *temp_r4_3;
    void *temp_r4_5;

    var_f1 = farg0;
    temp_r29 = M2C_FIELD(arg1, void **, 0);
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if (temp_r29 == NULL) {
        goto block_14;
    }
    temp_r28 = M2C_FIELD(temp_r29, void **, 0);
    if (temp_r28 == NULL) {
        goto block_7;
    }
    if ((u32) M2C_FIELD(temp_r28, u32 *, 0) == 0U) {
        goto block_4;
    }
    fn_8_B728();
block_4:
    if ((u32) M2C_FIELD(temp_r28, u32 *, 4) == 0U) {
        goto block_6;
    }
    fn_8_B728(arg0);
block_6:
    fn_8_C2FC(arg0);
    fn_8_C0D8(temp_r28 + 0xC);
    fn_8_C0D0(arg0);
    fn_8_BF14(temp_r28, 1);
block_7:
    temp_r28_2 = M2C_FIELD(temp_r29, void **, 4);
    if (temp_r28_2 == NULL) {
        goto block_13;
    }
    if ((u32) M2C_FIELD(temp_r28_2, u32 *, 0) == 0U) {
        goto block_10;
    }
    fn_8_B728(arg0);
block_10:
    if ((u32) M2C_FIELD(temp_r28_2, u32 *, 4) == 0U) {
        goto block_12;
    }
    fn_8_B728(arg0);
block_12:
    fn_8_C2FC(arg0);
    fn_8_C0D8(temp_r28_2 + 0xC);
    fn_8_C0D0(arg0);
    fn_8_BF14(temp_r28_2, 1);
block_13:
    fn_8_C2FC(arg0);
    fn_8_BCD0(temp_r29 + 0xC, -1);
    fn_8_C0D0(arg0);
    var_f1 = fn_8_A744(temp_r29);
block_14:
    temp_r28_3 = M2C_FIELD(arg1, void **, 4);
    if (temp_r28_3 == NULL) {
        goto block_28;
    }
    temp_r29_2 = M2C_FIELD(temp_r28_3, void **, 0);
    if (temp_r29_2 == NULL) {
        goto block_21;
    }
    if ((u32) M2C_FIELD(temp_r29_2, u32 *, 0) == 0U) {
        goto block_18;
    }
    fn_8_B728(arg0);
block_18:
    if ((u32) M2C_FIELD(temp_r29_2, u32 *, 4) == 0U) {
        goto block_20;
    }
    fn_8_B728(arg0);
block_20:
    fn_8_C2FC(arg0);
    fn_8_C0D8(temp_r29_2 + 0xC);
    fn_8_C0D0(arg0);
    fn_8_BF14(temp_r29_2, 1);
block_21:
    temp_r29_3 = M2C_FIELD(temp_r28_3, void **, 4);
    if (temp_r29_3 == NULL) {
        goto block_27;
    }
    if ((u32) M2C_FIELD(temp_r29_3, u32 *, 0) == 0U) {
        goto block_24;
    }
    fn_8_B728(arg0);
block_24:
    if ((u32) M2C_FIELD(temp_r29_3, u32 *, 4) == 0U) {
        goto block_26;
    }
    fn_8_B728(arg0);
block_26:
    fn_8_C2FC(arg0);
    fn_8_C0D8(temp_r29_3 + 0xC);
    fn_8_C0D0(arg0);
    fn_8_BF14(temp_r29_3, 1);
block_27:
    fn_8_C2FC(arg0);
    fn_8_BCD0(temp_r28_3 + 0xC, -1);
    fn_8_C0D0(arg0);
    var_f1 = fn_8_A744(temp_r28_3);
block_28:
    if ((arg1 + 0xC) == NULL) {
        goto block_58;
    }
    if ((arg1 + 0x1C) == NULL) {
        goto block_58;
    }
    temp_r4 = M2C_FIELD(arg1, s32 **, 0x20);
    if (temp_r4 == NULL) {
        goto block_58;
    }
    temp_r0 = *temp_r4 - 1;
    *temp_r4 = temp_r0;
    if (temp_r0 != 0) {
        goto block_57;
    }
    temp_r5 = M2C_FIELD(arg1, s32 **, 0x20);
    if (temp_r5 == NULL) {
        goto block_55;
    }
    temp_r3 = temp_r5 - 0x10;
    if (!((s32) temp_r3 & 0xF)) {
        goto block_35;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_55;
block_35:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_37;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_55;
block_37:
    if (temp_r5 < (u32) lbl_8_bss_10) {
        goto block_39;
    }
    if (temp_r5 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_40;
    }
block_39:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_55;
block_40:
    temp_r4_2 = M2C_FIELD(temp_r3, void ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_42;
    }
    *temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
block_42:
    temp_r4_3 = M2C_FIELD(temp_r3, void **, 0);
    if (temp_r4_3 == NULL) {
        goto block_44;
    }
    M2C_FIELD(temp_r4_3, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
block_44:
    if ((void *) lbl_8_bss_2C != temp_r3) {
        goto block_46;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
block_46:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_48;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_48:
    if ((void *) lbl_8_bss_18 != (void *) (temp_r3 + var_r6)) {
        goto block_50;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_55;
block_50:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_54;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_53;
    }
    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3;
block_53:
    M2C_FIELD(temp_r3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    goto block_55;
block_54:
    M2C_FIELD(temp_r3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
block_55:
    temp_r3_2 = M2C_FIELD(arg1, void ***, 0x1C);
    if (temp_r3_2 == NULL) {
        goto block_57;
    }
    var_f1 = M2C_FIELD(*temp_r3_2, f32 (**)(M2C_UNK), 8)(1);
block_57:
    M2C_FIELD(arg1, s32 **, 0x20) = NULL;
    M2C_FIELD(arg1, void ***, 0x1C) = NULL;
block_58:
    if (arg1 == NULL) {
        goto block_81;
    }
    temp_r3_3 = arg1 - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_61;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_61:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_63;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_63:
    if (arg1 < (u32) lbl_8_bss_10) {
        goto block_65;
    }
    if (arg1 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_66;
    }
block_65:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_66:
    temp_r4_4 = M2C_FIELD(temp_r3_3, void ***, 4);
    if (temp_r4_4 == NULL) {
        goto block_68;
    }
    *temp_r4_4 = M2C_FIELD(temp_r3_3, void **, 0);
block_68:
    temp_r4_5 = M2C_FIELD(temp_r3_3, void **, 0);
    if (temp_r4_5 == NULL) {
        goto block_70;
    }
    M2C_FIELD(temp_r4_5, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
block_70:
    if ((void *) lbl_8_bss_2C != temp_r3_3) {
        goto block_72;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
block_72:
    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_74;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_74:
    if ((void *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6_2)) {
        goto block_76;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_2;
    return;
block_76:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_80;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_79;
    }
    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
block_79:
    M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    return;
block_80:
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_81:
    return;
}