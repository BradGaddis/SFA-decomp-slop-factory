#include "types.h"

extern u8 lbl_802C07B0[];
extern u32 lbl_80385F2C;

u32 fn_80090D98(s32 arg0)
{
    s32 i;
    u8 *p;

    p = lbl_802C07B0;
    for (i = 0; i != 0x80; i++) {
        if (arg0 == *(s32 *)(p + 0x68)) goto found;
        p += 0x74;
    }
    i = -1;
found:
    if (lbl_80385F2C != 0 && i >= 0 && i < 0x80) {
        return (u32)(*(s16 *)(lbl_802C07B0 + i * 0x74 + 0x24) != 0);
    }
    return 0;
}
