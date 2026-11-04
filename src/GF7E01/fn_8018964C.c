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

typedef struct {
    u32 unk0;
    u32 unk4;
    u16 *cur;
} Writer16;

extern Writer *lbl_80386AF0;

static inline void GDWrite_u8(u8 v) { *lbl_80386AF0->cur++ = v; }

static inline void GDWrite_u16(u16 v) { *((Writer16 *)lbl_80386AF0)->cur++ = v; }

static inline void GDWrite_u32(u32 v) { *((Writer32 *)lbl_80386AF0)->cur++ = v; }

static inline void GDWriteXFCmdHdr(u16 addr, u8 len) {
    GDWrite_u8(0x10);
    GDWrite_u16(len - 1);
    GDWrite_u16(addr);
}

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

void fn_8018964C(const f32 m[4][4], u32 id, s32 type) {
    u16 addr;
    u8 count;

    addr = id * 4;
    count = type == 1 ? 8 : 12;
    GDWriteXFCmdHdr(addr, count);
    GDWrite_f32(m[0][0]);
    GDWrite_f32(m[1][0]);
    GDWrite_f32(m[2][0]);
    GDWrite_f32(m[3][0]);
    GDWrite_f32(m[0][1]);
    GDWrite_f32(m[1][1]);
    GDWrite_f32(m[2][1]);
    GDWrite_f32(m[3][1]);
    if (type == 0) {
        GDWrite_f32(m[0][2]);
        GDWrite_f32(m[1][2]);
        GDWrite_f32(m[2][2]);
        GDWrite_f32(m[3][2]);
    }
}
