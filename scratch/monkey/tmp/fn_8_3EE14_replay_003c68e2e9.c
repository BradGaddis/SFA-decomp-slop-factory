#include "types.h"

extern M2C_UNK fn_8_3B7D8();           /* extern */
extern f32 fn_8_49ED0();                              /* extern */
extern M2C_UNK fn_8_4AA88();        /* extern */
extern M2C_UNK fn_8_4AFDC(); /* extern */
extern M2C_UNK fn_8_4B2A8(); /* extern */
extern M2C_UNK memcpy();                      /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
extern M2C_UNK **lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_ADC;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B50;

void fn_8_3EE14(void *arg0, M2C_UNK *arg1, u32 arg2, void *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *sp68;
    u32 sp64;
    u32 sp60;
    u32 sp5C;
    u32 sp58;
    u32 sp54;
    u32 sp50;
    M2C_UNK sp4C;
    M2C_UNK sp48;
    M2C_UNK sp44;
    M2C_UNK sp40;
    M2C_UNK sp3C;
    M2C_UNK sp38;
    u8 sp30;
    u8 sp28;
    u8 sp20;
    u8 sp18;
    u8 sp10;
    u8 sp8;
    M2C_UNK **temp_r4_13;
    M2C_UNK **temp_r4_8;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_8;
    M2C_UNK *temp_r4_14;
    M2C_UNK *temp_r4_9;
    M2C_UNK *var_r23;
    M2C_UNK *var_r25;
    M2C_UNK *var_r25_3;
    M2C_UNK *var_r25_5;
    M2C_UNK *var_r26;
    M2C_UNK *var_r26_3;
    M2C_UNK *var_r27;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r6_2;
    M2C_UNK *var_r8_2;
    f32 temp_f1;
    s32 temp_cr0_eq;
    s32 temp_r25;
    s32 temp_r3;
    s32 temp_r4_10;
    s32 temp_r4_11;
    s32 temp_r4_12;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r7;
    s32 var_r3_4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_3;
    s32 var_r7_2;
    s32 var_r8;
    u32 *var_r3_2;
    u32 *var_r3_3;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r26;
    u32 temp_r26_2;
    u32 temp_r26_3;
    u32 temp_r27;
    u32 temp_r27_2;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r4;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r8;
    u32 var_ctr;
    u32 var_r0;
    u32 var_r25_4;
    u32 var_r26_2;
    u32 var_r29;
    u8 *var_r24;
    u8 *var_r25_2;
    u8 *var_r30;

    var_r29 = arg2;
    var_r30 = arg3;
    if (var_r29 == 0) {
        goto block_136;
    }
    var_r8 = lbl_8_bss_30;
    var_r6 = 0;
    var_r7 = lbl_8_bss_24;
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 <= 0U) {
        goto block_6;
    }
loop_2:
    var_r3 = *var_r7;
    var_r5 = 0;
    goto loop_4;
block_3:
    var_r3 = *var_r3;
    var_r5 += 1;
loop_4:
    if (var_r3 != NULL) {
        goto block_3;
    }
    var_r7 += 4;
    temp_r3 = 1 << (var_r8 + 1);
    var_r8 += 1;
    var_r6 += (temp_r3 + 0x10) * var_r5;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_2;
    }
block_6:
    temp_r26 = var_r6 + lbl_8_bss_1C;
    if (var_r29 > temp_r26) {
        goto block_8;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 4) <= (u32) (temp_r26 - var_r29)) {
        goto block_9;
    }
block_8:
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    abort();
block_9:
    temp_r3_2 = M2C_FIELD(arg0, u32 *, 4);
    temp_r4 = temp_r3_2 + var_r29;
    if (temp_r4 > (u32) M2C_FIELD(arg0, u32 *, 0)) {
        goto block_50;
    }
    var_r27 = M2C_FIELD(arg0, M2C_UNK **, 8) + (temp_r3_2 * 0xC);
    temp_r26_2 = (var_r27 - arg1) / 12;
    if (var_r29 <= temp_r26_2) {
        goto block_22;
    }
    var_r25 = var_r27;
    goto loop_15;
block_12:
    if (var_r25 == NULL) {
        goto block_14;
    }
    M2C_FIELD(var_r25, s32 *, 4) = (s32) M2C_FIELD(var_r30, s32 *, 4);
    fn_8_3B7D8(&sp4C, var_r25);
    temp_r4_2 = M2C_FIELD(var_r30, s32 *, 8);
    sp30 = sp34;
    fn_8_4AFDC(var_r25, temp_r4_2, temp_r4_2 + M2C_FIELD(var_r30, s32 *, 0), &sp4C, &sp30);
