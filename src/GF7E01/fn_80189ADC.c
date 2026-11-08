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

typedef struct {
    u8 a;
    u8 b;
    u8 g;
    u8 r;
} C4;

void fn_80189ADC(C4 *c) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;

    v0 = c->a;
    v1 = c->r;
    v2 = c->g;
    v3 = c->b;
    GDWriteBPCmd(v0 | v1 << 8 | 0x4F000000);
    GDWriteBPCmd(v2 | v3 << 8 | 0x50000000);
}
