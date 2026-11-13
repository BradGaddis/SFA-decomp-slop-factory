#include "types.h"
typedef struct { u8 p[0xC0]; u32 f; } O;
void f1(O *o) { s32 x = o->f; o->f = (u32)(x % 8); }
void f2(O *o) { u32 x = o->f; o->f = x & 7; }
void f3(O *o) { u32 x = o->f; o->f = (x << 3) | (x >> 29); }
void f4(O *o) { u32 x = o->f; o->f = (u32)((s32)x % 8); }
