#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223470;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern const f32 lbl_8038A670;

    extern M2C_UNK fn_8011A7A0;
    extern M2C_UNK fn_8011A564;
u32 fn_80119314(u32 arg0, u32 arg1, u32 arg2) {
    s16 spC;
    s16 spA;
    s16 sp8;
    u32 temp_ret;
    u32 var_r3;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x150);
    var_r3 = temp_ret;
    if (var_r3 != 0) {
        fn_8002010C(var_r3, 1U, M2C_BITWISE(f32, temp_ret), ((s32)0));
        M2C_FIELD(var_r3, u32 (**)(u32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float)) (fn_8011A564);
        M2C_FIELD(var_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_8011A7A0);
        M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
        M2C_FIELD(var_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(var_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(var_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
        fn_8011591C((s32) &lbl_80223470, var_r3 + 0x90);
        M2C_FIELD(var_r3, s8 *, 0xAC) = 5;
        M2C_FIELD(var_r3, f32 *, 0xC4) = (f32) lbl_8038A5D8;
        M2C_FIELD(var_r3, f32 *, 0xC8) = (f32) lbl_8038A5D4;
        fn_80031484(var_r3 + 0x110);
        M2C_FIELD(var_r3, f32 *, 0x84) = (f32) (lbl_8038A670 + M2C_BITWISE(f32, fn_80066520(var_r3 + 0x80, 0U, var_r3, 0x7FFU, ((s32)0))));
        sp8 = (s16) M2C_FIELD(var_r3, s32 *, 0x90);
        spA = (s16) M2C_FIELD(var_r3, s32 *, 0x94);
        spC = (s16) M2C_FIELD(var_r3, s32 *, 0x98);
        fn_8008C92C(var_r3 + 0x80, var_r3 + 0xE0, var_r3 + 0xF8, var_r3 + 0xD0, 0U, 6U, 0U, M2C_BITWISE(f32, fn_80014E84(var_r3 + 0x40, (u32) &sp8, 0U, var_r3 + 0x80)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) var_r3, -1, 0x230);
        if (var_r3 != 0) {
            M2C_FIELD(var_r3, f32 *, 0x100) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 0);
            M2C_FIELD(var_r3, f32 *, 0x104) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 4);
            M2C_FIELD(var_r3, f32 *, 0x108) = (f32) M2C_FIELD(&lbl_80223470, f32 *, 8);
            fn_801194C8(var_r3);
            M2C_FIELD(var_r3, s8 *, 0xEE) = (s8) arg2;
            M2C_FIELD(var_r3, s8 *, 0xEF) = 0xE;
            var_r3 = fn_80091A44(arg2, 0xAFU, 0U, 0U, 0U, lbl_8038A5D4, lbl_8038A5D8, ((s32)0), ((s32)0));
        }
    }
    return var_r3;
}
