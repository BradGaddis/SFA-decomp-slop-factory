#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217AB4;

void fn_801A46A0(u32 arg0) {
    u16 s0;
    M2C_UNK sp8;
    s32 temp_r0;
    s32 temp_r4;
    u32 temp_r28;
    u8 temp_r0_2;
    void **temp_r30;
    void *temp_r31;
    void *temp_r4_2;
    void *temp_r6;
    void *temp_r6_2;

    u8 *spC;
    temp_r31 = M2C_FIELD(arg0, void **, 4);
    temp_r30 = M2C_FIELD(arg0, void ***, 0x14);
    fn_801980A8(temp_r31);
    temp_r0 = ((s32)0);
    temp_r28 = fn_80198074((s32) temp_r31);
    fn_80198050(temp_r31);
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 2);
    if ((s8) temp_r0_2 == 2) {
        goto block_2;
    }
    if ((s8) temp_r0_2 != 3) {
        goto block_4;
    }
block_2:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x6C) != 0) {
        goto block_4;
    }
    fn_801981D8(M2C_FIELD(arg0, void **, 4), -1);
    return;
block_4:
    M2C_FIELD(*temp_r30, M2C_UNK (**)(void **, M2C_UNK, s32, M2C_UNK *), 0x18)(temp_r30, 1, M2C_FIELD(arg0, s32 *, 0x50), &sp8);
    if ((int) (u32) spC >= (s32) M2C_FIELD(arg0, s32 *, 0x50)) {
        goto block_6;
    }
    fn_8019EA08((u32) &lbl_80217AB4);
block_6:
    temp_r6 = *temp_r30;
    M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x20)(temp_r30, 0, &sp8, temp_r6);
    fn_801981D0(temp_r31, 0);
    temp_r4 = ((s32)0) - temp_r0;
    M2C_FIELD(arg0, s32 *, 0x90) = temp_r4;
    fn_801981D8(temp_r31, temp_r4);
    fn_801981C8(temp_r31, (s32) temp_r28);
    fn_801981F4(temp_r31, temp_r0);
    if ((s32) M2C_FIELD(arg0, u8 *, 2) != 2) {
        goto block_8;
    }
    temp_r4_2 = *temp_r30;
    M2C_FIELD(temp_r4_2, M2C_UNK (**)(void **, void *), 0x14)(temp_r30, temp_r4_2);
    M2C_FIELD(*temp_r30, M2C_UNK (**)(void **, M2C_UNK, s32, M2C_UNK *), 0x18)(temp_r30, 1, (s32) temp_r28, &sp8);
    temp_r6_2 = *temp_r30;
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x20)(temp_r30, 0, &sp8, temp_r6_2);
block_8:
    fn_80197F0C(temp_r31);
    M2C_FIELD(arg0, s32 *, 0x4C) = (s32) (M2C_FIELD(arg0, s32 *, 0x4C) + 1);
    return;
}
