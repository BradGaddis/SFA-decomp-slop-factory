#include "types.h"

typedef struct { u8 unk0[8]; u8 *ptr; } Q8;
typedef struct { u8 unk0[8]; u16 *ptr; } Q16;
typedef struct { u8 unk0[8]; u32 *ptr; } Q32;

extern Q8 *lbl_80386AF0;

#define GD_U8(v)  (*lbl_80386AF0->ptr++ = (u8) (v))
#define GD_U16(v) (*((Q16 *) lbl_80386AF0)->ptr++ = (u16) (v))
#define GD_U32(v) (*((Q32 *) lbl_80386AF0)->ptr++ = (u32) (v))
#define GD_BP(v)  do { GD_U8(0x61); GD_U32(v); } while (0)

typedef f32 (*MtxP)[4];

#define GD_F32(v) do { f32 _t = (v); GD_U32(*(u32 *) &_t); } while (0)

void fn_80188B60(MtxP m, u32 id) {
    GD_U8(0x10);
    GD_U16(8);
    GD_U16(0x400 + id * 3);
    GD_F32(m[0][0]);
    GD_F32(m[1][0]);
    GD_F32(m[2][0]);
    GD_F32(m[0][1]);
    GD_F32(m[1][1]);
    GD_F32(m[2][1]);
    GD_F32(m[0][2]);
    GD_F32(m[1][2]);
    GD_F32(m[2][2]);
}
