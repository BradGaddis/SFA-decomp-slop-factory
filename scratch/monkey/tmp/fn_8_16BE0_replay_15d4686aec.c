#include "types.h"

extern M2C_UNK fn_8_3B7DC(); /* extern */
extern M2C_UNK fn_8_3C03C(); /* extern */
extern M2C_UNK fn_8_3C618();                 /* extern */
extern f32 fn_8_4131C();    /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern M2C_UNK fn_8_7634();                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1124;
__declspec(section ".data") extern M2C_UNK lbl_8_data_11E4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1A6C;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_16BE0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    void *sp44;
    M2C_UNK *sp40;
    void **sp3C;
    M2C_UNK *sp38;
    void **sp34;
    M2C_UNK *sp30;
    void **sp2C;
    M2C_UNK *sp28;
    void **sp24;
    s32 sp20;
    s32 sp1C;
    M2C_UNK sp18;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_8;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    s32 temp_r4;
    s32 var_r26;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u8 temp_r5_2;
    u8 temp_r7;
    void **temp_r3_7;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    void *temp_r5;
    u8 *var_r28;

    var_r28 = arg4;
    temp_r3 = fn_8_4AB4(0x2C);
    if (temp_r3 == NULL) {
        goto block_4;
    }
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3, s32 *, 4) = 0;
    temp_r5 = temp_r3 + 0xC;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_11E4;
    M2C_FIELD(temp_r3, s32 *, 8) = 0;
    M2C_FIELD(temp_r3, s32 *, 0xC) = 0;
    M2C_FIELD(temp_r3, u8 *, 0x10) = sp10;
    M2C_FIELD(temp_r3, void **, 0x14) = temp_r5;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_1A6C;
    M2C_FIELD(temp_r3, void **, 0x18) = arg0;
    M2C_FIELD(temp_r3, s32 *, 0x1C) = arg1;
    M2C_FIELD(temp_r3, s32 *, 0x20) = 0;
    M2C_FIELD(temp_r3, u32 *, 0x24) = 0U;
    M2C_FIELD(temp_r3, s32 *, 0x28) = 0;
    fn_8_3C03C(temp_r3 + 0x20, arg3, temp_r5, sp10, &lbl_8_data_11E4, 0);
    var_r26 = 0;
    goto loop_3;
block_2:
    temp_r5_2 = M2C_FIELD(var_r28, u8 *, 2);
    temp_r4 = (M2C_FIELD(var_r28, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(var_r28, u8 *, 1) << 8) & 0xFF00);
    temp_r7 = M2C_FIELD(var_r28, u8 *, 3);
    var_r28 += 4;
    sp20 = (((temp_r4 & ~0xFF0000) | ((temp_r5_2 << 0x10) & 0xFF0000)) & ~0xFF000000) | (temp_r7 << 0x18);
    fn_8_3B7DC(temp_r3 + 0x20, M2C_FIELD(temp_r3, s32 *, 0x28) + (M2C_FIELD(temp_r3, u32 *, 0x24) * 4), 1, &sp20, temp_r7);
    var_r26 += 1;
loop_3:
    if (var_r26 < arg3) {
        goto block_2;
    }
block_4:
    temp_r3_2 = fn_8_4AB4(0x38);
    if (temp_r3_2 == NULL) {
        goto block_6;
    }
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3_2, s32 *, 4) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_11E4;
    M2C_FIELD(temp_r3_2, s32 *, 8) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0xC) = 0;
    M2C_FIELD(temp_r3_2, u8 *, 0x10) = spC;
    M2C_FIELD(temp_r3_2, void **, 0x14) = (void *) (temp_r3_2 + 0xC);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1124;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_2, u8 *, 0x20) = sp14;
    M2C_FIELD(temp_r3_2, void **, 0x24) = (void *) (temp_r3_2 + 0x1C);
