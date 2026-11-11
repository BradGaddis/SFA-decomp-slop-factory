#include "types.h"

u32 fn_800818BC(u8 *param_1, s32 param_2) {
    s32 v;
    s32 i;
    s8 start;

    if (param_2 == 0) {
        return 0;
    }
    start = *(s8 *)(param_1 + 0x213);
    v = start;
    for (i = 0; i < 0x10; i++) {
        v += param_2;
        if (v < 0) {
            v = 0x10;
        } else if (v >= 0x11) {
            v = 0;
        }
        if (*(s16 *)((u8 *)param_1 + 0x21A + *(s8 *)(param_1 + v + 0x202) * 2) != 0) {
            goto err;
        }
    }
    if (i < 0x10) {
        s32 off;
        *(u8 *)(param_1 + 0x213) = v;
        off = v + 0x202;
        *(u8 *)(param_1 + 0x201) = *(u8 *)(param_1 + off);
        return 0;
    }
err:
    {
        s32 off2;
        off2 = start + 0x202;
        *(u8 *)(param_1 + 0x201) = *(u8 *)(param_1 + off2);
    }
    return 0xFFFFFFFF;
}
