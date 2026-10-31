#include "types.h"
typedef struct { u8 unk0[8]; u8* ptr; } Q8;
typedef struct { u8 unk0[8]; u32* ptr; } Q32;
extern Q8* lbl_80386AF0;
void fn_8018916C(u32 arg0) {
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *)lbl_80386AF0)->ptr++ = 0xFE000040;
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *)lbl_80386AF0)->ptr++ = ((u8)arg0 << 6) | 0x43000000;
}
