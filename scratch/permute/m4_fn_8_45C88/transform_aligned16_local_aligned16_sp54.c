#include "types.h"

extern s32 fn_8_2B64();                        /* extern */
extern f32 fn_8_2DCDC();                           /* extern */
extern f32 fn_8_37880();                /* extern */
extern M2C_UNK fn_8_3B7D8(); /* extern */
extern M2C_UNK fn_8_4AFDC(); /* extern */
extern f32 fn_8_7634();                     /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_AB1;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B2C;

void fn_8_45C88(u8 *arg0, u8 *arg1, u8 *arg2) {
    u32 sp18;
    u32 sp38;
    u32 spC;
    s32 __attribute__((aligned(16))) sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s8 sp44;
    s32 sp40;
    M2C_UNK *sp3C;
    s32 sp34;
    M2C_UNK *sp30;
    M2C_UNK *sp2C;
    u8 **sp28;
    M2C_UNK *sp24;
    u8 **sp20;
    M2C_UNK sp1C;
    u8 sp14;
    M2C_UNK sp10;
    u8 sp8;
    M2C_UNK **temp_r27;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_11;
    M2C_UNK **temp_r4_4;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_12;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_8;
    M2C_UNK *var_r28;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_ret_4;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_cr0_eq;
    s32 temp_r3_3;
    s32 temp_ret_5;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r6_6;
    s32 var_r7;
    s32 var_r8;
    u32 temp_r29;
    u32 temp_r29_2;
    u32 temp_r3_4;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_6;
    u32 var_ctr;
    u8 *temp_r3_5;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    var_f1 = fn_8_2DCDC(&sp20);
    sp2C = sp24;
    sp28 = sp20;
    if (sp24 == 0) {
        goto block_2;
    }
    *sp24 += 1;
block_2:
    var_r4 = sp24;
    if (var_r4 == 0) {
        goto block_30;
    }
    temp_r0 = (int *)(*var_r4 - 1);
    *var_r4 = (int)(temp_r0);
    if (temp_r0 != 0) {
        goto block_29;
    }
    if (sp24 == 0) {
        goto block_27;
    }
    temp_r3 = sp24 - 0x10;
    if (!((s32) temp_r3 & 0xF)) {
        goto block_7;
    }
    temp_ret = fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
    var_f1 = (*( f32 *)(u8 *)&(temp_ret));
    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret;
    goto block_27;
block_7:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_9;
    }
    temp_ret_2 = fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
    var_f1 = (*( f32 *)(u8 *)&(temp_ret_2));
    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_2;
    goto block_27;
block_9:
    if ((u32)(sp24) < (u32) lbl_8_bss_10) {
        goto block_11;
    }
    if ((u32)(sp24) < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_12;
    }
block_11:
    temp_ret_3 = fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
    var_f1 = (*( f32 *)(u8 *)&(temp_ret_3));
    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_3;
    goto block_27;
block_12:
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
    if (temp_r4 == 0) {
        goto block_14;
    }
    *temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_14:
    temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
    if (temp_r4_2 == 0) {
        goto block_16;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
block_16:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3) {
        goto block_18;
    }
    lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3, M2C_UNK **, 0));
block_18:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_20;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_20:
    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) != (u8 *) (temp_r3 + var_r6)) {
        goto block_22;
    }
    var_r4 = (int *)(&lbl_8_bss_1C);
    lbl_8_bss_18 = (unsigned int)(temp_r3);
    lbl_8_bss_1C += var_r6;
    goto block_27;
block_22:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_26;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == 0) {
        goto block_25;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
block_25:
    M2C_FIELD(temp_r3, M2C_UNK ***, 4) = 0;
    var_r4 = (int *)(&lbl_8_bss_28);
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
    lbl_8_bss_28 = (unsigned char *)(temp_r3);
    goto block_27;
block_26:
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7 * 4)));
    var_r4 = (M2C_UNK *) lbl_8_bss_24;
    var_r4[M2C_FIELD(temp_r3, u32 *, 8)] = (int)(temp_r3);
