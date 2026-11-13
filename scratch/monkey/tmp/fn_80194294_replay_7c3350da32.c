#include "types.h"

typedef struct {
    u8 *arr;
    s32 count;
} Tbl;

extern Tbl lbl_80386B48;

u32 fn_80194294(u8 *arg0) {
    s32 i;
    s32 n;

    if (*(u32 *)(arg0 + 0x18) == 0) {
        return 0x80000000;
    }
    n = lbl_80386B48.count;
    for (i = 0; i < n; i++) {
        u8 *dst;

        if (*(s32 *)(lbl_80386B48.arr + i * 0x28) != -1) {
            continue;
        }
        dst = lbl_80386B48.arr + i * 0x28;
        *(u32 *)(dst + 0x00) = *(u32 *)(arg0 + 0x00);
        *(u16 *)(dst + 0x04) = *(u16 *)(arg0 + 0x04);
        *(u16 *)(dst + 0x06) = *(u16 *)(arg0 + 0x06);
        *(u32 *)(dst + 0x08) = *(u32 *)(arg0 + 0x08);
        *(u32 *)(dst + 0x0C) = *(u32 *)(arg0 + 0x0C);
        *(f32 *)(dst + 0x10) = *(f32 *)(arg0 + 0x10);
        *(s16 *)(dst + 0x14) = *(s16 *)(arg0 + 0x14);
        *(u32 *)(dst + 0x18) = *(u32 *)(arg0 + 0x18);
        *(s16 *)(dst + 0x1C) = *(s16 *)(arg0 + 0x1C);
        *(s16 *)(dst + 0x1E) = *(s16 *)(arg0 + 0x1E);
        *(u32 *)(dst + 0x20) = *(u32 *)(arg0 + 0x20);
        *(u32 *)(lbl_80386B48.arr + i * 0x28) = 0;
        *(u32 *)(lbl_80386B48.arr + i * 0x28 + 0x24) = *(u32 *)(arg0 + 0x08);
        return 0;
    }
    return 0x80000000;
}
