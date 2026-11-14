#include "types.h"

extern M2C_UNK fn_8_39790();     /* extern */
extern f32 fn_8_39BB0();                 /* extern */
extern M2C_UNK fn_8_3B644();      /* extern */
extern M2C_UNK fn_8_3B768(); /* extern */
extern f32 fn_8_4131C(); /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern M2C_UNK fn_8_7634();                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_1C4EC(u8 *arg0) {
    M2C_UNK sp2C;
    M2C_UNK *sp28;
    void **sp24;
    M2C_UNK *sp20;
    void **sp1C;
    void *sp18;
    M2C_UNK sp14;
    s32 sp10;
    M2C_UNK spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    f32 var_f1;
    s32 var_r6;
    s32 var_r6_2;
    s8 var_r29;
    u32 temp_r7;
    u32 temp_r7_2;
    void *temp_r3;
    u8 *temp_r3_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp28 = temp_r4;
    sp24 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 == NULL) {
        goto block_2;
    }
    *temp_r4 += 1;
block_2:
    sp18 = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp14, arg0 + 0x134, &sp18);
    var_r29 = 0;
    temp_r3_2 = fn_8_4AB4(0x28);
    if (temp_r3_2 == NULL) {
        goto block_4;
    }
    fn_8_3B644(&sp2C, M2C_FIELD(*sp24, s32 (**)(void **), 0x20)(sp24), &sp8);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3_2, s32 *, 4) = 0;
    var_r29 = 1;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1D68;
    M2C_FIELD(temp_r3_2, s8 *, 8) = 1;
    M2C_FIELD(temp_r3_2, s32 *, 0xC) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = -1;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    fn_8_3B768(temp_r3_2 + 0x1C, &sp2C, 1, &lbl_8_data_1D68, 0);
block_4:
    fn_8_7634(&sp1C, temp_r3_2);
    sp10 = (int) (arg0 + 0x138);
    var_f1 = fn_8_4131C(&spC, arg0 + 0x134, &sp10, &sp1C);
    if (sp20 == NULL) {
        goto block_32;
    }
    temp_r0 = (int *) (*sp20 - 1);
    *sp20 = (int) temp_r0;
    if (temp_r0 != NULL) {
        goto block_31;
    }
    if (sp20 == NULL) {
        goto block_29;
    }
    temp_r3_3 = sp20 - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_9;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_29;
block_9:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_11;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_29;
block_11:
    if ((u32) sp20 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_13;
    }
    if ((u32) sp20 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_14;
    }
block_13:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_29;
block_14:
    temp_r4_2 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_16;
    }
    *temp_r4_2 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_16:
    temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
    if (temp_r4_3 == NULL) {
        goto block_18;
    }
    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
block_18:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_3) {
        goto block_20;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_20:
    temp_r7 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_22;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_22:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6)) {
        goto block_24;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6;
    goto block_29;
block_24:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_28;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_27;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
block_27:
    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_29;
block_28:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
    *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_3, u32 *, 8) * 4)) = (unsigned char) (temp_r3_3);
block_29:
    if (sp1C == NULL) {
        goto block_31;
    }
    var_f1 = M2C_FIELD(*sp1C, f32 (**)(M2C_UNK), 8)(1);
block_31:
    sp20 = NULL;
    sp1C = NULL;
block_32:
    if (var_r29 == 0) {
        goto block_34;
    }
    var_f1 = fn_8_39BB0(&sp2C, -1);
block_34:
    if (sp28 == NULL) {
        goto block_62;
    }
    temp_r0_2 = (int *) (*sp28 - 1);
    *sp28 = (int) temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_61;
    }
    if (sp28 == NULL) {
        goto block_59;
    }
    temp_r3_4 = sp28 - 0x10;
    if (!((s32) temp_r3_4 & 0xF)) {
        goto block_39;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
    goto block_59;
block_39:
    if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) == 0) {
        goto block_41;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
    goto block_59;
block_41:
    if ((u32) sp28 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_43;
    }
    if ((u32) sp28 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_44;
    }
block_43:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
    goto block_59;
block_44:
    temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
    if (temp_r4_4 == NULL) {
        goto block_46;
    }
    *temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_46:
    temp_r4_5 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
    if (temp_r4_5 == NULL) {
        goto block_48;
    }
    M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
block_48:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_4) {
        goto block_50;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_50:
    temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_52;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_52:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_4 + var_r6_2)) {
        goto block_54;
    }
    lbl_8_bss_18 = temp_r3_4;
    lbl_8_bss_1C += var_r6_2;
    goto block_59;
block_54:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_58;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_57;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
block_57:
    M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_4;
    goto block_59;
block_58:
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_2 * 4)));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char) (temp_r3_4);
block_59:
    if (sp24 == NULL) {
        goto block_61;
    }
    M2C_FIELD(*sp24, M2C_UNK (**)(M2C_UNK), 8)(1);
block_61:
    sp28 = NULL;
    sp24 = NULL;
block_62:
    return;
}
