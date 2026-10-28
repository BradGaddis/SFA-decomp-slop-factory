#include "types.h"

typedef struct {
    u8 unk0[8];
    u8 *ptr;
} Q8;

typedef struct {
    u8 unk0[8];
    u32 *ptr;
} Q32;

extern Q8 *lbl_80386AF0;

void fn_801899C8(u32 arg0) {
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *)lbl_80386AF0)->ptr++ = 0xFE000010;
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *)lbl_80386AF0)->ptr++ = ((u8)arg0 << 4) | 0x40000000;
}
