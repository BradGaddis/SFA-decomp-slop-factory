#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D1C40;
__declspec(section ".data") extern M2C_UNK lbl_802D1CA0;

u32 fn_800A8534(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    s16 sp8;
    s32 temp_r4;
    u32 temp_r0;
    u32 temp_r5;
    u32 var_r28;
    u32 var_r29;
    u32 var_r3;

    var_r3 = arg0;
    if (var_r3 != 0) {
        goto block_2;
    }
    return 0U;
block_2:
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = (f32) M2C_FIELD(&lbl_802D1CA0, f32 *, 0x18);
    var_r29 = var_r3;
    var_r28 = 0;
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_802D1CA0, f32 *, 0x1C);
    goto loop_21;
block_3:
    if ((s32) temp_r0 == -1) {
        goto block_5;
    }
    goto block_6;
block_5:
    return var_r28;
block_6:
    sp8 = (s16) temp_r0;
    temp_r4 = temp_r0 & 0xE0000000;
    temp_r5 = ((u32) M2C_FIELD(var_r29, M2C_UNK *, 0) >> 0x10U) & 0x1FFF;
    if (temp_r4 == 0) {
        goto block_16;
    }
    if (temp_r4 >= 0) {
        goto block_12;
    }
    if (temp_r4 == 0xC0000000) {
        goto block_17;
    }
    if (temp_r4 >= 0xC0000000) {
        goto block_20;
    }
    var_r3 = 0x80000000;
    if (temp_r4 >= 0x80000001) {
        goto block_20;
    }
    goto block_19;
block_12:
    if (temp_r4 == 0x60000000) {
        goto block_18;
    }
    if (temp_r4 >= 0x60000000) {
        goto block_20;
    }
    if (temp_r4 == 0x20000000) {
        goto block_16;
    }
    goto block_20;
block_16:
    var_r3 = fn_801EFB1C((f32) var_r28 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
    var_r28 = var_r3;
    goto block_20;
block_17:
    fn_800A70F4((s32) var_r3, temp_r4);
    var_r3 = fn_800A7084(&sp8);
    var_r28 = (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26) + (var_r3 + var_r28);
    goto block_20;
block_18:
    var_r3 = fn_801EFB1C((f32) var_r28 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
    var_r28 = var_r3;
    goto block_20;
block_19:
    var_r3 = fn_801EFB1C((f32) var_r28 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
    var_r28 = var_r3;
block_20:
    var_r29 += 4;
loop_21:
    temp_r0 = M2C_FIELD(var_r29, M2C_UNK *, 0);
    if (temp_r0 != 0) {
        goto block_3;
    }
    return var_r28;
}
