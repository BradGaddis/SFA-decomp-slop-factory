#include "types.h"
void h1(s32 *p, s32 b, s32 c) { p[0] = (0 & ~0x3FFFFFFF) | (b & 3); p[1] = (0 << 30) | (b & 3); }
void h2(s32 *p, s32 b, s32 c) { p[1] = ((0 << 30) | (b & 3)) | ((0 << 15) | ((c >> 2) & 0x7FFF)); }
void h3(s32 *p, s32 b, s32 c) { p[1] = ((0 & ~0x3FFFFFFF) | ((b << 30) & 0x3FFFFFFF)) | ((0 & ~0x7FFF) | ((c >> 2) & 0x7FFF)); }
