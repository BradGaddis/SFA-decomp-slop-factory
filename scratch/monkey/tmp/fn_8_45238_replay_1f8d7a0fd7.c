#include "types.h"

extern s32 fn_8_2B64();                        /* extern */
extern f32 fn_8_2DA58();           /* extern */
extern f32 fn_8_37880();                /* extern */
extern M2C_UNK fn_8_3B7D8(); /* extern */
extern f32 fn_8_4A0E0();              /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern M2C_UNK fn_8_4AFDC(); /* extern */
extern M2C_UNK fn_8_7634();                /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
extern M2C_UNK *lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1BD8;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_AB1;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B2C;

s32 fn_8_45238(u8 *arg0, void *arg1, void *arg2) {
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s8 sp44;
    s32 sp40;
    M2C_UNK *sp3C;
    s32 sp34;
    M2C_UNK *sp30;
    M2C_UNK *sp2C;
    void **sp28;
    M2C_UNK *sp24;
    void **sp20;
    M2C_UNK sp1C;
    u8 sp14;
    M2C_UNK sp10;
    u8 sp8;
    M2C_UNK **temp_r27;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_2;
    M2C_UNK *var_r28;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_ret;
    f32 var_f1;
    s32 temp_cr0_eq;
    s32 temp_r30_2;
    s32 temp_r3_2;
    s32 temp_ret_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r7;
    s32 var_r8;
    u32 temp_r30;
    u32 temp_r3_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_ret_3;
    u32 var_ctr;
    void **temp_r3_7;
    void *temp_r29;
    void *temp_r3_4;

    temp_r5 = M2C_FIELD(arg2, M2C_UNK **, 4);
    sp2C = temp_r5;
    sp28 = M2C_FIELD(arg2, void ***, 0);
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if (temp_r5 == NULL) {
        goto block_2;
    }
    *temp_r5 += 1;
block_2:
    temp_ret = fn_8_2DA58(arg0, arg1, &sp28);
    temp_f1 = temp_ret;
    var_r4 = sp2C;
    if (var_r4 == NULL) {
        goto block_30;
    }
    temp_r0 = *var_r4 - 1;
    *var_r4 = temp_r0;
    if (temp_r0 != NULL) {
        goto block_29;
    }
    if (sp2C == NULL) {
        goto block_27;
    }
    temp_r3 = sp2C - 0x10;
    if (!((s32) temp_r3 & 0xF)) {
        goto block_7;
    }
    var_r4 = (M2C_UNK *) (u32) (u64) fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_27;
block_7:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_9;
    }
    var_r4 = (M2C_UNK *) (u32) (u64) fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_27;
block_9:
    if (sp2C < (u32) lbl_8_bss_10) {
        goto block_11;
    }
    if (sp2C < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_12;
    }
block_11:
    var_r4 = (M2C_UNK *) (u32) (u64) fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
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
    var_r4 = &lbl_8_bss_1C;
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
    var_r4 = &lbl_8_bss_28;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    goto block_27;
block_26:
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    var_r4 = (M2C_UNK *) lbl_8_bss_24;
    var_r4[M2C_FIELD(temp_r3, u32 *, 8)] = temp_r3;
block_27:
    if (sp28 == NULL) {
        goto block_29;
    }
    var_r4 = (M2C_UNK *) (u32) M2C_FIELD(*sp28, u64 (**)(M2C_UNK), 8)(1);
block_29:
    sp2C = NULL;
    sp28 = NULL;
block_30:
    if ((*( u8 *)(void *)&(temp_ret)) == 0) {
        goto block_32;
    }
    return 1;
block_32:
    if ((s32) M2C_FIELD(arg1, s32 *, 4) != -1) {
        goto block_35;
    }
    var_r28 = M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), M2C_UNK **, 8);
    if (var_r28 != NULL) {
        goto block_36;
    }
    var_r28 = &lbl_8_rodata_AB1;
    goto block_36;
block_35:
    temp_ret_2 = fn_8_2B64(M2C_FIELD(M2C_FIELD(arg1, void **, 0), s32 *, 4), 7);
    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_2;
    var_r28 = temp_ret_2;
