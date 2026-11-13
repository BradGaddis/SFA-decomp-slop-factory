#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029DFC0;

u32 fn_8001AB7C(u32 arg0) {
    M2C_UNK sp8;
    s32 temp_r6;
    s32 var_ctr;
    s32 var_r6;
    void *temp_r30;
    u8 *temp_r31;
    u8 *temp_r3;
    void *temp_r3_2;
    void *temp_r5;
    u8 *var_r7;

    u8 *sp40;
    temp_r31 = (unsigned char *) (*((u8 *)&lbl_8029DFC0 + 0x300 + (arg0 * 4)));
    temp_r30 = M2C_FIELD(temp_r31, void **, 0x38);
    fn_8001A598((s32) arg0, &sp8);
    if ((u32) sp40 == 3) {
        goto block_2;
    }
    return 0U;
block_2:
    M2C_FIELD(temp_r31, u32 *, 0x3C) = fn_8015FFD4(M2C_FIELD(temp_r30, s32 *, 0x20));
    fn_80133BFC((s32) temp_r30, (s32) M2C_FIELD(temp_r31, u32 *, 0x3C));
    temp_r5 = (u8 *)&lbl_8029DFC0 + 0x480;
    var_r7 = (u8 *)&lbl_8029DFC0 + 0x260;
    M2C_FIELD(&lbl_8029DFC0, s32 *, 0x480) = (s32) M2C_FIELD(temp_r31, s32 *, 0x78);
    var_r6 = 0;
    M2C_FIELD(temp_r5, s32 *, 4) = (s32) M2C_FIELD(temp_r31, s32 *, 0x7C);
    M2C_FIELD(temp_r5, s32 *, 8) = (s32) M2C_FIELD(temp_r31, s32 *, 0x80);
    M2C_FIELD(temp_r5, s32 *, 0xC) = (s32) M2C_FIELD(temp_r31, s32 *, 0x84);
    M2C_FIELD(temp_r5, s32 *, 0x10) = (s32) M2C_FIELD(temp_r31, s32 *, 0x88);
    M2C_FIELD(temp_r5, s32 *, 0x14) = (s32) M2C_FIELD(temp_r31, s32 *, 0x8C);
    M2C_FIELD(temp_r5, s32 *, 0x18) = (s32) M2C_FIELD(temp_r31, s32 *, 0x90);
    var_ctr = 0xA;
loop_3:
    if ((u32) M2C_FIELD(var_r7, u32 *, 4) != 0U) {
        goto block_5;
    }
    temp_r6 = var_r6 * 0x10;
    temp_r3 = (u8 *)&lbl_8029DFC0 + 0x260;
    *(temp_r3 + temp_r6) = (unsigned char) (temp_r31 + 0x55);
    temp_r3_2 = temp_r3 + temp_r6;
    M2C_FIELD(temp_r3_2, void **, 4) = temp_r30;
    M2C_FIELD(temp_r3_2, u32 *, 8) = (u32) M2C_FIELD(temp_r31, u32 *, 0x3C);
    M2C_FIELD(temp_r3_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_r31, s32 *, 0x48);
    goto block_6;
block_5:
    var_r7 += 0x10;
    var_r6 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_3;
    }
block_6:
    M2C_FIELD(temp_r30, M2C_UNK (**)(), 0x34)();
    M2C_FIELD(temp_r31, s8 *, 0x54) = -0xA;
    return 0U;
}
