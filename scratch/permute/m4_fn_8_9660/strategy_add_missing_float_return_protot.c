#include "types.h"

M2C_UNK fn_8_39FCC(void *, M2C_UNK **);             /* extern */
M2C_UNK fn_8_3C03C(M2C_UNK *, s32);                 /* extern */
M2C_UNK fn_8_3C5B8(M2C_UNK *, s32, M2C_UNK *);      /* extern */
M2C_UNK fn_8_3C66C(M2C_UNK *, s32);                 /* extern */
M2C_UNK fn_8_3CB5C(M2C_UNK *, s32, M2C_UNK *);      /* extern */
M2C_UNK *fn_8_50738(M2C_UNK *, void *, M2C_UNK *, s32, s32, s32 *, s32); /* extern */
M2C_UNK memset(s32, M2C_UNK, s32);                  /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern s32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1488;
__declspec(section ".data") extern M2C_UNK lbl_8_data_148C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1F24;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1F60;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;

    extern M2C_UNK __m2c_bw2;
    extern M2C_UNK __m2c_bw1;
M2C_UNK *fn_8_9660(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 arg4, u8 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    void *sp24;
    M2C_UNK *sp20;
    void *sp1C;
    M2C_UNK *sp18;
    void *sp14;
    M2C_UNK *sp10;
    void *spC;
    M2C_UNK *sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *var_r23;
    M2C_UNK *var_r24;
    M2C_UNK *var_r27;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r7;
    M2C_UNK *var_r7_2;
    f32 var_f1;
    s32 temp_r23;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r3;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r3_2;
    void *temp_r4_5;

    var_f1 = farg0;
    temp_r3 = 0x113U >> lbl_8_bss_30;
    if (temp_r3 != 0) {
        goto block_2;
    }
    var_r3 = 0;
    goto block_4;
block_2:
    var_r3 = 0x1F - CLZ(temp_r3);
    if (var_r3 < (s32) lbl_8_bss_34) {
        goto block_4;
    }
    var_r3 = -1;
block_4:
    if (var_r3 == -1) {
        goto block_10;
    }
    temp_r6 = var_r3 * 4;
    var_r4 = (int *) (M2C_FIELD(lbl_8_bss_24 + temp_r6, M2C_UNK *, 0));
    if (var_r4 == NULL) {
        goto block_10;
    }
    if ((u32) var_r4 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_8;
    }
    if ((u32) var_r4 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_9;
    }
block_8:
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    var_r27 = NULL;
    goto block_36;
block_9:
    *(lbl_8_bss_24 + temp_r6) = M2C_FIELD(var_r4, M2C_UNK *, 0);
    goto block_30;
block_10:
    var_r6 = 0x120;
    var_r4 = lbl_8_bss_18;
    if (var_r3 == -1) {
        goto block_12;
    }
    var_r6 = 1 << (lbl_8_bss_30 + (var_r3 + 1));
block_12:
    temp_r0 = var_r6 + 0x10;
    if (temp_r0 <= (u32) lbl_8_bss_1C) {
        goto block_28;
    }
    var_r7 = lbl_8_bss_28;
    goto loop_25;
block_14:
    temp_r6_2 = M2C_FIELD(var_r7, s32 *, 8);
    temp_r5 = (((temp_r6_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0;
    if (temp_r5 != 0U) {
        goto block_22;
    }
    temp_r4 = M2C_FIELD(var_r7, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_17;
    }
    *temp_r4 = M2C_FIELD(var_r7, M2C_UNK **, 0);
block_17:
    temp_r4_2 = M2C_FIELD(var_r7, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_19;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7, M2C_UNK ***, 4);
block_19:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r7) {
        goto block_21;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r7, M2C_UNK **, 0);
block_21:
    var_r4 = var_r7;
    goto block_26;
block_22:
    if (temp_r5 <= 0x10U) {
        goto block_24;
    }
    var_r4 = var_r7 + temp_r5;
    M2C_FIELD(var_r7, s32 *, 8) = (s32) (temp_r6_2 - temp_r0);
    goto block_26;
block_24:
    var_r7 = M2C_FIELD(var_r7, M2C_UNK **, 0);
loop_25:
    if (var_r7 != NULL) {
        goto block_14;
    }
block_26:
    if (var_r7 != NULL) {
        goto block_30;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    var_r27 = NULL;
    goto block_36;
block_28:
    temp_r7 = lbl_8_bss_1C - temp_r0;
    lbl_8_bss_1C = temp_r7;
    lbl_8_bss_18 += temp_r0;
    if (temp_r7 >= (u32) lbl_8_bss_20) {
        goto block_30;
    }
    lbl_8_bss_20 = temp_r7;
block_30:
    if (var_r3 != -1) {
        goto block_32;
    }
    M2C_FIELD(var_r4, s32 *, 8) = 0x114;
    goto block_33;
block_32:
    M2C_FIELD(var_r4, s32 *, 8) = var_r3;
block_33:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_35;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
block_35:
    var_r27 = var_r4 + 0x10;
    M2C_FIELD(var_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
    lbl_8_bss_2C = var_r4;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_36:
    var_r23 = var_r27;
    if (var_r27 == NULL) {
        goto block_76;
    }
    temp_r0_2 = 0x2BU >> lbl_8_bss_30;
    if (temp_r0_2 != 0) {
        goto block_39;
    }
    var_r3_2 = 0;
    goto block_41;
block_39:
    var_r3_2 = 0x1F - CLZ(temp_r0_2);
    if (var_r3_2 < (s32) lbl_8_bss_34) {
        goto block_41;
    }
    var_r3_2 = -1;
block_41:
    if (var_r3_2 == -1) {
        goto block_47;
    }
    temp_r6_3 = var_r3_2 * 4;
    var_r4_2 = (int *) (M2C_FIELD(lbl_8_bss_24 + temp_r6_3, M2C_UNK *, 0));
    if (var_r4_2 == NULL) {
        goto block_47;
    }
    if ((u32) var_r4_2 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_45;
    }
    if ((u32) var_r4_2 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_46;
    }
block_45:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r24 = NULL;
    goto block_73;
block_46:
    *(lbl_8_bss_24 + temp_r6_3) = *var_r4_2;
    goto block_67;
block_47:
    var_r6_2 = 0x30;
    var_r4_2 = lbl_8_bss_18;
    if (var_r3_2 == -1) {
        goto block_49;
    }
    var_r6_2 = 1 << (lbl_8_bss_30 + (var_r3_2 + 1));
block_49:
    temp_r0_3 = var_r6_2 + 0x10;
    if (temp_r0_3 <= (u32) lbl_8_bss_1C) {
        goto block_65;
    }
    var_r7_2 = lbl_8_bss_28;
    goto loop_62;
block_51:
    temp_r6_4 = M2C_FIELD(var_r7_2, s32 *, 8);
    temp_r5_2 = (((temp_r6_4 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_3;
    if (temp_r5_2 != 0U) {
        goto block_59;
    }
    temp_r4_3 = M2C_FIELD(var_r7_2, M2C_UNK ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_54;
    }
    *temp_r4_3 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
block_54:
    temp_r4_4 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
    if (temp_r4_4 == NULL) {
        goto block_56;
    }
    M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7_2, M2C_UNK ***, 4);
block_56:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r7_2) {
        goto block_58;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
block_58:
    var_r4_2 = var_r7_2;
    goto block_63;
block_59:
    if (temp_r5_2 <= 0x10U) {
        goto block_61;
    }
    var_r4_2 = var_r7_2 + temp_r5_2;
    M2C_FIELD(var_r7_2, s32 *, 8) = (s32) (temp_r6_4 - temp_r0_3);
    goto block_63;
block_61:
    var_r7_2 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
loop_62:
    if (var_r7_2 != NULL) {
        goto block_51;
    }
block_63:
    if (var_r7_2 != NULL) {
        goto block_67;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r24 = NULL;
    goto block_73;
block_65:
    temp_r7_2 = lbl_8_bss_1C - temp_r0_3;
    lbl_8_bss_1C = temp_r7_2;
    lbl_8_bss_18 += temp_r0_3;
    if (temp_r7_2 >= (u32) lbl_8_bss_20) {
        goto block_67;
    }
    lbl_8_bss_20 = temp_r7_2;
block_67:
    if (var_r3_2 != -1) {
        goto block_69;
    }
    M2C_FIELD(var_r4_2, s32 *, 8) = 0x2C;
    goto block_70;
block_69:
    M2C_FIELD(var_r4_2, s32 *, 8) = var_r3_2;
block_70:
    M2C_FIELD(var_r4_2, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_72;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_2;
block_72:
    var_r24 = var_r4_2 + 0x10;
    M2C_FIELD(var_r4_2, M2C_UNK **, 0) = lbl_8_bss_2C;
    lbl_8_bss_2C = var_r4_2;
    M2C_FIELD(var_r4_2, s32 *, 0xC) = 0;
block_73:
    if (var_r24 == NULL) {
        goto block_75;
    }
    temp_r23 = *arg3;
    M2C_FIELD(var_r24, M2C_UNK **, 0) = (M2C_UNK *) &lbl_8_data_1F60;
    M2C_FIELD(var_r24, M2C_UNK **, 0) = (M2C_UNK *) &lbl_8_data_1F24;
    M2C_FIELD(var_r24, void **, 4) = arg0;
    M2C_FIELD(var_r24, s32 *, 8) = 0;
    M2C_FIELD(var_r24, s32 *, 0xC) = 0;
    M2C_FIELD(var_r24, s32 *, 0x10) = 0;
    M2C_FIELD(var_r24, s32 *, 0x14) = 0;
    M2C_FIELD(var_r24, s32 *, 0x18) = 0;
    M2C_FIELD(var_r24, s32 *, 0x1C) = 0;
    M2C_FIELD(var_r24, s32 *, 0x20) = 0;
    M2C_FIELD(var_r24, s32 *, 0x24) = 0;
    M2C_FIELD(var_r24, s32 *, 0x28) = 0;
    fn_8_3C66C(var_r24 + 8, temp_r23);
    fn_8_3CB5C(var_r24 + 8, temp_r23, &lbl_8_data_1488);
    fn_8_3C03C(var_r24 + 0x14, temp_r23);
    fn_8_3C5B8(var_r24 + 0x14, temp_r23, &lbl_8_data_148C);
    memset(M2C_FIELD(var_r24, s32 *, 0x1C), 0, M2C_FIELD(var_r24, s32 *, 0x18) * 4);
block_75:
    /* add `extern f32 fn_8_50738(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r23 = fn_8_50738(var_r27, M2C_FIELD(arg0, void **, 4), var_r24, arg1, arg2, arg3, arg4);
block_76:
    temp_r4_5 = M2C_FIELD(arg0, void **, 4);
    if (!(M2C_FIELD(M2C_FIELD(temp_r4_5, void **, 0xC), s32 *, 0x28) & 1)) {
        goto block_79;
    }
    if (arg5 != 0) {
        goto block_79;
    }
    temp_r3_2 = M2C_FIELD(temp_r4_5, void ***, 0xDC);
    M2C_FIELD(*temp_r3_2, M2C_UNK (**)(void **, M2C_UNK *), 0x18)(temp_r3_2, var_r23);
block_79:
    if (arg4 == -1) {
        goto block_81;
    }
    sp20 = var_r23;
    sp24 = arg0;
    sp18 = var_r23;
    sp1C = arg0;
    sp10 = var_r23;
    sp14 = arg0;
    sp8 = var_r23;
    spC = arg0;
    fn_8_39FCC(arg0 + 0x24, &sp8);
block_81:
    return var_r23;
}
