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
extern u8 lbl_803859F0[4];

void fn_80182458(u32 arg0) {
    u32 v;

    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *)lbl_80386AF0)->ptr++ = 0xFE00C000;
    v = (u32)lbl_803859F0[arg0] << 14;
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *)lbl_80386AF0)->ptr++ = v;
}
