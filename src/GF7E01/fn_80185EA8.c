#include "types.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 *cur;
    u8 *end;
} Writer;

extern Writer *lbl_80386AF0;
extern void fn_8018199C();

void fn_80185EA8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 v;
    u32 t;
    u32 w;

    if (lbl_80386AF0->cur + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = 0x61;
    if (lbl_80386AF0->cur + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = 0xFE;
    *lbl_80386AF0->cur++ = 0x00;
    *lbl_80386AF0->cur++ = 0x00;
    *lbl_80386AF0->cur++ = 0x0F;
    if (lbl_80386AF0->cur + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = 0x61;
    if (lbl_80386AF0->cur + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    t = arg1 | (arg2 << 2);
    v = t | (((arg0 << 1) + 0xF6) << 24);
    *lbl_80386AF0->cur++ = v >> 24;
    *lbl_80386AF0->cur++ = (v >> 16) & 0xFF;
    *lbl_80386AF0->cur++ = (v >> 8) & 0xFF;
    *lbl_80386AF0->cur++ = v;
    if (lbl_80386AF0->cur + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = 0x61;
    if (lbl_80386AF0->cur + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = 0xFE;
    *lbl_80386AF0->cur++ = 0x00;
    *lbl_80386AF0->cur++ = 0x00;
    *lbl_80386AF0->cur++ = 0x0F;
    if (lbl_80386AF0->cur + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = 0x61;
    if (lbl_80386AF0->cur + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    t = arg3 | (arg4 << 2);
    w = t | (((arg0 << 1) + 0xF7) << 24);
    *lbl_80386AF0->cur++ = w >> 24;
    *lbl_80386AF0->cur++ = (w >> 16) & 0xFF;
    *lbl_80386AF0->cur++ = (w >> 8) & 0xFF;
    *lbl_80386AF0->cur++ = w;
}
