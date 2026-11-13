#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8025FF90;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A7F0;
extern "C" const f32 lbl_8038A7F4;
extern "C" const f32 lbl_8038A804;
extern "C" f32 lbl_8038A810;
extern "C" f32 lbl_8038A814;
extern "C" const f32 lbl_8038A818;
extern "C" const f32 lbl_8038A820;

extern "C" u32 fn_801223CC(u32 arg0) {
    u16 s0;
    s32 temp_r0;
    s32 var_ctr;
    u32 *temp_r5;
    u32 var_r3;
    u32 var_r6;
    u32 var_r5;

    var_r3 = arg0;
    temp_r5 = M2C_FIELD(var_r3, u32 **, 0x10);
    if ((u32) M2C_FIELD(var_r3, u32 *, 0x128) != (u32) temp_r5) {
        goto block_2;
    }
    if ((u32) M2C_FIELD(var_r3, u32 *, 0x12C) == (u32) *temp_r5) {
        goto block_3;
    }
block_2:
    return fn_8003CFD0((u32) &lbl_802B2900, var_r3);
block_3:
    M2C_FIELD(var_r3, f32 *, 0x10C) = (f32) (M2C_FIELD(var_r3, f32 *, 0x10C) + lbl_80385B08);
    if (!(M2C_FIELD(var_r3, f32 *, 0x10C) < lbl_8038A7F0)) {
        goto block_11;
    }
    var_r5 = var_r3;
    var_r6 = var_r3;
    temp_r0 = (((u32) M2C_FIELD(var_r3, u32 *, 0x11C) >> 0x1FU) ^ 1) + 4;
    var_ctr = temp_r0;
    if (temp_r0 <= 0) {
        goto block_6;
    }
loop_5:
    M2C_FIELD(var_r5, f32 *, 0x38) = (f32) (M2C_FIELD(var_r5, f32 *, 0x38) + (M2C_FIELD(var_r5, f32 *, 0xB0) * lbl_80385B08));
    M2C_FIELD(var_r5, f32 *, 0x3C) = (f32) (M2C_FIELD(var_r5, f32 *, 0x3C) + (M2C_FIELD(var_r5, f32 *, 0xB4) * lbl_80385B08));
    M2C_FIELD(var_r5, f32 *, 0x40) = (f32) (M2C_FIELD(var_r5, f32 *, 0x40) + (M2C_FIELD(var_r5, f32 *, 0xB8) * lbl_80385B08));
    var_r5 += 0xC;
    M2C_FIELD(var_r6, s16 *, 0xEC) = (s16) ((lbl_8038A810 * lbl_80385B08) + (f32) M2C_FIELD(var_r6, s16 *, 0xEC));
    M2C_FIELD(var_r6, s16 *, 0xEE) = (s16) -((lbl_8038A814 * lbl_80385B08) - (f32) M2C_FIELD(var_r6, s16 *, 0xEE));
    M2C_FIELD(var_r6, s16 *, 0xF0) = (s16) ((lbl_8038A818 * lbl_80385B08) + (f32) M2C_FIELD(var_r6, s16 *, 0xF0));
    var_r6 += 6;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_5;
    }
block_6:
    M2C_FIELD(var_r3, f32 *, 0x110) = (f32) -((lbl_8038A820 * (M2C_FIELD(var_r3, f32 *, 0x10C) * lbl_8038A804)) - lbl_8038A7F4);
    if ((s32) M2C_FIELD(var_r3, u32 *, 0x11C) < 0) {
        goto block_12;
    }
    M2C_FIELD(var_r3, u8 *, 0x120) = (u8) (M2C_FIELD(var_r3, u8 *, 0x120) + 1);
    if ((s8) M2C_FIELD(var_r3, u8 *, 0x120) <= 2) {
        goto block_12;
    }
    M2C_FIELD(var_r3, u8 *, 0x121) = (u8) (M2C_FIELD(var_r3, u8 *, 0x121) + 1);
    if ((u32) (s8) M2C_FIELD(var_r3, u8 *, 0x121) < 4U) {
        goto block_10;
    }
    M2C_FIELD(var_r3, u8 *, 0x121) = 0U;
block_10:
    M2C_FIELD(var_r3, u32 *, 0x11C) = (u32) *((u8 *)&lbl_8025FF90 + ((s8) M2C_FIELD(var_r3, u8 *, 0x121) * 4));
    M2C_FIELD(var_r3, u8 *, 0x120) = 0U;
    return var_r3;
block_11:
    var_r3 = fn_8003CFD0((u32) &lbl_802B2900, var_r3);
block_12:
    return var_r3;
}
