#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021524C;
__declspec(section ".data") extern f32 lbl_802D2B7C;
extern f32 lbl_80385B08;
extern f32 lbl_80386240;
extern u8 lbl_80386244;
extern const f32 lbl_80389814;
extern const f32 lbl_80389818;
extern const f32 lbl_8038981C;
extern f32 lbl_80389820;
extern f32 lbl_80389824;
extern const f32 lbl_80389828;

void fn_800EC130(void) {
    s32 sp34;
    s32 sp30;
    u32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    f32 temp_f31;
    s32 spC;
    f32 temp_ret;
    s32 sp8;
    f32 *var_r3;
    f32 temp_f1;
    f32 temp_f28;
    s32 var_r29;
    f32 temp_f30;
    s32 sp10;
    f32 *var_r28;
    s32 var_r27;
    f32 temp_f29;
    u32 var_r4;

    var_r4 = M2C_FIELD(&lbl_8021524C, u32 *, 0x24);
    sp8 = M2C_FIELD(&lbl_8021524C, s32 *, 0);
    spC = M2C_FIELD(&lbl_8021524C, s32 *, 4);
    sp10 = M2C_FIELD(&lbl_8021524C, s32 *, 8);
    sp14 = M2C_FIELD(&lbl_8021524C, s32 *, 0xC);
    sp18 = M2C_FIELD(&lbl_8021524C, s32 *, 0x10);
    sp1C = M2C_FIELD(&lbl_8021524C, s32 *, 0x14);
    sp20 = M2C_FIELD(&lbl_8021524C, s32 *, 0x18);
    sp24 = M2C_FIELD(&lbl_8021524C, s32 *, 0x1C);
    sp28 = M2C_FIELD(&lbl_8021524C, s32 *, 0x20);
    sp2C = var_r4;
    sp30 = M2C_FIELD(&lbl_8021524C, s32 *, 0x28);
    sp34 = M2C_FIELD(&lbl_8021524C, s32 *, 0x2C);
    if ((s8) lbl_80386244 == 0) {
        lbl_80386244 = 1;
        lbl_80386240 = lbl_80389814;
    }
    var_r3 = &lbl_802D2B7C;
    temp_f29 = lbl_80389820;
    var_r29 = 0;
    temp_f30 = lbl_8038981C;
    temp_f31 = lbl_80389818;
    var_r28 = &lbl_802D2B7C;
    var_r27 = 0;
    lbl_80386240 += lbl_80385B08;
    do {
        temp_f28 = *(&sp8 + var_r29);
        /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_8015F068((s32) ((temp_f29 * -((temp_f28 * (f32) M2C_BITWISE(f64, fn_801FF69C((u32) var_r3, var_r4, ((s32)0), ((s32)0), ((s32)0), lbl_80386240 / temp_f28))) - lbl_80386240)) / temp_f28));
        temp_f1 = temp_ret;
        var_r3 = *((f32 **) &temp_ret);
        var_r4 = (u32) M2C_BITWISE(u64, temp_ret);
        var_r27 += 3;
        var_r29 += 4;
        *var_r28 = temp_f31 * ((temp_f30 + temp_f1) * temp_f31);
        var_r28 += 0xC;
    } while (var_r27 < 0xC);
    M2C_FIELD(&lbl_802D2B7C, f32 *, 0x30) = (f32) M2C_FIELD(&lbl_802D2B7C, f32 *, 0);
    M2C_FIELD(&lbl_802D2B7C, f32 *, 4) = (f32) ((lbl_80389824 * (M2C_FIELD(&lbl_802D2B7C, f32 *, 0xC) - M2C_FIELD(&lbl_802D2B7C, f32 *, 0))) + M2C_FIELD(&lbl_802D2B7C, f32 *, 0));
    M2C_FIELD(&lbl_802D2B7C, f32 *, 8) = (f32) ((lbl_80389828 * (M2C_FIELD(&lbl_802D2B7C, f32 *, 0xC) - M2C_FIELD(&lbl_802D2B7C, f32 *, 0))) + M2C_FIELD(&lbl_802D2B7C, f32 *, 0));
    M2C_FIELD(&lbl_802D2B7C, f32 *, 0x10) = (f32) ((lbl_80389824 * (M2C_FIELD(&lbl_802D2B7C, f32 *, 0x18) - M2C_FIELD(&lbl_802D2B7C, f32 *, 0xC))) + M2C_FIELD(&lbl_802D2B7C, f32 *, 0xC));
    M2C_FIELD(&lbl_802D2B7C, f32 *, 0x14) = (f32) ((lbl_80389828 * (M2C_FIELD(&lbl_802D2B7C, f32 *, 0x18) - M2C_FIELD(&lbl_802D2B7C, f32 *, 0xC))) + M2C_FIELD(&lbl_802D2B7C, f32 *, 0xC));
    M2C_FIELD(&lbl_802D2B7C, f32 *, 0x1C) = (f32) ((lbl_80389824 * (M2C_FIELD(&lbl_802D2B7C, f32 *, 0x24) - M2C_FIELD(&lbl_802D2B7C, f32 *, 0x18))) + M2C_FIELD(&lbl_802D2B7C, f32 *, 0x18));
    M2C_FIELD(&lbl_802D2B7C, f32 *, 0x20) = (f32) ((lbl_80389828 * (M2C_FIELD(&lbl_802D2B7C, f32 *, 0x24) - M2C_FIELD(&lbl_802D2B7C, f32 *, 0x18))) + M2C_FIELD(&lbl_802D2B7C, f32 *, 0x18));
    M2C_FIELD(&lbl_802D2B7C, f32 *, 0x28) = (f32) ((lbl_80389824 * (M2C_FIELD(&lbl_802D2B7C, f32 *, 0x30) - M2C_FIELD(&lbl_802D2B7C, f32 *, 0x24))) + M2C_FIELD(&lbl_802D2B7C, f32 *, 0x24));
    M2C_FIELD(&lbl_802D2B7C, f32 *, 0x2C) = (f32) ((lbl_80389828 * (M2C_FIELD(&lbl_802D2B7C, f32 *, 0x30) - M2C_FIELD(&lbl_802D2B7C, f32 *, 0x24))) + M2C_FIELD(&lbl_802D2B7C, f32 *, 0x24));
}
