typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
s32 a1(u8* p, u32 carry) { s32 t = *--p + carry; return t - 48; }
s32 a2(u8* p, u32 carry) { u32 t = *--p + carry; return t - 48; }
s32 a3(u8* p, u32 carry) { s8 d; s32 t = *--p + carry - 48; d = (s8)t; return d; }
s32 a4(u8* p, u32 carry) { u8 c = *--p; u32 t = c + carry; return (s8)(t - 48); }
s32 a5(u8* p, u32 carry) { s8 d = (s8)(*--p + carry - 48); return d; }
