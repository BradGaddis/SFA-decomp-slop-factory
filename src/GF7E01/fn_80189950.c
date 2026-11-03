#include "types.h"

typedef struct {
    u8 pad[8];
    u8 *cursor;
} Stream_80386AF0;

extern Stream_80386AF0 *lbl_80386AF0;

static inline void w32(u32 v) {
    Stream_80386AF0 *f = lbl_80386AF0;
    u8 *p = f->cursor;
    f->cursor = p + 4;
    *(u32 *)p = v;
}

void fn_80189950(u8 a, u8 b, u8 c) {
    u32 v;

    *lbl_80386AF0->cursor++ = 0x61;
    w32(0xFE00001C);
    *lbl_80386AF0->cursor++ = 0x61;
    v = 0x41000000 | (((u32)b << 4) | (((u32)c << 2) | ((u32)a << 3)));
    w32(v);
}