block_14:
    var_r25 += 0xC;
    var_r29 -= 1;
    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
loop_15:
    if (var_r29 > temp_r26_2) {
        goto block_12;
    }
    var_r26 = arg1;
    goto loop_20;
block_17:
    if (var_r25 == NULL) {
        goto block_19;
    }
    M2C_FIELD(var_r25, s32 *, 4) = (s32) M2C_FIELD(var_r26, s32 *, 4);
    fn_8_3B7D8(&sp48, var_r25);
    temp_r4_3 = M2C_FIELD(var_r26, s32 *, 8);
    sp28 = sp2C;
    fn_8_4AFDC(var_r25, temp_r4_3, temp_r4_3 + M2C_FIELD(var_r26, M2C_UNK **, 0), &sp48, &sp28);
block_19:
    var_r26 += 0xC;
    var_r25 += 0xC;
    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
loop_20:
    if (var_r26 < var_r27) {
        goto block_17;
    }
    goto block_39;
block_22:
    temp_r25 = var_r29 * 0xC;
    var_r23 = var_r27;
    var_r24 = var_r27 - temp_r25;
    goto loop_26;
block_23:
    if (var_r23 == NULL) {
        goto block_25;
    }
    M2C_FIELD(var_r23, s32 *, 4) = (s32) M2C_FIELD(var_r24, s32 *, 4);
    fn_8_3B7D8(&sp44, var_r23);
    temp_r4_4 = M2C_FIELD(var_r24, s32 *, 8);
    sp20 = sp24;
    fn_8_4AFDC(var_r23, temp_r4_4, temp_r4_4 + M2C_FIELD(var_r24, s32 *, 0), &sp44, &sp20);
block_25:
    var_r24 += 0xC;
    var_r23 += 0xC;
    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
loop_26:
    if (var_r24 < var_r27) {
        goto block_23;
    }
    temp_r4_5 = (temp_r26_2 - var_r29) * 0xC;
    if ((u32) (var_r27 - temp_r4_5) > var_r30) {
        goto block_30;
    }
    if (var_r30 >= var_r27) {
        goto block_30;
    }
    var_r30 += temp_r25;
block_30:
    var_r25_2 = arg1 + temp_r4_5;
    goto loop_38;
