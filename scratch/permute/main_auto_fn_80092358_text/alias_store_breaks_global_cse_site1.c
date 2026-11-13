#include "types.h"
extern u32 fn_80090470();

extern void fn_8009040C();
extern void fn_800909BC();
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802C07B0;
extern s32 lbl_80385F20;
extern f32 lbl_80385F24;
extern f32 lbl_80385F28;
extern u32 lbl_80385F2C;
extern s32 lbl_80385F30;
extern s32 lbl_80385F34;
extern f32 lbl_803885C8;
extern const f32 lbl_803885E8;
extern const M2C_UNK lbl_8038861C;

u32 fn_80092358(u32 arg0) {
    M2C_UNK *var_r6;
    s32 var_ctr;
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x40;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = (int *)(&lbl_8038861C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *)(&fn_800909BC);
        var_r6 = &lbl_802C07B0;
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float))(fn_80090470);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_8009040C);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s16 *, 0x38) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x3C) = (f32) lbl_803885C8;
        var_ctr = 4;
        do {
            M2C_FIELD(var_r6, s16 *, 0x24) = 0;
            M2C_FIELD(var_r6, s16 *, 0x98) = 0;
            M2C_FIELD(var_r6, s16 *, 0x10C) = 0;
            M2C_FIELD(var_r6, s16 *, 0x180) = 0;
            M2C_FIELD(var_r6, s16 *, 0x1F4) = 0;
            M2C_FIELD(var_r6, s16 *, 0x268) = 0;
            M2C_FIELD(var_r6, s16 *, 0x2DC) = 0;
            M2C_FIELD(var_r6, s16 *, 0x350) = 0;
            M2C_FIELD(var_r6, s16 *, 0x3C4) = 0;
            M2C_FIELD(var_r6, s16 *, 0x438) = 0;
            M2C_FIELD(var_r6, s16 *, 0x4AC) = 0;
            M2C_FIELD(var_r6, s16 *, 0x520) = 0;
            M2C_FIELD(var_r6, s16 *, 0x594) = 0;
            M2C_FIELD(var_r6, s16 *, 0x608) = 0;
            M2C_FIELD(var_r6, s16 *, 0x67C) = 0;
            M2C_FIELD(var_r6, s16 *, 0x6F0) = 0;
            M2C_FIELD(var_r6, s16 *, 0x764) = 0;
            M2C_FIELD(var_r6, s16 *, 0x7D8) = 0;
            M2C_FIELD(var_r6, s16 *, 0x84C) = 0;
            M2C_FIELD(var_r6, s16 *, 0x8C0) = 0;
            M2C_FIELD(var_r6, s16 *, 0x934) = 0;
            M2C_FIELD(var_r6, s16 *, 0x9A8) = 0;
            M2C_FIELD(var_r6, s16 *, 0xA1C) = 0;
            M2C_FIELD(var_r6, s16 *, 0xA90) = 0;
            M2C_FIELD(var_r6, s16 *, 0xB04) = 0;
            M2C_FIELD(var_r6, s16 *, 0xB78) = 0;
            M2C_FIELD(var_r6, s16 *, 0xBEC) = 0;
            M2C_FIELD(var_r6, s16 *, 0xC60) = 0;
            M2C_FIELD(var_r6, s16 *, 0xCD4) = 0;
            M2C_FIELD(var_r6, s16 *, 0xD48) = 0;
            M2C_FIELD(var_r6, s16 *, 0xDBC) = 0;
            M2C_FIELD(var_r6, s16 *, 0xE30) = 0;
            var_r6 += 0xE80;
            var_ctr -= 1;
        } while (var_ctr != 0);
        lbl_80385F20 = 0;
        lbl_80385F30 = 0;
    }
    lbl_80385F2C = temp_r3;
    *((s32 *) &lbl_80385F24) = lbl_803885C8;
    lbl_80385F28 = lbl_803885E8;
    lbl_80385F34 = 0;
    return temp_r3;
}
