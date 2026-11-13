#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

u32 fn_800328A8(u32 arg0, u32 arg1, u32 arg2) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    s32 var_r0;
    s32 var_r0_2;
    void *temp_r30;
    void *temp_r4;
    void *temp_r6;
    u32 b0;
    void *temp_r4_2;

    temp_r4 = M2C_FIELD(arg0, void **, 0xF0);
    if (temp_r4 != NULL) {
        goto block_2;
    }
    var_r0 = -1;
    goto block_7;
block_2:
    if ((u32) (M2C_FIELD(temp_r4, s32 *, 0) + 0x10000) != 0xFFFF) {
        goto block_4;
    }
    var_r0 = -1;
    goto block_7;
block_4:
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0xF0) == arg0) {
        goto block_6;
    }
    var_r0 = -2;
    goto block_7;
block_6:
    var_r0 = 0;
block_7:
    if (var_r0 == 0) {
        goto block_9;
    }
    return -1U;
block_9:
    temp_r30 = M2C_FIELD(arg0, void **, 0xF0);
    if (((M2C_UNK (*)(void *, f32 *, s16 *, s32)) M2C_FIELD(temp_r30, M2C_UNK (**)(void *, f32 *, s16 *, s32), 0xF4)) == NULL) {
        goto block_25;
    }
    if ((arg2 == 0)) {
        goto block_12;
    }
    fn_80015884(&sp10, (void *) arg2, arg0 + 0x40);
    goto block_13;
block_12:
    sp10 = M2C_FIELD(arg0, f32 *, 0x70);
    sp14 = M2C_FIELD(arg0, f32 *, 0x74);
    sp18 = M2C_FIELD(arg0, f32 *, 0x78);
block_13:
    sp8 = 0;
    spA = 0;
    spC = 0;
    fn_80014A04(arg0 + 0x40, (s32) &sp8, 4, 0);
    M2C_FIELD(temp_r30, M2C_UNK (**)(void *, f32 *, s16 *, s32), 0xF4)(temp_r30, &sp10, &sp8, M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0);
    temp_r6 = M2C_FIELD(arg0, void **, 0xF0);
    if (temp_r6 == NULL) {
        goto block_24;
    }
    if (arg0 == 0) {
        goto block_24;
    }
    temp_r4_2 = M2C_FIELD(temp_r6, void **, 0xF0);
    if (temp_r4_2 != NULL) {
        goto block_17;
    }
    var_r0_2 = -1;
    goto block_22;
block_17:
    if ((u32) (M2C_FIELD(temp_r4_2, s32 *, 0) + 0x10000) != 0xFFFF) {
        goto block_19;
    }
    var_r0_2 = -1;
    goto block_22;
block_19:
    if ((u32) M2C_FIELD((u32) temp_r4_2, u32 *, 0xF0) == (u32) temp_r6) {
        goto block_21;
    }
    var_r0_2 = -2;
    goto block_22;
block_21:
    var_r0_2 = 0;
block_22:
    if (var_r0_2) {
        goto block_24;
    }
    M2C_FIELD(temp_r6, void **, 0xF0) = NULL;
    M2C_FIELD(arg0, void **, 0xF0) = NULL;
    M2C_FIELD(temp_r6, u8 *, 0xE7) = (M2C_FIELD & 0xFF)(arg0, u8 *, 0xE7);
    M2C_FIELD(temp_r6, u8 *, 0xE8) = (u8) M2C_FIELD(arg0, u8 *, 0xE8);
    M2C_FIELD(arg0, u8 *, 0xE7) = 0U;
    M2C_FIELD(temp_r6, s16 *, 0xDE) = (s16) M2C_FIELD(arg0, s16 *, 0xDE);
    M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) & 0xFFFF3FF0);
    M2C_FIELD(arg0, s8 *, 0xE6) = 6;
block_24:
    M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(temp_r6, u8 *, 0xE6) * 0x48)), s8 *, 0x13) = 0;
    return 0U;
block_25:
    return -1U;
}
