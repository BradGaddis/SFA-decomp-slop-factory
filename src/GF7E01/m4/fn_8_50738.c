#include "types.h"

extern M2C_UNK fn_8_35D8();     /* extern */
extern void fn_8_508C4();
__declspec(section ".data") extern M2C_UNK lbl_8_data_2638;
__declspec(section ".data") extern M2C_UNK lbl_8_data_9A0;
__declspec(section ".data") extern f32 lbl_8_rodata_F18;

u8 *fn_8_50738(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 *self = arg0;
    s32 *src = (s32 *)&lbl_8_data_2638;
    s32 *dst = (s32 *)(self + 0x40);

    M2C_FIELD(self, M2C_UNK **, 8) = &lbl_8_data_9A0;
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, M2C_UNK **, 8) = (M2C_UNK *) ((u8 *)&lbl_8_data_2638 + 0x324);
    M2C_FIELD(self, s32 *, 0xC) = arg1;
    M2C_FIELD(self, s32 *, 0x10) = arg2;
    M2C_FIELD(self, s32 *, 0x14) = arg3;
    fn_8_35D8(self + 0x20, arg4, arg5);

    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[0];
    dst[7] = src[1];
    dst[8] = src[2];
    dst[9] = src[3];
    dst[10] = src[4];
    dst[11] = src[5];
    dst[12] = src[6];
    dst[13] = src[7];
    dst[14] = src[8];
    dst[15] = src[9];
    dst[16] = src[10];
    dst[17] = src[11];
    dst[18] = src[12];
    dst[19] = src[13];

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
    return self;
}
