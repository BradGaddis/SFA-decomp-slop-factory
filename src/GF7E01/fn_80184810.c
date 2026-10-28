#include "types.h"

typedef struct {
    u8 pad[8];
    u8 *cur;
    u8 *end;
} Buf;

extern Buf *lbl_80386AF0;
extern void fn_8018199C(void);

static inline void W8(u8 v)
{
    if (lbl_80386AF0->cur + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = v;
}

static inline void W16(u32 v)
{
    if (lbl_80386AF0->cur + 2 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = (u8)(v >> 8);
    *lbl_80386AF0->cur++ = (u8)v;
}

static inline void W32(u32 v)
{
    if (lbl_80386AF0->cur + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = (u8)(v >> 24);
    *lbl_80386AF0->cur++ = (u8)(v >> 16);
    *lbl_80386AF0->cur++ = (u8)(v >> 8);
    *lbl_80386AF0->cur++ = (u8)v;
}

void fn_80184810(u32 tag, const u8 *p)
{
    u32 v;

    v = ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3];
    W8(0x10);
    W16(0);
    W16(0x100C + (tag & 1));
    W32(v);
}
