#include "types.h"
extern u32 fn_80116F78();
extern u32 fn_80116FBC();
extern u32 fn_80116490();
extern u32 fn_80117084();

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_8038A5CC;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;

u32 fn_8011622C(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u32 __attribute__((aligned(16))) temp_ret;
    f32 __attribute__((aligned(16))) temp_f4;
    f32 __attribute__((aligned(16))) temp_f5;
    u32 __attribute__((aligned(16))) temp_r3;
    f32 __attribute__((aligned(16))) temp_f3;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C), -1U, 0x1C0U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 3U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0xC100;
        M2C_FIELD(temp_r3, s32 (**)(void *, void *, s32), 0xC4) = (int (*)(void *, void *, int))(fn_80117084);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 2);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_80116490;
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_80116FBC);
        temp_f5 = M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_80116F78);
        temp_f4 = M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, s8 *, 0xF4) = 0x90;
        temp_f3 = M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0xE0) = 0xA;
        M2C_FIELD(temp_r3, s16 *, 0xDE) = 0xA;
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) (lbl_8038A5CC * ((f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x1BA) / (f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x1B8)));
        M2C_FIELD(temp_r3, f32 *, 0x80) = temp_f5;
        M2C_FIELD(temp_r3, f32 *, 0x84) = temp_f4;
        M2C_FIELD(temp_r3, f32 *, 0x88) = temp_f3;
        M2C_FIELD(temp_r3, f32 *, 0x1B0) = temp_f5;
        M2C_FIELD(temp_r3, f32 *, 0x1B4) = temp_f4;
        M2C_FIELD(temp_r3, f32 *, 0x1B8) = temp_f3;
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 5;
        M2C_FIELD(temp_r3, s16 *, 0x130) = -1;
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) M2C_FIELD(arg2, f32 *, 8);
        fn_80123F20(temp_r3 + 0x90, temp_r3 + 0x120);
        M2C_FIELD(temp_r3, u8 *, 0x12C) = (u8) M2C_FIELD(arg0, u8 *, 0xE6);
        M2C_FIELD(temp_r3, u8 *, 0x12D) = 0xBU;
        M2C_FIELD(temp_r3, u8 *, 0xF5) = (u8) M2C_FIELD(arg0, u8 *, 0xE6);
        M2C_FIELD(temp_r3, u32 *, 0x108) = arg0;
        if (arg0 != 0) {
            M2C_FIELD(temp_r3, s32 *, 0x10C) = (s32) M2C_FIELD(arg0, s32 *, 0);
        }
        fn_80043144((s32) M2C_FIELD(arg0, u8 *, 0xE6), (void *) temp_r3);
        M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(temp_r3, u8 *, 0x12C) * 0x48)), s8 *, 0x12) = 1;
        fn_800D12C0((s32) temp_r3, 0xB, temp_r3 + 0x40, 0, 1);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) ((f32) *((u8 *)&lbl_802A3050 + ((s8) M2C_FIELD(temp_r3, u8 *, 0x12D) * 0x28)) / lbl_8038A5CC);
        M2C_FIELD(temp_r3, u32 *, 0x104) = fn_800911D4(0xB9U, temp_r3 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A5D4, lbl_8038A5D8);
        return __attribute__((aligned(16))) temp_r3;
    }
    return 0U;
}
