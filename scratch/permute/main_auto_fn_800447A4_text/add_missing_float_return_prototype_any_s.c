#include "types.h"
extern u32 fn_800449EC();
extern u32 fn_80044A18();
extern u32 fn_80044A44();
extern u32 fn_80044AD0();
extern u32 fn_80044930();

M2C_UNK fn_8015D214(s32, s32, u32, void *);         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80227508;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803876A8;

u32 fn_800447A4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r4_2;
    u32 temp_r3;
    u32 temp_r6;
    u32 temp_ret;
    u8 *temp_r7;
    u8 temp_r4;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0xF0U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 2U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        if (M2C_FIELD(arg0, s16 *, 0xDC) >= 0) {
            M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD((arg0 + (arg1 * 2)), s16 *, 0x25A), temp_r3, 0U, temp_r3 + 0x40, M2C_FIELD(arg0, u16 *, 0x102) | 0x1800);
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2020);
        } else {
            M2C_FIELD(temp_r3, s16 *, 0xDC) = -1;
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x20);
        }
        M2C_FIELD(temp_r3, u32 (**)(u32), 0xC4) = fn_80044930;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) lbl_803876A8;
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) lbl_803876A8;
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) lbl_803876A8;
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, u32 *, 0xE0) = arg1;
        if (arg2 != 0) {
            M2C_FIELD(temp_r3, u32 *, 0xE4) = 2U;
        } else {
            M2C_FIELD(temp_r3, u32 *, 0xE4) = (u32) M2C_FIELD(temp_r3, u32 *, 0xE0);
        }
        temp_r7 = M2C_FIELD(temp_r3, void **, 0x10);
        temp_r6 = M2C_FIELD(temp_r3, u32 *, 0xE0);
        temp_r4 = M2C_FIELD(temp_r7, u8 *, 0x155);
        temp_r4_2 = temp_r6;
        fn_8015D214(M2C_FIELD((temp_r7 + (*((u8 *)&lbl_80227508 + ((temp_r4_2 + (((u32) (-(s32) temp_r4 | temp_r4) >> 0x1EU) & 2)) * 4)) * 4)), s32 *, 0x168), temp_r4_2, temp_r6, temp_r7);
        fn_8015D25C(temp_r3 + 0x40);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_80044AD0;
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_80044A44);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_80044A18);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_800449EC);
    }
    return temp_r3;
}
