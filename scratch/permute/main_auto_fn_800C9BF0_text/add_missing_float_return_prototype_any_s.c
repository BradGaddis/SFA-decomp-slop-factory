#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213C10;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D27E0;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern M2C_UNK lbl_80386170;
extern u32 lbl_80386174;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern u8 lbl_80386195;
extern s32 lbl_803862B4;
extern const f32 lbl_80389394;

extern void *memcpy(...);
    extern M2C_UNK fn_800CA318;
u32 fn_800C9BF0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));


    M2C_UNK sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *var_r29;
    M2C_UNK *var_r3;
    f32 temp_f29;
    f32 temp_f31;
    s32 *temp_r22;
    s32 *temp_r22_2;
    s32 *temp_r3_4;
    s32 var_r0_3;
    s32 var_r0_5;
    s32 var_r0_7;
    s32 var_r22;
    s32 var_r3_6;
    u16 temp_r21;
    u16 temp_r21_2;
    u16 temp_r4_2;
    u32 *temp_r3;
    u32 *temp_r3_3;
    u32 *var_r3_2;
    u32 *var_r3_4;
    u32 *var_r3_5;
    u32 *var_r3_8;
    u32 *var_r3_9;
    u32 temp_r3_2;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r5_2;
    u32 temp_r5_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r0_4;
    u32 var_r0_6;
    u32 var_r23;
    u32 var_r23_2;
    u32 var_r3_3;
    u32 var_r4;
    u8 var_r3_7;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;
    u8 var_r5;
    u8 var_r5_2;
    u8 var_r5_3;
    u8 var_r5_4;
    u8 var_r5_5;
    u8 *temp_r24;
    u8 *temp_r24_2;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *temp_r5_3;

    if ((s8) lbl_80386195 != 0) {
        goto block_2;
    }
    fn_801EF254((u32) &lbl_802D27E0, (u32) fn_800CA318, 0U, 8U, 3U);
    lbl_80386195 = 1;
block_2:
    temp_r4 = (unsigned char *) (&lbl_80213C10 - 4);
    M2C_STRUCT_COPY((s32) &sp34 + 4, (s32) temp_r4 + 4, 0x50);
    var_r3 = &sp38;
    var_r29 = NULL;
    var_r4 = 0U;
    M2C_FIELD((&sp34 + 0x50), s32 *, 4) = (s32) M2C_FIELD((temp_r4 + 0x50), s32 *, 4);
    goto loop_6;
block_3:
    if ((s32) arg1 != (s32) M2C_FIELD(var_r3, u16 *, 4)) {
        goto block_5;
    }
    var_r29 = var_r3;
block_5:
    var_r3 += 0xC;
    var_r4 += 1;
loop_6:
    if (var_r4 >= 7U) {
        goto block_8;
    }
    if (var_r29 == NULL) {
        goto block_3;
    }
block_8:
    if (var_r29 == NULL) {
        goto block_129;
    }
    var_r22 = 1;
    temp_f31 = lbl_80389394;
    goto loop_62;
block_10:
    temp_r24 = M2C_FIELD(var_r29, void **, 0);
    temp_f29 = (f32) M2C_FIELD(var_r29, u8 *, 0xA) / temp_f31;
    if (temp_r24 == NULL) {
        goto block_15;
    }
    M2C_FIELD(temp_r24, u32 **, 0) = NULL;
    temp_r3 = M2C_FIELD(temp_r24, u32 **, 0);
    if (temp_r3 == NULL) {
        goto block_13;
    }
    var_r0 = *temp_r3;
    goto block_14;
block_13:
    var_r0 = -1U;
block_14:
    M2C_FIELD(temp_r24, u32 *, 4) = var_r0;
block_15:
    temp_r22 = lbl_80386178;
    if (temp_r22 == NULL) {
        goto block_36;
    }
    temp_r21 = *((u8 *)&lbl_802D3FE0 + (M2C_FIELD(var_r29, u16 *, 6) * 2));
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r22, -1, 0x400);
    *((s32 *) &temp_r3_2) = temp_ret;
    var_r23 = temp_r3_2;
    if (var_r23 != 0) {
        goto block_18;
    }
    var_r23 = 0;
    goto block_22;
