#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022CD48;
__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802C07B0;
extern s32 lbl_80385F20;
extern f32 lbl_80385F24;
extern u32 lbl_80385F2C;
extern s32 lbl_80385F34;
extern s16 lbl_80385F3C;
extern const f32 lbl_803885C8;
extern const f32 lbl_803885CC;
extern const f32 lbl_803885D0;
extern const f32 lbl_803885D4;
extern const f32 lbl_803885D8;
extern f32 lbl_803885DC;
extern const f32 lbl_803885E8;
extern const f32 lbl_80388600;
extern f32 lbl_80388604;

u32 fn_80091A44(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s16 temp_r31;
    s16 temp_r8;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r28;
    s32 var_r3;
    s32 var_r6;
    s8 var_r7;
    u32 var_r24;
    void *temp_r25;
    void *temp_r29;
    void *var_r30;

    u32 saved_reg_r30;
    var_r30 = (void *) (saved_reg_r30);
    *((s32 *) &var_r24) = arg0;
    var_r28 = -1;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        goto block_3;
    }
    if ((s32) var_r24 == 0) {
        goto block_3;
    }
    return -1U;
block_3:
    if ((u32) lbl_80385F2C == 0U) {
        goto block_43;
    }
    if ((s32) arg1 < 0) {
        goto block_43;
    }
    if ((s32) arg1 >= 0x115) {
        goto block_43;
    }
    temp_r29 = (u8 *)&lbl_8022CD48 + (arg1 * 0x18);
    if (!(M2C_FIELD(temp_r29, s16 *, 4) & 8)) {
        goto block_8;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        goto block_43;
    }
block_8:
    var_r6 = 0;
    var_r3 = lbl_80385F20;
    goto loop_12;
block_9:
    if (var_r3 < 0x80) {
        goto block_11;
    }
    var_r3 = 0;
block_11:
    var_r6 += 1;
    var_r3 += 1;
loop_12:
    if (var_r6 >= 0x80) {
        goto block_14;
    }
    if ((s16) M2C_FIELD(((u8 *)&lbl_802C07B0 + (var_r3 * 0x74)), s16 *, 0x24) != 0) {
        goto block_9;
    }
block_14:
    if (var_r6 >= 0x80) {
        goto block_16;
    }
    lbl_80385F20 = var_r3;
    goto block_20;
block_16:
    lbl_80385F3C = 1;
    if ((s16) M2C_FIELD(&lbl_802C07B0, s16 *, 0x24) == 2) {
        goto block_18;
    }
    if ((s16) M2C_FIELD(&lbl_802C07B0, s16 *, 0x24) != 3) {
        goto block_19;
    }
block_18:
    temp_r4 = lbl_80385F20 * 0x74;
    fn_8018A940((u8 *)&lbl_802C07B0 + temp_r4, temp_r4, (s32) &lbl_802C07B0);
block_19:
    var_r3 = lbl_80385F20;
    *((u8 *)&lbl_802C07B0 + 0x24 + (var_r3 * 0x74)) = 0;
block_20:
    temp_r0 = lbl_80385F20 + 1;
    lbl_80385F20 = temp_r0;
    if (temp_r0 < 0x80) {
        goto block_22;
    }
    lbl_80385F20 = 0;
block_22:
    temp_r8 = M2C_FIELD(temp_r29, s16 *, 4);
    var_r30 = (u8 *)&lbl_802C07B0 + (var_r3 * 0x74);
    M2C_FIELD(var_r30, s16 *, 0x30) = (s16) arg1;
    var_r7 = 0;
    M2C_FIELD(var_r30, s16 *, 0x2C) = (s16) (M2C_FIELD(temp_r29, s16 *, 0) + arg3);
    var_r28 = var_r3;
    M2C_FIELD(var_r30, s16 *, 0x2E) = (s16) M2C_FIELD(temp_r29, s16 *, 2);
    M2C_FIELD(var_r30, s16 *, 0x24) = 2;
    M2C_FIELD(var_r30, s8 *, 0x26) = 0;
    M2C_FIELD(var_r30, s8 *, 0x27) = 0;
    if (!(temp_r8 & 2)) {
        goto block_24;
    }
    var_r7 = (((u32) temp_r8 >> 6U) & 1) + 1;
