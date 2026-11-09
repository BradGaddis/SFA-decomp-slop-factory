#include "types.h"

extern const u32 lbl_803874E8;

u32 fn_8003D1D4(u32 arg0, u32 arg1, s32 arg2, s32 arg3)
{
    u8 *r7;
    u32 *r6;
    u32 r9;
    u32 r5;
    s32 *p;
    s32 i;
    s32 n;

    if (arg1 != 0 && *(u32 *)arg1 == 0xFFFFFFFFU) {
        return 0;
    }

    r9 = (u32)(s16)arg3;
    for (i = 0; i < 4; i++) {
        r7 = (u8 *)arg0 + i * 0x1C + 0xC;
        if (*(u32 *)((u8 *)arg0 + i * 0x1C + 0x18) < r9) {
            continue;
        }
        if (*(u32 *)(r7 + 0x10) <= *(u32 *)(r7 + 0x14)) {
            continue;
        }
        goto found;
    }
    r7 = 0;

found:
    if (r7 == 0) {
        return 0;
    }

    r6 = *(u32 **)(r7 + 4);
    *(u32 *)(r7 + 4) = *(u32 *)((u8 *)r6 + 0x18);

    if (arg1 == 0) {
        goto no_parent;
    }

    if (arg2 < 0) {
        arg2 = arg2 + 1;
        arg2 = arg2 + *(u16 *)(arg1 + 8);
        if (arg2 < 0) {
            arg2 = 0;
        }
    } else {
        if (arg2 > (s32)*(u16 *)(arg1 + 8)) {
            arg2 = *(u16 *)(arg1 + 8);
        }
    }
    r9 = arg1;
    while (arg2 != 0) {
        r9 = *(u32 *)(r9 + 0x18);
        arg2 += *(u16 *)(r9 + 8) - 1;
    }
    *(u32 *)((u8 *)r6 + 0x18) = *(u32 *)(r9 + 0x18);
    *(u32 *)(r9 + 0x18) = (u32)r6;
    r5 = *(u32 *)((u8 *)r6 + 0x18);
    if (r5 != 0) {
        *(u32 *)(r5 + 0x14) = (u32)r6;
    } else {
        *(u32 *)(arg0 + 4) = (u32)r6;
    }
    *(u16 *)(arg1 + 8) = *(u16 *)(arg1 + 8) + 1;
    goto after;

no_parent:
    r5 = 0;
    *(u32 *)((u8 *)r6 + 0x18) = 0;
    if (*(u32 *)arg0 == 0) {
        *(u32 *)arg0 = (u32)r6;
        *(u32 *)(arg0 + 4) = (u32)r6;
    } else {
        r5 = *(u32 *)(arg0 + 4);
        *(u32 *)(r5 + 0x18) = (u32)r6;
        *(u32 *)(arg0 + 4) = (u32)r6;
    }
    r9 = r5;

after:
    *(u32 *)((u8 *)r6 + 0x00) = *(u32 *)(arg0 + 8);
    *(u8 *)((u8 *)r6 + 0x04) = 0;
    *(u8 *)((u8 *)r6 + 0x05) = 0;
    *(u16 *)((u8 *)r6 + 0x06) = 0;
    *(u16 *)((u8 *)r6 + 0x08) = 0;
    if (arg1 != 0) {
        *(u8 *)((u8 *)r6 + 0x0D) = *(u8 *)(arg1 + 0x0D) + 1;
    } else {
        *(u8 *)((u8 *)r6 + 0x0D) = 0;
    }
    *(u32 *)((u8 *)r6 + 0x10) = arg1;
    *(u32 *)((u8 *)r6 + 0x14) = r9;
    *(u32 *)((u8 *)r6 + 0x1C) = (u32)&lbl_803874E8;
    *(u32 *)((u8 *)r6 + 0x20) = 0;
    *(u32 *)((u8 *)r6 + 0x24) = 0;
    *(u32 *)((u8 *)r6 + 0x28) = 0;
    *(u32 *)((u8 *)r6 + 0x2C) = 0;
    *(u32 *)((u8 *)r6 + 0x30) = 0;
    *(u32 *)((u8 *)r6 + 0x34) = 0;

    *(u32 *)(arg0 + 8) = *(u32 *)(arg0 + 8) + 1;
    if (*(u32 *)(arg0 + 8) == 0xFFFFFFFFU) {
        *(u32 *)(arg0 + 8) = 0;
    }

    *(u32 *)(r7 + 0x14) = *(u32 *)(r7 + 0x14) + 1;
    if (*(u32 *)(r7 + 0x18) < *(u32 *)(r7 + 0x14)) {
        *(u32 *)(r7 + 0x18) = *(u32 *)(r7 + 0x14);
    }

    n = (*(s32 *)(r7 + 0xC) - 0x38) / 4;
    p = (s32 *)((u8 *)r6 + 0x38);
    while (n > 0) {
        *p++ = 0;
        n--;
    }
    return (u32)r6;
}
