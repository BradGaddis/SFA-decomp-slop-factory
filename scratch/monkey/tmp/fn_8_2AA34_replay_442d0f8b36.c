#include "types.h"

void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern f32 fn_8_7634();                    /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_11E4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_2AA34(u8 *arg0) {
    M2C_UNK *sp10;
    void **spC;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_8;
    M2C_UNK *temp_r5_2;
    f32 temp_f1;
    f32 var_f1;
    s32 *temp_r4;
    s32 *temp_r4_4;
    s32 *temp_r5;
    s32 temp_r0;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    void **temp_r3_3;
    void **temp_r3_6;
    void *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_4;

    temp_f1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 (**)(), 0x2C)();
    temp_r3 = M2C_FIELD(arg0, void **, 0x148);
    temp_r30 = temp_r3 + 8;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if ((void *) (arg0 + 0x10C) == temp_r30) {
        goto block_31;
    }
    temp_r4 = M2C_FIELD(arg0, s32 **, 0x110);
    if (temp_r4 == NULL) {
        goto block_29;
    }
    temp_r0 = *temp_r4 - 1;
    *temp_r4 = temp_r0;
    if (temp_r0 != 0) {
        goto block_28;
    }
    temp_r5 = M2C_FIELD(arg0, s32 **, 0x110);
    if (temp_r5 == NULL) {
        goto block_26;
    }
    temp_r3_2 = temp_r5 - 0x10;
    if (!((s32) temp_r3_2 & 0xF)) {
        goto block_6;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_26;
block_6:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_8;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_26;
block_8:
    if (temp_r5 < (u32) lbl_8_bss_10) {
        goto block_10;
    }
    if (temp_r5 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_11;
    }
block_10:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_26;
block_11:
    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_13;
    }
    *temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_13:
    temp_r4_3 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
    if (temp_r4_3 == NULL) {
        goto block_15;
    }
    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
block_15:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_17;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_17:
    temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_19;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_19:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_2 + var_r6)) {
        goto block_21;
    }
    lbl_8_bss_18 = temp_r3_2;
    lbl_8_bss_1C += var_r6;
    goto block_26;
block_21:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_25;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_24;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
block_24:
    M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_2;
    goto block_26;
block_25:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
block_26:
    temp_r3_3 = M2C_FIELD(arg0, void ***, 0x10C);
    if (temp_r3_3 == NULL) {
        goto block_28;
    }
    M2C_FIELD(*temp_r3_3, M2C_UNK (**)(M2C_UNK), 8)(1);
block_28:
    M2C_FIELD(arg0, s32 **, 0x110) = NULL;
    M2C_FIELD(arg0, void ***, 0x10C) = NULL;
block_29:
    M2C_FIELD(arg0, void ***, 0x10C) = (void **) M2C_FIELD(temp_r3, void ***, 8);
    M2C_FIELD(arg0, s32 **, 0x110) = (s32 *) M2C_FIELD(temp_r30, s32 **, 4);
    temp_r4_4 = M2C_FIELD(arg0, s32 **, 0x110);
    if (temp_r4_4 == NULL) {
        goto block_31;
    }
    *temp_r4_4 += 1;
block_31:
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), M2C_UNK (**)(void *, M2C_UNK), 0x58)(arg0, -1);
    M2C_FIELD(arg0, s32 *, 0x140) = (s32) M2C_FIELD(arg0, s32 *, 0x13C);
    temp_r3_4 = fn_8_4AB4(0x18);
    if (temp_r3_4 == NULL) {
        goto block_33;
    }
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3_4, s32 *, 4) = 0;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_11E4;
    M2C_FIELD(temp_r3_4, s32 *, 8) = 0;
    M2C_FIELD(temp_r3_4, s32 *, 0xC) = 0;
    M2C_FIELD(temp_r3_4, u8 *, 0x10) = sp8;
    M2C_FIELD(temp_r3_4, void **, 0x14) = (void *) (temp_r3_4 + 0xC);
