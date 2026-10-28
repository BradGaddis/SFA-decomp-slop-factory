#include "types.h"

extern u8 lbl_80385A28;

typedef struct {
    u32 f0;
    u32 f4;
    u8 *pos;
    u8 *end;
} Stream;

extern Stream *lbl_80386AF0;
extern void fn_8018199C(void);

void fn_80186A80(u32 arg0, u32 arg1, u32 arg2) {
    u32 v = ((&lbl_80385A28)[arg0] << 24) | (((arg1 - 0x80000) >> 9) | (arg2 << 10));

    if (lbl_80386AF0->pos + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0x61;
    if (lbl_80386AF0->pos + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = (u8)(v >> 24);
    *lbl_80386AF0->pos++ = (u8)(v >> 16);
    *lbl_80386AF0->pos++ = (u8)(v >> 8);
    *lbl_80386AF0->pos++ = (u8)v;
}
