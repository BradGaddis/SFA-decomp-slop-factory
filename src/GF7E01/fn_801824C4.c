#include "types.h"

typedef struct { u8 unk0[8]; u8 *ptr; } Q8;
typedef struct { u8 unk0[8]; u16 *ptr; } Q16;
typedef struct { u8 unk0[8]; u32 *ptr; } Q32;

extern Q8 *lbl_80386AF0;

void fn_801824C4(u8 nTexGens, u8 nChans, u8 nTevs) {
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *) lbl_80386AF0)->ptr++ = 0xFE003C3F;
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *) lbl_80386AF0)->ptr++ = (u32) nTexGens | ((u32) nChans << 4) |
                                     ((u32) (nTevs - 1) << 10);
    *lbl_80386AF0->ptr++ = 0x10;
    *((Q16 *) lbl_80386AF0)->ptr++ = 0;
    *((Q16 *) lbl_80386AF0)->ptr++ = 0x1009;
    *((Q32 *) lbl_80386AF0)->ptr++ = nChans;
    *lbl_80386AF0->ptr++ = 0x10;
    *((Q16 *) lbl_80386AF0)->ptr++ = 0;
    *((Q16 *) lbl_80386AF0)->ptr++ = 0x103F;
    *((Q32 *) lbl_80386AF0)->ptr++ = nTexGens;
}