block_24:
    M2C_FIELD(var_r30, s8 *, 0x28) = var_r7;
    temp_r25 = (u8 *)&lbl_8029B2F0 + (var_r24 * 0xBC);
    temp_f4 = farg0 * M2C_FIELD(temp_r29, f32 *, 8);
    M2C_FIELD(var_r30, u8 *, 0x29) = (u8) (((u32) M2C_FIELD(temp_r29, s16 *, 4) >> 4U) & 1);
    M2C_FIELD(var_r30, s32 *, 0x44) = 0;
    M2C_FIELD(var_r30, s8 *, 0x2A) = 0;
    M2C_FIELD(var_r30, s16 *, 0x32) = 0;
    M2C_FIELD(var_r30, f32 *, 0x4C) = temp_f4;
    M2C_FIELD(var_r30, f32 *, 0x50) = temp_f4;
    temp_r3 = (s16) (fn_8015F1BC(-(((lbl_803885CC * M2C_FIELD(temp_r25, f32 *, 0x28)) / lbl_803885D0) - lbl_803885D4), -(M2C_FIELD(temp_r25, f32 *, 0x24) - lbl_803885CC), lbl_803885CC) >> 8) - 0x40;
    ((s32)0);
    if (M2C_FIELD(temp_r25, f32 *, 0x28) != lbl_803885D4) {
        goto block_26;
    }
    var_f0 = lbl_803885C8;
    goto block_27;
block_26:
    var_f0 = lbl_803885DC;
block_27:
    temp_r31 = (s16) (((f32) (s8) arg2 * ((M2C_FIELD(temp_r25, f32 *, 0x18) / lbl_803885D8) * var_f0)) + (f32) temp_r3);
    M2C_FIELD(var_r30, s16 *, 0x34) = temp_r31;
    if (M2C_FIELD(temp_r29, s16 *, 4) & 4) {
        goto block_29;
    }
    var_r24 = 0;
block_29:
    M2C_FIELD(var_r30, s32 *, 8) = -1;
    if (!(farg1 <= lbl_803885E8)) {
        goto block_35;
    }
    temp_r0_2 = temp_r31 & ~-((fn_8018A740(0x43300000) == 0) & 1);
    if ((s8) M2C_FIELD(var_r30, u8 *, 0x29) == 0) {
        goto block_32;
    }
    var_f0_2 = lbl_803885C8;
    goto block_33;
block_32:
    var_f0_2 = lbl_80385F24;
block_33:
    fn_8018A7C0((u32) (u16) (M2C_FIELD(temp_r29, s16 *, 0) + arg3), (u32) (u16) (M2C_FIELD(temp_r29, s16 *, 2) + var_r24), (u32) temp_r0_2, 0U, (u32) var_r30, farg0 * M2C_FIELD(temp_r29, f32 *, 8) * var_f0_2);
    if (fn_8018AF44(var_r30) != 0) {
        goto block_39;
    }
    fn_8018B01C((s32) var_r30);
    goto block_39;
block_35:
    temp_r0_3 = temp_r31 & ~-((fn_8018A740(0x43300000) == 0) & 1);
    if ((s8) M2C_FIELD(var_r30, u8 *, 0x29) == 0) {
        goto block_37;
    }
    goto block_38;
block_37:
block_38:
    fn_8018AFDC((s32) (u16) (M2C_FIELD(temp_r29, s16 *, 0) + arg3), (s32) (u16) (M2C_FIELD(temp_r29, s16 *, 2) + var_r24), (s32) temp_r0_3, 0, (s32) ((lbl_80388600 * farg1) / lbl_80388604), (s32) var_r30);
block_39:
    M2C_FIELD(var_r30, s32 *, 0x68) = (s32) lbl_80385F34;
    lbl_80385F34 = (lbl_80385F34 + 1) & 0x7FFF;
    M2C_FIELD(var_r30, u32 *, 0x6C) = arg4;
    if (arg4 == 0) {
        goto block_41;
    }
    M2C_FIELD(var_r30, u8 ***, 0x70) = (unsigned char **) ((s32) M2C_FIELD(arg4, M2C_UNK *, 0));
block_41:
    if (fn_8018AF44(var_r30) == 0) {
        goto block_43;
    }
    var_r28 = -1;
    M2C_FIELD(var_r30, s16 *, 0x24) = 0;
block_43:
    if (var_r28 < 0) {
        goto block_45;
    }
    var_r28 = M2C_FIELD(var_r30, s32 *, 0x68);
block_45:
    return (u32) var_r28;
}
