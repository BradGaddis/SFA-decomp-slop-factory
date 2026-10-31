#include "types.h"
typedef struct { u8 unk0[8]; u8* ptr; } Q8;
typedef struct { u8 unk0[8]; u32* ptr; } Q32;
extern Q8* lbl_80386AF0;
void fn_8018507C(u32 a, u32 b, u32 c) {
    *lbl_80386AF0->ptr++ = 0x61;
    *((Q32 *)lbl_80386AF0)->ptr++ = ((u8)a | (b << 1) | ((u8)c << 4)) | 0x40000000;
}