block_18:
    fn_800D664C(temp_r3_2, lbl_803862B4 + (temp_r21 * 4), (u32) (temp_r22 + 0x58), (u32) (temp_r22 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret)));
    if ((u8) M2C_FIELD(var_r23, u8 *, 0x1D6) != 0) {
        goto block_22;
    }
    if (!var_r23) {
        goto block_21;
    }
    fn_800D65BC(var_r23);
block_21:
    var_r23 = 0;
block_22:
    if (var_r23 == 0) {
        goto block_36;
    }
    if (temp_r24 == NULL) {
        goto block_28;
    }
    M2C_FIELD(temp_r24, u32 **, 0) = (u32 *) var_r23;
    temp_r3_3 = M2C_FIELD(temp_r24, u32 **, 0);
    if (temp_r3_3 == NULL) {
        goto block_26;
    }
    var_r0_2 = *temp_r3_3;
    goto block_27;
block_26:
    var_r0_2 = -1U;
block_27:
    M2C_FIELD(temp_r24, u32 *, 4) = var_r0_2;
block_28:
    fn_800D56C4(var_r23);
    M2C_FIELD(var_r23, s32 **, 0x1AC) = (s32 *) lbl_80386178;
    temp_r3_4 = M2C_FIELD(var_r23, s32 **, 0x1AC);
    if (temp_r3_4 == NULL) {
        goto block_30;
    }
    var_r0_3 = *temp_r3_4;
    goto block_31;
block_30:
    var_r0_3 = -1;
block_31:
    M2C_FIELD(var_r23, s32 *, 0x1B0) = var_r0_3;
    fn_800D637C((void *) var_r23, NULL);
    fn_800D631C((void *) var_r23, 0, 0);
    fn_800D624C((void *) var_r23, ((s32)0));
    if ((u32) lbl_8038617C == 0U) {
        goto block_33;
    }
    M2C_FIELD(var_r23, u8 *, 0x46) = (u8) (M2C_FIELD(var_r23, u8 *, 0x46) | 1);
block_33:
    if ((u32) lbl_80386180 == 0U) {
        goto block_35;
    }
    fn_800D5B34((void *) var_r23, 0);
block_35:
    fn_800D59A0((void *) var_r23, 1, ((s32)0), ((s32)0));
    M2C_FIELD(var_r23, u16 *, 0x44) = (u16) (M2C_FIELD(var_r23, u16 *, 0x44) | 0x100);
block_36:
    temp_r5 = M2C_FIELD(var_r29, void **, 0);
    var_r4_2 = 0;
    var_r3_2 = M2C_FIELD(temp_r5, u32 **, 0);
    temp_r5_2 = M2C_FIELD(temp_r5, u32 *, 4);
    sp30 = var_r3_2;
    *((s32 *) &sp34) = temp_r5_2;
    if (var_r3_2 == NULL) {
        goto block_39;
    }
    if ((u32) *var_r3_2 != temp_r5_2) {
        goto block_39;
    }
    var_r4_2 = 1;
block_39:
    if (var_r4_2 == 0) {
        goto block_47;
    }
    var_r5 = 0;
    if (var_r3_2 == NULL) {
        goto block_43;
    }
    if ((u32) *var_r3_2 != sp34) {
        goto block_43;
    }
    var_r5 = 1;
block_43:
    if (var_r5 == 0) {
        goto block_45;
    }
    goto block_46;
block_45:
    var_r3_2 = NULL;
