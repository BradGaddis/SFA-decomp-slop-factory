#include "types.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 *cur;
    u8 *end;
} Writer;

extern Writer *lbl_80386AF0;
extern void fn_8018199C();

void fn_80185CE4(s32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 v;

    if (lbl_80386AF0->cur + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = 0x61;
    if (lbl_80386AF0->cur + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = 0xFE;
    *lbl_80386AF0->cur++ = 0xFF;
    *lbl_80386AF0->cur++ = 0xFF;
    *lbl_80386AF0->cur++ = 0xF0;
    if (lbl_80386AF0->cur + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = 0x61;
    if (lbl_80386AF0->cur + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    v = (arg1 << 4) | (arg2 << 9) | (arg3 << 14) | (arg4 << 19)
        | (((arg0 / 2) + 0xF6) << 24);
    *lbl_80386AF0->cur++ = v >> 24;
    *lbl_80386AF0->cur++ = (v >> 16) & 0xFF;
    *lbl_80386AF0->cur++ = (v >> 8) & 0xFF;
    *lbl_80386AF0->cur++ = v;
}
