#include "types.h"

extern u32 fn_800A90B0();
extern s32 fn_801FA700();
extern void fn_801FA8E4();

extern const f32 lbl_80389038;

u8 fn_800B49DC(u8 *a, u8 *dst, u32 count, s16 arg3) {
    f32 z = lbl_80389038;
    u32 i;
    s32 j;
    s32 n;
    u8 *p;
    u8 *node;
    u32 *q;
    u8 b2[16];
    u8 b1[16];

    p = dst;
    for (i = 0; i < count; i++, p += 0x20) {
        *(s16 *)(p + 6) = 0;
        *(s8 *)(p + 0xE) = 0;
        *(s8 *)(p + 0xD) = 0;
        *(s8 *)(p + 0xF) = 0;
        *(s16 *)(p + 0x10) = 0;
        *(f32 *)(p + 0x18) = z;
        *(f32 *)(p + 0x14) = z;
        *(f32 *)(p + 0x1C) = z;
        fn_801FA8E4(b2, *(u32 *)p);
        fn_801FA8E4(b1, *(u32 *)p);
        b2[9] = 0x30;
        j = 0;
        b1[9] = 0x39;
        n = *(s32 *)(*(u32 *)(a + 0x64) + 4);
        while (j < n) {
            node = (u8 *)fn_800A90B0(*(u32 *)(a + 0x64), j);
            if (node != 0 && (fn_801FA700(b2, node) == 0 || fn_801FA700(b1, node) == 0)) {
                *(s16 *)(p + 0x12) = j + 1;
                break;
            }
            j++;
        }
    }
    q = (u32 *)a + *(u8 *)(a + 0x68);
    q[0x10] = (u32)dst;
    q = (u32 *)a + *(u8 *)(a + 0x68);
    q[0x16] = count;
    *(s16 *)((u8 *)a + *(u8 *)(a + 0x68) * 2 + 0x50) = arg3;
    {
        u32 idx = *(u8 *)(a + 0x68);

        *(u8 *)(a + 0x68) = idx + 1;
        return idx;
    }
}
