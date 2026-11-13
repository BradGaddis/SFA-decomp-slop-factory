#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022CD48;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802C07B0;
extern s32 lbl_80385F20;
extern void *lbl_80385F2C;
extern s32 lbl_80385F34;
extern s16 lbl_80385F3C;
extern const f32 lbl_803885E8;
extern const f32 lbl_80388618;

u32 fn_800911D4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1) {
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f30;
    s16 temp_r0_2;
    s16 temp_r6;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r3;
    s32 var_r6;
    s8 var_r10;
    u32 temp_r28;
    u32 var_r4;
    void *temp_r31;

    var_r4 = arg1;
    var_f30 = farg0;
    temp_r28 = var_r4;
    var_r3 = -1;
    if ((void *) lbl_80385F2C == NULL) {
        goto block_26;
    }
    if ((s32) arg0 < 0) {
        goto block_26;
    }
    if ((s32) arg0 >= 0x115) {
        goto block_26;
    }
    temp_r31 = (u8 *)&lbl_8022CD48 + (arg0 * 0x18);
    if (!(M2C_FIELD(temp_r31, s16 *, 4) & 8)) {
        goto block_5;
    }
    if ((M2C_FIELD & 0xFF)(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        goto block_26;
    }
block_5:
    var_r6 = 0;
    var_r3 = lbl_80385F20;
    goto loop_9;
block_6:
    if (var_r3 < 0x80) {
        goto block_8;
    }
    var_r3 = 0;
block_8:
    var_r6 += 1;
    var_r3 += 1;
loop_9:
    if (var_r6 >= 0x80) {
        goto block_11;
    }
    if ((s16) M2C_FIELD(((u8 *)&lbl_802C07B0 + (var_r3 * 0x74)), s16 *, 0x24) != 0) {
        goto block_6;
    }
block_11:
    if (var_r6 >= 0x80) {
        goto block_13;
    }
    lbl_80385F20 = var_r3;
    goto block_17;
block_13:
    lbl_80385F3C = 1;
    if ((s16) M2C_FIELD(&lbl_802C07B0, s16 *, 0x24) == 2) {
        goto block_15;
    }
    if ((s16) M2C_FIELD(&lbl_802C07B0, s16 *, 0x24) != 3) {
        goto block_16;
    }
block_15:
    temp_r4 = lbl_80385F20 * 0x74;
    fn_8018A940((u8 *)&lbl_802C07B0 + temp_r4, temp_r4, (s32) &lbl_802C07B0);
block_16:
    var_r3 = lbl_80385F20;
    *((u8 *)&lbl_802C07B0 + 0x24 + (var_r3 * 0x74)) = 0;
block_17:
    temp_r0 = lbl_80385F20 + 1;
    lbl_80385F20 = temp_r0;
    if (temp_r0 < 0x80) {
        goto block_19;
    }
    lbl_80385F20 = 0;
block_19:
    var_r10 = 0;
    temp_r6 = M2C_FIELD(temp_r31, s16 *, 4);
    var_r4 = (u32) ((u8 *)&lbl_802C07B0 + (var_r3 * 0x74));
    M2C_FIELD(var_r4, s16 *, 0x30) = (s16) arg0;
    M2C_FIELD(var_r4, s16 *, 0x24) = 1;
    M2C_FIELD(var_r4, s8 *, 0x26) = 1;
    M2C_FIELD(var_r4, s16 *, 0x2C) = (s16) (M2C_FIELD(temp_r31, s16 *, 0) + arg2);
    M2C_FIELD(var_r4, s16 *, 0x2E) = (s16) M2C_FIELD(temp_r31, s16 *, 2);
    M2C_FIELD(var_r4, s16 *, 0x32) = 0;
    M2C_FIELD(var_r4, s8 *, 0x27) = (s8) (temp_r6 & 1);
    if (!(temp_r6 & 2)) {
        goto block_21;
    }
    var_r10 = (((u32) temp_r6 >> 6U) & 1) + 1;
block_21:
    temp_r0_2 = M2C_FIELD(temp_r31, s16 *, 4);
    M2C_FIELD(var_r4, s8 *, 0x28) = var_r10;
    M2C_FIELD(var_r4, s8 *, 0x29) = (s8) (((u32) temp_r0_2 >> 4U) & 1);
    M2C_FIELD(var_r4, u8 *, 0x2A) = (u8) (((u32) temp_r0_2 >> 5U) & 1);
    if ((s8) M2C_FIELD(var_r4, u8 *, 0x2A) == 0) {
        goto block_23;
    }
    temp_f1 = M2C_FIELD(lbl_80385F2C, f32 *, 0x3C);
    var_f30 *= temp_f1;
    M2C_FIELD(lbl_80385F2C, f32 *, 0x3C) = (f32) (temp_f1 * lbl_80388618);
block_23:
    temp_f2 = var_f30 * M2C_FIELD(temp_r31, f32 *, 8);
    M2C_FIELD(var_r4, f32 *, 0x48) = farg1;
    M2C_FIELD(var_r4, f32 *, 0x4C) = temp_f2;
    M2C_FIELD(var_r4, f32 *, 0x50) = temp_f2;
    M2C_FIELD(var_r4, f32 *, 0x54) = (f32) M2C_FIELD(temp_r31, f32 *, 0xC);
    M2C_FIELD(var_r4, f32 *, 0x38) = (f32) M2C_FIELD(temp_r28, f32 *, 0);
    M2C_FIELD(var_r4, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r28, f32 *, 4);
    M2C_FIELD(var_r4, f32 *, 0x40) = (f32) M2C_FIELD(temp_r28, f32 *, 8);
    M2C_FIELD(var_r4, u32 *, 0x44) = temp_r28;
    M2C_FIELD(var_r4, f32 *, 0x58) = (f32) lbl_803885E8;
    M2C_FIELD(var_r4, f32 *, 0x5C) = (f32) lbl_803885E8;
    M2C_FIELD(var_r4, f32 *, 0x60) = (f32) lbl_803885E8;
    M2C_FIELD(var_r4, f32 *, 0x64) = (f32) lbl_803885E8;
    M2C_FIELD(var_r4, s32 *, 0x68) = (s32) lbl_80385F34;
    lbl_80385F34 = (lbl_80385F34 + 1) & 0x7FFF;
    M2C_FIELD(var_r4, u32 *, 0x6C) = arg3;
    if (arg3 == 0) {
        goto block_25;
    }
    M2C_FIELD(var_r4, u8 ***, 0x70) = (unsigned char **) ((s32) M2C_FIELD(arg3, M2C_UNK *, 0));
block_25:
    M2C_FIELD(var_r4, s32 *, 8) = -1;
block_26:
    if (var_r3 < 0) {
        goto block_28;
    }
    var_r3 = M2C_FIELD(var_r4, s32 *, 0x68);
block_28:
    return (u32) var_r3;
}
