#include "types.h"

typedef struct { u8 unk0[8]; u8 *ptr; } Q8;
typedef struct { u8 unk0[8]; u32 *ptr; } Q32;

extern Q8 *lbl_80386AF0;

void fn_80182178(s32 a, u32 b, u8 c) {
    s32 n = (a == 0x19) ? 1 : a - 9;

    *lbl_80386AF0->ptr++ = 8;
    *lbl_80386AF0->ptr++ = n + 0xA0;
    *((Q32 *) lbl_80386AF0)->ptr++ = b + 0x80000000;
    *lbl_80386AF0->ptr++ = 8;
    *lbl_80386AF0->ptr++ = n + 0xB0;
    *((Q32 *) lbl_80386AF0)->ptr++ = c;
}