block_33:
    var_f1 = fn_8_7634(&spC, temp_r3_4);
    if ((void *) (arg0 + 0xFC) == &spC) {
        goto block_64;
    }
    temp_r4_5 = M2C_FIELD(arg0, M2C_UNK **, 0x100);
    if (temp_r4_5 == NULL) {
        goto block_62;
    }
    temp_r0_2 = *temp_r4_5 - 1;
    *temp_r4_5 = temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_61;
    }
    temp_r5_2 = M2C_FIELD(arg0, M2C_UNK **, 0x100);
    if (temp_r5_2 == NULL) {
        goto block_59;
    }
    temp_r3_5 = temp_r5_2 - 0x10;
    if (!((s32) temp_r3_5 & 0xF)) {
        goto block_39;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_59;
block_39:
    if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) == 0) {
        goto block_41;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_59;
block_41:
    if (temp_r5_2 < (u32) lbl_8_bss_10) {
        goto block_43;
    }
    if (temp_r5_2 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_44;
    }
block_43:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_59;
block_44:
    temp_r4_6 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
    if (temp_r4_6 == NULL) {
        goto block_46;
    }
    *temp_r4_6 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_46:
    temp_r4_7 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
    if (temp_r4_7 == NULL) {
        goto block_48;
    }
    M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
block_48:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_5) {
        goto block_50;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_50:
    temp_r7_2 = M2C_FIELD(temp_r3_5, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_52;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_52:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_5 + var_r6_2)) {
        goto block_54;
    }
    lbl_8_bss_18 = temp_r3_5;
    lbl_8_bss_1C += var_r6_2;
    goto block_59;
block_54:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_58;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_57;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
block_57:
    M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_5;
    goto block_59;
block_58:
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = temp_r3_5;
block_59:
    temp_r3_6 = M2C_FIELD(arg0, void ***, 0xFC);
    if (temp_r3_6 == NULL) {
        goto block_61;
    }
    var_f1 = M2C_FIELD(*temp_r3_6, f32 (**)(M2C_UNK), 8)(1);
block_61:
    M2C_FIELD(arg0, M2C_UNK **, 0x100) = NULL;
    M2C_FIELD(arg0, void ***, 0xFC) = NULL;
block_62:
    M2C_FIELD(arg0, void ***, 0xFC) = spC;
    M2C_FIELD(arg0, M2C_UNK **, 0x100) = sp10;
    temp_r4_8 = M2C_FIELD(arg0, M2C_UNK **, 0x100);
    if (temp_r4_8 == NULL) {
        goto block_64;
    }
    *temp_r4_8 += 1;
block_64:
    if (sp10 == NULL) {
        goto block_92;
    }
    temp_r0_3 = *sp10 - 1;
    *sp10 = temp_r0_3;
    if (temp_r0_3 != NULL) {
        goto block_91;
    }
    if (sp10 == NULL) {
        goto block_89;
    }
    temp_r3_7 = sp10 - 0x10;
    if (!((s32) temp_r3_7 & 0xF)) {
        goto block_69;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_89;
block_69:
    if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) == 0) {
        goto block_71;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_89;
block_71:
    if (sp10 < (u32) lbl_8_bss_10) {
        goto block_73;
    }
    if (sp10 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_74;
    }
block_73:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_89;
block_74:
    temp_r4_9 = M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
    if (temp_r4_9 == NULL) {
        goto block_76;
    }
    *temp_r4_9 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
block_76:
    temp_r4_10 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
    if (temp_r4_10 == NULL) {
        goto block_78;
    }
    M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
block_78:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_7) {
        goto block_80;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
block_80:
    temp_r7_3 = M2C_FIELD(temp_r3_7, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_82;
    }
    var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_82:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_7 + var_r6_3)) {
        goto block_84;
    }
    lbl_8_bss_18 = temp_r3_7;
    lbl_8_bss_1C += var_r6_3;
    goto block_89;
block_84:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_88;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_87;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
block_87:
    M2C_FIELD(temp_r3_7, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_7;
    goto block_89;
block_88:
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_3 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = temp_r3_7;
block_89:
    if (spC == NULL) {
        goto block_91;
    }
    M2C_FIELD(*spC, M2C_UNK (**)(M2C_UNK), 8)(1);
block_91:
    sp10 = NULL;
    spC = NULL;
block_92:
    return;
}