block_6:
    M2C_FIELD(M2C_FIELD(temp_r3_2, M2C_UNK **, 0), M2C_UNK (**)(void *, void *), 0xAC)(temp_r3_2, arg0);
    temp_r3_3 = fn_8_4AB4(0x2C);
    if (temp_r3_3 == NULL) {
        goto block_10;
    }
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3_3, s32 *, 4) = 0;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_11E4;
    M2C_FIELD(temp_r3_3, s32 *, 8) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0xC) = 0;
    M2C_FIELD(temp_r3_3, u8 *, 0x10) = sp8;
    M2C_FIELD(temp_r3_3, void **, 0x14) = (void *) (temp_r3_3 + 0xC);
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1A6C;
    M2C_FIELD(temp_r3_3, void **, 0x18) = (void *) M2C_FIELD(temp_r3, void **, 0x18);
    M2C_FIELD(temp_r3_3, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x1C);
    M2C_FIELD(temp_r3_3, s32 *, 0x20) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x24) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x28) = 0;
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x24) == 0) {
        goto block_9;
    }
    fn_8_3C618(temp_r3_3 + 0x20, temp_r3 + 0x20);
block_9:
block_10:
    fn_8_7634(&sp3C, temp_r3_3);
    temp_f1 = M2C_FIELD(M2C_FIELD(temp_r3_2, M2C_UNK **, 0), f32 (**)(void *, s32, void ***), 0x3C)(temp_r3_2, arg0 + 0x84, &sp3C);
    if (sp40 == NULL) {
        goto block_38;
    }
    temp_r0 = *sp40 - 1;
    *sp40 = temp_r0;
    if (temp_r0 != NULL) {
        goto block_37;
    }
    if (sp40 == NULL) {
        goto block_35;
    }
    temp_r3_4 = sp40 - 0x10;
    if (!((s32) temp_r3_4 & 0xF)) {
        goto block_15;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_35;
block_15:
    if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) == 0) {
        goto block_17;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_35;
block_17:
    if (sp40 < (u32) lbl_8_bss_10) {
        goto block_19;
    }
    if (sp40 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_20;
    }
block_19:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_35;
block_20:
    temp_r4_2 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_22;
    }
    *temp_r4_2 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_22:
    temp_r4_3 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
    if (temp_r4_3 == NULL) {
        goto block_24;
    }
    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
block_24:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_4) {
        goto block_26;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_26:
    temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
    var_r6 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_28;
    }
    var_r6 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_28:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_4 + var_r6)) {
        goto block_30;
    }
    lbl_8_bss_18 = temp_r3_4;
    lbl_8_bss_1C += var_r6;
    goto block_35;
block_30:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_34;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_33;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
block_33:
    M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_4;
    goto block_35;
block_34:
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
block_35:
    if (sp3C == NULL) {
        goto block_37;
    }
    M2C_FIELD(*sp3C, M2C_UNK (**)(M2C_UNK), 8)(1);
block_37:
    sp40 = NULL;
    sp3C = NULL;
block_38:
    fn_8_7634(&sp34, temp_r3_2);
    temp_f1_2 = M2C_FIELD(M2C_FIELD(temp_r3, M2C_UNK **, 0), f32 (**)(void *, s32, void ***), 0x3C)(temp_r3, arg0 + 0x74, &sp34);
    if (sp38 == NULL) {
        goto block_66;
    }
    temp_r0_2 = *sp38 - 1;
    *sp38 = temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_65;
    }
    if (sp38 == NULL) {
        goto block_63;
    }
    temp_r3_5 = sp38 - 0x10;
    if (!((s32) temp_r3_5 & 0xF)) {
        goto block_43;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_63;
block_43:
    if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) == 0) {
        goto block_45;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_63;
block_45:
    if (sp38 < (u32) lbl_8_bss_10) {
        goto block_47;
    }
    if (sp38 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_48;
    }
block_47:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_63;
block_48:
    temp_r4_4 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
    if (temp_r4_4 == NULL) {
        goto block_50;
    }
    *temp_r4_4 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_50:
    temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
    if (temp_r4_5 == NULL) {
        goto block_52;
    }
    M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
block_52:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_5) {
        goto block_54;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_54:
    temp_r7_3 = M2C_FIELD(temp_r3_5, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_56;
    }
    var_r6_2 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_56:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_5 + var_r6_2)) {
        goto block_58;
    }
    lbl_8_bss_18 = temp_r3_5;
    lbl_8_bss_1C += var_r6_2;
    goto block_63;
block_58:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_62;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_61;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
block_61:
    M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_5;
    goto block_63;
block_62:
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_3 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = temp_r3_5;
block_63:
    if (sp34 == NULL) {
        goto block_65;
    }
    M2C_FIELD(*sp34, M2C_UNK (**)(M2C_UNK), 8)(1);
block_65:
    sp38 = NULL;
    sp34 = NULL;
