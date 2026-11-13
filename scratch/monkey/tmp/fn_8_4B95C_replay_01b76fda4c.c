#include "types.h"

extern f32 memcpy();              /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B50;

void fn_8_4B95C(void *arg0, u32 arg1, u32 arg2, u8 *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_5;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r30;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r6_2;
    M2C_UNK *var_r8_2;
    f32 temp_f1;
    s32 temp_r25;
    s32 temp_r3;
    s32 temp_r7;
    s32 var_r3_3;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_3;
    s32 var_r7_2;
    s32 var_r8;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r24;
    u32 temp_r29;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r8;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_r0;
    u32 var_r28;
    u32 var_r3_2;
    u32 var_r3_4;
    u32 var_r4;
    u8 *var_r24;
    u8 *var_r4_3;

    if (arg2 == 0) {
        goto block_98;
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
    temp_r24 = var_r6 + lbl_8_bss_1C;
    if (arg2 > temp_r24) {
        goto block_8;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 4) <= (u32) (temp_r24 - arg2)) {
        goto block_9;
    }
block_8:
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    abort();
block_9:
    temp_r3_2 = M2C_FIELD(arg0, u32 *, 4);
    temp_r4 = M2C_FIELD(arg0, u32 *, 0);
    temp_r29 = temp_r3_2 + arg2;
    if (temp_r29 > temp_r4) {
        goto block_22;
    }
    var_r24 = arg3;
    temp_r3_3 = M2C_FIELD(arg0, M2C_UNK **, 8) + temp_r3_2;
    temp_r5 = temp_r3_3 - arg1;
    if ((u32) (temp_r3_3 - (temp_r5 - arg2)) > arg3) {
        goto block_13;
    }
    if (arg3 >= temp_r3_3) {
        goto block_13;
    }
    var_r24 = arg3 + arg2;
block_13:
    if (temp_r5 == 0) {
        goto block_15;
    }
    memmove((temp_r3_3 + arg2) - temp_r5, arg1, temp_r5);
block_15:
    var_r4 = arg1;
    var_r3_2 = arg2;
    if (arg2 == 0) {
        goto block_21;
    }
    temp_r0 = arg2 >> 3U;
    var_ctr_2 = temp_r0;
    if (temp_r0 == 0) {
        goto block_19;
    }
loop_17:
    M2C_FIELD(var_r4, u8 *, 0) = (u8) *var_r24;
    M2C_FIELD(var_r4, u8 *, 1) = (u8) *var_r24;
    M2C_FIELD(var_r4, u8 *, 2) = (u8) *var_r24;
    M2C_FIELD(var_r4, u8 *, 3) = (u8) *var_r24;
    M2C_FIELD(var_r4, u8 *, 4) = (u8) *var_r24;
    M2C_FIELD(var_r4, u8 *, 5) = (u8) *var_r24;
    M2C_FIELD(var_r4, u8 *, 6) = (u8) *var_r24;
    M2C_FIELD(var_r4, u8 *, 7) = (u8) *var_r24;
    var_r4 += 8;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_17;
    }
    var_r3_2 &= 7;
    if (var_r3_2 == 0) {
        goto block_21;
    }
block_19:
    var_ctr_3 = var_r3_2;
loop_20:
    *var_r4 = (u8) *var_r24;
    var_r4 += 1;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_20;
    }
block_21:
    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + arg2);
    return;
block_22:
    temp_r30 = M2C_FIELD(arg0, M2C_UNK **, 8);
    var_r0 = 1;
    temp_r25 = arg1 - temp_r30;
    if (temp_r4 == 0) {
        goto block_24;
    }
    var_r0 = temp_r4;
block_24:
    var_r28 = var_r0;
    goto loop_28;
block_25:
    if (var_r28 >= (u32) (temp_r24 >> 1U)) {
        goto block_27;
    }
    var_r28 *= 2;
    goto loop_28;
block_27:
    var_r28 = temp_r24;
loop_28:
    if (temp_r29 > var_r28) {
        goto block_25;
    }
    if (var_r28 != 0) {
        goto block_31;
    }
    fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_2 = NULL;
    goto block_67;
block_31:
    temp_r0_2 = (u32) (var_r28 - 1) >> lbl_8_bss_30;
    if (temp_r0_2 != 0) {
        goto block_33;
    }
    var_r3_3 = 0;
    goto block_35;
block_33:
    var_r3_3 = 0x1F - CLZ(temp_r0_2);
    if (var_r3_3 < (s32) lbl_8_bss_34) {
        goto block_35;
    }
    var_r3_3 = -1;
block_35:
    if (var_r3_3 == -1) {
        goto block_41;
    }
    var_r4_2 = lbl_8_bss_24[var_r3_3];
    if (var_r4_2 == NULL) {
        goto block_41;
    }
    if (var_r4_2 < (u32) lbl_8_bss_10) {
        goto block_39;
    }
    if (var_r4_2 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_40;
    }
block_39:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_2 = NULL;
    goto block_67;
block_40:
    lbl_8_bss_24[var_r3_3] = *var_r4_2;
    goto block_61;
block_41:
    var_r4_2 = (M2C_UNK *) lbl_8_bss_18;
    var_r7_2 = 1 << (lbl_8_bss_30 + (var_r3_3 + 1));
    if (var_r3_3 != -1) {
        goto block_43;
    }
    var_r7_2 = (var_r28 + 0xF) & 0xFFFFFFF0;
