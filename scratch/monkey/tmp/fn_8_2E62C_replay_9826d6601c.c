#include "types.h"

extern M2C_UNK fn_8_271E0();                 /* extern */
extern M2C_UNK fn_8_39BB0();             /* extern */
extern M2C_UNK fn_8_3B768(); /* extern */
extern f32 fn_8_4131C();    /* extern */
extern M2C_UNK fn_8_42020();                          /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_183C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_2E62C(u8 *arg0, s32 arg1) {
    M2C_UNK sp2C;
    M2C_UNK *sp28;
    void **sp24;
    M2C_UNK *sp20;
    void **sp1C;
    u32 sp18;
    s32 sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_r6;
    s32 var_r6_2;
    s8 var_r28;
    u32 temp_r7;
    u32 temp_r7_2;
    void *temp_r3;
    u8 *temp_r3_3;

    temp_r3 = fn_8_4AB4(8);
    if (temp_r3 == NULL) {
        goto block_2;
    }
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3, s32 *, 4) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_183C;
block_2:
    fn_8_7634(&sp24, temp_r3);
    sp14 = arg1 + 4;
    temp_f1 = fn_8_4131C(&sp10, arg1, &sp14, &sp24);
    if (sp28 == NULL) {
        goto block_30;
    }
    temp_r0 = *sp28 - 1;
    *sp28 = temp_r0;
    if (temp_r0 != NULL) {
        goto block_29;
    }
    if (sp28 == NULL) {
        goto block_27;
    }
    temp_r3_2 = sp28 - 0x10;
    if (!((s32) temp_r3_2 & 0xF)) {
        goto block_7;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_27;
block_7:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_9;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_27;
block_9:
    if (sp28 < (u32) lbl_8_bss_10) {
        goto block_11;
    }
    if (sp28 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_12;
    }
block_11:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_27;
block_12:
    temp_r4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_14;
    }
    *temp_r4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_14:
    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_16;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
block_16:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_18;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_18:
    temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_20;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_20:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_2 + var_r6)) {
        goto block_22;
    }
    lbl_8_bss_18 = temp_r3_2;
    lbl_8_bss_1C += var_r6;
    goto block_27;
block_22:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_26;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_25;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
block_25:
    M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_2;
    goto block_27;
block_26:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
block_27:
    if (sp24 == NULL) {
        goto block_29;
    }
    M2C_FIELD(*sp24, M2C_UNK (**)(M2C_UNK), 8)(1);
block_29:
    sp28 = NULL;
    sp24 = NULL;
block_30:
    sp18 = M2C_FIELD(arg0, u32 *, 0x14);
    goto loop_64;
block_31:
    var_r28 = 0;
    temp_r3_3 = fn_8_4AB4(0x28);
    if (temp_r3_3 == NULL) {
        goto block_33;
    }
    fn_8_271E0(&sp2C, sp18 + 0xC);
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3_3, s32 *, 4) = 0;
    var_r28 = 1;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1D68;
    M2C_FIELD(temp_r3_3, s8 *, 8) = 1;
    M2C_FIELD(temp_r3_3, s32 *, 0xC) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x10) = -1;
    M2C_FIELD(temp_r3_3, s32 *, 0x14) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x18) = 0;
    fn_8_3B768(temp_r3_3 + 0x1C, &sp2C, 1, &lbl_8_data_1D68, 0);
block_33:
    fn_8_7634(&sp1C, temp_r3_3);
    spC = arg1 + 4;
    temp_f1_2 = fn_8_4131C(&sp8, arg1, &spC, &sp1C);
    if (sp20 == NULL) {
        goto block_61;
    }
    temp_r0_2 = *sp20 - 1;
    *sp20 = temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_60;
    }
    if (sp20 == NULL) {
        goto block_58;
    }
    temp_r3_4 = sp20 - 0x10;
    if (!((s32) temp_r3_4 & 0xF)) {
        goto block_38;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_58;
block_38:
    if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) == 0) {
        goto block_40;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_58;
block_40:
    if (sp20 < (u32) lbl_8_bss_10) {
        goto block_42;
    }
    if (sp20 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_43;
    }
block_42:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_58;
block_43:
    temp_r4_3 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_45;
    }
    *temp_r4_3 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_45:
    temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
    if (temp_r4_4 == NULL) {
        goto block_47;
    }
    M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
block_47:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_4) {
        goto block_49;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_49:
    temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_51;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_51:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_4 + var_r6_2)) {
        goto block_53;
    }
    lbl_8_bss_18 = temp_r3_4;
    lbl_8_bss_1C += var_r6_2;
    goto block_58;
block_53:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_57;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_56;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
block_56:
    M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_4;
    goto block_58;
block_57:
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
block_58:
    if (sp1C == NULL) {
        goto block_60;
    }
    M2C_FIELD(*sp1C, M2C_UNK (**)(M2C_UNK), 8)(1);
block_60:
    sp20 = NULL;
    sp1C = NULL;
block_61:
    if (var_r28 == 0) {
        goto block_63;
    }
    fn_8_39BB0(&sp2C, -1);
block_63:
    fn_8_42020(&sp18);
loop_64:
    if (sp18 != (void *) (arg0 + 0xC)) {
        goto block_31;
    }
    return;
}