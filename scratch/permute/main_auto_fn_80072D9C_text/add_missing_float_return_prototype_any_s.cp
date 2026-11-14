#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8008AA5C(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8020B090;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" void *lbl_80385DD0;

    extern M2C_UNK fn_80072170;
    extern M2C_UNK fn_80072658;
    extern M2C_UNK fn_800727F0;
extern "C" u32 fn_80072D9C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s16 var_r28;
    s32 var_r0;
    s32 var_r31;
    s32 var_r5;
    s32 var_r4;
    void *temp_r30;
    u32 temp_r3;

  sp8 = M2C_FIELD(&lbl_8020B090, s32 *, 0);
     temp_r30 = lbl_80385DD0;
    spC = M2C_FIELD(&lbl_8020B090, s32 *, 4);
    sp10 = M2C_FIELD(&lbl_8020B090, s32 *, 8);
    sp14 = M2C_FIELD(&lbl_8020B090, s32 *, 0xC);
    if (!(temp_r30 != NULL)) {
        return 0U;
    }
        goto block_2;
block_2:
    if ((s32) arg1 == 2) {
        goto block_9;
    }
    if ((s32) arg1 >= 2) {
        goto block_6;
    }
    if ((s32) arg1 >= 1) {
        goto block_8;
    }
    goto block_11;
block_6:
    if ((s32) arg1 >= 4) {
        goto block_11;
    }
    goto block_10;
block_8:
    var_r28 = M2C_FIELD((M2C_FIELD(temp_r30, s32 *, 0) + (arg2 * 8)), s16 *, 6);
    goto block_12;
block_9:
    var_r28 = M2C_FIELD((M2C_FIELD(temp_r30, s32 *, 4) + (arg2 * 0x18)), s16 *, 6);
    goto block_12;
block_10:
    var_r28 = M2C_FIELD((M2C_FIELD(temp_r30, s32 *, 8) + (arg2 * 0x30)), s16 *, 8);
    goto block_12;
block_11:
    return 0U;
block_12:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 8) {
        goto block_14;
    }
    var_r5 = 2;
    var_r4 = 4;
    goto block_15;
block_14:
    var_r5 = 1;
    var_r4 = 3;
block_15:
    var_r0 = 0x200;
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) > var_r5) {
        goto block_17;
    }
    var_r0 = 0x100;
block_17:
    *((s32 *) &var_r31) = var_r0;
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) < var_r4) {
        goto block_19;
    }
    var_r31 = var_r0 | 0x40;
block_19:
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xC0);
    if (temp_r3 == 0) {
        goto block_25;
    }
    M2C_FIELD(temp_r3, s16 *, 0xE) = 0xC0;
    M2C_FIELD(temp_r3, s8 *, 4) = 0xC;
    M2C_FIELD(temp_r3, s16 *, 0x38) = (s16) arg1;
    M2C_FIELD(temp_r3, s16 *, 0x3A) = (s16) arg2;
    M2C_FIELD(temp_r3, s32 *, 0x1C) = (s32) (&sp8)[arg1];
    M2C_FIELD(temp_r3, u32 *, 0x3C) = arg3;
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800727F0);
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = (unsigned int (*)(unsigned int)) (fn_80072658);
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x30) = (unsigned int (*)(unsigned int)) (fn_80072170);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    if ((s32) arg1 != 3) {
        goto block_24;
    }
    if (!(var_r28 & 0x1000)) {
        goto block_24;
    }
    if (var_r28 & var_r31) {
        goto block_24;
    }
    fn_8008AA5C(temp_r3, M2C_FIELD(temp_r30, s32 *, 8) + (arg2 * 0x30), (u32) fn_80072658);
    M2C_FIELD((arg0 + (arg2 * 4)), s32 *, 0x3C) = (s32) (temp_r3 + 0x40);
    goto block_25;
block_24:
    M2C_FIELD((arg0 + (arg2 * 4)), s32 *, 0x3C) = 0;
block_25:
    return temp_r3;
}
