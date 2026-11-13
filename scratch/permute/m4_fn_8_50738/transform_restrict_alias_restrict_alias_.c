#include "types.h"

extern M2C_UNK fn_8_35D8();     /* extern */
extern void fn_8_508C4();
__declspec(section ".data") extern M2C_UNK lbl_8_data_2638;
__declspec(section ".data") extern M2C_UNK lbl_8_data_9A0;
__declspec(section ".data") extern f32 lbl_8_rodata_F18;

void fn_8_50738(u8 const * __restrict arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 const *self = arg0;
    M2C_FIELD(self, M2C_UNK **, 8) = &lbl_8_data_9A0;
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, M2C_UNK **, 8) = (M2C_UNK *) ((u8 *)&lbl_8_data_2638 + 0x324);
    M2C_FIELD(self, s32 *, 0xC) = arg1;
    M2C_FIELD(self, s32 *, 0x10) = arg2;
    M2C_FIELD(self, s32 *, 0x14) = arg3;
    fn_8_35D8(self + 0x20, arg4, arg5, &lbl_8_data_2638);
    M2C_FIELD(self, s32 *, 0x40) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0);
    M2C_FIELD(self, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 4);
    M2C_FIELD(self, s32 *, 0x48) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 8);
    M2C_FIELD(self, s32 *, 0x4C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0xC);
    M2C_FIELD(self, s32 *, 0x50) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x10);
    M2C_FIELD(self, s32 *, 0x54) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x14);
    M2C_FIELD(self, s32 *, 0x58) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0);
    M2C_FIELD(self, s32 *, 0x5C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 4);
    M2C_FIELD(self, s32 *, 0x60) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 8);
    M2C_FIELD(self, s32 *, 0x64) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0xC);
    M2C_FIELD(self, s32 *, 0x68) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x10);
    M2C_FIELD(self, s32 *, 0x6C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x14);
    M2C_FIELD(self, s32 *, 0x70) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x18);
    M2C_FIELD(self, s32 *, 0x74) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1C);
    M2C_FIELD(self, s32 *, 0x78) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x20);
    M2C_FIELD(self, s32 *, 0x7C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x24);
    M2C_FIELD(self, s32 *, 0x80) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x28);
    M2C_FIELD(self, s32 *, 0x84) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x2C);
    M2C_FIELD(self, s32 *, 0x88) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x30);
    M2C_FIELD(self, s32 *, 0x8C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x34);
    M2C_FIELD(self, f32 *, 0x90) = (f32) lbl_8_rodata_F18;
    M2C_FIELD(self, s32 *, 0x94) = arg6;
    M2C_FIELD(self, s8 *, 0x98) = 0;
    M2C_FIELD(self, s8 *, 0x99) = 1;
    M2C_FIELD(self, s8 *, 0x9A) = 0;
    M2C_FIELD(self, s8 *, 0x9B) = 1;
    M2C_FIELD(self, s32 *, 0x9C) = -1;
    M2C_FIELD(self, s32 *, 0xA0) = -1;
    M2C_FIELD(self, s32 *, 0xA4) = -1;
    M2C_FIELD(self, s32 *, 0xA8) = 0;
    M2C_FIELD(self, s32 *, 0xB0) = 0;
    fn_801EF254((u32) (self + 0xFC), (u32) &fn_8_508C4, 0U, 4U, 5U);
    M2C_FIELD(self, s32 *, 0x110) = 0;
}
