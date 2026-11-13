#include "types.h"


extern "C" {
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s16 lbl_80385D80;

void fn_80067D2C(s32 arg0, s32 * __restrict arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 *self = arg1;
    s16 temp_r31;
    s32 temp_r10;
    s32 temp_r9;
    u32 temp_r11;
    void *temp_r12;

    if (((s16) lbl_80385D80 < 0x200) && (arg0 >= 0) && (arg0 < 0x2D0)) {
        temp_r11 = *((u8 *)&lbl_802B2CD0 + 0x260 + (arg0 * 4));
        if (temp_r11 != 0U) {
            temp_r10 = *self;
            if ((u32) (temp_r10 + 0x10000) != -1U) {
                temp_r31 = *((u8 *)&lbl_802B2CD0 + 0x55A0 + (lbl_80385D80 * 2));
                temp_r9 = temp_r31 * 0x24;
                lbl_80385D80 += 1;
                temp_r12 = (u8 *)&lbl_802B2CD0 + 0xDA0 + temp_r9;
                M2C_FIELD(temp_r12, s32 *, 4) = arg2;
                M2C_FIELD(temp_r12, s32 *, 8) = arg3;
                M2C_FIELD(temp_r12, s32 *, 0x14) = 0;
                M2C_FIELD(temp_r12, s16 *, 0x18) = (s16) arg0;
                M2C_FIELD(temp_r12, s16 *, 0x20) = (s16) (M2C_FIELD(temp_r12, s16 *, 0x20) + 1);
                M2C_FIELD(temp_r12, u32 *, 0) = temp_r11;
                M2C_FIELD(temp_r12, s32 *, 0xC) = (int)(self);
                M2C_FIELD(temp_r12, s32 *, 0x10) = temp_r10;
                M2C_FIELD(temp_r12, s16 *, 0x1A) = (s16) arg4;
                M2C_FIELD(temp_r12, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r12, s16 *, 0x1A);
                M2C_FIELD(temp_r12, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r12, s16 *, 0x1A);
            }
        }
    }
}
}
