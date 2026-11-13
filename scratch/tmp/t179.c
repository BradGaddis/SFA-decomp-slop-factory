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

void testA(u8 *b, s32 i, f32 *dst) {
    dst[1] = *(f32 *) (b + i * 0x50 + 4);
}
void testB(u8 *b, s32 i, f32 *dst) {
    dst[1] = ((S *) b)[i].a4;
}
void testC(u8 *b, s32 i, f32 *dst) {
    u8 *p = b + i * 0x50;
    dst[1] = *(f32 *) (p + 4);
}
void testD(u8 *b, s32 i, f32 *dst) {
    dst[1] = ((S *) b + i)->a4;
}
