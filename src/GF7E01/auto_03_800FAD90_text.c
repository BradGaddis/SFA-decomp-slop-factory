#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D7B98;
extern const f32 lbl_80385B08;
extern s32 lbl_80385B14;
extern const f32 lbl_80389BE4;
extern const f32 lbl_80389C00;
extern const f32 lbl_80389C18;

f32 fn_800FAD90(volatile f32 *arg0) {
    f32 temp_f0;
    f32 result;

    *arg0 = *arg0 + lbl_80389C18 * lbl_80385B08;
    if (*arg0 >= lbl_80389C18) {
        *arg0 = lbl_80389BE4;
    }
    temp_f0 = *arg0;
    if (temp_f0 > lbl_80389C00) {
        result = lbl_80389C00 - (temp_f0 - lbl_80389C00);
    } else {
        result = -(-temp_f0);
    }
    return result;
}

void fn_800FADE0(f32 *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_FIELD(arg0, volatile f32 *, 0) = farg0;
    M2C_FIELD(arg0, volatile f32 *, 4) = farg1;
    M2C_FIELD(arg0, volatile f32 *, 8) = farg2;
    M2C_FIELD(arg0, volatile f32 *, 0x10) = lbl_80389BE4;
    M2C_FIELD(arg0, volatile f32 *, 0x14) = lbl_80389BE4;
    M2C_FIELD(arg0, volatile f32 *, 0x18) = farg3;
    M2C_FIELD(arg0, volatile f32 *, 0x1C) = farg4;
    M2C_FIELD(arg0, volatile f32 *, 0x20) = lbl_80389C00;
    M2C_FIELD(arg0, volatile f32 *, 0x24) = lbl_80389C00;
    M2C_FIELD(arg0, volatile s32 *, 0x28) = 0;
    M2C_FIELD(arg0, volatile s32 *, 0x2C) = arg1;
    M2C_FIELD(arg0, volatile f32 *, 0x30) = lbl_80389C00;
    M2C_FIELD(arg0, volatile f32 *, 0x34) = lbl_80389C00;
    M2C_FIELD(arg0, volatile f32 *, 0x38) = lbl_80389C00;
    M2C_FIELD(arg0, volatile f32 *, 0x3C) = lbl_80389C00;
    M2C_FIELD(arg0, volatile s32 *, 0x40) = 0x01020014;
    M2C_FIELD(arg0, volatile s32 *, 0x44) = arg2;
}

void fn_800FAE3C(f32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18) {
    M2C_FIELD(arg0, volatile f32 *, 0) = farg0;
    M2C_FIELD(arg0, volatile f32 *, 4) = farg1;
    M2C_FIELD(arg0, volatile f32 *, 8) = farg2;
    M2C_FIELD(arg0, volatile f32 *, 0x10) = farg5;
    M2C_FIELD(arg0, volatile f32 *, 0x14) = farg6;
    M2C_FIELD(arg0, volatile f32 *, 0x18) = farg3;
    M2C_FIELD(arg0, volatile f32 *, 0x1C) = farg4;
    M2C_FIELD(arg0, volatile f32 *, 0x20) = farg7;
    M2C_FIELD(arg0, volatile f32 *, 0x24) = arg_sp8;
    M2C_FIELD(arg0, volatile s32 *, 0x28) = arg3;
    M2C_FIELD(arg0, volatile s32 *, 0x2C) = arg1;
    M2C_FIELD(arg0, volatile f32 *, 0x30) = arg_spC;
    M2C_FIELD(arg0, volatile f32 *, 0x34) = arg_sp10;
    M2C_FIELD(arg0, volatile f32 *, 0x38) = arg_sp14;
    M2C_FIELD(arg0, volatile f32 *, 0x3C) = arg_sp18;
    M2C_FIELD(arg0, volatile s32 *, 0x40) = 0x01020014;
    M2C_FIELD(arg0, volatile s32 *, 0x44) = arg2;
    M2C_FIELD(arg0, volatile f32 *, 0x10) = farg5;
    M2C_FIELD(arg0, volatile f32 *, 0x14) = farg6;
    M2C_FIELD(arg0, volatile f32 *, 0x20) = farg7;
    M2C_FIELD(arg0, volatile f32 *, 0x24) = arg_sp8;
    M2C_FIELD(arg0, volatile s32 *, 0x28) = 0;
    M2C_FIELD(arg0, volatile f32 *, 0x30) = arg_spC;
    M2C_FIELD(arg0, volatile f32 *, 0x34) = arg_sp10;
    M2C_FIELD(arg0, volatile f32 *, 0x38) = arg_sp14;
    M2C_FIELD(arg0, volatile f32 *, 0x3C) = arg_sp18;
    M2C_FIELD(arg0, volatile s32 *, 0x40) = 0;
    M2C_FIELD(arg0, volatile s32 *, 0x40) = M2C_FIELD(arg0, volatile s32 *, 0x40) | 0x20000;
}

void fn_800FAEE0(f32 *arg0, f32 *arg1) {
    s32 temp_r0 = lbl_80385B14 * 4;
    f32 *p270 = (f32 *)((u8 *)&lbl_802D7B98 + 0x270);
    f32 *p280 = (f32 *)((u8 *)&lbl_802D7B98 + 0x280);
    f32 *p290 = (f32 *)((u8 *)&lbl_802D7B98 + 0x290);
    f32 *p2A0 = (f32 *)((u8 *)&lbl_802D7B98 + 0x2A0);
    *arg0 = (*arg0 * *(f32 *)((u8 *)p270 + temp_r0)) + *(f32 *)((u8 *)p290 + temp_r0);
    *arg1 = (*arg1 * *(f32 *)((u8 *)p280 + temp_r0)) + *(f32 *)((u8 *)p2A0 + temp_r0);
}

void fn_800FAF2C(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 temp_r0 = lbl_80385B14 * 4;
    f32 *p270 = (f32 *)((u8 *)&lbl_802D7B98 + 0x270);
    f32 *p280 = (f32 *)((u8 *)&lbl_802D7B98 + 0x280);
    f32 *p290 = (f32 *)((u8 *)&lbl_802D7B98 + 0x290);
    f32 *p2A0 = (f32 *)((u8 *)&lbl_802D7B98 + 0x2A0);
    f32 *p260 = (f32 *)((u8 *)&lbl_802D7B98 + 0x260);
    *arg2 = *(f32 *)((u8 *)p270 + temp_r0);
    *arg3 = *(f32 *)((u8 *)p280 + temp_r0);
    *arg0 = (*arg0 * *arg2) + *(f32 *)((u8 *)p290 + temp_r0);
    *arg1 = (*arg1 * *arg3) + *(f32 *)((u8 *)p2A0 + temp_r0);
    *arg3 *= *(f32 *)((u8 *)p260 + temp_r0);
}