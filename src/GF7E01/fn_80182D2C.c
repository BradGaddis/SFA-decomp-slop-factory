#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 *pos;
    u8 *end;
} Stream;

extern Stream *lbl_80386AF0;
extern void fn_8018199C(void);

void fn_80182D2C(u32 arg0) {
    u32 v;

    if (lbl_80386AF0->pos + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0x61;
    if (lbl_80386AF0->pos + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    v = ((arg0 & 0xF) + 0x10) << 24;
    *lbl_80386AF0->pos++ = ((v >> 24) & 0xFF);
    *lbl_80386AF0->pos++ = ((v >> 16) & 0xFF);
    *lbl_80386AF0->pos++ = ((v >> 8) & 0xFF);
    *lbl_80386AF0->pos++ = (v & 0xFF);
}
