#include "types.h"
extern u32 fn_8008A1DC();
extern u32 fn_8008A27C();
extern u32 fn_8008A6C4();
extern u32 fn_8008A384();

M2C_UNK fn_80011CCC(s32, s32);                      /* extern */
extern void fn_8008A6F0();
__declspec(section ".data") extern M2C_UNK lbl_8022C9B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80388478;
extern const f32 lbl_8038847C;
extern const M2C_UNK lbl_803884A8;
extern const f32 lbl_803884B0;

u32 fn_8008A798(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, s32 arg_sp8, s32 arg_spC) {
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    u32 temp_r3;
    u32 temp_ret;
    void *__restrict temp_r30;

    if ((arg1 < 0) || ((s32) arg1 >= 0x1F)) {
        return 0U;
    }
    temp_r30 = (u8 *)&lbl_8022C9B0 + (arg1 * 0x10);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x150U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x150;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = (int *)(&lbl_803884A8);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_8008A384;
        fn_8002010C(temp_r3, 2U, M2C_BITWISE(f32, temp_ret), ((s32)0));
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_8008A6C4);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_8008A6F0);
        M2C_FIELD(temp_r3, s8 *, 4) = 0xD;
        M2C_FIELD(temp_r3, s8 *, 0xEA) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xEB) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xEC) = 0;
        M2C_FIELD(temp_r3, s16 *, 0xE0) = (s16) arg1;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
            M2C_FIELD(temp_r3, s16 *, 0xE6) = (s16) M2C_FIELD(temp_r30, s16 *, 2);
            M2C_FIELD(temp_r3, s16 *, 0xE8) = (s16) M2C_FIELD(temp_r30, s16 *, 4);
        } else {
            M2C_FIELD(temp_r3, s16 *, 0xE6) = (s16) (lbl_803884B0 * (f32) M2C_FIELD(temp_r30, s16 *, 2));
            M2C_FIELD(temp_r3, s16 *, 0xE8) = (s16) (lbl_803884B0 * (f32) M2C_FIELD(temp_r30, s16 *, 4));
        }
        M2C_FIELD(temp_r3, s16 *, 0xE2) = (s16) arg_sp8;
        M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) arg_spC;
        M2C_FIELD(temp_r3, s16 *, 0xF6) = (s16) M2C_FIELD(temp_r30, s16 *, 6);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float))(fn_8008A27C);
        fn_800139B8(temp_r3 + 0xF8, arg3, arg4, arg2);
        fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0xF8);
        M2C_FIELD(temp_r3, s16 *, 0xEE) = (s16) arg5;
        sp8 = lbl_80388478;
        spC = lbl_80388478;
        sp10 = lbl_80388478;
        sp14 = lbl_8038847C;
        fn_80160E14(arg5, -1U, (u32) &sp8);
        M2C_FIELD(temp_r3, f32 *, 0x130) = sp8;
        M2C_FIELD(temp_r3, f32 *, 0x134) = spC;
        M2C_FIELD(temp_r3, f32 *, 0x138) = sp10;
        M2C_FIELD(temp_r3, f32 *, 0x148) = sp14;
        M2C_FIELD(temp_r3, f32 *, 0x14C) = farg0;
        M2C_FIELD(temp_r3, s16 *, 0xF0) = (s16) arg6;
        M2C_FIELD(temp_r3, s16 *, 0xF2) = -1;
        M2C_FIELD(temp_r3, s16 *, 0xF4) = -1;
        if ((s32) arg6 != 0) {
            if (M2C_FIELD(temp_r30, s16 *, 6) & 1) {
                M2C_FIELD(temp_r3, s16 *, 0xF2) = fn_80067D2C(arg6, temp_r3, temp_r3 + 0xF8, 0U, 0x19FFU);
            } else {
                M2C_FIELD(temp_r3, s16 *, 0xF2) = fn_80067D2C(arg6, temp_r3, temp_r3 + 0xF8, 0U, 0x29FFU);
            }
        }
        if ((s16) M2C_FIELD(temp_r3, s16 *, 0xE0) == 5) {
            M2C_FIELD(temp_r3, s16 *, 0xF4) = fn_80067D2C(0x29CU, temp_r3, temp_r3 + 0xF8, 0U, 0x200EU);
        }
        M2C_FIELD(temp_r3, u32 (**)(u32, u32), 0xC4) = fn_8008A1DC;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x800);
    }
    return temp_r3;
}