block_66:
    if (arg2 != -1) {
        goto block_95;
    }
    fn_8_7634(&sp2C, temp_r3);
    sp1C = arg0 + 0x138;
    temp_f1_3 = fn_8_4131C(&sp18, arg0 + 0x134, &sp1C, &sp2C);
    if (sp30 == NULL) {
        goto block_123;
    }
    temp_r0_3 = *sp30 - 1;
    *sp30 = temp_r0_3;
    if (temp_r0_3 != NULL) {
        goto block_94;
    }
    if (sp30 == NULL) {
        goto block_92;
    }
    temp_r3_6 = sp30 - 0x10;
    if (!((s32) temp_r3_6 & 0xF)) {
        goto block_72;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_92;
block_72:
    if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) == 0) {
        goto block_74;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_92;
block_74:
    if (sp30 < (u32) lbl_8_bss_10) {
        goto block_76;
    }
    if (sp30 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_77;
    }
block_76:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_92;
block_77:
    temp_r4_6 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
    if (temp_r4_6 == NULL) {
        goto block_79;
    }
    *temp_r4_6 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_79:
    temp_r4_7 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
    if (temp_r4_7 == NULL) {
        goto block_81;
    }
    M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
block_81:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_6) {
        goto block_83;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_83:
    temp_r7_4 = M2C_FIELD(temp_r3_6, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_85;
    }
    var_r6_3 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
block_85:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_6 + var_r6_3)) {
        goto block_87;
    }
    lbl_8_bss_18 = temp_r3_6;
    lbl_8_bss_1C += var_r6_3;
    goto block_92;
block_87:
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_91;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_90;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
block_90:
    M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_6;
    goto block_92;
block_91:
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_4 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = temp_r3_6;
block_92:
    if (sp2C == NULL) {
        goto block_94;
    }
    M2C_FIELD(*sp2C, M2C_UNK (**)(M2C_UNK), 8)(1);
block_94:
    sp30 = NULL;
    sp2C = NULL;
    return;
block_95:
    fn_8_7634(&sp24, temp_r3);
    sp44 = arg0;
    sp48 = arg2;
    sp4C = 0;
    sp50 = 0;
    temp_r3_7 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x148), void ***, 8);
    temp_f1_4 = M2C_FIELD(*temp_r3_7, f32 (**)(void **, void **, void ***), 0x3C)(temp_r3_7, &sp44, &sp24);
    if (sp28 == NULL) {
        goto block_123;
    }
    temp_r0_4 = *sp28 - 1;
    *sp28 = temp_r0_4;
    if (temp_r0_4 != NULL) {
        goto block_122;
    }
    if (sp28 == NULL) {
        goto block_120;
    }
    temp_r3_8 = sp28 - 0x10;
    if (!((s32) temp_r3_8 & 0xF)) {
        goto block_100;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_120;
block_100:
    if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) == 0) {
        goto block_102;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_120;
block_102:
    if (sp28 < (u32) lbl_8_bss_10) {
        goto block_104;
    }
    if (sp28 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_105;
    }
block_104:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_120;
block_105:
    temp_r4_8 = M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
    if (temp_r4_8 == NULL) {
        goto block_107;
    }
    *temp_r4_8 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
block_107:
    temp_r4_9 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
    if (temp_r4_9 == NULL) {
        goto block_109;
    }
    M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
block_109:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_8) {
        goto block_111;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
block_111:
    temp_r7_5 = M2C_FIELD(temp_r3_8, u32 *, 8);
    var_r6_4 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_5 < (u32) lbl_8_bss_34) {
        goto block_113;
    }
    var_r6_4 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
block_113:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_8 + var_r6_4)) {
        goto block_115;
    }
    lbl_8_bss_18 = temp_r3_8;
    lbl_8_bss_1C += var_r6_4;
    goto block_120;
block_115:
    if (temp_r7_5 < (u32) lbl_8_bss_34) {
        goto block_119;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_118;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_8;
block_118:
    M2C_FIELD(temp_r3_8, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_8;
    goto block_120;
block_119:
    M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_5 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_8, u32 *, 8) * 4)) = temp_r3_8;
block_120:
    if (sp24 == NULL) {
        goto block_122;
    }
    M2C_FIELD(*sp24, M2C_UNK (**)(M2C_UNK), 8)(1);
block_122:
    sp28 = NULL;
    sp24 = NULL;
block_123:
    return;
}