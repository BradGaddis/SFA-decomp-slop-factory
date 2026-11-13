#include "types.h"
void f1(u8 *p) { p[0xB0] = (u8)(p[0xB0] | 0x80); }
void f2(u8 *p) { p[0xB0] = (u8)((p[0xB0] & 0x7F) | 0x80); }
typedef struct { u8 lo:1, m1:1, m2:1, m3:1, m4:1, m5:1, m6:1, hi:1; } BF;
void f3(u8 *p) { ((BF*)p)[0xB0/1].hi = 1; }
void f4(u8 *p) { p[0xB0] = (u8)(p[0xB0] | 0x2000 >> 8); }
void f5(u8 *p) { p[0xB0] = (u8)(p[0xB0] | 0x80U); }
