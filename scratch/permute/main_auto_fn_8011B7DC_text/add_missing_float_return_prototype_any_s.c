#include "types.h"
extern u32 fn_8011B9F0();
extern u32 fn_8011BDA0();
extern u32 fn_8011BA1C();

__declspec(section ".data") extern M2C_UNK lbl_80215B28;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const s32 lbl_8038A6D0;
extern const u16 lbl_8038A6D4;
extern const f32 lbl_8038A718;
extern const f32 lbl_8038A71C;

u32 fn_8011B7DC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1) {
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    u16 sp14;
    s32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 var_f0;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_ret;
    void *temp_r3_2;
    u32 temp_ret_2;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x120U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 1U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(temp_r3, u32 (**)(u32, f32), 0x20) = (unsigned int (*)(unsigned int, float))(fn_8011BA1C);
        temp_r3_2 = (void *)(temp_r3 + 0x40);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = fn_8011BDA0;
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_8011B9F0);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) ((M2C_FIELD(temp_r3, u8 *, 0xB0) & ~0x80) | (((arg3) << 7) & 0x80));
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x483;
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg2, s16 *, 0);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(arg2, s16 *, 4);
        M2C_FIELD(temp_r3, s8 *, 0xC1) = -1;
        M2C_FIELD(temp_r3, u32 *, 0xD8) = arg0;
        M2C_FIELD(temp_r3, s32 *, 0xDC) = (s32) M2C_FIELD(arg0, M2C_UNK *, 0);
        M2C_FIELD(temp_r3, s8 *, 0xC3) = (s8) arg3;
        M2C_FIELD(temp_r3, f32 *, 0xC4) = farg0;
        M2C_FIELD(temp_r3, f32 *, 0xD4) = farg1;
        if ((s32) arg3 != 0) {
            var_f0 = lbl_8038A718;
        } else {
            var_f0 = lbl_8038A71C;
        }
        M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) -var_f0;
        if ((s32) arg3 != 0) {
            M2C_FIELD(temp_r3_2, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3, f32 *, 0xD0);
        }
        sp8 = M2C_FIELD(temp_r3, s32 *, 0x90);
        spA = M2C_FIELD(temp_r3, s32 *, 0x94);
        spC = (s16) M2C_FIELD(temp_r3, s32 *, 0x98);
        fn_80014E84((u32) temp_r3_2, (u32) &sp8, (u32) M2C_FIELD(temp_r3, u8 *, 0xAC), temp_r3 + 0x80);
        /* add `extern f32 fn_80067D2C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_2 = fn_80067D2C(0x64U, temp_r3, 0U, (u32) temp_r3_2, 0x207DU);
        M2C_FIELD(temp_r3, u32 *, 0x34) = temp_ret_2;
        temp_r3_3 = M2C_FIELD(temp_r3, u32 *, 0x34);
        if ((s32) temp_r3_3 >= 0) {
            fn_80067A14(temp_r3_3, (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */));
        }
        M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) M2C_FIELD(arg1, f32 *, 4);
        if ((s32) arg3 < 7) {
            sp18 = M2C_FIELD(&lbl_80215B28, s32 *, 0);
            sp1C = M2C_FIELD(&lbl_80215B28, s32 *, 4);
            sp20 = M2C_FIELD(&lbl_80215B28, s32 *, 8);
            sp10 = lbl_8038A6D0;
            sp14 = lbl_8038A6D4;
            fn_8011B7DC(temp_r3, (u32) &sp18, (u32) &sp10, 1 + arg3, farg0, farg1);
        }
    }
    return temp_r3;
}
