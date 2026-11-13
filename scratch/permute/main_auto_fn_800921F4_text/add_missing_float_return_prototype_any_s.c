#include "types.h"
extern u32 fn_80090470();
extern u32 fn_80090A6C();
extern u32 saved_reg_lr;

M2C_UNK fn_8018AA20(u16, u32 (*)(u32, f32, f32, f32, f32)); /* extern */
extern void fn_8009040C();
__declspec(section ".data") extern M2C_UNK lbl_8020B4F8;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802C07B0;
extern s32 lbl_80385F20;
extern f32 lbl_80385F24;
extern f32 lbl_80385F28;
extern u32 lbl_80385F2C;
extern s32 lbl_80385F30;
extern volatile s32 lbl_80385F34;
extern const f32 lbl_803885C8;
extern const f32 lbl_803885E8;

u32 fn_800921F4(u32 arg0) {
    u8 *var_r4;
    u32 temp_r3;
    u16 temp_r3_2;
    s32 var_ctr;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x40;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B4F8;
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x24) = fn_80090A6C;
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float)) ((float *)((unsigned int (*)(unsigned int, float, float, float, float))(fn_80090470)));
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) ((float *)((int *)(&fn_8009040C)));
        temp_r3_2 = M2C_FIELD(temp_r3, u16 *, 6) | 1;
        M2C_FIELD(temp_r3, u16 *, 6) = temp_r3_2;
        M2C_FIELD(temp_r3, s16 *, 0x38) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x3C) = (f32) lbl_803885C8;
        fn_8018AA20(temp_r3_2, (unsigned int (*)(unsigned int, float, float, float, float)) fn_80090470);
        var_r4 = (u8 *)&lbl_802C07B0;
        for (var_ctr = 4; var_ctr; var_ctr--) {
            M2C_FIELD(var_r4, s16 *, 0x24) = 0;
            M2C_FIELD(var_r4, s16 *, 0x98) = 0;
            M2C_FIELD(var_r4, s16 *, 0x10C) = 0;
            M2C_FIELD(var_r4, s16 *, 0x180) = 0;
            M2C_FIELD(var_r4, s16 *, 0x1F4) = 0;
            M2C_FIELD(var_r4, s16 *, 0x268) = 0;
            M2C_FIELD(var_r4, s16 *, 0x2DC) = 0;
            M2C_FIELD(var_r4, s16 *, 0x350) = 0;
            M2C_FIELD(var_r4, s16 *, 0x3C4) = 0;
            M2C_FIELD(var_r4, s16 *, 0x438) = 0;
            M2C_FIELD(var_r4, s16 *, 0x4AC) = 0;
            M2C_FIELD(var_r4, s16 *, 0x520) = 0;
            M2C_FIELD(var_r4, s16 *, 0x594) = 0;
            M2C_FIELD(var_r4, s16 *, 0x608) = 0;
            M2C_FIELD(var_r4, s16 *, 0x67C) = 0;
            M2C_FIELD(var_r4, s16 *, 0x6F0) = 0;
            M2C_FIELD(var_r4, s16 *, 0x764) = 0;
            M2C_FIELD(var_r4, s16 *, 0x7D8) = 0;
            M2C_FIELD(var_r4, s16 *, 0x84C) = 0;
            M2C_FIELD(var_r4, s16 *, 0x8C0) = 0;
            M2C_FIELD(var_r4, s16 *, 0x934) = 0;
            M2C_FIELD(var_r4, s16 *, 0x9A8) = 0;
            M2C_FIELD(var_r4, s16 *, 0xA1C) = 0;
            M2C_FIELD(var_r4, s16 *, 0xA90) = 0;
            M2C_FIELD(var_r4, s16 *, 0xB04) = 0;
            M2C_FIELD(var_r4, s16 *, 0xB78) = 0;
            M2C_FIELD(var_r4, s16 *, 0xBEC) = 0;
            M2C_FIELD(var_r4, s16 *, 0xC60) = 0;
            M2C_FIELD(var_r4, s16 *, 0xCD4) = 0;
            M2C_FIELD(var_r4, s16 *, 0xD48) = 0;
            M2C_FIELD(var_r4, s16 *, 0xDBC) = 0;
            M2C_FIELD(var_r4, s16 *, 0xE30) = 0;
            var_r4 += 0xE80;
        }
        lbl_80385F20 = 0;
        lbl_80385F30 = 0;
    }
    lbl_80385F2C = temp_r3;
    lbl_80385F24 = lbl_803885C8;
    lbl_80385F28 = lbl_803885E8;
    lbl_80385F34 = 0;
    return temp_r3;
}
