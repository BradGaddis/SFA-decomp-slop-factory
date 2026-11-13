#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D7B98;
extern f32 lbl_80385B08;
extern s32 lbl_80385B14;
extern const f32 lbl_80389BE4;
extern const f32 lbl_80389C00;
extern const f32 lbl_80389C18;

f32 fn_800FAD90(f32 *arg0) {
    u16 s0;
    f32 temp_f0;

    *arg0 += lbl_80389C18 * lbl_80385B08;
    ((s32)0);
    if (*arg0 != lbl_80389C18) {
        goto block_2;
    }
    *arg0 = lbl_80389BE4;
block_2:
    temp_f0 = *arg0;
    if (!(temp_f0 > lbl_80389C00)) {
        goto block_4;
    }
    return lbl_80389C00 - (temp_f0 - lbl_80389C00);
block_4:
    return temp_f0;
}

u32 fn_800FADE0(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    *((u8 *)0) = farg0;
    M2C_FIELD(((u8 *)0), f32 *, 4) = farg1;
    M2C_FIELD(((u8 *)0), f32 *, 8) = farg2;
    M2C_FIELD(((u8 *)0), f32 *, 0x10) = (f32) lbl_80389BE4;
    M2C_FIELD(((u8 *)0), f32 *, 0x14) = (f32) lbl_80389BE4;
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = farg3;
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = farg4;
    M2C_FIELD(((u8 *)0), f32 *, 0x20) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), f32 *, 0x24) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), s32 *, 0x28) = 0;
    M2C_FIELD(((u8 *)0), s32 *, 0x2C) = (s32) ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x30) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), f32 *, 0x34) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), f32 *, 0x38) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), f32 *, 0x3C) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), s32 *, 0x40) = 0x01020014;
    M2C_FIELD(((u8 *)0), s32 *, 0x44) = (s32) ((s32)0);
    return M2C_F32_BITS(lbl_80389BE4);
}

u32 fn_800FAE3C(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18) {
    *((u8 *)0) = farg0;
    M2C_FIELD(((u8 *)0), f32 *, 4) = farg1;
    M2C_FIELD(((u8 *)0), f32 *, 8) = farg2;
    M2C_FIELD(((u8 *)0), f32 *, 0x10) = (f32) lbl_80389BE4;
    M2C_FIELD(((u8 *)0), f32 *, 0x14) = (f32) lbl_80389BE4;
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = farg3;
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = farg4;
    M2C_FIELD(((u8 *)0), f32 *, 0x20) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), f32 *, 0x24) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), s32 *, 0x28) = 0;
    M2C_FIELD(((u8 *)0), s32 *, 0x2C) = (s32) ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x30) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), f32 *, 0x34) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), f32 *, 0x38) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), f32 *, 0x3C) = (f32) lbl_80389C00;
    M2C_FIELD(((u8 *)0), s32 *, 0x40) = 0x01020014;
    M2C_FIELD(((u8 *)0), s32 *, 0x44) = (s32) ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x10) = farg5;
    M2C_FIELD(((u8 *)0), f32 *, 0x14) = farg6;
    M2C_FIELD(((u8 *)0), f32 *, 0x20) = farg7;
    M2C_FIELD(((u8 *)0), f32 *, 0x24) = arg_sp8;
    M2C_FIELD(((u8 *)0), s32 *, 0x28) = (s32) ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x30) = arg_spC;
    M2C_FIELD(((u8 *)0), f32 *, 0x34) = arg_sp10;
    M2C_FIELD(((u8 *)0), f32 *, 0x38) = arg_sp14;
    M2C_FIELD(((u8 *)0), f32 *, 0x3C) = arg_sp18;
    M2C_FIELD(((u8 *)0), s32 *, 0x40) = (s32) ((s32)0);
    M2C_FIELD(((u8 *)0), s32 *, 0x40) = (s32) (M2C_FIELD(((u8 *)0), s32 *, 0x40) | 0x20000);
    return M2C_F32_BITS(arg_sp18);
}

u32 fn_800FAEE0(f32 farg0) {
    f32 temp_f1;
    s32 temp_r0;

    temp_r0 = lbl_80385B14 * 4;
    *((u8 *)0) = (*((u8 *)0) * *((u8 *)&lbl_802D7B98 + 0x270 + temp_r0)) + *((u8 *)&lbl_802D7B98 + 0x290 + temp_r0);
    temp_f1 = *((u8 *)&lbl_802D7B98 + 0x280 + temp_r0);
    *((u8 *)0) = (*((u8 *)0) * temp_f1) + *((u8 *)&lbl_802D7B98 + 0x2A0 + temp_r0);
    return M2C_F32_BITS(temp_f1);
}

void fn_800FAF2C(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 temp_r0;

    temp_r0 = lbl_80385B14 * 4;
    *arg2 = *((u8 *)&lbl_802D7B98 + 0x270 + temp_r0);
    *arg3 = *((u8 *)&lbl_802D7B98 + 0x280 + temp_r0);
    *arg0 = (*arg0 * *arg2) + *((u8 *)&lbl_802D7B98 + 0x290 + temp_r0);
    *arg1 = (*arg1 * *arg3) + *((u8 *)&lbl_802D7B98 + 0x2A0 + temp_r0);
    *arg3 *= *((u8 *)&lbl_802D7B98 + 0x260 + temp_r0);
    return;
}
