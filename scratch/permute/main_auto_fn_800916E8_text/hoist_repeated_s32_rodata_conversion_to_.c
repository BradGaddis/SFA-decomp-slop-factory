#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022CD48;
__declspec(section ".data") extern M2C_UNK lbl_802C07B0;
extern s32 lbl_80385F20;
extern volatile f32 lbl_80385F24;
extern u32 lbl_80385F2C;
extern s32 lbl_80385F34;
extern s16 lbl_80385F3C;
extern const f32 lbl_803885C8;
extern const f32 lbl_803885E8;
extern const f32 lbl_80388600;
extern f32 lbl_80388604;

u32 fn_800916E8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1) {
    f32 temp_f0;
    s16 temp_r0_3;
    f32 var_f0;
    s16 temp_r0_2;
    s16 temp_r4_2;
    s16 temp_r8;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r29;
    s32 var_r3;
    s32 var_r6;
    u8 var_r7;
    void *temp_r30;
    void *var_r31;
    u32 var_r24;

    u32 saved_reg_r31;
    var_r31 = (void *) (saved_reg_r31);
    var_r24 = arg0;
    var_r29 = -1;
    if ((u32) lbl_80385F2C == 0U) {
        goto block_36;
    }
    if ((s32) arg1 < 0) {
        goto block_36;
    }
    if ((s32) arg1 >= 0x115) {
        goto block_36;
    }
    temp_r30 = (u8 *)&lbl_8022CD48 + (arg1 * 0x18);
    if (M2C_FIELD(temp_r30, s16 *, 4) & 8) {
        goto block_36;
    }
    var_r6 = 0;
    var_r3 = lbl_80385F20;
    goto loop_8;
block_5:
    if (var_r3 < 0x80) {
        goto block_7;
    }
    var_r3 = 0;
block_7:
    var_r6 += 1;
    var_r3 += 1;
loop_8:
    if (var_r6 >= 0x80) {
        goto block_10;
    }
    if (M2C_FIELD(((u8 *)&lbl_802C07B0 + (var_r3 * 0x74)), s16 *, 0x24) != 0) {
        goto block_5;
    }
block_10:
    if (var_r6 >= 0x80) {
        goto block_12;
    }
    lbl_80385F20 = var_r3;
    goto block_16;
block_12:
    lbl_80385F3C = 1;
    if ((s16) M2C_FIELD(&lbl_802C07B0, s16 *, 0x24) == 2) {
        goto block_14;
    }
    if ((s16) M2C_FIELD(&lbl_802C07B0, s16 *, 0x24) != 3) {
        goto block_15;
    }
block_14:
    temp_r4 = lbl_80385F20 * 0x74;
    fn_8018A940((u8 *)&lbl_802C07B0 + temp_r4, temp_r4, (s32) &lbl_802C07B0);
block_15:
    var_r3 = lbl_80385F20;
    *((u8 *)&lbl_802C07B0 + 0x24 + (var_r3 * 0x74)) = 0;
block_16:
    temp_r0 = lbl_80385F20 + 1;
    lbl_80385F20 = temp_r0;
    if (temp_r0 < 0x80) {
        goto block_28;
    }
    lbl_80385F20 = 0;
block_18:
    temp_r8 = M2C_FIELD(temp_r30, s16 *, 4);
    var_r31 = (u8 *)&lbl_802C07B0 + (var_r3 * 0x74);
    M2C_FIELD(var_r31, s16 *, 0x30) = (s16) arg1;
    var_r7 = 0;
    M2C_FIELD(var_r31, s16 *, 0x2C) = (s16) (M2C_FIELD(temp_r30, s16 *, 0) + arg3);
    var_r29 = var_r3;
    M2C_FIELD(var_r31, s16 *, 0x2E) = (s16) M2C_FIELD(temp_r30, s16 *, 2);
    M2C_FIELD(var_r31, s16 *, 0x24) = 2;
    M2C_FIELD(var_r31, s8 *, 0x26) = 0;
    M2C_FIELD(var_r31, s8 *, 0x27) = 0;
    if (!(temp_r8 & 2)) {
        goto block_20;
    }
    var_r7 = (((u32) temp_r8 >> 6U) & 1) + 1;
block_20:
    temp_r4_2 = M2C_FIELD(temp_r30, s16 *, 4);
    M2C_FIELD(var_r31, s8 *, 0x28) = var_r7;
    M2C_FIELD(var_r31, u8 *, 0x29) = (u8) (((u32) temp_r4_2 >> 4U) & 1);
    temp_f0 = farg0 * M2C_FIELD(temp_r30, f32 *, 8);
    M2C_FIELD(var_r31, s32 *, 0x44) = 0;
    M2C_FIELD(var_r31, s8 *, 0x2A) = 0;
    M2C_FIELD(var_r31, s16 *, 0x32) = 0;
    M2C_FIELD(var_r31, f32 *, 0x4C) = temp_f0;
    M2C_FIELD(var_r31, f32 *, 0x50) = temp_f0;
    if (temp_r4_2 & 4) {
        goto block_22;
    }
    var_r24 = 0;
block_22:
    M2C_FIELD(var_r31, s16 *, 0x34) = (s16) arg2;
    M2C_FIELD(var_r31, s32 *, 8) = -1;
    ((s32)0);
    if (farg1 != lbl_803885E8) {
        goto block_18;
    }
    temp_r0_2 = arg2 & ~-((fn_8018A740(0) == 0) & 1);
    if ((s8) M2C_FIELD(var_r31, u8 *, 0x29) == 0) {
        goto block_25;
    }
    var_f0 = lbl_803885C8;
    goto block_26;
block_25:
    var_f0 = lbl_80385F24;
block_26:
    fn_8018A7C0((u32) (u16) (M2C_FIELD(temp_r30, s16 *, 0) + arg3), (u32) (u16) (M2C_FIELD(temp_r30, s16 *, 2) + var_r24), (u32) temp_r0_2, 0U, (u32) var_r31, farg0 * M2C_FIELD(temp_r30, f32 *, 8) * var_f0);
    if (fn_8018AF44(var_r31) != 0) {
        goto block_32;
    }
    fn_8018B01C((s32) var_r31);
    goto block_32;
block_28:
    temp_r0_3 = arg2 & ~-((fn_8018A740(0) == 0) & 1);
    if ((s8) M2C_FIELD(var_r31, u8 *, 0x29) == 0) {
        goto block_30;
    }
    goto block_31;
block_30:
block_31:
    fn_8018AFDC((s32) (u16) (M2C_FIELD(temp_r30, s16 *, 0) + arg3), (s32) (u16) (M2C_FIELD(temp_r30, s16 *, 2) + var_r24), (s32) temp_r0_3, 0, (s32) ((lbl_80388600 * farg1) / lbl_80388604), (s32) var_r31, ((s32)0));
block_32:
    M2C_FIELD(var_r31, s32 *, 0x68) = a = (s32) lbl_80385F34;   /* once, before the first call that uses it */;
    lbl_80385F34 = (1 + lbl_80385F34) & 0x7FFF;
    M2C_FIELD(var_r31, u32 *, 0x6C) = arg4;
    if (arg4 == 0) {
        goto block_34;
    }
    M2C_FIELD(var_r31, u8 ***, 0x70) = (unsigned char **) ((s32) M2C_FIELD(arg4, M2C_UNK *, 0));
block_34:
    if (fn_8018AF44(var_r31) == 0) {
        goto block_36;
    }
    var_r29 = -1;
    M2C_FIELD(var_r31, s16 *, 0x24) = 0;
block_36:
    if (var_r29 < 0) {
        goto block_38;
    }
    var_r29 = M2C_FIELD(var_r31, s32 *, 0x68);
block_38:
    return (u32) var_r29;
}
