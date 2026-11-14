#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038711C;
extern volatile f32 lbl_80387128;
extern f32 lbl_8038712C;

    extern M2C_UNK fn_8003D6F0;
    extern M2C_UNK __attribute__((aligned(16))) fn_80029A8C;
    extern M2C_UNK __attribute__((aligned(16))) fn_80029AD0;
u32 fn_80029860(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    s32 sp24;
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    u32 temp_r3;
    u32 phi_r3;
    u32 b0;
    u32 temp_r3_2;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C), -1, 0x130);
    phi_r3 = temp_r3;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float, float)) (fn_80029AD0);
        M2C_FIELD(temp_r3, void (**)(s32), 0x24) = (void (*)(int)) (fn_80029A8C);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_8003D6F0);
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x130;
        M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x30);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0x34);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x38);
        M2C_FIELD(temp_r3, f64 *, 0xE0) = (f64) M2C_FIELD(arg1, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0xE8) = (f64) M2C_FIELD(arg1, f64 *, 8);
        M2C_FIELD(temp_r3, f64 *, 0xF0) = (f64) M2C_FIELD(arg1, f64 *, 0x10);
        M2C_FIELD(temp_r3, f64 *, 0xF8) = (f64) M2C_FIELD(arg1, f64 *, 0x18);
        M2C_FIELD(temp_r3, f64 *, 0x100) = (f64) M2C_FIELD(arg1, f64 *, 0x20);
        M2C_FIELD(temp_r3, f64 *, 0x108) = (f64) M2C_FIELD(arg1, f64 *, 0x28);
        M2C_FIELD(temp_r3, f64 *, 0x110) = (f64) M2C_FIELD(arg1, f32 *, 0x30);
        M2C_FIELD(temp_r3, f64 *, 0x118) = (f64) M2C_FIELD(arg1, f32 *, 0x38);
        M2C_FIELD(temp_r3, f64 *, 0x110) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, f64 *, 0x118) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x261;
        M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) lbl_8038712C;
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) lbl_8038712C;
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) lbl_8038712C;
        M2C_FIELD(temp_r3, s16 *, 0xCC) = (s16) arg2;
        M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) (lbl_80387128 * ((f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x1E2) / (f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x1E0)));
        sp8 = 0;
        spC = -1;
        fn_800D335C((u32) &sp10, (u32) &sp8, temp_r3, 0x56U, 0U, 0U, 0U, 1U, lbl_8038712C);
        *((s32 *) &sp18) = sp8;
        *((s32 *) &sp1C) = spC;
        fn_800D2EF8(&sp18, temp_r3 + 0x40);
        sp20 = sp8;
        sp24 = spC;
        fn_800D32DC(&sp20, 1, sp8, ((s32)0));
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        temp_r3_2 = M2C_FIELD(temp_r3, u32 *, 0x34);
        M2C_FIELD(temp_r3, u32 *, 0x34) = (u32) (temp_r3_2 + 1);
        phi_r3 = temp_r3_2;
    }
    M2C_FIELD(arg0, u32 *, 0) = temp_r3;
    if (temp_r3 != 0) {
        M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(temp_r3, s32 *, 0);
    }
    return phi_r3;
}