block_46:
    /* add `extern f32 fn_800D3B44(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3_3 = fn_800D3B44(var_r3_2, 0x3F00);
    goto block_48;
block_47:
    var_r3_3 = 0;
block_48:
    if ((s32) var_r3_3 != 0) {
        goto block_61;
    }
    temp_r24_2 = M2C_FIELD(var_r29, void **, 0);
    var_r5_2 = 0;
    var_r3_4 = M2C_FIELD(temp_r24_2, u32 **, 0);
    if (var_r3_4 == NULL) {
        goto block_52;
    }
    if ((u32) *var_r3_4 != (u32) M2C_FIELD(temp_r24_2, u32 *, 4)) {
        goto block_52;
    }
    var_r5_2 = 1;
block_52:
    if (!var_r5_2) {
        goto block_60;
    }
    var_r5_3 = 0;
    if (var_r3_4 == NULL) {
        goto block_56;
    }
    if ((u32) *var_r3_4 != (u32) M2C_FIELD(temp_r24_2, u32 *, 4)) {
        goto block_56;
    }
    var_r5_3 = 1;
block_56:
    if (var_r5_3 == 0) {
        goto block_58;
    }
    goto block_59;
block_58:
    var_r3_4 = NULL;
block_59:
    fn_800D65BC((u32) var_r3_4);
block_60:
    M2C_FIELD(temp_r24_2, u32 **, 0) = NULL;
block_61:
    var_r22 = 0;
loop_62:
    temp_r5_3 = M2C_FIELD(var_r29, void **, 0);
    var_r4_3 = 0;
    var_r3_5 = M2C_FIELD(temp_r5_3, u32 **, 0);
    temp_r5_4 = M2C_FIELD(temp_r5_3, u32 *, 4);
    sp28 = var_r3_5;
    *((s32 *) &sp2C) = temp_r5_4;
    sp14 = M2C_FIELD(arg5, M2C_UNK *, 0);
    if (var_r3_5 == NULL) {
        goto block_65;
    }
    if ((u32) *var_r3_5 != temp_r5_4) {
        goto block_65;
    }
    var_r4_3 = 1;
block_65:
    if (var_r4_3 != 0) {
        goto block_67;
    }
    var_r3_6 = -1;
    goto block_74;
block_67:
    var_r5_4 = 0;
    spC = sp14;
    if (var_r3_5 == NULL) {
        goto block_70;
    }
    if ((u32) *var_r3_5 != sp2C) {
        goto block_70;
    }
    var_r5_4 = 1;
block_70:
    if (var_r5_4 == 0) {
        goto block_72;
    }
    goto block_73;
block_72:
    var_r3_5 = NULL;
block_73:
    var_r3_6 = fn_800D3944(var_r3_5, (s32) arg2, (s32) arg3, (s32) arg4, &spC);
block_74:
    var_r3 = (M2C_UNK *) CLZ(-1 - var_r3_6);
    var_r0_4 = (u32) var_r3 >> 5U;
    if ((u8) ((u32) var_r3 >> 5U) == 0) {
        goto block_76;
    }
    var_r0_4 = var_r22 != 0;
block_76:
    if ((u8) var_r0_4 != 0) {
        goto block_10;
    }
    temp_r4_2 = M2C_FIELD(var_r29, u16 *, 8);
    if (temp_r4_2 == 0) {
        goto block_129;
    }
    if (&lbl_80386170 == NULL) {
        goto block_83;
    }
    M2C_FIELD(&lbl_80386170, u32 *, 0) = 0U;
    if (M2C_FIELD(&lbl_80386170, u32 *, 0)) M2C_FIELD(&lbl_80386170, s32 *, 4) = -1;
block_83:
    temp_r22_2 = lbl_80386178;
    if (temp_r22_2 == NULL) {
        goto block_107;
    }
    temp_r21_2 = *((u8 *)&lbl_802D3FE0 + (temp_r4_2 * 2));
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r22_2, -1, 0x400);
    temp_r3_5 = temp_ret_2;
    var_r23_2 = temp_r3_5;
    if (var_r23_2 != 0) {
        goto block_86;
    }
    var_r23_2 = 0;
    goto block_90;
block_86:
    fn_800D664C(temp_r3_5, lbl_803862B4 + (temp_r21_2 * 4), (u32) (temp_r22_2 + 0x58), (u32) (temp_r22_2 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret_2)));
    if ((u8) M2C_FIELD(var_r23_2, u8 *, 0x1D6) != 0) {
        goto block_90;
    }
    if (var_r23_2 == 0) {
        goto block_89;
    }
    fn_800D65BC(var_r23_2);
block_89:
    var_r23_2 = 0;
block_90:
    if (var_r23_2 == 0) {
        goto block_107;
    }
    if (&lbl_80386170 == NULL) {
        goto block_96;
    }
    M2C_FIELD(&lbl_80386170, u32 *, 0) = var_r23_2;
    if (var_r23_2 == 0) {
        goto block_94;
    }
    var_r0_5 = M2C_FIELD(var_r23_2, s32 *, 0);
    goto block_95;
block_94:
    var_r0_5 = -1;
block_95:
    M2C_FIELD(&lbl_80386170, s32 *, 4) = var_r0_5;
block_96:
    fn_800D56C4(var_r23_2);
    if (arg0 == 0) {
        goto block_98;
    }
    var_r0_6 = arg0;
    goto block_99;
block_98:
    var_r0_6 = (u32) lbl_80386178;
block_99:
    M2C_FIELD(var_r23_2, u32 *, 0x1AC) = var_r0_6;
    temp_r3_6 = M2C_FIELD(var_r23_2, u32 *, 0x1AC);
    if (temp_r3_6 == 0) {
        goto block_101;
    }
    var_r0_7 = M2C_FIELD(temp_r3_6, M2C_UNK *, 0);
    goto block_102;
block_101:
    var_r0_7 = -1;
block_102:
    M2C_FIELD(var_r23_2, s32 *, 0x1B0) = var_r0_7;
    fn_800D637C((void *) var_r23_2, (void *) arg2);
    fn_800D631C((void *) var_r23_2, (s32) arg3, 0);
    fn_800D624C((void *) var_r23_2, ((s32)0));
    if ((u32) lbl_8038617C == 0U) {
        goto block_104;
    }
    M2C_FIELD(var_r23_2, u8 *, 0x46) = (u8) (M2C_FIELD(var_r23_2, u8 *, 0x46) | 1);
block_104:
    if ((u32) lbl_80386180 == 0U) {
        goto block_106;
    }
    fn_800D5B34((void *) var_r23_2, 0);
block_106:
    fn_800D59A0((void *) var_r23_2, 1, ((s32)0), ((s32)0));
    M2C_FIELD(var_r23_2, u16 *, 0x44) = (u16) (M2C_FIELD(var_r23_2, u16 *, 0x44) | 0x100);
block_107:
    var_r3_7 = 0;
    sp20 = (u32 *) M2C_FIELD(&lbl_80386170, u32 *, 0);
    sp24 = lbl_80386174;
    if ((u32) M2C_FIELD(&lbl_80386170, u32 *, 0) == 0) {
        goto block_110;
    }
    if ((u32) *M2C_FIELD(&lbl_80386170, u8 ***, 0) != (u32) lbl_80386174) {
        goto block_110;
    }
    var_r3_7 = 1;
block_110:
    if (var_r3_7 == 0) {
        goto block_118;
    }
    var_r4_4 = 0;
    if (sp20 == NULL) {
        goto block_114;
    }
    if ((u32) *sp20 != sp24) {
        goto block_114;
    }
    var_r4_4 = 1;
block_114:
    if (var_r4_4 == 0) {
        goto block_116;
    }
    var_r3_8 = sp20;
    goto block_117;
block_116:
    var_r3_8 = NULL;
block_117:
    fn_800D6560(var_r3_8, (void *) arg4);
block_118:
    var_r3 = NULL;
    sp10 = M2C_FIELD(arg5, M2C_UNK *, 0);
    sp18 = (u32 *) M2C_FIELD(&lbl_80386170, u32 *, 0);
    sp1C = lbl_80386174;
    if ((u32) M2C_FIELD(&lbl_80386170, u32 *, 0) == 0) {
        goto block_121;
    }
    if ((u32) *M2C_FIELD(&lbl_80386170, u8 ***, 0) != (u32) lbl_80386174) {
        goto block_121;
    }
    var_r3 = (M2C_UNK *)1U;
block_121:
    if ((u8) var_r3 == 0) {
        goto block_129;
    }
    var_r5_5 = 0;
    sp8 = sp10;
    if (sp18 == NULL) {
        goto block_125;
    }
    if ((u32) *sp18 != sp1C) {
        goto block_125;
    }
    var_r5_5 = 1;
block_125:
    if (var_r5_5 == 0) {
        goto block_127;
    }
    var_r3_9 = sp18;
    goto block_128;
block_127:
    var_r3_9 = NULL;
block_128:
    var_r3 = (int *) (fn_800D5908((u32) var_r3_9, (u32) &sp8, -1U));
block_129:
    return (u32) var_r3;
}