block_27:
    if (sp20 == 0) {
        goto block_29;
    }
    temp_ret_4 = M2C_FIELD(*sp20, f32 (*)(M2C_UNK), 8)(1);
    var_f1 = temp_ret_4;
    var_r4 = (M2C_UNK *) (u32) (*( u64 *)(u8 *)&(temp_ret_4));
block_29:
    sp24 = 0;
    sp20 = 0;
block_30:
    if (sp28 == 0) {
        goto block_61;
    }
    M2C_FIELD(arg0, u8 ***, 0) = sp28;
    M2C_FIELD(arg0, M2C_UNK **, 4) = sp2C;
    temp_r4_3 = M2C_FIELD(arg0, M2C_UNK **, 4);
    if (temp_r4_3 == 0) {
        goto block_33;
    }
    *temp_r4_3 += 1;
block_33:
    if (sp2C == 0) {
        goto block_155;
    }
    temp_r0_2 = (int *)(*sp2C - 1);
    *sp2C = (int)(temp_r0_2);
    if (temp_r0_2 != 0) {
        goto block_60;
    }
    if (sp2C == 0) {
        goto block_58;
    }
    temp_r3_2 = sp2C - 0x10;
    if (!((s32) temp_r3_2 & 0xF)) {
        goto block_38;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
    goto block_58;
block_38:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_40;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
    goto block_58;
block_40:
    if ((u32)(sp2C) < (u32) lbl_8_bss_10) {
        goto block_42;
    }
    if ((u32)(sp2C) < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_43;
    }
block_42:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
    goto block_58;
block_43:
    temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
    if (temp_r4_4 == 0) {
        goto block_45;
    }
    *temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
block_45:
    temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
    if (temp_r4_5 == 0) {
        goto block_47;
    }
    M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
block_47:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_49;
    }
    lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_2, M2C_UNK **, 0));
block_49:
    temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_51;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_51:
    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) != (u8 *) (temp_r3_2 + var_r6_2)) {
        goto block_53;
    }
    lbl_8_bss_18 = (unsigned int)(temp_r3_2);
    lbl_8_bss_1C += var_r6_2;
    goto block_58;
block_53:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_57;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == 0) {
        goto block_56;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
block_56:
    M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
    lbl_8_bss_28 = (unsigned char *)(temp_r3_2);
    goto block_58;
block_57:
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_2 * 4)));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = (unsigned char)(temp_r3_2);
block_58:
    if (sp28 == 0) {
        goto block_60;
    }
    M2C_FIELD(*sp28, M2C_UNK (*)(M2C_UNK), 8)(1);
block_60:
    sp2C = 0;
    sp28 = 0;
    return;
block_61:
    if ((s32) M2C_FIELD(arg2, s32 *, 4) != -1) {
        goto block_64;
    }
    var_r28 = M2C_FIELD(M2C_FIELD(arg2, u8 **, 0xC), M2C_UNK **, 8);
    if (var_r28 != 0) {
        goto block_65;
    }
    var_r28 = &lbl_8_rodata_AB1;
    goto block_65;
block_64:
    temp_ret_5 = fn_8_2B64(M2C_FIELD(M2C_FIELD(arg2, u8 **, 0), s32 *, 4), 7);
    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_5;
    var_r28 = (int *)(temp_ret_5);
block_65:
    sp34 = 0;
    temp_ret_6 = strlen((s32) var_r28, (s32) var_r4);
    temp_f1 = (*( f32 *)(u8 *)&(temp_ret_6));
    var_r7 = (int)(lbl_8_bss_24);
    temp_r29 = temp_ret_6;
    var_r6_3 = 0;
    var_r8 = lbl_8_bss_30;
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 <= 0U) {
        goto block_70;
    }
loop_66:
    var_r3 = (int *)(*(u32 *)var_r7);
    var_r5 = 0;
    goto loop_68;
block_67:
    var_r3 = (int *)(*var_r3);
    var_r5 += 1;
