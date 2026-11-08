#include "types.h"

typedef struct Buf {
    u32 size;
    u32 pad4;
    u8 *data;
} Buf;

extern u8 __files[];
extern u8 lbl_8_rodata_B04[];
extern void fn_801F7510(u8 *, u8 *, ...);
extern void abort(void);
extern void fn_8_4AA88(void *, u32, s32);
extern void *memcpy(void *, const void *, u32);

void *fn_8_3B57C(Buf *dst, Buf *src, u32 s, u32 cap) {
    u32 spC;
    u32 sp8;
    u32 n;
    u32 base;
    u32 *p;
    sp8 = cap;
    if (s > src->size) {
        fn_801F7510(__files + 0xA0, lbl_8_rodata_B04);
        abort();
    }
    spC = src->size - s;
    p = &sp8;
    if (spC < sp8) {
        p = &spC;
    }
    n = *p;
    if (n != 0) {
        base = dst->size;
        fn_8_4AA88(dst, base + n, 1);
        memcpy(dst->data + base, src->data + s, n);
    }
    return dst;
}
