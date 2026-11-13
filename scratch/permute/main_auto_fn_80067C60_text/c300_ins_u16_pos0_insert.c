#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s16 lbl_80385D80;

u32 fn_80067C60(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u16 s0;
    s16 temp_r30;
    s32 temp_r10;
    void *temp_r9;
    u32 temp_r11;
    u32 b0;

    if (((s16) lbl_80385D80 < 0x200) && ((s32) arg0 >= 0) && ((s32) arg0 < 0x2D0)) {
        temp_r11 = *((u8 *)&lbl_802B2CD0 + 0x260 + (arg0 * 4));
        if (temp_r11 != 0U) {
            temp_r10 = M2C_FIELD(arg1, M2C_UNK *, 0);
            if ((u32) (temp_r10 + 0x10000) != -1U) {
                temp_r30 = *((u8 *)&lbl_802B2CD0 + 0x55A0 + (lbl_80385D80 * 2));
                lbl_80385D80 += 1;
                temp_r9 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r30 * 0x24);
                M2C_FIELD(temp_r9, u32 *, 4) = arg2;
                M2C_FIELD(temp_r9, u32 *, 8) = arg3;
                M2C_FIELD(temp_r9, u32 *, 0x14) = arg4;
                M2C_FIELD(temp_r9, s16 *, 0x18) = (s16) arg0;
                M2C_FIELD(temp_r9, s16 *, 0x20) = (s16) (M2C_FIELD(temp_r9, s16 *, 0x20) + 1);
                M2C_FIELD(temp_r9, u32 *, 0) = temp_r11;
                M2C_FIELD(temp_r9, u32 *, 0xC) = arg1;
                M2C_FIELD(temp_r9, s32 *, 0x10) = temp_r10;
                M2C_FIELD(temp_r9, s16 *, 0x1A) = (s16) arg5;
                M2C_FIELD(temp_r9, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r9, s16 *, 0x1A);
                M2C_FIELD(temp_r9, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r9, s16 *, 0x1A);
                return (u32) temp_r30;
            }
        }
    }
    return -1U;
}
