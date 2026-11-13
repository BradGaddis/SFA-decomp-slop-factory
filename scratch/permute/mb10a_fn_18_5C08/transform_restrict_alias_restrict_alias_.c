#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_18_data_460;
__declspec(section ".data") extern f32 lbl_18_rodata_108;
__declspec(section ".data") extern f32 lbl_18_rodata_168;
__declspec(section ".data") extern f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_90;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

void fn_18_5C08(u8 * __restrict arg0) {
    u8 *self = arg0;
    f32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    void *temp_r3;
    void *temp_r7;

    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_5;
    }
    if (temp_r0 >= 1) {
        goto block_8;
    }
    if ((temp_r0 >= 0) != 0) {
        goto block_4;
    }
    return;
block_4:
    fn_800159AC(self + 0xD0, M2C_FIELD(self, u8 **, 0xC0) + 0x40);
    temp_r7 = M2C_FIELD(self, void **, 0xC0);
    temp_r3 = M2C_FIELD(temp_r7, void **, 0x104);
    spC = 0;
    sp8 = (s32) (lbl_18_rodata_90 * ((lbl_18_rodata_108 * (M2C_FIELD(self, f32 *, 0x150) * M2C_FIELD(&lbl_18_data_460, f32 *, 0))) + (M2C_FIELD(temp_r3, f32 *, 0x100) + M2C_FIELD(temp_r7, f32 *, 0x10C))));
    sp10 = fn_8003C92C((s32) temp_r3, (s32) &lbl_18_data_460);
    fn_8003C754(self + 0x15C, &sp8);
    M2C_FIELD(self, f32 *, 0x160) = fn_8003C92C((s32) &lbl_18_data_460, ((s32)0));
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    return;
block_5:
    if (!(M2C_FIELD(self, f32 *, 0x84) > lbl_18_rodata_74)) {
        goto block_7;
    }
    M2C_FIELD(self, f32 *, 0x160) = (f32) -((lbl_18_rodata_168 * lbl_80385B08) - M2C_FIELD(self, f32 *, 0x160));
    M2C_FIELD(self, f32 *, 0x168) = (f32) ((M2C_FIELD(self, f32 *, 0x15C) * lbl_80385B08) + M2C_FIELD(self, f32 *, 0x168));
    M2C_FIELD(self, f32 *, 0x16C) = (f32) ((M2C_FIELD(self, f32 *, 0x160) * lbl_80385B08) + M2C_FIELD(self, f32 *, 0x16C));
    M2C_FIELD(self, f32 *, 0x170) = (f32) ((M2C_FIELD(self, f32 *, 0x164) * lbl_80385B08) + M2C_FIELD(self, f32 *, 0x170));
    M2C_FIELD(self, s32 *, 0x90) = (s32) (M2C_FIELD(self, s32 *, 0x90) + ((s32) (M2C_FIELD(&lbl_18_data_460, s16 *, 0x14) * lbl_80385AFC) >> 8));
    return;
block_7:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
block_8:
    return;
}
