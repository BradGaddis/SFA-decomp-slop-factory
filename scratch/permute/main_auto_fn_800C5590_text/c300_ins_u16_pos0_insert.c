#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802995E0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const M2C_UNK lbl_803891B8;
extern f32 lbl_803891C0;

    extern M2C_UNK fn_800C5750;
    extern M2C_UNK fn_800C57A8;
    extern M2C_UNK fn_800C58A0;
u32 fn_800C5590(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u16 s0;
    u32 temp_r3;

    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 2) != 0) {
        goto block_2;
    }
    return 0U;
block_2:
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    if (temp_r3 == 0) {
        goto block_4;
    }
    M2C_FIELD(temp_r3, u32 (**)(u32, f32), 0x20) = (unsigned int (*)(unsigned int, float)) (fn_800C58A0);
    M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_800C57A8);
    M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_800C5750);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    fn_8001CCE0(temp_r3 + 0x40);
    M2C_FIELD(temp_r3, s32 *, 0x38) = (s32) ((s32)0);
    M2C_FIELD(temp_r3, u32 *, 0x44) = arg1;
    fn_801FA8E4(temp_r3 + 0x60, (u32) &lbl_803891B8, ((s32)0), ((s32)0));
    fn_80011760();
    M2C_FIELD(temp_r3, s8 *, 0x4B) = (s8) arg2;
    M2C_FIELD(temp_r3, f32 *, 0x5C) = (f32) lbl_803891C0;
    M2C_FIELD(temp_r3, s16 *, 0x4C) = (s16) arg3;
    M2C_FIELD(temp_r3, s16 *, 0x4E) = (s16) arg4;
    M2C_FIELD(temp_r3, s16 *, 0x50) = (s16) arg5;
    M2C_FIELD(temp_r3, s32 *, 0x34) = 0;
block_4:
    return temp_r3;
}