block_31:
    var_r27 -= 0xC;
    sp50 = -1U;
    temp_r0 = M2C_FIELD(var_r25_2, u32 *, -0xC);
    var_r25_2 -= 0xC;
    if (temp_r0 >= 0U) {
        goto block_33;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ADC, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    abort();
block_33:
    temp_r4_6 = M2C_FIELD(var_r25_2, u32 *, 0);
    var_r3_2 = &sp50;
    sp54 = temp_r4_6;
    if (temp_r4_6 >= sp50) {
        goto block_35;
    }
    var_r3_2 = &sp54;
block_35:
    temp_r26_3 = *var_r3_2;
    if (var_r27 != var_r25_2) {
        goto block_37;
    }
    fn_8_4B2A8(var_r27, 0, 0, 0, 0);
    fn_8_4AA88(var_r27, temp_r26_3, 1);
    goto loop_38;
block_37:
    fn_8_4AA88(var_r27, temp_r26_3, 0);
    memcpy(M2C_FIELD(var_r27, s32 *, 8), M2C_FIELD(var_r25_2, s32 *, 8), temp_r26_3);
loop_38:
    if (var_r25_2 > arg1) {
        goto block_31;
    }
block_39:
    var_r26_2 = var_r29;
    var_r25_3 = arg1;
    goto loop_48;
block_40:
    sp58 = -1U;
    if ((u32) M2C_FIELD(var_r30, u32 *, 0) >= 0U) {
        goto block_42;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ADC, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    abort();
block_42:
    temp_r4_7 = M2C_FIELD(var_r30, u32 *, 0);
    var_r3_3 = &sp58;
    sp5C = temp_r4_7;
    if (temp_r4_7 >= sp58) {
        goto block_44;
    }
    var_r3_3 = &sp5C;
block_44:
    temp_r27 = *var_r3_3;
    if (var_r25_3 != var_r30) {
        goto block_46;
    }
    fn_8_4B2A8(var_r25_3, 0, 0, 0, 0);
    fn_8_4AA88(var_r25_3, temp_r27, 1);
    goto block_47;
block_46:
    fn_8_4AA88(var_r25_3, temp_r27, 0);
    memcpy(M2C_FIELD(var_r25_3, s32 *, 8), M2C_FIELD(var_r30, s32 *, 8), temp_r27);
block_47:
    var_r25_3 += 0xC;
    var_r26_2 -= 1;
loop_48:
    if (var_r26_2 != 0) {
        goto block_40;
    }
    return;
block_50:
    var_r0 = 1;
    sp60 = 0;
    sp64 = 0;
    sp68 = NULL;
    temp_r3_3 = M2C_FIELD(arg0, u32 *, 0);
    if (temp_r3_3 == 0) {
        goto block_52;
    }
    var_r0 = temp_r3_3;
block_52:
    var_r25_4 = var_r0;
    goto loop_56;
block_53:
    if (var_r25_4 >= (u32) (temp_r26 >> 1U)) {
        goto block_55;
    }
    var_r25_4 *= 2;
    goto loop_56;
block_55:
    var_r25_4 = temp_r26;
loop_56:
    if (temp_r4 > var_r25_4) {
        goto block_53;
    }
    temp_r5 = var_r25_4 * 0xC;
    if (temp_r5 != 0) {
        goto block_59;
    }
    fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_2 = NULL;
    goto block_95;
block_59:
    temp_r0_2 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
    if (temp_r0_2 != 0) {
        goto block_61;
    }
    var_r3_4 = 0;
    goto block_63;
block_61:
    var_r3_4 = 0x1F - CLZ(temp_r0_2);
    if (var_r3_4 < (s32) lbl_8_bss_34) {
        goto block_63;
    }
    var_r3_4 = -1;
block_63:
    if (var_r3_4 == -1) {
        goto block_69;
    }
    var_r4 = lbl_8_bss_24[var_r3_4];
    if (var_r4 == NULL) {
        goto block_69;
    }
    if (var_r4 < (u32) lbl_8_bss_10) {
        goto block_67;
    }
    if (var_r4 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_68;
    }
block_67:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_2 = NULL;
    goto block_95;
block_68:
    lbl_8_bss_24[var_r3_4] = *var_r4;
    goto block_89;
block_69:
    var_r4 = (M2C_UNK *) lbl_8_bss_18;
    var_r7_2 = 1 << (lbl_8_bss_30 + (var_r3_4 + 1));
    if (var_r3_4 != -1) {
        goto block_71;
    }
    var_r7_2 = (temp_r5 + 0xF) & 0xFFFFFFF0;
block_71:
    temp_r0_3 = var_r7_2 + 0x10;
    if (temp_r0_3 <= (u32) lbl_8_bss_1C) {
        goto block_87;
    }
    var_r8_2 = lbl_8_bss_28;
    goto loop_84;
block_73:
    temp_r7 = M2C_FIELD(var_r8_2, s32 *, 8);
    temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_3;
    if (temp_r6 != 0U) {
        goto block_81;
    }
    temp_r4_8 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
    if (temp_r4_8 == NULL) {
        goto block_76;
    }
    *temp_r4_8 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_76:
    temp_r4_9 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
    if (temp_r4_9 == NULL) {
        goto block_78;
    }
    M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
block_78:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r8_2) {
        goto block_80;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_80:
    var_r4 = (M2C_UNK *) var_r8_2;
    goto block_85;
block_81:
    if (temp_r6 <= 0x10U) {
        goto block_83;
    }
    var_r4 = var_r8_2 + temp_r6;
    M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7 - temp_r0_3);
    goto block_85;
block_83:
    var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
loop_84:
    if (var_r8_2 != NULL) {
        goto block_73;
    }
block_85:
    if (var_r8_2 != NULL) {
        goto block_89;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_2 = NULL;
    goto block_95;
block_87:
    temp_r8 = lbl_8_bss_1C - temp_r0_3;
    lbl_8_bss_1C = temp_r8;
    lbl_8_bss_18 += temp_r0_3;
    if (temp_r8 >= (u32) lbl_8_bss_20) {
        goto block_89;
    }
    lbl_8_bss_20 = temp_r8;
block_89:
    if (var_r3_4 != -1) {
        goto block_91;
    }
    M2C_FIELD(var_r4, u32 *, 8) = temp_r5;
    goto block_92;
block_91:
    M2C_FIELD(var_r4, u32 *, 8) = (u32) var_r3_4;
block_92:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_94;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
block_94:
    var_r6_2 = var_r4 + 0x10;
    M2C_FIELD(var_r4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
    lbl_8_bss_2C = (M2C_UNK *) var_r4;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_95:
    sp68 = var_r6_2;
    var_r26_3 = var_r6_2;
    sp60 = var_r25_4;
    temp_r3_4 = M2C_FIELD(arg0, M2C_UNK **, 8);
    var_r25_5 = temp_r3_4;
    temp_r27_2 = temp_r3_4 + (M2C_FIELD(arg0, u32 *, 4) * 0xC);
    goto loop_99;
block_96:
    if (var_r26_3 == NULL) {
        goto block_98;
    }
    M2C_FIELD(var_r26_3, s32 *, 4) = (s32) M2C_FIELD(var_r25_5, s32 *, 4);
    fn_8_3B7D8(&sp40, var_r26_3);
    temp_r4_10 = M2C_FIELD(var_r25_5, s32 *, 8);
    sp18 = sp1C;
    fn_8_4AFDC(var_r26_3, temp_r4_10, temp_r4_10 + M2C_FIELD(var_r25_5, M2C_UNK **, 0), &sp40, &sp18);
block_98:
    var_r25_5 += 0xC;
    var_r26_3 += 0xC;
    sp64 += 1;
loop_99:
    if (var_r25_5 < arg1) {
        goto block_96;
    }
    goto loop_104;
block_101:
    if (var_r26_3 == NULL) {
        goto block_103;
    }
    M2C_FIELD(var_r26_3, s32 *, 4) = (s32) M2C_FIELD(var_r30, s32 *, 4);
    fn_8_3B7D8(&sp3C, var_r26_3);
    temp_r4_11 = M2C_FIELD(var_r30, s32 *, 8);
    sp10 = sp14;
    fn_8_4AFDC(var_r26_3, temp_r4_11, temp_r4_11 + M2C_FIELD(var_r30, s32 *, 0), &sp3C, &sp10);
block_103:
    var_r26_3 += 0xC;
    var_r29 -= 1;
    sp64 += 1;
loop_104:
    if (var_r29 != 0) {
        goto block_101;
    }
    goto loop_109;
block_106:
    if (var_r26_3 == NULL) {
        goto block_108;
    }
    M2C_FIELD(var_r26_3, s32 *, 4) = (s32) M2C_FIELD(var_r25_5, s32 *, 4);
    fn_8_3B7D8(&sp38, var_r26_3);
    temp_r4_12 = M2C_FIELD(var_r25_5, s32 *, 8);
    sp8 = spC;
    fn_8_4AFDC(var_r26_3, temp_r4_12, temp_r4_12 + M2C_FIELD(var_r25_5, M2C_UNK **, 0), &sp38, &sp8);
block_108:
    var_r25_5 += 0xC;
    var_r26_3 += 0xC;
    sp64 += 1;
loop_109:
    if (var_r25_5 < temp_r27_2) {
        goto block_106;
    }
    if (&sp60 == arg0) {
        goto block_112;
    }
    temp_r3_5 = sp60;
    sp60 = M2C_FIELD(arg0, u32 *, 0);
    M2C_FIELD(arg0, u32 *, 0) = temp_r3_5;
    temp_r3_6 = sp68;
    sp68 = M2C_FIELD(arg0, M2C_UNK **, 8);
    M2C_FIELD(arg0, M2C_UNK **, 8) = temp_r3_6;
    temp_r3_7 = sp64;
    sp64 = M2C_FIELD(arg0, u32 *, 4);
    M2C_FIELD(arg0, u32 *, 4) = temp_r3_7;
block_112:
    temp_f1 = fn_8_49ED0(&sp60);
    temp_cr0_eq = sp68 == NULL;
    if (temp_cr0_eq != 0) {
        goto block_136;
    }
    if (temp_cr0_eq != 0) {
        goto block_136;
    }
    temp_r3_8 = sp68 - 0x10;
    if (!((s32) temp_r3_8 & 0xF)) {
        goto block_116;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_116:
    if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) == 0) {
        goto block_118;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_118:
    if (sp68 < (u32) lbl_8_bss_10) {
        goto block_120;
    }
    if (sp68 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_121;
    }
block_120:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_121:
    temp_r4_13 = M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
    if (temp_r4_13 == NULL) {
        goto block_123;
    }
    *temp_r4_13 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
block_123:
    temp_r4_14 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
    if (temp_r4_14 == NULL) {
        goto block_125;
    }
    M2C_FIELD(temp_r4_14, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
block_125:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_8) {
        goto block_127;
    }
    lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
block_127:
    temp_r7_2 = M2C_FIELD(temp_r3_8, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_129;
    }
    var_r6_3 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_129:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_8 + var_r6_3)) {
        goto block_131;
    }
    lbl_8_bss_18 = (u32) temp_r3_8;
    lbl_8_bss_1C += var_r6_3;
    return;
block_131:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_135;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_134;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_8;
block_134:
    M2C_FIELD(temp_r3_8, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (M2C_UNK *) temp_r3_8;
    return;
block_135:
    M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_2];
    lbl_8_bss_24[M2C_FIELD(temp_r3_8, u32 *, 8)] = temp_r3_8;
block_136:
    return;
}