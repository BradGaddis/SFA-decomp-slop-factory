#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 *pos;
    u8 *end;
} Stream;

extern Stream *lbl_80386AF0;
extern void fn_8018199C(void);

static inline void put8(u8 v) {
    if (lbl_80386AF0->pos + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = v;
}

static inline void put16(u16 v) {
    if (lbl_80386AF0->pos + 2 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = v >> 8;
    *lbl_80386AF0->pos++ = v & 0xFF;
}

static inline void put32(u32 v) {
    if (lbl_80386AF0->pos + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = v >> 24;
    *lbl_80386AF0->pos++ = (v >> 16) & 0xFF;
    *lbl_80386AF0->pos++ = (v >> 8) & 0xFF;
    *lbl_80386AF0->pos++ = v & 0xFF;
}

void fn_80188110(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i) {
    u32 v1;
    u32 v2;

    v1 = a | (b << 6) | (c << 12) | (d << 18) | (e << 24);
    v2 = f | (g << 6) | (h << 12) | (i << 18);

    put8(0x08);
    put8(0x30);
    put32(v1);
    put8(0x08);
    put8(0x40);
    put32(v2);
    put8(0x10);
    put16(0x0001);
    put16(0x1018);
    put32(v1);
    put32(v2);
}
