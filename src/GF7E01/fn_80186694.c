#include "types.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 *cur;
    u8 *end;
} Writer;

extern Writer *lbl_80386AF0;
extern u8 lbl_80385A08[4];
extern void fn_8018199C();

void fn_80186694(s32 arg0, u16 arg1, u16 arg2, u32 arg3) {
    u32 v;

    v = (lbl_80385A08[arg0] << 24 | (arg3 << 20 | (arg1 - 1 | (arg2 - 1) << 10)));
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
