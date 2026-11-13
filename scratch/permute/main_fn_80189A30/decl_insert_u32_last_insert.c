#include "types.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 *cur;
    u8 *end;
} Writer;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 *cur;
} Writer32;

extern Writer *lbl_80386AF0;

static inline void GDWrite_u8(u8 v) { *lbl_80386AF0->cur++ = v; }

static inline void GDWrite_u32(u32 v) { *((Writer32 *)lbl_80386AF0)->cur++ = v; }

static inline void GDWrite_f32(f32 v) {
    union {
        f32 f;
        u32 u;
    } c;
    c.f = v;
    GDWrite_u32(c.u);
}

static inline void GDWriteBPCmd(u32 v) {
    GDWrite_u8(0x61);
    GDWrite_u32(v);
}

void fn_80189A30(u8 arg0, u16 arg1, u16 *arg2) {
    u32 i;
    u32 hi;
    u32 lo;
    u32 b0;

    if (arg0 != 0) {
        for (i = 0; i < 5; i++) {
            hi = arg2[1] << 12;
            lo = arg2[0];
            GDWriteBPCmd((0xE9 + i) << 24 | (hi | lo));
            arg2 += 2;
        }
    }
    GDWriteBPCmd((arg1 + 0x156) | arg0 << 10 | 0xE8000000);
}
