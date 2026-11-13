#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803870B8;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870D8;

    extern M2C_UNK fn_800264B8;
u32 fn_80026670(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK sp8;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C), -1, 0x400);
    *((s32 *) &temp_r3) = temp_ret;
    if (temp_r3 == 0) {
        goto block_2;
    }
    temp_r3_2 = fn_8001F194((u32) (u16) arg2, (u32) (u64) temp_ret);
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800264B8);
    M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3, u32 *, 0xC0) = arg2;
    M2C_FIELD(temp_r3, s16 *, 0xD4) = (s16) arg3;
    M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_803870D8;
    M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_2, s16 *, 6);
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    fn_800D335C((u32) &sp8, temp_r3 + 0xD8, 0U, 0x2A2U, arg1, 0U, 0U, 1U, lbl_803870C8);
block_2:
    return fn_8009145C(0x85U, arg1, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
}
