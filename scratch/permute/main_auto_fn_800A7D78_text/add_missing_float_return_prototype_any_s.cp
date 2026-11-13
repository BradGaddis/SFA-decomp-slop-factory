#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800A7084(void *);
extern "C" M2C_UNK fn_800A70F4(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800A8774(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801EFB1C(f32, f32);

__declspec(section ".data") extern M2C_UNK lbl_802D1C40;
__declspec(section ".data") extern M2C_UNK lbl_802D1CA0;

extern "C" u32 fn_800A7D78(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    s16 spA;
    s16 sp8;
    M2C_UNK *var_r3;
    f32 var_f1;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r29;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_ret_2;
    s32 temp_ret_6;
    u16 temp_r23;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r26;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_ret;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 temp_ret_9;
    u32 var_r21;
    u32 var_r21_2;
    u32 var_r22;
    u32 var_r22_2;
    u32 var_r24;
    u32 var_r25;
    u32 var_r25_2;
    u32 var_r30;
    u32 var_r31;
    u32 var_r3_2;

    *((s32 *) &var_r3_2) = arg0;
    var_f1 = farg0;
    temp_r26 = var_r3_2;
    var_r30 = arg1;
    var_r21 = 0;
    var_r31 = 0U;
    temp_r29 = M2C_FIELD(&lbl_802D1CA0, s32 *, 4);
    goto loop_52;
block_1:
    if (var_r30 != 0) {
        goto block_3;
    }
    var_r25 = 0;
    goto block_23;
block_3:
    var_f1 = M2C_FIELD(&lbl_802D1CA0, f32 *, 0x18);
    var_r22 = var_r30;
    var_r25 = 0;
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = var_f1;
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_802D1CA0, f32 *, 0x1C);
    goto loop_22;
block_4:
    if ((s32) temp_r0 == -1) {
        goto block_23;
    }
    spA = (s16) temp_r0;
    temp_r4 = temp_r0 & 0xE0000000;
    temp_r5 = ((u32) M2C_FIELD(var_r22, M2C_UNK *, 0) >> 0x10U) & 0x1FFF;
    if (temp_r4 == 0) {
        goto block_17;
    }
    if (temp_r4 >= 0) {
        goto block_13;
    }
    if (temp_r4 == 0xC0000000) {
        goto block_18;
    }
    if (temp_r4 >= 0xC0000000) {
        goto block_21;
    }
    var_r3_2 = 0x80000000;
    if (temp_r4 >= 0x80000001) {
        goto block_21;
    }
    goto block_20;
block_13:
    if (temp_r4 == 0x60000000) {
        goto block_19;
    }
    if (temp_r4 >= 0x60000000) {
        goto block_21;
    }
    if (temp_r4 == 0x20000000) {
        goto block_17;
    }
    goto block_21;
block_17:
    temp_ret = fn_801EFB1C((f32) var_r25 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    var_r3_2 = temp_ret;
    var_r25 = var_r3_2;
    goto block_21;
block_18:
    fn_800A70F4((s32) var_r3_2, temp_r4);
    /* add `extern f32 fn_800A7084(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_800A7084(&spA);
    var_f1 = (*( f32 *)(void *)&(temp_ret_2));
    var_r3_2 = temp_ret_2;
    var_r25 = (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26) + (var_r25 + var_r3_2);
    goto block_21;
block_19:
    temp_ret_3 = fn_801EFB1C((f32) var_r25 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
    var_f1 = (*( f32 *)(void *)&(temp_ret_3));
    var_r3_2 = temp_ret_3;
    var_r25 = var_r3_2;
    goto block_21;
block_20:
    temp_ret_4 = fn_801EFB1C((f32) var_r25 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
    var_f1 = (*( f32 *)(void *)&(temp_ret_4));
    var_r3_2 = temp_ret_4;
    var_r25 = var_r3_2;
block_21:
    var_r22 += 4;
loop_22:
    temp_r0 = M2C_FIELD(var_r22, M2C_UNK *, 0);
    if (temp_r0 != 0) {
        goto block_4;
    }
block_23:
    if (var_r21 >= var_r25) {
        goto loop_49;
    }
    var_r3_2 = (u32) &lbl_802D1CA0;
    if (var_r30 != 0) {
        goto block_26;
    }
    var_r22_2 = 0;
    goto block_46;
block_26:
    var_f1 = M2C_FIELD((u32) &lbl_802D1CA0, f32 *, 0x18);
    var_r21_2 = var_r30;
    var_r22_2 = 0;
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = var_f1;
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = (f32) M2C_FIELD((u32) &lbl_802D1CA0, f32 *, 0x1C);
    goto loop_45;
block_27:
    if ((s32) temp_r0_2 == -1) {
        goto block_46;
    }
    sp8 = (s16) temp_r0_2;
    temp_r4_2 = temp_r0_2 & 0xE0000000;
    temp_r5_2 = ((u32) M2C_FIELD(var_r21_2, M2C_UNK *, 0) >> 0x10U) & 0x1FFF;
    if (temp_r4_2 == 0) {
        goto block_40;
    }
    if (temp_r4_2 >= 0) {
        goto block_36;
    }
    if (temp_r4_2 == 0xC0000000) {
        goto block_41;
    }
    if (temp_r4_2 >= 0xC0000000) {
        goto block_44;
    }
    var_r3_2 = 0x80000000;
    if (temp_r4_2 >= 0x80000001) {
        goto block_44;
    }
    goto block_43;
block_36:
    if (temp_r4_2 == 0x60000000) {
        goto block_42;
    }
    if (temp_r4_2 >= 0x60000000) {
        goto block_44;
    }
    if (temp_r4_2 == 0x20000000) {
        goto block_40;
    }
    goto block_44;
block_40:
    temp_ret_5 = fn_801EFB1C((f32) var_r22_2 + (((f32) temp_r5_2 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD((u32) &lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
    var_f1 = (*( f32 *)(void *)&(temp_ret_5));
    var_r3_2 = temp_ret_5;
    var_r22_2 = var_r3_2;
    goto block_44;
block_41:
    fn_800A70F4((s32) var_r3_2, temp_r4_2);
    temp_ret_6 = fn_800A7084(&sp8);
    var_f1 = (*( f32 *)(void *)&(temp_ret_6));
    var_r3_2 = temp_ret_6;
    var_r22_2 = (s8) M2C_FIELD((u32) &lbl_802D1CA0, u8 *, 0x26) + (var_r22_2 + var_r3_2);
    goto block_44;
block_42:
    temp_ret_7 = fn_801EFB1C((f32) var_r22_2 + (((f32) temp_r5_2 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD((u32) &lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
    var_f1 = (*( f32 *)(void *)&(temp_ret_7));
    var_r3_2 = temp_ret_7;
    var_r22_2 = var_r3_2;
    goto block_44;
block_43:
    temp_ret_8 = fn_801EFB1C((f32) var_r22_2 + (((f32) temp_r5_2 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD((u32) &lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
    var_f1 = (*( f32 *)(void *)&(temp_ret_8));
    var_r3_2 = temp_ret_8;
    var_r22_2 = var_r3_2;
block_44:
    var_r21_2 += 4;
loop_45:
    temp_r0_2 = M2C_FIELD(var_r21_2, M2C_UNK *, 0);
    if (temp_r0_2 != 0) {
        goto block_27;
    }
block_46:
    var_r21 = var_r22_2;
    goto loop_49;
block_47:
    if ((u32) temp_r0_3 == 0U) {
        goto block_50;
    }
    var_r30 += 4;
loop_49:
    temp_r0_3 = M2C_FIELD(var_r30, M2C_UNK *, 0);
    if (temp_r0_3 != -1) {
        goto block_47;
    }
block_50:
    if ((u32) temp_r0_3 == 0U) {
        goto block_53;
    }
    var_r31 += 1;
    var_r30 += 4;
loop_52:
    if (var_r31 < arg2) {
        goto block_1;
    }
block_53:
    var_r3 = &lbl_802D1CA0;
    var_r25_2 = arg1;
    temp_r23 = temp_r29 + ((u32) (temp_r26 - var_r21) >> 1U);
    var_r24 = 0U;
    goto loop_63;
block_54:
    if ((s32) temp_r23 < 0) {
        goto block_56;
    }
    M2C_FIELD(&lbl_802D1CA0, s32 *, 4) = (s32) temp_r23;
block_56:
    if ((s32) M2C_FIELD(&lbl_802D1CA0, s32 *, 8) < 0) {
        goto block_58;
    }
    M2C_FIELD(&lbl_802D1CA0, s32 *, 8) = (s32) (u16) M2C_FIELD(&lbl_802D1CA0, s32 *, 8);
block_58:
    temp_ret_9 = fn_800A8774(var_r25_2, 1U, ((s32)0), ((s32)0), var_f1, ((s32)0));
    var_f1 = (*( f32 *)(void *)&(temp_ret_9));
    var_r3 = (int *) (temp_ret_9);
    goto loop_61;
block_59:
    if ((u32) temp_r0_4 == 0U) {
        goto block_64;
    }
    var_r25_2 += 4;
loop_61:
    temp_r0_4 = M2C_FIELD(var_r25_2, M2C_UNK *, 0);
    if (temp_r0_4 != -1) {
        goto block_59;
    }
    var_r3 = (M2C_UNK *) M2C_FIELD(&lbl_802D1CA0, s32 *, 8);
    var_r24 += 1;
    var_r25_2 += 4;
    M2C_FIELD(&lbl_802D1CA0, s32 *, 8) = (s32) (var_r3 + M2C_FIELD(&lbl_802D1CA0, u8 *, 0x24));
loop_63:
    if (var_r24 < arg2) {
        goto block_54;
    }
block_64:
    return (u32) var_r3;
}
