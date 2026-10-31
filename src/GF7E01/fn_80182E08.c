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

static inline void putf(f32 f) {
    union {
        f32 f;
        u32 u;
    } c;

    c.f = f;
    put32(c.u);
}

void fn_80182E08(u32 arg0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6) {
    u16 id;
    u16 n;

    n = 31 - __cntlzw(arg0);
    if (n > 7) {
        n = 0;
    }
    id = 0x604 + (u16)(n * 16);

    put8(0x10);
    put16(5);
    put16(id);
    putf(f1);
    putf(f2);
    putf(f3);
    putf(f4);
    putf(f5);
    putf(f6);
}