block_36:
    sp34 = 0;
    temp_ret_3 = strlen((s32) var_r28, (s32) var_r4);
    temp_f1_2 = (*( f32 *)(void *)&(temp_ret_3));
    var_r7 = lbl_8_bss_24;
    temp_r30 = temp_ret_3;
    var_r6_2 = 0;
    var_r8 = lbl_8_bss_30;
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 <= 0U) {
        goto block_41;
    }
loop_37:
    var_r3 = *var_r7;
    var_r5 = 0;
    goto loop_39;
block_38:
    var_r3 = *var_r3;
    var_r5 += 1;
loop_39:
    if (var_r3 != NULL) {
        goto block_38;
    }
    var_r7 += 4;
    temp_r3_2 = 1 << (var_r8 + 1);
    var_r8 += 1;
    var_r6_2 += (temp_r3_2 + 0x10) * var_r5;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_37;
    }
block_41:
    if (temp_r30 <= (void *) (var_r6_2 + (lbl_8_bss_1C - 1))) {
        goto block_43;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B2C, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    abort();
block_43:
    sp14 = sp18;
    fn_8_4AFDC(&sp30, (s32) var_r28, var_r28 + temp_r30, &sp1C, &sp14);
    sp3C = &lbl_8_data_1334;
    temp_r27 = &sp3C + 0x1C;
    sp3C = &lbl_8_data_128C;
    sp40 = 0;
    sp3C = &lbl_8_data_1D68;
    sp44 = 1;
    sp48 = 0;
    sp4C = -1;
    sp50 = 0;
    sp54 = 0;
    M2C_FIELD(temp_r27, s32 *, 4) = sp34;
    fn_8_3B7D8(&sp10, temp_r27, -1, 1, &lbl_8_data_1D68, 0);
    sp8 = spC;
    fn_8_4AFDC(temp_r27, sp38, sp38 + sp30, &sp10, &sp8);
    temp_r30_2 = M2C_FIELD(sp3C, s32 (**)(M2C_UNK **), 0x60)(&sp3C);
    temp_f1_3 = fn_8_37880(&sp3C, -1);
    temp_cr0_eq = (u32) sp38 == 0U;
    if (temp_cr0_eq != 0) {
        goto block_67;
    }
    if (temp_cr0_eq != 0) {
        goto block_67;
    }
    temp_r3_3 = sp38 - 0x10;
    if (!(temp_r3_3 & 0xF)) {
        goto block_47;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_67;
block_47:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_49;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_67;
block_49:
    if ((u32) sp38 < (u32) lbl_8_bss_10) {
        goto block_51;
    }
    if ((u32) sp38 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_52;
    }
block_51:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_67;
block_52:
    temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_54;
    }
    *temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_54:
    temp_r4_4 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
    if (temp_r4_4 == NULL) {
        goto block_56;
    }
    M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
block_56:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_3) {
        goto block_58;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_58:
    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_60;
    }
    var_r6_3 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_60:
    if ((M2C_UNK *) lbl_8_bss_18 != (u32) (temp_r3_3 + var_r6_3)) {
        goto block_62;
    }
    lbl_8_bss_18 = (M2C_UNK *) temp_r3_3;
    lbl_8_bss_1C += var_r6_3;
    goto block_67;
block_62:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_66;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_65;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = (M2C_UNK *) temp_r3_3;
block_65:
    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (M2C_UNK *) temp_r3_3;
    goto block_67;
