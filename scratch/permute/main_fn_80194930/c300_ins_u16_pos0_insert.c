#include "types.h"

extern void DVDClose(u32);
extern void fn_80197020(u32, u32);
extern u8 lbl_803358E8[];

s32 fn_80194930(s32 arg0) {
    u16 s0;
    s32 temp_r0;
    s32 temp_r5;
    void *temp_r31;
    void *temp_r4;

    if ((arg0 < 0) || (arg0 >= 0x10)) {
        return -1;
    }
    temp_r5 = arg0 * 0x5C;
    temp_r31 = lbl_803358E8 + temp_r5;
    if ((s32) M2C_FIELD(temp_r31, s32 *, 0x3C) == -1) {
        return -1;
    }
    temp_r4 = lbl_803358E8 + temp_r5;
    temp_r0 = M2C_FIELD(temp_r4, s32 *, 0x58);
    if (temp_r0 != 4) {
        if (temp_r0 < 4) {
            if (temp_r0 < 2) {
                if (temp_r0 < 0) {

                } else {
                    goto block_10;
                }
            } else {
                fn_80197020((u32) arg0, (u32) temp_r4);
            }
        }
    } else {
block_10:
        DVDClose((u32) (lbl_803358E8 + temp_r5));
    }
    M2C_FIELD(temp_r31, s32 *, 0x3C) = -1;
    return 0;
}
