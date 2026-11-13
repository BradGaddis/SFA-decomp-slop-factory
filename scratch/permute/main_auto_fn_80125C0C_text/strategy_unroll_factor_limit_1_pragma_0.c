#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A8B0;
extern const f32 lbl_8038A8B8;
extern f32 lbl_8038A8C8;

    extern M2C_UNK fn_8012610C;
    extern M2C_UNK fn_80125DB8;
    extern M2C_UNK fn_801239BC;
u32 fn_80125C0C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 s0;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    u32 temp_r3;
    u32 temp_ret;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x170);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_2;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x100;
    M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = (unsigned int (*)(void *, void *, void *)) (fn_801239BC);
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_80125DB8);
    M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_8012610C);
    M2C_FIELD(temp_r3, s16 *, 0x100) = 0x9000;
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
    fn_80123F20(temp_r3 + 0x90, (s32) arg2);
    M2C_FIELD(temp_r3, u8 *, 0xAC) = 2U;
    fn_80123974(temp_r3 + 0x120, temp_r3 + 0x90, (s32) M2C_FIELD(temp_r3, u8 *, 0xAC));
    sp8 = (s16) M2C_FIELD(temp_r3, s32 *, 0x90);
    spA = (s16) M2C_FIELD(temp_r3, s32 *, 0x94);
    spC = (s16) M2C_FIELD(temp_r3, s32 *, 0x98);
    fn_80014E84(temp_r3 + 0x40, (u32) &sp8, 2U, arg1);
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x16B8;
    fn_8001F4C0((void *) temp_r3, 1);
    temp_f2 = M2C_FIELD(arg2, f32 *, 0);
    M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
    temp_f4 = M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x110) = temp_f2;
    temp_f3 = M2C_FIELD(arg2, f32 *, 8);
    M2C_FIELD(temp_r3, f32 *, 0x114) = temp_f4;
    M2C_FIELD(temp_r3, f32 *, 0x118) = temp_f3;
    M2C_FIELD(temp_r3, f32 *, 0x150) = temp_f2;
    M2C_FIELD(temp_r3, f32 *, 0x154) = temp_f4;
    M2C_FIELD(temp_r3, f32 *, 0x158) = temp_f3;
    M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_8038A8C8;
    fn_800911D4(0x3FU, temp_r3 + 0x80, 0U, temp_r3, ((s32)0), ((s32)0), ((s32)0), lbl_8038A8B8, lbl_8038A8B0);
    fn_800D12C0((s32) temp_r3, (s32) arg3, temp_r3 + 0x40, 0, 1);
    goto block_3;
block_2:
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
block_3:
    return temp_r3;
}
