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

/* The two tables are SDA-resident in retail (`li r6, lbl@sda21`), so they are
 * declared as scalars and indexed by address: an array declaration emits a
 * lis/addi pair instead and misses by two instructions.
 */
extern u8 lbl_80385A38;
extern u8 lbl_80385A40;

void fn_80188CD8(u32 arg0, u32 arg1, u32 arg2) {
    GDWriteBPCmd((&lbl_80385A38)[arg0] << 24 | arg1);
    GDWriteBPCmd((&lbl_80385A40)[arg0] << 24 | arg2);
}
