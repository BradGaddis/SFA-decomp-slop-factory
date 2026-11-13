#include "types.h"
extern f32 lbl_A;
void f(void *s, int b) { if (b) { *(f32*)((u8*)s+0xe8) = lbl_A; } }