loop_68:
    if (var_r3 != 0) {
        goto block_67;
    }
    var_r7 += 4;
    temp_r3_3 = 1 << (var_r8 + 1);
    var_r8 += 1;
    var_r6_3 += (temp_r3_3 + 0x10) * var_r5;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_66;
    }
block_70:
    if ((u32)(temp_r29) <= (u32)((u8 *) (var_r6_3 + (lbl_8_bss_1C - 1)))) {
        goto block_72;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B2C, temp_f1);
    abort();
block_72:
    sp14 = sp18;
    fn_8_4AFDC(&sp30, (s32) var_r28, var_r28 + temp_r29, &sp1C, &sp14);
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
    temp_r29_2 = M2C_FIELD(sp3C, u32 (*)(M2C_UNK **), 0x60)(&sp3C);
    var_f1_2 = fn_8_37880(&sp3C, -1);
    temp_cr0_eq = (u32) sp38 == 0U;
    if (temp_cr0_eq != 0) {
        goto block_96;
    }
    if (temp_cr0_eq != 0) {
        goto block_96;
    }
    temp_r3_4 = sp38 - 0x10;
    if (!(temp_r3_4 & 0xF)) {
        goto block_76;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2));
    var_f1_2 = (*( f32 *)(u8 *)&__m2c_bw1);
    goto block_96;
block_76:
    if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) == 0) {
        goto block_78;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2));
    var_f1_2 = (*( f32 *)(u8 *)&__m2c_bw2);
    goto block_96;
block_78:
    if ((u32) sp38 < (u32) lbl_8_bss_10) {
        goto block_80;
    }
    if ((u32) sp38 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_81;
    }
block_80:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2));
    var_f1_2 = (*( f32 *)(u8 *)&__m2c_bw3);
    goto block_96;
block_81:
    temp_r4_6 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
    if (temp_r4_6 == 0) {
        goto block_83;
    }
    *temp_r4_6 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
block_83:
    temp_r4_7 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
    if (temp_r4_7 == 0) {
        goto block_85;
    }
    M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
block_85:
    if ((u32)((M2C_UNK *) lbl_8_bss_2C) != (u32)((unsigned int)(temp_r3_4))) {
        goto block_87;
    }
    lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_4, M2C_UNK **, 0));
block_87:
    temp_r7_3 = M2C_FIELD(temp_r3_4, u32 *, 8);
    var_r6_4 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_89;
    }
    var_r6_4 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_89:
    if (lbl_8_bss_18 != (u32) (temp_r3_4 + (unsigned int)(var_r6_4))) {
        goto block_91;
    }
    lbl_8_bss_18 = (unsigned int)(temp_r3_4);
    lbl_8_bss_1C += var_r6_4;
    goto block_96;
block_91:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_95;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == 0) {
        goto block_94;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = (M2C_UNK *) temp_r3_4;
block_94:
    M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = 0;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (unsigned char *)(temp_r3_4);
    goto block_96;
block_95:
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (M2C_UNK *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
block_96:
    if (temp_r29_2 >= (u32) M2C_FIELD(arg1, u32 *, 0x1C)) {
        goto block_127;
    }
    temp_r3_5 = (unsigned char *)(M2C_FIELD(arg1, s32 *, 0x20) + (temp_r29_2 * 8));
    M2C_FIELD(arg0, u8 ***, 0) = (u8 **) M2C_FIELD(temp_r3_5, u8 ***, 0);
    M2C_FIELD(arg0, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r3_5, M2C_UNK **, 4);
    temp_r4_8 = M2C_FIELD(arg0, M2C_UNK **, 4);
    if (temp_r4_8 == 0) {
        goto block_99;
    }
    *temp_r4_8 += 1;
block_99:
    if (sp2C == 0) {
        goto block_155;
    }
    temp_r0_3 = (int *)(*sp2C - 1);
    *sp2C = (int)(temp_r0_3);
    if (temp_r0_3 != 0) {
        goto block_126;
    }
    if (sp2C == 0) {
        goto block_124;
    }
    temp_r3_6 = sp2C - 0x10;
    if (!((s32) temp_r3_6 & 0xF)) {
        goto block_104;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2);
    goto block_124;
block_104:
    if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) == 0) {
        goto block_106;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2);
    goto block_124;
