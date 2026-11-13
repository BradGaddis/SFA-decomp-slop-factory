#include "types.h"

extern f32 fn_8_3B7D8();                  /* extern */
extern M2C_UNK memcpy();                     /* extern */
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
__declspec(section ".data") extern u8 lbl_8_data_2633;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_E58;

void fn_8_4AA88(u8 *arg0, u32 arg1, u8 arg2) {
    u32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r5_2;
    M2C_UNK *var_r28;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r8_2;
    f32 temp_f1;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r7;
    s32 var_r3_3;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7_2;
    s32 var_r8;
    u32 *var_r3_2;
    u32 temp_r0;
    u32 temp_r11;
    u32 temp_r3_2;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 var_ctr;
    u32 var_r29;

    temp_f1 = fn_8_3B7D8(&sp8, arg0);
    var_r8 = lbl_8_bss_30;
    var_r6 = 0;
    var_r7 = lbl_8_bss_24;
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 <= 0U) {
        goto block_5;
    }
loop_1:
    var_r3 = *var_r7;
    var_r5 = 0;
    goto loop_3;
block_2:
    var_r3 = *var_r3;
    var_r5 += 1;
loop_3:
    if (var_r3 != NULL) {
        goto block_2;
    }
    var_r7 += 4;
    temp_r3 = 1 << (var_r8 + 1);
    var_r8 += 1;
    var_r6 += (temp_r3 + 0x10) * var_r5;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_1;
    }
block_5:
    if (arg1 <= (u32) (var_r6 + (lbl_8_bss_1C - 1))) {
        goto block_7;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_E58, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    abort();
block_7:
    if (arg1 <= (u32) M2C_FIELD(arg0, u32 *, 4)) {
        goto block_79;
    }
    spC = 3;
    if ((u32) M2C_FIELD(arg0, u32 *, 4) >= 3U) {
        goto block_10;
    }
    var_r3_2 = &spC;
    goto block_11;
block_10:
    var_r3_2 = arg0 + 4;
block_11:
    var_r29 = *var_r3_2;
    goto loop_13;
block_12:
    var_r29 = ((var_r29 * 2) + 3) - ((var_r29 * 2) & 2);
loop_13:
    if (var_r29 < arg1) {
        goto block_12;
    }
    temp_r5 = var_r29 + 1;
    if (temp_r5 != 0) {
        goto block_16;
    }
    fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r28 = NULL;
    goto block_52;
block_16:
    temp_r0 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_18;
    }
    var_r3_3 = 0;
    goto block_20;
block_18:
    var_r3_3 = 0x1F - CLZ(temp_r0);
    if (var_r3_3 < (s32) lbl_8_bss_34) {
        goto block_20;
    }
    var_r3_3 = -1;
block_20:
    if (var_r3_3 == -1) {
        goto block_26;
    }
    var_r4 = lbl_8_bss_24[var_r3_3];
    if (var_r4 == NULL) {
        goto block_26;
    }
    if (var_r4 < (u32) lbl_8_bss_10) {
        goto block_24;
    }
    if (var_r4 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_25;
    }
block_24:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r28 = NULL;
    goto block_52;
block_25:
    lbl_8_bss_24[var_r3_3] = *var_r4;
    goto block_46;
block_26:
    var_r4 = (M2C_UNK *) lbl_8_bss_18;
    var_r7_2 = 1 << (lbl_8_bss_30 + (var_r3_3 + 1));
    if (var_r3_3 != -1) {
        goto block_28;
    }
    var_r7_2 = (temp_r5 + 0xF) & 0xFFFFFFF0;
block_28:
    temp_r11 = var_r7_2 + 0x10;
    if (temp_r11 <= (u32) lbl_8_bss_1C) {
        goto block_44;
    }
    var_r8_2 = lbl_8_bss_28;
    goto loop_41;
block_30:
    temp_r7 = M2C_FIELD(var_r8_2, s32 *, 8);
    temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r11;
    if (temp_r6 != 0U) {
        goto block_38;
    }
    temp_r4 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_33;
    }
    *temp_r4 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_33:
    temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_35;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
block_35:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r8_2) {
        goto block_37;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_37:
    var_r4 = (M2C_UNK *) var_r8_2;
    goto block_42;
block_38:
    if (temp_r6 <= 0x10U) {
        goto block_40;
    }
    var_r4 = var_r8_2 + temp_r6;
    M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7 - temp_r11);
    goto block_42;
block_40:
    var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
loop_41:
    if (var_r8_2 != NULL) {
        goto block_30;
    }
block_42:
    if (var_r8_2 != NULL) {
        goto block_46;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r28 = NULL;
    goto block_52;
block_44:
    temp_r7_2 = lbl_8_bss_1C - temp_r11;
    lbl_8_bss_1C = temp_r7_2;
    lbl_8_bss_18 += temp_r11;
    if (temp_r7_2 >= (u32) lbl_8_bss_20) {
        goto block_46;
    }
    lbl_8_bss_20 = temp_r7_2;
block_46:
    if (var_r3_3 != -1) {
        goto block_48;
    }
    M2C_FIELD(var_r4, s32 *, 8) = temp_r5;
    goto block_49;
block_48:
    M2C_FIELD(var_r4, s32 *, 8) = var_r3_3;
block_49:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_51;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
block_51:
    var_r28 = var_r4 + 0x10;
    M2C_FIELD(var_r4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
    lbl_8_bss_2C = (M2C_UNK *) var_r4;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_52:
    if ((M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 8) == NULL) {
        goto block_78;
    }
    if (arg2 == 0) {
        goto block_55;
    }
    memcpy(var_r28, M2C_FIELD(arg0, u32 *, 0));
block_55:
    temp_r5_2 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if (temp_r5_2 == NULL) {
        goto block_78;
    }
    temp_r3_2 = temp_r5_2 - 0x10;
    if (!(temp_r3_2 & 0xF)) {
        goto block_58;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_78;
block_58:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_60;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_78;
block_60:
    if (temp_r5_2 < (u32) lbl_8_bss_10) {
        goto block_62;
    }
    if (temp_r5_2 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_63;
    }
block_62:
    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_78;
block_63:
    temp_r4_3 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_65;
    }
    *temp_r4_3 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_65:
    temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
    if (temp_r4_4 == NULL) {
        goto block_67;
    }
    M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
block_67:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_69;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_69:
    temp_r7_3 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_71;
    }
    var_r6_2 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_71:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_2 + var_r6_2)) {
        goto block_73;
    }
    lbl_8_bss_18 = temp_r3_2;
    lbl_8_bss_1C += var_r6_2;
    goto block_78;
block_73:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_77;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_76;
    }
    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_2;
block_76:
    M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (M2C_UNK *) temp_r3_2;
    goto block_78;
block_77:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_24[temp_r7_3];
    lbl_8_bss_24[M2C_FIELD(temp_r3_2, u32 *, 8)] = (M2C_UNK *) temp_r3_2;
block_78:
    M2C_FIELD(arg0, M2C_UNK **, 8) = var_r28;
    M2C_FIELD(arg0, u32 *, 4) = var_r29;
block_79:
    temp_r4_5 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if (temp_r4_5 == NULL) {
        goto block_81;
    }
    *(temp_r4_5 + arg1) = lbl_8_data_2633;
block_81:
    M2C_FIELD(arg0, u32 *, 0) = arg1;
    return;
}