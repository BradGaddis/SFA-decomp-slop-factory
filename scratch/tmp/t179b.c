#include "types.h"

typedef struct S {
    f32 a0;
    f32 a4;
    f32 a8;
    u8 pad0C[0x24];
    s16 s30;
    s16 s32;
    s16 s34;
    u8 pad36[0x1A];
} S;

void t1(u8 *b, u32 i, f32 *dst) { dst[1] = ((S *) b)[i].a4; }
void t2(S *b, s32 i, f32 *dst) { dst[1] = b[i].a4; }
void t3(u8 *b, u32 i, f32 *dst) { dst[1] = *(f32 *) (b + (i * 80 + 4)); }
void t4(S *b, s32 i, f32 *dst) { dst[1] = (b + i)->a4; }
void t5(u8 *b, s32 i, f32 *dst) { dst[1] = *(f32 *) ((u8 *) b + i * 80 + 4); }
void t6(u8 *b, s32 i, f32 *dst) { f32 *q = (f32 *) (b + i * 80); dst[1] = q[1]; }
