#include "types.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 *cur;
    u8 *end;
} Writer;

extern Writer *lbl_80386AF0;
extern u8 lbl_80385A20[4];
extern void fn_8018199C();

void fn_80186794(s32 arg0, u32 arg1) {
    u32 v;

    v = ((arg1 + 0x80000000) >> 5) | (lbl_80385A20[arg0] << 24);
    if (lbl_80386AF0->cur + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = 0x61;
    if (lbl_80386AF0->cur + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->cur++ = v >> 24;
    *lbl_80386AF0->cur++ = (v >> 16) & 0xFF;
    *lbl_80386AF0->cur++ = (v >> 8) & 0xFF;
    *lbl_80386AF0->cur++ = v;
}
