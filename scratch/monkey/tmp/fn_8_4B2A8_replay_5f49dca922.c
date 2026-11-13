#include "types.h"

f32 fn_8_3B7D8(M2C_UNK *, void *);                  /* extern */
M2C_UNK memcpy(M2C_UNK *, u32, s32);                /* extern */
M2C_UNK memset(void *, u8, u32);                    /* extern */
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
__declspec(section ".data") extern u8 lbl_8_data_2630;
__declspec(section ".data") extern u8 lbl_8_data_2631;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_E8C;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_EB4;

void *fn_8_4B2A8(void *arg0, u32 arg1, u32 arg2, u32 arg3, u8 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u32 sp14;
    M2C_UNK sp10;
    M2C_UNK spC;
    u32 sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_5;
    M2C_UNK **var_r7;
    M2C_UNK **var_r7_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r5_3;
    M2C_UNK *temp_r6_2;
    M2C_UNK *var_r27;
    M2C_UNK *var_r3_2;
    M2C_UNK *var_r3_3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r8_3;
    f32 var_f1;
    s32 temp_cr0_eq;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4_4;
    s32 temp_r5_2;
    s32 temp_r7;
    s32 var_r3_4;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r7_3;
    s32 var_r8;
    s32 var_r8_2;
    u32 *var_r3;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r24;
    u32 temp_r24_2;
    u32 temp_r26;
    u32 temp_r30;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r8;
    u32 var_ctr;
    u32 var_ctr_2;
    u8 *temp_r4_7;

    sp8 = arg2;
    if (arg1 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
        goto block_2;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_E8C, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    abort();
block_2:
    var_r3 = &sp8;
    temp_r4 = M2C_FIELD(arg0, u32 *, 0) - arg1;
    sp14 = temp_r4;
    if (temp_r4 >= sp8) {
        goto block_4;
    }
    var_r3 = &sp14;
block_4:
    temp_r26 = *var_r3;
    var_f1 = fn_8_3B7D8(&sp10, arg0);
    var_r8 = lbl_8_bss_30;
    var_r6 = 0;
    var_r7 = lbl_8_bss_24;
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 <= 0U) {
        goto block_9;
    }
loop_5:
    var_r3_2 = *var_r7;
    var_r5 = 0;
    goto loop_7;
block_6:
    var_r3_2 = *var_r3_2;
    var_r5 += 1;
loop_7:
    if (var_r3_2 != NULL) {
        goto block_6;
    }
    var_r7 += 4;
    temp_r3 = 1 << (var_r8 + 1);
    var_r8 += 1;
    var_r6 += (temp_r3 + 0x10) * var_r5;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_5;
    }
block_9:
    if (arg3 > (u32) (var_r6 + (lbl_8_bss_1C - 1))) {
        goto block_16;
    }
    temp_r24 = M2C_FIELD(arg0, u32 *, 0);
    var_f1 = fn_8_3B7D8(&spC, arg0);
    var_r8_2 = lbl_8_bss_30;
    var_r6_2 = 0;
    var_r7_2 = lbl_8_bss_24;
    var_ctr_2 = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 <= 0U) {
        goto block_15;
    }
loop_11:
    var_r3_3 = *var_r7_2;
    var_r5_2 = 0;
    goto loop_13;
block_12:
    var_r3_3 = *var_r3_3;
    var_r5_2 += 1;
loop_13:
    if (var_r3_3 != NULL) {
        goto block_12;
    }
    var_r7_2 += 4;
    temp_r3_2 = 1 << (var_r8_2 + 1);
    var_r8_2 += 1;
    var_r6_2 += (temp_r3_2 + 0x10) * var_r5_2;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0U) {
        goto loop_11;
    }
block_15:
    if ((u32) (temp_r24 - temp_r26) <= (u32) ((var_r6_2 + (lbl_8_bss_1C - 1)) - arg3)) {
        goto block_17;
    }
block_16:
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_EB4, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    abort();
block_17:
    temp_r5 = M2C_FIELD(arg0, u32 *, 0);
    temp_r30 = arg3 + (temp_r5 - temp_r26);
    if (temp_r30 <= (u32) M2C_FIELD(arg0, u32 *, 4)) {
        goto block_87;
    }
    temp_r24_2 = (temp_r30 + 3) - (temp_r30 & 3);
    temp_r5_2 = temp_r24_2 + 1;
    if (temp_r5_2 != 0) {
        goto block_20;
    }
    fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r27 = NULL;
    goto block_56;
block_20:
    temp_r0 = (u32) (temp_r5_2 - 1) >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_22;
    }
    var_r3_4 = 0;
    goto block_24;
block_22:
    var_r3_4 = 0x1F - CLZ(temp_r0);
    if (var_r3_4 < (s32) lbl_8_bss_34) {
        goto block_24;
    }
    var_r3_4 = -1;
block_24:
    if (var_r3_4 == -1) {
        goto block_30;
    }
    var_r4 = lbl_8_bss_24[var_r3_4];
    if (var_r4 == NULL) {
        goto block_30;
    }
    if (var_r4 < (u32) lbl_8_bss_10) {
        goto block_28;
    }
    if (var_r4 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_29;
    }
block_28:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r27 = NULL;
    goto block_56;
block_29:
    lbl_8_bss_24[var_r3_4] = *var_r4;
    goto block_50;
