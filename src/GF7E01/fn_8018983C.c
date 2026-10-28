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

void fn_8018983C(void) {
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *)lbl_80386AF0)->ptr++ = 0xFE000000;
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *)lbl_80386AF0)->ptr++ = 0x43000000;
}
