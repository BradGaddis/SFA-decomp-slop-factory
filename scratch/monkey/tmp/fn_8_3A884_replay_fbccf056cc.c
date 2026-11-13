#include "types.h"

f32 fn_8_4CFB8(void *, void *, M2C_UNK, M2C_UNK, s32 *); /* extern */
M2C_UNK fn_8_7634(void ***, M2C_UNK);               /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void *fn_8_3A884(u8 *arg0, void *arg1) {
    M2C_UNK *sp24;
    void **sp20;
    u32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK var_r29;
    M2C_UNK var_r30;
    f32 temp_ret;
    f32 var_f1;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    u8 var_r0;
    u8 var_r0_2;
    void *var_r31;
    u8 *var_r3;
    void *var_r7;

    temp_r6 = M2C_FIELD(arg1, s32 *, 4);
    var_r30 = 1;
    var_r31 = arg0 + 4;
    var_r29 = 1;
    var_r7 = M2C_FIELD(arg0, void **, 4);
    var_r3 = NULL;
    goto loop_14;
block_1:
    var_r31 = var_r7;
    if (temp_r6 == -1) {
        goto block_4;
    }
    temp_r5 = M2C_FIELD(var_r7, s32 *, 0x10);
    if (temp_r5 == -1) {
        goto block_4;
    }
    var_r0 = temp_r6 < temp_r5;
    goto block_11;
block_4:
    if (temp_r6 == -1) {
        goto block_7;
    }
    if ((s32) M2C_FIELD(var_r7, s32 *, 0x10) != -1) {
        goto block_7;
    }
    var_r0 = 1;
    goto block_11;
block_7:
    if (temp_r6 != -1) {
        goto block_10;
    }
    if ((s32) M2C_FIELD(var_r7, s32 *, 0x10) == -1) {
        goto block_10;
    }
    var_r0 = 0;
    goto block_11;
block_10:
    var_r0 = (u32) M2C_FIELD(arg1, u32 *, 0xC) < (u32) M2C_FIELD(var_r7, u32 *, 0x18);
block_11:
    if (var_r0 == 0) {
        goto block_13;
    }
    var_r7 = M2C_FIELD(var_r7, void **, 0);
    var_r30 = 1;
    goto loop_14;
block_13:
    var_r3 = var_r7;
    var_r7 = M2C_FIELD(var_r7, void **, 4);
    var_r30 = 0;
    var_r29 = 0;
loop_14:
    if (var_r7 != NULL) {
        goto block_1;
    }
    if (var_r3 == NULL) {
        goto block_27;
    }
    temp_r4 = M2C_FIELD(var_r3, s32 *, 0x10);
    if (temp_r4 == -1) {
        goto block_19;
    }
    temp_r5_2 = M2C_FIELD(arg1, s32 *, 4);
    if (temp_r5_2 == -1) {
        goto block_19;
    }
    var_r0_2 = temp_r4 < temp_r5_2;
    goto block_26;
block_19:
    if (temp_r4 == -1) {
        goto block_22;
    }
    if ((s32) M2C_FIELD(arg1, s32 *, 4) != -1) {
        goto block_22;
    }
    var_r0_2 = 1;
    goto block_26;
block_22:
    if (temp_r4 != -1) {
        goto block_25;
    }
    if ((s32) M2C_FIELD(arg1, s32 *, 4) == -1) {
        goto block_25;
    }
    var_r0_2 = 0;
    goto block_26;
block_25:
    var_r0_2 = (u32) M2C_FIELD(var_r3, u32 *, 0x18) < (u32) M2C_FIELD(arg1, u32 *, 0xC);
block_26:
    if (var_r0_2 == 0) {
        goto block_87;
    }
block_27:
    fn_8_7634(&sp8, 0);
    sp10 = M2C_FIELD(arg1, s32 *, 0);
    sp14 = M2C_FIELD(arg1, s32 *, 4);
    sp18 = M2C_FIELD(arg1, s32 *, 8);
    sp1C = M2C_FIELD(arg1, u32 *, 0xC);
    sp20 = sp8;
    sp24 = spC;
    if (spC == NULL) {
        goto block_29;
    }
    *spC += 1;
block_29:
    temp_ret = fn_8_4CFB8(arg0, var_r31, var_r30, var_r29, &sp10);
    var_f1 = temp_ret;
    if (&sp20 == NULL) {
        goto block_58;
    }
    if (sp24 == NULL) {
        goto block_58;
    }
    temp_r0 = *sp24 - 1;
    *sp24 = temp_r0;
    if (temp_r0 != NULL) {
        goto block_57;
    }
    if (sp24 == NULL) {
        goto block_55;
    }
    temp_r3 = sp24 - 0x10;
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
    if (sp24 < (u32) lbl_8_bss_10) {
        goto block_39;
    }
    if (sp24 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_40;
    }
block_39:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_55;
block_40:
    temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_42;
    }
    *temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_42:
    temp_r4_3 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
    if (temp_r4_3 == NULL) {
        goto block_44;
    }
    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
block_44:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3) {
        goto block_46;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_46:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_48;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_48:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3 + var_r6)) {
        goto block_50;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_55;
block_50:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_54;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_53;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
block_53:
    M2C_FIELD(temp_r3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    goto block_55;
block_54:
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
block_55:
    if (sp20 == NULL) {
        goto block_57;
    }
    var_f1 = M2C_FIELD(*sp20, f32 (**)(M2C_UNK), 8)(1);
block_57:
    sp24 = NULL;
    sp20 = NULL;
block_58:
    if (spC == NULL) {
        goto block_86;
    }
    temp_r0_2 = *spC - 1;
    *spC = temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_85;
    }
    if (spC == NULL) {
        goto block_83;
    }
    temp_r3_2 = spC - 0x10;
    if (!((s32) temp_r3_2 & 0xF)) {
        goto block_63;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_83;
block_63:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_65;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_83;
block_65:
    if (spC < (u32) lbl_8_bss_10) {
        goto block_67;
    }
    if (spC < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_68;
    }
block_67:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_83;
block_68:
    temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
    if (temp_r4_4 == NULL) {
        goto block_70;
    }
    *temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_70:
    temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
    if (temp_r4_5 == NULL) {
        goto block_72;
    }
    M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
block_72:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_74;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_74:
    temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_76;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_76:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_2 + var_r6_2)) {
        goto block_78;
    }
    lbl_8_bss_18 = temp_r3_2;
    lbl_8_bss_1C += var_r6_2;
    goto block_83;
block_78:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_82;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_81;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
block_81:
    M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_2;
    goto block_83;
block_82:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
block_83:
    if (sp8 == NULL) {
        goto block_85;
    }
    M2C_FIELD(*sp8, M2C_UNK (**)(M2C_UNK), 8)(1);
block_85:
    spC = NULL;
    sp8 = NULL;
block_86:
    return (*( s32 *)(void *)&(temp_ret)) + 0xC;
block_87:
    return var_r3 + 0xC;
}