block_30:
    var_r4 = (M2C_UNK *) lbl_8_bss_18;
    var_r7_3 = 1 << (lbl_8_bss_30 + (var_r3_4 + 1));
    if (var_r3_4 != -1) {
        goto block_32;
    }
    var_r7_3 = (temp_r5_2 + 0xF) & 0xFFFFFFF0;
block_32:
    temp_r0_2 = var_r7_3 + 0x10;
    if (temp_r0_2 <= (u32) lbl_8_bss_1C) {
        goto block_48;
    }
    var_r8_3 = lbl_8_bss_28;
    goto loop_45;
block_34:
    temp_r7 = M2C_FIELD(var_r8_3, s32 *, 8);
    temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_2;
    if (temp_r6 != 0U) {
        goto block_42;
    }
    temp_r4_2 = M2C_FIELD(var_r8_3, M2C_UNK ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_37;
    }
    *temp_r4_2 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
block_37:
    temp_r4_3 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
    if (temp_r4_3 == NULL) {
        goto block_39;
    }
    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_3, M2C_UNK ***, 4);
block_39:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r8_3) {
        goto block_41;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
block_41:
    var_r4 = (M2C_UNK *) var_r8_3;
    goto block_46;
block_42:
    if (temp_r6 <= 0x10U) {
        goto block_44;
    }
    var_r4 = var_r8_3 + temp_r6;
    M2C_FIELD(var_r8_3, s32 *, 8) = (s32) (temp_r7 - temp_r0_2);
    goto block_46;
block_44:
    var_r8_3 = M2C_FIELD(var_r8_3, M2C_UNK **, 0);
loop_45:
    if (var_r8_3 != NULL) {
        goto block_34;
    }
block_46:
    if (var_r8_3 != NULL) {
        goto block_50;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r27 = NULL;
    goto block_56;
block_48:
    temp_r8 = lbl_8_bss_1C - temp_r0_2;
    lbl_8_bss_1C = temp_r8;
    lbl_8_bss_18 += temp_r0_2;
    if (temp_r8 >= (u32) lbl_8_bss_20) {
        goto block_50;
    }
    lbl_8_bss_20 = temp_r8;
block_50:
    if (var_r3_4 != -1) {
        goto block_52;
    }
    M2C_FIELD(var_r4, s32 *, 8) = temp_r5_2;
    goto block_53;
block_52:
    M2C_FIELD(var_r4, s32 *, 8) = var_r3_4;
block_53:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_55;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
block_55:
    var_r27 = var_r4 + 0x10;
    M2C_FIELD(var_r4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
    lbl_8_bss_2C = (M2C_UNK *) var_r4;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_56:
    if ((M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 8) == NULL) {
        goto block_58;
    }
    memcpy(var_r27, arg1);
block_58:
    if (arg3 == 0U) {
        goto block_60;
    }
    memset(var_r27 + arg1, arg4, arg3);
block_60:
    temp_r6_2 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if (temp_r6_2 == NULL) {
        goto block_62;
    }
    temp_r4_4 = arg1 + temp_r26;
    memcpy(var_r27 + (arg1 + arg3), temp_r6_2 + temp_r4_4, M2C_FIELD(arg0, u32 *, 0) - temp_r4_4);
block_62:
    *(var_r27 + temp_r30) = lbl_8_data_2630;
    temp_r5_3 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_cr0_eq = temp_r5_3 == NULL;
    if (temp_cr0_eq != 0) {
        goto block_86;
    }
    if (temp_cr0_eq != 0) {
        goto block_86;
    }
    temp_r3_3 = temp_r5_3 - 0x10;
    if (!(temp_r3_3 & 0xF)) {
        goto block_66;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_86;
block_66:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_68;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_86;
block_68:
    if (temp_r5_3 < (u32) lbl_8_bss_10) {
        goto block_70;
    }
    if (temp_r5_3 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_71;
    }
block_70:
    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_86;
block_71:
    temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_73;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_73:
    temp_r4_6 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
    if (temp_r4_6 == NULL) {
        goto block_75;
    }
    M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
block_75:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_3) {
        goto block_77;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_77:
    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_79;
    }
    var_r6_3 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_79:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_3 + var_r6_3)) {
        goto block_81;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_3;
    goto block_86;
block_81:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_85;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_84;
    }
    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_3;
block_84:
    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (M2C_UNK *) temp_r3_3;
    goto block_86;
block_85:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_24[temp_r7_2];
    lbl_8_bss_24[M2C_FIELD(temp_r3_3, u32 *, 8)] = (M2C_UNK *) temp_r3_3;
block_86:
    M2C_FIELD(arg0, M2C_UNK **, 8) = var_r27;
    M2C_FIELD(arg0, u32 *, 4) = temp_r24_2;
    M2C_FIELD(arg0, u32 *, 0) = temp_r30;
    goto block_91;
block_87:
    temp_r0_3 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if (temp_r0_3 == NULL) {
        goto block_91;
    }
    temp_r4_7 = temp_r0_3 + arg1;
    memmove((u32) (temp_r4_7 + arg3), (u32) (temp_r4_7 + temp_r26), temp_r5 - (arg1 + temp_r26));
    if (arg3 == 0U) {
        goto block_90;
    }
    memset(M2C_FIELD(arg0, M2C_UNK **, 8) + arg1, arg4, arg3);
block_90:
    *(M2C_FIELD(arg0, M2C_UNK **, 8) + temp_r30) = lbl_8_data_2631;
    M2C_FIELD(arg0, u32 *, 0) = temp_r30;
block_91:
    return arg0;
}