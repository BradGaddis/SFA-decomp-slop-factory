extern unsigned int fn_80067D2C(...);
extern unsigned int fn_800134B4(...);
extern unsigned int fn_800139B8(...);
extern unsigned int fn_80097F84();
extern unsigned int fn_80097F80();
extern unsigned int fn_80098024();
extern unsigned int fn_8002010C(...);
extern unsigned int fn_80098028();
#include "types.h"


extern "C" {
extern u32 fn_8003D1D4(...);
M2C_UNK fn_80011CCC(s32, s32);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80234558;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80388780;
extern const M2C_UNK lbl_80388798;

u32 fn_800983A8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    M2C_UNK sp8;
    s32 temp_r26;
    s16 temp_r3_2;
    u32 temp_r3;
    u32 temp_ret;
    void *temp_r7;
    u32 b0;
    u8 *temp_r30;
    if ((arg1 < 0) || ((s32) arg1 >= 3)) {
        return 0U;
    }
    temp_r30 = (u8 *)&lbl_80234558 + (arg1 * 0x54);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    temp_r3 = temp_ret;
    if (temp_r3) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x170;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) =  (int *) (&lbl_80388798);
        M2C_FIELD(temp_r3, u32 *, 0x20) = (u32) fn_80098028;
        fn_8002010C(temp_r3, 2U, (*((f32 *) &(temp_ret))), 0);
        temp_r26 = arg2 & 1;
        M2C_FIELD(temp_r3, u32 *, 0x24) = (u32) fn_80098024;
        M2C_FIELD(temp_r3, u32 *, 0x28) = (u32) fn_80097F80;
        M2C_FIELD(temp_r3, s16 *, 0xE0) = (s16) arg1;
        M2C_FIELD(temp_r3, s16 *, 0xE4) = temp_r26;
        M2C_FIELD(temp_r3, s16 *, 0xE6) = 0;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u32 *, 0x2C) = (u32) fn_80097F84;
        fn_800139B8(temp_r3 + 0x138, (s32) arg4, (s32) arg5, (s32) arg3);
        temp_r7 = temp_r30 + (temp_r26 * 0xC);
        M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) M2C_FIELD(temp_r7, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) M2C_FIELD(temp_r7, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0xF4) = (f32) M2C_FIELD(temp_r7, f32 *, 0xC);
        M2C_FIELD(temp_r3, s16 *, 0xF8) = (s16) M2C_FIELD(temp_r7, f32 *, 0x1C);
        M2C_FIELD(temp_r3, s16 *, 0xFA) = (s16) M2C_FIELD(temp_r7, f32 *, 0x20);
        M2C_FIELD(temp_r3, s16 *, 0xFC) = (s16) M2C_FIELD(temp_r7, f32 *, 0x24);
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) (lbl_80388780 - (f32) temp_r26);
        fn_800139B8((s32) &sp8, temp_r3 + 0xF8, 4, temp_r3 + 0xEC);
        fn_800134B4(0, 0, 0, 0, 0, 0, 0, 0);
        fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0x108);
        M2C_FIELD(temp_r3, s16 *, 0xE2) = -1;
        temp_r3_2 = M2C_FIELD(temp_r30, s16 *, 2);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3, s16 *, 0xE2) = fn_80067D2C((u32) temp_r3_2, temp_r3, temp_r3 + 0x108, 0U, 0x11FFU);
        }
    }
    return temp_r3;
}
}
