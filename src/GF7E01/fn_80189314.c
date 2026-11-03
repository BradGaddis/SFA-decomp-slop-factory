#include "types.h"

typedef struct { u8 unk0[8]; u8 *ptr; } Q8;
typedef struct { u8 unk0[8]; u16 *ptr; } Q16;
typedef struct { u8 unk0[8]; u32 *ptr; } Q32;

extern Q8 *lbl_80386AF0;

#define GD_U8(v)  (*lbl_80386AF0->ptr++ = (u8) (v))
#define GD_U16(v) (*((Q16 *) lbl_80386AF0)->ptr++ = (u16) (v))
#define GD_U32(v) (*((Q32 *) lbl_80386AF0)->ptr++ = (u32) (v))
#define GD_BP(v)  do { GD_U8(0x61); GD_U32(v); } while (0)

void fn_80189314(u32 a, u32 b, u32 c, u32 d) {
    u32 lo = a + 0x156;
    u32 hi = b + 0x156;
    GD_BP(0x20000000 | (lo << 12) | hi);
    GD_BP(0x21000000 | ((lo + c - 1) << 12) | (hi + d - 1));
}