block_106:
    if ((u32)(sp2C) < (u32) lbl_8_bss_10) {
        goto block_108;
    }
    if ((u32)(sp2C) < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_109;
    }
block_108:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2);
    goto block_124;
block_109:
    temp_r4_9 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
    if (temp_r4_9 == 0) {
        goto block_111;
    }
    *temp_r4_9 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_111:
    temp_r4_10 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
    if (temp_r4_10 == 0) {
        goto block_113;
    }
    M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
block_113:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_6) {
        goto block_115;
    }
    lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_6, M2C_UNK **, 0));
block_115:
    temp_r7_4 = M2C_FIELD(temp_r3_6, u32 *, 8);
    var_r6_5 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_117;
    }
    var_r6_5 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
block_117:
    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) != (u8 *) (temp_r3_6 + var_r6_5)) {
        goto block_119;
    }
    lbl_8_bss_18 = (unsigned int)(temp_r3_6);
    lbl_8_bss_1C += var_r6_5;
    goto block_124;
block_119:
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_123;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == 0) {
        goto block_122;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
block_122:
    M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = 0;
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
    lbl_8_bss_28 = (unsigned char *)(temp_r3_6);
    goto block_124;
block_123:
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_4 * 4)));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = (unsigned char)(temp_r3_6);
block_124:
    if (sp28 == 0) {
        goto block_126;
    }
    M2C_FIELD(*sp28, M2C_UNK (*)(M2C_UNK), 8)(1);
block_126:
    sp2C = 0;
    sp28 = 0;
    return;
block_127:
    temp_f1_2 = fn_8_7634(arg0, 0);
    if (sp2C == 0) {
        goto block_155;
    }
    temp_r0_4 = (int *)(*sp2C - 1);
    *sp2C = (int)(temp_r0_4);
    if (temp_r0_4 != 0) {
        goto block_154;
    }
    if (sp2C == 0) {
        goto block_152;
    }
    temp_r3_7 = sp2C - 0x10;
    if (!((s32) temp_r3_7 & 0xF)) {
        goto block_132;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2);
    goto block_152;
block_132:
    if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) == 0) {
        goto block_134;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2);
    goto block_152;
block_134:
    if ((u32)(sp2C) < (u32) lbl_8_bss_10) {
        goto block_136;
    }
    if ((u32)(sp2C) < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_137;
    }
block_136:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2);
    goto block_152;
block_137:
    temp_r4_11 = M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
    if (temp_r4_11 == 0) {
        goto block_139;
    }
    *temp_r4_11 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
block_139:
    temp_r4_12 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
    if (temp_r4_12 == 0) {
        goto block_141;
    }
    M2C_FIELD(temp_r4_12, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
block_141:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_7) {
        goto block_143;
    }
    lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_7, M2C_UNK **, 0));
block_143:
    temp_r7_5 = M2C_FIELD(temp_r3_7, u32 *, 8);
    var_r6_6 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_5 < (u32) lbl_8_bss_34) {
        goto block_145;
    }
    var_r6_6 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
block_145:
    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) != (u8 *) (temp_r3_7 + var_r6_6)) {
        goto block_147;
    }
    lbl_8_bss_18 = (unsigned int)(temp_r3_7);
    lbl_8_bss_1C += var_r6_6;
    goto block_152;
block_147:
    if (temp_r7_5 < (u32) lbl_8_bss_34) {
        goto block_151;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == 0) {
        goto block_150;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
block_150:
    M2C_FIELD(temp_r3_7, M2C_UNK ***, 4) = 0;
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
    lbl_8_bss_28 = (unsigned char *)(temp_r3_7);
    goto block_152;
block_151:
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_5 * 4)));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = (unsigned char)(temp_r3_7);
block_152:
    if (sp28 == 0) {
        goto block_154;
    }
    M2C_FIELD(*sp28, M2C_UNK (*)(M2C_UNK), 8)(1);
block_154:
    sp2C = 0;
    sp28 = 0;
block_155:
    return;
}