block_43:
    temp_r0_3 = var_r7_2 + 0x10;
    if (temp_r0_3 <= (u32) lbl_8_bss_1C) {
        goto block_59;
    }
    var_r8_2 = lbl_8_bss_28;
    goto loop_56;
block_45:
    temp_r7 = M2C_FIELD(var_r8_2, s32 *, 8);
    temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_3;
    if (temp_r6 != 0U) {
        goto block_53;
    }
    temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_48;
    }
    *temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_48:
    temp_r4_3 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
    if (temp_r4_3 == NULL) {
        goto block_50;
    }
    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
block_50:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r8_2) {
        goto block_52;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_52:
    var_r4_2 = (M2C_UNK *) var_r8_2;
    goto block_57;
block_53:
    if (temp_r6 <= 0x10U) {
        goto block_55;
    }
    var_r4_2 = var_r8_2 + temp_r6;
    M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7 - temp_r0_3);
    goto block_57;
block_55:
    var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
loop_56:
    if (var_r8_2 != NULL) {
        goto block_45;
    }
block_57:
    if (var_r8_2 != NULL) {
        goto block_61;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r6_2 = NULL;
    goto block_67;
block_59:
    temp_r8 = lbl_8_bss_1C - temp_r0_3;
    lbl_8_bss_1C = temp_r8;
    lbl_8_bss_18 += temp_r0_3;
    if (temp_r8 >= (u32) lbl_8_bss_20) {
        goto block_61;
    }
    lbl_8_bss_20 = temp_r8;
block_61:
    if (var_r3_3 != -1) {
        goto block_63;
    }
    M2C_FIELD(var_r4_2, u32 *, 8) = var_r28;
    goto block_64;
block_63:
    M2C_FIELD(var_r4_2, u32 *, 8) = (u32) var_r3_3;
block_64:
    M2C_FIELD(var_r4_2, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_66;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_2;
block_66:
    var_r6_2 = var_r4_2 + 0x10;
    M2C_FIELD(var_r4_2, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
    lbl_8_bss_2C = (M2C_UNK *) var_r4_2;
    M2C_FIELD(var_r4_2, s32 *, 0xC) = 0;
block_67:
    M2C_FIELD(arg0, M2C_UNK **, 8) = var_r6_2;
    var_r3_4 = arg2;
    var_r4_3 = M2C_FIELD(arg0, M2C_UNK **, 8) + temp_r25;
    if (arg2 == 0) {
        goto block_73;
    }
    temp_r0_4 = arg2 >> 3U;
    var_ctr_4 = temp_r0_4;
    if (temp_r0_4 == 0) {
        goto block_71;
    }
loop_69:
    M2C_FIELD(var_r4_3, u8 *, 0) = *arg3;
    M2C_FIELD(var_r4_3, u8 *, 1) = (u8) *arg3;
    M2C_FIELD(var_r4_3, u8 *, 2) = (u8) *arg3;
    M2C_FIELD(var_r4_3, u8 *, 3) = (u8) *arg3;
    M2C_FIELD(var_r4_3, u8 *, 4) = (u8) *arg3;
    M2C_FIELD(var_r4_3, u8 *, 5) = (u8) *arg3;
    M2C_FIELD(var_r4_3, u8 *, 6) = (u8) *arg3;
    M2C_FIELD(var_r4_3, u8 *, 7) = (u8) *arg3;
    var_r4_3 += 8;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_69;
    }
    var_r3_4 &= 7;
    if (var_r3_4 == 0) {
        goto block_73;
    }
block_71:
    var_ctr_5 = var_r3_4;
loop_72:
    *var_r4_3 = *arg3;
    var_r4_3 += 1;
    var_ctr_5 -= 1;
    if (var_ctr_5 != 0) {
        goto loop_72;
    }
block_73:
    if (temp_r30 == NULL) {
        goto block_97;
    }
    memcpy(M2C_FIELD(arg0, M2C_UNK **, 8), temp_r30, temp_r25);
    temp_r4_4 = temp_r30 + temp_r25;
    temp_f1 = memcpy(M2C_FIELD(arg0, M2C_UNK **, 8) + (temp_r25 + arg2), temp_r4_4, (temp_r30 + M2C_FIELD(arg0, u32 *, 4)) - temp_r4_4);
    if (temp_r30 == NULL) {
        goto block_97;
    }
    temp_r3_4 = temp_r30 - 0x10;
    if (!((s32) temp_r3_4 & 0xF)) {
        goto block_77;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_97;
block_77:
    if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) == 0) {
        goto block_79;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_97;
block_79:
    if (temp_r30 < (u32) lbl_8_bss_10) {
        goto block_81;
    }
    if (temp_r30 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_82;
    }
block_81:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_97;
block_82:
    temp_r4_5 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_84;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_84:
    temp_r4_6 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
    if (temp_r4_6 == NULL) {
        goto block_86;
    }
    M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
block_86:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_4) {
        goto block_88;
    }
    lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_88:
    temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_90;
    }
    var_r6_3 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_90:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_4 + var_r6_3)) {
        goto block_92;
    }
    lbl_8_bss_18 = (u32) temp_r3_4;
    lbl_8_bss_1C += var_r6_3;
    goto block_97;
block_92:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_96;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_95;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
block_95:
    M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (M2C_UNK *) temp_r3_4;
    goto block_97;
block_96:
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_2];
    lbl_8_bss_24[M2C_FIELD(temp_r3_4, u32 *, 8)] = temp_r3_4;
block_97:
    M2C_FIELD(arg0, u32 *, 4) = temp_r29;
    M2C_FIELD(arg0, u32 *, 0) = var_r28;
block_98:
    return;
}