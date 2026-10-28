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

void fn_80189B54(u32 arg0) {
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *)lbl_80386AF0)->ptr++ = arg0 | 0x51000000;
}
