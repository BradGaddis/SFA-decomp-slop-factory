#include "types.h"

typedef struct Writer {
    u32 unk0;
    u32 unk4;
    u8 *cur;
    u8 *end;
} Writer;

extern Writer *lbl_80386AF0;

static inline void GDWriteU8(u8 v) { *lbl_80386AF0->cur++ = v; }

static inline void GDWriteU32(u32 v) {
    u32 *p = (u32 *)lbl_80386AF0->cur;
    lbl_80386AF0->cur = (u8 *)(p + 1);
    *p = v;
}

static inline void GDWriteBPCmd(u32 v) {
    GDWriteU8(0x61);
    GDWriteU32(v);
}

void fn_80189A30(u8 arg0, u16 arg1, u16 *arg2) {
    u32 i;

    if (arg0 != 0) {
        for (i = 0; i < 5; i++) {
            GDWriteBPCmd(((0xE9 + i) << 24) | (arg2[1] << 12) | arg2[0]);
            arg2 += 2;
        }
    }
    GDWriteBPCmd((arg1 + 0x156) | (arg0 << 10) | 0xE8000000);
}