block_66:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (M2C_UNK *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_67:
    temp_r3_4 = fn_8_4AB4(8);
    if (temp_r3_4 == NULL) {
        goto block_69;
    }
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3_4, s32 *, 4) = 0;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1BD8;
block_69:
    fn_8_7634(&sp20, temp_r3_4);
    var_f1 = fn_8_4A0E0(arg0 + 0x18, temp_r30_2 + 1, &sp20);
    if (sp24 == NULL) {
        goto block_97;
    }
    temp_r0_2 = *sp24 - 1;
    *sp24 = temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_96;
    }
    if (sp24 == NULL) {
        goto block_94;
    }
    temp_r3_5 = sp24 - 0x10;
    if (!((s32) temp_r3_5 & 0xF)) {
        goto block_74;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_94;
block_74:
    if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) == 0) {
        goto block_76;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_94;
block_76:
    if (sp24 < (u32) lbl_8_bss_10) {
        goto block_78;
    }
    if (sp24 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_79;
    }
block_78:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_94;
block_79:
    temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_81;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_81:
    temp_r4_6 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
    if (temp_r4_6 == NULL) {
        goto block_83;
    }
    M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
block_83:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_5) {
        goto block_85;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_85:
    temp_r7_3 = M2C_FIELD(temp_r3_5, u32 *, 8);
    var_r6_4 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_87;
    }
    var_r6_4 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_87:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_5 + var_r6_4)) {
        goto block_89;
    }
    lbl_8_bss_18 = temp_r3_5;
    lbl_8_bss_1C += var_r6_4;
    goto block_94;
block_89:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_93;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_92;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
block_92:
    M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_5;
    goto block_94;
block_93:
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_3 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = temp_r3_5;
block_94:
    if (sp20 == NULL) {
        goto block_96;
    }
    var_f1 = M2C_FIELD(*sp20, f32 (**)(M2C_UNK), 8)(1);
block_96:
    sp24 = NULL;
    sp20 = NULL;
block_97:
    temp_r29 = M2C_FIELD(arg0, s32 *, 0x20) + (temp_r30_2 * 8);
    if (temp_r29 == arg2) {
        goto block_128;
    }
    temp_r4_7 = M2C_FIELD(temp_r29, M2C_UNK **, 4);
    if (temp_r4_7 == NULL) {
        goto block_126;
    }
    temp_r0_3 = *temp_r4_7 - 1;
    *temp_r4_7 = temp_r0_3;
    if (temp_r0_3 != NULL) {
        goto block_125;
    }
    temp_r5_2 = M2C_FIELD(temp_r29, M2C_UNK **, 4);
    if (temp_r5_2 == NULL) {
        goto block_123;
    }
    temp_r3_6 = temp_r5_2 - 0x10;
    if (!((s32) temp_r3_6 & 0xF)) {
        goto block_103;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_123;
block_103:
    if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) == 0) {
        goto block_105;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_123;
block_105:
    if (temp_r5_2 < (u32) lbl_8_bss_10) {
        goto block_107;
    }
    if (temp_r5_2 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_108;
    }
block_107:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_123;
block_108:
    temp_r4_8 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
    if (temp_r4_8 == NULL) {
        goto block_110;
    }
    *temp_r4_8 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_110:
    temp_r4_9 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
    if (temp_r4_9 == NULL) {
        goto block_112;
    }
    M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
block_112:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_6) {
        goto block_114;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_114:
    temp_r7_4 = M2C_FIELD(temp_r3_6, u32 *, 8);
    var_r6_5 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_116;
    }
    var_r6_5 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
block_116:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_6 + var_r6_5)) {
        goto block_118;
    }
    lbl_8_bss_18 = temp_r3_6;
    lbl_8_bss_1C += var_r6_5;
    goto block_123;
block_118:
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_122;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_121;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
block_121:
    M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_6;
    goto block_123;
block_122:
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_4 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = temp_r3_6;
block_123:
    temp_r3_7 = M2C_FIELD(temp_r29, void ***, 0);
    if (temp_r3_7 == NULL) {
        goto block_125;
    }
    M2C_FIELD(*temp_r3_7, M2C_UNK (**)(M2C_UNK), 8)(1);
block_125:
    M2C_FIELD(temp_r29, M2C_UNK **, 4) = NULL;
    M2C_FIELD(temp_r29, void ***, 0) = NULL;
block_126:
    M2C_FIELD(temp_r29, void ***, 0) = (void **) M2C_FIELD(arg2, void ***, 0);
    M2C_FIELD(temp_r29, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(arg2, M2C_UNK **, 4);
    temp_r4_10 = M2C_FIELD(temp_r29, M2C_UNK **, 4);
    if (temp_r4_10 == NULL) {
        goto block_128;
    }
    *temp_r4_10 += 1;
block_128:
    return 1;
}